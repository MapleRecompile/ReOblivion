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
    for name in ('tests/host/display.mjs','tests/host/texture_gpu.mjs','web/gpu/display.mjs','web/gpu/texture.mjs','web/gpu/fixed.mjs'):
        routes['/'+name]=('text/javascript',(ROOT/name).read_bytes)
    body, _ = check_browser(None, chrome, routes=routes, expected=None)
    result = json.loads(body)
    require('error' not in result, body)
    rows = result['rows']
    require(len(rows) == 4 and all(r['draws'] == 5 and r['verifiedPixels'] == 64 for r in rows),
            'incomplete render coverage')
    require(result['present']==[[640,480,'ff123456'],[800,600,'fffedcba']],'canvas readback')
    expected = [[n, mode, pixel, pixel, 'ff000000'] for n in (2, 4)
                for mode, pixel in [(2, 'ff00ff00'), (0, 'ffff0000'), (1, 'ff00ff00'), (None, 'ffff0000')]]
    require(result['strips'] == expected, 'strip pixels')
    require(result['uploads']['verifiedBytes']==(111 if result['bc'] else 71),'texture upload bytes')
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
