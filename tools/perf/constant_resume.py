"""Resume consecutive 1.0.228 shader uploads inside the private poll helper."""
import argparse
import base64
from hashlib import sha256
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.perf import lock_cache
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_batch import change

DIGEST = '34c86a3216852605d2a1c505ba2cdd12f5993f2102b484fddf352a4f6bb6b666'
AGAIN = """            if (resume_on && n+1<limit && (target==0x933ae5 || target==0x933b19)) {
                // Publish the first completed callback before changing the
                // guest's previous PC or attempting another JS callback.
                site=load(last);
                completed=n+1;
                if (next_constant(budget,a+20,target)) {
                    ++resumed;
                    ++n;
                    p=load(regs+32);
                    goto commit_constant;
                }
                ++declined;
            }
"""


def extend(source):
    loop = 'static U loop(U budget,U limit,U thread,U teb) {'
    start = '        } else if (p && (p==vs || p==ps)) {'
    end = '            pc=target;sp=a+20;\n'
    for marker in (loop, start, end):
        require(source.count(marker) == 1, 'unknown constant callback')
    inc = Path(__file__).with_suffix('.inc').read_text()
    return source.replace(loop, inc + '\n' + loop).replace(
        start, start + '\ncommit_constant: ;').replace(end, end + AGAIN)


def compile_helper(host):
    path = host / 'resume.c'
    path.write_text(extend((host / 'lock.c').read_text()))
    clang = subprocess.check_output(['emcc', '-print-prog-name=clang'], text=True).strip()
    out = host / 'resume.wasm'
    subprocess.run([clang, '--target=wasm32', '-O3', '-nostdlib', '-ffp-contract=off',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o', out, path], check=True)
    return out.read_bytes()


def prepare(host):
    baseline = lock_cache.prepare(host)
    raw = compile_helper(host)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected resume module')
    marker = 'sidecarActive:!!candidate,'
    change(host, 'runtime', [
        (base64.b64encode(baseline).decode(), base64.b64encode(raw).decode()),
        (marker, marker + """resumeMode:on=>candidate.resumeMode(+on),
    resumeCount:i=>candidate.resumeCount(i)>>>0,""")])
    return raw


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    args = cli.parse_args()
    require(sha256((args.build / 'oblivion.wasm').read_bytes()).hexdigest() == LEAN_COLD,
            'expected verified 1.0.228 lean cold engine')
    with TemporaryDirectory() as directory:
        host = Path(directory)
        prepare(host)
        env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host), REOBLIVION_SCALAR_BUILD=str(args.build))
        subprocess.run(['node', '--test', 'tests/perf/constant_resume.mjs', 'tests/perf/constant_batch.mjs',
                        'tests/perf/lock_cache.mjs'], cwd=ROOT, env=env, check=True)
