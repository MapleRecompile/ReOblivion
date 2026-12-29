"""Allow the D3D constant-batch prototype to continue across eight synchronous D3DX calls."""
import base64
import hashlib
from pathlib import Path
import subprocess

from tools.analyze.pe import require
from tools.perf import constant_batch
from tools.perf.scalar_batch import change


# This build adds one math callback and two globals to the previous module.
# No start, data, element or memory section may touch the engine's storage.
DIGEST = 'fedbefe728d10cb798df0cf0e44a25ada0b37e0af7a4e4d64c851467f72b0347'


def prepare(host):
    """Use a disposable host and keep the constant and math toggles independent.

    mathBatch(False) disables the extra calls. mathCount() tracks successful
    stdcall commits including null returns. The original D3DX provider still
    owns all input reads, alias handling, floating-point operations and writes.
    """
    baseline = constant_batch.prepare(host)
    require(hashlib.sha256(baseline).hexdigest() == constant_batch.DIGEST, 'unexpected constant module')
    subprocess.run(['git', 'apply', '-'], input=Path(__file__).with_suffix('.patch').read_bytes(),
                   cwd=host, check=True)
    clang = subprocess.check_output(['emcc', '-print-prog-name=clang'], text=True).strip()
    out = host / 'math.wasm'
    subprocess.run([clang, '--target=wasm32', '-O3', '-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o', out, host / 'scalar.c'], check=True)
    raw = out.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == DIGEST, 'unexpected math module')
    change(host, 'runtime', [
        ('  const providers=[...services,fileVersion(guest,virtual),d3dx(guest,graphics,graphicsProfile?.bc),',
         '  const versionFiles=fileVersion(guest,virtual),builtinMath=d3dx(guest,graphics,graphicsProfile?.bc);\n'
         '  const providers=[...services,versionFiles,builtinMath,'),
        (base64.b64encode(baseline).decode(), base64.b64encode(raw).decode()),
        ('constantBatch,constantCount:()=>constants,',
         'constantBatch,constantCount:()=>constants,mathBatch,mathCount:()=>mathCalls,'),
    ])
    return raw
