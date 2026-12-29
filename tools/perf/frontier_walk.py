"""Measure ordered-list skips and checked paths into the late edge-cost lookup."""
import argparse
import json
import os
from pathlib import Path
import sys
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach,lock_cache,lock_sites,lock_soak,opt_soak,plane_soak
from tools.perf.scalar_soak import SOAK

DIGEST='1d4494eb23375704798d152e5aa7da30ab776f80da4a35658faef8b6cd314f68'
WASM='f71cdcdd5a68b615a1b39f6c1f8f93d5762e5bf0fac7be617a354ccaf3682030'
FIELDS=('parent','cost','distance','initial','expand','root','checked','repeat','groups','skipped')

CODE='''static volatile Counter GLOBAL parent_hits,cost_hits,distance_hits,first_hits,next_hits,root_hits,checked_hits,repeat_hits;
static volatile U GLOBAL last_candidate,last_actor;
EXPOSE(pathCount) Counter pathCount(U i) {
    Counter a=parent_hits,b=cost_hits,c=distance_hits,d=first_hits,e=next_hits,f=root_hits,g=checked_hits,h=repeat_hits;
    return i==0?a:i==1?b:i==2?c:i==3?d:i==4?e:i==5?f:i==6?g:h;
}
EXPOSE(pathReset) void pathReset(void) { last_candidate=last_actor=0; }
static void edge_path(U a) {
    if (bytes<36 || a>bytes-36 || load(guest+a+24)!=0x41d1b7 ||
        load(guest+a+28)!=0x32 || load(guest+a+32)!=0x4ae41b) return;
    parent_hits++;
    if (bytes<248 || a>bytes-248 || load(guest+a+60)!=0x66a2f0) return;
    cost_hits++;
    if (load(guest+a+92)!=0x66a7fb) return;
    distance_hits++;
    U caller=load(guest+a+116);
    U initial=caller==0x669573 && load(guest+a+164)==0x66a020;
    U expand=caller==0x669729 && load(guest+a+180)==0x66a074;
    if (!initial && !expand) return;
    first_hits+=initial; next_hits+=expand;
    if (load(guest+a+(caller==0x669573 ? 220 : 244))!=0x674594) return;
    root_hits++;
    U candidate=load(guest+a+128),actor=load(guest+a+132);
    if (candidate<65536 || candidate>bytes-8 || bytes<0xae4f0c ||
        load(guest+candidate+4)!=load(guest+a+64) ||
        load(guest+a+64)+0x44!=load(regs+12) || load(guest+a+68)!=actor ||
        load(guest+a+96)!=actor || load(guest+0xae4f08)!=actor || load(guest+a+136)!=1) return;
    checked_hits++;
    if (candidate==last_candidate && actor==last_actor) repeat_hits++;
    last_candidate=candidate; last_actor=actor;
}
'''


def extend(source):
    body=lock_sites.extend(source)
    marker='static inline U lock_fast('
    hit='    addr+=guest;'
    require(body.count(marker)==body.count(hit)==1,'unexpected cached lock')
    return body.replace(marker,CODE+marker).replace(hit,
        '    if (!exiting && addr==0xad5b00u && target==0x41cd8eu) edge_path(a);\n'+hit)


def prepare(host):
    return lock_sites.prepare(host,extension=extend,digest=DIGEST)


def instrument(routes):
    lock_sites.instrument(routes)
    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected path hook '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())
    edit(lock_soak.RUNTIME,[('lockBatch,lockCount,','''lockBatch,lockCount,
    pathCounts:()=>{
      const result=Array.from({length:8},(_,i)=>Number(candidate.pathCount(i)));
      candidate.pathReset();
      return [...result,w.frontier_count(0)>>>0,w.frontier_count(1)>>>0];
    },''')])
    edit(SOAK,[
        ('  let previousSites=rt.lockSites();','''  let previousSites=rt.lockSites(),priorPath=rt.pathCounts();
  const pathRows=[];'''),
        ('        previousSites=sites;','''        previousSites=sites;
        const path=rt.pathCounts();
        const delta=path.map((v,i)=>i<8?v-priorPath[i]:(v-priorPath[i])>>>0);
        if (delta.some(Boolean)) pathRows.push([frame,...delta]);
        priorPath=path;'''),
        ('siteRows:siteRows.splice(0)','siteRows:siteRows.splice(0),pathRows:pathRows.splice(0),pathEnd:priorPath')])


def window(prev,cur):
    def valid(nums):
        return len(nums)==len(FIELDS) and all(type(x) is int and 0<=x<2**53 for x in nums)
    totals=[0]*len(FIELDS)
    first=last=prev['frame']
    end=cur['frame']
    biggest=None
    for frame,*values in cur['pathRows']:
        require(type(frame) is int and last<frame<=end and valid(values) and any(values),
                'unexpected path record')
        i=frame-first-1
        parent,cost,distance,initial,expand,root,checked,repeat,groups,skipped=values
        require(parent<=cur['siteRows'][i][1] and
                max(0,checked-1)>=repeat and checked<=root<=initial+expand<=distance<=cost<=parent
                and groups<=skipped and bool(groups)==bool(skipped),'inconsistent walk counts')
        last=frame
        totals=[x+y for x,y in zip(totals,values)]
        if biggest is None or skipped>biggest['skipped']:
            biggest=dict(zip(FIELDS,values),frame=frame,ms=cur['frameRows'][i][0]/1000)
    begin,finish=prev['pathEnd'],cur['pathEnd']
    require(valid(begin) and valid(finish) and all(
        b-a==n if i<8 else max(a,b)<2**32 and (b-a)%2**32==n
        for i,(a,b,n) in enumerate(zip(begin,finish,totals))),'walk checkpoint mismatch')
    return dict(active=len(cur['pathRows']),totals=dict(zip(FIELDS,totals)),peak=biggest)


def analyze(data):
    game=data['reload']
    require(game['wasmSha256']==WASM and data['sidecarSha256']==DIGEST and data['soakSeconds']==120
            and approach.verify(game)==data['summary']['approach'],'unexpected walk build')
    require(opt_soak.verify(data,'distance')['all']==data['summary']['frames']['all'],'invalid timing')
    rows=game['soak']
    require(rows[0]['pathRows']==[],'walk data before first frame')
    lock_soak.verify(rows,timing=True,seconds=120)
    return dict(locks=lock_sites.summarize(rows),walk=[window(p,c) for p,c in zip(rows,rows[1:])])


def run(image,chrome,key,build):
    launch=plane_soak.inline_run
    def measured(image,chrome,key,build,digest,mode,setup,*,module,seconds):
        require(module is lock_cache,'unexpected baseline')
        def probe(routes,host):
            setup(routes,host)
            instrument(routes)
        return launch(image,chrome,key,build,digest,mode,probe,module=sys.modules[__name__],seconds=seconds)
    with patch.object(plane_soak,'inline_run',measured):
        return approach.run(image,chrome,key,build,WASM,seconds=120,preset='distance')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    for name in ('build','chrome','output'):
        cli.add_argument('--'+name,required=True,type=Path)
    cli.add_argument('--from-wasm',required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    print(analyze(data)['walk'][-1])
