"""Attribute successful Wasm lock acquisitions without logging guest pointers."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
from statistics import median
import sys
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import lock_cache,lock_soak,opt_soak,plane_soak
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST='354bf609b91500c3402d5deabfc7aecef73dbead200ee6da842772756ecc3c1b'
COUNTERS="""static volatile Counter GLOBAL both_count,addr_count,site_count;
EXPOSE(lockSite) Counter lockSite(U i) {
    Counter both=both_count,at=addr_count,site=site_count;
    return i==0?both:i==1?at:i==2?site:0;
}
"""
INCREMENT="""    if (!exiting) {
        U at=addr==0xad5b00u,site=target==0x41cd8eu;
        both_count+=at & site;
        addr_count+=at;
        site_count+=site;
    }
"""


def extend(source):
    marker='static inline U lock_fast('
    hit='hit:\n    addr+=guest;'
    require(source.count(marker)==source.count(hit)==1 and 'EXPOSE(lockSite)' not in source,
            'unexpected lock instrumentation site')
    return source.replace(marker,COUNTERS+marker).replace(hit,'hit:\n'+INCREMENT+'    addr+=guest;')


def compile_helper(host,extension=extend):
    original=lock_cache.extend
    with patch.object(lock_cache,'extend',lambda source:extension(original(source))):
        return lock_cache.compile_helper(host)


def prepare(host,*,extension=extend,digest=DIGEST):
    baseline=lock_cache.prepare(host)
    raw=compile_helper(host,extension)
    require(sha256(raw).hexdigest()==digest,'unexpected site helper')
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('lockBatch,lockCount,','''lockBatch,lockCount,
    lockSites:()=>[candidate.lockCount(0),candidate.lockSite(0),
                    candidate.lockSite(1),candidate.lockSite(2)].map(Number),''')])
    return raw

def instrument(routes):
    mime,read=routes[SOAK]
    code=read().decode()
    for old,new in [
        ('  const locks=[];', '''  const locks=[],siteRows=[];
  let previousSites=rt.lockSites();'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const sites=rt.lockSites();
        siteRows.push(sites.map((n,i)=>n-previousSites[i]));
        previousSites=sites;'''),
        # sample() also runs at frame zero, before any timed window.
        ('lockHits:rt.lockCount(),','lockHits:rt.lockCount(),sites:previousSites,siteRows:siteRows.splice(0),')]:
        require(code.count(old)==1,'unexpected site hook '+old)
        code=code.replace(old,new)
    routes[SOAK]=(mime,lambda:code.encode())


def check(row,hits):
    require(len(row)==4 and all(type(v) is int and 0<=v<2**53 for v in row),'invalid site counters')
    enter,both,addr,site=row
    require(both<=min(addr,site) and addr+site-both<=enter<=hits,'invalid site intersection')


def summarize(rows):
    first=rows[0]
    check(first['sites'],first['lockHits'])
    require(not first['siteRows'],'pre-roll in site rows')
    windows=[]
    for before,after in zip(rows,rows[1:]):
        start=before['frame']
        count=after['frame']-start
        values,locks,frames=(after[k] for k in ('siteRows','locks','frameRows'))
        check(after['sites'],after['lockHits'])
        require(len(values)==len(locks)==len(frames)==count>0,'missing site rows')
        for row,hits in zip(values,locks):
            check(row,hits)
        columns=list(zip(*values))
        require([sum(col)+v for col,v in zip(columns,before['sites'])]==after['sites'],
                'site totals disagree')
        def detail(i):
            return dict(frame=start+i+1,ms=frames[i][0]/1000,draws=frames[i][1],
                        locks=locks[i],counts=values[i])
        windows.append(dict(frames=count,medians=[median(col) for col in columns],
                            sums=[sum(col) for col in columns],
                            slowest=detail(max(range(count),key=lambda i:frames[i][0])),
                            busiest=detail(max(range(count),key=lambda i:values[i][1]))))
    return dict(fields=['enter','both','address','return'],windows=windows)


def verify(data,*,digest=DIGEST):
    require(data['reload']['wasmSha256']==LEAN_COLD and data['sidecarSha256']==digest and
            data['soakSeconds']==120,'unexpected site trial')
    opt_soak.verify(data,'control')
    rows=data['reload']['soak']
    lock_soak.verify(rows,timing=True,seconds=120)
    return summarize(rows)


def run(image,chrome,key,build,*,observer=None):
    observer=observer or sys.modules[__name__]
    launch=plane_soak.inline_run

    def measured(image,chrome,key,build,digest,mode,setup,*,module,seconds):
        require(module is lock_cache,'unexpected baseline')
        def probe(routes,host):
            setup(routes,host)
            observer.instrument(routes)
        return launch(image,chrome,key,build,digest,mode,probe,module=observer,seconds=seconds)

    with patch.object(plane_soak,'inline_run',measured):
        data=opt_soak.run(image,chrome,key,build,LEAN_COLD,seconds=120)
    data['summary']['lockSites']=verify(data,digest=observer.DIGEST)
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['lockSites'])
