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


def selection(leg,extent=(640,480)):
    gate=activation(leg.get('exit'),0x4bed7)
    choice=review(leg,extent)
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
            step['polls']==list(range(down,up)),
            f"incomplete exterior input hud={hud} down={down} up={up} end={step.get('end')} "
            f"interrupted={bool(step.get('interrupted'))} polls={step.get('polls')}")
    # trace.mjs encodes integers >=65536 as hex, including positions on
    # an exact whole-unit boundary. Keep all fractional coordinates intact.
    start,finish,rest=([number(v) if isinstance(v,str) else v for v in step[name]]
                       for name in ('before','after','rest'))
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


def transition(leg,extent=(640,480)):
    choice=selection(leg,extent)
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


def check_sewer_returns(route,step,last,count):
    require(type(count) is int and 1<=count<=10 and route['count']==count and
            len(route['doors'])==2*count and len(route['samples'])==len(route['cells'])==2*count+1,
            'incomplete door sequence')
    cells=[0x5e3d]+[0x272f2,0x5e3d]*count
    require([number(row['id']) for row in route['cells']]==cells and
            [number(row['id']) for row in route['samples']]==cells,'unexpected cell order')
    start=step['end']
    require(route['cells'][0]['n']==start+1 and route['samples'][0]['n']==start+40,
            'missing baseline after outdoor walk')
    for i,door in enumerate(route['doors']):
        expected=(0xa395,0x4bed7)[i%2]
        landing=([3840.48,2044.33,6894.69],[47073.25,82958.09,294.20])[i%2]
        activation(door,expected,limit=180 if expected==0xa395 else 140)
        arrival=door['arrival']
        require(start+48<=door['down']<arrival['n']<=door['hud'] and
                (door['down']<door['loading']<door['hud'] if 'loading' in door else
                 door['hud']>=arrival['n']+3) and
                arrival==route['cells'][i+1] and math.dist([arrival[k] for k in 'xyz'],landing)<3 and
                route['samples'][i+1]['n']==door['hud']+40,'wrong door landing or load')
        start=door['hud']
    require(last==route['end']==start+60,'incomplete final exterior')
    return dict(count=count,doors=route['doors'],samples=route['samples'])


def check_return_saves(count,after,old,new,rotations,opens,io):
    """The game rotates autosave for every door, including hot returns."""
    total=2*count
    require(after==[5+total,13] and all(old[k]==new[k] for k in ('quicksave.ess','quicksave.bak'))
            and new['autosave.ess']!=new['autosave.bak']
            and all(new[k] not in old.values() for k in ('autosave.ess','autosave.bak')),
            'unexpected sewer save generations')
    moves=[r for r in rotations if r['op']=='move']
    require(len(moves)==total and all(r['auto'] and r['backup'] and r['result']==1 for r in moves)
            and all(a['swap']<b['swap'] for a,b in zip(moves,moves[1:])),
            'missing automatic backup')
    writers={o['result']:o['swap'] for o in opens if o.get('auto') and number(o['access'])==0xc0000000
             and number(o['result'])!=0xffffffff}
    require(list(writers.values())==[r['swap'] for r in moves],'missing autosave handles')
    sizes=[]
    closed=set()
    written=accepted=0
    for e in io['events']:
        handle=e['handle']
        if e['op']=='CloseHandle' and handle in writers:
            require(e['result']==1 and len(sizes)==len(closed)+1 and handle not in closed,
                    'incomplete autosave close')
            closed.add(handle)
        if e['op']!='WriteFile':
            continue
        at,n=number(e['at']),number(e['bytes'])
        require(handle in writers and handle not in closed and not e['quick'] and e['result']==1
                and n>0 and n==number(e['requested']) and writers[handle]==moves[len(closed)]['swap'],
                'unexpected save write')
        if len(sizes)==len(closed):
            require(at==0 and e.get('tes4Signature'),'missing autosave header')
            sizes.append(0)
        require(0<=at<=sizes[-1],'autosave write gap')
        sizes[-1]=max(sizes[-1],at+n)
        written+=1
        accepted+=n
    require(len(closed)==total and written==io['writes'] and accepted==number(io['accepted']),
            'incomplete autosave sequence')
    return sizes


def crossing(trace,previous,returns=0):
    """Preserve partial measurements if the guest reaches a new call site."""
    b,stop=trace['build'],trace['stop']
    require(b['wasmSha256']==previous['wasmSha256'] and
            b['saveProbe']['before']==[5,13] and not b['saveProbe']['recovered'] and
            (returns or (b['saveProbe']['after']==[5,13] and b['saveDigests']==previous['saveDigests']
                         and not b.get('saveIO',{}).get('writes'))),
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
    if returns:
        if complete:
            result['autosaveBytes']=check_return_saves(returns,b['saveProbe']['after'],previous['saveDigests'],
                b['saveDigests'],b['saveRotation'],b['saveOpens'],b['saveIO'])
            require(result['autosaveBytes'][-1]==number(next(s['bytes'] for s in b['slots'] if not s['quick'])),
                    'unexpected final autosave size')
            result['returns']=check_sewer_returns(route,step,b['sceneSwaps']-b['quest']['controlsAt'],returns)
        return result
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
    parser.add_argument('--sewer-returns',type=int,choices=range(1,11),default=0,help='walk back through both sewer doors after Continue')
    parser.add_argument('--cross-water',action='store_true',help='Continue the new outdoor autosave and walk toward Vilverin')
    parser.add_argument('--from-wasm',help='source checkpoint Wasm SHA-256')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--repeat',action='store_true',help='write the independent demand trace separately')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(sum(map(bool,(args.repeat,args.cross_water,args.sewer_returns)))<=1,'choose one exterior route')
    path=escape_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-exterior-') as work:
        dungeon_checkpoint(ROOT/'build/passage-cache',work,key,sewer=not args.from_gate,gate=args.from_gate)
        trace=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,
                  from_key=True,from_sewer=True,escape=path,leave_sewer=True)
        report=boundary(trace)
        if args.cross_water or args.sewer_returns:
            require('movement' in report,'crossing needs a completed sewer exit')
            trace_before=trace['build']
            trace=run(work,True,REPORT if args.report else None,cross_water=args.cross_water,sewer_returns=args.sewer_returns)
            report=crossing(trace,trace_before,args.sewer_returns)
    if args.report:
        name='returns' if args.sewer_returns else 'water' if args.cross_water else 'repeat' if args.repeat else 'boundary'
        (REPORT/f'passage-exterior-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({k:v for k,v in report.items() if k!='doorRanges'}))
    if trace['stop']['reason']!='player route collected' or 'movement' not in report:
        raise SystemExit(1)


if __name__=='__main__':
    main()
