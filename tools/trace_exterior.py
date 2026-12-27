"""Verify the original fourth exit button, exterior HUD, movement and page demand."""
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


def movement(step,hud):
    """Separate motion after sampled W input from vertical settling at spawn."""
    down,up=step['down'],step['up']
    require(not step.get('interrupted') and down>=hud+8 and up==down+24 and step['end']==up+20 and
            step['polls']==list(range(down,up)),'incomplete exterior input')
    start,finish,rest=step['before'],step['after'],step['rest']
    require(all(len(p)==3 and all(map(math.isfinite,p)) for p in (start,finish,rest)) and
            math.isfinite(step['yaw']),'invalid exterior sample')
    dx,dy=finish[0]-start[0],finish[1]-start[1]
    forward=dx*math.sin(step['yaw'])+dy*math.cos(step['yaw'])
    drift=math.dist(finish[:2],rest[:2])
    require(forward>10 and drift<forward/2,'no controlled exterior movement')
    return dict(down=down,up=up,polls=len(step['polls']),end=step['end'],
                forward=round(forward,3),drift=round(drift,3),
                positions=[[round(v,3) for v in p] for p in (start,finish,rest)])


def loading_pages(build,click,hud):
    """First file-page touches after clicking through the restored HUD Present."""
    pages=build['pageReuse']
    first=pages['firstUse']
    counts=first['intervals']
    require(len(counts)==build['presents']-build['startPresent'],'incomplete page intervals')
    # Demand starts at Continue. Scene numbering starts later at the first
    # backbuffer draw and stays enabled. Controls have their own frame zero.
    offset=len(counts)-build['sceneSwaps']+build['quest']['controlsAt']
    require(0<=offset+click<offset+hud<=len(counts),'invalid exit page interval')
    window=counts[offset+click:offset+hud]
    peak=max(window)
    at=click+1+window.index(peak)
    result=dict(pageBytes=number(pages['pageBytes']),first=click+1,last=hud,
                unique=sum(window),peak=peak,peakAt=at)
    highest=first.get('peak')
    if highest and highest['present']==offset+at:
        require(sum(highest['files'].values())==peak,'inconsistent peak page counts')
        result['peakByFile']=highest['files']
    return result


def transition(leg):
    choice=selection(leg)
    rows=[r for r in leg['changes'] if r['n']>=choice['closed']]
    shifts=[]
    for r in rows:
        state=dict(cell=r['id'],mq=r['mq'],stage88=88 in r['stages'],loading=1007 in r['menus'],
                   hud=1004 in r['menus'],amulet=r['amulet']['count'])
        if not shifts or shifts[-1]['state']!=state:
            shifts.append(dict(n=r['n'],position=[round(r[k],3) for k in 'xyz'],state=state))
    result=dict(review=choice,changes=shifts)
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
    return result


def boundary(current):
    b,stop=current['build'],current['stop']
    leg=b['escape']
    result=transition(leg)
    # The script consumes getbuttonpressed immediately. An observed 255
    # after closing is not a button index. Check quest progress separately.
    result.update(mode='Node, simulated display, sewer exit diagnostic, 1.0.228',wasmSha256=b['wasmSha256'],
                sourceRevisions=b['saveProbe']['before'],
                sceneSwaps=b['sceneSwaps'],pendingPages=b['pageReuse']['firstUse']['pending'],
                stop={k:stop[k] for k in ('reason','symbol','pc','site') if k in stop})
    if leg.get('lastClear'):
        result['lastClear']=leg['lastClear']
    if leg.get('exteriorTarget'):
        target=leg['exteriorTarget']
        result['exteriorTarget']={k:target[k] for k in ('width','height','flags','format','mip','rect')}
    if leg.get('firstSky'):
        result['firstSky']=leg['firstSky']
    if 'exteriorHUD' in result:
        hud=result['exteriorHUD']
        if 'intervals' in b['pageReuse']['firstUse']:
            result['loadingPages']=loading_pages(b,result['review']['click'],hud)
        step=leg.get('exterior')
        if step and 'rest' in step and stop['reason']=='player route collected':
            result['movement']=movement(step,hud)
            if 'doorRanges' in leg:
                from tools.trace_cavern import door_ranges
                result['doorRanges']=door_ranges(b,dict(keyToEntry=0,
                    entryThroughHUD=result['loadingPages']['unique']),section='escape')
    if stop.get('path')=='Textures\\':
        result['stop']['path']=stop['path']
    return result


