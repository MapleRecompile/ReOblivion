import { test } from 'node:test';
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { zstdDecompressSync } from 'node:zlib';
import { openAssets } from '../../web/r2/assets.mjs';

const PAGE = 65536;
const fixture = JSON.parse(execFileSync('python3', ['-B','-c', `
import tempfile, base64, json
from pathlib import Path
from tools.image.inventory import collect
from tools.image.source import open_source
from tools.pack import assets
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    (root/'Data').mkdir()
    (root/'Oblivion.exe').write_bytes(b'MZ')
    (root/'Data/test.esm').write_bytes(b'a'*65536 + b'b'*65536 + b'c'*65536 + b'a'*(253*65536) + b'end')
    out = root/'pack'
    with open_source(root, image=False) as source:
        summary = assets.build(source, dict(files=collect(source)), out)
    print(json.dumps(dict(summary=summary, blobs={p.relative_to(out).as_posix():
        base64.b64encode(p.read_bytes()).decode() for p in out.rglob('*') if p.is_file()})))
`], { cwd:new URL('../../',import.meta.url), encoding:'utf8' }));

function setup(options = {}) {
  const reads = [];
  let damage;
  async function fetchImpl(url, { headers }) {
    const data = Buffer.from(fixture.blobs[url.slice(1)], 'base64');
    reads.push([url,headers.Range]);
    if (damage && url.startsWith('/' + damage)) data[0] ^= 1;
    if (!headers.Range) return new Response(data);
    const span = headers.Range.slice(6);
    const [start,end] = span.split('-').map(Number);
    return new Response(data.subarray(start,end+1), {
      status:206, headers:{'Content-Range':'bytes '+span+'/'+data.length}
    });
  }
  return { reads, damage:kind => damage = kind, open: () => openAssets({
    ...fixture.summary, base:'/', transportOptions:{fetchImpl}, decodeZstd:zstdDecompressSync, ...options
  }) };
}
const file = 'DATA/test.esm';

test('Python N0 output, lazy indexes, contiguous coalescing, shared in-flight and hot reads', async () => {
  const {open,reads} = setup();
  const reader = await open();
  assert.equal(reads.length,1);
  const [both,one] = await Promise.all([reader.readAt(file,PAGE-1,2),reader.readAt(file,0,1)]);
  assert.deepEqual(both,Uint8Array.of(97,98));
  assert.equal(reads.length,3);
  one[0] = 0;
  assert.equal((await reader.readAt(file,0,1))[0],97);
  assert.equal(reads.length,3);
  assert.deepEqual(await reader.readAt(file,256*PAGE-1,4),Uint8Array.of(97,101,110,100));
  assert.equal(reads.length,5);
  assert.equal(reads.filter(([url]) => url.startsWith('/index')).length,2);
});

test('cached middle page splits requests and LRU is byte bounded', async () => {
  const {open,reads} = setup({cacheBytes:PAGE*2 + 256*82});
  const reader = await open();
  await reader.readAt(file,PAGE,1);
  await reader.readAt(file,0,PAGE*3);
  assert.equal(reads.length,5);
  const {cachedBytes,storedBytes,decodedBytes}=reader.stats();
  const wire=reads.slice(2).reduce((n,[,range])=>{
    const [start,end]=range.slice(6).split('-').map(Number);
    return n+end-start+1;
  },0);
  assert.equal(storedBytes,256*82+wire);
  assert.equal(decodedBytes,PAGE);
  assert.equal(cachedBytes,storedBytes+decodedBytes);
  assert.ok(cachedBytes<=PAGE*2+256*82);
  const spans = reads.slice(2).map(([,r]) => r.slice(6).split('-').map(Number));
  assert.equal(spans[1][1]+1,spans[0][0]);
  assert.equal(spans[0][1]+1,spans[2][0]);
});

test('cold compressed pages share a verified restore without fetching the range again', async()=>{
  let decodes=0,bad=false;
  const {open,reads}=setup({cacheBytes:256*82+1024,decodeZstd:(input,opts)=>{
    decodes++;
    const data=zstdDecompressSync(input,opts);
    if (bad) data[0]^=1;
    return data;
  }});
  const reader=await open();
  const data=await reader.readAt(file,0,3*PAGE);
  assert.equal(reader.stats().decodedBytes,0);
  assert.equal(decodes,3);
  const requests=reads.length;
  bad=true;
  await assert.rejects(reader.readAt(file,0,1),/page digest/);
  assert.equal(reader.stats().inFlight,0);
  bad=false;
  const pair=await Promise.all([reader.readAt(file,0,1),reader.readAt(file,1,1)]);
  assert.equal(decodes,5);
  assert.equal(reader.stats().restores,2);
  assert.deepEqual(pair,[Uint8Array.of(97),Uint8Array.of(97)]);
  assert.deepEqual(await reader.readAt(file,0,3*PAGE),data);
  assert.equal(reads.length,requests);
});

test('wire LRU evicts only after all decoded copies are gone',async()=>{
  const index=256*82;
  const {open,reads}=setup({cacheBytes:index+20});
  const reader=await open();
  for (const offset of [0,PAGE,0]) {
    await reader.readAt(file,offset,1);
    assert.ok(reader.stats().cachedBytes<=index+20);
  }
  assert.equal(reads.filter(([,range])=>range).length,3);
  const empty=await setup({cacheBytes:0}).open();
  await empty.readAt(file,0,1);
  assert.equal(empty.stats().cachedBytes,0);
});

test('reject catalog, index and page corruption and retry cleanly', async () => {
  for (const kind of ['catalog','index','assets']) {
    const s = setup();
    s.damage(kind);
    if (kind === 'catalog') await assert.rejects(s.open(), /catalog digest/);
    else {
      const reader = await s.open();
      await assert.rejects(reader.readAt(file,0,1));
      s.damage(null);
      assert.equal((await reader.readAt(file,0,1))[0],97);
    }
  }
});

test('bounds, empty reads, absent decoder, invalid output size and digest', async () => {
  const s = setup({decodeZstd:null});
  const reader = await s.open();
  for (const args of [[-1,1],[1,-1],[0,256*PAGE+4],[.5,1]])
    await assert.rejects(reader.readAt(file,...args),/bounds/);
  assert.equal((await reader.readAt(file,0,0)).length,0);
  assert.equal(s.reads.length,1);
  await assert.rejects(reader.readAt(file,0,1),/Zstd decoder required/);
  for (const excess of [0,1]) {
    const bad = await setup({decodeZstd:(_,opts) => {
      assert.equal(opts.maxOutputLength,PAGE);
      return new Uint8Array(PAGE+excess);
    }}).open();
    await assert.rejects(bad.readAt(file,0,1), /page digest/);
  }
});

test('mounting and enumerating verified remote files needs only the catalog',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const s=setup();
  const source=await s.open();
  const vfs=mountReadOnly([{id:'base',source}],1);
  assert.equal(vfs.stat(file).path,'Data/test.esm');
  assert.equal(vfs.list('data','*.esm').length,1);
  assert.equal(s.reads.length,1);
  const h=vfs.open(file);
  assert.deepEqual([...(await vfs.readAt(h,PAGE-1,2))],[97,98]);
  vfs.close(h);
});
