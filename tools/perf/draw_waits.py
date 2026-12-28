"""Correlate pipeline promises with draw wakeups in a single-entry outdoor soak."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import ROOT, require


def instrument(routes):
    path='/tools/perf/draw_waits.mjs'
    routes[path]=('text/javascript',(ROOT/path[1:]).read_bytes)

    def edit(name,changes):
        mime,read=routes[name]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'missing pipeline probe marker '+old)
            code=code.replace(old,new)
        require('drawWaitProbe' not in read().decode(),'draw wait binding collision')
        data=("import {waits as drawWaitProbe} from '"+path+"';\n"+code).encode()
        routes[name]=(mime,lambda:data)

    for kind in ('fixed','programmable'):
        fields=',row.fields' if kind=='programmable' else ''
        edit('/web/gpu/'+kind+'.mjs',[
            ('if (!row.pipeline) return {pending:\'io\',ready:row.ready};',
             "if (!row.pipeline) return {pending:'io',ready:drawWaitProbe.observe('"+kind+"',row.ready"+fields+")};")])
    edit('/tests/host/exterior_soak.mjs',[
        ('await checkpoint(sample());','await checkpoint(sample()); drawWaitProbe.start();'),
        ('    frame++;','    frame++; drawWaitProbe.present(frame);'),
        ('yieldMs:parked});','yieldMs:parked,links:drawWaitProbe.take()});')])
    return routes


def validate(rows):
    count=total=slow=0
    for previous,sample in zip(rows,rows[1:]):
        data=sample['links']
        require(not data['dropped'] and not data['live'],'incomplete pipeline history')
        for event in data['rows']:
            require(previous['frame']<event['frame']<=sample['frame'] and
                    event['kind'] in ('programmable','fixed') and type(event['us']) is int and event['us']>=0,
                    'invalid pipeline wait')
            if event['kind']=='programmable':
                require(type(event['repeat']) is bool and
                        all(type(event[k]) is int and event[k]>=0 for k in ('pixel','vertex','decl')),
                        'missing pipeline identifiers')
            count+=1
            total+=event['us']
            slow+=event['us']>=8000
    return dict(promises=count,elapsedUs=total,over8ms=slow)


def run(image,chrome,key,build):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        result=exterior.check(image,chrome,key,soak=120,dispatch=build,poll_soak=True,frame_io=True)
    rows=result['reload']['soak']
    result['reload']['linkSummary']=validate(rows)
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(exterior.soak_summary(result['reload']['soak']),result['reload']['linkSummary'])
