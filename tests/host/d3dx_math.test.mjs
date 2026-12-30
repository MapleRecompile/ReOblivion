import {test} from 'node:test';
import assert from 'node:assert/strict';
import {d3dx} from '../../web/host/d3dx.mjs';

const out=0x10005;
function fixture() {
  const mem=new Uint8Array(0x11000).fill(0xcc);
  const v=new DataView(mem.buffer);
  const read=(p,n)=>Array.from({length:n},(_,i)=>v.getFloat32(p+4*i,true));
  const write=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
  const api=d3dx(mem);
  function call(name,args,frame) {
    assert.equal(api.words(name),args.length);
    return api.call(name,args,1,frame);
  }
  return {mem,call,read,write};
}
function close(actual,expected) {
  assert.equal(actual.length,expected.length);
  actual.forEach((x,i)=>assert.ok(Math.abs(x-expected[i])<2e-6,`index ${i}: ${x} vs ${expected[i]}`));
}
const rotation='D3DXMatrixRotationYawPitchRoll';
const bits=x=>new Uint32Array(Float32Array.of(x).buffer)[0];
test('D3DX angles rotate each basis vector in roll, pitch, yaw order',()=>{
  const {mem,call,read}=fixture();
  const q=Math.PI/2;
  for (const angles of [[0,0,0],[q,0,0],[0,q,0],[0,0,q],[0.38,-0.13,2.1]]) {
    const [yaw,pitch,roll]=angles.map(Math.fround);
    assert.equal(call(rotation,[out,...angles.map(bits)]),out);
    function turn(a,b,t) {
      return [a*Math.cos(t)-b*Math.sin(t),a*Math.sin(t)+b*Math.cos(t)];
    }
    for (let i=0;i<3;i++) {
      let [x,y,z]=[+(i===0),+(i===1),+(i===2)];
      [x,y]=turn(x,y,roll);
      [y,z]=turn(y,z,pitch);
      [z,x]=turn(z,x,yaw);
      close(read(out+16*i,4),[x,y,z,0]);
    }
    close(read(out+48,4),[0,0,0,1]);
    assert.equal(mem[out-1],0xcc);
    assert.equal(mem[out+64],0xcc);
  }
});
test('D3DX rejects null, truncated and return-frame outputs without writes',()=>{
  const {mem,call}=fixture();
  for (const ptr of [0,65535,out,mem.length-63])
    assert.equal(call(rotation,[ptr,0,0,0],{start:out+63,end:out+83}),0);
  assert.ok(mem.every(x=>x===0xcc));
});

test('transpose snapshots overlapping data without quieting NaNs',()=>{
  const {mem,call}=fixture();
  const v=new DataView(mem.buffer);
  const words=Array.from({length:16},(_,i)=>0x7f800001+i);
  for (const offset of [0,4,-4,64]) {
    words.forEach((x,i)=>v.setUint32(out+4*i,x,true));
    assert.equal(call('D3DXMatrixTranspose',[out+offset,out]),out+offset);
    words.forEach((x,i)=>assert.equal(v.getUint32(out+offset+16*(i%4)+4*(i>>2),true),x));
  }
  const original=mem.slice();
  assert.equal(call('D3DXMatrixTranspose',[out,mem.length-63]),0);
  assert.deepEqual(mem,original);
});

const transform='D3DXVec3TransformNormal',normalize='D3DXVec3Normalize';
test('direction transform ignores translation, supports aliasing and leaves length intact until normalized',()=>{
  const {mem,call,write,read}=fixture();
  const m=out+75;
  for (const target of [out,out+4,m+4,mem.length-12]) {
    write(out,[2,-1,3]);
    write(m,[1,2,3,9, 4,5,6,9, 7,8,9,9, 900,800,700,1]);
    assert.equal(call(transform,[target,out,m]),target);
    assert.deepEqual(read(target,3),[19,23,27]);
    assert.equal(call(normalize,[target,target]),target);
    close(read(target,3),[19,23,27].map(x=>x/Math.sqrt(1619)));
  }
  write(out,[0,0,0]);
  assert.equal(call(normalize,[out,out]),out);
  assert.deepEqual(read(out,3),[0,0,0]);
});

test('direction helpers reject truncated buffers and protected outputs before writing',()=>{
  const {mem,call}=fixture();
  for (const [name,rest] of [[transform,[out+60]],[normalize,[]]]) {
    for (const args of [[0,out],[mem.length-11,out],[out,0],[out,mem.length-11]])
      assert.equal(call(name,[...args,...rest]),0);
    assert.equal(call(name,[out,out+60,...rest],{start:out+11,end:out+16}),0);
  }
  assert.equal(call(transform,[out,out,mem.length-63]),0);
  assert.ok(mem.every(x=>x===0xcc));
});

test('coordinate transform includes translation and divides by the fourth component',()=>{
  const {mem,call,write,read}=fixture();
  const name='D3DXVec3TransformCoord',m=out+60;
  for (const target of [out,m+48,mem.length-12]) {
    write(out,[2,-1,3]);
    write(m,[1,2,3,1, 4,5,6,2, 7,8,9,3, 1,7,13,1]);
    assert.equal(call(name,[target,out,m]),target);
    assert.deepEqual(read(target,3),[2,3,4]);
  }
  const before=mem.slice();
  assert.equal(call(name,[out,out,mem.length-63]),0);
  assert.equal(call(name,[out,out,m],{start:out+8,end:out+16}),0);
  assert.deepEqual(mem,before);
});

