import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sceneStrip} from './scene_strip.mjs';

function fixture(t,throughList=false,throughPass=false,drawCount=0) {
  for (const [name,value] of Object.entries({GPUBufferUsage:{MAP_READ:1,COPY_DST:2},GPUMapMode:{READ:1}})) {
    const old=Object.getOwnPropertyDescriptor(globalThis,name);
    if (!old) {
      globalThis[name]=value;
      t.after(()=>{delete globalThis[name];});
    }
  }
  const clear=0x121b1b,pixels=640*480;
  const image=new Uint32Array(pixels).fill(clear);
  const color={texture:{format:'bgra8unorm'},width:640,height:480,mip:0};
  const offsets=[];
  let destroyed=false,attempts=0;
  const device={
    createBuffer({size}) {
      const data=new ArrayBuffer(size);
      return {data,mapAsync:async()=>{},getMappedRange:()=>data,unmap(){},destroy(){destroyed=true;}};
    },
    createCommandEncoder() {
      let command;
      return {copyTextureToBuffer(src,{buffer,offset,bytesPerRow},extent) {
        const screen=src.texture!==color.texture;
        const expected=screen?[0,1024,256,256]:[0,2560,640,480];
        assert.deepEqual([src.mipLevel,bytesPerRow,...extent],expected);
        const n=extent[0]*extent[1];
        command=()=>{offsets.push(offset);new Uint32Array(buffer.data,offset,n).set(image.subarray(0,n));};
      },finish:()=>command};
    },
    queue:{submit:commands=>commands.forEach(run=>run())}
  };
  const depth={};
  function draw() {
    if (!attempts++) return {pending:'io',ready:Promise.resolve()};
    image[1]^=1;
    return 0;
  }
  const target={drawProgrammable:draw,depthView:()=>depth};
  const scene=sceneStrip(device,target,throughList,throughPass,drawCount);
  t.after(()=>{
    scene.close();
    assert.equal(target.drawProgrammable,draw);
    assert.ok(destroyed);
  });
  const packet={color,strip:true,compare:4,stride:72,indexSize:2,primitives:109,base:0,offset:0,start:0,
    images:[0,1,4].map(index=>({s:{index},image:{layout:{format:22,width:16,height:16}}}))};
  scene.clear(7,clear,1,0,color);
  scene.fixed({color,strip:true,primitives:38});
  image[0]^=1;
  return {target,scene,offsets,packet};
}

test('scene copies surround one real submission across an asynchronous pipeline retry',async t=>{
  const {target,scene,offsets,packet}=fixture(t);
  assert.equal(scene.stepping,false);
  await target.drawProgrammable(packet).ready;
  assert.equal(scene.stepping,true);
  assert.equal(scene.submitted,false);
  assert.equal(target.drawProgrammable(packet),0);
  assert.equal(scene.submitted,true);
  assert.deepEqual(offsets,[0,640*480*4]);
  const event={handled:true,symbol:'@com!IDirect3DDevice9#82.DrawIndexedPrimitive',next:0x6cbf2a,eax:0};
  await assert.rejects(scene.finish({...event,next:0}),/did not return/);
  const result=await scene.finish(event);
  assert.deepEqual([result.prior,result.changed,result.alphaChanges,result.retries],[1,1,0,1]);
  assert.throws(()=>target.drawProgrammable(packet),/unexpected scene draw/);
});

test('scene rejects replaced attachments before copying',t=>{
  const {target,offsets,packet}=fixture(t);
  assert.throws(()=>target.drawProgrammable({...packet,color:{...packet.color,texture:{}}}),/attachments/);
  target.depthView=()=>({});
  assert.throws(()=>target.drawProgrammable(packet),/attachments/);
  assert.deepEqual(offsets,[]);
});

test('scene continues on cache hits and verifies a list after four strips',async t=>{
  const {target,scene,packet,offsets}=fixture(t,true);
  const event={handled:true,symbol:'@com!IDirect3DDevice9#82.DrawIndexedPrimitive',next:0x6cbf2a,eax:0};
  let result;
  for (const primitives of [109,24,670,106,1720]) {
    assert.equal(scene.submitted,false);
    const draw={...packet,primitives,strip:primitives!==1720,
      alphaTest:[24,106].includes(primitives)?{func:5,reference:100}:null};
    if (primitives===109) await target.drawProgrammable(draw).ready;
    assert.equal(target.drawProgrammable(draw),0);
    result=await scene.finish(event);
    if (primitives!==1720) assert.equal(result,null);
  }
  assert.equal(offsets.length,10);
  assert.deepEqual(result.following.map(p=>p.primitives),[24,670,106,1720]);
  assert.equal(result.following.at(-1).strip,false);
});

