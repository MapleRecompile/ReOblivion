"""Conservative table evidence for the 1.0.228 x86 layout. All output addresses are RVAs."""
import re
import struct

from tools.analyze.pe import BASE, require

TEXT = (0x1000, 0x5ea142)
RDATA = (0x5eb000, 0x6a15d6)
DATA = (0x6a2000, 0x6d4800)
JUMP = re.compile(r'dword ptr \[(e\w\w)\*4 \+ (0x[0-9a-f]+)\]')
CMP = re.compile(r'(e\w\w), (0x[0-9a-f]+|\d+)')
BYTE = re.compile(r'(e\w\w), byte ptr \[(e\w\w) \+ (0x[0-9a-f]+)\]')


def inside(bounds, start, length=1):
    return bounds[0] <= start and start+length <= bounds[1]


def word(data, r):
    return struct.unpack_from('<I',data,r)[0]


def crt_seeds(image):
    # The two loops are in the CRT routine directly called by the PE entry path.
    # Require both caller, bounds and the load, test, indirect call and stride.
    d = image.data
    code = {va:(m,op) for va,n,m,op in image.md.disasm_lite(d[0x5603a7:0x560411],0x9603a7)}
    require(list(image.md.disasm_lite(d[0x5642fa:0x5642ff],0x9642fa)) ==
            [(0x9642fa,5,'call','0x9603a7')], 'CRT caller changed')
    tables = [(0x9603b9,'ecx',0xaae8d4,0x9603be,0xaae8f0,0x9603cf,'ecx','crt-c'),
              (0x9603ec,'esi',0xaa2000,0x9603f3,0xaae8d0,0x9603fd,'eax','crt-cpp')]
    for first,reg,start,last,end,load,dst,kind in tables:
        expected = {first:('mov',f'{reg}, {start:#x}'),last:('mov',f'edi, {end:#x}'),
                    load:('mov',f'{dst}, dword ptr [esi]'),load+2:('test',f'{dst}, {dst}'),
                    load+4:('je',hex(load+8)),load+6:('call',dst),load+8:('add','esi, 4'),
                    load+11:('cmp','esi, edi')}
        require(all(code.get(p)==ins for p,ins in expected.items()), 'CRT bounds or stride changed')
        for slot in range(start-BASE,end-BASE,4):
            va = word(d,slot)
            if va:
                require(inside(TEXT,va-BASE), 'bad initializer')
                yield va-BASE,kind,slot


def vtable(data, slot):
    # A write of the address alone is insufficient. Check x86 MSVC RTTI and
    # the first base descriptor. Stop the contiguous prefix at any non-code slot.
    if slot%4 or not inside(RDATA,slot-4,8):
        return
    col = word(data,slot-4)-BASE
    if not inside(RDATA,col,20):
        return
    sig,offset,delta,descriptor,hierarchy = struct.unpack_from('<5I',data,col)
    descriptor -= BASE
    hierarchy -= BASE
    if sig or offset>65536 or delta or not inside(DATA,descriptor,12) or not inside(RDATA,hierarchy,16):
        return
    if data[descriptor+8:descriptor+12] not in (b'.?AV', b'.?AU'):
        return
    signature,flags,count,bases = struct.unpack_from('<4I',data,hierarchy)
    bases -= BASE
    if signature or flags>7 or not 1<=count<=1024 or not inside(RDATA,bases,4*count):
        return
    first = word(data,bases)-BASE
    if not inside(RDATA,first,4) or word(data,first)!=BASE+descriptor:
        return
    targets = []
    while len(targets)<512 and inside(RDATA,slot+len(targets)*4,4):
        r = word(data,slot+len(targets)*4)-BASE
        if not inside(TEXT,r):
            break
        targets.append(r)
    if targets:
        return dict(locator=col, descriptor=descriptor, table=slot, targets=targets)


def switch(data, trace, other_entry):
    """Require a contiguous cmp, unsigned default, optional byte map, and indexed jmp."""
    if len(trace)<3:
        return
    pc,kind,op = trace[-1]
    jump = JUMP.fullmatch(op)
    if kind!='jmp' or not jump:
        return
    bytemap = None
    reg = jump[1]
    if trace[-2][1]=='movzx':
        pick = BYTE.fullmatch(trace[-2][2])
        if not pick or pick[1]!=reg or len(trace)<4:
            return
        reg,bytemap = pick[2],int(pick[3],16)-BASE
    tail = trace[-(4 if bytemap is not None else 3):]
    cmp = CMP.fullmatch(tail[0][2])
    _,branch,otherwise = tail[1]
    if not cmp or tail[0][1]!='cmp' or cmp[1]!=reg or branch not in ('ja','jae'):
        return
    if any(other_entry(r) for r,_,_ in tail[1:]) or not otherwise.startswith('0x'):
        return
    count = int(cmp[2],0)+(branch=='ja')
    default = int(otherwise,16)-BASE
    if not 1<=count<=4096 or not inside(TEXT,default):
        return
    def readable(r,n):
        return r+n <= len(data) and (inside(TEXT,r,n) or inside(RDATA,r,n))
    length = count
    if bytemap is not None:
        if not readable(bytemap,count):
            return
        length = max(data[bytemap:bytemap+count])+1
    table = int(jump[2],16)-BASE
    if not readable(table,4*length):
        return
    targets = [v-BASE for v in struct.unpack_from(f'<{length}I',data,table)]
    if not all(inside(TEXT,r) for r in targets):
        return
    return dict(site=pc, guard=tail[0][0], default=default, count=count,
                byteMap=bytemap, table=table, targets=targets)


def throw_helper(image):
    # A scoped no-return proof for this binary's C++ throw helper only. The
    # template copied to the stack sets EXCEPTION_NONCONTINUABLE (flags=1).
    d=image.data
    code={va:(m,op) for va,n,m,op in image.md.disasm_lite(d[0x56245d:0x562495],0x96245d)}
    require(image.iat_names[0x9eb16c]=='RaiseException' and
            code[0x96246b]==('mov','esi, 0xa60b54') and code[0x962473][0]=='rep movsd' and
            code[0x962485]==('push','dword ptr [ebp - 0x1c]') and
            code[0x96248b]==('call','dword ptr [0x9eb16c]') and
            struct.unpack_from('<II', d, 0x660b54)==(0xe06d7363,1),
            'throw helper no longer matches')
    return 0x56245d,0x56248b
