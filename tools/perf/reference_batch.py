"""Add guarded reference-pair dispatch to a disposable math-enabled scalar helper."""
import base64
from hashlib import sha256
from pathlib import Path
import subprocess

from tools.analyze.pe import require
from tools.perf import math_batch
from tools.perf.scalar_batch import change


DIGEST = 'eee823f2f9ad0f0febed74fe48a6872fcf4ca44443737331d4cc719eccca60c6'

SCAN_API = """IMPORT(scan_pairs) U scan_pairs(U,U,U,U);
static U GLOBAL scan_on;
static volatile Counter GLOBAL scanned;
EXPOSE(scanBatch) void scanBatch(U on) { scan_on=on!=0; }
EXPOSE(scanCount) Counter scanCount() { return scanned; }
"""

AFTER_INCREMENT = """            if (p==inc && target==0x934463u && scan_on && limit-n>=3) {
                // A trap inside the guest extension must not hide the
                // increment already committed in this iteration.
                site=load(last);
                completed=n+1;
                U available=(limit-n-1)/2;
                U pairs=scan_pairs(budget,available,inc,dec);
                if (pairs>available) __builtin_trap();
                if (pairs) {
                    // Each successful pair ends at the same INC return PC
                    // with unchanged ESP and consumes two scheduler turns.
                    additions+=pairs;
                    deletions+=pairs;
                    scanned+=pairs;
                    n+=2*pairs;
                }
            }
"""

CONTROLS = """  function scanBatch(on) {
    if (typeof on!=='boolean') throw TypeError('reference batch mode');
    if (on && (!candidate || typeof w.scan_pairs!=='function')) throw Error('reference scan unavailable');
    if (candidate) candidate.scanBatch(+on);
  }
  function scanCount() { return candidate?Number(candidate.scanCount()):0; }
"""


def extend(source):
    imports='IMPORT(mathOp) void mathOp(U,U);\n'
    committed='            pc=target;sp=a+cleanup;\n'
    require(source.count(imports)==source.count(committed)==1,'unknown math helper')
    return source.replace(imports,imports+SCAN_API).replace(committed,committed+AFTER_INCREMENT)


def prepare(host):
    """Default off. Every helper instance has independent mode and pair counters."""
    baseline=math_batch.prepare(host)
    require(sha256(baseline).hexdigest()==math_batch.DIGEST,'unexpected math module')
    source=host/'scan.c'
    source.write_text(extend((host/'scalar.c').read_text()))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'scan.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,source],check=True)
    raw=out.read_bytes()
    require(sha256(raw).hexdigest()==DIGEST,'unexpected scan module')
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  function mathBatch(value) {',CONTROLS+'  function mathBatch(value) {'),
        ('advance,constant,mathOp,','advance,constant,mathOp,scan_pairs:w.scan_pairs??(()=>0),'),
        ('mathBatch,mathCount:()=>mathCalls,','mathBatch,mathCount:()=>mathCalls,scanBatch,scanCount,'),
    ])
    return raw