test('the 38 remaining draws verify each return with just one pair of copies',async t=>{
  const {target,scene,packet,offsets}=fixture(t,true,true);
  const event={handled:true,symbol:'@com!IDirect3DDevice9#82.DrawIndexedPrimitive',next:0x6cbf2a,eax:0};
  const counts=[109,24,670,106,1720,...Array(38).fill(12)];
  let result;
  for (const [i,primitives] of counts.entries()) {
    const draw={...packet,primitives,strip:i!==4 && i!==15,
      alphaTest:i===1 || i===2 || i>39?{func:5,reference:100}:null};
    if (!i) await target.drawProgrammable(draw).ready;
    assert.equal(target.drawProgrammable(draw),0);
    if (i===25) await assert.rejects(scene.finish({...event,eax:1}),/did not return/);
    result=await scene.finish(event);
    if (i!==42) assert.equal(result,null);
  }
  assert.equal(offsets.length,12);
  const {draws,primitives,lists,alphaDraws}=result.tail;
  assert.deepEqual([draws,primitives,lists,alphaDraws],[38,456,1,3]);
});

test('extended capture tracks actual program pairs and performs one extra readback',async t=>{
  const {target,scene,packet,offsets}=fixture(t,true,true,46);
  const event={handled:true,symbol:'@com!IDirect3DDevice9#82.DrawIndexedPrimitive',next:0x6cbf2a,eax:0};
  const vs={words:Uint8Array.of(1)},ps={words:Uint8Array.of(2)},other={words:Uint8Array.of(3)};
  let result;
  for (let i=0;i<46;i++) {
    const draw={...packet,vs,ps:i===44?other:ps,primitives:[109,24,670,106,1720][i]??i,strip:i!==4,
      alphaTest:i===1 || i===2?{func:5,reference:100}:null};
    if (!i) await target.drawProgrammable(draw).ready;
    assert.equal(target.drawProgrammable(draw),0);
    result=await scene.finish(event);
    if (i!==45) assert.equal(result,null);
  }
  assert.equal(offsets.length,14);
  assert.equal(result.tail.draws,38);
  assert.equal(result.extra.changed,1);
  const [a,b]=result.extra.programs;
  assert.equal(a.vs,b.vs);
  assert.notEqual(a.ps,b.ps);
  assert.equal(a.vs.length,64);
  assert.deepEqual([a.draws,a.primitives,b.draws,b.primitives],[2,88,1,44]);
});

for (const count of [530,531]) test('screen passes through draw '+count+' preserve the first readback',async t=>{
  const {target,scene,packet,offsets}=fixture(t,true,true,count);
  const event={handled:true,symbol:'@com!IDirect3DDevice9#82.DrawIndexedPrimitive',next:0x6cbf2a,eax:0};
  const vs={words:Uint8Array.of(1)},ps={words:Uint8Array.of(2),
    result:{reflection:{samplers:packet.images.map(i=>i.s)}}};
  for (let i=0;i<527;i++) {
    const draw={...packet,vs,ps,primitives:[109,24,670,106,1720][i]??i,strip:i!==4,
      alphaTest:i===1 || i===2?{func:5,reference:100}:null};
    if (!i) await target.drawProgrammable(draw).ready;
    assert.equal(target.drawProgrammable(draw),0);
    assert.equal(await scene.finish(event),null);
  }
  const color={...packet.color,width:256,height:256,texture:{format:'bgra8unorm'}};
  const quad={...packet,color,depth:false,write:false,strip:false,stride:20,mask:7,vs,ps,
    viewport:[0,0,256,256,0,1],primitives:2,images:packet.images.slice(0,1)};
  assert.throws(()=>scene.clear(7,0,1,0,color),/screen target/);
  scene.clear(1,0,1,0,color);
  assert.throws(()=>target.drawProgrammable({...quad,depth:true}),/screen quad/);
  let result;
  for (let i=0;i<3;i++) {
    if (i) quad.color={...color,texture:{format:'bgra8unorm'}};
    assert.equal(target.drawProgrammable(quad),0);
    result=await scene.finish(event);
    if (i<2) assert.equal(result,null);
  }
  if (count===531) {
    assert.equal(result,null);
    target.colorTexture=()=>packet.color.texture;
    scene.clear(1,0x121b1b,1,0);
    const back={...quad,color:null,viewport:[0,0,640,480,0,1],images:packet.images.slice(0,2)};
    assert.throws(()=>target.drawProgrammable({...back,depth:true}),/back buffer composite/);
    assert.equal(target.drawProgrammable(back),0);
    result=await scene.finish(event);
    assert.equal(result.back.changed,1);
    assert.equal(result.back.clear,0xff121b1b);
    assert.deepEqual(offsets.splice(-2),[0,640*480*4]);
  }
  assert.equal(result.extra.draws,484);
  assert.deepEqual(result.screen.passes.map(p=>p.changed),[1,1,1]);
  assert.deepEqual(offsets.slice(-6),[0,262144,0,262144,0,262144]);
});
