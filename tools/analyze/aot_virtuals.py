"""Verify reviewed x86 virtual slots against mapped vptr stores and MSVC RTTI."""
import hashlib
import re
import struct

from tools.analyze.evidence import vtable, inside, TEXT, RDATA, word
from tools.analyze.pe import BASE, require


def deleting_destructor(image,table):
    # Require the complete scalar deleting thunk, not a pointer adjacent
    # to an unrelated data word. Its cleanup must reinstall this vptr.
    data=image.data
    if not inside(RDATA,table,8):
        return
    entry=word(data,table)-BASE
    if entry%16 or not inside(TEXT,entry,30) or inside(TEXT,word(data,table+4)-BASE):
        return
    ops=[(m,o) for _,_,m,o in image.md.disasm_lite(data[entry:entry+30],BASE+entry)]
    if len(ops)!=11 or ops[:2]!=[('push','esi'),('mov','esi, ecx')] or ops[2][0]!='call' or not ops[2][1].startswith('0x'):
        return
    if ops[3:]!=[('test','byte ptr [esp + 8], 1'),('je',hex(BASE+entry+24)),
                 ('push','esi'),('call','0x401ec0'),('add','esp, 4'),('mov','eax, esi'),
                 ('pop','esi'),('ret','4')]:
        return
    cleanup=int(ops[2][1],16)-BASE
    if not inside(TEXT,cleanup,20):
        return
    prefix=[(m,o) for _,_,m,o in image.md.disasm_lite(data[cleanup:cleanup+20],BASE+cleanup)]
    if prefix[:2]==ops[:2] and ('mov',f'dword ptr [esi], {table+BASE:#x}') in prefix[2:5]:
        return entry


def verified_slots(image,rows,ins):
    data=image.data
    digest=hashlib.sha256()
    targets={}
    previous=-1
    for table,source,slots in rows:
        t=int(table,16)
        p=int(source,16)
        info=vtable(data,t)
        require(t>previous and info and slots and slots==sorted(set(slots)) and
                0<=slots[0]<=slots[-1]<len(info['targets']),'invalid reviewed vtable')
        previous=t
        op,arg=ins(p)
        require(op=='mov' and re.fullmatch(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], '+hex(t+BASE),arg),
                'missing reviewed vptr store')
        size=next(image.md.disasm_lite(data[p:p+15],p+BASE))[1]
        name=info['descriptor']+8
        end=data.find(b'\0',name,name+512)
        require(end>name,'invalid RTTI name')
        digest.update(struct.pack('<III',t,p,len(slots)))
        digest.update(data[p:p+size])
        digest.update(data[name:end+1])
        digest.update(data[t-4:t+4*(slots[-1]+1)])
        for slot in slots:
            target=info['targets'][slot]
            require(target%16==0,'unaligned reviewed method')
            digest.update(struct.pack('<I',slot))
            digest.update(data[target:target+16])
            targets.setdefault(target,p)
    return targets,digest.hexdigest()


def extend_virtuals(image,graph,batch,ins):
    targets,digest=verified_slots(image,batch['tables'],ins)
    require(targets and digest==batch['sha256'],'changed virtual slot evidence')
    for target,source in targets.items():
        graph.add(target,'reviewed-virtual',source)
    graph.walk()


def global_callbacks(ins):
    """Both checked paths retain the loaded EAX through the argument setup."""
    entries={}
    for store,slot,target,load,ops in (
        (0xe277,0xaaeaa4,0x4056f0,0x2501,[
            (0x2506,'test','eax, eax'),(0x2508,'je','0x40251d'),
            (0x250a,'mov','ecx, dword ptr [0xaaeaa8]'),(0x2510,'push','ecx'),
            (0x2511,'push','0x1000'),(0x2516,'push','0'),(0x2518,'call','eax'),
            (0x251a,'add','esp, 0xc')]),
        (0x3f775,0xb48788,0x4d9660,0x3194a7,[
            (0x3194ac,'test','eax, eax'),(0x3194ae,'je','0x7194ca'),
            (0x3194b0,'mov','ecx, dword ptr [esp + 0x14]'),(0x3194b4,'mov','dl, byte ptr [ecx + 0xc]'),
            (0x3194b7,'shr','dl, 2'),(0x3194ba,'test','dl, 1'),(0x3194bd,'je','0x7194ca'),
            (0x3194bf,'mov','edx, dword ptr [esp + 0x10]'),(0x3194c3,'push','edx'),
            (0x3194c4,'push','ecx'),(0x3194c5,'call','eax'),(0x3194c7,'add','esp, 8')])):
        require(ins(store)==('mov',f'dword ptr [{slot:#x}], {target:#x}') and
                ins(load)==('mov',f'eax, dword ptr [{slot:#x}]') and
                all(ins(p)==(m,s) for p,m,s in ops),'changed global callback dispatch')
        entries[target-BASE]=store
    return entries


