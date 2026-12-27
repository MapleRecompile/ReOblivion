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
