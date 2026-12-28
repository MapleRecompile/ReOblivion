"""Sample committed imports on frames 3 and 11 after each mouse turn in a local quick soak."""
import argparse
import json
import os
from pathlib import Path
from statistics import median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import quick_soak

# Counters already exist. Read only four times per turn, after Present has
# committed. The timed interval therefore includes the opening snapshot.
SAMPLER = """
  const panPairs=[];
  let trigger,open,first;
  function panSample(moved) {
    if (moved) {
      if (open) rt.panSites(undefined);
      trigger=frame;
      first=open=undefined;
    }
    if (!(trigger>=32)) return;
    const offset=frame-trigger;
    if (![2,3,10,11].includes(offset)) return;
    const at=performance.now(),counts=rt.panImports();
    if (offset===2 || offset===10) {
      rt.panSites(new Map());
      open={counts,pollTurns,atFrame:previous,draws:panDraws,us:Math.round((performance.now()-at)*1000)};
      return;
    }
    const sites=rt.panSites(undefined);
    const calls={};
    let committed=0;
    for (const [symbol,total] of counts) {
      const delta=total-(open.counts.get(symbol)??0);
      if (delta) calls[symbol]=delta;
      committed+=delta;
    }
    if ([...sites.values()].reduce((n,r)=>n+r[1],0)!==committed) throw Error("unmatched pan counters");
    const row={frame,turns:pollTurns-open.pollTurns,draws:panDraws-open.draws,
      elapsedUs:Math.round((previous-open.atFrame)*1000),snapshotUs:open.us,calls,
      sites:[...sites.values()].sort((a,b)=>b[1]-a[1]).slice(0,64)};
    if (offset===3) first=row;
    else panPairs.push({trigger,first,control:row});
    open=undefined;
  }
  let panDraws=0;
"""


def instrument(routes):
    def edit(name, changes):
        mime, read = routes[name]
        code = read().decode()
        for old, new in changes:
            require(code.count(old)==1, 'unexpected pan probe marker '+old)
            code = code.replace(old, new)
        routes[name] = (mime, lambda: code.encode())
    edit('/web/host/startup.mjs', [
        ('  const counters=new Map();', '  const counters=new Map(); let observed;'),
        ('    binding.counter.count++;', '''    binding.counter.count++;
    if (observed) {
      const hit=observed.get(next);
      if (!hit) observed.set(next,[next,1,binding.symbol]);
      else {
        hit[1]++;
        if (hit[2]!==binding.symbol) hit[2]='mixed';
      }
    }'''),
        ('return { handle, advance,', '''return { panSites(map) {
      const previous=observed; observed=map; return previous;
    }, handle, advance,''')])
    edit('/web/host/runtime.mjs', [
        ('return {step,poll,pollBatch,', 'return {panImports:host.completed,panSites:host.panSites,step,poll,pollBatch,')])
    edit('/tests/host/exterior_soak.mjs', [
        ('  function sample() {', SAMPLER+'  function sample() {'),
        ('    programs=0;', '    panDraws+=programs; programs=0;'),
        ('        if (at>=nextTurn) {', '        panSample(at>=nextTurn);\n        if (at>=nextTurn) {'),
        ('yieldMs:parked});', 'yieldMs:parked,panPairs});')])


def return_deltas(pairs):
    '''A PC missing from a full table has at most the last retained count.'''
    names={}
    def read(row):
        sites=row['sites']
        require(all(a[1]>=b[1] for a,b in zip(sites,sites[1:])), 'unordered return PCs')
        bound=sites[-1][1] if len(sites)==64 else 0
        for pc,_,name in sites:
            names.setdefault(pc,set()).add(name)
        return {pc:(n,n) for pc,n,_ in sites}, (0,bound)
    limits=[(read(p['first']),read(p['control'])) for p in pairs]
    result=[]
    for pc,symbols in names.items():
        delta=[]
        for (a,default_a),(b,default_b) in limits:
            low,high=a.get(pc,default_a)
            other_low,other_high=b.get(pc,default_b)
            delta.append((low-other_high,high-other_low))
        low,high=map(median,zip(*delta))
        if low>0 or high<0:
            result.append(dict(returnPC=hex(pc),symbols=sorted(symbols),minimum=low,maximum=high))
    return sorted(result,key=lambda r:-min(abs(r['minimum']),abs(r['maximum'])))


def summarize(samples):
    require(len(samples)==2, 'expected 30 seconds')
    end=samples[-1]
    pairs=end['panPairs']
    require(1<=len(pairs)<=21, 'missing or excessive turns')
    symbols=set()
    last=0
    for pair in pairs:
        frame=pair['trigger']
        require(type(frame) is int and frame>=32 and frame>last and frame+11<=end['frame'],
                'overlapping pan comparison')
        last=frame+11
        for row, offset in zip((pair['first'],pair['control']), (3,11)):
            calls=row['calls']
            require(row['frame']==frame+offset and
                    all(type(row[k]) is int for k in ('turns','draws','elapsedUs','snapshotUs')) and
                    row['draws']>0 and row['elapsedUs']>row['snapshotUs']>=0 and
                    all(type(n) is int and n>0 for n in calls.values()) and
                    calls.get('@com!IDirect3DDevice9#17.Present')==1 and sum(calls.values())<=row['turns'],
                    'invalid pan sample')
            sites=row['sites']
            require(0<len(sites)<=64 and len({r[0] for r in sites})==len(sites) and
                    all(type(pc) is int and 0<pc<2**32 and type(n) is int and n>0 and
                        (name in calls or name=='mixed') for pc,n,name in sites) and
                    sum(n for _,n,_ in sites)<=sum(calls.values()),'invalid return PCs')
            symbols.update(calls)
    def difference(fn):
        return median(fn(p['first'])-fn(p['control']) for p in pairs)
    changes={key:difference(lambda row:row['calls'].get(key,0)) for key in sorted(symbols)}
    return dict(events=len(pairs), medianDelta={**{k:difference(lambda row:row[k])
                for k in ('turns','draws','elapsedUs','snapshotUs')},
                'committed':difference(lambda r:sum(r['calls'].values()))},
                calls={k:v for k,v in sorted(changes.items(),key=lambda item:-abs(item[1])) if v})


def run(image, chrome, key, build):
    original=quick_soak.seed
    def setup(routes,*args):
        original(routes,*args)
        instrument(routes)
    with patch.object(quick_soak,'seed',setup):
        result=quick_soak.check(image,chrome,key,build,'1920x1080',30,True)
    result['panImports']=summarize(result['reload']['soak'])
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as out:
        out.write(json.dumps(report,separators=(',',':'))+'\n')
    print(report['panImports'])
    print(return_deltas(report['reload']['soak'][1]['panPairs'])[:10])
