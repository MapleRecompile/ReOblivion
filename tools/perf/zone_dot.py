"""Specialize verified, consecutive balanced x87 dot products for a private paired build."""
from collections import defaultdict
import re

from tools.analyze.pe import require
from tools.perf.x87_shapes import ADDR

MUL=(r'    \{ const uint32_t left_ = rd32\(('+ADDR+r')\);\n'
     r'      fpush\(c, \(double\)std::bit_cast<float>\(left_\)\);\n'
     r'      const uint32_t right_ = rd32\(('+ADDR+r')\);\n'
     r'      fset\(c, 0, reob_x87_binary<true>\(c, left_, right_\)\);\n    \}\n')
ADD=(r'    \{   /\* [a-f0-9]{8} FADDP ST1 \*/\n'
     r'        fset\(c, 1, fx87\(c, ST\(c, 1\) \+ ST\(c, 0\)\)\);\n'
     r'        fdrop\(c\);\n    \}\n')
STORE=(r'    \{   /\* [a-f0-9]{8} FSTP float ptr [^*\n]+ \*/\n'
       r'        wrf32\(('+ADDR+r'), fto_float\(c, ST\(c, 0\)\)\);\n'
       r'        fdrop\(c\);\n    \}\n')
DOT=re.compile('^'+MUL+MUL+ADD+MUL+ADD+STORE,re.M)
REG=re.compile(r'c->r\[([0-7])\](?: \+ (0x[0-9a-f]+)u)?')
HEADER='__attribute__((always_inline)) static void hot_'
ZONE='__attribute__((noinline)) bool zone_'


def emit(rows):
    # All address expressions use immutable register values in this exact
    # grammar. Check ranges once, but never move a read across a store.
    spans=defaultdict(int)
    for row in rows:
        for expr in row:
            match=REG.fullmatch(expr.strip('()'))
            require(match,'expected register-relative dot address')
            reg,offset=match.groups()
            spans[reg]=max(spans[reg],int(offset or '0',16)+4)
    guards=['!g_watch_len','!g_dirty_count','!recomp_frame_watch']
    for reg,size in spans.items():
        require(size<=0x1000,'unexpected dot address span')
        guards.append(f'c->r[{reg}]>=GUEST_NULL_LIMIT && c->r[{reg}]<=GUEST_SIZE-{size}u')
    out=['    if ('+' && '.join(guards)+') {','        double total, last;']
    for a,b,d,e,f,g,dst in rows:
        out.extend([f'        total=dot_product(c,{a},{b});',
                    f'        total=fx87(c,total+dot_product(c,{d},{e}));',
                    f'        last=dot_product(c,{f},{g});',
                    '        total=fx87(c,total+last);',
                    f'        wrf32({dst},fto_float(c,total));'])
    # All operations have ended at the original TOP. Even empty slots
    # must preserve their most recent values, bits, exact and tag fields.
    out.append('''        c->fpu_top&=7u;
        fset(c,7,total);
        fset(c,6,last);
        ftag_put(c,c->fpu_top+7,FTAG_EMPTY);
        ftag_put(c,c->fpu_top+6,FTAG_EMPTY);
    } else {
''')
    return '\n'.join(out)


def rewrite(body):
    matches=list(DOT.finditer(body))
    if not matches:
        return body,0
    parts=[]
    end=i=0
    while i<len(matches):
        start=matches[i].start()
        parts.append(body[end:start])
        rows=[]
        while i<len(matches) and (not rows or matches[i].start()==end):
            rows.append(matches[i].groups())
            end=matches[i].end()
            i+=1
        parts.extend([emit(rows),body[start:end],'    }\n'])
    parts.append(body[end:])
    return ''.join(parts),len(matches)


def specialize(code):
    header,tail=code.split(HEADER,1)
    binary=header[header.index('template<bool Multiply>'):header.index('static inline float reob_x87_store')]
    require(binary.count('ST(c, 0)')==1,'unexpected x87 helper')
    # Use the same NaN payload handling, signaling semantics and PC rounding.
    binary=binary.replace('reob_x87_binary','dot_binary').replace('ST(c, 0)','std::bit_cast<float>(left)')
    helpers=binary+'''static inline double dot_product(X86* c,uint32_t a,uint32_t b) {
    const uint32_t lhs=rd32(a),rhs=rd32(b);
    return dot_binary<true>(c,lhs,rhs);
}
'''
    bodies,*zones=tail.split(ZONE)
    hits={}
    cooked={}
    for entry in bodies.split(HEADER):
        pc=int(entry[:8],16)
        cooked[pc],n=rewrite(entry)
        if n:
            hits[pc]=n
    require(hits=={0x716f30:7,0x749d40:1},'unexpected dot site count')
    selected={pc&~511 for pc in hits}
    output=[header,helpers]
    output.extend(HEADER+body for pc,body in cooked.items() if pc&~511 in selected)
    output.extend(ZONE.replace('zone_','prefix_zone_')+z for z in zones if int(z[:8],16) in selected)
    return ''.join(output),selected
