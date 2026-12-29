"""Batch five synchronous D3D9 setters on a private reference-scan host."""
import base64
from hashlib import sha256
import subprocess

from tools.analyze.pe import require
from tools.perf import reference_batch
from tools.perf.scalar_batch import change


DIGEST = 'ba78a2f547ce7f0dd710a52b018f11e6906c1c8c43d9736f23e41eaf9372cf2a'

API = """IMPORT(stateOp) U stateOp(U,U);
static U GLOBAL firstState;
static Counter GLOBAL stateMask;
EXPOSE(states) void states(U first,U low,U high) {
    firstState=first;
    stateMask=(Counter)low|((Counter)high<<32);
}
"""

DISPATCH = """        } else if (p-firstState < 64*16 && !(p&15) &&
                   (stateMask & ((Counter)1 << ((p-firstState)>>4)))) {
            if (!stateOp(thread,(p-firstState)>>4)) return status;
            pc=load(regs+32);sp=load(regs+16);
"""

SLOTS = """  function stateSlots(provider) {
    // No resource-binding slots: unbinding may dispose of the last
    // reference, making arbitrary GPU callbacks observe an uncharged prefix.
    const allowed=new Map([
      ['IDirect3DDevice9#57.SetRenderState',3],
      ['IDirect3DDevice9#67.SetTextureStageState',4],
      ['IDirect3DDevice9#69.SetSamplerState',4],
      ['IDirect3DDevice9#92.SetVertexShader',2],
      ['IDirect3DDevice9#107.SetPixelShader',2]
    ]);
    const slots=[],mask=[0,0];
    let start=0;
    for (const {slot,binding:b} of late) {
      const words=allowed.get(slot.name);
      if (!words || slot.dll!=='@com' || !slot.privateStub || slot.callingConvention!=='stdcall' ||
          slot.stackWords!==words || !b?.valid || b.words!==words || b.service!==provider ||
          !b.invokeFrame || b.yielding) continue;
      const pc=Number(slot.stubVA);
      if (!start) start=pc;
      const index=(pc-start)>>>4;
      if (index>=64) continue;
      slots[index]={b,pc,cleanup:4*(words+1)};
      mask[index>>>5]|=1<<(index&31);
    }
    function commit(thread,index) {
      const {b,pc,cleanup}=slots[index],esp=cpu.getUint32(16,true);
      // Fall back only before invoking the method. Its numeric errors
      // commit normally. A rejected receiver is already a pending event.
      if (!fits(esp,cleanup)) return;
      const next=read(esp);
      if (next<base || next>=imageEnd) return;
      const eax=b.invokeFrame(read(esp+4),thread,{start:esp,end:esp+cleanup},read);
      if (typeof eax!=='number') {
        if (eax?.pending!=='invalid COM receiver') throw Error('unexpected state result');
        return {handled:false,pc,symbol:b.symbol,reason:eax.pending};
      }
      writeResult(b,esp,next,cleanup,eax);
      return true;
    }
    return {start,mask,commit};
  }
"""

CONTROL = """  const states=host.stateSlots(com.provider);
  let stateEnabled=false,stateCalls=0;
  function stateBatch(on) {
    if (typeof on!=='boolean') throw TypeError('state batch mode');
    stateEnabled=on;
    if (!candidate) return;
    if (on && attached && locked) candidate.states(states.start,states.mask[0],states.mask[1]);
    else candidate.states(0,0,0);
  }
  function stateOp(thread,index) {
    const event=states.commit(thread>>>0,index);
    if (event===true) { stateCalls++;return 1; }
    waiting=event;
    return 0;
  }
"""


def extend(source):
    imports='IMPORT(scan_pairs) U scan_pairs(U,U,U,U);\n'
    fallback='        } else {\n            // TLS allocation state'
    require(source.count(imports)==source.count(fallback)==1,'unknown scan helper')
    return source.replace(imports,imports+API).replace(fallback,DISPATCH+fallback)


def prepare(host):
    """Default off. Require a certified pure, immutable own display.lost."""
    baseline=reference_batch.prepare(host)
    require(sha256(baseline).hexdigest()==reference_batch.DIGEST,'unexpected scan module')
    source=host/'state.c'
    source.write_text(extend((host/'scan.c').read_text()))
    clang=subprocess.check_output(['emcc','-print-prog-name=clang'],text=True).strip()
    out=host/'state.wasm'
    subprocess.run([clang,'--target=wasm32','-O3','-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o',out,source],check=True)
    raw=out.read_bytes()
    require(sha256(raw).hexdigest()==DIGEST,'unexpected state module')
    methods='  return { handle, advance, importGaps, completed, ready, constantSlots, mathSlots };'
    change(host,'startup',[(methods,SLOTS+methods.replace('mathSlots','mathSlots, stateSlots'))])
    change(host,'runtime',[
        (base64.b64encode(baseline).decode(),base64.b64encode(raw).decode()),
        ('  function constantBatch(value) {',CONTROL+'  function constantBatch(value) {'),
        ('    constantBatch(enabled);','    constantBatch(enabled);\n    stateBatch(stateEnabled);'),
        ('advance,constant,mathOp,scan_pairs:', 'advance,constant,mathOp,stateOp,scan_pairs:'),
        ('scanBatch,scanCount,','scanBatch,scanCount,stateBatch,stateCount:()=>stateCalls,'),
    ])
    return raw
