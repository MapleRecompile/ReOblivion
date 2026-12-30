"""Compare two clean, source-only builds and exercise the real entry boundary."""
import argparse
from contextlib import contextmanager, nullcontext
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import threading
import json
import os
import re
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
    result=subprocess.run(command,cwd=work,env=env,capture_output=True,text=True,timeout=1800)
    if expect is not None:
        require(result.returncode!=0 and expect in result.stderr,'expected rejection: '+expect)
    elif result.returncode:
        raise RuntimeError(result.stderr[-1200:])
    return result.stdout


@contextmanager
def private_origin():
    """Keep one loopback listener and a disposable Chrome profile across checks."""
    with TemporaryDirectory() as work, ThreadingHTTPServer(('127.0.0.1',0),None) as server:
        yield work,server


def check_browser(wasm, chrome, *, site=None, routes=None, ranges=None, expected='2/c00670/9641d4', timeout=90, restart=None, max_result_bytes=4096, visible=False, progress=None, autoplay=False, on_launch=None, cache_probe=None, on_result=None, isolated=False):
    # Streaming compilation avoids giant inline scripts and synchronous
    # WebAssembly.Module on Chrome's main thread. Only expose the chosen file.
    done=threading.Event()
    events=[]
    rejected=[]
    page=b"""<!doctype html><meta charset=utf-8><script type=module>
let result;
try {
  const {instance:{exports:w}}=await WebAssembly.instantiateStreaming(fetch("/probe.wasm"),{});
  w.initialize_sections(); w.bind_imports(); w.enter(0x9641bc);
  result=[w.run(32),w.pc().toString(16),w.last().toString(16)].join("/");
} catch (e) { result=String(e).slice(0,500); }
await fetch("/result",{method:"POST",body:result});
</script>"""

    ranges=ranges or {}
    sizes=[]
    routes=routes or {'/':('text/html',lambda:page)}

    class Probe(BaseHTTPRequestHandler):
        def log_message(self, *args):
            pass

        def end_headers(self):
            # Serve the document and its workers under the same isolation policy.
            if isolated:
                self.send_header('Cross-Origin-Opener-Policy','same-origin')
                self.send_header('Cross-Origin-Embedder-Policy','require-corp')
            super().end_headers()

        def allowed(self):
            return self.headers.get('Host')==host

        def do_GET(self):
            binary=wasm is not None and self.path=='/probe.wasm'
            if not self.allowed() or not (binary or self.path in routes or self.path in ranges):
                self.send_error(404)
                return
            if self.path in ranges:
                path=ranges[self.path]
                match=re.fullmatch(r'bytes=(\d{1,10})-(\d{1,10})',self.headers.get('Range',''))
                total=path.stat().st_size
                if not match:
                    self.send_error(416)
                    return
                start,end=map(int,match.groups())
                if not 0<=start<=end<total or end-start>=131072:
                    self.send_error(416)
                    return
                with path.open('rb') as f:
                    f.seek(start)
                    body=f.read(end-start+1)
                sizes.append((self.path,start,len(body)))
                self.send_response(206)
                self.send_header('Content-Range',f'bytes {start}-{end}/{total}')
                self.send_header('Content-Length',str(len(body)))
                self.send_header('Cache-Control','no-store')
                self.send_header('Cross-Origin-Resource-Policy','same-origin')
                self.end_headers()
                self.wfile.write(body)
                return
            if binary:
                mime='application/wasm'
                length=wasm.stat().st_size
            else:
                mime,fn=routes[self.path]
                body=fn()
                length=len(body)
            self.send_response(200)
            self.send_header('Content-Type',mime)
            cacheable=cache_probe is not None and (binary or self.path.startswith('/asset/'))
            self.send_header('Cache-Control','private, max-age=3600' if cacheable else 'no-store')
            self.send_header('Cross-Origin-Resource-Policy','same-origin')
            self.send_header('Content-Length',str(length))
            self.end_headers()
            if binary:
                with wasm.open('rb') as stream:
                    shutil.copyfileobj(stream,self.wfile,256*1024)
            else:
                self.wfile.write(body)
            if cacheable:
                cache_probe(self.path,length)

        def do_POST(self):
            n=int(self.headers.get('Content-Length','0'))
            if (progress and self.allowed() and self.headers.get('Origin')==origin and
                    self.path=='/progress' and 0<n<=32):
                line=self.rfile.read(n)
                if re.fullmatch(rb'[01] [0-9]{1,5} [0-9]{1,3} [0-9]',line):
                    progress(*map(int,line.split()))
                    self.send_response(204)
                    self.end_headers()
                    return
            if not (self.allowed() and self.headers.get('Origin')==origin and self.path=='/result' and n>0):
                self.send_error(400)
                return
            if n>max_result_bytes:
                self.send_error(413)
                rejected.append(n)
                done.set()
                return
            result=self.rfile.read(n)
            if on_result:
                on_result()
            events.append(result.decode('utf8','replace'))
            self.send_response(204)
            self.end_headers()
            done.set()

    with (private_origin() if site is None else nullcontext(site)) as (work,server):
        server.RequestHandlerClass=Probe
        host=f'127.0.0.1:{server.server_port}'
        origin='http://'+host
        worker=threading.Thread(target=server.serve_forever,daemon=True)
        worker.start()
        try:
            for launch in range(2 if restart else 1):
                if launch:
                    restart(events.pop(),sizes.copy())
                    sizes.clear()
                    done.clear()
                with subprocess.Popen([chrome,*([] if visible else ['--headless']),'--no-first-run','--disable-background-networking',
                        *(['--autoplay-policy=no-user-gesture-required'] if autoplay else []),
                        *(['--disk-cache-size=1073741824'] if cache_probe is not None else []),
                        '--user-data-dir='+work+'/chrome',origin+'/'],stdout=subprocess.DEVNULL,
                        stderr=subprocess.DEVNULL) as process:
                    try:
                        if on_launch:
                            on_launch(launch,process.pid)
                        finished=done.wait(timeout)
                        require(not rejected, f'browser result exceeds {max_result_bytes} bytes: {rejected}')
                        require(finished and len(events)==1 and (expected is None or events==[expected]),
                                f'browser entry mismatch after {len(sizes)} ranges: {events!r}')
                    finally:
                        process.terminate()
                        try:
                            process.wait(timeout=10)
                        except subprocess.TimeoutExpired:
                            process.kill()
        finally:
            server.shutdown()
            worker.join()
            server.RequestHandlerClass=None
    return events[0],sizes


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
    require(manifest['profile']==PROFILE and manifest['scope'] in ('entry-through-first-host-call','discovered-cfg'),
            'wrong snapshot')
    with TemporaryDirectory() as temp:
        a,b=Path(temp)/'a',Path(temp)/'b'
        objects,event=clean(a,src)
        require(clean(b,src)==(objects,event),'different objects, Wasm or execution traces')
        wasm=a/'build/web/oblivion.wasm'
        if browser:
            check_browser(wasm,browser)
        if manifest['scope']=='entry-through-first-host-call':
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
            prefix='bulk-' if manifest['scope']=='discovered-cfg' else ''
            if manifest.get('observedSha256'):
                prefix='refined-'
            if manifest.get('arenaMiB'):
                prefix='arena'+str(manifest['arenaMiB'])+'-'
            if manifest.get('postWindowSha256'):
                prefix='post-window-'+prefix
            for name,data in [(prefix+'objects',objects),(prefix+'wasm-abi',result)]:
                (REPORT/(name+'.json')).write_text(json.dumps(data,sort_keys=True,indent=2)+'\n')
        print(json.dumps(event),result['wasmSha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',type=Path,default=ROOT/'generated/client')
    cli.add_argument('--chrome',type=Path)
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    accept(args.source,args.chrome,args.report)
