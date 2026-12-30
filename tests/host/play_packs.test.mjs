import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdtemp,mkdir,rename,rm,symlink,writeFile} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {zstdCompressSync,zstdDecompressSync} from 'node:zlib';
import {playPacks} from '../../tools/play_packs.mjs';
import {openAssets} from '../../web/r2/assets.mjs';

const hash=data=>createHash('sha256').update(data).digest('hex');
const page=65536;
const groups=['shared','menu','esm','meshes','textures','sounds','voices','video','misc'];
async function fixture(t,{descriptor=()=>{},catalog=()=>{},audio=true,compress=false}={}) {
  const root=await mkdtemp(join(tmpdir(),'reoblivion-n0-'));
  t.after(()=>rm(root,{recursive:true,force:true}));
  const pages=[Buffer.alloc(page,1),Buffer.alloc(page,2),Buffer.alloc(43,3)];
  const encoded=pages.map((raw,i)=>compress && i===0?zstdCompressSync(raw):raw);
  const source=Buffer.concat(pages),data=Buffer.concat(encoded);
  const group=audio?'sounds':'textures',packHash=hash(data);
  const asset='assets/'+group+'/'+packHash+'.pack';
  const table=Buffer.alloc(3*82);
  let offset=0;
  for (let i=0;i<3;i++) {
    const raw=pages[i],stored=encoded[i];
    const row=table.subarray(i*82,(i+1)*82);
    row.write(hash(raw),0,'hex');
    row.write(packHash,32,'hex');
    row.writeUInt32LE(data.length,64);
    row.writeUInt32LE(offset,68);
    row.writeUInt32LE(stored.length,72);
    row.writeUInt32LE(raw.length,76);
    row[80]=groups.indexOf(group);
    row[81]=Number(raw!==stored);
    offset+=stored.length;
  }
  descriptor(table);
  const key=hash(table),index='index/'+key+'.bin';
  const files=[{path:audio?'Data/Oblivion - Sounds.bsa':'Data/Oblivion - Textures.bsa',
    bytes:source.length,role:'playerAssets',fatTime:12345,sha256:hash(source)}];
  const meta={schema:1,groups:[...groups],pageBytes:page,indexPages:256,files:[{...files[0],indexes:[key]}]};
  catalog(meta);
  const bytes=Buffer.from(JSON.stringify(meta)),id=hash(bytes),name='catalog/'+id+'.json';
  const counts=b=>({count:1,bytes:b.length,maxBytes:b.length});
  const release={catalog:id,catalogBytes:bytes.length,files:1,sourceBytes:source.length,
    indexPages:256,pageBytes:page,pages:3,uniquePages:3,codecs:compress?{raw:2,zstd:1}:{raw:3},
    index:counts(table),assets:counts(data)};
  for (const path of ['catalog','index','assets/'+group]) await mkdir(join(root,path),{recursive:true});
  for (const [path,body] of [[asset,data],[index,table],[name,bytes]]) await writeFile(join(root,path),body);
  return {root,release,files,asset,index,name,data,bytes,table,open:()=>playPacks(root,files,release)};
}

test('N0 serves merged encoded ranges to the browser transport and verifies decoded content',async t=>{
  const f=await fixture(t,{compress:true}),{packed,read}=await f.open();
  const ranges=[];
  async function fetchImpl(path,{headers}) {
    const part=await read(path,headers.Range);
    assert.ok(!part.error);
    const response={'Content-Length':String(part.bytes.length)};
    if (part.range) {
      ranges.push(headers.Range);
      response['Content-Range']=part.range;
    }
    return new Response(part.bytes,{status:part.range?206:200,headers:response});
  }
  const reader=await openAssets({base:'/packs',...packed,decodeZstd:zstdDecompressSync,
    transportOptions:{fetchImpl,retries:0}});
  const {path,bytes,sha256}=f.files[0];
  assert.deepEqual(await reader.readAt(path,page-1,2),Uint8Array.of(1,2));
  assert.equal(hash(await reader.readAt(path,0,bytes)),sha256);
  const tail=f.data.length-43;
  assert.deepEqual(ranges,['bytes=0-'+(tail-1),'bytes='+tail+'-'+(f.data.length-1)]);
});

test('N0 exposes only release metadata and exact validated bytes including concurrent first ranges',async t=>{
  const f=await fixture(t);
  const {packed,read}=await f.open();
  assert.deepEqual(packed,{catalog:hash(f.bytes),catalogBytes:f.bytes.length});
  assert.deepEqual(await read('/packs/'+f.name),{type:'application/json',bytes:f.bytes,priority:'needed'});
  assert.deepEqual(await read('/packs/'+f.index),{type:'application/octet-stream',bytes:f.table,priority:'blocking'});
  const url='/packs/'+f.asset;
  const [a,b]=await Promise.all([read(url,'bytes=1-131072'),read(url,'bytes=131114-131114')]);
  assert.deepEqual(a,{bytes:f.data.subarray(1,131073),priority:'blocking',type:'application/octet-stream',
    range:'bytes 1-131072/131115'});
  assert.deepEqual(b.bytes,f.data.subarray(-1));
  assert.equal(b.range,'bytes 131114-131114/131115');
  const other=await fixture(t,{audio:false});
  const normal=await other.open();
  assert.equal((await normal.read('/packs/'+other.index)).priority,'needed');
  assert.equal((await normal.read('/packs/'+other.asset,'bytes=0-0')).priority,'needed');
});

