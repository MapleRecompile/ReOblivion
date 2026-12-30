import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {copyFile,mkdir,mkdtemp,readFile,rm,writeFile} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {test} from 'node:test';
import {fileURLToPath,pathToFileURL} from 'node:url';
import {prepareProgram} from '../../tools/perf/program_fixture.mjs';

const root=fileURLToPath(new URL('../../',import.meta.url));

// Instrument only temporary copies. Count actual resolver entries, including
// successful map hits that never reach the mock WebGPU device.
async function prepare(t,patched,merge) {
  const dir=await mkdtemp(join(tmpdir(),'draw-hot-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const gpu=join(dir,'web/gpu'),file=join(gpu,'programmable.mjs');
  await mkdir(gpu,{recursive:true});
  for (const name of ['programmable.mjs','texture.mjs'])
    await copyFile(join(root,'web/gpu',name),join(gpu,name));
  if (patched) execFileSync('git',['apply',join(root,'tools/perf/draw_hot.patch')],{cwd:dir});
  let code=await readFile(file,'utf8');
  for (const [marker,key] of [['function view(texture,mip,single) {','views'],
      ['function sample({u,v,mip,min,mag}) {','samples']]) {
    assert.equal(code.split(marker).length,2);
    code=code.replace(marker,marker+' probe.'+key+'++;');
  }
  // Count both membership tests and value reads in the per-texture mip maps.
  code=code.replaceAll('cache=new Map(); views.set(', 'cache=new ViewMap(); views.set(');
  code=code.replace('export function programRenderer(','function createRenderer(');
  await writeFile(file,code+`
    export const probe={views:0,samples:0,lookups:0};
    class ViewMap extends Map {
      has(key) { probe.lookups++; return super.has(key); }
      get(key) { probe.lookups++; return super.get(key); }
    }
    export function programRenderer(device,opts) {
      return probe.renderer=createRenderer(device,{...opts,mergePasses:${merge}});
    }`);
  const {probe}=await import(pathToFileURL(file));
  const events=[];
  let failSampler=false;
  const run=await prepareProgram(dir,[2,2],[],10,{inspect({device,pass}) {
    const bind=device.createBindGroup,set=pass.setBindGroup;
    device.createBindGroup=desc=>{
      events.push(['group',structuredClone(desc.entries.slice(2))]);
      return bind(desc);
    };
    pass.setBindGroup=(i,g,offsets)=>{
      events.push(['bind',g.id,...offsets]);
      set(i,g,offsets);
    };
    device.createSampler=options=>{
      if (failSampler) { failSampler=false; throw Error('sampler failed'); }
      return {options};
    };
    device.createTexture=({size})=>({destroy(){},createView:options=>({size,options})});
    device.queue.writeTexture=({texture},bytes)=>events.push(['black',...bytes]);
    const submit=device.queue.submit;
    device.queue.submit=commands=>{events.push(['submit']);submit(commands);};
  }});
  run.begin();
  run.select(0);
  return {probe,run,events,fail(){failSampler=true;}};
}

async function replay(t,patched,merge) {
  const {probe,run,events,fail}=await prepare(t,patched,merge);
  const {packet,draw,flush}=run;
  const texture=id=>({createView:options=>({id,options})});
  const [first,second]=packet.images;
  first.image.texture=texture('a');
  second.image.texture=texture('b');
  draw();
  for (let i=0;i<8;i++) {
    run.select(i%2);
    // Fresh wrapper, same underlying resource and filtering.
    first.image={...first.image};
    packet.constants.ps.F[0]=i;
    draw();
  }
  // Both branches now reuse repeated 2D views. Only the trial also
  // bypasses sampler resolution and caches cube views.
  const samples=patched?2:18;
  assert.equal(probe.views,2);
  assert.equal(probe.samples,samples);
  assert.equal(probe.lookups,2);
  first.image.lod++;
  draw();
  assert.equal(probe.samples,samples+(patched?0:2));
  first.min=1;
  draw();
  assert.equal(probe.views,3);
  for (const change of [{mag:1},{mip:1},{mip:0},{u:'clamp-to-edge'},{v:'mirror-repeat'},{u:'other'}]) {
    Object.assign(first,change);
    draw();
  }
  // A failed resolver must leave the previous key and value paired.
  first.u='retry';
  fail();
  assert.throws(draw,/sampler failed/);
  draw();
  let broken=true;
  first.image.texture={createView(options) {
    if (broken) throw Error('texture failed');
    return {id:'retry',options};
  }};
  assert.throws(draw,/texture failed/);
  broken=false;
  draw();
  first.image=null;
  draw();
  first.s={...first.s,type:'cube'};
  draw();
  first.image={layout:{cube:true},texture:texture('cube'),lod:1};
  const beforeCube=probe.lookups;
  draw();
  draw();
  assert.equal(probe.lookups-beforeCube,patched?1:2);
  first.image.layout.cube=false;
  assert.throws(draw,/invalid bound cube/);
  first.image.layout.cube=true;
  draw();
  const prior=probe.lookups;
  probe.renderer.endPass();
  draw();
  // Only a submission drops both slot views. Merged passes reuse 2D
  // bindings, and the trial also reuses the validated cube binding.
  assert.equal(probe.lookups-prior,merge?(patched?0:1):2);
  flush();
  const submitted=probe.lookups;
  draw();
  assert.equal(probe.lookups-submitted,2);
  flush();

  // Resource registration is independent of the view and the bind group.
  const shared={},a={createView:()=>shared},b={createView:()=>shared};
  second.image.texture=a;
  draw();
  second.image.texture=b;
  draw();
  const n=run.result().calls.submit;
  flush({});
  assert.equal(run.result().calls.submit,n);
  flush(b);
  assert.equal(run.result().calls.submit,n+1);
  draw();
  flush(a);
  assert.equal(run.result().calls.submit,n+1);
  flush(b);
  assert.equal(run.result().calls.submit,n+2);
  const result=run.result();
  run.close();
  return {events,result};
}

for (const merge of [false,true]) test('draw slot lookups preserve bindings and flushes, merge='+merge,async t=>{
  if (!globalThis.GPUTextureUsage) {
    globalThis.GPUTextureUsage={COPY_DST:2,TEXTURE_BINDING:4};
    t.after(()=>{ delete globalThis.GPUTextureUsage; });
  }
  const before=await replay(t,false,merge);
  assert.deepEqual(await replay(t,true,merge),before);
});
