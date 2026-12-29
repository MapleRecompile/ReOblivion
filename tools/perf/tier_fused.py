"""Select exact hot entries and the original shard with a single page switch."""
from bisect import bisect_right
from collections import defaultdict
import re

from tools.analyze.pe import require
from tools.build_client import page_dispatch

HEADER='''#include "layout.h"
#include "x86.h"
extern unsigned reob_fault;
bool tier_enabled;
static unsigned counts[3];
extern "C" void tier_select(unsigned on) { tier_enabled=on!=0; }
extern "C" unsigned tier_count(unsigned i) { return i<3 ? counts[i] : 0; }
'''


def fallback(keys,page):
    """A page can straddle multiple unaligned shard starts."""
    start=bisect_right(keys,page<<12)-1
    stop=bisect_right(keys,(page<<12)+4095)-1
    require(start>=0,'page before first shard')
    lines=['        ++counts[2];']
    for i in range(start,stop):
        lines.append(f'        if (va < {keys[i+1]:#x}u) return unit_{keys[i]:08x}(c,va);')
    lines.append(f'        return unit_{keys[stop]:08x}(c,va);')
    return lines


def page_body(page,pcs,rows,keys):
    selected=set(pcs)
    body=[f'static __attribute__((noinline)) bool page_{page:x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{',
          '    const unsigned before=left;', '    switch (va) {']
    for pc in pcs:
        row=rows[pc]
        require(row['entry']==f'fn_{pc:08x}' and int(row['guestVA'],16)==pc,'wrong page entry')
        targets={int(t,16)+0x400000 for t in row['targets']} & selected
        body.extend([f'    case {pc:#x}u:',f'    L_{pc:08x}:',f'        fn_{pc:08x}(c);'])
        if targets:
            body.append('        if (left && !reob_fault) {')
            for t in sorted(targets):
                body.append(f'            if (c->eip=={t:#x}u) {{ --left; static_cast<volatile uint32_t&>(prev)={t:#x}u; goto L_{t:08x}; }}')
            body.append('        }')
        body.append('        break;')
    body.extend(['    default:',*fallback(keys,page),'    }',
                 '    ++counts[0]; counts[1]+=1u+before-left;', '    return true;', '}'])
    return body


def generate(dispatch,pcs,rows):
    keys=[int(k,16) for k in re.findall(r'^bool unit_([0-9a-f]{8})\(X86\*, uint32_t\);$',dispatch,re.M)]
    ends=re.findall(r'va > (0x[0-9a-f]+)u\) return false;',dispatch)
    require(keys and len(ends)==1,'expected page dispatcher')
    last=int(ends[0],16)
    require(dispatch==page_dispatch(keys,last) and keys[0]%4096==0,'unexpected page layout')
    require(pcs and tuple(sorted(set(pcs)))==pcs and keys[0]<=pcs[0]<=pcs[-1]<=last,'invalid tier entries')
    groups=defaultdict(list)
    out=[HEADER,dispatch.split('static bool dispatch(')[0]]
    for pc in pcs:
        groups[pc>>12].append(pc)
        out.append(f'void fn_{pc:08x}(X86*);')
    for page,entries in groups.items():
        out.extend(page_body(page,entries,rows,keys))
    out.extend(['bool tier_execute(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {',
                f'    if (va < {keys[0]:#x}u || va > {last:#x}u) {{ ++counts[2]; return false; }}',
                '    switch (va >> 12) {'])
    for page in range(keys[0]>>12,(last>>12)+1):
        out.append(f'    case {page:#x}u:')
        if page in groups:
            out.append(f'        return page_{page:x}(c,va,left,prev);')
        else:
            out.extend(fallback(keys,page))
    out.extend(['    default: return false;', '    }','}'])
    return '\n'.join(out)+'\n'


def activate(driver):
    site='|| tier_execute(&cpu,target,budget,previous) || dispatch(&cpu, target)'
    decl='bool tier_execute(X86*,uint32_t,uint32_t&,uint32_t&);'
    require(driver.count(site)==driver.count(decl)==1,'unexpected tier driver')
    # The fused path already tried the correct unit; never retry a hole.
    return driver.replace(decl,'extern bool tier_enabled;\n'+decl).replace(
        site,'|| (tier_enabled ? tier_execute(&cpu,target,budget,previous) : dispatch(&cpu, target))')
