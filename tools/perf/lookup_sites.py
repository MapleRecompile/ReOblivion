"""Sample TLS identity and bounded list depth at the exterior lookup lock."""
import argparse
import json
import os
from pathlib import Path
import sys

from tools.analyze.pe import require
from tools.perf import lock_sites
from tools.perf.lock_soak import RUNTIME
from tools.perf.scalar_soak import SOAK

DIGEST='96c516d059c4e0fab289ff499898698836986d693faab5dcbd3914ca4a28602a'
FIELDS=('hits','invalid','changed','same','repeat','found','end','truncated','nodes','overflow',
        'sameObject','highKey','clearCandidate','firstNode')


def extend(source):
    code=lock_sites.extend(source)
    start='static inline U lock_fast('
    end='    pc=target; sp=a+8;'
    require(code.count(start)==code.count(end)==1,'unexpected lookup hook')
    return code.replace(start,Path(__file__).with_suffix('.inc').read_text()+'\n'+start).replace(
        end,'    if (!exiting && addr==guest+0xad5b00u && target==0x41cd8eu) inspect_lookup(a);\n'+end)


def prepare(host):
    return lock_sites.prepare(host,extension=extend,digest=DIGEST)


def instrument(routes):
    lock_sites.instrument(routes)
    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected lookup probe site '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    edit(RUNTIME,[('lockBatch,lockCount,','''lockBatch,lockCount,
    resetLookups:()=>candidate.lookupReset(),
    lookupCounts:()=>Array.from({length:14},(_,i)=>Number(candidate.lookupCount(i))),
    lookupCallers:()=>{
      const entries=[];
      for (let i=0;i<32;i++) {
        const row=candidate.lookupCaller(i);
        if (!row) break;
        entries.push([Number(row&0xffffffffn),Number(row>>32n)]);
      }
      return entries;
    },''')])
    edit(SOAK,[
        ('  let previousSites=rt.lockSites();','''  let previousSites=rt.lockSites();
  rt.resetLookups();
  const lookupRows=[];
  let peakLookup=null;'''),
        ('        previousSites=sites;','''        previousSites=sites;
        const counts=rt.lookupCounts();
        lookupRows.push(counts);
        if (!peakLookup || peakLookup.hits<counts[0])
          peakLookup={frame,hits:counts[0],callers:rt.lookupCallers()};
        rt.resetLookups();'''),
        ('siteRows:siteRows.splice(0)','siteRows:siteRows.splice(0),lookupRows:lookupRows.splice(0),peakLookup'),
        ('          frameRows=[];', '          frameRows=[];\n          peakLookup=null;')])

def check(row,hits):
    require(len(row)==len(FIELDS) and all(type(x) is int and x>=0 for x in row),'invalid lookup row')
    total,bad,changed,same,repeat,found,end,cut,nodes,overflow,again,high,clear,first=row
    valid=changed+same
    require(total==hits==bad+valid and found+end+cut==valid and
            repeat<=again<=max(0,valid-1) and max(high,overflow)<=valid and
            first<=found<=nodes<=64*valid and clear<=min(found,changed) and found-clear<=same,
            'inconsistent lookup counts')


def summarize(rows):
    require(not rows[0]['lookupRows'] and rows[0]['peakLookup'] is None,'unexpected lookup warmup')
    windows=[]
    for prev,cur in zip(rows,rows[1:]):
        probes=cur['lookupRows']
        require(len(probes)==len(cur['siteRows'])==cur['frame']-prev['frame']>0,'incomplete lookup rows')
        for row,site in zip(probes,cur['siteRows']):
            check(row,site[1])
        i=max(range(len(probes)),key=lambda j:probes[j][0])
        peak=cur['peakLookup']
        require(peak['frame']==prev['frame']+i+1 and peak['hits']==probes[i][0],'wrong peak frame')
        callers=peak['callers']
        require(len(callers)<=32 and len({pc for pc,n in callers})==len(callers) and
                all(type(pc) is int and 0x400000<=pc<0xb50000 and type(n) is int and n>0 for pc,n in callers)
                and sum(n for _,n in callers)+probes[i][9]+probes[i][1]==peak['hits'] and
                (not probes[i][9] or len(callers)==32),'invalid caller totals')
        windows.append(dict(frame=peak['frame'],peak=dict(zip(FIELDS,probes[i])),
                            totals=dict(zip(FIELDS,map(sum,zip(*probes)))),
                            callers=sorted(callers,key=lambda x:-x[1])))
    return windows


def verify(data):
    require(lock_sites.verify(data,digest=DIGEST)==data['summary']['lockSites'],'incorrect lock summaries')
    return summarize(data['reload']['soak'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=lock_sites.run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,
                        observer=sys.modules[__name__])
    data['summary']['lookups']=verify(data)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['lookups'][-1])
