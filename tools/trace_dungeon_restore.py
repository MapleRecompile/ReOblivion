"""Reopen the underground checkpoint in a fresh game process without replaying the prison."""
import argparse
import json
import math
import os
from tempfile import TemporaryDirectory

from tools.accept_save_scene import check_reads
from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_passage import run, reopen, slots, number, page_demand


def dungeon_restore(saved,current):
    before,b=saved['build'],current['build']
    require(current['stop']['reason']=='player route collected' and b['newGame']['resume'] and
            b['quest']['resumedHUD'] and b['quest']['controlsAt']==120 and
            number(b['quest']['activeForm'])==0x1e723,'dungeon Continue incomplete')
    require(b['saveProbe']==dict(before=[2,3],after=[2,3],recovered=0) and
            b['saveStats']==before['saveStats'] and slots(b)==slots(before) and
            b['saveDigests']==before['saveDigests'] and not b.get('saveRotation') and
            not b['passage']['polls'],'dungeon Continue modified saves')
    read=check_reads(b['saveIO'],b['saveOpens'],slots(before)[True],True)
    expected=before['dungeon']['save']['samples'][0]
    rows=b['passage']['samples']
    gate=b['playerResult']['gate']
    require([r['n'] for r in rows]==[0,25,100] and gate['stages']==[dict(n=0,cg=30,mq=52)]
            and b['passage']['frames'][-1]['n']==100,'missing dungeon observations')
    deltas=[]
    for row in rows:
        require(all(row[k]==expected[k] for k in ('id','back','cg','mq','stages','kills','items')) and
                number(row['id'])==0x22ff6 and number(row['back'])==0x2485c and
                1004 in row['menus'] and not {1001,1007,1008,1009,1011}.intersection(row['menus']),
                'dungeon state mismatch')
        deltas.append(math.dist(row['player'],expected['player']))
    require(all(delta<2 for delta in deltas),'dungeon position mismatch')
    loops=[e for e in gate['audio'] if e['type']=='play' and e['loop'] and e['volume']>-10000 and
           number(e['active'])>number(e.get('skippedActive',0))]
    require(loops and b['music']['packets']>0,'missing dungeon ambience')
    return dict(mode='Node, simulated display, Imperial Substructure Continue, 1.0.228',
                sourceWasmSha256=before['wasmSha256'],wasmSha256=b['wasmSha256'],
                quicksaveReadBytes=read,unchangedFiles=len(b['saveDigests']),sampledFrames=100,
                maxPositionDelta=round(max(deltas),5),state=rows[-1],audibleLoopStarts=len(loops),
                musicPackets=b['music']['packets'],logicalDemand=page_demand(b))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='explicit SHA-256 of the build that wrote the checkpoint')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-dungeon-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True)
        report=dungeon_restore(saved,current)
        report['reopened']=reopen(work,saved)
        if args.report:
            (REPORT/'passage-dungeon-restore-local.json').write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
