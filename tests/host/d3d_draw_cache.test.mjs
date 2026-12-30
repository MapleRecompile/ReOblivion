import test from 'node:test';
import assert from 'node:assert/strict';
import {mkdtempSync,rmSync,copyFileSync,mkdirSync,readFileSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {pathToFileURL} from 'node:url';
import {execFileSync} from 'node:child_process';

async function trial() {
  const dir=mkdtempSync(join(tmpdir(),'draw-validate-'));
  try {
    const host=join(dir,'web','host');
    mkdirSync(host,{recursive:true});
    for (const file of ['d3d_draw.mjs','d3d_state.mjs'])
      copyFileSync(new URL('../../web/host/'+file,import.meta.url),join(host,file));
    execFileSync('git',['apply','-'],{cwd:dir,
      input:readFileSync(new URL('../../tools/perf/draw_validation.patch',import.meta.url))});
    return await Promise.all(['d3d_draw.mjs','d3d_state.mjs'].map(file=>import(pathToFileURL(join(host,file)))));
  } finally {
    rmSync(dir,{recursive:true,force:true});
  }
}
const [{indexedDraw,cacheDrawState,drawCacheStats,completedDraws},{deviceState,defaults}]=await trial();

const invalid=0x8876086c;
function fixture() {
  const state=deviceState({},640,480),packets=[];
  const target={drawProgrammable(packet){packets.push(packet);return 0;}};
  const buffer={gpu:{},size:2048,ensure:()=>0,format:101};
  const stream={buffer,offset:0,stride:20},buffers={binding:()=>stream};
  const samplers=[{index:0,type:'2d'}];
  const program={elements:[[0]],ps:{result:{reflection:{samplers}}}};
  const textures={sample:()=>null,bound:()=>false};
  const draw=(depth=true,color=null)=>indexedDraw(target,buffers,textures,state,0,depth,color,
    [4,0,0,4,0,2],program);
  const fixed=()=>indexedDraw(target,buffers,textures,state,0x102,true,null,[4,0,0,4,0,2]);
  const set=(key,value)=>assert.equal(state.call('SetRenderState',key,value),0);
  return {state,packets,buffer,textures,draw,fixed,set};
}

test('draw cache defaults off and counts only eligible draws while enabled',t=>{
  t.after(()=>cacheDrawState(false));
  const {state,draw,set,packets,buffer}=fixture();
  const before=drawCacheStats();
  assert.throws(()=>cacheDrawState(1),TypeError);
  assert.equal(draw(),0);
  assert.equal(draw(),0);
  assert.deepEqual(drawCacheStats(),before);
  cacheDrawState(true);
  const check=(hits,misses)=>assert.deepEqual(drawCacheStats(),
    {hits:before.hits+hits,misses:before.misses+misses});
  buffer.lock={};
  assert.equal(draw(),invalid);
  check(0,0);
  buffer.lock=null;
  assert.equal(draw(),0);
  check(0,1);
  set(22,3); // Same value.
  assert.equal(state.call('SetRenderState',0,1),invalid);
  assert.equal(state.call('SetSamplerState',0,1,3),0);
  state.resetViewport(320,240);
  assert.equal(draw(),0);
  check(1,1);
  assert.equal(packets.at(-1).images[0].u,'clamp-to-edge');
  assert.deepEqual(packets.at(-1).viewport,[0,0,320,240,0,1]);
  set(22,2);
  assert.equal(draw(),0);
  check(1,2);
  assert.equal(packets.at(-1).cull,2);
  cacheDrawState(false);
  set(22,1);
  assert.equal(draw(),0);
  check(1,2);
  cacheDrawState(true);
  assert.equal(draw(),0);
  assert.equal(packets.at(-1).cull,1);
  check(1,3);
  cacheDrawState(false);
  assert.equal(draw(),0);
  cacheDrawState(true);
  assert.equal(draw(),0);
  check(2,3);
});

test('fixed-function validation and state writes during uploads do not reuse stale state',t=>{
  t.after(()=>cacheDrawState(false));
  cacheDrawState(true);
  const {draw,fixed,set,buffer}=fixture();
  set(52,1);
  assert.equal(draw(),0);
  const before=drawCacheStats();
  assert.match(fixed().pending,/indexed draw: render state$/);
  assert.deepEqual(drawCacheStats(),before);
  // The upload runs after render validation, so a successful draw must
  // not republish the old validation result when it returns.
  buffer.ensure=()=>{set(8,0);return 0;};
  assert.equal(draw(),0);
  buffer.ensure=()=>0;
  assert.match(draw().pending,/programmable render state/);
  assert.deepEqual(drawCacheStats(),{hits:before.hits+1,misses:before.misses+1});
});

test('cached blend, alpha and stencil are independent for every packet and device',t=>{
  t.after(()=>cacheDrawState(false));
  cacheDrawState(true);
  const a=fixture(),b=fixture();
  for(const d of [a,b]) {
    for(const [key,value] of [[27,1],[19,5],[20,6],[15,1],[25,4],[52,1],[57,511]])
      d.set(key,value);
    d.set(24,d===a?259:260);
  }
  assert.equal(a.draw(),0);
  const original=structuredClone(a.packets[0]);
  assert.equal(a.draw(),0);
  assert.equal(b.draw(),0);
  assert.equal(b.packets[0].alphaTest.reference,4);
  const changed=a.packets[1];
  changed.alphaTest.reference=77;
  changed.stencil.reference=88;
  changed.blend.dst=99;
  assert.deepEqual(a.packets[0],original);
  assert.equal(a.draw(),0);
  assert.deepEqual(a.packets[2],original);
  // A retained view can change after another successful draw, with no setter.
  const before=drawCacheStats();
  const words=a.state.drawState().renderWords;
  assert.equal(a.draw(),0);
  words[24]=761;
  words[57]=0x105;
  words[19]=8;
  assert.equal(a.draw(),0);
  const packet=a.packets.at(-1);
  assert.equal(packet.alphaTest.reference,249);
  assert.equal(packet.stencil.reference,5);
  assert.equal(packet.blend.src,8);
  words[56]=0;
  assert.match(a.draw().pending,/stencil/);
  words[56]=2;
  assert.equal(a.draw(),0);
  assert.equal(a.packets.at(-1).stencil.compare,2);
  assert.deepEqual(drawCacheStats(),{hits:before.hits,misses:before.misses+4});
  assert.equal(b.draw(),0);
  assert.deepEqual(b.packets[1],b.packets[0]);
  assert.deepEqual(a.packets[0],original);
});

test('attachments, texture feedback and upload retries are checked on warm draws',t=>{
  t.after(()=>cacheDrawState(false));
  cacheDrawState(true);
  const {draw,set,packets,textures,buffer}=fixture();
  const color={texture:{},opaque:false},image={layout:{format:21},texture:{}};
  textures.sample=()=>image;
  assert.equal(draw(true,color),0);
  assert.equal(packets.at(-1).mask,15);
  const before=drawCacheStats(),submitted=completedDraws();
  color.opaque=true;
  assert.equal(draw(true,color),0);
  assert.equal(packets.at(-1).mask,7);
  image.texture=color.texture;
  assert.match(draw(true,color).pending,/feedback/);
  image.texture={};
  buffer.ensure=()=>({pending:'io'});
  assert.deepEqual(draw(true,color),{pending:'io'});
  buffer.ensure=()=>0;
  assert.equal(draw(true,color),0);
  assert.equal(packets.length,3);
  assert.equal(completedDraws()-submitted,2);
  assert.deepEqual(drawCacheStats(),{hits:before.hits+4,misses:before.misses});
  for(let i=0;i<2;i++) assert.match(draw(false,color).pending,/attachments/);
  assert.deepEqual(drawCacheStats(),{hits:before.hits+4,misses:before.misses+2});
  assert.equal(draw(false,{...color,format:114}),0);
  assert.equal(packets.at(-1).depth,false);
  assert.match(draw(false,color).pending,/attachments/);
  set(7,0);
  assert.equal(draw(false,color),0);
  assert.equal(packets.at(-1).depth,false);
  set(52,1);
  assert.match(draw(false,color).pending,/stencil/);
  assert.equal(draw(true,color),0);
  assert.equal(packets.at(-1).depth,true);
  assert.equal(packets.at(-1).compare,8);
  assert.equal(packets.at(-1).write,false);
  assert.match(draw(false,color).pending,/stencil/);
});

test('render validation, rejection order and recovery match uncached draws',t=>{
  t.after(()=>cacheDrawState(false));
  function replay(enabled) {
    cacheDrawState(enabled);
    const {set,draw,packets}=fixture(),results=[];
    const render=defaults().render;
    function twice() {results.push(draw(),draw());}
    for(const [key,value] of [[27,1],[15,1],[25,3],[52,1]]) set(key,value);
    render.set(25,3);
    twice();
    for(const [key,value] of [[7,2],[8,2],[9,1],[14,0],[19,0],[20,11],[171,2],[22,2],
      [23,9],[24,511],[25,9],[28,1],[53,0],[54,9],[55,9],[56,0],[57,0x345],
      [58,0x102],[59,0x180],[152,1],[168,5],[175,1],[185,1],[194,1],[195,1],[206,1]]) {
      set(key,value);
      twice();
      set(key,render.get(key));
      twice();
    }
    for(const key of [19,25,56]) set(key,0);
    for(const key of [19,25,56]) {
      twice();
      set(key,render.get(key));
    }
    twice();
    return {results,packets};
  }
  assert.deepEqual(replay(true),replay(false));
});
