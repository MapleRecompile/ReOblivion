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
    if data[cleanup:cleanup+3]==b'\x6a\xff\x68':
        # MSVC exception registration delays the vptr store beyond byte 20.
        # Require a straight-line restore of this exact table before any call.
        from tools.analyze.renderer import verify_destructor
        try:
            verify_destructor(image,entry,BASE+table)
        except ValueError:
            return
        return entry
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
    # The first setter stores argument one. The second setter registers
    # an initialization/shutdown pair, of which only shutdown was missing.
    for pc,m,s in [
        (0x72aa14,'push','0x72a840'),(0x72aa19,'call','0x72a520'),
        (0x72aa45,'push','0x72a5b0'),(0x72aa4a,'call','0x72a520'),
        (0x72a520,'mov','eax, dword ptr [esp + 4]'),(0x72a524,'mov','dword ptr [0xad0bd8], eax'),
        (0x72a529,'ret',''),(0x47904d,'push','ebx'),(0x47904e,'push','edi'),
        (0x47904f,'push','ecx'),(0x479058,'push','edx'),
        (0x479059,'call','dword ptr [0xad0bd8]'),(0x47905f,'add','esp, 0x10'),
        (0x78c094,'push','0x78bd20'),(0x78c099,'push','0x78b810'),(0x78c09e,'call','0x705fc0'),
        (0x705fc4,'mov','ecx, dword ptr [esp + 8]'),(0x705fcd,'mov','dword ptr [0xb48530], ecx'),
        (0x705fd3,'ret',''),(0x705fa1,'mov','eax, dword ptr [0xb48530]'),
        (0x705fa6,'test','eax, eax'),(0x705fa8,'pop','esi'),
        (0x705fa9,'je','0x705fad'),(0x705fab,'call','eax')]:
        require(ins(pc-BASE)==(m,s),f'changed global setter path at {pc:#x}')
    entries.update({0x32a840:0x32aa14,0x32a5b0:0x32aa45,0x38bd20:0x38c094})
    return entries


def single_slot_releases(image,ins):
    require([ins(p) for p in (0x47b601,0x47b603,0x47b605,0x47b607)]==[
        ('mov','edx, dword ptr [edi]'),('push','1'),('mov','ecx, edi'),
        ('call','dword ptr [edx]')],'bad release call')
    require([ins(p) for p in (0x4662f5,0x4662f7,0x4662f9,0x4662fb)]==[
        ('mov','edx, dword ptr [esi]'),('push','1'),('mov','ecx, esi'),
        ('call','dword ptr [edx]')],'bad ambush release call')
    entries={}
    for table,store,expected in [(0x658de8,0x46b108,0x46b3b0),(0x638984,0x2e1044,0x2e1090),(0x65a3b8,0x47b2b2,0x47b7d0),
                                  (0x65b978,0x49593e,0x495a30),(0x65f44c,0x53314a,0x533760)]:
        require(ins(store)==('mov',f'dword ptr [esi], {table+BASE:#x}') and
                deleting_destructor(image,table)==expected,'changed scalar deleting method')
        entries[expected]=store
    return entries


def member_release_offset(image,table):
    """Identify a scalar deleting thunk with an embedded smart pointer."""
    if not inside(RDATA,table,4):
        return
    target=word(image.data,table)-BASE
    if target%16 or not inside(TEXT,target,40):
        return
    body=image.data[target:target+40]
    if not body.startswith(bytes.fromhex('56 8b f1 8d 4e')):
        return
    offset=body[5]
    if not 8<=offset<=124 or offset%4:
        return
    ops=[(m,s) for _,_,m,s in image.md.disasm_lite(body,target+BASE)]
    displacement=str(offset) if offset<10 else hex(offset)
    if ops==[('push','esi'),('mov','esi, ecx'),('lea',f'ecx, [esi + {displacement}]'),
             ('call','0x6d1500'),('mov','ecx, esi'),('call','0x54f970'),
             ('test','byte ptr [esp + 8], 1'),('je',hex(target+BASE+34)),
             ('push','esi'),('call','0x401ec0'),('add','esp, 4'),
             ('mov','eax, esi'),('pop','esi'),('ret','4')]:
        return offset


