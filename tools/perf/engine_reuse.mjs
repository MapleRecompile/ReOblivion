// Compare encoded chunk identity for private builds, including those outside
// the play server's allowed object list. No listener or guest execution.
import assert from 'node:assert/strict';
import {open,readFile} from 'node:fs/promises';
import {join} from 'node:path';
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

assert.equal(process.argv.length,4,'expected previous and candidate build directories');
const prior=source(process.argv[2]),next=source(process.argv[3]);
const old=await catalog(prior);
const ids=new Set(old.rows.map(key));
const fixed=await catalog(next),anchored=await catalog(next,prior);
assert.equal(fixed.sha,anchored.sha);
console.log(JSON.stringify({previous:measure(old),fixed:measure(fixed,ids),
  anchored:measure(anchored,ids)},null,2));
