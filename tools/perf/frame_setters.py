"""Use positional D3D9 setter arguments in a private lock-cache host."""
import argparse
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.perf import lock_cache
from tools.perf.scalar_batch import ROOT, change


# Keep slot selection at bind time. Reading a short frame must not touch
# adjacent guest bytes. The receiver and its vtable remain live checks.
SELECT = """      const setter=slot.type==='IDirect3DDevice9' && ({
        SetVertexShaderConstantF:4, SetPixelShaderConstantF:4,
        SetRenderState:3, SetTextureStageState:4, SetSamplerState:4,
        SetVertexShader:2, SetPixelShader:2, SetTexture:3
      })[slot.name]===slot.words;
"""
INVOKE = """        if (setter && obj.deviceSetter) {
          const a=read(p), b=slot.words>=3?read(p+4):undefined;
          const c=slot.words===4?read(p+8):undefined;
          return obj.deviceSetter(slot.name,a,b,c,frame);
        }
"""

# Use the same handlers as run(). In particular, a lost display still
# accepts render, sampler and texture-stage state. SetTexture remains a
# normal poll boundary, including possible reentrant resource destruction.
DEVICE = """    },0,{deviceSetter(method,a,b,c,frame) {
      switch (method) {
        case 'SetRenderState': case 'SetTextureStageState': case 'SetSamplerState':
          return state.call(method,a,b,c,frame);
        case 'SetTexture': return target.lost()?lost:textures.bind(a,b);
        case 'SetVertexShader': return target.lost()?lost:shaders.bind('vs',a);
        case 'SetPixelShader': return target.lost()?lost:shaders.bind('ps',a);
        case 'SetVertexShaderConstantF': case 'SetPixelShaderConstantF':
          return target.lost()?lost:shaders.transfer(method,a,b,c,frame);
        default: throw Error('unexpected positional setter');
      }
    }});"""


def extend(host):
    if (host/'web/host').resolve() == (ROOT/'web/host').resolve():
        raise ValueError('requires a private host')
    marker = '      if (slot.index<3) return; // IUnknown uses its original argument layout.\n'
    change(host,'com',[
        ('{separateCount=false}={}', '{separateCount=false,deviceSetter}={}'),
        ('    obj.identity=identity;', '    obj.identity=identity;\n    if (deviceSetter) obj.deviceSetter=deviceSetter;'),
        (marker, marker+SELECT),
        ('        const p=frame.start+8;\n', '        const p=frame.start+8;\n'+INVOKE)
    ])
    change(host,'d3d_device',[('      drop(owner);\n    });','      drop(owner);\n'+DEVICE)])


def prepare(host):
    raw = lock_cache.prepare(host)
    extend(host)
    return raw


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT/'build/fps-stack-single/candidate')
    args = parser.parse_args()
    with TemporaryDirectory() as tmp:
        host = Path(tmp).resolve()
        prepare(host)
        # Counter and control are absent from prepare() and any timed host.
        change(host, 'com', [
            ('export function guestCom(', """export let arrays=0;
let enabled=true;
export function useSetters(value) { enabled=value; }
export function guestCom("""),
            ('if (setter && obj.deviceSetter)', 'if (enabled && setter && obj.deviceSetter)'),
            ('        let args;', '        arrays++;\n        let args;')
        ])
        subprocess.run(['node','--test','--test-concurrency=1','tests/perf/frame_setters.mjs',
                        'tests/perf/constant_batch.mjs','tests/perf/state_batch.mjs'],
                       cwd=ROOT,check=True,env=dict(os.environ,REOBLIVION_SCALAR_BATCH=str(host),
                                                   REOBLIVION_FRAME_SETTERS=str(host),
                                                   REOBLIVION_SCALAR_BUILD=str(args.build.resolve())))
