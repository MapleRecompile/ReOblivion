import {test} from 'node:test';
import assert from 'node:assert/strict';
import {compareFrames,sceneSequence} from './scene_sequence.mjs';

test('identical RGB and changes to alpha alone do not count as a new scene image',()=>{
  const n=4096,data=new Uint32Array(8*n);
  const rows=Array.from({length:4},()=>({}));
  for (let i=0;i<data.length;i++) data[i]=(i%n)<<8;
  data[4*n]^=0xff000000;
  data[5*n]^=0xff000000;
  data[6*n+1]^=1;
  data[7*n+1]^=1;
  compareFrames(data,rows,n);
  assert.deepEqual(rows.map(row=>row.changed),[null,0,0,1]);
  assert.ok(rows.every(r=>r.checked===n && r.visible===n-1));
  data[3*n]^=1;
  assert.throws(()=>compareFrames(data,rows,n),/mismatch 1/);
  assert.throws(()=>compareFrames(data.subarray(1),rows,n),/length/);
  assert.throws(()=>compareFrames(data.fill(0),rows,n),/blank/);
});

test('deferred readbacks reserve distinct ranges and validate all guest returns before mapping',async t=>{
  for (const [name,value] of Object.entries({GPUBufferUsage:{COPY_DST:1,MAP_READ:2},GPUMapMode:{READ:1}})) {
    if (globalThis[name]) continue;
    globalThis[name]=value;
    t.after(()=>{delete globalThis[name];});
  }
  const n=640*480,offsets=[];
  let maps=0,released=false;
  const data=new Uint32Array(n*4);
  const device={createBuffer({size}) {
    assert.equal(size,data.byteLength);
    return {async mapAsync(){maps++;},getMappedRange:()=>data.buffer,unmap(){},destroy(){released=true;}};
  },createCommandEncoder:()=>({
    copyTextureToBuffer({texture},{offset,bytesPerRow},extent) {
      offsets.push(offset);
      assert.deepEqual([bytesPerRow,...extent],[2560,640,480]);
      data.set(texture,offset/4);
    },finish(){}}),queue:{submit(){}}};
  for (const invalid of [0,1,121,2.5]) assert.throws(()=>sceneSequence(device,invalid),RangeError);
  const seq=sceneSequence(device,2);
  const rgb=Uint32Array.from({length:n},(_,i)=>i);
  const event={handled:true,eax:0,symbol:'@com!IDirect3DDevice9#17.Present',next:0x6d22f1};
  seq.capture([rgb,rgb],{});
  await assert.rejects(seq.finish(),/incomplete/);
  await assert.rejects(async()=>seq.returned({...event,next:0}),/did not return/);
  assert.equal(seq.returned(event),false);
  rgb[100]^=123;
  seq.capture([rgb,rgb],{});
  assert.equal(seq.returned(event),true);
  assert.equal(maps,0);
  assert.throws(()=>seq.capture([rgb,rgb],{}),/unexpected/);
  const {rows}=await seq.finish();
  assert.equal(rows[1].changed,1);
  assert.equal(maps,1);
  assert.deepEqual(offsets,[0,n*4,n*8,n*12]);
  seq.close();
  assert.equal(released,true);

  for (const batch of [0,1.5,25,6]) assert.throws(()=>sceneSequence(device,5,batch),RangeError);
  const longer=sceneSequence(device,5,2);
  for (let i=0;i<5;i++) {
    // Compare the first image of each batch with the last of its predecessor.
    if (i===2 || i===3) rgb[0]^=1;
    longer.capture([rgb,rgb],{});
    assert.throws(()=>longer.capture([rgb,rgb],{}),/unexpected/);
    assert.equal(longer.returned(event),i===4);
    assert.throws(()=>longer.returned(event),/did not return/);
    const pending=longer.flushIfFull();
    if (i===1 || i===3) {
      assert.throws(()=>longer.capture([rgb,rgb],{}),/unexpected/);
      await pending;
    } else assert.equal(pending,undefined);
  }
  const run=await longer.finish();
  assert.deepEqual(run.rows.map(r=>r.changed),[null,0,1,1,0]);
  assert.equal(maps,4);
  longer.close();

  const timed=sceneSequence(device,70,2);
  for (let i=0;i<3;i++) {
    timed.capture([rgb,rgb],{});
    assert.equal(timed.returned(event,i===2),i===2);
    await timed.flushIfFull();
  }
  assert.throws(()=>timed.capture([rgb,rgb],{}),/unexpected/);
  assert.equal((await timed.finish()).rows.length,3);
  timed.close();

  assert.throws(()=>sceneSequence(device,8241,undefined,true),RangeError);
  const measured=sceneSequence(device,8240,undefined,true);
  const baseline=[maps,offsets.length];
  for (let i=0;i<210;i++) {
    if (i===30) rgb[12]^=123;
    measured.capture([rgb,rgb],{presents:i+1},i===209);
    assert.equal(measured.returned(event),i===209);
    assert.equal(measured.flushIfFull(),undefined);
    assert.equal(maps,baseline[0]);
    assert.equal(offsets.length-baseline[1],i===209?4:2);
  }
  const result=await measured.finish();
  assert.equal(result.endpointsOnly,true);
  assert.equal(maps,baseline[0]+1);
  assert.equal(result.rows[0].changed,null);
  assert.equal(result.rows.at(-1).changed,1);
  assert.ok(result.rows.slice(1,-1).every(r=>r.returnPC===event.next && !('checked' in r)));
  measured.close();

  const fade=sceneSequence(device,10,2,true,3);
  const black=new Uint32Array(rgb.length);
  for (let i=1;i<=5;i++) {
    fade.capture(i<3?[black,black]:[rgb,rgb],{frame:i},i===5);
    assert.equal(fade.returned(event),i===5);
  }
  assert.deepEqual((await fade.finish()).rows.filter(r=>r.checked).map(r=>r.frame),[3,5]);
  fade.close();
  assert.throws(()=>sceneSequence(device,10,2,true,10),RangeError);
  const extra=sceneSequence(device,480,2,true);
  const startMaps=maps;
  for (let i=0;i<8;i++) {
    rgb[12]^=123;
    extra.capture([rgb,rgb],{frame:i+1},i===7,i===4);
    assert.equal(extra.returned(event),i===7);
    await extra.flushIfFull();
  }
  const snapshot=await extra.finish();
  assert.equal(snapshot.endpointsOnly,undefined);
  const checkpoints=snapshot.rows;
  assert.equal(maps,startMaps+2);
  assert.deepEqual(checkpoints.filter(r=>r.checked).map(r=>r.frame),[1,5,8]);
  assert.equal(checkpoints.at(-1).changed,1);
  extra.close();

  // Long dialogue captures use the same two readback slots, even with
  // runtime-selected prompts and a much later conditional stop.
  const talk=sceneSequence(device,3040,2,true);
  const frames=[1,72,120,210,1322,1487,1612,1757,1903];
  const before=maps;
  for (let n=1;n<=1903;n++) {
    const capture=frames.includes(n);
    if (capture) rgb[12]^=123;
    talk.capture([rgb,rgb],{frame:n},n===1903,capture && n>1 && n<1903);
    assert.equal(talk.returned(event),n===1903);
    await talk.flushIfFull();
  }
  const checked=(await talk.finish()).rows.filter(r=>r.checked);
  assert.equal(maps-before,5);
  assert.deepEqual(checked.map(row=>row.frame),frames);
  assert.ok(checked.slice(1).every(row=>row.changed===1));
  talk.close();
});

