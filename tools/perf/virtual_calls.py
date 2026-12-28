"""Profile-guided guarded indirect CALL/RET pairs on the stack dispatcher."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import REPORT,require
from tools.build_client import sha
from tools.perf.dynamic_edges import choose
from tools.perf.stack_trial import build_trial
from tools.perf.zone_calls import rewrite

PROFILE=REPORT/'dynamic-edges-1920x1080-d8300c31d256-local.json'
DIGEST='7548bc7172c64965d9e39a693c8af18ade9051ac234c55d4aff69826e828eb70'


def targets(row):
    return tuple(0x400000+int(v,16) for v in row['targets'])


def leaf(rows,t):
    # Allow a split immediately after the first block if both successors
    # enter the same other hot zone. Never walk across nested calls.
    row=rows[t]
    bridge=()
    if row['exit'] in ('branch','jump','fallthrough'):
        nxt=targets(row)
        if (nxt and all(v in rows and v>>9!=t>>9 for v in nxt)
                and len({v>>9 for v in nxt})==1):
            bridge=tuple(sorted(set(nxt)))
    pending=list(bridge or (t,))
    seen=set()
    exits=[]
    while pending:
        pc=pending.pop()
        if pc in seen:
            continue
        seen.add(pc)
        row=rows[pc]
        if row['exit']=='return':
            exits.append(pc)
        elif row['exit'] in ('branch','jump','fallthrough'):
            pending.extend(v for v in targets(row) if v in rows and v>>9==pc>>9)
    return tuple(sorted(exits)),bridge


def select_paths(rows,observations,minimum=256):
    calls=[]
    bridges={}
    for p,t,a,b in choose(observations,minimum):
        require(p in rows and t in rows and rows[p]['exit']=='indirect-call','invalid virtual call')
        k,=targets(rows[p])
        if k not in rows or k>>9!=p>>9 or p>>9==t>>9:
            continue
        exits,bridge=leaf(rows,t)
        if not exits or any(v&~511==0x723e00 for v in (p,t,*bridge)):
            continue
        calls.append((p,t,k,exits,a,b))
        if bridge:
            bridges[t]=bridge
    return calls,bridges


def anchor_shifts(code):
    # On the combined single entry, an extra out-of-line shift helper in
    # driver.cpp renumbers cold functions throughout the compressed engine.
    # Only affect this translation unit. Preserve the original expression.
    import re
    code,n=re.subn(r'^( +)(c->r\[\d\] = shr32_f\(c, [^;]+;)',r'\1[[clang::always_inline]] \2',code,flags=re.M)
    require(n>0 and n==code.count('shr32_f('),'unexpected driver shifts')
    return code


def select_virtual(rows,report):
    require(sha(PROFILE)==DIGEST,'unexpected indirect profile')
    profile=json.loads(PROFILE.read_bytes())
    require(all(report[k]==profile[k] for k in ('sourceMap','wasm')),'different dispatch layout')
    calls,bridges=select_paths(rows,profile['edges']['indirect-call'])
    require(len(calls)==59 and len(bridges)==1,'unexpected virtual pairs')
    return calls,bridges


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--single',action='store_true')
    cli.add_argument('--with-compact',action='store_true',help='include 70 static calls and inline shared targets')
    cli.add_argument('--anchor-indices',action='store_true',help='inline combined driver shifts for chunk reuse')
    args=cli.parse_args()
    if args.anchor_indices and not (args.with_compact and args.single):
        cli.error('--anchor-indices requires --with-compact --single')
    def transform(source,paired):
        rewrite(source,paired,direct=True,virtual=True,compact=args.with_compact,
                inline_shared=args.with_compact,anchor_indices=args.anchor_indices)
    print(json.dumps(build_trial(args.output,not args.single,transform)))