def member_releases(image,ins):
    """Slot zero releases a reference-counted member, then the base and optionally this."""
    require([ins(p) for p in (0x35f60f,0x35f611,0x35f613,0x35f615)]==[
        ('mov','edx, dword ptr [esi]'),('push','1'),('mov','ecx, esi'),
        ('call','dword ptr [edx]')],'changed member delete dispatch')
    entries={}
    for table,store,target,offset in [(0x640e2c,0x35fd2b,0x360eb0,8),
                                      (0x64fed8,0x4118c1,0x411bc0,40)]:
        require(ins(store)==('mov',f'dword ptr [esi], {table+BASE:#x}') and
                word(image.data,table)==target+BASE,'changed member release table')
        require(member_release_offset(image,table)==offset,'changed member release sequence')
        entries[target]=store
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


def sort_comparators(image,ins):
    """Check reviewed argument positions and caller cleanup at each sorter."""
    entries={}
    def check(va,m,s):
        require(ins(va-BASE)==(m,s),f'changed comparator path at {va:#x}')

    def registration(site,target,callee,index):
        check(site,'push',hex(target))
        pushes=1
        for pc,_,op,arg in image.md.disasm_lite(image.data[site-BASE+5:site-BASE+32],site+5):
            check(pc,op,arg)
            if op=='call':
                require(arg==hex(callee) and pushes==index,'changed comparator argument')
                entries.setdefault(target-BASE,site-BASE)
                return
            if op=='push':
                pushes+=1
            else:
                require(op in ('mov','lea','add') and not arg.startswith('esp,'),
                        'unexpected comparator setup')
        raise ValueError('missing comparator registration')

    for site,target in [(0x4169a9,0x416450),(0x458fe6,0x451fc0),(0x58a3a7,0x589900),
                        (0x599613,0x598830),(0x5c9b4b,0x5c9990)]:
        registration(site,target,0x605590,2)
    for site in (0x4574ea,0x45750b,0x457523):
        registration(site,0x44cd70,0x605590,2)
    for site in (0x607cbf,0x607d1a,0x607e1a,0x607e6f):
        registration(site,0x6029f0,0x605590,2)
    # The callback stays on the stack across an intervening two-argument call.
    for pc,m,s in [(0x5c7040,'push','0x5c60a0'),(0x5c7045,'push','edi'),
                   (0x5c7046,'push','2'),(0x5c7048,'call','0x559c90'),
                   (0x5c704d,'add','esp, 8'),(0x5c7050,'push','eax'),
                   (0x5c7051,'lea','ecx, [esp + 0x20]'),(0x5c7055,'call','0x605590')]:
        check(pc,m,s)
    entries[0x1c60a0]=0x1c7040
    for site in (0x859da7,0x859deb,0x859e23,0x859e5b,0x859e93,0x85c43a,0x85c462):
        registration(site,0x859800,0x8583d0,1)
    for site,target in [(0x68e56d,0x68dcc0),(0x6a047e,0x6a0240),(0x768471,0x767cb0),
                        (0x76a3c9,0x768540),(0x76a61f,0x768580)]:
        registration(site,target,0x963ef0,4)

    for pc,m,s in [(0x6055c5,'push','eax'),(0x6055c6,'push','ebp'),
                   (0x6055c7,'call','dword ptr [esp + 0x24]'),(0x6055cb,'add','esp, 8'),
                   (0x605644,'ret','8'),(0x858452,'push','eax'),(0x858456,'push','ecx'),
                   (0x858457,'call','dword ptr [esp + 0x2c]'),(0x85845f,'add','esp, 8'),
                   (0x963f88,'push','edi'),(0x963f89,'push','ebx'),
                   (0x963f8a,'call','dword ptr [esp + 0x128]'),(0x963f91,'add','esp, 8')]:
        check(pc,m,s)
    return entries


