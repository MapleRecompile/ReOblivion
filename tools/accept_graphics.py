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
try {postMessage(await probeGraphics());}
catch (e) {postMessage({error:String(e).slice(0,800)});}"""


def check(chrome, report):
    probe = ROOT/'web/gpu/probe.mjs'
    routes = {'/': ('text/html', lambda: PAGE), '/worker.mjs': ('text/javascript', lambda: WORKER),
              '/probe.mjs': ('text/javascript', probe.read_bytes)}
    body, _ = check_browser(None, chrome, routes=routes, expected=None)
    result = json.loads(body)
    require('error' not in result, body)
    rows = result['rows']
    require(len(rows) == 4 and all(r['draws'] == 5 and r['verifiedPixels'] == 64 for r in rows),
            'incomplete render coverage')
    result.update(probeSha256=sha(probe), worker='Chrome')
    if report:
        (REPORT/'graphics-readback.json').write_text(json.dumps(result, sort_keys=True, indent=2)+'\n')
    print(json.dumps(result))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome', type=Path, required=True)
    parser.add_argument('--report', action='store_true')
    args = parser.parse_args()
    check(args.chrome, args.report)
