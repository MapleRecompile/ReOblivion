"""Build the private scalar helper with guarded synchronous D3D9 constant writes."""
import base64
import hashlib
from pathlib import Path
import shutil
import subprocess

from tools.analyze.pe import require
from tools.perf import scalar_sidecar
from tools.perf.play_compact import SIDECAR
from tools.perf.scalar_batch import change


# This pinned build has only type/import/function/global/export/code/custom
# sections. No start, data or C stack may overwrite engine memory.
DIGEST = 'eafc7837409bc130642fc288c62deca5405af9f109ffa1b6551dbf742d2ad20f'


def prepare(host):
    """Prepare an isolated host. Attach only a known-pure lost() with constantReadOnly.

    The original run(), step() and poll() paths remain unbatched. The A/B
    driver switches the extra callback after a complete Present via
    constantBatch(boolean). constantCount() counts committed HRESULTs only.
    """
    baseline = scalar_sidecar.prepare(host)
    require(hashlib.sha256(baseline).hexdigest() == SIDECAR, 'unexpected scalar helper')
    source = host / 'scalar.c'
    shutil.copyfile(Path(scalar_sidecar.__file__).with_suffix('.c'), source)
    subprocess.run(['git', 'apply', '-'], input=Path(__file__).with_suffix('.patch').read_bytes(),
                   cwd=host, check=True)
    out = host / 'constants.wasm'
    clang = subprocess.check_output(['emcc', '-print-prog-name=clang'], text=True).strip()
    subprocess.run([clang, '--target=wasm32', '-O3', '-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o', out, source], check=True)
    raw = out.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == DIGEST, 'unexpected constant helper')
    change(host, 'runtime', [
        (base64.b64encode(baseline).decode(), base64.b64encode(raw).decode()),
        ('attachDisplay:graphics.attach,', 'attachDisplay,constantBatch,constantCount:()=>constants,'),
    ])
    return raw