def reversed_collectors(image,ins):
    """Three two-slot stack adapters. Do not infer one long vtable from adjacency."""
    data=image.data
    require(ins(0x432425)==('call','dword ptr [edx + 4]'),'changed contact dispatch')
    require(ins(0x3e8e61)==('mov','edx, 0xa4d5c8'),'changed cast collector table')
    require(hashlib.sha256(data[0x428a60:0x428b62]).hexdigest()==
            '6d8d72956b23ed3361e40f483942225eb3360b2f70f87325f11e6e7b78cba0e9',
            'changed collector forwarding code')
    require(struct.unpack_from('<4I',data,0x64d650)==(0x80000000,)*3+(0,),'changed contact sign mask')
    entries={}
    for source,operand,table,release,target in (
        (0x3e8cd6,'0xa4d5c0',0x64d5c0,0x526d50,0x428a60),
        (0x3e8e79,'edx',0x64d5c8,0x526d50,0x428ad0),
        (0x3e8c93,'0xa4d5d0',0x64d5d0,0x52ba70,0x428b40)):
        require(ins(source)==('mov','dword ptr [esp + 0x10], '+operand) and
                struct.unpack_from('<2I',data,table)==(release,BASE+target),
                'changed stack collector store or slot')
        entries[target]=source
    return entries


def key_array_releases(image,ins):
    """Three indexed cleanup tables used when releasing animation keys."""
    for pc,reg,index,table,arg in (
            (0x381ed5,'eax','eax',0xb4a200,'edi'),
            (0x381eec,'ecx','ecx',0xb4a1e8,'eax'),
            (0x381f03,'ecx','edx',0xb4a1d0,'eax')):
        require(ins(pc)==('mov',f'{reg}, dword ptr [{index}*4 + {table:#x}]') and
                ins(pc+7)==('push',arg) and ins(pc+8)==('call',reg) and
                ins(pc+10)==('add','esp, 4'),'changed key release dispatch')
    entries={}
    for source,slot,target,size in (
            (0x2e95cb,0xb4a1d8,0x2efe30,16), (0x2ea85f,0xb4a1f0,0x2ea2c0,64),
            (0x2eb43b,0xb4a208,0x2eb140,36), (0x2ec44b,0xb4a210,0x2ec060,72),
            (0x2ecc0b,0xb4a1d4,0x2efa00,8),  (0x2ed41b,0xb4a204,0x2ec5d0,20),
            (0x2ee1cf,0xb4a1f4,0x2edd80,76), (0x2ef16b,0xb4a1dc,0x2eed90,28)):
        require(ins(source)==('mov',f'dword ptr [{slot:#x}], {BASE+target:#x}'),
                'changed key array release registration')
        # Null guard, count at array[-4], CRT destructor iterator, free header.
        code=(bytes.fromhex('8b44240485c0741f8b48fc568d70fc6810314600516a')+
              bytes([size,0x50,0xe8])+struct.pack('<i',0x560a9e-target-29)+
              bytes.fromhex('56e8')+struct.pack('<i',0x1ec0-target-35)+bytes.fromhex('83c4045ec3'))
        require(image.data[target:target+len(code)]==code,'changed key array release body')
        entries[target]=source
    return entries


def array_destructors(image,ins):
    """The CRT walks back by the stride and invokes argument four with ECX."""
    require(ins(0x560ac3)==('sub','dword ptr [ebp + 8], esi') and
            ins(0x560ac6)==('mov','ecx, dword ptr [ebp + 8]') and
            ins(0x560ac9)==('call','dword ptr [ebp + 0x14]'),'changed CRT array iterator')
    entries={}
    for p,target,count,stride in (
            (0x45db4b,0x1540,'1','4'), (0xbb9ed,0xbb3a0,'4','0x10'),
            (0x14cec6,0x14cd30,'2','0x10'), (0x14cfd8,0x14cd40,'2','0x10'),
            (0xac3dd,0xb1110,'2','0xc'), (0x1472ce,0x1470d0,'4','0x10'),
            (0x377ab9,0x3ddc30,'ecx','8'), (0x37e2f9,0x37e090,'ecx','0xc'),
            (0x547d49,0x547600,'edx','0x44')):
        args=[]
        for pc,_,op,s in image.md.disasm_lite(image.data[p:p+32],BASE+p):
            require(ins(pc-BASE)==(op,s),'changed argument boundary')
            if op=='call':
                require(s=='0x960a9e' and len(args)==4 and args[:3]==[hex(BASE+target),count,stride]
                        and args[3] in ('eax','edi','ebp'),'changed array destructor arguments')
                entries[target]=p
                break
            if op=='push':
                args.append(s)
            else:
                require((op=='lea' and s.startswith('eax, [')) or
                        (op=='mov' and 'ptr [esp + ' in s),'unverified array destructor setup')
        require(target in entries,'missing array destructor call')
    return entries