def check_water_route(route,step,last):
    start,end=route['start']['n'],route['end']
    require(start==step['end']+8 and number(route['start']['id'])==0x5e3d and
            [number(row['id']) for row in route['cells']]==[0x5e3d,0x5e3e,0x5e1f] and
            start<route['release']['n'] and route['polls']==list(range(start,route['release']['n'])) and
            route['release']['n']+24==end==route['rest']['n']==last and
            number(route['rest']['id'])==0x5e1f and route['rest']['x']>=49152 and route['rest']['y']>=86016,
            'incomplete outdoor travel')


def crossing(trace,previous):
    """Preserve partial measurements if the guest reaches a new call site."""
    b,stop=trace['build'],trace['stop']
    require(b['wasmSha256']==previous['wasmSha256'] and
            b['saveProbe']==dict(before=[5,13],after=[5,13],recovered=0) and
            b['saveDigests']==previous['saveDigests'] and not b.get('saveIO',{}).get('writes'),
            'outdoor checkpoint changed on Continue')
    result=dict(mode='Node, simulated display, outdoor autosave Continue, 1.0.228',
                wasmSha256=b['wasmSha256'],sceneSwaps=b.get('sceneSwaps'),
                stop={k:stop[k] for k in ('reason','symbol','pc','site') if k in stop})
    leg=b['escape']
    complete=stop['reason']=='player route collected'
    if 'crossing' not in leg:
        require(not complete,'missing crossing')
        return result
    step=movement(leg['exterior'],leg['hud'])
    notice=leg['notice']
    require(number(notice['active'])==0x1e724 and notice['stage']==20 and
            notice['opened']<notice['click']<notice['closed']<=b['quest']['controlsAt'],
            'missing outdoor notice')
    route=leg['crossing']
    cells=route['cells']
    result.update(movement=step,notice=notice,cells=cells,polls=len(route['polls']),
                  lastSample=route['samples'][-1] if route['samples'] else None)
    if 'start' in route:
        start=route['start']['n']
        require(start==step['end']+8 and number(route['start']['id'])==0x5e3d,'wrong start')
        first=b['pageReuse']['firstUse']['intervals']
        offset=len(first)-b['sceneSwaps']+b['quest']['controlsAt']
        require(offset>=0 and offset+start<=len(first),'missing crossing frame intervals')
        window=first[offset+start:]
        if window:
            result['newPages']=dict(pageBytes=number(b['pageReuse']['pageBytes']),intervals=len(window),
                                    unique=sum(window),peak=max(window),peakAt=start+1+window.index(max(window)))
    if complete:
        check_water_route(route,step,b['sceneSwaps']-b['quest']['controlsAt'])
        result.update(rest=route['rest'],release=route['release'])
    return result


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-gate',action='store_true')
    parser.add_argument('--cross-water',action='store_true',help='Continue the new outdoor autosave and walk toward Vilverin')
    parser.add_argument('--from-wasm',help='source checkpoint Wasm SHA-256')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--repeat',action='store_true',help='write the independent demand trace separately')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(not (args.repeat and args.cross_water),'choose either --repeat or --cross-water')
    path=escape_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-exterior-') as work:
        dungeon_checkpoint(ROOT/'build/passage-cache',work,key,sewer=not args.from_gate,gate=args.from_gate)
        trace=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,
                  from_key=True,from_sewer=True,escape=path,leave_sewer=True)
        report=boundary(trace)
        if args.cross_water:
            require('movement' in report,'crossing needs a completed sewer exit')
            trace_before=trace['build']
            trace=run(work,True,REPORT if args.report else None,cross_water=True)
            report=crossing(trace,trace_before)
    if args.report:
        name='water' if args.cross_water else 'repeat' if args.repeat else 'boundary'
        (REPORT/f'passage-exterior-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({k:v for k,v in report.items() if k!='doorRanges'}))
    if trace['stop']['reason']!='player route collected' or 'movement' not in report:
        raise SystemExit(1)


if __name__=='__main__':
    main()
