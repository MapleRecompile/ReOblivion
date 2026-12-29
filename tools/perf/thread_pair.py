"""Pair a committed EnterCriticalSection with a guarded thread-ID query."""
import base64
from hashlib import sha256
import subprocess

from tools.analyze.pe import require
from tools.perf import inline_math
from tools.perf.scalar_batch import change


DIGEST = '90d306d101a989c90cd290bc839396fef4f0d58effa3951f71d81b146eb1da8d'

API = """IMPORT(thread_query) U thread_query(U,U,U);
static U GLOBAL pair_on;
static volatile Counter GLOBAL paired_queries;
EXPOSE(threadPairBatch) void threadPairBatch(U on) { pair_on=on!=0; }
EXPOSE(threadPairCount) Counter threadPairCount() { return paired_queries; }
"""

AFTER_ENTER = """            if (p==enter && pair_on && teb && limit-n>=2) {
                U resume=pc;
                if (resume==0x6f1a3fu || resume==0x6dfb1cu ||
                    resume==0x43093cu || resume==0x444d4bu) {
                    // Publish this already committed lock acquisition before
                    // the engine may trap. A miss keeps its exact snapshot.
                    site=load(last);
                    completed=n+1;
                    U next=thread_query(budget,tid,thread);
                    if (next) {
                        pc=next;
                        sp=load(regs+16);
                        queries++;
                        paired_queries++;
                        n++; // The loop tail publishes the new site and count.
                    }
                }
            }
"""

CONTROLS = """  const threadQuery=typeof w.thread_query==='function'?w.thread_query:null;
  function threadPairBatch(on) {
    if (typeof on!=='boolean') throw TypeError('thread pair batch mode');
    if (on && (!candidate || !threadQuery)) throw Error('thread query unavailable');
    if (candidate) candidate.threadPairBatch(+on);
  }
  function threadPairCount() { return candidate?Number(candidate.threadPairCount()):0; }
"""


def extend(source):
    imports='IMPORT(scan_pairs) U scan_pairs(U,U,U,U);\n'
    committed=('            if ((p!=enter && p!=leave && p!=tls) || !advance(thread,p)) return status;\n'
               '            pc=load(regs+32);sp=load(regs+16);\n')
    require(source.count(imports)==source.count(committed)==1,'unknown inline helper')
    return source.replace(imports,imports+API).replace(committed,committed+AFTER_ENTER)


def prepare(host):
    """Build a private inline-math host. Paired queries are off by default."""
    baseline=inline_math.prepare(host)
    require(sha256(baseline).hexdigest()==inline_math.DIGEST,'unexpected inline math module')
    source=host/'thread_pair.c'
    source.write_text(extend((host/'inline.c').read_text()))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'thread_pair.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib','-ffp-contract=off',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,source],check=True)
    raw=out.read_bytes()
    require(sha256(raw).hexdigest()==DIGEST,'unexpected thread pair module')
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  function scanBatch(on) {',CONTROLS+'  function scanBatch(on) {'),
        ('stateOp,scan_pairs:', 'stateOp,thread_query:threadQuery??(()=>0),scan_pairs:'),
        ('scanBatch,scanCount,','scanBatch,scanCount,threadPairBatch,threadPairCount,'),
    ])
    return raw
