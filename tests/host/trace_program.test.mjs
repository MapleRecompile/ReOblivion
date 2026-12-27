import test from 'node:test';
import assert from 'node:assert/strict';
import {tracePrograms} from '../../tools/trace_program.mjs';

test('trace shader artifacts follow prepared object identity and input conversion',()=>{
  let hashes=0,calls=0;
  const variants=tracePrograms(()=>++hashes);
  const shader=()=>({words:new Uint32Array([1,2]),result:{reflection:{uniformBytes:16}}});
  const vs=shader(),ps=shader();
  const translator={specializeShader(result,options) {
    calls++;
    return {ok:true,reflection:{uniformBytes:16,alphaTestOffset:0},options};
  }};
  const packed=i=>[{attributes:[{format:'unorm8x4',shaderLocation:i}]}];
  const pixel=variants.pixel(translator,ps,true);
  const vertex=variants.vertex(translator,vs,packed(0));
  for (let i=0;i<1000;i++) {
    assert.equal(variants.digest(vs.words),1);
    assert.equal(variants.pixel(translator,ps,false),ps);
    assert.equal(variants.pixel(translator,ps,true),pixel);
    assert.equal(variants.vertex(translator,vs,[]),vs.result);
    assert.equal(variants.vertex(translator,vs,packed(0)),vertex);
  }
  assert.equal(hashes,1);
  assert.equal(calls,2);
  assert.equal(variants.digest(ps.words),2);
  assert.notEqual(variants.vertex(translator,vs,packed(1)),vertex);
  assert.notEqual(variants.vertex(translator,shader(),packed(0)),vertex);
  assert.notEqual(variants.pixel(translator,shader(),true),pixel);
  assert.deepEqual(variants.stats,{hashes:2,alphaVariants:2,vertexVariants:3});
});

test('a failed specialization leaves no cached result',()=>{
  const cache=tracePrograms(()=>0);
  const bad={specializeShader:()=>({ok:false,error:'failed'})};
  const ps={result:{}};
  for (let i=0;i<2;i++) assert.throws(()=>cache.pixel(bad,ps,true),/failed/);
  assert.equal(cache.stats.alphaVariants,0);
});
