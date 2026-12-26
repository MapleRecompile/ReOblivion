import {test} from 'node:test';
import assert from 'node:assert/strict';
import {shaderSpan} from '../../web/host/d3d_shader.mjs';

const end=0xffff, vs=0xfffe0101, ps=0xffff0201;
test('measures a bare pointer through the first END outside instructions and comments',()=>{
  const stream=Uint32Array.of(ps,0x2fffe,end,end,0x5000051,0xa00f0000,end,2,3,4,
    0x5000030,0xf0000000,1,2,3,end,0x200002f,0xe0000000,end,0x2000001,0x800f0000,0x90e40000,end,vs,end);
  assert.deepEqual(shaderSpan(stream,'ps'),{stage:'ps',count:stream.length-2});
  assert.equal(shaderSpan(stream,'vs'),undefined);
  assert.deepEqual(shaderSpan(Uint32Array.of(vs,1,0x800f0000,0x90e40000,end)),{stage:'vs',count:5});
  for (let i=0;i<stream.length-2;i++) assert.equal(shaderSpan(stream.subarray(0,i)),undefined);
});
test('bounds apply to the view and also to streams without a terminator',()=>{
  const words=new Uint32Array(65537);
  words[0]=ps; words[65536]=end;
  assert.equal(shaderSpan(words),undefined);
  words[65535]=end;
  assert.equal(shaderSpan(words).count,65536);
  for (const tokens of [[0,end],[0xfffe0400,end],[vs,0x8000ffff],[ps,0x100ffff],
      [ps,0x7ffffffe,end],[ps,0xf000001,end],[vs,81,0,end]])
    assert.equal(shaderSpan(Uint32Array.from(tokens)),undefined);
});

import {shaderCompiler} from '../../web/gpu/shaders.mjs';

const pipeline={
  hashTokens:()=>({low:1,high:2}), // forced collision
  compileShader:words=>({ok:true,wgsl:'module '+words[0]})
};
test('memoizes identical bytecode only, coalesces retries and snapshots source',async()=>{
  const source=Uint32Array.of(10);
  const compiled=[];
  const compiler=shaderCompiler(pipeline,{
    pushErrorScope(){},
    popErrorScope:async()=>null,
    createShaderModule({code}) {
      compiled.push(code);
      return {getCompilationInfo:async()=>({messages:[]})};
    }
  });
  const {ready}=compiler.prepare(source);
  assert.equal(compiler.prepare(source).ready,ready);
  await ready;
  const shader=compiler.prepare(source);
  assert.equal(shader,compiler.prepare(source.slice()));
  source[0]=20;
  await compiler.prepare(source).ready;
  assert.notEqual(compiler.prepare(source),shader);
  assert.equal(shader.words[0],10);
  assert.deepEqual(compiled,['module 10','module 20']);
  assert.deepEqual(compiler.stats(),{translations:2,modules:2,hits:1,cached:1});
});
test('failed WGSL validation is never returned as a successful module',async()=>{
  for (const failure of ['exception','scope','compile']) {
    let popped=0;
    const compiler=shaderCompiler(pipeline,{
      pushErrorScope(){},
      popErrorScope:async()=>{popped++;return failure==='scope'?{message:failure}:null;},
      createShaderModule(){
        if (failure==='exception') throw Error(failure);
        return {getCompilationInfo:async()=>({messages:[{type:'error',message:'compile'}]})};
      }
    });
    const source=Uint32Array.of(1);
    await compiler.prepare(source).ready;
    assert.match(compiler.prepare(source).pending,new RegExp(failure));
    assert.equal(popped,1);
    assert.equal(compiler.stats().modules,0);
  }
});
test('bounded translation cache drops old entries while live results remain usable',()=>{
  const compiler=shaderCompiler({...pipeline,hashTokens:a=>({low:a[0],high:0})},undefined,2);
  const load=n=>compiler.prepare(Uint32Array.of(n));
  const old=load(1);
  load(2); load(3);
  assert.notEqual(load(1),old);
  assert.equal(old.result.wgsl,'module 1');
  assert.equal(compiler.stats().cached,2);
});
