// Serve only synthetic N0 fixtures and the modules under test on loopback.
import {createServer} from 'node:http';
import {execFileSync, spawn} from 'node:child_process';
import {once} from 'node:events';
import {mkdtempSync, readFileSync, rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {randomUUID} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {decoder} from '../play_engine.mjs';

const root = new URL('../../', import.meta.url);
const chrome = process.env.CHROME || '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
const compact = process.argv.includes('--sound-compact');
const rice = process.argv.includes('--sound-rice');
if (rice && compact) throw Error('choose one sound format');
const pack = JSON.parse(execFileSync('python3', ['-B','-c', `
import base64,json,tempfile,sys,random
from pathlib import Path
from tools.image.inventory import collect
from tools.image.source import open_source
from tools.pack import assets
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    (root/'Data').mkdir()
    (root/'Oblivion.exe').write_bytes(b'MZ')
    compact = sys.argv[1] == 'compact'
    rice = sys.argv[1] == 'rice'
    if compact or rice:
        rng = random.Random(10)
        def page(start, end):
            data = bytearray([start])
            sample = 65000
            for i in range(32767):
                scale = (1, 16, 256, 1024)[(i//1024)%4] if rice and start==0 else 48
                sample = (sample + rng.randint(-scale,scale)) & 65535
                data.extend(sample.to_bytes(2,'little'))
            data.append(end)
            raw = bytes(data)
            if rice and start!=0:
                return b'B'*65536
            codec, wire = assets.encode_sound(raw, compact=compact, rice=rice)
            assert codec == (4 if rice else 2) and len(wire) < len(assets.encode_sound(raw)[1])
            return raw
        (root/'Data/Oblivion - Sounds.bsa').write_bytes(page(0,65) + page(66,0))
    else:
        (root/'Data/demo.esm').write_bytes(b'A'*65536 + b'B'*65536 + b'end')
    out = root/'pack'
    with open_source(root, image=False) as source:
        summary = assets.run(source, dict(files=collect(source)), out, compact=compact, rice=rice)
    print(json.dumps(dict(summary=summary, blobs={p.relative_to(out).as_posix():
        base64.b64encode(p.read_bytes()).decode() for p in out.rglob('*') if p.is_file()})))
`,rice?'rice':compact?'compact':'default'], {cwd:root,encoding:'utf8'}));

async function browser(summary) {
  const {openAssets} = await import('/assets.mjs');
  const {browserDecoder,nativeZstdSupported} = await import('/zstd.mjs');
  const {createTransport} = await import('/transport.mjs');
  const native = nativeZstdSupported();
  const decodeZstd = await browserDecoder(async () => (await import('/vendor/zstd.mjs')).default());
  let requested = 0, arrived = 0, overflowRejected = false;
  const reader = await openAssets({...summary, base:'/', decodeZstd:async (data, opts) => {
    if (!overflowRejected) {
      try { await decodeZstd(data, {maxOutputLength:8}); }
      catch { overflowRejected = true; }
    }
    return decodeZstd(data,opts);
  }, transportOptions:{onTransfer(kind,n) {
    if (kind === 'request') requested += n;
    if (kind === 'arrival') arrived += n;
  }}});
  for (let i=0;i<2;i++) {
    const result = await reader.readAt(summary.schema>=2?'Data/Oblivion - Sounds.bsa':'Data/demo.esm',65535,2);
    if (String(result) !== '65,66') throw Error('bad content');
    if (!i) {
      var coldRequested = requested, coldArrived = arrived;
    }
  }
  let rejected200 = false;
  try { await createTransport().readRange('/wrong.pack',0,1,2); }
  catch (e) { rejected200 = e.message === 'HTTP 200'; }
  return {browser:navigator.userAgent,native,coldRequested,coldArrived,
    hotRequested:requested-coldRequested, hotArrived:arrived-coldArrived,overflowRejected,rejected200};
}

const token = '/' + randomUUID();
const files = new Map();
for (const name of ['assets','pacing','transport','zstd','sound_rice'])
  files.set('/'+name+'.mjs',readFileSync(new URL('web/r2/'+name+'.mjs',root)));
for (const [name,bytes] of Object.entries(pack.blobs)) files.set('/'+name,Buffer.from(bytes,'base64'));
try {
  for (const [url,bytes] of await decoder(fileURLToPath(root))) files.set(url,bytes);
} catch { /* Native decoders do not require the optional local module. */ }
files.set(token,Buffer.from('<script type=module>('+browser.toString()+')('+JSON.stringify(pack.summary)+
  ').catch(e=>({error:String(e)})).then(data=>fetch(location.pathname,{method:"POST",body:JSON.stringify(data)}))</script>'));
files.set('/wrong.pack',Buffer.from('xx'));
const {promise,resolve,reject} = Promise.withResolvers();
const requests = [];
const server = createServer((req,res) => {
  const url = req.url;
  if (url === token && req.method === 'POST') {
    let result = '';
    req.on('data',s => { result += s; if (result.length > 4096) req.destroy(); });
    req.on('end',() => { res.end(); resolve(result); });
    return;
  }
  let bytes = files.get(url);
  if (!bytes) return res.writeHead(404).end();
  const type = url.endsWith('.mjs') ? 'text/javascript' : url.endsWith('.wasm') ?
    'application/wasm' : url === token ? 'text/html' : 'application/octet-stream';
  res.setHeader('Content-Type',type);
  res.setHeader('Cache-Control','no-store');
  if (url.startsWith('/assets/')) {
    const match = /^bytes=(\d+)-(\d+)$/.exec(req.headers.range);
    if (!match || +match[1] > +match[2] || +match[2] >= bytes.length) return res.writeHead(416).end();
    res.statusCode = 206;
    res.setHeader('Content-Range','bytes '+match[1]+'-'+match[2]+'/'+bytes.length);
    bytes = bytes.subarray(+match[1],+match[2]+1);
  }
  if (url !== token) requests.push({url,status:res.statusCode,bytes:bytes.length,range:req.headers.range});
  res.setHeader('Content-Length',bytes.length);
  res.end(bytes);
});
const directory = mkdtempSync(join(tmpdir(),'n0-chrome-'));
let child,closed,timer;
try {
  server.listen(0,'127.0.0.1');
  await once(server,'listening');
  child = spawn(chrome,['--headless=new','--no-first-run','--disable-background-networking',
    '--disable-sync','--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1',
    '--user-data-dir='+directory,'http://127.0.0.1:'+server.address().port+token],{stdio:'ignore'});
  closed = once(child,'close').catch(reject);
  child.once('exit',() => reject(Error('Chrome stopped')));
  timer = setTimeout(() => reject(Error('browser timeout')),30000);
  const result = JSON.parse(await promise);
  const assets = requests.filter(r => /^\/(catalog|index|assets)\//.test(r.url));
  console.log(JSON.stringify({...result,requests},null,2));
  if (result.error || !result.overflowRejected || !result.rejected200 ||
      result.hotRequested || result.hotArrived || result.coldRequested !== result.coldArrived ||
      result.coldArrived !== assets.reduce((n,r)=>n+r.bytes,0) ||
      assets.length !== 3 || assets[2].status !== 206 ||
      ((compact || rice) && assets[2].bytes !== pack.summary.assets.bytes) ||
      requests.filter(r=>r.url==='/sound_rice.mjs').length !== Number(rice) ||
      requests.filter(r=>r.url==='/wrong.pack').length !== 1) throw Error('N1 browser check failed');
} finally {
  clearTimeout(timer);
  server.close();
  server.closeAllConnections();
  if (child?.pid) {
    child.kill();
    const force = setTimeout(() => child.kill('SIGKILL'),3000);
    await closed;
    clearTimeout(force);
  }
  rmSync(directory,{recursive:true,force:true,maxRetries:4});
}
