"""Probe the original fourth exit button and retain the first outdoor boundary."""
import argparse
import json
import math
import os
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_escape import escape_path, review
from tools.trace_passage import number, run
from tools.trace_sewer import activation


def selection(leg):
    gate=activation(leg.get('exit'),0x4bed7)
    choice=review(leg)
    message=leg['message']
    button=message['buttons'][-1]
    click=leg.get('click')
    require(click and click==message['n'] and button['hover'] and button['focus']==1 and
            math.dist(button['center'],message['cursor'])<3,'exit choice was not confirmed')
    before=[r for r in leg['changes'] if r['n']<=click]
    require(before and number(before[-1]['id'])==0x272f2 and before[-1]['mq']==84 and
            before[-1]['cg']==88 and 1001 in before[-1]['menus'] and before[-1]['amulet']['count']==1,
            'wrong pre-exit state')
    closed=next((r['n'] for r in leg['changes'] if r['n']>click and 1001 not in r['menus']),None)
    require(closed and closed==leg.get('result',{}).get('n'),'menu did not close')
    return dict(gate=gate,callback=choice['callback'],opened=choice['opened'],click=click,button=7,closed=closed)


def boundary(current):
    b,stop=current['build'],current['stop']
    leg=b['escape']
    choice=selection(leg)
    rows=[r for r in leg['changes'] if r['n']>=choice['closed']]
    shifts=[]
    for r in rows:
        state=dict(cell=r['id'],mq=r['mq'],stage88=88 in r['stages'],loading=1007 in r['menus'],
                   hud=1004 in r['menus'],amulet=r['amulet']['count'])
        if not shifts or shifts[-1]['state']!=state:
            shifts.append(dict(n=r['n'],position=[round(r[k],3) for k in 'xyz'],state=state))
    # The script consumes getbuttonpressed immediately. An observed 255
    # after closing is not a button index. Check quest progress separately.
    result=dict(mode='Node, simulated display, sewer exit diagnostic, 1.0.228',wasmSha256=b['wasmSha256'],
                sourceRevisions=b['saveProbe']['before'],review=choice,changes=shifts,
                sceneSwaps=b['sceneSwaps'],pendingPages=b['pageReuse']['firstUse']['pending'],
                stop={k:stop[k] for k in ('reason','symbol','pc','site') if k in stop})
    if leg.get('lastClear'):
        result['lastClear']=leg['lastClear']
    if leg.get('exteriorTarget'):
        target=leg['exteriorTarget']
        result['exteriorTarget']={k:target[k] for k in ('width','height','flags','format','mip','rect')}
    if leg.get('firstSky'):
        result['firstSky']=leg['firstSky']
    arrival=next((s for s in shifts if number(s['state']['cell'])==0x5e3d),None)
    if arrival:
        require(arrival['state']['stage88'] and arrival['state']['mq']==88 and
                arrival['state']['amulet']==1 and math.dist(arrival['position'],[47073.23,82958.086,301.77])<3,
                'unexpected exterior arrival')
        result['arrived']=arrival['n']
        loading=next((r['n'] for r in rows if 1007 in r['menus']),None)
        if loading:
            result['loading']=loading
            recovered=next((r for r in rows if r['n']>loading and r['n']>=arrival['n'] and
                            number(r['id'])==0x5e3d and r['mq']==88 and 88 in r['stages'] and
                            r['amulet']['count']==1 and not r['playerState'] and 1004 in r['menus'] and
                            not {1001,1007,1008,1009,1011}.intersection(r['menus'])),None)
            if recovered:
                result['exteriorHUD']=recovered['n']
    if stop.get('path')=='Textures\\':
        result['stop']['path']=stop['path']
    return result


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-gate',action='store_true')
    parser.add_argument('--from-wasm',help='source checkpoint Wasm SHA-256')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=escape_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-exterior-') as work:
        dungeon_checkpoint(ROOT/'build/passage-cache',work,key,sewer=not args.from_gate,gate=args.from_gate)
        trace=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,
                  from_key=True,from_sewer=True,escape=path,leave_sewer=True)
        report=boundary(trace)
    if args.report:
        (REPORT/'passage-exterior-boundary-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
    if trace['stop']['reason']!='player route collected' or 'exteriorHUD' not in report:
        raise SystemExit(1)


if __name__=='__main__':
    main()
