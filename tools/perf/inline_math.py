"""Run validated synchronous D3DX transforms entirely within the state sidecar."""
import base64
from hashlib import sha256
from pathlib import Path
import subprocess

from tools.analyze.pe import require
from tools.perf import state_batch
from tools.perf.scalar_batch import change

DIGEST='3547f66c27ce62bea45e1c4b68d76afdd4bdfeac96027e287af0a10e4e14cae8'

METHODS = """  const inlineNames=['D3DXMatrixMultiply','D3DXVec4Transform','D3DXMatrixTranspose',
    'D3DXVec3TransformNormal','D3DXVec3TransformCoord','D3DXVec3Normalize'];
  // Reuse only the exact slots validated by mathSlots. Missing or
  // intercepted methods and aliases with a different contract stay out.
  const inlineSlots=[0,0,0,0];
  math.selectors.forEach((name,index)=>{
    inlineSlots[index>>>3]|=(inlineNames.indexOf(name)+1)<<(4*(index&7));
  });
  function inlineMathBatch(on) {
    if (typeof on!=='boolean') throw TypeError('inline math mode');
    if (candidate) candidate.inlineSlots(...(on?inlineSlots:[0,0,0,0]));
  }
  function inlineMathCount() { return candidate?Number(candidate.inlineHits(0)):0; }
"""

TOTALS = """    if (candidate) inlineNames.forEach((name,index)=>{
      const n=Number(candidate.inlineHits(index+1));
      const symbol='d3dx9_27.dll!'+name;
      if (n) totals.set(symbol,(totals.get(symbol)??0)+n);
    });
"""

API = """
static volatile U GLOBAL ops0,ops1,ops2,ops3;
static volatile Counter GLOBAL muls,vectors,transposes,normals,coords,normalizes;
EXPOSE(inlineSlots) void inlineSlots(U a,U b,U c,U d) {
    ops0=a;ops1=b;ops2=c;ops3=d;
}
EXPOSE(inlineHits) Counter inlineHits(U op) {
    Counter a=muls,b=vectors,c=transposes,d=normals,e=coords,f=normalizes;
    if (op==1) return a;
    if (op==2) return b;
    if (op==3) return c;
    if (op==4) return d;
    if (op==5) return e;
    if (op==6) return f;
    return a+b+c+d+e+f;
}

static inline U transform(U index) {
    U x=ops0,y=ops1,z=ops2,t=ops3;
    U ops=index<16?(index<8?x:y):(index<24?z:t);
    U op=(ops>>((index&7)*4))&15;
    if (!op || op>6) return 0;
    U two=op==3 || op==6;
    U esp=load(regs+16),cleanup=two?12:16;
    if (esp<65536 || esp>bytes-cleanup) return 0;
    U target=load(guest+esp);
    if (target-base>=length) return 0;
    U dst=load(guest+esp+4),a=load(guest+esp+8),b=two?0:load(guest+esp+12);
    U size=op>=4?12:(op==2?16:64);
    if (dst<65536 || dst>bytes-size || a<65536 || a>bytes-size ||
        (dst<esp+cleanup && dst+size>esp) || (!two && (b<65536 || b>bytes-64))) return 0;
    if (!inlineMath(op,dst,a,b)) return 0;
    put(regs,dst);put(regs+16,esp+cleanup);put(regs+32,target);
    // Keep global accesses explicit. Wasm globals have no linear address.
    muls+=op==1;vectors+=op==2;transposes+=op==3;
    normals+=op==4;coords+=op==5;normalizes+=op==6;
    return 1;
}
"""


def compile_helper(host):
    source=(host/'state.c').read_text()
    marker='static U loop('
    dispatch='mathOp(thread,(p-firstMath)>>4);'
    require(source.count(marker)==source.count(dispatch)==1,'unexpected math dispatch')
    code=Path(__file__).with_suffix('.inc').read_text()
    path=host/'inline.c'
    path.write_text(source.replace(marker,code+API+marker).replace(dispatch,
        'U index=(p-firstMath)>>4;\n            if (!transform(index)) mathOp(thread,index);'))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'inline.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib','-ffp-contract=off',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,path],check=True)
    return out.read_bytes()


def prepare(host):
    baseline=state_batch.prepare(host)
    require(sha256(baseline).hexdigest()==state_batch.DIGEST,'unexpected state module')
    raw=compile_helper(host)
    require(sha256(raw).hexdigest()==DIGEST,'unexpected inline math module')
    change(host,'startup',[('return {start,mask,commit};\n  }\n  function stateSlots',
        'return {start,mask,commit,selectors:slots.map(b=>b.selector)};\n  }\n  function stateSlots')])
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  let mathCalls=0;',METHODS+'  let mathCalls=0;'),
        ('    const totals=host.completed();\n','    const totals=host.completed();\n'+TOTALS),
        ('mathCount:()=>mathCalls,','mathCount:()=>mathCalls+inlineMathCount(),inlineMathBatch,inlineMathCount,'),
    ])
    return raw
