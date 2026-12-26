"""Compare two clean, source-only builds and exercise the real entry boundary."""
import argparse
import base64
import json
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import PROFILE, REPORT, ROOT, require
from tools.build_client import snapshot, sha
from tools.core_loader import activate

SUPPORT = ('build.sh','tools/build_client.py','tests/initializers.mjs','tests/source_boot.mjs')


def execute(work, command, *, expect=None):
    env={k:v for k,v in os.environ.items() if k in
         ('PATH','HOME','TMPDIR','EMSDK','EM_CONFIG','EMSDK_NODE','EMSDK_PYTHON','LANG')}
    env.update(PYTHONNOUSERSITE='1', PYTHONDONTWRITEBYTECODE='1', JOBS='2')
    result=subprocess.run(command,cwd=work,env=env,capture_output=True,text=True,timeout=180)
    if expect is not None:
        require(result.returncode!=0 and expect in result.stderr,'expected rejection: '+expect)
    elif result.returncode:
        raise RuntimeError(result.stderr[-1200:])
    return result.stdout


def check_browser(wasm, chrome):
    with TemporaryDirectory() as work:
        page=Path(work)/'probe.html'
        encoded=base64.b64encode(wasm.read_bytes()).decode('ascii')
        page.write_text('''<!doctype html><meta charset=utf-8><output></output><script>
const bytes=Uint8Array.from(atob("''' + encoded + '''"), c=>c.charCodeAt(0));
if(!WebAssembly.validate(bytes)) throw Error('invalid module');
const w=new WebAssembly.Instance(new WebAssembly.Module(bytes),{}).exports;
w.initialize_sections(); w.bind_imports(); w.enter(0x9641bc);
const reason=w.run(32);
document.querySelector("output").textContent=[reason,w.pc().toString(16),w.last().toString(16)].join("/");
document.currentScript.remove();
</script>''')
        result=subprocess.run([chrome,'--headless','--no-first-run','--disable-background-networking',
                '--user-data-dir='+work+'/chrome','--dump-dom',page.as_uri()],
                capture_output=True,text=True,timeout=60)
        require(not result.returncode and '<output>2/c00670/9641d4</output>' in result.stdout,
                'browser entry mismatch: '+result.stderr[-250:])


def clean(work, src):
    for filename in SUPPORT:
        target=work/filename
        target.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(ROOT/filename,target)
    shutil.copytree(src,work/'generated/client')
    execute(work,['sh','build.sh','wasm'])
    web=work/'build/web'
    meta='generated/client/initializers/initializers.json'
    execute(work,['node','tests/initializers.mjs','build/web/oblivion.wasm',meta])
    event=json.loads(execute(work,['node','tests/source_boot.mjs','build/web']))
    report=json.loads((web/'objects.json').read_bytes())
    require(sha(web/'oblivion.wasm')==report['wasm']['sha256'],'bad build digest')
    return report,event


def negative(work, digest):
    src=work/'generated/client'
    manifest=src/'manifest.json'
    data=json.loads(manifest.read_bytes())
    table=src/'initializers/sections.inc'
    hidden=work/'missing.inc'
    table.rename(hidden)
    execute(work,['sh','build.sh'],expect='file mismatch')
    hidden.rename(table)
    shard=next((src/'src').glob('*.cpp'))
    original=shard.read_bytes()
    shard.write_bytes(original+b' ')
    execute(work,['sh','build.sh'],expect='Digest mismatch')
    shard.write_bytes(original)
    dispatch=src/'dispatch.inc'
    lines=dispatch.read_text().splitlines(keepends=True)
    dispatch.write_text(''.join(line for line in lines if 'fn_009641bc(c)' not in line))
    data['files']['dispatch.inc']=sha(dispatch)
    manifest.write_text(json.dumps(data))
    execute(work,['sh','build.sh'],expect='Dispatch table differs')
    dispatch.write_text(''.join(lines))
    data['files']['dispatch.inc']=sha(dispatch)
    require(sha(work/'build/web/oblivion.wasm')==digest,'failed build replaced previous output')
    driver=src/'driver.cpp'
    driver.write_text(driver.read_text().replace('probe_version() { return 1;', 'probe_version() { return 2;'))
    data['files']['driver.cpp']=sha(driver)
    manifest.write_text(json.dumps(data))
    execute(work,['sh','build.sh'])
    require(sha(work/'build/web/oblivion.wasm')!=digest,'modified driver did not change Wasm')
    execute(work,['node','tests/source_boot.mjs','build/web','2'])


def accept(src, browser, report):
    manifest=snapshot(src)
    require(manifest['profile']==PROFILE and manifest['scope']=='entry-through-first-host-call',
            'wrong snapshot')
    with TemporaryDirectory() as temp:
        a,b=Path(temp)/'a',Path(temp)/'b'
        objects,event=clean(a,src)
        require(clean(b,src)==(objects,event),'different objects, Wasm or execution traces')
        wasm=a/'build/web/oblivion.wasm'
        if browser:
            check_browser(wasm,browser)
        negative(b,objects['wasm']['sha256'])
        activate()
        from recompcore.wasm_abi import interface
        imports,exports=interface(wasm)
        require(not imports and {e[0] for e in exports}=={'memory',*manifest['exports']},
                'unexpected imports or exports')
        result=dict(profile=PROFILE,scope=manifest['scope'],blocks=manifest['blocks'],
                    manifestSha256=sha(src/'manifest.json'),wasmBytes=wasm.stat().st_size,
                    wasmSha256=sha(wasm),cleanBuilds=2,firstEvent=event,imports=imports,exports=exports,
                    browserProbe='passed' if browser else None)
        if report:
            for name,data in [('objects',objects),('wasm-abi',result)]:
                (REPORT/(name+'.json')).write_text(json.dumps(data,sort_keys=True,indent=2)+'\n')
        print(json.dumps(event),result['wasmSha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',type=Path,default=ROOT/'generated/client')
    cli.add_argument('--chrome',type=Path)
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    accept(args.source,args.chrome,args.report)