def havok_deleting(image,table):
    """Recognize slot zero only for three complete Havok release sequences."""
    if not inside(RDATA,table,8) or table%4:
        return
    entry=word(image.data,table)-BASE
    if entry%16 or not inside(TEXT,entry,96) or not inside(TEXT,word(image.data,table+4)-BASE):
        return
    ops=[]
    pcs=[]
    for pc,n,m,s in image.md.disasm_lite(image.data[entry:entry+96],entry+BASE):
        pcs.append(pc)
        ops.append((m,s))
        if m in ('ret','int3'):
            break
    if len(ops) not in (15,25,27):
        return
    size,vt=('eax','edx') if len(ops)>15 else ('edx','eax')
    category=ops[-7][1]
    if not re.fullmatch(r'(?:[1-9]|0x[0-9a-f]+)',category) or int(category,0)>0x3f:
        return
    if ops[-11:]!=[
            ('je',hex(pcs[-3])),('movzx',f'{size}, word ptr [esi + 4]'),
            ('mov','ecx, dword ptr [0xb49468]'),('mov',f'{vt}, dword ptr [ecx]'),
            ('push',category),('push',size),('push','esi'),('call',f'dword ptr [{vt} + 0x14]'),
            ('mov','eax, esi'),('pop','esi'),('ret','4')]:
        return
    prologue=[('push','esi'),('mov','esi, ecx')]
    flag=('test','byte ptr [esp + 8], 1')
    base=('mov','dword ptr [esi], 0xa01ce4')
    if ops[:-11]==[('test','byte ptr [esp + 4], 1'),*prologue,base]:
        kind='leaf'
    elif len(ops)==15:
        if (ops[:2]!=prologue or ops[3]!=flag or ops[2][0]!='call' or
                not re.fullmatch(r'0x[0-9a-f]+',ops[2][1]) or not inside(TEXT,int(ops[2][1],16)-BASE)):
            return
        kind='cleanup'
    else:
        done=hex(pcs[-13])
        nullable=len(ops)==27
        offset=ops[2][1]
        if not re.fullmatch(r'ecx, dword ptr \[esi \+ (?:8|0xc|0x10)\]',offset):
            return
        if ops[:-11]!=[*prologue,('mov',offset),*([('test','ecx, ecx')] if nullable else []),
                ('mov',f'dword ptr [esi], {table+BASE:#x}'),*([('je',done)] if nullable else []),
                ('cmp','word ptr [ecx + 4], 0'),('je',done),('dec','word ptr [ecx + 6]'),
                ('cmp','word ptr [ecx + 6], 0'),('jne',done),('mov','eax, dword ptr [ecx]'),
                ('push','1'),('call','dword ptr [eax]'),flag,base]:
            return
        kind='child'
    return dict(kind=kind,category=int(category,0),length=pcs[-1]+n-(entry+BASE))


def havok_releases_batch(image,seed,ins):
    digest=hashlib.sha256()
    entries={}
    for table,store in seed['tables']:
        t,p=int(table,16)-BASE,int(store,16)-BASE
        info=havok_deleting(image,t)
        require(info and ins(p)[0]=='mov' and re.fullmatch(
            r'dword ptr \[e\w\w\], '+hex(t+BASE),ins(p)[1]),'bad Havok release table')
        entry=word(image.data,t)-BASE
        require(entry not in entries,'duplicate Havok release')
        digest.update(struct.pack('<III',t,p,entry))
        digest.update(image.data[entry:entry+info['length']])
        entries[entry]=p
    require(entries and digest.hexdigest()==seed['sha256'],'Havok release batch changed')
    return entries


