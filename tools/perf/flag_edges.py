"""Rank possible dead arithmetic flags on a conditional edge. Never rewrites guest code."""
import json
import re
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT,ROOT,require
from tools.build_client import sha
from tools.perf.branch_chains import EXCLUDED
from tools.perf.defer_state import FLAGS,FUNCTION,TAIL,replaced,value
from tools.perf.play_dispatch import prepare

# Only model simple guest loads in integer expressions. The hypothetical
# guarded case still needs range checks and exact trap and budget exits.
LOAD=re.compile(r'\brd(?:8|16|32)\(([^();]+|\([^();]+\))\)')
ADDRESS=re.compile(r'(?:c->r\[[0-7]\]|0x[0-9a-f]+u|[ ()+*-])+')


def after_reads(code):
    lines=[]
    simple_address=False
    for line in code.splitlines():
        def read(m):
            known=ADDRESS.fullmatch(m[1]) or (simple_address and m[1]=='ad_')
            return '0' if known else m[0]
        lines.append(LOAD.sub(read,line))
        # Some CMP blocks use a temporary in the immediately preceding
        # instruction. Never carry this hint across a scope or another line.
        temp=re.fullmatch(r'\s*uint32_t ad_ = ([^;]+);\s*',line)
        simple_address=bool(temp and ADDRESS.fullmatch(temp[1]))
    return replaced('\n'.join(lines))


def opportunities(bodies,overwrite):
    writes={pc:overwrite(body) for pc,body in bodies.items()}
    candidates={}
    for pc,body in bodies.items():
        tail=TAIL.search(body)
        if not tail:
            continue
        flags=dict(FLAGS.findall(tail[1]))
        condition=tail[2][-2:]
        if (condition not in flags or len(flags)!=tail[1].count(';') or
                not all(map(value,flags.values()))):
            continue
        # The taken/not-taken decision still needs its own flag.
        unused=set(flags)-{condition}
        targets=[int(s,16) for s in tail.group(3,4)]
        if targets[0]==targets[1]:
            continue
        edges={target:unused & writes.get(target,set()) for target in targets}
        if any(edges.values()):
            candidates[pc]=edges
    return candidates


def summarize(edges,counts):
    # At most one successor can execute, regardless of the number of edges.
    train={pc:a for pc,a,_ in counts}
    held={pc:b for pc,_,b in counts}
    ranked=sorted(edges,key=lambda pc:(-train.get(pc,0),pc))
    def total(samples):
        def weight(where):
            return sum(samples.get(p,0) for p in ranked if where(p))
        return dict(samples=sum(samples.values()),anyTarget=weight(lambda p:True),
                    bothTargets=weight(lambda p:all(edges[p].values())),
                    commonFlag=weight(lambda p:set.intersection(*edges[p].values())),
                    parity=weight(lambda p:any('pf' in v for v in edges[p].values())),
                    crossZone=weight(lambda p:any(t>>9!=p>>9 and v for t,v in edges[p].items())),
                    maxStores=sum(samples.get(p,0)*max(map(len,edges[p].values())) for p in ranked))
    return dict(sources=len(edges),train=total(train),held=total(held),
                top=[dict(pc=hex(p),train=train[p],held=held[p],
                          targets={hex(t):sorted(v) for t,v in edges[p].items()})
                     for p in ranked[:10] if train.get(p,0)])


def report():
    path=REPORT/'ordinary-blocks-d8300c31d256-512.json'
    require(sha(path)=='080b378601002cee0d5862837557e1f7d07649b8ecaee2bd5e390ae6245016a5',
            'unexpected ordinary histogram')
    sample=json.loads(path.read_bytes())['ordinary']
    with TemporaryDirectory() as tmp:
        src=Path(tmp)/'src'
        prepare(ROOT/'generated/post',src,'visits')
        regions=src/'regions.cpp'
        digest=sha(regions)
        require(digest=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
                'unexpected regions')
        bodies={int(pc,16):body for pc,body in FUNCTION.findall(regions.read_text())}
    require(len(bodies)==9042,'unexpected block set')
    result=dict(source=digest,histogram=sha(path),blocks=len(bodies),
                excludedZones=list(map(hex,sorted(EXCLUDED))))
    for key,func in [('strict',replaced),('guarded',after_reads)]:
        edges=opportunities(bodies,func)
        result[key]=summarize(edges,sample['counts'])
        remaining={p:e for p,e in edges.items() if p&~511 not in EXCLUDED}
        result[key]['otherSources']=summarize(remaining,sample['counts'])
    return result


if __name__=='__main__':
    print(json.dumps(report(),indent=2))