test('read the complete swap and canvas at HD resolutions without comparing padded bytes',async t=>{
  for (const [name,value] of Object.entries({GPUBufferUsage:{COPY_DST:1,MAP_READ:2},GPUMapMode:{READ:1}})) {
    if (globalThis[name]) continue;
    globalThis[name]=value;
    t.after(()=>{delete globalThis[name];});
  }
  const event={handled:true,eax:0,symbol:'@com!IDirect3DDevice9#17.Present',next:0x6d22f1};
  for (const [width,height] of [[800,600],[1280,720],[1920,1080]]) {
    const pitch=Math.ceil(width/64)*64;
    let mapped,submits=0;
    const device={
      createBuffer({size}){
        assert.ok(size<=2*24*640*480*4);
        mapped=new Uint32Array(size/4);
        return {async mapAsync(){},getMappedRange:()=>mapped.buffer,unmap(){},destroy(){}};
      },
      queue:{submit(){submits++;}},
      createCommandEncoder:()=>({
        copyTextureToBuffer({texture},{offset,bytesPerRow},extent) {
          assert.deepEqual(extent,[width,height]);
          assert.equal(bytesPerRow,4*pitch);
          for (let y=0;y<height;y++) {
            const start=offset/4+y*pitch;
            mapped.fill(y+1,start,start+width);
            mapped.fill(texture.pad,start+width,start+pitch);
          }
          mapped[offset/4+(height-1)*pitch+width-1]=submits+1;
        },
        finish(){}
      })
    };
    const seq=sceneSequence(device,2,2,false,1,{width,height});
    const texture={width,height,pad:1};
    assert.throws(()=>seq.capture([texture,{width:640,height:480}],{}),/texture size/);
    for(let i=0;i<2;i++) {
      seq.capture([texture,{...texture,pad:2}],{});
      seq.returned(event);
    }
    const {rows}=await seq.finish();
    assert.equal(rows[1].checked,width*height);
    assert.equal(rows[1].changed,1);
    seq.close();
    sceneSequence(device,24,24,false,1,{width,height}).close();
  }
  for(const width of [0,1.5,1921,Infinity])
    assert.throws(()=>sceneSequence({},2,2,false,1,{width,height:720}),/extent/);
});
