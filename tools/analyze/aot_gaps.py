"""Read-only AOT coverage audit against the current post-window dispatch map.

All report addresses are guest VAs. A table or immediate is a lead, never
permission to emit a new entry. Keep large candidate sets under analysis/.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re
import subprocess
import time

from tools.analyze import pe
from tools.analyze.evidence import BASE, TEXT, RDATA, JUMP, inside, switch, vtable, word

va=lambda r:pe.hx(BASE+r)
number=lambda x:int(x,0) if isinstance(x,str) else x
# Prefilter only. Decode from known block starts before accepting hits.
PUSH=re.compile(rb'\x68...[\x00]',re.S)
STORE=re.compile(rb'\xc7[\x00-\x07\x40-\x47\x80-\x87]',re.S)
VPTR=re.compile(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], (0x[0-9a-f]+)')
STACK=re.compile(r'(e\w\w), dword ptr \[esp \+ (0x[0-9a-f]+|\d+)\]')


def checked(source,manifest,name):
    data=(source/name).read_bytes()
    pe.require(hashlib.sha256(data).hexdigest()==manifest['files'][name],f'stale {name}')
    return json.loads(data)


def blocks(mapping):
    return {int(k,16):(int(v['endRva'],16),v['exit'],tuple(int(x,16) for x in v['targets']))
            for k,v in mapping.items()}


def decode(image,start,end):
    return [(p-BASE,m,s) for p,_,m,s in image.md.disasm_lite(image.data[start:end],BASE+start)]


def local_walk(rows,start,limit=64):
    # Follow control flow within one callee. At a call follow only its
    # continuation. Do not borrow an indirect site from a nested helper.
    seen=set()
    work=[start]
    for pc in work:
        if pc not in rows or pc in seen:
            continue
        seen.add(pc)
        yield pc
        if len(seen)>=limit:
            break
        end,kind,edges=rows[pc]
        if kind.endswith('call'):
            if end in edges:
                work.append(end)
        else:
            work.extend(edges)


def guarded_switch(image,ops):
    # MSVC schedules register saves and stores between the unsigned CMP
    # and JA. Only skip instructions preserving both EFLAGS and the index.
    # VideoMenu saves EBX after mapping the bounded index to a byte.
    # Ignore only the register save in the proof, never in guest execution.
    if len(ops)>=3 and ops[-3][1]=='movzx' and ops[-2][1:]==('push','ebx'):
        ops=[*ops[:-2],ops[-1]]
    branch=len(ops)-(3 if len(ops)>=2 and ops[-2][1]=='movzx' else 2)
    # A bounded selector may save callee registers after the range test.
    # Retain every original address for the exporter's incoming-edge audit.
    selector=branch+1
    while branch>0 and selector-branch<=4 and ops[branch][1]=='push' and ops[branch][2] in ('ebx','ebp','esi','edi'):
        branch-=1
    if branch<1 or ops[branch][1] not in ('ja','jae'):
        return
    for i in range(branch-1,max(-1,branch-6),-1):
        if ops[i][1]!='cmp':
            continue
        reg=ops[i][2].split(',')[0]
        if reg=='esp' or ops[-1][0]-ops[i][0]>40:
            return
        for _,op,arg in ops[i+1:branch]:
            dst=arg.split(',')[0]
            # MSVC can pop the x87 stack between CMP and JA. This exact
            # register form leaves both the integer index and EFLAGS intact.
            # A scheduled x87 load from a static float also preserves
            # integer flags and the index. Keep the load in the guest block.
            if op=='fld' and (addr:=re.fullmatch(r'dword ptr \[(0x[0-9a-f]+)\]',arg)) and inside(
                    RDATA,int(addr[1],16)-BASE,4):
                continue
            if (op,arg)==('fstp','st(0)'):
                continue
            if op=='mov' and dst.startswith(('dword ptr [','word ptr [','byte ptr [')):
                continue
            # MOV BL,1 at 005D5A1C sets an audio selector flag. A write to
            # AL, AH or AX would instead corrupt the bounded EAX index.
            if op=='mov' and re.fullmatch('[abcd][lhx]|[sd]i|bp',dst):
                parent='e'+(dst[0]+'x' if dst[0] in 'abcd' and dst!='bp' else dst)
                if parent==reg:
                    return
                continue
            if op not in ('mov','push','pop') or not re.fullmatch('e[abcd]x|e[sd]i|ebp',dst):
                return
            if op!='push' and dst==reg:
                return
        return switch(image.data,[ops[i],ops[branch],*ops[selector:]],lambda _:False)


def callback_source(image,rows,keys,start,ops):
    # Review candidates only. Follow forward edges within a small window
    # backwards, including diamonds that merge at the indirect call. Do not
    # infer preservation across other calls, aliases, or implicit outputs.
    pc,_,reg=ops[-1]
    absolute=r'dword ptr \[(0x[0-9a-f]+)\]'
    if match:=re.fullmatch(absolute,reg):
        return int(match[1],16),pc
    if not re.fullmatch('e[abcd]x|e[sd]i|ebp',reg):
        return
    aliases={reg}
    if reg[1] in 'abcd' and reg.endswith('x'):
        aliases.update((reg[1:],reg[1]+'l',reg[1]+'h'))
    else:
        aliases.add(reg[1:])
    def scan(tail):
        for addr,m,arg in reversed(tail):
            if pc-addr>128:
                return False
            if m=='mov' and (match:=re.fullmatch(reg+', '+absolute,arg)):
                return int(match[1],16),addr
            if m=='pop' and arg not in aliases and re.fullmatch('e[abcd]x|e[sd]i|ebp',arg):
                continue
            if m in ('test','cmp','push','nop'):
                continue
            if m not in ('mov','lea','shr','shl','and','or','add','sub','xor','movzx') or arg.split(',')[0] in aliases:
                return False
        return True

    local=scan(ops[:-1])
    if local is not True:
        return local or None
    parents=defaultdict(list)
    for prev in keys[bisect_right(keys,pc-129):bisect_right(keys,start-1)]:
        end,kind,edges=rows[prev]
        if kind not in ('branch','jump','fallthrough'):
            continue
        for target in edges:
            if end<=target<=start:
                parents[target].append(prev)
    found=[]
    seen=set()
    work=[start]
    for block in work:
        for prev in parents[block]:
            if prev in seen:
                continue
            seen.add(prev)
            if len(seen)>24:
                return
            end,kind,_=rows[prev]
            tail=decode(image,prev,end)
            # LOOP also branches, but decrements ECX on both paths.
            if not tail or (kind!='fallthrough' and not tail[-1][1].startswith('j')):
                continue
            result=scan(tail if kind=='fallthrough' else tail[:-1])
            if result is True:
                work.append(prev)
            elif result:
                found.append(result)
    # Multiple definitions of the same slot (e.g. loop reloads) agree.
    # Report the closest load. Conflicting slots require manual inspection.
    if found and len({slot for slot,_ in found})==1:
        return max(found,key=lambda pair:pair[1])


def global_setter(image,rows,callee):
    """Resolve simple mov-only stack argument setters, without calling them."""
    if callee not in rows:
        return {}
    end,kind,_=rows[callee]
    if kind!='return' or end-callee>64:
        return {}
    ops=decode(image,callee,end)
    if not ops or ops[-1][1]!='ret':
        return {}
    regs={}
    slots={}
    for pc,m,s in ops[:-1]:
        if m!='mov':
            return {}
        if load:=STACK.fullmatch(s):
            reg=load[1]
            offset=int(load[2],0)
            if reg=='esp' or offset%4 or not 4<=offset<=32:
                return {}
            regs[reg]=offset//4
        elif store:=re.fullmatch(r'dword ptr \[(0x[0-9a-f]+)\], (e\w\w)',s):
            slot=int(store[1],16)
            if store[2] not in regs or slot%4 or slot in slots:
                return {}
            slots[slot]=(regs[store[2]],pc)
        else:
            return {}
    return slots


def resource_callbacks(data,ops):
    """Find a possible delayed callback beside a literal resource path.

    Retain already lifted siblings as controls. Restrict argument indexing
    to an uninterrupted suffix with only pushes and register setup.
    """
    if len(ops)<3 or ops[-1][1]!='call' or not ops[-1][2].startswith('0x'):
        return
    args=[]
    for pc,m,s in reversed(ops[:-1]):
        if m in ('mov','lea','add') and re.match(r'^e(?:[abcd]x|si|di|bp), ',s):
            continue
        if m!='push':
            break
        args.append(int(s,16) if s.startswith('0x') else None)
        if len(args)<2 or not args[-1] or not args[-2]:
            continue
        target,path=args[-1]-BASE,args[-2]-BASE
        if target%16 or not inside(TEXT,target) or not inside(RDATA,path):
            continue
        end=data.find(b'\0',path,min(path+260,RDATA[1]))
        if end<=path:
            continue
        match=re.fullmatch(rb'[ -~]+\.(xml|dds|nif|wav)',data[path:end],re.I)
        if match:
            yield (int(ops[-1][2],16),len(args),match[1].lower().decode()),(pc,target,path)


# The locked image places labels and constants directly after some tables.
# Compare at the slot address, never blacklist the VA formed by those bytes.
TABLE_ENDS={
    0x5f238c: b'..\\\0', 0x5fb750: b'MAL\0', 0x6288b0: b'+%i\0levelup_template\0',
    0x638858: b'vsh\0', 0x638888: b'pso\0vso\0Attempting to Retrieve',
    0x63d1ac: bytes.fromhex('000080000ad723bc0000000085eb51b8'),
    0x63f7a4: b'FRN\0', 0x6407b4: b'BBX\0',
    0x641cd8: b'Vel\0Pos\0bhkCharacterProxy\0', 0x644a2c: b'Tau\0DAMPING\0',
}


def table_runs(image,sites):
    """Split contiguous code pointers even when a neighbor has no lifted store."""
    from tools.analyze.renderer import verify_destructor
    data=image.data
    for start in sorted(sites):
        table=start
        slots=[]
        for i in range(512):
            addr=start+4*i
            if (i and addr in sites) or not inside(RDATA,addr,4):
                break
            if addr in TABLE_ENDS and data.startswith(TABLE_ENDS[addr],addr):
                break
            target=word(data,addr)-BASE
            if not inside(TEXT,target):
                break
            # A wrapper alone could be a shared method. Its cleanup must
            # restore this exact table before transferring control.
            if i and target%16==0 and data[target:target+1]==b'\x56':
                try:
                    verify_destructor(image,target,addr+BASE)
                except ValueError:
                    pass
                else:
                    yield table,slots
                    table,slots=addr,[]
            slots.append(target)
        if slots:
            yield table,slots


def key_callbacks(image,rows,ops,status):
    """1.0.228 animation keys. Match stride and registration stores at one common index."""
    stride=[(int(m[1],16)-0xb4a2f0,number(m[2])) for _,op,s in ops if op=='mov' and
            (m:=re.fullmatch(r'byte ptr \[(0x[0-9a-f]+)\], (0x[0-9a-f]+|[0-9]+)',s))]
    stride=[s for s in stride if 0<=s[0]<36]
    if len(stride)!=1:
        return
    index,size=stride[0]
    if not 1<=size<=128:
        return
    group,key=divmod(index,6)
    bases={0xb49f00+i*0x90 for i in range(7)}|{0xb4a318+i*0x90 for i in range(5)}
    stores=[]
    for pc,op,s in ops:
        m=re.fullmatch(r'dword ptr \[(0x[0-9a-f]+)\], (0x[0-9a-f]+)',s)
        if op=='mov' and m:
            base=int(m[1],16)-index*4
            if base in bases:
                stores.append((pc,base,int(m[2],16)-BASE))
    if not {0xb49f90,0xb4a260,0xb4a438,0xb4a4c8}<={base for _,base,_ in stores}:
        return
    # Some registrations delegate the last seven stores. Only infer the
    # destination if the two constant arguments and full index math match.
    if ops[-1][1]=='call' and ops[-1][2].startswith('0x'):
        helper=number(ops[-1][2])-BASE
        if helper in rows and rows[helper][1]=='return' and rows[helper][0]-helper==88 and (
                [(m,s) for _,m,s in ops[:2]]==[('push',str(key)),('push',str(group))] and
                all(m=='mov' and s.startswith(('byte ptr [0x','dword ptr [0x')) for _,m,s in ops[2:-1])):
            body=decode(image,helper,rows[helper][0])
            if [(m,s) for _,m,s in body[:5]]==[
                    ('mov','eax, dword ptr [esp + 4]'),('mov','ecx, dword ptr [esp + 8]'),
                    ('lea','eax, [eax + eax*2]'),('lea','eax, [ecx + eax*2]'),('shl','eax, 2')]:
                for pc,op,s in body[5:]:
                    m=re.fullmatch(r'dword ptr \[eax \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+)',s)
                    if op!='mov' or not m or int(m[1],16) not in bases:
                        break
                    stores.append((pc,int(m[1],16),int(m[2],16)-BASE))
    return dict(group=group,key=key,stride=size,entries=[
        dict(site=va(pc),slot=pe.hx(base+4*index),target=va(target),status=status(target))
        for pc,base,target in stores if inside(TEXT,target)])


def indirect_coverage(rows,indirect,traces,host,status,slots,*,synthetic=False):
    """Join exact single-step edges separately from ambiguous stop hints."""
    digest=host.get('wasmSha256')
    by_block={number(r['block']):r for r in indirect}
    calls={rows[b-BASE][0]+BASE:r for b,r in by_block.items() if r['op']=='call'}
    pairs=Counter()
    hints=set()
    overflow=False
    for trace in traces:
        source=trace.get('build',trace)
        if (not digest or source.get('wasmSha256')!=digest or
                bool(source.get('synthetic'))!=synthetic or
                source.get('supplementSha256',host.get('supplementSha256'))!=host.get('supplementSha256')):
            continue
        sample=source.get('indirectEdges',{})
        overflow |= bool(sample.get('overflow'))
        for edge in sample.get('edges',[]):
            # trace.mjs prints large integers, including counts, as hex.
            block,site,pc,hits=(number(edge.get(k)) for k in ('block','site','target','hits'))
            row=by_block.get(block)
            if (row and number(row['site'])==site and type(pc) is int and
                    inside(TEXT,pc-BASE) and type(hits) is int and hits>0):
                pairs[block,pc]+=hits
        stop=trace.get('stop',trace)
        if stop.get('reason')!='unmapped':
            continue
        target=number(stop['pc'])
        stack=trace.get('stack') or [None]
        ret=number(stop.get('returnPC',stack[0]))
        if ret in calls:
            hints.add((target,'return',calls[ret]['site']))
        for c in stop.get('candidates',trace.get('indirect',[])) or []:
            base,offset=number(c.get('base')),number(c.get('offset'))
            if (type(offset) is int and not offset%4 and
                    slots.get((base,offset))==target):
                hints.add((target,'table',f'{pe.hx(base)}[{offset//4}]'))
    edges=[dict(**by_block[b],target=pe.hx(pc),hits=n,status=status(pc-BASE))
           for (b,pc),n in sorted(pairs.items())]
    return dict(edges=edges,overflow=overflow,sites=len({b for b,_ in pairs}),
                hints=[dict(target=pe.hx(t),kind=k,source=s,status=status(t-BASE))
                       for t,k,s in sorted(hints)])


def audit(image,rows,stops,host,traces=(),focus=()):
    keys=sorted(rows)
    observed=set()
    returns=set()
    tables=defaultdict(set)
    slots_seen={}
    context=set()
    for trace in traces:
        event=trace.get('stop',trace)
        if event.get('reason')=='unmapped':
            observed.add(number(event['pc'])-BASE)
            for c in event.get('candidates',trace.get('indirect',[])) or []:
                if 'base' in c and 'offset' in c:
                    tables[number(c['base'])-BASE].add((number(c['offset']),number(event['pc'])))
        stack=trace.get('stack') or []
        ret=event.get('returnPC',stack[0] if stack else None)
        if ret is not None:
            returns.add(number(ret)-BASE)
    def owner(p):
        i=bisect_right(keys,p)-1
        if i>=0 and p<rows[keys[i]][0]:
            return keys[i]
    def status(p):
        if p in rows:
            return 'mapped'
        if not inside(TEXT,p):
            return 'outside'
        return 'inside-block' if owner(p) is not None else 'missing'
    context.update(owner(addr) for addr in focus)
    # The recorded return PC can locate the dispatcher even if the target
    # was fixed by a newer build. No trace is required for the global scan.
    for addr in returns:
        p=owner(addr-1)
        if p is not None and rows[p][0]==addr and rows[p][1].endswith('call'):
            context.add(p)
    counts=Counter()
    missing_direct=[]
    indirect=[]
    imports=defaultdict(list)
    sites=defaultdict(set)
    callbacks=[]
    key_groups=[]
    resources=defaultdict(list)
    setters={}
    forwarded={}
    stores=defaultdict(set)
    loads=defaultdict(list)
    switches=[]
    for start,(end,kind,edges) in rows.items():
        counts[kind]+=1
        for p in edges:
            if p not in rows:
                missing_direct.append(dict(block=va(start),target=va(p),status=status(p)))
        raw=image.data[start:end]
        if kind.startswith('iat-') and len(raw)>=6 and raw[-6:-4] in (b'\xff\x15',b'\xff\x25'):
            imports[word(image.data,end-4)-BASE].append(va(end-6))
        indirect_site=kind in ('indirect-call','indirect-jump')
        push=kind in ('call','iat-call') and PUSH.search(raw)
        if not indirect_site and not push and not STORE.search(raw):
            continue
        ops=decode(image,start,end)
        if not ops:
            continue
        if b'\xc6\x05' in raw and (registration:=key_callbacks(image,rows,ops,status)):
            key_groups.append(registration)
        if push and kind=='call':
            for group,entry in resource_callbacks(image.data,ops):
                resources[group].append(entry)
            if edges:
                callee=edges[0]
                if callee not in setters:
                    setters[callee]=global_setter(image,rows,callee)
                for slot,(arg,store) in setters[callee].items():
                    # Only accept uninterrupted 32-bit pushes up to the
                    # direct call. A mapped argument is already covered.
                    setup=ops[-1-arg:-1]
                    if len(setup)!=arg or any(m!='push' or not re.fullmatch(
                            r'0x[0-9a-f]+|-?\d+|e\w\w|dword ptr \[.+\]',s) for _,m,s in setup):
                        continue
                    pc,_,literal=setup[0]
                    if not literal.startswith('0x'):
                        continue
                    addr=int(literal,16)-BASE
                    if inside(TEXT,addr) and addr%16==0 and addr not in rows:
                        stores[slot].add((pc,addr))
                        forwarded[pc]=dict(setter=va(callee),store=va(store),argument=arg)
        for pc,m,s in ops:
            if m=='mov' and (match:=VPTR.fullmatch(s)):
                addr=int(match[1],16)-BASE
                if addr%4==0 and inside(RDATA,addr,4) and inside(TEXT,word(image.data,addr)-BASE):
                    sites[addr].add(pc)
            if m=='mov' and (match:=re.fullmatch(r'dword ptr \[(0x[0-9a-f]+)\], (0x[0-9a-f]+)',s)):
                slot,addr=int(match[1],16),int(match[2],16)-BASE
                if slot%4==0 and inside(TEXT,addr) and addr%16==0 and addr not in rows:
                    stores[slot].add((pc,addr))
            if push and m=='push' and s.startswith('0x'):
                addr=int(s,16)-BASE
                if inside(TEXT,addr) and addr%16==0 and addr not in rows:
                    callbacks.append((pc,addr,edges[0] if kind=='call' and edges else None))
        if not indirect_site:
            continue
        pc,m,s=ops[-1]
        if m=='call' and (source:=callback_source(image,rows,keys,start,ops)):
            slot,load=source
            loads[slot].append((load,pc))
        indirect.append(dict(block=va(start),site=va(pc),op=m,operand=s))
        if m!='jmp' or not JUMP.fullmatch(s):
            continue
        prev=owner(start-1)
        if prev is not None and rows[prev][0]==start and start in rows[prev][2]:
            ops=decode(image,prev,start)+ops
        found=guarded_switch(image,ops)
        if found:
            gaps=sorted(set(found['targets'])-rows.keys())
            switches.append(dict(site=va(pc),guard=va(found['guard']),table=va(found['table']),
                                 count=found['count'],missing=[va(p) for p in gaps],
                                 split=[va(p) for p in gaps if status(p)=='inside-block']))
    resource_groups=[dict(callee=pe.hx(callee),argument=arg,extension=ext,
        entries=[dict(site=va(pc),target=va(target),pathVA=va(path),status=status(target),
                      observed=target in observed) for pc,target,path in sorted(group)])
        for (callee,arg,ext),group in sorted(resources.items())
        if any(target not in rows or target in observed for _,target,_ in group)]
    globals_found=[dict(slot=pe.hx(slot),
        entries=[dict(site=va(p),target=va(t),status=status(t),**forwarded.get(p,{}))
                 for p,t in sorted(stores[slot])],
        calls=[dict(load=va(p),site=va(t)) for p,t in sorted(loads[slot])])
        for slot in sorted(stores.keys() & loads.keys())]
    # One traversal per distinct callee, not per argument. Keep weak
    # constants separate from stack-loaded function pointers.
    groups=defaultdict(list)
    for pc,target,callee in callbacks:
        groups[callee].append((pc,target))
    callback_rows=[]
    for callee,args in groups.items():
        region=set(local_walk(rows,callee)) if callee is not None else set()
        dispatch=[]
        for pc in sorted(region):
            if rows[pc][1]!='indirect-call':
                continue
            ops=decode(image,pc,rows[pc][0])
            frame=re.fullmatch(r'dword ptr \[ebp \+ (0x[0-9a-f]+|\d+)\]',ops[-1][2]) if ops else None
            if frame and number(frame[1])>=8 and number(frame[1])%4==0:
                # Positive EBP displacements can be arguments of an MSVC
                # frame, including CRT vector constructors. A lead only.
                dispatch.append(va(ops[-1][0]))
                continue
            if ops and re.fullmatch(r'dword ptr \[esp \+ (?:0x[0-9a-f]+|\d+)\]',ops[-1][2]):
                # A direct call through a stack slot needs no register load.
                # It could still be a local. Rank only, never auto-lift.
                dispatch.append(va(ops[-1][0]))
                continue
            if not ops or not re.fullmatch('e[a-z]{2}',ops[-1][2]):
                continue
            reg=ops[-1][2]
            prev=owner(pc-1)
            if prev is not None and pc in rows[prev][2]:
                ops=decode(image,prev,pc)+ops
            for site,m,s in reversed(ops[:-1]):
                if s.split(',')[0]!=reg or m in ('test','cmp','push'):
                    continue
                if m=='mov' and STACK.fullmatch(s):
                    dispatch.append(va(ops[-1][0]))
                break
        callback_rows.append(dict(callee=va(callee) if callee is not None else None,
            nearTrace=bool(context & region),dispatch=dispatch,
            entries=[dict(site=va(p),target=va(t),status=status(t)) for p,t in sorted(args)]))
    callback_rows.sort(key=lambda r:(not r['nearTrace'],not r['dispatch'],-len(r['entries']),r['callee'] or ''))
    # MSVC RTTI and constructor stores are independent evidence. Without
    # RTTI a contiguous run may include another adjacent table, so stop
    # at every known table start and report the provenance.
    from tools.analyze.aot_virtuals import deleting_destructor, member_release_offset
    virtual=[]
    fences=[]
    for t,slots in table_runs(image,sites):
        refs=sites.get(t,())
        rtti=vtable(image.data,t)
        if t not in sites:
            fences.append(dict(table=va(t),entry=va(slots[0]),slots=len(slots)))
        # A one-entry table can abut the next constructor's table. The
        # member release wrapper restores the base vptr, not its own.
        destructor=bool(refs) and (member_release_offset(image,t) is not None or
                                   (len(slots)==1 and deleting_destructor(image,t)==slots[0]))
        # This one-slot deleting wrapper calls the member cleanup at
        # 857850 without reinstalling its own vptr. Check the constructor,
        # flag test, conditional free, return value and stack adjustment.
        if t==0x658458 and slots==[0x457830] and 0x457572 in refs:
            destructor=image.data.startswith(bytes.fromhex(
                '568bf1e818000000f644240801740956e87ba6baff83c4048bc65ec20400'),slots[0])
        if not rtti and len(slots)<2 and t in sites and not destructor:
            continue
        # A sampled vptr must never split a table or admit an extra slot.
        matched=False
        if t in tables:
            for i,p in enumerate(slots):
                if (i*4,p+BASE) in tables[t]:
                    matched=True
                    slots_seen[t+BASE,i*4]=p+BASE
        gaps=[dict(slot=i,target=va(p),status=status(p)) for i,p in enumerate(slots) if p not in rows]
        if gaps:
            virtual.append(dict(table=va(t),traceCandidate=matched,msvcRTTI=bool(rtti),deletingDestructor=destructor,
                destructorBoundary=t not in sites,stores=[va(p) for p in sorted(refs)],slots=len(slots),missing=gaps))
    virtual.sort(key=lambda r:(not r['traceCandidate'],not r['msvcRTTI'],-len(r['stores']),r['table']))
    for row in host['unbound']:
        row['sites']=imports[number(row['iatRva'])]
    known_stops=[dict(site=va(number(k)),reason={5:'int3',6:'rdtsc',7:'cpuid'}.get(v,str(v)))
                 for k,v in stops.items()]
    totals=dict(blocks=len(rows),directEdgeGaps=len(missing_direct),indirectSites=len(indirect),
        traps=counts['trap'],resumableCpuQueries=counts['cpu-query'],
        guardedSwitchesWithGaps=sum(bool(s['missing']) for s in switches),
        missingSwitchTargets=len({t for s in switches for t in s['missing']}),
        missingKeyCallbacks=len({e['target'] for g in key_groups for e in g['entries'] if e['status']!='mapped'}),
        missingResourceCallbacks=len({e['target'] for g in resource_groups for e in g['entries']
                                      if e['status']=='missing'}),
        globalCallbackSlots=len(globals_found),
        callbackGroupsWithDispatch=sum(bool(g['dispatch']) for g in callback_rows),
        missingCallbackCandidates=len({e['target'] for g in callback_rows if g['dispatch'] for e in g['entries']}),
        destructorBoundaries=len(fences),tablesWithGaps=len(virtual),missingVirtualCandidates=len({e['target'] for g in virtual for e in g['missing']}),
        unboundImports=len(host['unbound']),unboundImportsWithSites=sum(bool(r['sites']) for r in host['unbound']))
    coverage=indirect_coverage(rows,indirect,traces,host,status,slots_seen)
    totals['indirectCoverage']=dict(sites=coverage['sites'],pairs=len(coverage['edges']),
        hints=len(coverage['hints']),overflow=coverage['overflow'],
        missingTargets=len({e['target'] for e in coverage['edges'] if e['status']!='mapped'}))
    fixtures=indirect_coverage(rows,indirect,traces,host,status,slots_seen,synthetic=True)
    if fixtures['edges']:
        totals['syntheticCoverage']=dict(sites=fixtures['sites'],pairs=len(fixtures['edges']),
            hits=sum(e['hits'] for e in fixtures['edges']),overflow=fixtures['overflow'],
            missingTargets=len({e['target'] for e in fixtures['edges'] if e['status']!='mapped'}))
    return dict(totals=totals,indirectCoverage=coverage,syntheticCoverage=fixtures,observations=[dict(target=va(p),status=status(p)) for p in sorted(observed)],
                keyCallbacks=key_groups,resourceCallbacks=resource_groups,
                direct=missing_direct,switches=switches,globalCallbacks=globals_found,callbacks=callback_rows,vtables=virtual,
                destructorBoundaries=fences,imports=host,stops=known_stops,indirect=indirect)


def observed_tables(report,traces):
    """Intersect runtime hints with the current audit. Never promote an entry."""
    digest=report['imports']['wasmSha256']
    hits=defaultdict(list)
    targets=defaultdict(set)
    emerged=defaultdict(set)
    for trace in traces:
        source=trace.get('build',trace)
        if source.get('wasmSha256')!=digest:
            continue
        for key in ('liveTables','newGame','resume'):
            sample=source.get(key)
            if not isinstance(sample,dict):
                continue
            stages=[s['stage'] for s in sample.get('stages',[])]
            late=set(stages[stages.index('passage-19')+1:]) if 'passage-19' in stages else set()
            for row in sample.get('rows',[]):
                if row['hits'] and row['hits'][0].get('stage') in late:
                    emerged[row['table']].add(row['hits'][0]['stage'])
                hits[row['table']].extend(row['hits'])
                targets[row['table']].update(row['targets'])
    ranked=[]
    for table in report['vtables']:
        samples=hits.get(table['table'])
        if not samples:
            continue
        missing=[e for e in table['missing'] if e['target'] in targets[table['table']]]
        if not missing:
            continue
        ranked.append(dict(table=table['table'],samples=len(samples),
                           headSamples=sum(bool(s['head']) for s in samples),
                           afterCheckpoint=sorted(emerged[table['table']]),
                           stores=table['stores'],missing=missing))
    ranked.sort(key=lambda r:(-r['headSamples'],not r['afterCheckpoint'],-r['samples'],r['table']))
    return ranked


def preflight(image,rows,report):
    """Dry-run each missing switch independently, without mutating the export."""
    from tools.analyze.cfg import Graph, INTERIOR, TABLE
    from tools.analyze.evidence import throw_helper

    class Trial(Graph):
        def add(self,target,kind,source):
            if target not in rows:
                super().add(target,kind,source)

    # Reuse the sealed block mask, but isolate newly walked paths so a
    # rejected table cannot make a later trial look safe.
    mask=bytearray(TEXT[1])
    incoming=set()
    for p,(end,kind,edges) in rows.items():
        mask[p:end]=bytes([INTERIOR])*(end-p)
        for index,target in enumerate(edges):
            if not (kind=='branch' and index==1 and target==end):
                incoming.add(target)
    iat={p-BASE:name for p,name in image.iat_names.items()}
    throw=throw_helper(image)
    def trial(item):
        if item['split']:
            return 'split-required'
        start=number(item['guard'])-BASE
        site=number(item['site'])-BASE
        if any(r in incoming for r in range(start+1,site+1)):
            return 'guard-bypass'
        verified=guarded_switch(image,decode(image,start,site+7))
        if not verified or verified['site']!=site:
            return 'review-selector'
        graph=Trial(image,iat)
        graph.throw=throw
        graph.sizes[:]=mask
        for addr,n in [(verified['table'],4*len(verified['targets'])),
                       (verified['byteMap'],verified['count'])]:
            if addr is not None and inside(TEXT,addr,n):
                if any(graph.sizes[addr:addr+n]):
                    return 'table-overlap'
                graph.sizes[addr:addr+n]=bytes([TABLE])*n
        for target in sorted(set(verified['targets'])):
            graph.add(target,'switch',site)
        graph.walk()
        if graph.rejected or graph.gaps:
            item['conflicts']=[va(r['rva']) for r in (graph.rejected+graph.gaps)[:3]]
            return 'conflict'
        if any(r in graph.direct for r in range(start+1,site+1)):
            return 'guard-bypass'
        return 'review-batch'
    pending=[s for s in report['switches'] if s['missing']]
    for entry in pending:
        entry['preflight']=trial(entry)
    report['totals']['switchPreflight']=dict(Counter(s['preflight'] for s in pending))


def virtual_preflight(image,rows,report):
    """Walk each unique candidate alone, keeping weaker evidence separate."""
    from tools.analyze.cfg import Graph, INTERIOR
    from tools.analyze.evidence import throw_helper
    from tools.analyze.aot_virtuals import havok_deleting

    class Trial(Graph):
        def add(self,target,kind,source):
            if target not in rows:
                super().add(target,kind,source)

    keys=sorted(rows)
    mask=bytearray(TEXT[1])
    for pc,(end,_,_) in rows.items():
        mask[pc:end]=bytes([INTERIOR])*(end-pc)
    iat={p-BASE:name for p,name in image.iat_names.items()}
    throw=throw_helper(image)
    groups=defaultdict(list)
    for table in report['vtables']:
        for entry in table['missing']:
            groups[number(entry['target'])-BASE].append((table,entry))
    # Registration stores are independent of virtual dispatch. Decode a
    # shared target once, retaining both kinds of evidence in the report.
    registrations=defaultdict(list)
    for group in report.get('keyCallbacks',[]):
        for entry in group['entries']:
            if entry['status']!='mapped':
                registrations[number(entry['target'])-BASE].append(entry['slot'])
    trials=[]
    callbacks=[]
    for target in sorted(groups.keys() | registrations.keys()):
        refs=groups.get(target,[])
        strong=any(t['msvcRTTI'] and t['stores'] for t,_ in refs)
        item=dict(target=va(target),references=len(refs),rttiStore=strong,
                  tables=[dict(table=t['table'],slot=e['slot']) for t,e in refs])
        if refs:
            trials.append(item)
        if target in registrations:
            item['keySlots']=sorted(set(registrations[target]))
            item['references']+=len(item['keySlots'])
            callbacks.append(item)
        if mask[target]:
            start=keys[bisect_right(keys,target)-1]
            item['block']=va(start)
            boundary=any(pc==target for pc,_,_ in decode(image,start,rows[start][0]))
            item['result']='split-required' if boundary else 'inside-instruction'
            continue
        graph=Trial(image,iat)
        graph.throw=throw
        graph.sizes[:]=mask
        graph.add(target,'virtual',target)
        graph.walk()
        item.update(exits=len(graph.edges),indirect=len(graph.indirect),traps=len(graph.traps))
        if graph.gaps or graph.rejected:
            item.update(result='conflict',conflicts=[va(r['rva']) for r in (graph.gaps+graph.rejected)[:3]])
        elif target%16 or graph.traps:
            item['result']='review-code'
        else:
            if not refs:
                item['result']='review-key'
                continue
            item['result']='review-rtti' if strong else 'review-table'
            if not strong and any(t.get('deletingDestructor') and e['slot']==0 for t,e in refs):
                item['result']='review-destructor'
            for t,e in refs:
                if e['slot'] or not t['stores'] or len(t['missing'])>=t.get('slots',0):
                    continue
                match=havok_deleting(image,number(t['table'])-BASE)
                if match:
                    item['havokRelease']=dict(table=t['table'],**match)
                    if not strong:
                        item['result']='review-havok-release'
                    break
    report['keyPreflight']=callbacks
    report['totals']['keyPreflight']=dict(Counter(t['result'] for t in callbacks))
    report['virtualPreflight']=trials
    report['totals']['virtualPreflight']=dict(Counter(t['result'] for t in trials))


def virtual_lookahead(image,rows,report,traces=(),focus=()):
    """Re-audit one hypothetical combined lift. Never modify the export or primary rows."""
    from tools.analyze.aot_batch import candidates
    from tools.analyze.cfg import Graph, INTERIOR
    from tools.analyze.evidence import throw_helper

    class Trial(Graph):
        def add(self,target,kind,source):
            if target not in rows:
                super().add(target,kind,source)

    seeds=[number(t['target'])-BASE for t in report['virtualPreflight']
           if t['result'] in ('review-table','review-destructor','review-rtti','review-havok-release')]
    seeds.extend(number(t['target'])-BASE for t in report.get('keyPreflight',[])
                 if t['result']=='review-key')
    result=dict(inputs=len(seeds),addedBlocks=0,candidates=[])
    if not seeds:
        return result
    graph=Trial(image,{p-BASE:n for p,n in image.iat_names.items()})
    graph.throw=throw_helper(image)
    for pc,(end,_,_) in rows.items():
        graph.sizes[pc:end]=bytes([INTERIOR])*(end-pc)
        graph.leaders[pc]=1
    for pc in seeds:
        graph.add(pc,'virtual',pc)
    graph.walk()
    if graph.gaps or graph.rejected or graph.traps:
        result['blocked']=[va(e['rva']) for e in (graph.gaps+graph.rejected)[:8]]+[
            va(pc) for pc in sorted(graph.traps)[:8]]
        return result
    added={p:(sum(run[-1]),kind,edges) for p,run,kind,edges in graph.blocks()}
    if any(kind=='gap' for _,kind,_ in added.values()):
        result['blocked']=[va(p) for p,(_,kind,_) in added.items() if kind=='gap'][:8]
        return result
    # Retain all original table boundaries and incoming edges. The private
    # host list keeps speculative import sites out of the measured CSV.
    combined=rows|added
    trial=audit(image,combined,{},dict(unbound=[]),traces,focus)
    preflight(image,combined,trial)
    virtual_preflight(image,combined,trial)
    known={entry['targetVA'] for entry in candidates(report)}
    extra=[entry for entry in candidates(trial) if entry['targetVA'] not in known]
    # One shortest witness through newly decoded direct edges. A shared
    # helper may be reached from several inputs. Keep just one example.
    origins={pc:pc for pc in seeds}
    queue=list(seeds)
    for pc in queue:
        for target in added[pc][2]:
            if target in added and target not in origins:
                origins[target]=origins[pc]
                queue.append(target)
    starts=sorted(origins)
    witnesses={}
    def witness(target,site):
        addr=number(site)-BASE
        index=bisect_right(starts,addr)-1
        if index>=0 and addr<added[starts[index]][0]:
            witnesses.setdefault(target,(va(origins[starts[index]]),site))
    for table in trial['vtables']:
        for slot in table['missing']:
            for store in table['stores']:
                witness(slot['target'],store)
    for kind in ('callbacks','globalCallbacks','resourceCallbacks','keyCallbacks'):
        for group in trial[kind]:
            for entry in group['entries']:
                witness(entry['target'],entry['site'])
    checks=defaultdict(set)
    for group in trial['switches']:
        for pc in group['missing']:
            checks[pc].add(group['preflight'])
            witness(pc,group['site'])
    for entry in extra:
        pc=entry['targetVA']
        entry['viaVA'],entry['viaSite']=witnesses.get(pc,('',''))
        flags=checks[pc]
        if flags:
            entry['preflight']=' '.join(sorted(flags|{entry['preflight']})).strip()
            if flags!={'review-batch'}:
                entry['priority']='5-boundary-or-code'
    result.update(addedBlocks=len(added),candidates=sorted(extra,key=lambda e:e['priority']))
    return result


def switch_closure(image,rows,report):
    """Try successive groups in one private graph. Never write export seeds."""
    from tools.analyze.aot_switches import extend_switches, fingerprint, verify
    from tools.analyze.cfg import Graph, INTERIOR, throw_helper
    from tools.analyze.renderer import extended_instructions

    class Trial(Graph):
        def add(self,target,kind,source):
            if target not in rows:
                super().add(target,kind,source)
            elif kind!='fallthrough':
                self.direct.add(target)

    groups=[]
    result=dict(rounds=groups,addedBlocks=0)
    sites=sorted((number(s['guard'])-BASE,number(s['site'])-BASE)
                 for s in report['switches'] if s.get('preflight')=='review-batch')
    if not sites:
        return result
    graph=Trial(image,{p-BASE:n for p,n in image.iat_names.items()})
    graph.throw=throw_helper(image)
    for p,(end,kind,edges) in rows.items():
        graph.sizes[p:end]=bytes([INTERIOR])*(end-p)
        graph.leaders[p]=1
        for i,t in enumerate(edges):
            if not (kind=='branch' and i==1 and t==end):
                graph.direct.add(t)
    keys=sorted(rows)
    def original(pc):
        i=bisect_right(keys,pc)-1
        pe.require(i>=0 and pc<rows[keys[i]][0],'unknown original block')
        start=keys[i]
        for addr,m,s in decode(image,start,rows[start][0]):
            if addr==pc:
                return m,s
        raise ValueError('unknown instruction')
    ins=extended_instructions(image,graph,original)
    protected=set()
    seen=set()
    while sites:
        try:
            verified=[verify(image,a,b,ins) for a,b in sites]
            seed=dict(guardsAndSites=[[pe.hx(a),pe.hx(b)] for a,b in sites],
                      sha256=fingerprint(image,verified))
            # Existing incoming edges are already recorded in graph.direct.
            new=extend_switches(image,graph,seed,ins,{})
            pe.require(not protected.intersection(new|graph.direct),'cross-group guard bypass')
            pe.require(not graph.gaps and not graph.rejected,'conflicting successor')
        except ValueError as error:
            result['blocked']=dict(sites=[va(b) for _,b in sites],reason=str(error),
                                   conflicts=[va(r['rva']) for r in (graph.gaps+graph.rejected)[:8]])
            break
        protected.update(new)
        seen.update(sites)
        added={p:(sum(run[-1]),kind,edges) for p,run,kind,edges in graph.blocks()}
        groups.append(dict(**seed,inputs=sum(s['count'] for s,_ in verified),
                           addedBlocks=len(added)-result['addedBlocks']))
        result['addedBlocks']=len(added)
        # Only new blocks can contain previously unseen jump instructions.
        # The original export remains sealed for all subsequent rounds.
        pending=audit(image,added,{},dict(unbound=[]))['switches']
        sites=sorted({(number(s['guard'])-BASE,number(s['site'])-BASE)
                      for s in pending if any(number(t)-BASE not in rows for t in s['missing'])}-seen)
    return result


def read_traces(paths,history,executable):
    """Read each selected file once. Directory discovery requires a Wasm digest."""
    files={}
    if history:
        for path in sorted(history.glob('*.json')):
            if path.is_file():
                files[path.resolve()]=(path.name,False)
    for i,path in enumerate(paths,1):
        # Use input numbers so equal filenames remain distinguishable without
        # copying absolute paths into a report.
        directory=path.is_dir()
        for item in sorted(path.glob('*.json')) if directory else [path]:
            if directory and not item.is_file():
                continue
            key=item.resolve()
            label,explicit=files.get(key,(f'trace{i}/{item.name}',False))
            files[key]=(label,explicit or not directory)
    traces=[]
    sources=defaultdict(list)
    for path,(label,explicit) in files.items():
        trace=json.loads(path.read_bytes())
        if not isinstance(trace,dict):
            continue
        event=trace.get('stop',trace)
        build=trace.get('build')
        build=build if isinstance(build,dict) else {}
        if not isinstance(event,dict):
            continue
        if any(info.get('executable',executable)!=executable or info.get('profile',pe.PROFILE)!=pe.PROFILE
               for info in (trace,build)):
            pe.require(not explicit,f'wrong trace profile or executable in {path}')
            continue
        if event.get('reason')=='unmapped':
            digest=trace.get('wasmSha256') or build.get('wasmSha256')
            if not explicit and (not isinstance(digest,str) or not re.fullmatch('[0-9a-fA-F]{64}',digest)):
                continue
            pc=number(event.get('pc'))
            pe.require(type(pc) is int and 0<=pc<=0xffffffff,f'invalid guest PC in {path}')
            sources[pe.hx(pc)].append(label)
        elif not explicit and 'indirectEdges' not in build and 'indirectEdges' not in trace:
            continue
        traces.append(trace)
    return traces,sources


def player_blocks(source, manifest):
    """Read the verified supplemental dispatch without launching the guest."""
    from tools.export.menu_blocks import OLD, BLOCKS
    pe.require(manifest['files']['source-map.json']==OLD, 'wrong player base map')
    menu=source.parent/'menu'
    data=(menu/'blocks.jsonl').read_bytes()
    pe.require(hashlib.sha256(data).hexdigest()==BLOCKS,'stale supplemental map')
    extra={}
    for line in data.splitlines():
        start,end,kind,edges=json.loads(line)
        pe.require(start not in extra and end>start and inside(TEXT,start,end-start),'invalid supplemental block')
        extra[start]=(end,kind,tuple(edges))
    cases=re.findall(r'^case (\d+): fn_([0-9a-f]{8})\(c\); break;', (menu/'menu.cpp').read_text(),re.M)
    pe.require(len(cases)==len(extra) and {int(a)-BASE for a,b in cases if int(a)==int(b,16)}==extra.keys(),
               'supplement does not match dispatch')
    return extra


def command_coverage(image,rows):
    from tools.export.console import console_commands, command_parsers
    groups={'console':console_commands(image), 'parser':command_parsers(image)}
    return {name:dict(entries=len(entries),missing=[va(pc) for pc in entries if pc not in rows])
            for name,entries in groups.items()}


def history_check(source,manifest,sources,extra=()):
    """Check exported entry points without needing the PE or a compiled Wasm."""
    mapping=checked(source,manifest,'source-map.json')
    pe.require(len(mapping)==manifest['blocks'],'wrong block count')
    return {pc:names for pc,names in sources.items() if number(pc)-BASE not in extra and pe.hx(number(pc)-BASE) not in mapping}


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--trace',type=Path,action='append',default=[],
                    help='trace file or directory of unmapped JSON reports (repeatable)')
    ap.add_argument('--history',action='store_true',help='include unmapped stops from this profile reports')
    ap.add_argument('--history-only',action='store_true',help='fail if any historical unmapped PC lacks an exported entry')
    ap.add_argument('--focus',type=lambda s:int(s,0)-BASE,action='append',default=[],help='guest VA in dispatcher')
    ap.add_argument('--player',action='store_true',help='include the release player and verified supplemental dispatch')
    ap.add_argument('--source',type=Path)
    ap.add_argument('--build',type=Path)
    ap.add_argument('--report',action='store_true')
    ap.add_argument('--preflight',action='store_true',help='walk direct successors of each switch candidate')
    ap.add_argument('--closure',action='store_true',help='dry-run grouped switches and rescan newly reached blocks')
    ap.add_argument('--virtual',action='store_true',help='check virtual targets independently')
    ap.add_argument('--batch',action='store_true',help='include history, closure and virtual checks and write prioritized CSV files')
    args=ap.parse_args()
    args.source=args.source or pe.ROOT/('generated/release/engine' if args.player else 'generated/post')
    args.build=args.build or pe.ROOT/('build/release' if args.player else 'build/post')
    if args.batch:
        args.history=args.closure=args.virtual=True
    begin=time.perf_counter()
    manifest=json.loads((args.source/'manifest.json').read_bytes())
    extra=player_blocks(args.source,manifest) if args.player else {}
    if args.history_only:
        if args.focus or args.preflight or args.closure or args.virtual or args.report:
            ap.error('--history-only checks the source map alone. Use --history for a full audit.')
        expected=json.loads((pe.CONFIG/'inputs.lock.json').read_bytes())['files']['oblivion.exe']['sha256']
        pe.require(manifest['executable']==expected,'wrong executable')
        _,sources=read_traces(args.trace,pe.REPORT,expected)
        pe.require(sources,'no historical unmapped stops')
        missing=history_check(args.source,manifest,sources,extra)
        for pc,names in sorted(missing.items()):
            print(pc,'not an entry',*names)
        print(f'{sum(map(len,sources.values()))} reports, {len(sources)-len(missing)}/{len(sources)} exported entries in {time.perf_counter()-begin:.2f}s')
        if missing:
            raise SystemExit(1)
        return
    image,_,_=pe.load()
    pe.require(manifest['executable']==image.core_module.digest,'wrong executable')
    rows=blocks(checked(args.source,manifest,'source-map.json'))
    pe.require(len(rows)==manifest['blocks'],'wrong block count')
    if args.player:
        from base64 import b64decode
        from tools.export.menu_blocks import MODULE
        helper=(args.build/'menu_blocks_local.mjs').read_bytes()
        match=re.fullmatch(rb"export default '([A-Za-z0-9+/=]+)';\n",helper)
        pe.require(match and hashlib.sha256(b64decode(match[1],validate=True)).hexdigest()==MODULE,
                   'stale player supplement')
    pe.require(rows.keys().isdisjoint(extra),'duplicate supplemental entry')
    rows.update(extra)
    stops=checked(args.source,manifest,'stops.json')
    host=json.loads(subprocess.check_output(['node',Path(__file__).with_name('import_gaps.mjs'),
                                             args.source,args.build,pe.CONFIG]))
    objects=json.loads((args.build/'objects.json').read_bytes())
    pe.require(host['wasmSha256']==objects['wasm']['sha256'],'wrong Wasm digest')
    traces,sources=read_traces(args.trace,pe.REPORT if args.history else None,manifest['executable'])
    if args.player:
        host['supplementSha256']=MODULE
    for start,(end,kind,_) in extra.items():
        if kind in ('trap','cpu-query'):
            size,reason=(1,5) if kind=='trap' else (2,6)
            stops[pe.hx(end-size)]=reason
    report=audit(image,rows,stops,host,traces,args.focus)
    report['totals']['commands']=command_coverage(image,rows)
    if args.player:
        from tools.export.menu_blocks import BLOCKS
        report['supplementMapSha256']=BLOCKS
        report['supplementSha256']=MODULE
        report['totals']['supplementalBlocks']=len(extra)
    if args.history:
        for row in report['observations']:
            if row['target'] in sources:
                row['reports']=sources[row['target']]
        report['totals']['history']=dict(reports=sum(map(len,sources.values())),targets=len(sources),
            mapped=sum(r['status']=='mapped' for r in report['observations'] if 'reports' in r))
    if traces:
        report['observedTables']=observed_tables(report,traces)
    if args.preflight or args.closure:
        preflight(image,rows,report)
    if args.virtual:
        virtual_preflight(image,rows,report)
    if args.closure:
        closure=switch_closure(image,rows,report)
        report['switchClosure']=closure
        report['totals']['dryRun']=dict(rounds=len(closure['rounds']),addedBlocks=closure['addedBlocks'],
                                        blocked='blocked' in closure)
    if args.batch:
        trial=virtual_lookahead(image,rows,report,traces,args.focus)
        report['virtualLookahead']=trial
        report['totals']['virtualLookahead']=dict(inputs=trial['inputs'],addedBlocks=trial['addedBlocks'],
            additionalCandidates=len(trial['candidates']),blocked='blocked' in trial)
    report['sourceMapSha256']=manifest['files']['source-map.json']
    report['executable']=manifest['executable']
    path=pe.ROOT/'analysis'/pe.PROFILE/('player' if args.player else '')/'aot-gaps.json'
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text(json.dumps(report,indent=2)+'\n')
    if args.batch:
        from tools.analyze.aot_batch import write_batch
        write_batch(report,path.parent)
    brief={k:report[k] for k in ('executable','sourceMapSha256','totals','observations')}
    brief['wasmSha256']=host['wasmSha256']
    brief['resourceCallbacks']=report['resourceCallbacks'][:12]
    brief['globalCallbacks']=report['globalCallbacks'][:12]
    brief['callbackGroups']=[r for r in report['callbacks'] if r['nearTrace'] and r['dispatch']][:8]
    brief['traceTables']=[r for r in report['vtables'] if r['traceCandidate']][:8]
    brief['traces']=[t.get('wasmSha256') or t.get('build',{}).get('wasmSha256') for t in traces]
    brief['pendingSwitches']=[{k:v for k,v in s.items() if k not in ('missing','split')} |
                              dict(missing=len(s['missing'])) for s in report['switches'] if s['missing']]
    brief['unboundWithSites']=[r['symbol'] for r in host['unbound'] if r['sites']]
    if args.virtual:
        brief['havokReleaseReview']=[t['target'] for t in report['virtualPreflight'] if 'havokRelease' in t]
        brief['virtualReview']=[t['target'] for t in report['virtualPreflight'] if t['result']=='review-rtti']
    if report.get('observedTables'):
        brief['observedTables']=report['observedTables'][:8]
        for row in brief['observedTables']:
            print(row['table'],'samples',row['samples'],'at allocation start',row['headSamples'],
                  'missing slots',len(row['missing']))
    if args.report:
        if args.player:
            brief['supplementMapSha256']=report['supplementMapSha256']
            brief['supplementSha256']=report['supplementSha256']
        (pe.REPORT/('aot-player.json' if args.player else 'aot-gaps.json')).write_text(json.dumps(brief,indent=2)+'\n')
    print(json.dumps(brief['totals']))
    for row in brief['observations']:
        if row['status']!='mapped':
            print(row['target'],row['status'],*row.get('reports',[]))
    for group in brief['resourceCallbacks']:
        targets=sorted({e['target'] for e in group['entries'] if e['status']!='mapped'})
        if targets:
            print(group['callee'],group['extension'],'argument',group['argument'],','.join(targets[:8]))
    if brief.get('virtualReview'):
        print('RTTI candidates:',','.join(brief['virtualReview'][:8]))
    for group in brief['globalCallbacks']:
        print(group['slot'],'=>',','.join(sorted({e['target'] for e in group['entries']})))
    for g in brief['callbackGroups'] or [r for r in report['callbacks'] if r['dispatch']][:5]:
        print(g['callee'],'=>',','.join(e['target'] for e in g['entries'][:12]))
    for g in sorted(report['switches'],key=lambda s:-len(s['missing']))[:5]:
        if g['missing']:
            print(g['site'],'switch:',len(g['missing']),'targets to review,',len(g['split']),'inside blocks')
    print(f'{path.relative_to(pe.ROOT)} in {time.perf_counter()-begin:.2f}s')


if __name__=='__main__':
    main()
