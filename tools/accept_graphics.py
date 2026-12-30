"""Read back synthetic render targets in a dedicated browser worker."""
import argparse
import json
from pathlib import Path

from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.build_client import sha

PAGE = b"""<!doctype html><script>
const report=v=>fetch('/result',{method:'POST',body:JSON.stringify(v)});
const w=new Worker('/worker.mjs',{type:'module'});
w.onmessage=e=>report(e.data);
w.onerror=e=>report({error:e.message});
</script>"""
WORKER = b"""import {probeGraphics} from './probe.mjs';
import {verifyDisplay} from './tests/host/display.mjs';
import {verifyTextureUploads} from './tests/host/texture_gpu.mjs';
try {
  const result=await probeGraphics(navigator.gpu,async(profile,device)=>
    ({...profile,uploads:await verifyTextureUploads(device,profile)}));
  postMessage({...result,...await verifyDisplay()});
}
catch (e) {postMessage({error:String(e).slice(0,800)});}"""


def check(chrome, report):
    probe = ROOT/'web/gpu/probe.mjs'
    routes = {'/': ('text/html', lambda: PAGE), '/worker.mjs': ('text/javascript', lambda: WORKER),
              '/probe.mjs': ('text/javascript', probe.read_bytes)}
    for name in ('tests/host/display.mjs','tests/host/guest_texture.mjs','tests/host/texture_gpu.mjs','web/gpu/display.mjs','web/gpu/texture.mjs','web/gpu/fixed.mjs','web/gpu/programmable.mjs'):
        routes['/'+name]=('text/javascript',(ROOT/name).read_bytes)
    body, _ = check_browser(None, chrome, routes=routes, expected=None, max_result_bytes=8192)
    result = json.loads(body)
    require('error' not in result, body)
    require(result['fixedBatchPixels']==67*8,'fixed batch constants and buffer ordering')
    before,msaa,after=result['msaaEdges']
    require(before==after==0 and msaa>0,'missing 4x edge coverage or stale pipeline after reset')
    require(result['stencil']==[0xffff0000,0xff0000ff,0xff0000ff,0xffff0000],'stencil mask and reference')
    require(result['depthSamples']==[4,4],'explicit and implicit depth samples')
    require(result['readbacks']==[[256,256,0,262144],[73,3,1,876]],'BGRA readback and row padding')
    rows = result['rows']
    require(len(rows) == 4 and all(r['draws'] == 5 and r['verifiedPixels'] == 64 for r in rows),
            'incomplete render coverage')
    require(result['present']==[[640,480,'ff123456'],[800,600,'fffedcba']],'canvas readback')
    require(result['offscreen']==[
        [fmt,pixel,pixel,0xff123456] for fmt,pixel in (
            (21,0x00121b1b),(22,0xff121b1b),(32,0x001b1b12),(33,0xff1b1b12))],
        'offscreen clear or back buffer isolation')
    require(result['mipDraws']==[
        [21,0x00ff0000,0x00121b1b,0xff123456],[32,0x000000ff,0x001b1b12,0xff123456],
        [22,0xffff0000,0xff121b1b,0xff123456],[33,0xff0000ff,0xff1b1b12,0xff123456]],
        'offscreen mip strip, scissor or back buffer isolation')
    require(result['blendPixels'][:-1]==[0xffff00ff,0xff0000ff,0,0x00ff0000,0xffff00ff] and
            result['blendPixels'][-1] in (0xff7f00ff,0xff8000ff),
            'fixed blend factors or pipeline cache mismatch')
    require(result['filterPixels']==[0xffff0000,0xff00ff00,0xff0000ff,0xffffffff,0xff4040ff,
                                     0xff00ff00,0xffffffff,0xffff0000,0x80008000,0x80c00000],
            'fixed sampler addressing or filtering '+str(result['filterPixels']))
    expected_alpha=[]
    for a in (128,64):
        red=(a<<24)|0xff0000
        for compare in (lambda x,y:False, int.__lt__, int.__eq__, int.__le__, int.__gt__,
                        int.__ne__, int.__ge__, lambda x,y:True):
            for ref in (a-1,a,a+1):
                expected_alpha.append([red,red] if compare(a,ref) else [0xff0000ff,0xff00ff00])
    require(result['alphaPixels']==expected_alpha,'fixed alpha test or discarded fragment depth')
    require(result['ambientPixels']==[0x80000000,0x80603010,0x40805020,0x80c08040]*2,
            'vertex ambient, emissive or alpha mismatch '+str(result['ambientPixels']))
    strips = result['strips']
    require([r[:2] for r in strips] == [[n, m] for n in (2, 4) for m in (2, 0, 1, None)],
            'strip coverage')
    for _, mode, left, right, outside in strips:
        require(outside == 'ff000000', 'strip background')
        for pixel in (left, right):
            if mode == 2:
                # GPUs can approximate log2 when choosing the LOD.
                a, r, g, b = bytes.fromhex(pixel)
                require(a == 255 and b == 0 and 50 <= r <= 115 and abs(r+g-255) <= 1, 'mip interpolation')
            else:
                require(pixel == ('ff00ff00' if mode == 1 else 'ffff0000'), 'strip pixel')
    require(result['uploads']['verifiedBytes']==(151 if result['bc'] else 111),'texture upload bytes')
    require(result['uploads']['water']==[24,6,24,6,24],'water texture upload or float attachment')
    require(result['uploads']['cube']==[0x01010101*(10+i) for i in range(6)]+
            [0xff000080+i for i in range(6)],'cube upload, face target or sampling order')
    result.update(programmableSha256=sha(ROOT/'web/gpu/programmable.mjs'))
    result.update(textureSha256=sha(ROOT/'web/gpu/texture.mjs'))
    result.update(fixedSha256=sha(ROOT/'web/gpu/fixed.mjs'))
    result.update(probeSha256=sha(probe), displaySha256=sha(ROOT/'web/gpu/display.mjs'), worker='Chrome')
    if report:
        (REPORT/'graphics-readback.json').write_text(json.dumps(result, sort_keys=True, indent=2)+'\n')
    print(json.dumps(result))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome', type=Path, required=True)
    parser.add_argument('--report', action='store_true')
    args = parser.parse_args()
    check(args.chrome, args.report)
