"""Replay a second verified door trace against an earlier one, without fetching or writing packs."""
import argparse
from collections import Counter
from functools import cache
import hashlib
import json
import os
from pathlib import Path
import subprocess

from tools.analyze.pe import REPORT, ROOT, require
from tools.pack.assets import PAGE, PROFILE, encode, open_source, selected
from tools.trace_cavern import door_ranges


TRANSITIONS={'cavern':('0x000381B8','0x000380BD'),'subterrane':('0x0003816C','0x00022288'),
             'sewer':('0x000270E2','0x000272F2'),'exterior':('0x0004BED7','0x00005E3D')}


def travel(report,transition):
    # The key door and the loading hatch are two different activations.
    if transition=='sewer':
        hatch=report.get('hatch',{})
        require(hatch.get('id')==TRANSITIONS[transition][0],'wrong transition')
        return dict(hatch,door=hatch['id'])
    if transition=='exterior':
        review=report['review']
        start=review['click']
        hud=report['exteriorHUD']
        sample=next((row for row in report['changes'] if row['n']==hud),None)
        demand=report['loadingPages']
        require(review['button']==7 and start<report['arrived']<hud and
                demand['first']==start+1 and demand['last']==hud and
                sample and sample['state']['cell']==0x5e3d and sample['state']['hud'] and
                not sample['state']['loading'] and report.get('movement'),'unverified exterior transition')
        return dict(door=review['gate']['id'],cell='0x00005E3D',down=start)
    return report.get('travel',{})


def pages(report,transition='cavern'):
    event=travel(report,transition)
    require((event.get('door'),event.get('cell'))==TRANSITIONS[transition],'wrong transition')
    if transition=='exterior':
        demand=report['loadingPages']
        counts=dict(keyToEntry=0,entryThroughHUD=demand['unique'])
    else:
        demand,counts=report['logicalDemand'],report['doorPages']
    build=dict(pageReuse=dict(pageBytes=demand['pageBytes']),cavern=report)
    runs=door_ranges(build,counts)
    return [(name,i) for name,start,count in runs for i in range(start,start+count)]


def compare(source,first,second,transition='cavern'):
    previous,current=pages(first,transition),pages(second,transition)
    names={name for name,_ in previous+current}
    lock=json.loads((ROOT/'profiles'/PROFILE/'inputs.lock.json').read_bytes())
    assets={name.casefold():(name,item) for name,item in selected(source,lock) if name.casefold() in names}
    for name,item in assets.values():
        digest=hashlib.sha256()
        for offset in range(0,item['bytes'],4<<20):
            digest.update(source.read_at(name,offset,4<<20))
        require(digest.hexdigest()==item['sha256'],'door archive hash mismatch')

    @cache
    def size(name,page):
        data=source.read_at(assets[name][0],page*PAGE,PAGE)
        return hashlib.sha256(data).hexdigest(),len(encode(data)[1])

    def unique(sequence):
        return dict(size(*row) for row in sequence)

    # An adjacent reader starts at the same predicted first page but
    # continues linearly in that archive instead of following past jumps.
    name,start=previous[0]
    linear=[(name,start+i) for i in range(64) if (start+i)*PAGE<assets[name][1]['bytes']]
    train,demand,adjacent=map(unique,[previous,current,linear])
    geometry=unique((name,page) for name,page in previous
                    if name in ('data/oblivion - meshes.bsa','data/oblivion - textures - compressed.bsa'))
    # Texture demand near the loading screen can vary even at the same
    # door. Preserve encounter order for sound and mesh pages only.
    sound_mesh=unique((name,page) for name,page in previous
                      if name in ('data/oblivion - sounds.bsa','data/oblivion - meshes.bsa'))
    data=dict(demand=list(demand.items()),previous=list(train.items()),adjacent=list(adjacent.items()),
              geometry=list(geometry.items()),soundMesh=list(sound_mesh.items()))
    run=subprocess.run(['node','tools/perf/door_pacing.mjs'],cwd=ROOT,input=json.dumps(data),
                       text=True,stdout=subprocess.PIPE,check=True,timeout=20)
    result=dict(mode='Offline page service model, no HTTP, no merged reads, index assumed resident',
                door=TRANSITIONS[transition][0],cell=TRANSITIONS[transition][1],
                sourceWasm=[r['wasmSha256'] for r in (first,second)],
                keyDown=[travel(r,transition)['down'] for r in (first,second)],
                observedPages=[len(previous),len(current)],commonPages=len(set(previous)&set(current)),
                archivePages=dict(Counter(name for name,_ in current)),uniquePages=len(demand),
                encodedBytes=sum(demand.values()),trials=json.loads(run.stdout))
    if transition=='exterior':
        result['exitClick']=result.pop('keyDown')
    return result


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--transition',choices=TRANSITIONS,default='cavern')
    name=parser.parse_args().transition
    first='-boundary' if name=='exterior' else '-save'
    reports=[json.loads((REPORT/f'passage-{name}{suffix}-local.json').read_bytes()) for suffix in (first,'-repeat')]
    with open_source(Path(os.environ['REOBLIVION_IMAGE']),image=True) as source:
        report=compare(source,*reports,transition=name)
    print(json.dumps(report,indent=2))
