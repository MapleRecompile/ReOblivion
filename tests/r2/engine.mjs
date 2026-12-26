import { test } from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { createSession } from '../../web/r2/transport.mjs';
import { compileEngine } from '../../web/r2/engine.mjs';

const digest=b=>createHash('sha256').update(b).digest('hex');
function setup({corrupt=false,badWhole=false,gap=false}={}) {
  const payload=Uint8Array.of(0,97,115,109,1,0,0,0);
  const hash=digest(payload);
  const whole=badWhole ? '0'.repeat(64) : hash;
  const data=JSON.stringify({schema:1,bytes:8,sha256:whole,blockBytes:262144,
    objects:[[hash,gap?9:8,[[8,0,hash,hash]]]]});
  const release={catalog:digest(data),catalogBytes:data.length,wasmBytes:8,wasmSha256:whole};
  const session=createSession({fetchImpl:async(url,{headers})=>{
    if(url.endsWith('.json')) return new Response(data);
    assert.equal(headers.Range,'bytes=0-7');
    if (corrupt) payload[0]=1;
    return new Response(payload,{status:206,headers:{'Content-Range':'bytes 0-7/8'}});
  }});
  return compileEngine({session,base:'https://example.invalid',release,createHash:()=>createHash('sha256')});
}

test('stream a valid Wasm module only after all checks',async()=>{
  assert.ok(await setup() instanceof WebAssembly.Module);
  await assert.rejects(setup({corrupt:true}),/digest/);
  await assert.rejects(setup({badWhole:true}),/whole module/);
  await assert.rejects(setup({gap:true}),/gap/);
});
