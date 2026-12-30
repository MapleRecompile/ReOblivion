// Compare encoded chunk identity for private builds, including those outside
// the play server's allowed object list. --stream also compiles and instantiates
// trusted local builds via the actual paced loader. No listener or game loop.
import assert from 'node:assert/strict';
import {open,readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {anchoredSource} from '../engine_anchors.mjs';
import {playEngine} from '../play_engine.mjs';

function source(dir) {
  return async()=>{
    const {wasm}=JSON.parse(await readFile(join(dir,'objects.json')));
    assert.equal(wasm.path,'oblivion.wasm');
    const file=await open(join(dir,wasm.path));
    try {
      return {file,size:(await file.stat()).size,sha:wasm.sha256};
    } catch (error) {
      await file.close();
      throw error;
    }
  };
}

async function catalog(acquire,previous) {
  const read=playEngine(acquire,'.',previous);
  const release=(await read('/stream/release.json')).bytes;
  const info=JSON.parse(release);
  const raw=(await read('/stream/catalog/'+info.catalog+'.json')).bytes;
  const index=JSON.parse(raw);
  assert.equal(info.catalogBytes,raw.length);
  assert.equal(info.wasmSha256,index.sha256);
  const rows=index.objects.flatMap(object=>object[2]);
  return {sha:index.sha256,schema:index.schema,metadata:release.length+raw.length,rows};
}

const key=([bytes,,digest])=>bytes+':'+digest;
function measure({sha,schema,metadata,rows},cached=new Set()) {
  const missing=rows.filter(row=>!cached.has(key(row)));
  const bytes=items=>metadata+items.reduce((n,row)=>n+row[0],0);
  return {sha,schema,metadata,blocks:rows.length,cold:bytes(rows),
    reusable:rows.length-missing.length,upgrade:bytes(missing)};
}

const args=process.argv.slice(4);
const stream=args[0]==='--stream';
if(stream) args.shift();
const usage='expected previous and candidate build directories [--stream] [--anchor build [--parent build [--previous-parent build]]]';
assert.ok(process.argv.length>=4 && [0,2,4,6].includes(args.length) &&
  (!args.length || args[0]==='--anchor') && (args.length<4 || args[2]==='--parent') &&
  (args.length<6 || args[4]==='--previous-parent'),usage);
const anchor=args.length?source(args[1]):undefined;
const parent=args.length>=4?source(args[3]):undefined;
const oldReference=args.length===6?anchoredSource(source(args[5]),anchor):anchor;
const reference=parent?anchoredSource(parent,anchor):anchor;
const prior=source(process.argv[2]),next=source(process.argv[3]);
const old=await catalog(prior,oldReference);
const ids=new Set(old.rows.map(key));
const fixed=await catalog(next),anchored=await catalog(next,reference??prior);
assert.equal(fixed.sha,anchored.sha);
const result={previous:measure(old),fixed:measure(fixed,ids),anchored:measure(anchored,ids)};
if (anchor) result.sharedAnchor=JSON.parse(await readFile(join(args[1],'objects.json'))).wasm.sha256;
if (parent) result.parent=JSON.parse(await readFile(join(args[3],'objects.json'))).wasm.sha256;
if (args.length===6) result.previousParent=JSON.parse(await readFile(join(args[5],'objects.json'))).wasm.sha256;
if (stream) {
  const {verifyEngine}=await import('./play_engine.mjs');
  const load=await verifyEngine({sha:fixed.sha,acquire:next},{sha:old.sha,acquire:prior},'balanced',oldReference,reference);
  assert.equal(load.upgrade.old.requested,result.previous.cold);
  assert.equal(load.upgrade.changed.requested,result.anchored.upgrade);
  assert.equal(load.cold.requested,result.anchored.cold);
  assert.equal(load.warm.requested,result.anchored.metadata);
  result.load=load;
}
console.log(JSON.stringify(result,null,2));
