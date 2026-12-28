"""Private straight-line zone experiment: retain a local target and defer dead flag stores."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, sha
from tools.perf.paired_walk import rename
from tools.perf.zone_state import prepare

FUNCTION=re.compile(r'void hot_([0-9a-f]{8})\(X86 \*RECOMP_CTX c\) \{\n([\s\S]*?)\n\}')
FLAGS=re.compile(r'c->eflags_([czsopa]f) = ([^;\n]+);')
JUMP=r'c->eip = 0x[0-9a-f]+u; recomp_jump\(c, 0x([0-9a-f]+)u\); return;'
TAIL=re.compile(r'((?:        c->eflags_[czsopa]f = [^;\n]+;\n){5,6})    \}\n'
                r'    if \((!?c->eflags_[czsopa]f)\) \{ '+JUMP+r' \}  /\* [^\n]+ \*/\n    '+JUMP+r'\Z')
EDGE=re.compile(r'        if \(c->eip == 0x([a-f0-9]+)u\) \{ --left; goto L_([0-9a-f]{8}); \}')
SITE=re.compile(r'        hot_([0-9a-f]{8})\(c\);\n        prev=0x([a-f0-9]+)u;\n'
                r'        if \(!left \|\| reob_fault\) return true;\n'
                r'((?:        if \(c->eip == [^\n]+\n)+)        return true;')

# Only integer casts, arithmetic and fixed register indices can precede
# an unconditional overwrite. In particular rd*/wr* are barriers.
PURE=re.compile(r'(?:uint(?:8|16|32|64)_t|c->r\[[0-7]\]|0x[0-9a-f]+u|(?:a_|b_|rf_|r_|v_|ad_)|'
                r'\d+u?|[\s()=;&|^,+-]|>> 8\b)+')
def replaced(code):
    written=set()
    for raw in code.splitlines():
        line=re.sub(r'/\*.*?\*/','',raw).strip()
        if line in ('','{','}'):
            continue
        if ('c->eflags_' in line):
            m=FLAGS.fullmatch(line)
            if not m or not value(m[2]):
                break
            written.add(m[1])
        elif not PURE.fullmatch(line) or re.search(r'\w+\s*\(',line):
            break
    return written


def value(expr):
    if expr in ('0','(r_ == 0)','parity8(r_)','((a_ ^ b_ ^ r_) >> 4) & 1u'):
        return True
    for width in (8,16,32):
        if expr in (f'(r_ >> {width-1}) & 1u',f'(uint32_t)((rf_ >> {width}) & 1u)',
                    f'(uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> {width-1}) & 1u',
                    f'(uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> {width-1}) & 1u'):
            return True
    return False


def specialize(src,flags=True):
    funcs={int(pc,16):body for pc,body in FUNCTION.findall(src)}
    overwrite={pc:replaced(body) for pc,body in funcs.items()}
    selected={}
    metrics=Counter()
    def site(m):
        pc=int(m[1],16)
        require(pc==int(m[2],16) and pc in funcs,'unrecognized zone body')
        edges={int(x,16) for x,y in EDGE.findall(m[3]) if int(x,16)==int(y,16)}
        require(len(edges)==m[3].count('goto'),'unknown continuation')
        metrics['sites']+=1
        metrics['edges']+=len(edges)
        tail=TAIL.search(funcs[pc]) if flags else None
        if tail:
            stores=dict(FLAGS.findall(tail[1]))
            condition=tail[2][-2:]
            if condition in stores and len(stores)==tail[1].count(';') and all(map(value,stores.values())):
                metrics['tested']+=1
                for branch,target in enumerate(tail.group(3,4)):
                    dst=int(target,16)
                    if dst not in edges or not stores.keys()<=overwrite[dst]:
                        continue
                    # Do not bypass an injected loop accelerator at the target.
                    if f'L_{dst:08x}:\n        hot_{dst:08x}(c);' not in src:
                        continue
                    negate='!' if bool(branch)!=tail[2].startswith('!') else ''
                    predicate=negate+'('+stores[condition]+')'
                    guard=f'        if (room && !reob_fault && {predicate}) {{ c->eip=0x{target}u; return; }}\n'
                    selected[pc]=(tail.start(1),guard)
                    metrics['deferred']+=1
                    metrics['outputs']+=len(stores)-1
                    break
        code=m[0].replace('        prev=', '        const uint32_t next=c->eip;\n        prev=')
        code=code.replace('if (c->eip ==','if (next ==')
        if pc in selected:
            code=code.replace(f'hot_{m[1]}(c);',f'hot_{m[1]}(c,left!=0);')
        return '        {\n'+code+'\n        }'
    body=SITE.sub(site,src)
    require(metrics['sites']>0 and metrics['edges']==src.count('goto L_'),'incomplete zone coverage')
    def function(m):
        record=selected.get(int(m[1],16))
        if not record:
            return m[0]
        pos,guard=record
        i=m.start(2)-m.start()+pos
        return (m[0][:i]+guard+m[0][i:]).replace('X86 *RECOMP_CTX c)', 'X86 *RECOMP_CTX c,bool room)')
    return FUNCTION.sub(function,body),metrics,selected


def pair(source,dest,flags):
    prepare(source,dest,False)
    code,metrics,_=specialize((source/'regions.cpp').read_text(),flags)
    (dest/'prefix.cpp').write_text(rename(code))
    m=json.loads((dest/'manifest.json').read_text())
    m['files']['prefix.cpp']=sha(dest/'prefix.cpp')
    m['generator']['tools/perf/defer_state.py']=sha(Path(__file__))
    (dest/'manifest.json').write_text(json.dumps(m,indent=2,sort_keys=True)+'\n')
    return metrics


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--cache',type=Path)
    cli.add_argument('--target-only',action='store_true')
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide fresh output')
    with TemporaryDirectory() as work:
        dest=Path(work)/'source'
        print(pair(args.source,dest,not args.target_only),flush=True)
        print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
