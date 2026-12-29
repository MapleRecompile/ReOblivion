"""A private direct-call experiment for locked, pure D3D9 displays."""
import argparse
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.perf import constant_batch
from tools.perf.scalar_batch import ROOT, change


# Recheck receiver identity, lifetime and the guest vtable on every call.
# The object owns the method so disposal cannot leave a cached handler alive.
BIND = """    bindConstant(selector) {
      const slot=slots.get(selector);
      if (slot?.type!=='IDirect3DDevice9' || slot.words!==4 ||
          !(slot.index===94 && slot.name==='SetVertexShaderConstantF' ||
            slot.index===109 && slot.name==='SetPixelShaderConstantF')) return;
      return esp=>{
        const obj=receiver(slot,get(esp+4));
        if (!obj?.writeConstant) return;
        return obj.writeConstant(slot.name,get(esp+8),get(esp+12),get(esp+16),
                                 {start:esp,end:esp+20});
      };
    },
"""

DIRECT = """      const write=provider.bindConstant(selector);
      function commitDirect(esp,next) {
        if (!write) return false;
        const eax=write(esp);
        if (eax===undefined) return false;
        writeResult(b,esp,next,20,eax);
        return true;
      }
      return {pc,commitConstant,commitDirect};"""

CONTROL = """  let direct=true,directCalls=0;
  function directBatch(on) {
    if (typeof on!=='boolean') throw TypeError('direct batch mode');
    direct=on;
  }
"""

FAST = """    if (direct && locked && slot.commitDirect(esp>>>0,next>>>0)) {
      constants++;
      directCalls++;
      return 1;
    }
"""


def extend(host):
    """Apply after constant_batch, math_batch or reference_batch.prepare."""
    if (host/'web/host').resolve()==(ROOT/'web/host').resolve():
        raise ValueError('requires a private host')
    change(host,'com',[
        ('{separateCount=false}={}', '{separateCount=false,writeConstant}={}'),
        ('    obj.identity=identity;', '    obj.identity=identity;\n    if (writeConstant) obj.writeConstant=writeConstant;'),
        ('    bindFrame(name) {', BIND+'    bindFrame(name) {'),
    ])
    change(host,'d3d_device',[
        ('      drop(owner);\n    });',"""      drop(owner);
    },0,{writeConstant(method,start,p,count,frame) {
      return target.lost()?lost:shaders.transfer(method,start,p,count,frame);
    }});"""),
    ])
    change(host,'startup', [('      return {pc,commitConstant};', DIRECT)])
    callback='  function constant(thread,pc,esp,next) {'
    commit='    const event=slot.commitConstant(thread>>>0,esp>>>0,next>>>0);'
    change(host,'runtime',[
        (callback,CONTROL+callback),
        (commit, FAST+commit),
        ('constantBatch,constantCount:()=>constants,',
         'constantBatch,constantCount:()=>constants,directBatch,directCount:()=>directCalls,'),
    ])


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--runs',type=int,default=1)
    args=parser.parse_args()
    with TemporaryDirectory() as tmp:
        host=Path(tmp).resolve()
        constant_batch.prepare(host)
        extend(host)
        subprocess.run(['node','--test','tests/perf/constant_direct.mjs'],cwd=ROOT,check=True,
                       env=dict(os.environ,REOBLIVION_DIRECT_HOST=str(host)))
        for i in range(args.runs):
            subprocess.run(['node','tools/perf/constant_direct.mjs',host,str(i%2)],cwd=ROOT,check=True)
