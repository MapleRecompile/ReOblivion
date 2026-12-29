"""Measure three unaligned word pairs for the cooperative lock mirror."""
import argparse
import base64
from hashlib import sha256
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import require, ROOT
from tools.perf import lock_cache, lock_sites
from tools.perf.scalar_batch import change

DIGEST = 'dd75b25ab7e2723f6798f80d31fe345517bffeca80a51fdb045c8773c9c10006'


# Slots are already validated as disjoint by the host and startup table.
# Keep all argument snapshots, ownership checks and publication counters.
# The single worker observes the mirror only after all stores complete.
def extend(source):
    before = """    put(addr,0); put(addr+4,depth-1); put(addr+8,depth);
    put(addr+12,owner); put(addr+16,0); put(addr+20,spin);"""
    after = """    typedef Counter __attribute__((aligned(1),may_alias)) Pair;
    *(Pair*)addr=(Counter)(depth-1)<<32;
    *(Pair*)(addr+8)=((Counter)owner<<32)|depth;
    *(Pair*)(addr+16)=(Counter)spin<<32;"""
    hit = """        } else if (lock_on && (p==enter || p==leave) && lock_fast(p,thread,teb)) {
            // Commit through the ordinary loop footer, including site/count.
"""
    edge = '        } else if (p && (p==vs || p==ps)) {'
    require(source.count(before) == source.count(hit) == source.count(edge) == 1, 'unexpected lock helper')
    return source.replace(before, after).replace(hit, '').replace(edge, hit+edge)


def prepare(host):
    base = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected paired mirror code')
    change(host, 'runtime', [(base64.b64encode(base).decode(), base64.b64encode(raw).decode())])
    return raw


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    cli.add_argument('--reverse', action='store_true')
    args = cli.parse_args()
    with TemporaryDirectory() as tmp:
        base, fast = Path(tmp)/'base', Path(tmp)/'fast'
        base.mkdir()
        fast.mkdir()
        lock_cache.prepare(base)
        raw = prepare(fast)
        print(sha256(raw).hexdigest(), len(raw), flush=True)
        cmd = ['node', 'tools/perf/lock_words.mjs', base, fast, args.build]
        subprocess.run(cmd+(['--reverse'] if args.reverse else []), check=True, cwd=ROOT)
