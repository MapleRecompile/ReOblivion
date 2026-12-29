"""Quick 1080p two-order trial counting completed whole-loop lookups in A."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import ROOT,require
from tools.perf import quick_soak

PAIR='1d1284d3b819b1224192865df4a154f2dc03c84d05463d15f82f779406deabbb'
BUILD=ROOT/'build/fps-lookup-batch/pair'
SOAK='/tests/host/exterior_soak.mjs'
SWITCH=quick_soak.switch_order


def instrument(routes,*,setters=False):
    # Extend only this temporary server's paired-frame implementation.
    SWITCH(routes)
    mime,read=routes[SOAK]
    text=read().decode()
    for old,new in [
        ('let run=kernels[pattern[0]];', '''const counts=()=>[w.lookup_count(0)>>>0,w.lookup_count(1)>>>0];
  let lookup=[counts()];
  let run=kernels[pattern[0]];'''),
        ('run=kernels[pattern[++index%pattern.length]];', '''lookup.push(counts());
      run=kernels[pattern[++index%pattern.length]];'''),
        ('const result={pattern,rows};','''const result={pattern,rows,lookup};
      lookup=[lookup.at(-1)];''')]:
        require(text.count(old)==1,'unexpected paired frame hook: '+old)
        text=text.replace(old,new)
    if setters:
        require(text.count('w.lookup_count(')==2,'missing pair of counter exports')
        text=text.replace('w.lookup_count(','w.setter_count(').replace('{pattern,rows,lookup}', '{pattern,rows,setters:lookup}')
    routes[SOAK]=(mime,lambda:text.encode())


def summarize(samples,*,setters=False):
    require(len(samples)==3,'expected two lookup windows')
    result={}
    previous=None
    for sample,pattern in zip(samples[1:],('ABBABAAB','BAABABBA')):
        pair=sample['paired']
        n=len(pair['rows'])
        counters=pair['setters' if setters else 'lookup']
        require(pair['pattern']==pattern and n>=40 and len(counters)==n+1 and
                all(len(row)==2 and all(type(v) is int and 0<=v<2**32 for v in row)
                    for row in counters),'invalid lookup counters')
        require(previous is None or previous==counters[0],'discontinuous counters')
        previous=counters[-1]
        active=[]
        for i,(before,after) in enumerate(zip(counters,counters[1:])):
            delta=[a-b for a,b in zip(after,before)]
            require(min(delta)>=0,'counter decreased')
            if pattern[i%8]=='B':
                require(not any(delta),'control incremented lookup counter')
            elif 32<=i<n-n%8:
                active.append(delta)
        require(len(active)==(n//8-4)*4,'missing balanced A frames')
        def stats(column):
            hits=sum(column)
            return dict(hits=hits,mean=hits/len(column),framesWithHits=sum(v>0 for v in column),
                        min=min(column),max=max(column))
        labels=('front','tail') if setters else ('eight','five')
        result[pattern]=dict(frames=len(active),**dict(zip(labels,map(stats,zip(*active)),strict=True)))
    return result


def check(image,chrome,key):
    require(quick_soak.digest(BUILD/'oblivion.wasm')==PAIR,'unexpected lookup build')
    with patch.object(quick_soak,'switch_order',instrument):
        data=quick_soak.check(image,chrome,key,BUILD,'1920x1080',60,batch=True,alternate=True)
    require(data['reload']['wasmSha256']==PAIR,'unexpected trial hash')
    result=summarize(data['reload']['soak'])
    for pattern,counts in result.items():
        require(data['summary']['orders'][pattern]['A']['n']==counts['frames'],'unaligned frame groups')
    data['summary']['lookup']=result
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm)
    with args.output.open('x') as report:
        report.write(json.dumps(result)+'\n')
    print(result['summary']['orders'],result['summary']['lookup'])
