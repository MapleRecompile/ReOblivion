"""Check two Chrome launches on one private origin with no save transfer."""
import json
import math

from tools.accept_probe import check_browser
from tools.analyze.pe import require


def verify(chrome,routes,ranges,meta,manifest_reads):
    runs=[]
    def audit(response,sizes):
        result=json.loads(response)
        require('error' not in result,'save scene: '+response[:600])
        resume=bool(runs)
        frames=120
        if meta.get('player'):
            require(result.get('player',{}).get('forward',0)>0,'missing player motion')
            player=result['player']
            quest=player['quest']
            require((resume and quest.get('resumedHUD') and not quest.get('opened')) or
                    (quest.get('selected') and quest.get('payloadMatches') and quest.get('button')==1),
                    'missing quest selection')
            if resume:
                distance=math.dist(player['before'],runs[0]['player']['before'])
                result['positionDelta']=distance
                require(distance<2,'unexpected player position after Continue')
            frames=quest['controlsAt']+72
            require(120<=frames<=480,'player frame limit')
        require(result['resume']==resume and result['entry']==(0x45ea00 if resume else 0x51e6e0)
                and result['before']==([1] if resume else []) and result['after']==[1]
                and result['frames']==result['last']['frame']==frames and 1004 in result['menus']
                and result['last']['checked']==640*480 and result['last']['changed']>0,
                'missing save or HUD '+response[:800])
        io=result.pop('saveIO')
        opens=result.pop('saveOpens')
        if resume:
            require(result['digest']==runs[0]['digest'] and result['saveBytes']==runs[0]['saveBytes']
                    and not io['writes'],'autosave changed after Continue')
            events=[e for e in io['events'] if e['handle']==opens[0]['result'] and e['result']==1]
            end=0
            for start,size in sorted((e['at'],e['bytes']) for e in events if e['op']=='ReadFile'):
                require(start<=end,'missing autosave interval')
                end=max(end,start+size)
            require(end==result['saveBytes'] and events[-1]['op']=='CloseHandle','incomplete autosave read')
            result['readCoverage']=end
        else:
            require(io['writes'] and any(e.get('tes4Signature') for e in io['events'])
                    and any(p['variation'] for p in result['previews']),'missing ESS or preview '+response[:600])
        result.update(writes=io['writes'],opens=len(opens))
        assets=sum(n for path,_,n in sizes if path.startswith('/assets/'))
        engine=sum(n for _,_,n in sizes)-assets
        manifests=sum(n for _,n in manifest_reads)
        require(engine==(0 if resume else meta['engine']['encodedBytes']) and
                assets+engine+manifests==result['io']['arrived']['bytes'],'unexpected network totals')
        result.update(engineNetworkBytes=engine,assetEncodedBytes=assets,manifestBytes=manifests,
                      ranges=len(sizes),maxRange=max((n for _,_,n in sizes),default=0))
        runs.append(result)
        manifest_reads.clear()
        meta['restored']=True

    response,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,
                                 timeout=900,max_result_bytes=65536,restart=audit)
    audit(response,sizes)
    return dict(first=runs[0],reopened=runs[1])
