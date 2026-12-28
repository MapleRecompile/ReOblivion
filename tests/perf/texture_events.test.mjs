import {test} from 'node:test';
import assert from 'node:assert/strict';
import {registerHooks} from 'node:module';
import {readFileSync} from 'node:fs';
import {instrument,textureEvents,summarize} from '../../tools/perf/texture_events.mjs';
import {textureLayout,region} from '../../web/gpu/texture.mjs';

const wasm='test',walk={wasm,sample:{frames:Array.from({length:44},()=>({elapsedUs:20000}))}};
function capture() {
  let t=0;
  const calls={},textures={uploads:0,uploadedBytes:0};
  const probe={...textureEvents(()=>++t),wasm,stats:()=>({calls,textures})};
  return {probe,calls,textures,finish() {
    for (let i=1;i<44;i++) probe.mark(i);
    return probe.mark(44);
  }};
}

test('real upload preparation separates BC pass-through, padded luminance and opaque alpha fill',t=>{
  const {probe,textures,finish}=capture();
  const old=globalThis.GPUTextureUsage;
  globalThis.GPUTextureUsage={COPY_DST:2,COPY_SRC:1,TEXTURE_BINDING:4};
  t.after(()=>{if (old) globalThis.GPUTextureUsage=old; else delete globalThis.GPUTextureUsage;});
  function upload(w,h,id) {
    const layout=textureLayout(w,h,1,id,true),r=region(layout,layout.levels[0]);
    const data=new Uint8Array(r.length).fill(7);
    probe.upload(layout,{upload(i,rect,src) {
      assert.equal(src,data);
      textures.uploads++;
      textures.uploadedBytes+=rect.rowBytes*rect.rows;
    }},0,r,data);
    assert.ok(data.every(b=>b===7));
  }
  upload(4,4,0x35545844);
  probe.mark(NaN);
  probe.mark(0);
  upload(1,2,50);
  upload(1,2,81);
  upload(1,2,22);
  upload(4,4,0x31545844);
  const events=finish(),summary=summarize(events,walk);
  assert.equal(summary.throughWalkStart.detail.directUpload.byFormat.BC3.bytes,16);
  assert.equal(summary.walk.uploads,4);
  assert.equal(summary.walk.uploadedBytes,22);
  assert.equal(summary.walk.conversionCalls,3);
  assert.equal(summary.walk.conversionMs,3);
  assert.equal(summary.afterFirst.conversionMs,0);
  assert.equal(summary.activeIntervals[0].index,1);
  events.events.pop();
  assert.throws(()=>summarize(events,walk),/uploads/);
});

test('D3DX instrument counts a real BC3 encode, decode, native copy and incomplete DDS chain once',async t=>{
  const {probe,calls,finish}=capture();
  globalThis.textureProbe=probe;
  const url=new URL('../../web/host/d3dx.mjs?probe',import.meta.url);
  const hooks=registerHooks({load(path,context,next) {
    const data=next(path,context);
    if (path!==url.href) return data;
    return {...data,source:instrument(Buffer.from(data.source).toString(),'d3dx')};
  }});
  t.after(()=>{hooks.deregister();delete globalThis.textureProbe;});
  const {d3dx}=await import(url);
  const guest=new Uint8Array(0x20000);
  const bc3=0x35545844,packed=new Uint8Array(16),pixels=new Uint8Array(64).fill(255);
  const level={w:4,h:4,pitch:16};
  const api=d3dx(guest,{
    copySurface(dst,src,convert) {
      return convert(src===21?pixels:packed,src,level,dst===21?pixels:packed,dst,level);
    },
    loadTexture(device,[w,h,count,,format],frame,initialize) {
      const layout=textureLayout(w,h,count,format,true);
      initialize(new Uint8Array(layout.bytes),layout);
      return 0;
    }
  },true);
  probe.mark(0);
  const name='D3DXLoadSurfaceFromSurface';
  assert.equal(api.call(name,[bc3,0,0,21,0,0,0xffffffff,0]),true);
  pixels.fill(0);
  assert.equal(api.call(name,[21,0,0,bc3,0,0,0xffffffff,0]),true);
  assert.ok(pixels.every(b=>b===255));
  calls['d3dx9_27.dll!'+name]=2;
  const src=0x10000,v=new DataView(guest.buffer,src);
  for (const [p,x] of [[0,0x20534444],[4,124],[12,4],[16,4],[76,32],[80,4],[84,bc3],[108,0x1000]])
    v.setUint32(p,x,true);
  for (const n of [1,3]) {
    v.setUint32(28,n,true);
    assert.equal(api.call('D3DXCreateTextureFromFileInMemory',[1,src,128+n*16,src+512]),0);
  }
  const {walk:section}=summarize(finish(),walk);
  assert.equal(section.conversionCalls,4);
  assert.equal(section.detail.encodeBC3.byFormat.A8R8G8B8.bytes,64);
  assert.equal(section.detail.decodeSurface.byFormat.BC3.bytes,16);
  assert.equal(section.detail.copyBC.byFormat.BC3.bytes,48);
  assert.equal(section.detail.expandBC.byFormat.BC3.bytes,16);
  assert.equal(section.detail.completeMips.byFormat.A8R8G8B8.bytes,20);
});

test('fail on changed instrumentation sites, incomplete capture or different build',()=>{
  for (const [key,path] of Object.entries({walk:'tools/perf/walk_blocks.mjs',trace:'tools/trace.mjs',
    d3dx:'web/host/d3dx.mjs',texture:'web/host/d3d_texture.mjs'})) {
    const source=readFileSync(new URL('../../'+path,import.meta.url),'utf8');
    assert.notEqual(instrument(source,key),source);
    assert.throws(()=>instrument(source+source,key),/unexpected/);
  }
  const {probe,finish}=capture();
  assert.throws(()=>probe.mark(1),/non-consecutive/);
  probe.mark(0);
  const result=finish();
  assert.throws(()=>summarize(result,{...walk,wasm:'other'}),/mismatched/);
  result.checks[1].surfaceCalls=1;
  assert.throws(()=>summarize(result,walk),/surfaceCalls/);
});
