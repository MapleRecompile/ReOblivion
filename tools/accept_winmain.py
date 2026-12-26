"""Test a local worker against a closed route list. No game directory is served."""
import argparse
import json
from tempfile import TemporaryDirectory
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


def packed_check(temp,wasm,image,chrome,report,routes,profile,expected):
    from tools.image.source import open_source
    from tools.pack import assets, engine
    meta=json.loads(profile)
    with open_source(image,image=True) as src:
        lock={'files':{'oblivion_default.ini':meta['file']}}
        meta['assets']=assets.run(src,lock,temp/'data')
    meta['engine']=engine.build(wasm,temp/'client',262144)
    routes.pop('/template')
    routes['/profile']=('application/json',lambda:json.dumps(meta).encode())
    routes['/']=('text/html',lambda:PAGE.replace(b'host/worker.mjs',b'host/packed-worker.mjs'))
    for path in ['web/r2/'+name+'.mjs' for name in ('assets','client','engine','zstd','transport','pacing')]+[
            'web/telemetry.mjs','tools/perf/metrics.mjs','tests/host/packed-worker.mjs']:
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    for path in ('sha2.js','_md.js','_u64.js','utils.js'):
        dep=ROOT/'tools/pack/worker/node_modules/@noble/hashes'/path
        require(dep.is_file(),'install locked worker dependencies first')
        routes['/vendor/'+path]=('text/javascript',dep.read_bytes)
    for name,digest in {
        'zstd.mjs':'3aa8e8b3dc2f359ba973d02e18f874b1cb647c78aad553a21143ade68bc86138',
        'zstd.wasm':'f0d53cab811262b0bdfef3e3633e5674393a3338440ba75ae846c7e27af6e004'
    }.items():
        dep=ROOT.parent/'retro-gaming-site/remaple/client'/name
        require(sha(dep)==digest,'unexpected decoder')
        mime='application/wasm' if name.endswith('wasm') else 'text/javascript'
        routes['/vendor/'+name]=(mime,dep.read_bytes)
    ranges={}
    manifests=0
    for root in [temp/'client',temp/'data']:
        for p in root.rglob('*'):
            if p.is_file():
                path='/'+p.relative_to(root).as_posix()
                if p.suffix=='.pack':
                    ranges[path]=p
                else:
                    manifests+=p.stat().st_size
                    routes[path]=('application/octet-stream',p.read_bytes)
    response,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None)
    result=json.loads(response)
    require(result.get('result')==expected,'packed Worker mismatch: '+response[:512])
    network=result['io']['arrived']['bytes']
    content=sum(n for _,n in sizes)
    data=[n for url,n in sizes if url.startswith('/assets/')]
    require(len(data)==1 and content==meta['engine']['encodedBytes']+sum(data) and
            manifests+content==network,'unexpected transport totals')
    result.update(engine=meta['engine'],assetEncodedBytes=sum(data),manifestBytes=manifests,
                  ranges=len(sizes),maxRange=max(n for _,n in sizes),profile='balanced')
    if report:
        (REPORT/'winmain-streamed.json').write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
    print(json.dumps(result))


def check(build, image, chrome, report, packed=False):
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
        'codepage','cpu','critical','desktop','heap','locale','locals','modules','process','runtime',
        'registry','semaphore','startup','time','virtual')]
    paths+=['web/vfs/'+name+'.mjs' for name in ('profile','logs','readonly','plugin_file')]
    paths+=['tests/host/worker.mjs','tests/host/winmain.mjs']
    for name in paths:
        path=ROOT/name
        require(not path.is_symlink() and path.resolve()==path,'unexpected module path')
        routes['/'+name]=('text/javascript',path.read_bytes)
    expected=dict(entry='0040DC50',stop='FindWindowA',templateBytes=file['bytes'],waits=1,
                  handled=818569,distinct=50)
    if packed:
        with TemporaryDirectory() as tmp:
            return packed_check(Path(tmp),wasm,image,chrome,report,routes,profile,expected)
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
    cli.add_argument('--packed',action='store_true')
    args=cli.parse_args()
    check(args.build,args.image,args.chrome,args.report,args.packed)
