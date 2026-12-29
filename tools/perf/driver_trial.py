"""Recompile only the active lookup dispatcher, keeping the late prefix at -O2."""
import argparse
import json
from pathlib import Path

from tools.perf.reference_engine import rewrite
from tools.perf.stack_trial import build_trial


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--level',choices=('O3','Os'),required=True)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,rewrite,late_prefix=True,driver_opt='-'+args.level)))
