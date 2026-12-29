// node --test tests/perf/inline_math_kernel.mjs
// Compile only the small helper, with no game image or browser required.
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {mkdtempSync,readFileSync,rmSync,writeFileSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import test from 'node:test';
import {mathImports} from '../../web/host/d3dx_math.mjs';

function compile() {
  const clang=execFileSync('emcc',['-print-prog-name=clang'],{encoding:'utf8'}).trim();
  const root=mkdtempSync(join(tmpdir(),'inline-math-'));
  try {
    const c=join(root,'probe.c'),out=join(root,'probe.wasm');
    const read=name=>readFileSync(new URL('../../tools/perf/'+name,import.meta.url),'utf8');
    writeFileSync(c,read('scalar_sidecar.c').split('static U loop(')[0]+read('inline_math.inc')+
      '\nEXPOSE(probe) U probe(U op,U out,U a,U b) { return inlineMath(op,out,a,b); }\n');
    const flags=['--target=wasm32','-O3','-nostdlib',c];
    const asm=execFileSync(clang,[...flags,'-S','-o','-'],{encoding:'utf8'});
    assert.doesNotMatch(asm,/__stack_pointer/);
    execFileSync(clang,[...flags,'-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all','-o',out]);
    const mod=new WebAssembly.Module(readFileSync(out));
    assert.deepEqual(WebAssembly.Module.imports(mod),[{module:'env',name:'memory',kind:'memory'}]);
    return mod;
  } finally {
    rmSync(root,{recursive:true,force:true});
  }
}

test('inline math matches D3DX imports byte for byte or declines without stores',t=>{
  const memory=new WebAssembly.Memory({initial:3}),guest=37,bytes=131072;
  const all=Buffer.from(memory.buffer);
  all.fill(0xa5);
  const w=new WebAssembly.Instance(compile(),{env:{memory}}).exports;
  w.setup(guest,bytes);
  assert.ok(all.every(x=>x===0xa5));
  const actual=all.subarray(guest,guest+bytes),expected=Buffer.alloc(bytes,0xa5);
  const m=new DataView(memory.buffer,guest,bytes);
  const call=mathImports(new DataView(expected.buffer,expected.byteOffset,bytes));
  const names=[null,'MatrixMultiply','Vec4Transform','MatrixTranspose',
    'Vec3TransformNormal','Vec3TransformCoord','Vec3Normalize'];
  let seed=39293,hits=0,checks=0;
  function next() {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    return seed;
  }
  const lo=65536,a=lo+64,b=a+96,out=b+96;
  const part=actual.subarray(lo,out+128),ref=expected.subarray(lo,out+128);
  function compare(op,d,x,y,required,full=false) {
    if (full) expected.set(actual);
    else ref.set(part);
    const ok=w.probe(op,d,x,y);
    if (required!==undefined) assert.equal(ok,required);
    if (ok) assert.equal(call('D3DX'+names[op],[d,x,y]),d);
    assert.equal(full?expected.compare(actual):ref.compare(part),0,[op,d,x,y,ok,checks].join(','));
    checks++;
    hits+=ok;
  }
  for(let op=1;op<=6;op++) {
    const n=op===1 || op===3?64:op===2?16:12;
    for(let i=0;i<3200;i++) {
      for(let j=0;j<part.length;j+=4) part.writeUInt32LE(next(),j);
      const x=a+(i&7),y=i%4===0?x+(i%127)-63:b+((i>>3)&7);
      const d=i%3===0?out+(i&7):(i%3===1?x:b)+(i%127)-63;
      compare(op,d,x,y,op===3?1:undefined);
    }
    part.fill(0);
    for (let j=0;j<4;j++) m.setFloat32(b+j*20,1,true);
    m.setFloat32(a,-0,true);
    m.setFloat32(a+8,-0,true);
    compare(op,bytes-n,a,b,1,true);
    compare(op,a,a,b,1);
    for (const bits of [0x7f800000,0xff800000,0x7f800001,0xffc01234]) {
      m.setUint32(a+n-4,bits,true);
      compare(op,a+1,a,b,op===3?1:0);
    }
  }
  part.fill(0);
  compare(5,b,a,b,0); // h = 0, output overlaps input matrix.
  for (const op of [0,7,0xffffffff]) compare(op,out,a,b,0);
  // Left-to-right evaluation must cancel the first two terms before adding 1.
  for (let j=0;j<4;j++) m.setFloat32(a+4*j,1,true);
  [2**90,-(2**90),1,0].forEach((v,i)=>m.setFloat32(b+16*i,v,true));
  compare(2,out,a,b,1);
  assert.equal(m.getFloat32(out,true),1);
  assert.ok(hits>checks*0.8);
  assert.ok(all.subarray(0,guest+lo).every(x=>x===0xa5));
  assert.ok(all.subarray(guest+bytes).every(x=>x===0xa5));
  t.diagnostic(JSON.stringify({checks,hits}));
});
