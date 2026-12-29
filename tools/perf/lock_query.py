"""Inline four post-lock thread queries in the private lock helper."""
import argparse
import base64
from hashlib import sha256
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf import lock_cache
from tools.perf.play_compact import SCAN
from tools.perf.scalar_batch import change
from tools.perf.thread_engine import SITES

DIGEST='dcc96337a2af4b0f33b266e13fc17238cf6bf3709868993746dae9efbbc4e794'

CONTROLS="""  function threadPairBatch(on) {
    if (typeof on!=='boolean') throw TypeError('thread pair batch mode');
    if (on && !candidate) throw Error('thread query unavailable');
    if (candidate) candidate.threadPairBatch(+on);
  }
  function threadPairCount() { return candidate?Number(candidate.threadPairCount()):0; }
"""


def extend(source):
    marker='static U loop('
    footer='        site=load(last);\n        completed=n+1;\n    }\n    return BatchComplete;'
    require(source.count(marker)==source.count(footer)==1 and 'after_lock(' not in source,
            'unexpected lock helper shape')
    kernel=Path(__file__).with_suffix('.inc').read_text()
    for pc in SITES:
        require(kernel.count(f'resume!={pc:#x}u')==1,'unexpected lock query continuation')
    # No callback or unchecked access between the committed acquisition
    # and the original footer. A miss leaves the CALL for the next run.
    insert='        if (p==enter && pair_on && teb && limit-n>=2) n+=after_lock(budget,thread);\n'
    return source.replace(marker,kernel+'\n'+marker).replace(footer,insert+footer)


def compile_helper(host):
    source=host/'query.c'
    source.write_text(extend((host/'lock.c').read_text()))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'query.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib','-ffp-contract=off',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,source],check=True)
    return out.read_bytes()


def prepare(host):
    require(SCAN=='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d',
            'revalidate observer offsets before changing the engine')
    baseline=lock_cache.prepare(host)
    require(sha256(baseline).hexdigest()==lock_cache.DIGEST,'unexpected lock helper')
    raw=compile_helper(host)
    require(sha256(raw).hexdigest()==DIGEST,'unexpected local query helper')
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  function lockBatch(on) {',CONTROLS+'  function lockBatch(on) {'),
        ('lockBatch,lockCount,','lockBatch,lockCount,threadPairBatch,threadPairCount,')])
    return raw


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',required=True,type=Path)
    args=cli.parse_args()
    require(sha(args.build/'oblivion.wasm')==SCAN,'expected pinned late scan engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        prepare(host)
        subprocess.run(['node','--test','tests/perf/thread_pair.mjs','tests/perf/lock_cache.mjs',
                        'tests/perf/scalar_batch.mjs','tests/perf/scalar_sidecar.mjs'],cwd=ROOT,
                       check=True,env=dict(os.environ,REOBLIVION_LOCK_QUERY='1',
                           REOBLIVION_SCALAR_BATCH=str(host),REOBLIVION_SCALAR_BUILD=str(args.build.resolve())))