def single_slot_releases(image,ins):
    require([ins(p) for p in (0x47b601,0x47b603,0x47b605,0x47b607)]==[
        ('mov','edx, dword ptr [edi]'),('push','1'),('mov','ecx, edi'),
        ('call','dword ptr [edx]')],'bad release call')
    entries={}
    for table,store,expected in [(0x638984,0x2e1044,0x2e1090),(0x65a3b8,0x47b2b2,0x47b7d0),
                                  (0x65b978,0x49593e,0x495a30),(0x65f44c,0x53314a,0x533760)]:
        require(ins(store)==('mov',f'dword ptr [esi], {table+BASE:#x}') and
                deleting_destructor(image,table)==expected,'changed scalar deleting method')
        entries[expected]=store
    return entries


def quest_replies(image,ins):
    """The two non-null reply parameters of quest_added.xml in this build."""
    path=0xa3071c
    require(image.data[path-BASE:path-BASE+16].lower()==b'quest_added.xml\0','changed quest menu')
    entries={}
    for site,target in [(0x2566cb,0x651d90),(0x25678f,0x651db0)]:
        require(ins(site)==('push',hex(target)) and ins(site+5)==('push',hex(path)) and
                ins(site+10)==('call','0x56e860'),'changed quest callback registration')
        entries[target-BASE]=site
    # Check the forwarded argument, menu storage, return payload and
    # one-shot indirect call. The callback itself takes no stack arguments.
    for pc,m,s in [
        (0x16e8ce,'mov','edx, dword ptr [esp + 0x14]'),
        (0x16e8e4,'push','edx'),(0x16e8e5,'push','eax'),(0x16e8e6,'call','0x596850'),
        (0x196bb3,'mov','ecx, dword ptr [esp + 0x88]'),(0x196bc1,'mov','dword ptr [esi + 0x28], ecx'),
        (0x1966bb,'mov','ecx, dword ptr [edi + 0x34]'),(0x1966be,'push','ebx'),
        (0x1966bf,'mov','dword ptr [0xae29d8], ecx'),(0x1966c5,'mov','dword ptr [0xae29dc], ebx'),
        (0x1966cb,'call','0x596560'),(0x176fd4,'mov','eax, dword ptr [esi + 0xb4]'),
        (0x176fda,'test','eax, eax'),(0x176fdc,'je','0x576fea'),
        (0x176fde,'mov','dword ptr [esi + 0xb4], 0'),(0x176fe8,'call','eax')]:
        require(ins(pc)==(m,s),f'changed quest reply path at {pc+BASE:#x}')
    return entries


def sky_texture_replies(image,ins):
    """Follow both path wrappers through the queued texture task to slot 2."""
    entries={}
    def check(va,m,s):
        require(ins(va-BASE)==(m,s),f'changed sky texture path at {va:#x}')

    # Arg 3 can be a register selected before the paths join. Keep both
    # sides, and require the push at the merge as well as the call.
    for first,second,left,right,reg,site,call,callee in (
        (0x530b93,0x530b9a,0x536340,0x5363a0,'eax',0x530ba8,0x530baf,0x5381d0),
        (0x53137d,0x53138e,0x536400,0x536430,'esi',0x5313aa,0x5313ad,0x535440),
        (0x531ccd,0x531cde,0x536460,0x536490,'esi',0x531ce8,0x531cef,0x535440)):
        for pc,addr in [(first,left),(second,right)]:
            check(pc,'mov',f'{reg}, {addr:#x}')
            entries[addr-BASE]=pc-BASE
        check(site,'push',reg)
        check(call,'call',hex(callee))
    for site,target,call,callee in (
        (0x538365,0x5364c0,0x53836f,0x5381d0),(0x538734,0x5364c0,0x53873e,0x5381d0),
        (0x5383b0,0x5364f0,0x5383bb,0x535440),(0x53877e,0x5364f0,0x538789,0x535440),
        (0x5383ca,0x5364f0,0x5383d1,0x5381d0),(0x538797,0x5364f0,0x53879e,0x5381d0),
        (0x5386cd,0x536460,0x5386de,0x538d60),(0x5386f8,0x536490,0x53870f,0x538d60)):
        check(site,'push',hex(target))
        check(call,'call',hex(callee))
        entries.setdefault(target-BASE,site-BASE)

    require(word(image.data,0xa132a0-BASE+8)==0x538bd0,'changed texture task slot')
    for pc,m,s in (
        (0x535444,'mov','ecx, dword ptr [esp + 0xc]'),(0x535451,'push','ecx'),
        (0x535460,'call','0x538d60'),(0x538259,'mov','edx, dword ptr [esp + 0x28]'),
        (0x538268,'push','edx'),(0x538271,'call','0x538d60'),
        (0x538d96,'mov','edx, dword ptr [esp + 0x24]'),(0x538d9f,'push','edx'),
        (0x538da8,'call','0x538c50'),(0x538c99,'mov','dword ptr [esi], 0xa132a0'),
        (0x538d08,'mov','edx, dword ptr [esp + 0x2c]'),(0x538d0f,'mov','dword ptr [esi + 0x24], edx'),
        (0x538bd2,'mov','esi, ecx'),(0x538c36,'mov','eax, dword ptr [esi + 0x24]'),
        (0x538c39,'test','eax, eax'),(0x538c3b,'je','0x538c46'),
        (0x538c3d,'mov','ecx, dword ptr [esi + 0x20]'),(0x538c40,'push','ecx'),
        (0x538c41,'call','eax'),(0x538c43,'add','esp, 4')):
        check(pc,m,s)
    return entries
