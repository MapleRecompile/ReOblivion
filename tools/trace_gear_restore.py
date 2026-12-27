"""Recheck the second F5 on a temporary copy, skipping the preceding walk."""
import argparse
import json
import os
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import gear_checkpoint
from tools.trace_passage import run, gear_restore, reopen


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    with TemporaryDirectory(prefix='reoblivion-gear-') as work:
        previous=gear_checkpoint(ROOT/'build/passage-cache',work,ROOT/'build/post/oblivion.wasm')
        current=run(work,True,REPORT if args.report else None,restore_gear=True)
        report=dict(mode='Node, simulated display, private second F5, 1.0.228',
                    wasmSha256=current['build']['wasmSha256'],gearRestore=gear_restore(previous,current),
                    reopened=reopen(work,previous))
        if args.report:
            (REPORT/'passage-gear-replay-local.json').write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
