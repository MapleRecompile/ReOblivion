"""Diagnose outdoor DrawIndexedPrimitive waits. --reuse trials equivalent pipeline keys."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import quick_soak

DRAW='@com!IDirect3DDevice9#82.DrawIndexedPrimitive'


def instrument(routes,reuse):
    module='/tools/perf/draw_prepare.mjs'
    routes[module]=('text/javascript',Path(__file__).with_suffix('.mjs').read_bytes)
    def edit(name,changes):
        mime,read=routes[name]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'missing draw probe marker '+old)
            code=code.replace(old,new)
        routes[name]=(mime,lambda:("import * as prep from '"+module+"';\n"+code).encode())

    # Keep the actual promise identities, ordering, and all retry semantics.
    edit('/web/gpu/display.mjs',[
        ('if (allocations.get(key)!==row) row.gpu?.destroy();\n      });',
         """if (allocations.get(key)!==row) row.gpu?.destroy();
      });
      prep.tag(row.ready,key.startsWith('vb/')?'vertex':key.startsWith('ib/')?'index':'surface');""")])
    edit('/web/gpu/fixed.mjs',[
        ('row.pipeline=pipeline;\n    });',"""row.pipeline=pipeline;
    });
    prep.tag(row.ready,'fixed');""")])
    program=[('const buckets=new Array(512);','const trialKeys=prep.keys(),buckets=new Array(512);'),
             ('bucket.push(row);','trialKeys.link(row.ready,fields,elements);\n      bucket.push(row);')]
    if reuse:
        # A triangle-list pipeline has no stripIndexFormat. Retain the
        # actual width for validation and the dynamic setIndexBuffer call.
        key='strip===false && indexSize===4?2:indexSize'
        program.extend([('decl:id(elements)','decl:id(trialKeys.declaration(elements))'),
                        ('a.indexSize===packet.indexSize',
                         'a.indexSize===(strip===false && packet.indexSize===4?2:packet.indexSize)'),
                        ('stride*19+indexSize+cull','stride*19+('+key+')+cull'),
                        ('format,indexSize,cull,mask,\n        compare,write,depth,strip,',
                         'format,indexSize:'+key+',cull,mask,\n        compare,write,depth,strip,')])
    edit('/web/gpu/programmable.mjs',program)
    edit('/tests/host/exterior_soak.mjs',[
        ('await checkpoint(sample());','await checkpoint({...sample(),preparation:prep.take()});'),
        ("else if (stop.blocked==='io') io++;","else if (stop.blocked==='io') {prep.blocked(stop);io++;}"),
        ('pages?.wake(frame+1,duration,stop.wake??stop);',
         '''pages?.wake(frame+1,duration,stop.wake??stop);
        prep.wake(frame+1,duration,stop.wake??stop);'''),
        ('yieldMs:parked});','yieldMs:parked,preparation:prep.take()});')])


def summarize(samples):
    starts=Counter()
    totals={}
    for prev,row in zip(samples,samples[1:]):
        details=row['preparation']
        starts.update(details['starts'])
        count,elapsed=Counter(),Counter()
        for frame,thread,site,kind,us in details['wakes']:
            require(prev['frame']<frame<=row['frame'] and type(us) is int and us>=0,
                    'invalid draw preparation interval')
            count[thread,site]+=1
            elapsed[thread,site]+=us
            dst=totals.setdefault(hex(site),{}).setdefault(kind,dict(count=0,totalUs=0,maxUs=0))
            dst['count']+=1
            dst['totalUs']+=us
            dst['maxUs']=max(dst['maxUs'],us)
        expected=[s for s in row['demand'].get('wakes',{}).get('sites',[]) if s['symbol']==DRAW]
        require(dict(count)=={(s['thread'],s['site']):s['count'] for s in expected} and
                dict(elapsed)=={(s['thread'],s['site']):s['totalUs'] for s in expected},
                'draw preparation and scheduler wakes disagree')
    return dict(beforeSoak=samples[0]['preparation']['starts'],duringSoak=starts,drawWakes=totals)


def run(image,chrome,key,build,resolution,seconds,batch,reuse):
    original=quick_soak.seed
    def setup(routes,*args):
        original(routes,*args)
        instrument(routes,reuse)
    with patch.object(quick_soak,'seed',setup):
        result=quick_soak.check(image,chrome,key,build,resolution,seconds,batch)
    result['drawPreparation']=dict(reuse=reuse,**summarize(result['reload']['soak']))
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--resolution',choices=quick_soak.exterior.SIZES,default='1920x1080')
    cli.add_argument('--soak',type=int,choices=(30,60,90,120),default=30)
    cli.add_argument('--batch',action='store_true')
    cli.add_argument('--reuse',action='store_true')
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution,
               args.soak,args.batch,args.reuse)
    with args.output.open('x') as out:
        out.write(json.dumps(report)+'\n')
    print(report['drawPreparation'])
