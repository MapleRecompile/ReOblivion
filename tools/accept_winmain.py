"""Test a local worker against a closed route list. No game directory is served."""
import argparse
import json
from pathlib import Path

from tools.accept_probe import check_browser
from tools.analyze.pe import CONFIG, ROOT, REPORT, require
from tools.build_client import sha
from tools.image.default_ini import read_template

PAGE=b"""<!doctype html><meta charset=utf-8><script type=module>
const report=data=>fetch('/result',{method:'POST',body:JSON.stringify(data)});
const w=new Worker('/tests/host/worker.mjs',{type:'module'});
w.onmessage=({data})=>report(data);
w.onerror=event=>report({error:event.message});
</script>"""


def check(build, image, chrome, report):
    wasm=build/'oblivion.wasm'
    def config(name):
        return json.loads((CONFIG/(name+'.json')).read_bytes())
    file=config('inputs.lock')['files']['oblivion_default.ini']
    profile=json.dumps(dict(layout=config('layout'),imports=config('imports'),file=file)).encode()
    reads=[]

    def template():
        data=read_template(image)
        reads.append(len(data))
        return data

    routes={'/':('text/html',lambda:PAGE),'/profile':('application/json',lambda:profile),
            '/template':('application/octet-stream',template)}
    paths=['web/host/'+name+'.mjs' for name in (
        'codepage','cpu','critical','heap','locale','locals','modules','process','runtime',
        'semaphore','startup','time','virtual')]
    paths+=['web/vfs/'+name+'.mjs' for name in ('profile','logs','readonly')]
    paths+=['tests/host/worker.mjs','tests/host/winmain.mjs']
    for name in paths:
        path=ROOT/name
        require(not path.is_symlink() and path.resolve()==path,'unexpected module path')
        routes['/'+name]=('text/javascript',path.read_bytes)
    expected=dict(entry='0040DC50',stop='FindWindowA',templateBytes=file['bytes'],waits=1,
                  handled=818569,distinct=50)
    check_browser(wasm,chrome,routes=routes,expected=json.dumps(expected,separators=(',',':')))
    require(reads==[file['bytes']],'expected one template request')
    result=dict(worker='Chrome',wasmSha256=sha(wasm),wasmBytes=wasm.stat().st_size,
                templateRequests=len(reads),**expected)
    if report:
        (REPORT/'winmain-worker.json').write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
    print(json.dumps(result))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,default=ROOT/'build/refined')
    cli.add_argument('--image',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    check(args.build,args.image,args.chrome,args.report)
