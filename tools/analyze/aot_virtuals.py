"""Verify reviewed x86 virtual slots against mapped vptr stores and MSVC RTTI."""
import hashlib
import re
import struct

from tools.analyze.evidence import vtable
from tools.analyze.pe import BASE, require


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