def vector_members(image,seed,ins):
    """MSVC vector construction. An optional unwind destructor precedes the constructor."""
    require([ins(p) for p in (0x562f7a,0x562f7d,0x562f7f,0x562f82)]==[
        ('mov','esi, dword ptr [ebp + 8]'),('mov','ecx, esi'),
        ('call','dword ptr [ebp + 0x14]'),('add','esi, dword ptr [ebp + 0xc]')],
        'changed vector dispatch')
    entries={}
    digest=hashlib.sha256()
    groups=[(0x0bc83b,0x0bc84c,[(0x0bc5e0,8)]),
            (0x15f627,0x15f63a,[(0x15f440,160),(0x15f410,26)]),
            (0x1967df,0x1967f0,[(0x196700,163)]),
            (0x369d56,0x369d64,[(0x368db0,13)]),
            (0x397b52,0x397b60,[(0x397940,8)]),
            (0x3b4129,0x3b413c,[(0x3b3f00,147),(0x3b3ed0,29)]),
            (0x548109,0x548117,[(0x5475e0,20)])]
    for start,call,group in groups:
        require(ins(call)==('call','0x962f5b'),'changed vector helper')
        digest.update(image.data[start:call+5])
        for i,(target,size) in enumerate(group):
            site=start+5*i
            require(ins(site)==('push',hex(BASE+target)),'changed vector member')
            body=image.data[target:target+size]
            require(body[-1:]==b'\xc3','changed vector member return')
            digest.update(body)
            entries[target]=site
    require(digest.hexdigest()==seed['sha256'],'changed vector sites or members')
    return entries


def record_iterator(image,ins):
    """The wrapper passes one callback as the iterator's third cdecl argument."""
    require([ins(p) for p in (0x427c50,0x427c54,0x427c58,0x427c5d,0x427c5e,0x427c5f,
                              0x427c64,0x427840,0x427841)]==[
        ('mov','eax, dword ptr [esp + 8]'),('mov','ecx, dword ptr [esp + 4]'),
        ('push','0x826f40'),('push','eax'),('push','ecx'),('call','0x827840'),
        ('add','esp, 0xc'),('push','ebp'),('mov','ebp, esp')],'changed record iterator')
    for pc in (0x4279b7,0x4279f9):
        require([ins(pc+i) for i in (0,3,6)]==[
            ('call','dword ptr [ebp + 0x10]'),('add','esp, 0xc'),('mov','esi, eax')],
            'changed record callback dispatch')
    require(hashlib.sha256(image.data[0x426f40:0x426fa5]).hexdigest()==
            '0ac34990ede55bdd6ece908d5365dc265ac8432c168d63ed9d4b23406491a5c9',
            'changed record advance or handler call')
    return {0x426f40:0x427c58}


def scene_slots(image,rows,ins):
    """Verify explicitly reviewed non-RTTI tables, including their end boundaries."""
    from tools.analyze.nif import stream_slots
    nif={0x63ae20:'NiMaterialProperty',0x63dd68:'NiStringExtraData',
         0x640d68:'NiFloatInterpolator',0x6429e0:'NiPathInterpolator',0x643d00:'NiBoolInterpolator'}
    digest=hashlib.sha256()
    entries={}
    previous=0
    for table,source,size,slots in rows:
        t,p=int(table,16),int(source,16)
        require(t>previous and inside(RDATA,t,4*(size+1)) and slots and
                slots==sorted(set(slots)) and 0<=slots[0]<=slots[-1]<size,'invalid scene slots')
        previous=t
        receiver='eax' if t==0x640288 else 'esi'
        require(ins(p)==('mov',f'dword ptr [{receiver}], {t+BASE:#x}'),'changed scene table store')
        end=t+size*4
        # The adjacent ray visitor has its own verified vptr store.
        if t==0x640288:
            require(end==0x6402b8 and ins(0x34c6f8)==('mov','dword ptr [esp + 0x14], 0xa402b8'),
                    'bad ray visitor boundary')
        else:
            require(not inside(TEXT,word(image.data,end)-BASE),'unbounded scene table')
        methods=[word(image.data,t+4*i)-BASE for i in range(size)]
        require(all(m%16==0 and inside(TEXT,m,16) for m in methods),'invalid scene method')
        digest.update(struct.pack('<IIII',t,p,size,len(slots)))
        digest.update(image.data[t:end+4])
        for slot in slots:
            target=methods[slot]
            if t in nif:
                stream_slots(image,ins,{target:nif[t]},slot)
            digest.update(struct.pack('<I',slot))
            digest.update(image.data[target:target+16])
            entries.setdefault(target,p)
    return entries,digest.hexdigest()


