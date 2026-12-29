"""Cache four cooperative lock records in private globals of the inline helper."""
import argparse
import base64
from hashlib import sha256
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.perf import inline_math
from tools.perf.scalar_batch import change

DIGEST='b052af1bc69499c4a80adfd5bd93633668b660d4dfa14c8e5ac8429918a49212'

# Guest bytes are a mirror. A cache hit must never take ownership or
# recursion depth from a guest write, even if it aliases a call frame.
CACHE="""  let locks,next=0;
  const resident=Array(4).fill(null);
  function pull(r) {
    if (r.slot<0) return;
    r.owner=locks.lockGet(r.slot,0)>>>0;
    r.depth=locks.lockGet(r.slot,1)>>>0;
  }
  function evict(r,save=true) {
    const i=r.slot;
    if (i<0) return;
    if (save) pull(r);
    locks.lockSet(i,0,0,0,0);
    resident[i]=null;
    r.slot=-1;
  }
  function publish(r) {
    // A depth beyond UINT32_MAX stays in the original JS record.
    if (r.depth>0xffffffff) {
      evict(r,false);
      return;
    }
    if (r.slot<0) {
      if (resident[next]) evict(resident[next]);
      resident[next]=r;
      r.slot=next;
      next=(next+1)&3;
    }
    locks.lockSet(r.slot,r.p,r.owner,r.depth,r.spin);
  }
  function lockProvider(module) {
    if (locks===module) return;
    for (const r of resident) if (r) evict(r);
    locks=module;
    next=0;
  }
  function available(p,id) {
    const r=records.get(p);
    if (!r) return true;
    const owner=r.slot<0?r.owner:locks.lockGet(r.slot,0)>>>0;
    return !owner || owner===id;
  }
"""

CONTROLS="""  function lockBatch(on) {
    if (typeof on!=='boolean') throw TypeError('lock batch mode');
    if (on && !candidate) throw Error('lock helper unavailable');
    critical.lockProvider(on?candidate:null);
    if (candidate) candidate.lockMode(+on);
  }
  function lockCount() {
    return candidate?Number(candidate.lockCount(0)+candidate.lockCount(1)):0;
  }
"""
TOTALS="""    if (candidate) for (let i=0;i<2;i++) {
      const n=Number(candidate.lockCount(i)),symbol='kernel32.dll!'+names[5+i];
      if (n) totals.set(symbol,(totals.get(symbol)??0)+n);
    }
"""
MODE="""static U GLOBAL lock_on;
EXPOSE(lockMode) void lockMode(U enabled) { lock_on=enabled!=0; }
"""


def extend(source):
    marker='static U loop('
    dispatch='            // TLS allocation state and lock ownership stay with the original'
    old='        } else {\n'+dispatch
    require(source.count(marker)==source.count(old)==1,'unexpected inline lock dispatch')
    optimized="""        } else if (lock_on && (p==enter || p==leave) && lock_fast(p,thread,teb)) {
            // Commit through the ordinary loop footer, including site/count.
"""
    return source.replace(marker,MODE+Path(__file__).with_suffix('.inc').read_text()+'\n'+marker).replace(
        old,optimized+old)


def compile_helper(host):
    source=host/'lock.c'
    source.write_text(extend((host/'inline.c').read_text()))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'lock.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib','-ffp-contract=off',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,source],check=True)
    return out.read_bytes()


def prepare(host):
    baseline=inline_math.prepare(host)
    require(sha256(baseline).hexdigest()==inline_math.DIGEST,'unexpected inline math helper')
    raw=compile_helper(host)
    require(sha256(raw).hexdigest()==DIGEST,'unexpected lock helper')
    change(host,'critical',[
        ('  const records=new Map();','  const records=new Map();\n'+CACHE),
        ('    if (leave) {','    if (locks) pull(r);\n    if (leave) {'),
        ('    sync(p,r);\n    return leave?', '    sync(p,r);\n    if (locks) publish(r);\n    return leave?'),
        ('r={p,owner:0,depth:0,spin:', 'r={p,slot:-1,owner:0,depth:0,spin:'),
        ("    if (r.depth) throw Error('delete while owned');",
         """    if (locks) pull(r);
    if (r.depth) throw Error('delete while owned');
    if (locks) evict(r,false);"""),
        ('available:(p,id)=>!records.get(p)?.owner || records.get(p).owner===id','available,lockProvider')])
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  function inlineMathBatch(on) {',CONTROLS+'  function inlineMathBatch(on) {'),
        ('    const totals=host.completed();\n','    const totals=host.completed();\n'+TOTALS),
        ('inlineMathBatch,inlineMathCount,','inlineMathBatch,inlineMathCount,lockBatch,lockCount,')])
    return raw


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',required=True,type=Path)
    args=cli.parse_args()
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        prepare(host)
        subprocess.run(['node','--test','tests/perf/lock_cache.mjs','tests/perf/scalar_batch.mjs',
                        'tests/perf/scalar_sidecar.mjs'],cwd=ROOT,check=True,
                       env=dict(os.environ,REOBLIVION_SCALAR_BATCH=str(host),
                                REOBLIVION_SCALAR_BUILD=str(args.build.resolve())))