const multiply='D3DXMatrixMultiply',inverse='D3DXMatrixInverse';
test('row-major multiplication preserves order with either operand overlapping the output',()=>{
  const {call,read,write,mem}=fixture();
  const b=out+80;
  for (const target of [out,out+4,b,b-4]) {
    write(out,[1,0,0,0, 0,1,0,0, 0,0,1,0, 2,3,4,1]);
    write(b,[0,2,0,0, -3,0,0,0, 0,0,4,0, 1,1,1,1]);
    assert.equal(call(multiply,[target,out,b]),target);
    close(read(target,16),[0,2,0,0, -3,0,0,0, 0,0,4,0, -8,5,17,1]);
  }
  const before=mem.slice();
  assert.equal(call(multiply,[out,0,b]),0);
  assert.equal(call(multiply,[out,b,mem.length-63]),0);
  assert.deepEqual(mem,before);
});

test('inverse pivots rows and preserves all outputs on singular or invalid inputs',()=>{
  const {call,read,write,mem}=fixture();
  const a=out+80,det=out+160;
  const m=[0,2,0,0, 3,0,0,0, 0,0,4,1, 0,0,6,2];
  write(a,m);
  assert.equal(call(inverse,[a,det,a]),a);
  close(read(det,1),[-12]);
  close(read(a,16),[0,1/3,0,0, 1/2,0,0,0, 0,0,1,-.5, 0,0,-3,2]);
  assert.equal(call(inverse,[out,0,a]),out);
  close(read(out,16),m);
  write(a,m.slice(0,4).concat(m.slice(0,4),m.slice(8)));
  const before=mem.slice();
  assert.equal(call(inverse,[out,det,a]),0);
  assert.equal(call(inverse,[out,det,out],{start:det+2,end:det+8}),0);
  assert.equal(call(inverse,[out,out+60,out]),0);
  assert.equal(call(inverse,[out,det,mem.length-63]),0);
  assert.deepEqual(mem,before);
});

test('homogeneous transform preserves W, aliases and unaligned rows',()=>{
  const {mem,call,read,write}=fixture(),name='D3DXVec4Transform';
  const m=out+35,p=mem.length-16;
  for (const dest of [out,p,m+4]) {
    write(m,[2,0,1,4, 0,3,0,-1, -2,1,1,2, 5,-2,1,1]);
    write(p,[3,2,-1,2]);
    const before=mem.slice();
    assert.equal(call(name,[dest,p,m]),dest);
    assert.deepEqual(read(dest,4),[18,1,4,10]);
    assert.deepEqual(mem.slice(0,dest),before.slice(0,dest));
    assert.deepEqual(mem.slice(dest+16),before.slice(dest+16));
  }
  const before=mem.slice();
  for (const args of [[p+1,out,m],[out,p+1,m],[out,m,p],[0,p,m],[out,0,m],[out,p,0]])
    assert.equal(call(name,args),0);
  assert.equal(call(name,[out,p,m],{start:out+15,end:out+30}),0);
  assert.deepEqual(mem,before);
});

test('matrix products survive every byte overlap of both unaligned source ranges',()=>{
  const {mem,call,read,write}=fixture(),a=out+96;
  for (const [name,rows] of [[multiply,4],['D3DXVec4Transform',1]]) {
    for (const b of [a-33,a,a+17,a+64]) {
      write(a,Array.from({length:16},(_,i)=>Math.cos(i+0.25)));
      write(b,Array.from({length:16},(_,i)=>Math.sin(i+0.25)));
      // Snapshot both operands before writing, including their overlapping bytes.
      const original=mem.slice(),left=read(a,4*rows),right=read(b,16);
      const product=new Float32Array(4*rows);
      for (let i=0;i<rows;i++) for (let j=0;j<4;j++) {
        let value=left[4*i]*right[j];
        for (let k=1;k<4;k++) value+=left[4*i+k]*right[4*k+j];
        product[4*i+j]=value;
      }
      const expected=original.slice();
      const view=new DataView(expected.buffer);
      for (let target=Math.min(a,b)-16*rows+1;target<Math.max(a+16*rows,b+64);target++) {
        mem.set(original);
        expected.set(original);
        product.forEach((v,i)=>view.setFloat32(target+4*i,v,true));
        assert.equal(call(name,[target,a,b]),target);
        assert.deepEqual(mem,expected);
      }
    }
  }
});

test('D3DXPlaneNormalize scales all four coefficients by the normal length',()=>{
  const {call,read,write}=fixture(),name='D3DXPlaneNormalize';
  write(out,[3,0,4,-10]);
  assert.equal(call(name,[out,out]),out);
  close(read(out,4),[0.6,0,0.8,-2]);
  write(out,[0,0,0,12]);
  assert.equal(call(name,[out+4,out]),out+4);
  close(read(out+4,4),[0,0,0,0]);
  assert.equal(call(name,[out,0x10ff1]),0);
  assert.equal(call(name,[out,out],{start:out+12,end:out+16}),0);
});

test('D3DXPlaneTransform applies the supplied inverse transpose to all four coefficients',()=>{
  const {call,read,write}=fixture(),name='D3DXPlaneTransform',matrix=out+32;
  write(out,[1,2,3,-4]);
  write(matrix,[1,0,0,-5, 0,1,0,-6, 0,0,1,-7, 0,0,0,1]);
  assert.equal(call(name,[out,out,matrix]),out);
  assert.deepEqual(read(out,4),[1,2,3,-42]);
  assert.equal(call(name,[out,out,0x10fc1]),0);
});