def shader_property_slots(image,rows,ins):
    from tools.analyze.renderer import verify_ni_type
    entries,digest=scene_slots(image,rows,ins)
    require([ins(p) for p in (0x45d1e5,0x45d1e6,0x45d1e7,0x45d1e8,0x45d1f2,0x45d1f5)]==[
        ('push','eax'),('push','ecx'),('push','esi'),('mov','ecx, ebp'),
        ('call','dword ptr [edx + 0x5c]'),('test','eax, eax')],'changed shader pass call')
    classes=[
        ('BSShaderLightingProperty',0x5dce70,0x4804a0,0x488460),
        ('BSShaderProperty',0x5dcf10,0x488450,0x488460),
        ('ParticleShaderProperty',0x5dcf60,0x48b4d0,0x48b670),
        ('BoltShaderProperty',0x5dd140,0x498240,0x498bd0),
        ('WaterShaderProperty',0x5dd550,0x5054d0,0x505620),
        ('GeometryDecalShaderProperty',0x5dd590,0x50b7d0,0x50b890)]
    require(len(rows)==len(classes),'missing shader property')
    for (table,_,size,slots),(name,init,getter,render) in zip(rows,classes):
        t=int(table,16)
        require(size==26 and {1,23}.issubset(slots) and
                [word(image.data,t+4*i)-BASE for i in (1,23)]==[getter,render],
                'wrong shader property slot')
        verify_ni_type(image,name,ins,init,getter)
    return entries,digest


def map_releases(image,rows,ins):
    """Map base destructor clears buckets, frees their storage and optionally this."""
    require(ins(0x460f12)==('call','dword ptr [eax + 0x10]') and
            ins(0x460f1a)==('call','dword ptr [edx + 0x18]') and
            ins(0x460f2f)==('mov','dword ptr [esi + 0xc], 0'),'changed map clear')
    entries={}
    previous=0
    for table,store,entry in rows:
        t,p,q=(int(addr,16) for addr in (table,store,entry))
        require(t>previous and inside(RDATA,t,28) and inside(TEXT,q,49) and q%16==0 and
                [word(image.data,t+i) for i in (0,16,24)]==[q+BASE,0x465800,0x961362],
                'changed map table')
        previous=t
        op,arg=ins(p)
        require(op=='mov' and re.fullmatch(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], '+hex(t+BASE),arg),
                'changed map store')
        ops=[(m,s) for _,_,m,s in image.md.disasm_lite(image.data[q:q+49],q+BASE)]
        require(ops==[('push','esi'),('mov','esi, ecx'),('mov',f'dword ptr [esi], {t+BASE:#x}'),
            ('call','0x860ee0'),('mov','eax, dword ptr [esi + 8]'),('push','eax'),('call','0x401ec0'),
            ('mov','al, byte ptr [esp + 0xc]'),('add','esp, 4'),('test','al, 1'),
            ('je',hex(BASE+q+43)),('push','esi'),('call','0x401ec0'),('add','esp, 4'),
            ('mov','eax, esi'),('pop','esi'),('ret','4')],'changed map destructor')
        entries[q]=p
    return entries