test('N0 HTTP names are a closed set, with strict bounded single ranges on packs only',async t=>{
  const f=await fixture(t);
  const {read}=await f.open();
  const url='/packs/'+f.asset;
  for (const range of [undefined,'','bytes=-42','bytes=0-','bytes=0-131072','bytes=131114-131115',
    'bytes=6-5','bytes=0-1,3-4','bytes=00-01','bytes=0-2.5','items=1-2','bytes=0-9007199254740993'])
    assert.deepEqual(await read(url,range),{error:416,range:'bytes */131115'});
  for (const path of [f.index,f.name]) assert.deepEqual(await read('/packs/'+path,'bytes=0-0'),{error:416});
  const extra='assets/sounds/'+hash('unreferenced')+'.pack';
  await writeFile(join(f.root,extra),'unreferenced');
  for (const path of [extra,'../'+f.asset,'%2e%2e/'+f.index,f.name+'?v=1',f.index.toUpperCase(),
    f.asset.replace('sounds','voices'),f.asset+'/',f.asset+'#chunk','catalog','index/'+hash('foo')+'.bin'])
    assert.deepEqual(await read('/packs/'+path,'bytes=0-0'),{error:404});
});

test('N0 trust begins at the checked-in release and exact input lock',async t=>{
  const f=await fixture(t);
  await assert.rejects(playPacks('',f.files,f.release),/directory/);
  for (const change of [{role:'other'},{bytes:17},{sha256:hash('other')},{fatTime:7},{path:'Data/Other.bsa'}])
    await assert.rejects(playPacks(f.root,[{...f.files[0],...change}],f.release),/player file/);
  await assert.rejects(playPacks(f.root,[],f.release),/file count/);
  await assert.rejects(playPacks(f.root,f.files,{...f.release,pages:1}),/totals/);
  await assert.rejects(playPacks(f.root,f.files,{...f.release,catalog:'../fake'}),/release/);
  await writeFile(join(f.root,f.index),Buffer.alloc(f.table.length));
  await assert.rejects(f.open(),/manifest digest/);
  await writeFile(join(f.root,f.name),Buffer.alloc(f.bytes.length));
  await assert.rejects(f.open(),/manifest digest/);
});

test('N0 rejects unsupported layout and malformed descriptors even in a correctly hashed fixture',async t=>{
  for (const catalog of [x=>x.groups[5]='../escape',x=>x.files[0].indexes[0]='../escape',
    x=>x.files.push(x.files[0])])
    await assert.rejects((await fixture(t,{catalog})).open(),/invalid N0/);
  for (const descriptor of [b=>b[80]=9,b=>b[81]=2,b=>b.writeUInt32LE(0,72),
    b=>b.writeUInt32LE(0,82+68),b=>b.writeUInt32LE(0xffffffff,64),b=>b.writeUInt32LE(42,2*82+76)])
    await assert.rejects((await fixture(t,{descriptor})).open(),/invalid N0/);
});

test('N0 validates Rice descriptor scope and release counts before opening objects',async t=>{
  for (const [schema,audio,codec] of [[1,true,4],[2,true,4],[3,false,4],[3,true,5],[3,true,4]]) {
    const f=await fixture(t,{audio,compress:true,catalog:m=>m.schema=schema,descriptor:b=>b[81]=codec});
    f.release.schema=schema;
    f.release.codecs={raw:2,rice:1};
    if (schema===3 && audio && codec===4) {
      await f.open();
      f.release.codecs.rice=0;
      await assert.rejects(f.open(),/totals/);
    } else await assert.rejects(f.open(),/descriptor/);
  }
});

test('N0 refuses symlink components, truncated objects and stale or corrupt pack contents',async t=>{
  const f=await fixture(t);
  const url='/packs/'+f.asset,path=join(f.root,f.asset);
  const {read}=await f.open();
  assert.equal((await read(url,'bytes=0-3')).bytes.length,4);
  await rename(path,path+'.old');
  const corrupt=Buffer.from(f.data);
  corrupt[corrupt.length-1]^=1;
  await writeFile(path,corrupt);
  assert.deepEqual(await read(url,'bytes=0-3'),{error:409});
  const bad=await f.open();
  assert.deepEqual(await bad.read(url,'bytes=0-3'),{error:409});
  await writeFile(path,corrupt.subarray(1));
  await assert.rejects(f.open(),/file size/);
  await rm(path);
  await symlink(path+'.old',path);
  await assert.rejects(f.open(),/path/);
  await rename(join(f.root,'index'),join(f.root,'other'));
  await symlink('other',join(f.root,'index'));
  await assert.rejects(f.open(),/path/);
});