def ni_type_slots(image,rows,ins):
    """Bind slot one to a CRT-initialized NiRTTI descriptor, never by proximity alone."""
    from tools.analyze.renderer import verify_ni_type,verify_destructor
    require([ins(p) for p in (0x2cc2bc,0x2cc2be,0x2cc2c0,0x2cc2c3,0x2cc2c7)]==[
        ('mov','eax, dword ptr [esi]'),('mov','ecx, esi'),('call','dword ptr [eax + 4]'),
        ('test','eax, eax'),('cmp','eax, 0xb49304')],'changed light type check')
    previous=0
    entries={}
    for name,table,store,init,getter,deletion in rows:
        t,p,i,g=(int(v,16) for v in (table,store,init,getter))
        require(t>previous and inside(RDATA,t,8) and g%16==0 and word(image.data,t+4)==BASE+g,
                'changed Ni type slots')
        previous=t
        op,arg=ins(p)
        require(op=='mov' and re.fullmatch(r'dword ptr \[e\w\w\], '+hex(t+BASE),arg),
                'changed Ni table store')
        desc=verify_ni_type(image,name,ins,i,g)
        if name=='NiLight':
            require(desc==0xb49304,'wrong NiLight descriptor')
        entries[g]=p
        if deletion:
            inherited=isinstance(deletion,list)
            q=int(deletion[0] if inherited else deletion,16)
            require(q%16==0 and word(image.data,t)==BASE+q,'changed Ni deletion slot')
            if inherited:
                from tools.analyze.renderer import deleting_destructor as scalar_cleanup
                thunk,base,site,parent=(int(v,16) for v in deletion[1:])
                require(scalar_cleanup(image,q)==thunk and inside(RDATA,parent,8) and parent!=t and
                        image.data[thunk]==0xe9 and
                        thunk+5+struct.unpack_from('<i',image.data,thunk+1)[0]==base and
                        ins(base)==('push','-1') and 0<site-base<64 and ins(site)[0]=='mov' and
                        re.fullmatch(r'dword ptr \[e[sd]i\], '+hex(BASE+parent),ins(site)[1]),
                        'changed inherited Ni cleanup')
                if name=='bhkCharControllerShape':
                    require([ins(r) for r in (0x32de7e,0x32de80,0x32de82,0x32de84)]==[
                        ('mov','edx, dword ptr [edi]'),('push','1'),('mov','ecx, edi'),
                        ('call','dword ptr [edx]')],'changed controller release')
            else:
                verify_destructor(image,q,BASE+t)
            entries[q]=p
    return entries


def scene_releases(image,rows,ins):
    from tools.analyze.renderer import verify_destructor,verify_ni_type
    require([ins(p) for p in (0x31d0d6,0x31d0d8,0x31d0da,0x31d0dc)]==[
        ('mov','eax, dword ptr [edi]'),('push','1'),('mov','ecx, edi'),
        ('call','dword ptr [eax]')],'bad scene release dispatch')
    verify_ni_type(image,'bhkAvoidBox',ins,0x5ca7b0,0x304e00)
    entries={}
    previous=0
    for table,store,target,kind in rows:
        t,p,q=(int(x,16) for x in (table,store,target))
        require(t>previous and inside(RDATA,t,4) and q%16==0 and
                word(image.data,t)==q+BASE and q not in entries,'changed scene release table')
        previous=t
        op,arg=ins(p)
        require(op=='mov' and re.fullmatch(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], '+hex(t+BASE),arg),
                'changed scene release store')
        if kind=='crt':
            verify_destructor(image,q,t+BASE)
        elif kind=='five-references':
            # The one-slot derived vptr is installed only by the constructor.
            # Cleanup restores the shared base after dropping the five fields.
            require((t,p,q)==(0x658b58,0x4615ea,0x462ee0) and
                    word(image.data,t+4)==0x863050 and
                    ins(0x4615db)==('mov','dword ptr [esi], 0x9fba10') and
                    image.data[0x462ee3:0x462ee8]==bytes.fromhex('e818000000') and
                    image.data[0x462fd7:0x462fdd]==bytes.fromhex('c70710ba9f00') and
                    hashlib.sha256(image.data[0x4615d0:0x461604]).hexdigest()==
                    'b99413fa815edc13b29921937950e44fb563d9142f636aaf7e50423b4388ba04' and
                    hashlib.sha256(image.data[q:0x462ff1]).hexdigest()==
                    '296d01195973ce1bd901889a5dfdf1e997644596bd75d923e78fd0dcf43e99e1',
                    'changed five-reference cleanup')
        elif kind=='reference-array':
            # The mapped non-deleting form has the same vptr, element
            # release and CRT iterator as this inlined deleting variant.
            require((t,p,q)==(0x63af8c,0x301755,0x301c70) and
                    [ins(r) for r in (0x301750,0x301764,0x30176a,0x30176d,0x301773)]==[
                        ('mov','eax, dword ptr [ecx + 4]'),('push','0x6d1500'),('push','4'),
                        ('call','0x960a9e'),('call','0x401ec0')] and
                    hashlib.sha256(image.data[q:q+69]).hexdigest()==
                    '47ab9e4b9239201096386cbcd2be7798bc19e3fa97e1e90e0a127ef47be88be5',
                    'changed reference array deleting destructor')
        else:
            require(kind=='aligned' and inside(TEXT,q,44),'invalid scene release kind')
            body=image.data[q:q+44]
            cleanup=q+8+int.from_bytes(body[4:8],'little',signed=True)
            require(inside(TEXT,cleanup,64) and
                [(m,s) for _,_,m,s in image.md.disasm_lite(body,q+BASE)]==[
                    ('push','esi'),('mov','esi, ecx'),('call',hex(BASE+cleanup)),
                    ('test','byte ptr [esp + 8], 1'),('je',hex(BASE+q+38)),
                    ('test','esi, esi'),('je',hex(BASE+q+38)),('movzx','eax, byte ptr [esi - 1]'),
                    ('mov','ecx, esi'),('sub','ecx, eax'),('push','ecx'),('mov','ecx, 0xaae940'),
                    ('call','0x401dd0'),('mov','eax, esi'),('pop','esi'),('ret','4')],
                'changed aligned release')
            for _,_,m,s in image.md.disasm_lite(image.data[cleanup:cleanup+64],cleanup+BASE):
                if m in ('ret','call','int3') or m.startswith('j'):
                    break
                if m=='mov' and s in (f'dword ptr [esi], {t+BASE:#x}',f'dword ptr [ecx], {t+BASE:#x}'):
                    entries[q]=p
                    break
            require(q in entries,'missing aligned table restore')
        entries[q]=p
    return entries


def restored_table_slots(image,rows,ins):
    """Require independent construction, destruction and table-boundary evidence."""
    from tools.analyze.renderer import verify_destructor, deleting_destructor as cleanup
    data=image.data
    digest=hashlib.sha256()
    entries={}
    previous_end=0

    def store(p,t):
        op,arg=ins(p)
        require(op=='mov' and re.fullmatch(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], '+hex(t+BASE),arg),
                'missing restored table store')
        size=next(image.md.disasm_lite(data[p:p+15],p+BASE))[1]
        digest.update(struct.pack('<I',p))
        digest.update(data[p:p+size])

    for table,source,count,slots,fence in rows:
        t,p=int(table,16),int(source,16)
        require(t>=previous_end and not t%4 and 2<=count<=256 and inside(RDATA,t,4*(count+1)) and
                slots and slots==sorted(set(slots)) and 0<slots[0]<=slots[-1]<count,
                'invalid restored table range')
        previous_end=end=t+count*4
        store(p,t)
        if inside(TEXT,word(data,end)-BASE):
            require(fence,'unbounded restored table')
            store(int(fence,16),end)
        else:
            require(fence is None,'unexpected table fence')
        methods=[word(data,t+i*4)-BASE for i in range(count)]
        require(all(not q%16 and inside(TEXT,q,16) for q in methods),'invalid restored table method')
        verify_destructor(image,methods[0],BASE+t)
        start=cleanup(image,methods[0])
        require(not start<=p<start+64,'store repeats destructor evidence')
        digest.update(struct.pack('<III',t,count,len(slots)))
        digest.update(data[t:end+4])
        for i in slots:
            q=methods[i]
            digest.update(struct.pack('<I',i))
            digest.update(data[q:q+16])
            entries.setdefault(q,p)
    return entries,digest.hexdigest()
