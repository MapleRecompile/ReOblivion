import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestHeaps} from '../../web/host/heap.mjs';
import {guestCom} from '../../web/host/com.mjs';
import {d3dx} from '../../web/host/d3dx.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';

function setup(profile) {
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const heap=guestHeaps(guest,{startVA:0x13000,endVA:0x20000});
  const api=guestCom(guest,layout), d3d=direct3D(api,profile,new Map([[0x65000000,{}]]),heap.reserve);
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider,d3d.provider]);
  api.bind(table);
  assert.equal(d3d.provider.call('Direct3DCreate9',[31]),0);
  const ptr=d3d.provider.call('Direct3DCreate9',[32]);
  const call=(ptr,index,args,thread=1,frame)=>{
    const row=table.find(x=>x.stubVA===api.get(api.get(ptr)+index*4));
    assert.equal(row.stackWords,args.length+1);
    return api.provider.call(row.name,[ptr,...args],thread,frame);
  };
  return {guest,api,heap,graphics:d3d,stats:d3d.textureStats,invoke:(index,...args)=>call(ptr,index,args),ptr,call,attach:d3d.attach};
}

test('D3D9 adapter enumeration bounds, mode layout, failure and final release',()=>{
  const {guest,api,invoke}=setup();
  const p=0x11001;
  guest.fill(0xcc,p-1,p+1101);
  assert.equal(invoke(4),1);
  assert.equal(invoke(5,1,0,p),0x8876086c);
  assert.equal(guest[p],0xcc);
  assert.equal(invoke(5,0,0,p),0);
  assert.equal(guest[p-1],0xcc);
  assert.equal(guest[p+1100],0xcc);
  assert.equal(invoke(6,0,22),3);
  assert.equal(invoke(6,0,0xffff),0);
  const mode=()=>[0,4,8,12].map(i=>api.get(p+i));
  assert.equal(invoke(7,0,22,0,p),0);
  assert.deepEqual(mode(),[640,480,60,22]);
  assert.equal(invoke(7,0,22,1,p),0);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(7,0,22,3,p),0x8876086c);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(8,0,p),0);
  assert.deepEqual(mode(),[1024,768,60,22]);
  assert.equal(invoke(2).eax,0);
  assert.equal(api.stats().length,0);
});

test('player exposes the extended shader profile and filterable FP16 render textures',()=>{
  const {guest,api,invoke}=setup({enhancedShaders:true});
  const ptr=0x12000;
  assert.equal(invoke(5,0,0,ptr),0);
  assert.equal(new TextDecoder().decode(guest.slice(ptr,ptr+2)),'nv');
  assert.equal(invoke(14,0,1,ptr),0);
  assert.equal(api.get(ptr+272),32);
  assert.equal(api.get(ptr+280),512);
  for (const usage of [0,1,0x20000,0x80000,0xa0001])
    assert.equal(invoke(10,0,1,22,usage,3,113),0);
  assert.equal(invoke(12,0,1,22,113,75),0);
  for (const [usage,type] of [[2,3],[1,1],[1,5],[0x200000,3]])
    assert.equal(invoke(10,0,1,22,usage,type,113),0x8876086a);
  assert.equal(setup().invoke(10,0,1,22,0x80000,3,113),0x8876086a);
});

test('adapter flags follow the tested format subset and failed checks preserve outputs',()=>{
  const {guest,api,invoke}=setup({bc:true,limits:{maxTextureDimension2D:2048,maxVertexBuffers:4}});
  const p=0x12000;
  guest.fill(0xad,p-1,p+305);
  assert.equal(invoke(14,0,2,p),0x8876086a);
  assert.equal(api.get(p),0xadadadad);
  assert.equal(invoke(14,0,1,p),0);
  assert.equal(api.get(p+88),2048);
  assert.equal(api.get(p+188),4);
  assert.equal(api.get(p+196),0xfffe0200);
  assert.equal(api.get(p+204),0xffff0200);
  assert.equal(guest[p-1],0xad);
  assert.equal(guest[p+304],0xad);
  assert.equal(invoke(9,0,1,22,21,1),0);
  for (const format of [0x31545844,0x33545844,0x35545844]) {
    assert.equal(invoke(10,0,1,22,0,3,format),0);
    assert.equal(setup().invoke(10,0,1,22,0,3,format),0x8876086a);
  }
  assert.equal(invoke(10,0,1,22,0,3,50),0);
  assert.equal(invoke(10,0,1,22,1,3,50),0x8876086a);
  for (const format of [81,114,116]) {
    assert.equal(invoke(10,0,1,22,0,3,format),0);
    assert.equal(invoke(10,0,1,22,1,3,format),format===81?0x8876086a:0);
    assert.equal(invoke(10,0,1,22,1,5,format),0x8876086a);
  }
  assert.equal(invoke(10,0,1,22,2,1,75),0);
  assert.equal(invoke(12,0,1,22,21,80),0);
  assert.equal(invoke(12,0,1,22,21,77),0x8876086a);
  api.put(p,42);
  for (const samples of [1,2,8,16]) assert.equal(invoke(11,0,1,21,1,samples,p),0x8876086a);
  assert.equal(invoke(11,0,1,80,0,4,p),0x8876086a);
  assert.equal(api.get(p),42);
  for (const format of [21,22,75]) {
    api.put(p,42);
    assert.equal(invoke(11,0,1,format,0,4,p),0);
    assert.equal(api.get(p),1);
  }
  assert.equal(invoke(11,0,1,21,1,0,p),0);
  assert.equal(api.get(p),1);
});

const hwnd=0x65000000, p=0x11000,out=0x12000,invalid=0x8876086c;
function fixture(profile) {
  const root=setup(profile), {api,invoke,call,ptr}=root;
  const {get,put}=api, events=[];
  const init=(w=640,h=480)=>[w,h,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+i*4,v));
  init();
  const target={resize:(w,h)=>events.push([w,h]) && 0,
    clear:(...args)=>events.push(args) && 0,present:()=>events.push('present') && 0,
    lost:()=>false,close:()=>events.push('close')};
  const args=[0,1,hwnd,0x54,p,out];
  const create=()=>invoke(16,...args);
  const dev=(slot,...argv)=>call(get(out),slot,argv);
  return {...root,events,target,init,get,put,dev,create,args};
}

test('CreateDevice waits for an attached display, checks frame aliasing and publishes only after resize',()=>{
  const {attach,ptr,call,args,put,get,create,target,dev}=fixture();
  put(out,0x12345);
  assert.equal(create().pending,'D3D9 device creation');
  attach(target);
  assert.equal(call(ptr,16,args,1,{start:out,end:out+4}),invalid);
  assert.equal(call(ptr,16,[...args.slice(0,-1),p+4]),invalid);
  assert.equal(call(ptr,16,[0,1,0,0x54,p,out]),invalid);
  put(p+16,2);
  assert.equal(create(),invalid);
  put(p+16,0);
  const resize=target.resize;
  target.resize=()=>({pending:'io',ready:Promise.resolve()});
  assert.equal(create().pending,'io');
  assert.equal(get(out),0x12345);
  target.resize=resize;
  assert.equal(create(),0);
  assert.equal(dev(9,out+4),0);
  assert.deepEqual([4,8,12,16].map(n=>get(out+n)),[0,1,hwnd,0x54]);
  assert.equal(dev(6,out+4),0);
  assert.equal(get(out+4),ptr);
  assert.equal(call(ptr,2,[]).eax,2);
  assert.equal(dev(118,0,0).pending,'unimplemented COM method');
});

test('4x device reports matching implicit surfaces and resets to one sample',()=>{
  const {attach,target,create,dev,init,call,get,put,events}=fixture();
  target.resize=(...args)=>events.push(args) && 0;
  attach(target);
  put(p+16,4);
  put(p+20,1);
  assert.equal(create(),invalid);
  put(p+20,0);
  assert.equal(create(),0);
  for (const [slot,args] of [[18,[0,0,0]],[40,[]]]) {
    assert.equal(dev(slot,...args,out+4),0);
    const surface=get(out+4);
    assert.equal(call(surface,12,[out+8]),0);
    assert.deepEqual([get(out+24),get(out+28)],[4,0]);
    assert.equal(call(surface,2,[]).eax,0);
  }
  init();
  assert.equal(dev(16,p),0);
  assert.deepEqual(events,[[640,480,4],[640,480,1]]);
});

test('implicit swap chain holds device and factory until the final release',()=>{
  const {attach,target,create,invoke,dev,call,get,api,events}=fixture();
  attach(target);
  assert.equal(create(),0);
  assert.equal(invoke(2).eax,1);
  assert.equal(dev(15),1);
  assert.equal(dev(14,1,out+4),invalid);
  assert.equal(dev(14,0,out+4),0);
  assert.equal(dev(14,0,out+8),0);
  const swap=get(out+4);
  assert.equal(swap,get(out+8));
  assert.equal(dev(16,p),invalid);
  assert.equal(dev(2).eax,1);
  assert.equal(call(swap,9,[out+12]),0);
  assert.equal(get(out+12),640);
  assert.equal(call(swap,3,[0,0,0,0,0]),0);
  assert.equal(call(swap,2,[]).eax,1);
  assert.equal(call(swap,2,[]).eax,0);
  assert.deepEqual(events,[[640,480],'present','close']);
  assert.deepEqual(api.stats(),[]);
});

test('scene order, depth bits, loss and same-thread Reset preserve the active mode on failure',()=>{
  const {attach,target,create,dev,init,call,get,events}=fixture();
  attach(target);
  assert.equal(create(),0);
  assert.equal(dev(42),invalid);
  assert.equal(dev(41),0);
  assert.equal(dev(41),invalid);
  assert.equal(dev(43,0,0,2,0,0x7fc00000,0),invalid);
  assert.equal(dev(43,0,0,7,0xaa345678,0x3f000000,9),0);
  assert.equal(dev(17,0,0,0,0),invalid);
  assert.equal(dev(16,p),invalid);
  assert.equal(dev(42),0);
  assert.equal(dev(17,0,0,0,0),0);
  init(800,600);
  assert.equal(call(get(out),16,[p],2),invalid);
  assert.equal(dev(8,0,out+4),0);
  assert.equal(get(out+4),640);
  assert.equal(dev(16,p),0);
  assert.deepEqual([0,4,8,12].map(n=>get(p+n)),[0,0,22,0]);
  assert.equal(dev(8,0,out+4),0);
  assert.deepEqual([4,8,12,16].map(n=>get(out+n)),[800,600,60,22]);
  target.lost=()=>true;
  assert.equal(dev(3),0x88760868);
  assert.equal(dev(17,0,0,0,0),0x88760868);
  assert.deepEqual(events,[[640,480],[7,0xaa345678,0.5,9],'present',[800,600]]);
});

test('device and chain share the color surface, and depth and color both block Reset until released',()=>{
  const {attach,target,create,dev,call,get,init}=fixture();
  attach(target);
  assert.equal(create(),0);
  assert.equal(dev(38,0,out+4),0);
  const color=get(out+4);
  assert.equal(dev(18,0,0,0,out+4),0);
  assert.equal(get(out+4),color);
  assert.equal(dev(14,0,out+4),0);
  const chain=get(out+4);
  assert.equal(call(chain,5,[0,0,out+4]),0);
  assert.equal(get(out+4),color);
  assert.equal(call(chain,2,[]).eax,0);
  assert.equal(dev(40,out+4),0);
  const depth=get(out+4);
  const desc=surface=>{
    assert.equal(call(surface,12,[out+4]),0);
    return Array.from({length:8},(_,i)=>get(out+4+4*i));
  };
  assert.deepEqual(desc(color),[22,1,1,0,0,0,640,480]);
  assert.deepEqual(desc(depth),[75,1,2,0,0,0,640,480]);
  init(800,600);
  for (const refs of [2,1,0]) {
    assert.equal(dev(16,p),invalid);
    assert.equal(call(color,2,[]).eax,refs);
  }
  assert.equal(dev(16,p),invalid);
  assert.equal(call(depth,2,[]).eax,0);
  assert.equal(dev(16,p),0);
  assert.equal(dev(38,0,out+4),0);
  assert.deepEqual(desc(get(out+4)),[22,1,1,0,0,0,800,600]);
});

function textureFixture(profile) {
  const f=fixture(profile),uploads=[];
  let destroyed=0;
  f.target.createTexture=layout=>({
    upload:(i,rect,bytes)=>uploads.push({i,rect,bytes:bytes.slice()}),
    destroy:()=>destroyed++
  });
  f.attach(f.target);
  assert.equal(f.create(),0);
  const texture=(w=5,h=3,levels=0,fmt=28,pool=1)=>f.dev(23,w,h,levels,0,fmt,pool,out+4,0);
  return {...f,texture,uploads,destroyed:()=>destroyed};
}

test('frequent device updates preserve lost-device precedence and state validation',()=>{
  const {dev,target,get,put,call,graphics}=textureFixture();
  const src=p+65,dst=out+25,lost=0x88760868;
  for (const setter of [94,109]) {
    put(src,0x7f800000+setter);
    assert.equal(dev(setter,0,src,1),0);
    assert.equal(call(get(out),setter,[0,src,1],1,{start:src+15,end:src+16}),invalid);
  }
  target.lost=()=>true;
  put(src,1);
  for (const setter of [94,109]) {
    assert.equal(dev(setter,0,src,1),lost);
    assert.equal(dev(setter,0,0,0),lost);
  }
  assert.equal(dev(65,16,42),lost);
  assert.equal(dev(69,0,5,2),0);
  assert.equal(dev(69,16,5,2),invalid);
  assert.equal(dev(57,22,1),0);
  assert.equal(dev(57,0,1),invalid);
  assert.equal(dev(67,7,2,3),0);
  assert.equal(dev(67,8,2,3),invalid);
  assert.equal(graphics.stateStats().writes,3);
  const snapshot=graphics.drawSnapshot();
  assert.equal(snapshot.render.get(22),1);
  assert.equal(snapshot.stage.get(7*64+2),3);
  target.lost=()=>false;
  assert.equal(dev(65,16,42),invalid);
  for (const setter of [94,109]) {
    assert.equal(dev(setter+1,0,dst,1),0);
    assert.equal(get(dst),0x7f800000+setter);
  }
});

test('HDR and water map locks retain D3D byte pitches while float targets stay GPU-only',()=>{
  const {texture,dev,call,guest,get,uploads,target}=textureFixture();
  for (const [format,height,pitch] of [[81,1,256],[113,16,1024],[116,16,2048],[114,16,512]]) {
    assert.equal(texture(128,height,1,format),0);
    const tex=get(out+4);
    assert.equal(call(tex,19,[0,p,0,0]),0);
    assert.equal(get(p),pitch);
    guest.fill(42,get(p+4),get(p+4)+height*pitch);
    assert.equal(call(tex,20,[0]),0);
    assert.equal(uploads.at(-1).bytes.length,height*pitch);
    assert.equal(uploads.at(-1).bytes.at(-1),42);
    assert.equal(call(tex,2,[]).eax,0);
  }
  target.createRenderTexture=layout=>({texture:layout,destroy(){}});
  for (const format of [113,114,116]) {
    assert.equal(dev(23,128,128,1,1,format,0,out+4,0),0);
    const tex=get(out+4);
    assert.equal(call(tex,19,[0,p,0,0]),invalid);
    assert.equal(call(tex,17,[0,p]),0);
    assert.equal(get(p),format);
    assert.equal(call(tex,2,[]).eax,0);
  }
});

test('large managed chains leave room for the water FFT and stage only locked blocks',()=>{
  // This fixture has 52 KiB of guest heap. Neither full mip chain fits.
  const {texture,call,guest,get,put,uploads,heap,dev,stats,graphics}=textureFixture({bc:true});
  const bc3=0x35545844;
  const surfaces=[];
  for (let i=0;i<2;i++) {
    assert.equal(texture(256,256,2,bc3),0);
    const tex=get(out+4);
    assert.equal(call(tex,18,[0,p]),0);
    surfaces.push([tex,get(p)]);
  }
  const [[tex,surface],[other,dst]]=surfaces;
  assert.equal(heap.stats().used,0);
  assert.equal(stats().cpuBytes,2*(65536+16384));
  assert.equal(texture(128,1,1,81),0);
  const l16=get(out+4);
  assert.equal(texture(128,16,1,116),0);
  const water=get(out+4);
  assert.equal(call(water,19,[0,p,0,0]),0);
  assert.equal(get(p),2048);
  assert.equal(call(water,20,[0]),0);
  const used=heap.stats().used;
  const rect=p+32;
  [4,4,8,12].forEach((n,i)=>put(rect+4*i,n));
  assert.equal(call(surface,13,[p,rect,0]),0);
  assert.equal(get(p),1024);
  const at=get(p+4);
  assert.equal(heap.stats().used,used+1040);
  guest.fill(23,at,at+1040);
  assert.equal(call(tex,19,[0,p,0,0]),invalid);
  assert.equal(call(tex,20,[0]),0);
  assert.equal(heap.stats().used,used);
  assert.equal(graphics.copySurface(dst,surface),0);
  const bytes=uploads.at(-1).bytes;
  assert.equal(bytes[1040],23);
  assert.equal(bytes[1056],0);
  assert.equal(bytes[2064],23);
  assert.equal(call(other,19,[0,p,rect,0x10]),0);
  assert.equal(guest[get(p+4)],23);
  guest[get(p+4)]=99;
  assert.equal(call(dst,14,[]),0);
  assert.equal(dev(5),0);
  assert.equal(call(other,9,[]),0);
  assert.deepEqual(uploads.at(-2).bytes,bytes);
  put(p,0xfeed);
  assert.equal(call(tex,19,[0,p,0,0]),0x8876017c);
  assert.equal(get(p),0xfeed);
  assert.equal(call(tex,19,[1,p,0,0]),0);
  assert.equal(heap.stats().used,used+16384);
  for (const [t,s] of surfaces) {
    assert.equal(call(s,2,[]).eax,0);
    assert.equal(call(t,2,[]).eax,0);
  }
  assert.equal(heap.stats().used,used);
  for (const t of [water,l16]) assert.equal(call(t,2,[]).eax,0);
  assert.equal(heap.stats().used,0);
  assert.equal(stats().cpuBytes,0);
});

test('staged RGBA mips keep independent writes across a failed upload and a dirty update',()=>{
  const {texture,call,guest,get,uploads,heap,target}=textureFixture();
  const create=target.createTexture;
  let fail=true;
  target.createTexture=layout=>{
    const gpu=create(layout);
    return {...gpu,upload(...args){
      if (fail) throw Error('retry');
      gpu.upload(...args);
    }};
  };
  assert.equal(texture(128,128,3,21),0);
  const t=get(out+4);
  assert.equal(call(t,19,[1,p,0,0x8000]),0);
  guest[get(p+4)]=11;
  assert.equal(call(t,19,[2,p,0,0]),0);
  guest[get(p+4)]=22;
  assert.throws(()=>call(t,20,[2]),/retry/);
  assert.equal(heap.stats().used,20480);
  fail=false;
  assert.equal(call(t,20,[2]),0);
  assert.equal(call(t,20,[1]),0);
  assert.equal(heap.stats().used,0);
  assert.equal(uploads.length,1);
  assert.equal(uploads[0].bytes[0],22);
  assert.equal(call(t,19,[1,p,0,0x10]),0);
  assert.equal(guest[get(p+4)],11);
  assert.equal(call(t,20,[1]),0);
  assert.equal(call(t,2,[]).eax,0);
});

test('managed mip surfaces alias the texture lock, respect pitch and release their parent',()=>{
  const {texture,call,guest,put,get,uploads,stats,heap,destroyed}=textureFixture();
  assert.equal(texture(),0);
  const tex=get(out+4);
  assert.equal(call(tex,17,[1,p]),0);
  assert.deepEqual([0,4,8,12,16,20,24,28].map(n=>get(p+n)),[28,1,0,1,0,0,2,1]);
  assert.equal(call(tex,13,[]),3);
  assert.equal(call(tex,18,[0,p]),0);
  const s=get(p);
  assert.equal(call(tex,18,[0,p]),0);
  assert.equal(get(p),s);
  assert.equal(call(s,2,[]).eax,1);
  const rect=p+32;
  [1,1,4,3].forEach((n,i)=>put(rect+i*4,n));
  assert.equal(call(s,13,[p,rect,0]),0);
  assert.equal(get(p),8);
  const pixels=get(p+4);
  assert.equal(call(tex,19,[0,p,0,0]),invalid);
  assert.equal(get(p+4),pixels);
  guest.fill(9,pixels,pixels+11);
  assert.equal(call(tex,20,[0]),0);
  guest.fill(3,pixels,pixels+11);
  assert.equal(uploads[0].bytes[0],9);
  assert.equal(uploads[0].rect.pitch,8);
  assert.equal(call(s,14,[]),invalid);
  assert.equal(call(tex,19,[0,p,0,0x10]),0);
  assert.equal(get(p+4)+9,pixels);
  assert.equal(call(s,14,[]),0);
  assert.deepEqual(stats(),{created:1,live:1,cpuBytes:32,uploads:1,uploadedBytes:6,targets:0,targetBytes:0});
  assert.equal(call(tex,2,[]).eax,1);
  assert.equal(call(s,2,[]).eax,0);
  assert.equal(destroyed(),1);
  assert.equal(heap.stats().used,0);
});

test('all texture and surface locks must clear before eviction or dirty updates',()=>{
  const {texture,call,get,dev,destroyed}=textureFixture();
  assert.equal(texture(8,8,0,21),0);
  const tex=get(out+4);
  assert.equal(call(tex,18,[3,p]),0);
  const surface=get(p);
  assert.equal(call(surface,13,[p,0,0x10]),0);
  assert.equal(call(tex,19,[1,p,0,0x8000]),0);
  assert.equal(call(tex,19,[3,p,0,0]),invalid);
  assert.equal(call(tex,20,[1]),0);
  assert.equal(call(tex,20,[1]),invalid);
  assert.equal(call(tex,21,[0]),invalid);
  assert.equal(dev(5),0);
  assert.equal(destroyed(),0);
  assert.equal(call(tex,20,[3]),0);
  assert.equal(call(surface,14,[]),invalid);
  assert.equal(call(tex,21,[0]),0);
  assert.equal(dev(5),0);
  assert.equal(destroyed(),1);
});

test('an upload calling back through a surface cannot retire the same lock twice',()=>{
  const {texture,call,get,target,dev}=textureFixture();
  let surface,uploads=0,destroyed=0;
  target.createTexture=()=>({destroy(){destroyed++;},upload(){
    if (++uploads===1) assert.equal(call(surface,14,[]),0);
  }});
  assert.equal(texture(4,4,1,21),0);
  const tex=get(out+4);
  assert.equal(call(tex,18,[0,p]),0);
  surface=get(p);
  assert.equal(call(tex,19,[0,p,0,0]),0);
  assert.equal(call(tex,20,[0]),0);
  assert.equal(uploads,2);
  assert.equal(dev(5),0);
  assert.equal(destroyed,1);
});

test('managed eviction, dirty rectangles and reset preserve texels and defer re-upload',()=>{
  const {texture,call,guest,get,uploads,dev,destroyed}=textureFixture();
  assert.equal(texture(2,1,1,22),0);
  const tex=get(out+4);
  const lock=p+64;
  assert.equal(call(tex,19,[0,lock,0,0x8000]),0);
  guest.fill(77,get(lock+4),get(lock+4)+8);
  assert.equal(dev(5),0);
  assert.equal(destroyed(),0);
  assert.equal(call(tex,20,[0]),0);
  assert.equal(uploads.length,0);
  assert.equal(call(tex,21,[0]),0);
  assert.equal(uploads.length,1);
  assert.equal(dev(16,p),0);
  assert.equal(destroyed(),1);
  assert.equal(call(tex,9,[]),0);
  assert.equal(uploads.length,2);
  assert.ok(uploads[1].bytes.every(n=>n===77));
  assert.equal(call(tex,2,[]).eax,0);
  assert.equal(destroyed(),2);
});

test('invalid dimensions, pool, lock bounds and heap exhaustion leave output intact',()=>{
  const {texture,call,dev,get,put,uploads,heap}=textureFixture();
  put(out+4,0x1234);
  assert.equal(texture(0),invalid);
  assert.equal(texture(1,1,2),invalid);
  assert.equal(texture(256,256,1,22),0x8876017c);
  assert.ok(dev(23,4,4,1,1,21,0,out+4,0).pending);
  assert.equal(get(out+4),0x1234);
  assert.equal(heap.stats().used,0);
  assert.equal(texture(4,4,1,21,2),0);
  const tex=get(out+4);
  const rect=p+40;
  [0,1,5,4].forEach((n,i)=>put(rect+i*4,n));
  put(p,0x1234);
  assert.equal(call(tex,19,[0,p,rect,0]),invalid);
  assert.equal(call(tex,19,[0,p,0,0x2000]),invalid);
  assert.equal(get(p),0x1234);
  assert.equal(call(tex,19,[0,p,0,0]),0);
  assert.equal(call(tex,20,[0]),0);
  assert.equal(uploads.length,0);
  assert.equal(call(tex,2,[]).eax,0);
  assert.equal(heap.stats().used,0);
});

test('pure device exposes viewport, rejects out-of-bounds state and resets dimensions',()=>{
  const {attach,target,create,dev,put,get,init}=fixture();
  attach(target);
  assert.equal(create(),0);
  const v=p+64;
  const read=()=>{
    assert.equal(dev(48,v),0);
    return Array.from({length:6},(_,i)=>get(v+4*i));
  };
  assert.deepEqual(read(),[0,0,640,480,0,0x3f800000]);
  put(v+8,641);
  assert.equal(dev(47,v),invalid);
  put(v+8,320);
  assert.equal(dev(47,v),0);
  assert.ok(dev(43,0,0,1,0,0,0).pending);
  assert.equal(read()[2],320);
  assert.equal(dev(45,2,v),invalid);
  init(800,600);
  assert.equal(dev(16,p),0);
  assert.deepEqual(read(),[0,0,800,600,0,0x3f800000]);
});

for (const bc of [true,false]) test('managed D3DX chain and eviction, BC1 enabled = '+bc,()=>{
  const {guest,graphics,uploads,put,get,call,stats,dev}=textureFixture({bc});
  const ptr=0x10500;
  for (const [offset,value] of [[0,0x20534444],[4,124],[8,0x21007],[12,4],[16,4],[28,3],
                                [76,32],[80,4],[84,0x31545844],[108,0x401008]]) put(ptr+offset,value);
  for (const off of [128,136,144]) {
    put(ptr+off,0x001ff800); // red and blue
    put(ptr+off+4,0xe4e4e4e4);
  }
  put(ptr+144,0xffff0000);
  put(ptr+148,3); // transparent pixel at mip 2
  const load=device=>d3dx(guest,graphics,bc).call('D3DXCreateTextureFromFileInMemory',[device,ptr,152,out+4]);
  assert.equal(load(0),invalid);
  assert.equal(stats().created,0);
  assert.equal(load(get(out)),0);
  const tex=get(out+4);
  assert.equal(call(tex,13,[]),3);
  assert.equal(uploads.length,3);
  if (bc) assert.deepEqual(uploads[2].bytes,guest.slice(ptr+144,ptr+152));
  else {
    assert.deepEqual([...uploads[0].bytes.slice(0,16)],[0,0,255,255,255,0,0,255,85,0,170,255,170,0,85,255]);
    assert.deepEqual([...uploads[2].bytes],[0,0,0,0]);
  }
  guest.fill(0,ptr,ptr+152);
  assert.equal(dev(5),0);
  assert.equal(call(tex,9,[]),0);
  assert.deepEqual(uploads.slice(3),uploads.slice(0,3));
  assert.equal(call(tex,2,[]).eax,0);
  assert.equal(stats().cpuBytes,0);
});

for (const bc of [true,false]) for (const format of [0x33545844,0x35545844]) {
  test('explicit and interpolated alpha, format '+format.toString(16)+' native '+bc,()=>{
    const {guest,graphics,uploads,put,get,call,stats}=textureFixture({bc});
    const src=0x10500,explicit=format===0x33545844;
    for (const [p,v] of [[0,0x20534444],[4,124],[8,0x21007],[12,4],[16,4],[28,3],
                          [76,32],[80,4],[84,format],[108,0x401008]]) put(src+p,v);
    for (let i=0;i<3;i++) {
      const pos=src+128+16*i;
      // DXT3 nibbles 0..15 or two repetitions of DXT5 selectors 0..7.
      guest.set(explicit?[0x10,0x32,0x54,0x76,0x98,0xba,0xdc,0xfe]:
        [i?210:10,i?0:110,0x88,0xc6,0xfa,0x88,0xc6,0xfa],pos);
      put(pos+8,0xffff0000);
      put(pos+12,0xe4e4e4e4);
    }
    const load=n=>d3dx(guest,graphics,bc).call('D3DXCreateTextureFromFileInMemory',[get(out),src,n,out+4]);
    assert.ok(load(175).pending);
    assert.equal(stats().created,0);
    assert.equal(load(176),0);
    const tex=get(out+4);
    assert.equal(call(tex,13,[]),3);
    assert.equal(call(tex,17,[0,out+32]),0);
    assert.equal(get(out+32),bc?format:21);
    if (bc) {
      for (let i=0;i<3;i++)
        assert.deepEqual(uploads[i].bytes,guest.slice(src+128+16*i,src+144+16*i));
    } else {
      const alphas=i=>[...uploads[i].bytes].filter((_,k)=>k%4===3);
      const row=[10,110,30,50,70,90,0,255];
      assert.deepEqual(alphas(0),explicit?Array.from({length:16},(_,j)=>17*j):row.concat(row));
      assert.deepEqual(alphas(1),explicit?[0,17,68,85]:[210,0,120,90]);
      assert.deepEqual(alphas(2),explicit?[0]:[210]);
      assert.deepEqual([...uploads[0].bytes].filter((_,k)=>k%4===0).slice(0,4),[0,255,85,170]);
    }
    assert.equal(call(tex,2,[]).eax,0);
    assert.equal(stats().cpuBytes,0);
  });
}

for (const [slot,version,stage] of [[91,0xfffe0200,'vs'],[106,0xffff0200,'ps']]) {
  test(stage+' creation preserves GetFunction, defers publication, and retains the device',()=>{
    const {target,guest,dev,graphics,call,get,put}=textureFixture();
    const ptr=0x10500,code=Uint32Array.of(version,0x2000001,0x800f0000,0x90e40000,0xffff);
    guest.set(new Uint8Array(code.buffer),ptr);
    put(out+4,0xaaaa);
    assert.ok(dev(slot,ptr,out+4).pending);
    assert.equal(dev(slot,ptr,ptr+4),invalid);
    assert.equal(dev(slot,ptr+1,out+4),invalid);
    assert.equal(dev(slot===91?106:91,ptr,out+4),invalid);
    assert.equal(call(get(out),slot,[ptr,out+4],1,{start:ptr+8,end:ptr+20}),invalid);
    let retry=true;
    target.shaders={prepare(words) {
      assert.deepEqual(words,code);
      return retry?{pending:'io',ready:Promise.resolve()}:{result:{ok:true}};
    }};
    assert.equal(dev(slot,ptr,out+4).pending,'io');
    assert.equal(get(out+4),0xaaaa);
    assert.equal(graphics.shaderStats().live,0);
    retry=false;
    assert.equal(dev(slot,ptr,out+4),0);
    const shader=get(out+4);
    assert.equal(graphics.shaderStats()[stage],1);
    guest.fill(0,ptr,ptr+20);
    assert.equal(call(shader,4,[0,out+8]),0);
    assert.equal(get(out+8),20);
    put(out+8,19);
    assert.equal(call(shader,4,[ptr,out+8]),invalid);
    put(out+8,20);
    assert.equal(call(shader,4,[out+8,out+8]),invalid);
    assert.equal(call(shader,4,[ptr,out+8]),0);
    assert.deepEqual(guest.slice(ptr,ptr+20),new Uint8Array(code.buffer));
    assert.equal(call(shader,3,[out+8]),0);
    assert.equal(get(out+8),get(out));
    assert.equal(dev(2).eax,2);
    assert.equal(call(shader,2,[]).eax,0);
    assert.equal(graphics.shaderStats().live,0);
    assert.equal(dev(2).eax,0);
  });
}

test('offscreen texture is GPU-only and its level view keeps Reset blocked until final release',()=>{
  const {heap,dev,call,stats,put,get,target}=textureFixture();
  let allocated=0,destroyed=0;
  const create=(pool=0,format=21)=>dev(23,640,480,1,1,format,pool,out+4,0);
  target.createRenderTexture=layout=>{
    assert.equal(layout.bytes,640*480*4);
    allocated++;
    return {destroy:()=>destroyed++};
  };
  assert.equal(create(1),invalid);
  assert.equal(create(0,0x31545844),invalid);
  assert.equal(create(),0);
  const tex=get(out+4);
  assert.equal(heap.stats().used,0);
  assert.equal(call(tex,17,[0,out+16]),0);
  assert.deepEqual(Array.from({length:8},(_,i)=>get(out+16+4*i)),[21,1,1,0,0,0,640,480]);
  assert.equal(call(tex,18,[0,out+8]),0);
  const surface=get(out+8);
  put(out+12,42);
  assert.equal(call(tex,19,[0,out+12,0,0]),invalid);
  assert.equal(call(surface,13,[out+12,0,0]),invalid);
  assert.equal(call(tex,21,[0]),invalid);
  assert.equal(get(out+12),42);
  assert.equal(dev(5),0);
  assert.equal(call(tex,9,[]),0);
  assert.deepEqual(stats(),{live:1,created:1,cpuBytes:0,uploads:0,uploadedBytes:0,targets:1,targetBytes:1228800});
  assert.equal(call(tex,2,[]).eax,1);
  assert.equal(dev(16,p),invalid);
  assert.equal(destroyed,0);
  assert.equal(call(surface,2,[]).eax,0);
  assert.equal(destroyed,1);
  assert.equal(allocated,1);
  assert.equal(stats().targetBytes,0);
  assert.equal(dev(16,p),0);
});

test('render texture retry, failure and device loss never publish a handle or reserve guest memory',()=>{
  const {heap,dev,stats,put,get,target}=textureFixture();
  const create=()=>dev(23,640,480,1,1,21,0,out+4,0);
  put(out+4,42);
  target.createRenderTexture=()=>({pending:'io',ready:Promise.resolve()});
  assert.equal(create().pending,'io');
  target.createRenderTexture=()=>null;
  assert.equal(create(),0x8876017c);
  target.lost=()=>true;
  assert.equal(create(),0x88760868);
  assert.equal(heap.stats().used,0);
  assert.equal(get(out+4),42);
  assert.equal(stats().created,0);
});

for (const bc of [true,false]) test('single-level DXT3 builds BGRA box-filtered tail, BC enabled = '+bc,()=>{
  const {guest,graphics,uploads,put,get,call,stats}=textureFixture({bc});
  const src=0x10500;
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x81007],[12,4],[16,8],
                        [76,32],[80,4],[84,0x33545844],[108,0x1000]]) put(src+p,v);
  // Left block red with varying four-bit alpha. Right block opaque blue.
  guest.set([0x10,0x32,0x54,0x76,0x98,0xba,0xdc,0xfe],src+128);
  put(src+136,0xf800);
  put(src+140,0);
  guest.fill(255,src+144,src+152);
  put(src+152,0x1f);
  put(src+156,0);
  const api=d3dx(guest,graphics,bc);
  const load=n=>api.call('D3DXCreateTextureFromFileInMemory',[get(out),src,n,out+4]);
  assert.ok(load(159).pending);
  assert.equal(stats().created,0);
  assert.equal(load(160),0);
  const tex=get(out+4);
  assert.equal(call(tex,13,[]),4);
  assert.equal(call(tex,17,[0,out+32]),0);
  assert.equal(get(out+32),21);
  assert.deepEqual(uploads.map(u=>u.bytes.length),[128,32,8,4]);
  assert.deepEqual([...uploads[1].bytes.slice(0,8)],[0,0,255,43,0,0,255,77]);
  assert.deepEqual([...uploads[2].bytes],[0,0,255,128,255,0,0,255]);
  assert.deepEqual([...uploads[3].bytes],[128,0,128,192]);
  assert.equal(call(tex,2,[]).eax,0);
  assert.equal(stats().cpuBytes,0);
});

test('partial DDS keeps its supplied second mip and reduces a one-pixel-wide tail',()=>{
  const {guest,graphics,uploads,put,get}=textureFixture({bc:true});
  const src=0x10500;
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x21007],[12,8],[16,2],[28,2],
                        [76,32],[80,4],[84,0x31545844],[108,0x401008]]) put(src+p,v);
  guest.fill(0,src+128,src+152);
  put(src+144,0x001ff800);
  put(src+148,0x01010000);
  assert.equal(d3dx(guest,graphics,true).call('D3DXCreateTextureFromFileInMemory',[get(out),src,152,out+4]),0);
  assert.deepEqual([...uploads[2].bytes],[0,0,255,255,255,0,0,255]);
  assert.deepEqual([...uploads[3].bytes],[128,0,128,255]);
});

test('RT0 retains a texture level, resets viewport bounds and leaves the swap chain independent',()=>{
  const {dev,call,stats,get,put,target,events}=textureFixture();
  let destroyed=0;
  const texture={};
  target.createRenderTexture=()=>({texture,destroy(){destroyed++;}});
  assert.equal(dev(18,0,0,0,out+4),0);
  const back=get(out+4),v=out+32;
  assert.equal(dev(23,2048,1024,2,1,21,0,out+4,0),0);
  const parent=get(out+4);
  assert.equal(call(parent,18,[1,out+8]),0);
  const mip=get(out+8);
  const viewport=()=>{
    assert.equal(dev(48,v),0);
    return Array.from({length:6},(_,i)=>get(v+4*i));
  };
  assert.equal(dev(37,0,mip),0);
  assert.equal(dev(76,v),0);
  assert.deepEqual([0,4,8,12].map(i=>get(v+i)),[0,0,1024,512]);
  assert.deepEqual(viewport(),[0,0,1024,512,0,0x3f800000]);
  put(v+8,1000);
  assert.equal(dev(47,v),0);
  assert.equal(dev(37,0,0),invalid);
  assert.equal(dev(37,1,mip),invalid);
  assert.equal(dev(37,0,parent),invalid);
  assert.equal(viewport()[2],1000);
  assert.equal(dev(37,0,mip),0);
  assert.equal(viewport()[2],1024);
  assert.equal(dev(38,0,out+12),0);
  assert.equal(get(out+12),mip);
  assert.equal(call(mip,2,[]).eax,2);
  assert.equal(dev(18,0,0,0,out+16),0);
  assert.equal(get(out+16),back);
  assert.equal(call(back,2,[]).eax,1);
  assert.equal(call(mip,2,[]).eax,1);
  assert.equal(call(parent,2,[]).eax,1);
  assert.ok(dev(43,0,0,3,0,0,0).pending);
  assert.equal(dev(43,0,0,1,0x80ffa000,0,0),0);
  assert.deepEqual(events.at(-1)[4],{ptr:mip,texture,mip:1,format:21,width:1024,height:512,opaque:false});
  assert.equal(dev(37,0,back),0);
  assert.equal(destroyed,1);
  assert.equal(stats().targets,0);
  assert.equal(dev(37,0,mip),invalid);
  assert.deepEqual(viewport(),[0,0,640,480,0,0x3f800000]);
  assert.equal(call(back,2,[]).eax,0);
  assert.equal(dev(16,p),0);
});

test('depth can be detached independently and cannot substitute for a color surface',()=>{
  const {dev,call,get,put,texture,target}=textureFixture();
  assert.equal(dev(40,out+4),0);
  const depth=get(out+4);
  assert.equal(dev(37,0,depth),invalid);
  assert.equal(texture(8,8,1,21),0);
  const managed=get(out+4);
  assert.equal(call(managed,18,[0,out+8]),0);
  assert.equal(dev(37,0,get(out+8)),invalid);
  assert.equal(dev(39,get(out+8)),invalid);
  assert.equal(dev(39,0),0);
  put(out+12,0xffffffff);
  assert.equal(dev(40,out+12),0x88760866);
  assert.equal(get(out+12),0);
  assert.equal(dev(43,0,0,2,0,0,0),invalid);
  assert.equal(dev(43,0,0,1,0,0,0),0);
  target.lost=()=>true;
  assert.equal(dev(39,depth),0x88760868);
  target.lost=()=>false;
  assert.equal(dev(39,depth),0);
  assert.equal(dev(43,0,0,6,0,0,0),0);
  assert.equal(call(depth,2,[]).eax,0);
  assert.equal(dev(39,depth),invalid);
  assert.equal(dev(39,0),0);
  assert.equal(dev(16,p),0);
  assert.equal(dev(40,out+12),0);
  assert.notEqual(get(out+12),depth);
});

test('signed scissor readback, empty intersections and partial clears respect the enable bit',()=>{
  const {dev,get,put,events}=textureFixture();
  const rect=out+33;
  const set=(...fields)=>{
    fields.forEach((v,i)=>put(rect+4*i,v));
    return dev(75,rect);
  };
  const read=()=>{
    assert.equal(dev(76,rect),0);
    return [0,4,8,12].map(i=>get(rect+i)|0);
  };
  const clear=()=>dev(43,0,0,1,0,0,0);
  assert.deepEqual(read(),[0,0,640,480]);
  assert.equal(set(-5,10,700,520),0);
  assert.equal(set(10,0,5,1),invalid);
  assert.equal(dev(75,0),invalid);
  assert.equal(dev(76,0),invalid);
  assert.deepEqual(read(),[-5,10,700,520]);
  assert.equal(clear(),0);
  const count=events.length;
  assert.equal(dev(57,174,1),0);
  assert.equal(clear().pending,'D3D9 partial clear');
  assert.equal(dev(43,1,rect,1,0,0,0).pending,'D3D9 partial clear');
  assert.equal(set(700,20,701,80),0);
  assert.equal(clear(),0);
  assert.equal(set(15,20,15,80),0);
  assert.equal(clear(),0);
  assert.equal(events.length,count);
  assert.equal(dev(57,174,0),0);
  assert.equal(clear(),0);
  assert.equal(events.length,count+1);
});

test('Clear validates D3DRECT lists, clips signed coordinates and preserves partial targets',()=>{
  const {dev,put,target,events,call,get}=textureFixture();
  const rect=out+32;
  const fill=(...fields)=>fields.forEach((n,i)=>put(rect+i*4,n));
  const clear=(n,r)=>dev(43,n,r,6,0xff000000,0x3f800000,0);
  fill(0,0,640,480);
  assert.equal(clear(1,rect),0);
  assert.deepEqual(events.pop(),[6,0xff000000,1,0]);
  fill(30,40,30,60,-4,-5,650,490);
  assert.equal(clear(2,rect),0);
  assert.deepEqual(events.pop(),[6,0xff000000,1,0]);
  assert.equal(clear(0,rect),invalid);
  assert.equal(clear(1,0),invalid);
  assert.equal(clear(0xffffffff,rect),invalid);
  assert.equal(call(get(out),43,[1,rect,6,0,0,0],1,{start:rect+12,end:rect+28}),invalid);
  fill(0,0,640,480,640,1,639,4);
  assert.equal(clear(2,rect),invalid);
  fill(-50,-50,0,0);
  assert.equal(clear(1,rect),0);
  fill(1,1,640,480);
  assert.ok(clear(1,rect).pending);
  fill(0,0,320,240,0,0x3f800000);
  assert.equal(dev(47,rect),0);
  fill(0,0,640,480);
  assert.ok(clear(1,rect).pending);
  assert.ok(clear(0,0).pending);
  fill(320,240,640,480);
  assert.equal(clear(1,rect),0);
  target.lost=()=>true;
  assert.equal(clear(1,rect),0x88760868);
  assert.deepEqual(events,[[640,480]]);
});

function bufferFixture(profile) {
  const f=fixture(profile),uploads=[],destroyed=[];
  f.target.createBuffer=(indices,size)=>({
    upload:(offset,data)=>uploads.push({indices,size,offset,data:[...data]}),
    destroy:()=>destroyed.push(size)
  });
  f.attach(f.target);
  assert.equal(f.create(),0);
  return {...f,uploads,destroyed,stats:f.graphics.bufferStats};
}

test('dynamic guest vertex storage publishes only unlocked ranges and holds the device',()=>{
  const {dev,call,guest,get,put,heap,uploads,destroyed,stats}=bufferFixture();
  assert.equal(dev(26,2048,0x208,258,0,out+4,0),0);
  const vb=get(out+4);
  assert.equal(call(vb,10,[]),6);
  assert.equal(call(vb,13,[p+64]),0);
  assert.deepEqual(Array.from({length:6},(_,i)=>get(p+64+4*i)),[100,6,520,0,2048,258]);
  assert.equal(call(vb,3,[out+8]),0);
  assert.equal(get(out+8),get(out));
  assert.equal(dev(2).eax,2);
  const lock=(a,b,d,c=out+8)=>call(vb,11,[a,b,c,d]);
  for (const args of [[2048,0,0],[2040,16,0],[0,1,16],[0,1,0x3000],[0,4,0,1]])
    assert.equal(lock(...args),invalid);
  assert.equal(call(vb,12,[]),invalid);
  assert.equal(lock(0,80,0x2000),0);
  const base=get(out+8);
  assert.equal(lock(0,80,0),invalid);
  guest.fill(5,base,base+80);
  assert.equal(uploads.length,0);
  assert.equal(call(vb,12,[]),0);
  assert.deepEqual(uploads[0],{indices:false,size:2048,offset:0,data:Array(80).fill(5)});
  assert.equal(lock(80,4,0,base+2),invalid);
  assert.equal(lock(80,4,0x1000),0);
  assert.equal(get(out+8),base+80);
  put(base+80,0x01020304);
  assert.equal(call(vb,12,[]),0);
  assert.deepEqual(uploads[1],{indices:false,size:2048,offset:80,data:[4,3,2,1]});
  assert.equal(dev(5),0);
  assert.equal(dev(16,p),invalid);
  assert.deepEqual(stats(),{created:1,live:1,bytes:2048,uploads:2,uploadedBytes:84});
  assert.equal(call(vb,2,[]).eax,0);
  assert.equal(heap.stats().used,0);
  assert.deepEqual(destroyed,[2048]);
  assert.equal(dev(16,p),0);
});

test('managed index uploads preserve adjacent halfwords, survive eviction and retry full rehydration',()=>{
  const {dev,call,guest,get,put,heap,uploads,destroyed,target}=bufferFixture();
  assert.equal(dev(27,6,0,101,1,out+4,0),0);
  const ib=get(out+4),lock=(a,b,d)=>call(ib,11,[a,b,out+8,d]);
  assert.equal(call(ib,10,[]),7);
  put(p+84,42);
  assert.equal(call(ib,13,[p+64]),0);
  assert.deepEqual(Array.from({length:6},(_,i)=>get(p+64+4*i)),[101,7,0,1,6,42]);
  assert.equal(lock(0,6,0x1000),invalid);
  assert.equal(lock(0,0,0),0);
  guest.set([1,2,3,4,5,6],get(out+8));
  assert.equal(dev(5),0);
  assert.equal(destroyed.length,0);
  assert.equal(call(ib,12,[]),0);
  assert.deepEqual(uploads[0].data,[1,2,3,4,5,6,0,0]);
  assert.equal(lock(2,2,0),0);
  guest.set([7,8],get(out+8));
  assert.equal(call(ib,12,[]),0);
  assert.deepEqual(uploads[1],{indices:true,size:8,offset:0,data:[1,2,7,8]});
  assert.equal(lock(0,0,16),0);
  assert.equal(call(ib,12,[]),0);
  assert.equal(dev(16,p),0);
  assert.deepEqual(destroyed,[8]);
  assert.equal(lock(4,2,0),0);
  guest.set([9,10],get(out+8));
  assert.equal(call(ib,12,[]),0);
  const alloc=target.createBuffer;
  target.createBuffer=()=>({pending:'io',ready:Promise.resolve()});
  assert.equal(call(ib,9,[]).pending,'io');
  assert.equal(uploads.length,2);
  target.createBuffer=alloc;
  assert.equal(call(ib,9,[]),0);
  assert.deepEqual(uploads[2].data,[1,2,7,8,9,10,0,0]);
  assert.equal(call(ib,2,[]).eax,0);
  assert.deepEqual(destroyed,[8,8]);
  assert.equal(heap.stats().used,0);
});

test('D3D9 buffer descriptors, allocation failures and retries never publish partial objects',()=>{
  const {dev,put,get,target,destroyed,heap,stats}=bufferFixture();
  put(out+4,77);
  const create=()=>dev(27,12,0,101,1,out+4,0);
  for (const args of [[0,0,101],[7,0,101],[6,0,102],[12,0,100],[12,0x200,101]])
    assert.equal(dev(27,...args,1,out+4,0),invalid);
  assert.equal(dev(26,65536,8,258,0,out+4,0),0x8876017c);
  assert.deepEqual(destroyed,[65536]);
  target.createBuffer=()=>({pending:'io',ready:Promise.resolve()});
  assert.equal(create().pending,'io');
  target.createBuffer=()=>null;
  assert.equal(create(),0x8876017c);
  target.lost=()=>true;
  assert.equal(create(),0x88760868);
  assert.equal(get(out+4),77);
  assert.equal(stats().created,0);
  assert.equal(heap.stats().used,0);
});

test('stream bindings validate resource types and keep storage alive without retaining a device cycle',()=>{
  const {dev,call,get,graphics,destroyed,stats}=bufferFixture();
  assert.equal(dev(26,2048,520,258,0,out+4,0),0);
  assert.equal(dev(27,12,0,101,1,out+8,0),0);
  const vb=get(out+4),ib=get(out+8);
  assert.equal(dev(100,8,vb,0,20),invalid);
  assert.equal(dev(100,0,vb,2048,20),invalid);
  assert.equal(dev(100,0,vb,0,2049),invalid);
  assert.equal(dev(100,0,ib,0,20),invalid);
  assert.equal(dev(104,vb),invalid);
  for (let i=0;i<2;i++) {
    assert.equal(dev(100,0,vb,0,20),0);
    assert.equal(dev(100,1,vb,40,20),0);
    assert.equal(dev(104,ib),0);
  }
  // Matching a handle alone must not bypass range checks or freeze the offsets.
  assert.equal(dev(100,0,vb,2048,20),invalid);
  assert.equal(dev(100,0,vb,0,2049),invalid);
  assert.equal(dev(100,1,vb,48,20),0);
  assert.equal(dev(100,1,vb,48,24),0);
  assert.deepEqual(graphics.stateStats().bindings[1],{slot:1,ptr:vb,offset:48,stride:24});
  assert.equal(dev(89,258),0);
  assert.equal(graphics.stateStats().fvf,258);
  assert.deepEqual(graphics.stateStats().bindings.map(x=>x.ptr),[vb,vb,ib]);
  assert.equal(call(vb,2,[]).eax,0);
  assert.equal(call(ib,2,[]).eax,0);
  assert.equal(dev(104,ib),invalid);
  assert.equal(dev(100,0,vb,0,20),invalid);
  assert.equal(dev(100,0,0,0,0),0);
  assert.deepEqual(destroyed,[]);
  assert.equal(dev(16,p),0);
  assert.deepEqual(destroyed,[2048,12]);
  assert.deepEqual(graphics.stateStats().bindings,[]);
  assert.equal(graphics.stateStats().fvf,0);
  assert.equal(stats().live,0);
  assert.equal(dev(26,80,520,258,0,out+4,0),0);
  assert.equal(dev(100,0,get(out+4),0,20),0);
  assert.equal(call(get(out+4),2,[]).eax,0);
  assert.equal(dev(2).eax,0);
  assert.equal(destroyed.at(-1),80);
});

test('all eight streams and the index buffer retain binding order across replacement and reset',()=>{
  const {dev,call,get,graphics,destroyed,stats}=bufferFixture();
  const expected=new Map(),sizes=new Map();
  function bind(slot,ptr,offset=0) {
    const stride=slot===-1?0:20;
    assert.equal(slot===-1?dev(104,ptr):dev(100,slot,ptr,offset,stride),0);
    if (ptr) expected.set(slot,{slot,ptr,offset,stride});
    else expected.delete(slot);
    assert.deepEqual(graphics.stateStats().bindings,[...expected.values()]);
  }
  for (const slot of [6,3,-1,7,4,0,5,2,1]) {
    const size=128+slot*4;
    assert.equal(slot===-1?dev(27,size,0,101,1,out+4,0):dev(26,size,520,258,0,out+4,0),0);
    const ptr=get(out+4);
    sizes.set(ptr,size);
    bind(slot,ptr);
  }
  const first=expected.get(6).ptr,last=expected.get(1).ptr;
  bind(6,last,8);
  bind(1,first,12);
  for (const slot of [-1,3,0]) {
    const {ptr}=expected.get(slot);
    bind(slot,0);
    bind(slot,0);
    bind(slot,ptr);
  }
  for (const ptr of sizes.keys()) assert.equal(call(ptr,2,[]).eax,0);
  assert.deepEqual(destroyed,[]);
  assert.equal(dev(16,p),0);
  assert.deepEqual(destroyed,[...expected.values()].map(({ptr})=>sizes.get(ptr)));
  assert.deepEqual(graphics.stateStats().bindings,[]);
  assert.equal(stats().live,0);
});

test('triangle lists validate signed vertex bounds and preserve draw offsets across pipeline retry',()=>{
  const {dev,call,get,target,guest}=bufferFixture();
  const packets=[];
  target.drawIndexed=packet=>{
    packets.push(packet);
    return packets.length===1?{pending:'io',ready:Promise.resolve()}:0;
  };
  assert.equal(dev(26,160,520,258,0,out+4,0),0);
  assert.equal(dev(27,16,0,101,1,out+8,0),0);
  const vb=get(out+4),ib=get(out+8);
  assert.equal(dev(100,0,vb,0,20),0);
  assert.equal(dev(104,ib),0);
  assert.equal(dev(89,258),0);
  for (const [key,value] of [[1,2],[2,0],[5,0]]) assert.equal(dev(67,0,key,value),0);
  const draw=(base=4,min=0,count=4,start=2)=>dev(82,4,base,min,count,start,2);
  assert.equal(draw(),invalid);
  assert.equal(dev(41),0);
  assert.equal(draw(5),invalid);
  assert.equal(draw(0xffffffff),invalid);
  assert.equal(draw(0,0,4,3),invalid);
  assert.equal(draw(0,0,0),invalid);
  assert.equal(call(ib,11,[0,0,out+12,0]),0);
  assert.equal(draw(),invalid);
  assert.equal(call(ib,12,[]),0);
  assert.equal(dev(57,28,1),0);
  assert.match(draw().pending,/render state/);
  assert.equal(dev(57,28,0),0);
  const mat=new Float32Array(17);
  mat.set([1,1,1,0.5]);
  mat.set([0.25,0.5,1,0],12);
  guest.set(new Uint8Array(mat.buffer),p+64);
  assert.equal(dev(49,p+64),0);
  assert.equal(draw().pending,'io');
  assert.equal(draw(),0);
  assert.equal(packets.length,2);
  assert.deepEqual([...packets[1].diffuse],[0.25,0.5,1,0.5]);
  assert.deepEqual(packets[1].viewport,[0,0,640,480,0,1]);
  assert.equal(packets[1].base,4);
  assert.equal(packets[1].start,2);
  assert.equal(draw(0xffffffff,1),0);
  assert.equal(packets.at(-1).base,-1);
  assert.equal(dev(57,7,0),0);
  assert.equal(draw(),0);
  assert.equal(packets.at(-1).depth,false);
  assert.equal(packets.at(-1).write,false);
  assert.equal(dev(57,7,2),0);
  assert.match(draw().pending,/render state/);
  assert.equal(dev(57,7,1),0);
  // A submitted packet owns all mutable state, even if the guest changes
  // material, transforms and viewport immediately after the call.
  guest.fill(0,p+64,p+132);
  assert.equal(dev(49,p+64),0);
  assert.equal(dev(44,256,p+64),0);
  guest.set(new Uint8Array(Uint32Array.of(0,0,100,100,0,0x3f800000).buffer),p+64);
  assert.equal(dev(47,p+64),0);
  assert.equal(draw(),0);
  assert.deepEqual([...packets.at(-1).diffuse],[0,0,0,0]);
  assert.equal(packets.at(-1).world[0],0);
  assert.equal(packets.at(-1).viewport[2],100);
  assert.deepEqual([...packets[1].diffuse],[0.25,0.5,1,0.5]);
  assert.equal(packets[1].world[0],1);
  assert.equal(packets[1].viewport[2],640);
  assert.equal(packets[1].scissor,null);
  assert.equal(dev(57,174,1),0);
  guest.set(new Uint8Array(Int32Array.of(-7,20,150,85).buffer),p+64);
  assert.equal(dev(75,p+64),0);
  assert.equal(draw(),0);
  guest.set(new Uint8Array(Int32Array.of(900,5,950,30).buffer),p+64);
  assert.equal(dev(75,p+64),0);
  assert.equal(draw(),0);
  assert.deepEqual(packets.at(-1).scissor,[100,5,0,25]);
  assert.deepEqual(packets.at(-2).scissor,[0,20,100,65]);
  assert.equal(dev(42),0);
  assert.equal(draw(),invalid);
});

test('texture bindings retain managed storage, reject incompatible pools and drop stale handles',()=>{
  const {dev,texture,call,get,heap,stats,destroyed}=textureFixture();
  assert.equal(texture(),0);
  const tex=get(out+4);
  assert.equal(dev(65,16,tex),invalid);
  assert.equal(dev(65,0,get(out)),invalid);
  assert.equal(dev(65,0,tex),0);
  assert.equal(dev(65,0,tex),0);
  assert.equal(dev(65,1,tex),0);
  assert.equal(texture(2,2,1,21,2),0);
  const system=get(out+4);
  assert.equal(dev(65,0,system),invalid);
  assert.equal(call(system,2,[]).eax,0);
  assert.equal(call(tex,2,[]).eax,0);
  assert.equal(dev(65,0,tex),invalid);
  assert.equal(dev(65,1,tex),invalid);
  assert.equal(dev(65,2,tex),invalid);
  assert.equal(dev(65,0,0),0);
  assert.equal(destroyed(),0);
  assert.equal(dev(5),0);
  assert.equal(destroyed(),1);
  assert.equal(stats().live,1);
  assert.equal(dev(16,p),0);
  assert.equal(stats().live,0);
  assert.equal(heap.stats().used,0);
});

test('Reset releases sparse texture slots in binding order after a rebind',()=>{
  const {dev,texture,target,get,call,stats}=textureFixture(),released=[];
  let serial=0;
  target.createTexture=()=>{
    const id=++serial;
    return {upload(){},destroy(){released.push(id);}};
  };
  const handles=[];
  for (const stage of [15,2,0]) {
    assert.equal(texture(),0);
    const ptr=get(out+4);
    handles.push(ptr);
    assert.equal(dev(65,stage,ptr),0);
  }
  assert.equal(dev(65,2,0),0);
  assert.equal(dev(65,2,handles[1]),0);
  for (const ptr of handles) assert.equal(call(ptr,2,[]).eax,0);
  assert.deepEqual(released,[]);
  assert.equal(dev(16,p),0);
  assert.deepEqual(released,[1,3,2]);
  assert.equal(stats().live,0);
});

test('fixed texture sampling validates stage and lock state and restores evicted mips once',()=>{
  const {target,call,dev,get,stats,guest}=bufferFixture();
  let creates=0,uploads=0;
  target.createTexture=()=>({texture:++creates,upload:()=>uploads++,destroy(){}});
  let sampled;
  target.drawIndexed=packet=>{sampled=packet;return packet.image?.texture??0;};
  assert.equal(dev(26,80,520,258,0,out+4,0),0);
  assert.equal(dev(27,12,0,101,1,out+8,0),0);
  assert.equal(dev(23,8,4,0,0,21,1,out+12,0),0);
  const image=get(out+12);
  assert.equal(dev(100,0,get(out+4),0,20),0);
  assert.equal(dev(104,get(out+8)),0);
  assert.equal(dev(89,258),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,4,0,0,4,0,2);
  for (const [k,v] of [[1,4],[2,2],[3,0],[4,4],[5,2],[6,0]]) assert.equal(dev(67,0,k,v),0);
  assert.equal(draw(),0);
  assert.equal(sampled.nullStage,true);
  assert.equal(sampled.image,null);
  assert.equal(dev(67,1,1,4),0);
  assert.equal(draw(),0);
  assert.equal(dev(65,0,image),0);
  assert.match(draw().pending,/cascade/);
  assert.equal(dev(67,1,1,1),0);
  assert.equal(draw(),1);
  assert.deepEqual(sampled.filter,{u:1,v:1,mag:1,min:1});
  // Stage zero at the end of the fourth emperor response.
  for (const [k,v] of [[5,2],[6,2],[7,2]]) assert.equal(dev(69,0,k,v),0);
  const matrix=Float32Array.of(0,1,0,0,1,0,0,0,-.125,-.125,1,0,0,0,0,1);
  guest.set(new Uint8Array(matrix.buffer),p+64);
  assert.equal(dev(44,16,p+64),0);
  assert.equal(dev(67,0,24,2),0);
  assert.equal(draw(),1);
  const packet=sampled;
  guest.fill(0,p+64,p+128);
  assert.equal(dev(44,16,p+64),0);
  assert.deepEqual(packet.textureTransform,matrix);
  for (const mode of [1,3,4,0x102,0x103]) {
    assert.equal(dev(67,0,24,mode),0);
    assert.match(draw().pending,/texture coordinates/);
  }
  assert.equal(dev(67,0,24,0),0);
  assert.equal(dev(69,0,7,0),0);
  assert.equal(draw(),1);
  assert.equal(sampled.textureTransform,undefined);
  for (const [k,v] of [[1,2],[2,3],[5,1],[6,2]]) assert.equal(dev(69,0,k,v),0);
  assert.equal(draw(),1);
  assert.deepEqual(sampled.filter,{u:2,v:3,mag:1,min:2});
  for (const [k,v] of [[1,4],[2,4],[5,3],[6,3]]) {
    assert.equal(dev(69,0,k,v),0);
    assert.match(draw().pending,/sampler/);
    assert.equal(dev(69,0,k,1),0);
  }
  for (const [k,v] of [[1,3],[2,3],[5,2],[6,2]]) assert.equal(dev(69,0,k,v),0);
  assert.equal(call(image,19,[0,out+16,0,0]),0);
  assert.equal(draw(),invalid);
  assert.equal(call(image,20,[0]),0);
  assert.equal(draw(),1);
  assert.equal(dev(5),0);
  assert.equal(draw(),2);
  assert.equal(draw(),2);
  for (const mode of [1,2,0]) {
    assert.equal(dev(69,0,7,mode),0);
    assert.equal(draw(),2);
    assert.equal(sampled.mipFilter,mode);
  }
  assert.equal(dev(69,0,7,3),0);
  const unsupported=draw().pending;
  assert.match(unsupported,/sampler/);
  const snapshot=JSON.parse(unsupported.slice(unsupported.indexOf('{')));
  assert.deepEqual(snapshot.stage,[0,0,1]);
  assert.deepEqual(snapshot.sampler,[3,3,2,2,3,0,0,1,0]);
  assert.equal(snapshot.fvf,258);
  assert.equal(dev(69,0,7,0),0);
  assert.equal(uploads,5);
  assert.equal(stats().live,2);
  assert.equal(dev(65,0,0),0);
  assert.equal(draw(),0);
  assert.deepEqual([sampled.image,sampled.nullStage,sampled.mipFilter,sampled.repeat],[null,true,0,false]);
  assert.equal(uploads,5);
  assert.equal(dev(23,8,4,0,0,28,1,out+20,0),0);
  assert.equal(dev(65,0,get(out+20)),0);
  assert.match(draw().pending,/alpha-only/);
  assert.equal(dev(42),0);
});

test('fixed 36-byte cavern draw tests alpha independently of blending and depth writes',()=>{
  const {dev,get,target}=bufferFixture();
  const packets=[];
  target.drawIndexed=packet=>{packets.push(packet);return 0;};
  assert.equal(dev(26,144,8,0x152,0,out+4,0),0);
  assert.equal(dev(27,12,0,101,1,out+8,0),0);
  assert.equal(dev(100,0,get(out+4),0,36),0);
  assert.equal(dev(104,get(out+8)),0);
  assert.equal(dev(89,0x152),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,4,0,0,4,0,2);
  for (const [key,value] of [[137,0],[14,0],[15,1],[19,5],[20,6],[22,2],[23,4],[24,0],[25,5],[27,1],[168,7]])
    assert.equal(dev(57,key,value),0);
  assert.equal(draw(),0);
  assert.deepEqual(packets[0].alphaTest,{func:5,reference:0});
  assert.deepEqual(packets[0].blend,{src:5,dst:6});
  assert.equal(packets[0].write,false);
  assert.equal(packets[0].mask,7);
  assert.equal(dev(57,24,0x123480),0);
  for (let func=1;func<=8;func++) {
    assert.equal(dev(57,25,func),0);
    assert.equal(draw(),0);
    assert.deepEqual(packets.at(-1).alphaTest,func===8?null:{func,reference:128});
  }
  assert.equal(dev(57,25,0),0);
  assert.match(draw().pending,/alpha compare/);
  assert.equal(dev(57,15,0),0);
  assert.equal(draw(),0);
  assert.equal(packets.at(-1).alphaTest,null);
  assert.deepEqual(packets[0].alphaTest,{func:5,reference:0});
  assert.equal(dev(42),0);
});

test('36-byte FVF transforms normals independently of BGRA diffuse and translation',()=>{
  const {dev,get,target,guest}=bufferFixture();
  let packet;
  target.drawIndexed=p=>{packet=p;return 0;};
  assert.equal(dev(26,144,8,0x152,0,out+4,0),0);
  assert.equal(dev(27,12,0,101,1,out+8,0),0);
  assert.equal(dev(100,0,get(out+4),0,36),0);
  assert.equal(dev(104,get(out+8)),0);
  assert.equal(dev(89,0x152),0);
  for (const [key,value] of [[1,2],[2,0],[5,0]]) assert.equal(dev(67,0,key,value),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,4,0,0,4,0,2);
  assert.match(draw().pending,/vertex colors/);
  assert.equal(dev(57,147,1),0);
  assert.equal(dev(57,139,0xff804020),0);
  assert.equal(draw(),0);
  assert.equal(packet.colored,true);
  assert.deepEqual(packet.lighting.ambient,[128/255,64/255,32/255]);
  assert.deepEqual(packet.lighting.direct,[0,0,0]);
  assert.equal(packet.lighting.second,undefined);
  assert.equal(dev(57,139,0xff000000),0);
  assert.equal(draw(),0);
  assert.deepEqual(packet.lighting.ambient,[0,0,0]);
  assert.equal(dev(53,0,1),0);
  assert.equal(draw(),0);
  assert.equal(packet.colored,true);
  assert.deepEqual([...packet.lighting.toward].map(v=>v+0),[0,0,-1]);
  const transform=new Float32Array([2,0,0,0,0,1,0,0,0,0,1,0,1,2,3,1]);
  const update=()=>{
    guest.set(new Uint8Array(transform.buffer),p+64);
    assert.equal(dev(44,256,p+64),0);
    return draw();
  };
  assert.equal(update(),0);
  const material=new Float32Array(17);
  material.set([.5,.25,1,.75,.25,.5,1,0]);
  material.set([.125,.25,.5],12);
  guest.set(new Uint8Array(material.buffer),p+192);
  assert.equal(dev(49,p+192),0);
  for (const [key,value] of [[145,0],[147,0],[139,0xffffff]]) assert.equal(dev(57,key,value),0);
  assert.equal(draw(),0);
  assert.equal(packet.lighting.material,true);
  assert.deepEqual([...packet.lighting.ambient],[.25,.5,1]);
  assert.deepEqual([...packet.lighting.direct],[.5,.25,1]);
  assert.deepEqual([...packet.lighting.emissive],[.125,.25,.5]);
  assert.equal(packet.diffuse[3],.75);
  assert.equal(dev(57,147,1),0);
  assert.match(draw().pending,/vertex colors/);
  assert.equal(dev(57,141,0),0);
  assert.equal(draw(),0);
  assert.equal(packet.lighting.material,true);
  assert.equal(dev(57,141,1),0);
  assert.equal(dev(57,145,1),0);
  assert.equal(draw(),0);
  assert.equal(packet.lighting.material,undefined);
  const first=packet.lighting.normal;
  assert.deepEqual([...first],[0.5,0,0,0,0,1,0,0,0,0,1,0]);
  transform[0]=transform[5]=transform[10]=0.75;
  assert.equal(update(),0);
  assert.equal(packet.lighting.normal[0],Math.fround(4/3));
  // Rotate a scaled X tangent into Y and a scaled Y tangent into -X.
  transform.set([0,2,0,0,-4,0,0,0,0,0,1,0]);
  assert.equal(update(),0);
  assert.deepEqual([...packet.lighting.normal].map(x=>x+0),[0,0.5,0,0,-0.25,0,0,0,0,0,1,0]);
  assert.equal(first[0],0.5);
  transform[10]=0;
  assert.match(update().pending,/vertex colors/);
  transform[10]=1;
  transform[3]=0.5;
  assert.match(update().pending,/vertex colors/);
  transform[3]=0;
  assert.equal(dev(57,137,0),0);
  assert.equal(draw(),0);
  assert.equal(packet.lighting,undefined);
  assert.equal(dev(42),0);
});

test('32-byte XYZ normal UV strips use n+2 indices and material lighting without a color field',()=>{
  for (const [format,width] of [[101,2],[102,4]]) {
    const {dev,get,target,guest}=bufferFixture();
    let packet;
    target.drawIndexed=p=>{packet=p;return 0;};
    assert.equal(dev(26,128,8,0x112,0,out+4,0),0);
    assert.equal(dev(27,4*width,0,format,1,out+8,0),0);
    assert.equal(dev(100,0,get(out+4),0,32),0);
    assert.equal(dev(104,get(out+8)),0);
    assert.equal(dev(89,0x112),0);
    for (const [key,value] of [[1,2],[2,0],[5,0]]) assert.equal(dev(67,0,key,value),0);
    assert.equal(dev(41),0);
    const draw=(type=5,start=0)=>dev(82,type,0,0,4,start,2);
    assert.equal(draw(4),invalid);
    assert.equal(draw(5,1),invalid);
    const material=new Float32Array(17);
    material.set([.5,.25,1,.75,.25,.5,1,0]);
    guest.set(new Uint8Array(material.buffer),p+64);
    assert.equal(dev(49,p+64),0);
    assert.equal(dev(57,139,0xffffff),0);
    assert.equal(draw(),0);
    assert.deepEqual([packet.indexSize,packet.colored,packet.normalOnly,packet.strip],[width,false,true,true]);
    assert.deepEqual([...packet.diffuse],[1,1,1,.75]);
    assert.deepEqual([...packet.lighting.ambient],[.25,.5,1]);
    assert.deepEqual([...packet.lighting.direct],[0,0,0]);
    assert.equal(dev(53,0,1),0);
    assert.equal(draw(),0);
    assert.deepEqual([...packet.lighting.direct],[.5,.25,1]);
    assert.equal(dev(53,7,1),0);
    assert.equal(draw(),0);
    assert.deepEqual([...packet.lighting.second.direct],[.5,.25,1]);
    assert.equal(dev(53,8,1),0);
    assert.match(draw().pending,/directional/);
    assert.equal(dev(53,7,0),0);
    assert.equal(dev(53,8,0),0);
    assert.equal(draw(),0);
    assert.equal(packet.lighting.second,undefined);
    assert.equal(dev(57,137,0),0);
    assert.equal(draw(),0);
    assert.equal(packet.lighting,undefined);
    assert.equal(dev(100,0,get(out+4),0,36),0);
    assert.match(draw().pending,/stride/);
  }
});

for (const bc of [true,false]) test('L8 luminance expands to opaque BGRA at each mip, BC enabled = '+bc,()=>{
  const {guest,graphics,uploads,put,get,call,stats}=textureFixture({bc});
  const src=0x10501;
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x21007],[12,4],[16,4],[28,3],
                        [76,32],[80,0x20000],[88,8],[92,255],[108,0x401008]]) put(src+p,v);
  const values=Uint8Array.from({length:21},(_,i)=>i*19);
  guest.set(values,src+128);
  const load=n=>d3dx(guest,graphics,bc).call('D3DXCreateTextureFromFileInMemory',[get(out),src,n,out+4]);
  assert.ok(load(148).pending);
  assert.equal(stats().created,0);
  assert.equal(load(149),0);
  assert.deepEqual(uploads.map(u=>u.bytes.length),[64,16,4]);
  assert.deepEqual(uploads.flatMap(u=>[...u.bytes]),[...values].flatMap(v=>[v,v,v,255]));
  assert.equal(call(get(out+4),2,[]).eax,0);
  assert.equal(stats().cpuBytes,0);
});

for (const [format,flags,bits,masks,data,bgra] of [
  [21,65,32,[0xff0000,0xff00,255,0xff000000],[2,4,6,8,10,12,14,16],[2,4,6,8,10,12,14,16]],
  [26,65,16,[0xf00,0xf0,15,0xf000],[0x21,0x43,0xfe,0x08],[17,34,51,68,238,255,136,0]],
  [23,64,16,[0xf800,0x7e0,31,0],[0x1f,0xf8,0x20,0x84],[255,0,255,255,0,134,132,255]]
]) test('packed DDS '+format+' reports original format and converts authored channels before filtering',()=>{
  const {guest,graphics,uploads,put,get,call,stats}=textureFixture({bc:true});
  const src=0x10501,n=128+data.length;
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x81007],[12,1],[16,2],[20,data.length],
                        [76,32],[80,flags],[88,bits],[108,0x1000]]) put(src+p,v);
  masks.forEach((v,i)=>put(src+92+4*i,v));
  guest.set(data,src+128);
  const api=d3dx(guest,graphics,true);
  const load=len=>api.call('D3DXCreateTextureFromFileInMemory',[get(out),src,len,out+4]);
  guest[src+92]^=1;
  assert.ok(load(n).pending);
  guest[src+92]^=1;
  assert.ok(load(n-1).pending);
  assert.equal(stats().created,0);
  assert.equal(api.call('D3DXGetImageInfoFromFileInMemory',[src,n,out+32]),0);
  assert.deepEqual([0,4,8,12,16].map(j=>get(out+32+j)),[2,1,1,1,format]);
  assert.equal(load(n),0);
  assert.deepEqual([...uploads[0].bytes],bgra);
  assert.deepEqual([...uploads[1].bytes],bgra.slice(0,4).map((v,i)=>(v+bgra[i+4]+1)>>1));
  assert.equal(call(get(out+4),2,[]).eax,0);
  assert.equal(stats().cpuBytes,0);
});

test('indexed draws follow RT0 mip and reject feedback or incompatible depth',()=>{
  const {dev,call,target,get}=bufferFixture();
  const texture={format:'bgra8unorm'},packets=[];
  target.createRenderTexture=()=>({texture,destroy(){}});
  target.drawIndexed=packet=>{packets.push(packet);return 0;};
  assert.equal(dev(18,0,0,0,out+24),0);
  assert.equal(dev(26,80,520,258,0,out+4,0),0);
  assert.equal(dev(27,12,0,101,1,out+8,0),0);
  assert.equal(dev(23,1280,960,2,1,21,0,out+12,0),0);
  const tex=get(out+12);
  assert.equal(call(tex,18,[0,out+16]),0);
  assert.equal(call(tex,18,[1,out+20]),0);
  assert.equal(dev(100,0,get(out+4),0,20),0);
  assert.equal(dev(104,get(out+8)),0);
  assert.equal(dev(89,258),0);
  assert.equal(dev(41),0);
  for (const [k,v] of [[1,4],[2,2],[3,0],[4,4],[5,2],[6,0]]) assert.equal(dev(67,0,k,v),0);
  for (const [k,v] of [[1,3],[2,3],[5,2],[6,2]]) assert.equal(dev(69,0,k,v),0);
  const draw=()=>dev(82,4,0,0,4,0,2);
  assert.equal(dev(37,0,get(out+16)),0);
  assert.match(draw().pending,/depth draw extent/);
  assert.equal(dev(37,0,get(out+20)),0);
  assert.equal(draw(),0);
  assert.equal(packets[0].color.texture,texture);
  assert.equal(packets[0].color.mip,1);
  assert.equal(dev(65,0,tex),0);
  assert.match(draw().pending,/feedback/);
  assert.equal(dev(37,0,get(out+24)),0);
  assert.equal(draw(),0);
  assert.equal(packets.length,2);
  assert.equal(packets[1].color,undefined);
  assert.equal(packets[1].image.texture,texture);
  assert.equal(dev(42),0);
});

const positionUV=[0,0,0,0,2,0,0,0, 0,0,12,0,1,0,5,0, 255,0,0,0,17,0,0,0];
test('declarations copy guest elements, expose counts and survive public release while bound',()=>{
  const {dev,get,put,guest,call,events}=bufferFixture();
  const src=p+65,dst=p+128,n=out+8;
  guest.set(positionUV,src);
  assert.equal(dev(86,src,out+4),0);
  const ptr=get(out+4);
  guest.fill(0xcc,src,src+24);
  guest.set(Buffer.from('9cc513ddfa369840a8fbc7ed39dc8546','hex'),dst);
  assert.equal(call(ptr,0,[dst,n]).eax,0);
  assert.equal(get(n),ptr);
  assert.equal(call(ptr,2,[]).eax,1);
  assert.equal(call(ptr,3,[n]),0);
  assert.equal(get(n),get(out));
  assert.equal(dev(2).eax,2);
  assert.equal(call(ptr,4,[0,n]),0);
  assert.equal(get(n),3);
  put(n,0);
  assert.equal(call(ptr,4,[dst,dst+22]),invalid);
  assert.equal(call(ptr,4,[dst,n]),0);
  assert.deepEqual([...guest.slice(dst,dst+24)],positionUV);
  assert.equal(get(n),3);
  assert.equal(dev(87,ptr),0);
  assert.equal(dev(87,get(out)),invalid);
  assert.equal(dev(88,n),0);
  assert.equal(get(n),ptr);
  assert.equal(call(ptr,2,[]).eax,1);
  assert.equal(call(ptr,2,[]).eax,0);
  assert.equal(dev(87,ptr),invalid);
  assert.equal(dev(88,n),0);
  const again=get(n);
  assert.equal(call(again,4,[src,n]),0);
  assert.deepEqual([...guest.slice(src,src+24)],positionUV);
  assert.equal(call(again,2,[]).eax,0);
  assert.equal(dev(2).eax,0);
  assert.equal(events.at(-1),'close');
});

test('declarations bound the scan to 64 elements and protect guest call frames',()=>{
  const {dev,guest,call,get,put}=bufferFixture();
  const src=p+64,dst=out+4;
  put(dst,123);
  guest.fill(0,src,src+8*66);
  guest.set(positionUV.slice(-8),src+65*8);
  assert.equal(dev(86,src,dst),invalid);
  assert.equal(dev(86,0x50000-8,dst),invalid);
  assert.equal(dev(86,0,dst),invalid);
  guest.set(positionUV.slice(-8),src+64*8);
  assert.equal(call(get(out),86,[src,dst],1,{start:src+511,end:src+513}),invalid);
  assert.equal(dev(86,src,src+510),invalid);
  for (const [offset,value,hr=invalid] of [[0,8],[2,1,0x80004005],[4,17,0x80004005],
      [4,18],[5,1],[6,14],[7,16]]) {
    guest[src+offset]=value;
    assert.equal(dev(86,src,dst),hr);
    guest[src+offset]=0;
  }
  assert.equal(get(dst),123);
  assert.equal(dev(86,src,dst),0);
  assert.equal(call(get(dst),4,[0,dst+4]),0);
  assert.equal(get(dst+4),65);
});

test('FVF and explicit layouts switch independently and reset clears the current declaration',()=>{
  const {dev,call,guest,get,target}=bufferFixture();
  const dst=out+4;
  assert.equal(dev(89,258),0);
  assert.equal(dev(90,dst),0);
  assert.equal(get(dst),258);
  assert.equal(dev(88,dst),0);
  const fvf=get(dst);
  assert.equal(call(fvf,4,[p+80,dst]),0);
  assert.deepEqual([...guest.slice(p+80,p+104)],positionUV);
  assert.equal(dev(26,80,520,258,0,out+8,0),0);
  assert.equal(dev(27,12,0,101,1,out+12,0),0);
  assert.equal(dev(100,0,get(out+8),0,20),0);
  assert.equal(dev(104,get(out+12)),0);
  for (const [key,value] of [[1,2],[2,0],[5,0]]) assert.equal(dev(67,0,key,value),0);
  let draws=0;
  target.drawIndexed=()=>{draws++;return 0;};
  assert.equal(dev(41),0);
  for (const stream of [0,1]) {
    guest[p+88]=stream;
    assert.equal(dev(86,p+80,dst),0);
    assert.equal(dev(87,get(dst)),0);
    assert.equal(call(get(dst),2,[]).eax,0);
    assert.equal(dev(90,dst),0);
    assert.equal(get(dst),0);
    const result=dev(82,4,0,0,4,0,2);
    if (stream) assert.match(result.pending,/layout/);
    else assert.equal(result,0);
  }
  assert.equal(draws,1);
  assert.equal(dev(42),0);
  for (const i of [8,12]) assert.equal(call(get(out+i),2,[]).eax,0);
  assert.equal(dev(87,fvf),0);
  assert.equal(dev(90,dst),0);
  assert.equal(get(dst),258);
  assert.equal(dev(16,p),0);
  assert.equal(dev(88,dst),0);
  assert.equal(get(dst),0);
  assert.equal(dev(87,fvf),0);
  assert.equal(dev(87,0),0);
  assert.equal(call(fvf,2,[]).eax,0);
});

test('shader stage bindings retain compiled data independently of public COM references',()=>{
  const {dev,call,guest,target,graphics,get}=textureFixture();
  const code=p+64;
  target.shaders={prepare:words=>({result:{reflection:{version:words[0]}}})};
  for (const [stage,slot,version,other] of [['vs',91,0xfffe0200,107],['ps',106,0xffff0200,92]]) {
    new Uint32Array(guest.buffer,code,2).set([version,0xffff]);
    assert.equal(dev(slot,code,out+4),0);
    const ptr=get(out+4);
    assert.equal(dev(other,ptr),invalid);
    assert.equal(dev(slot+1,ptr),0);
    assert.equal(dev(slot+2,out+4),0);
    assert.equal(get(out+4),ptr);
    assert.equal(call(ptr,2,[]).eax,1);
    assert.equal(call(ptr,2,[]).eax,0);
    assert.equal(dev(slot+1,ptr),invalid);
    assert.equal(dev(slot+2,out+4),0);
    const next=get(out+4);
    assert.equal(call(next,4,[0,out+8]),0);
    assert.equal(get(out+8),8);
    assert.equal(call(next,2,[]).eax,0);
    const row=graphics.drawSnapshot().programs[stage];
    assert.equal(row.reflection.version,version);
    row.bytes.fill(0);
    assert.equal(graphics.drawSnapshot().programs[stage].bytes[3],255);
  }
  assert.equal(graphics.shaderStats().live,0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,4,0,0,3,0,1);
  assert.match(draw().pending,/programmable/);
  assert.equal(dev(107,0),0);
  assert.match(draw().pending,/programmable/);
  assert.equal(dev(42),0);
  assert.equal(dev(16,p),0);
  assert.deepEqual(graphics.drawSnapshot().programs,{vs:null,ps:null});
  assert.equal(dev(93,out+4),0);
  assert.equal(get(out+4),0);
  assert.equal(dev(2).eax,0);
});

test('shader constants validate register ranges, preserve raw words and isolate stages',()=>{
  const {dev,call,get,put,guest}=textureFixture();
  const src=p+67,dst=p+128;
  for (const [slot,capacity,words] of [[94,256,4],[96,16,4],[98,16,1],[109,224,4],[111,16,4],[113,16,1]]) {
    const values=[0,0x80000000,0x7f800012,0xffffffff,1,2,3,4].slice(0,words*2);
    values.forEach((x,i)=>put(src+4*i,x));
    assert.equal(dev(slot,capacity-2,src,2),0);
    assert.equal(dev(slot,capacity-1,src,2),invalid);
    assert.equal(dev(slot,0xffffffff,src,1),invalid);
    assert.equal(dev(slot,0,src,0),invalid);
    assert.equal(dev(slot,0,0,1),invalid);
    assert.equal(call(get(out),slot+1,[0,dst,1],1,{start:dst+3,end:dst+8}),invalid);
    guest.fill(0,src,src+32);
    assert.equal(dev(slot+1,capacity-2,dst,2),0);
    assert.deepEqual(values.map((_,i)=>get(dst+4*i)),words===1?[0,1]:values);
  }
  put(src,55);
  assert.equal(dev(94,0,src,1),0);
  assert.equal(dev(110,0,dst,1),0);
  assert.equal(get(dst),0);
  assert.equal(dev(95,0,dst,1),0);
  assert.equal(get(dst),55);
  assert.equal(dev(16,p),0);
  assert.equal(dev(95,0,dst,1),0);
  assert.equal(get(dst),0);
});

test('single float register writes match a multi-register copy even for unaligned NaN payloads',()=>{
  const {dev,call,get,put,guest}=textureFixture();
  const src=p+67,dst=p+128;
  const words=[0x80000000,0x7fa00001,0xff812345,0x00000001];
  for (const [slot,capacity] of [[94,256],[109,224]]) {
    const reg=capacity-1;
    words.forEach((x,i)=>put(src+4*i,x));
    assert.equal(dev(slot,reg,src,1),0);
    guest.fill(0,src,src+16);
    assert.equal(dev(slot,capacity,src,1),invalid);
    assert.equal(dev(slot,reg,guest.length-15,1),invalid);
    assert.equal(call(get(out),slot,[reg,src,1],1,{start:src+15,end:src+19}),invalid);
    assert.equal(dev(slot+1,reg-1,dst,2),0);
    assert.deepEqual(Array.from({length:8},(_,i)=>get(dst+i*4)),[0,0,0,0,...words]);
  }
});

function stripFixture() {
  const fixture=bufferFixture({cube:true});
  const {guest,get,dev,target,put}=fixture;
  const src=p+80,dst=out+4;
  const sampler={index:4,type:'2d'};
  target.shaders={prepare:words=>({result:{reflection:{samplers:words[0]===0xffff0200?[sampler]:[]}}})};
  for (const [slot,token] of [[91,0xfffe0200],[106,0xffff0200]]) {
    put(src,token);
    put(src+4,0xffff);
    assert.equal(dev(slot,src,dst),0);
    assert.equal(dev(slot+1,get(dst)),0);
  }
  guest.set(positionUV,src);
  assert.equal(dev(86,src,dst),0);
  assert.equal(dev(87,get(dst)),0);
  assert.equal(dev(26,80,520,0,0,dst,0),0);
  assert.equal(dev(100,0,get(dst),0,20),0);
  assert.equal(dev(27,8,0,101,1,dst,0),0);
  assert.equal(dev(104,get(dst)),0);
  return {...fixture,src,dst,sampler};
}

test('SetClipPlane owns guest equations and snapshots enabled planes for programmable draws',()=>{
  const {guest,dev,call,get,target,src}=stripFixture();
  const invalid=0x8876086c,addr=src+1;
  const plane=(index,values)=>{
    guest.set(new Uint8Array(Float32Array.from(values).buffer),addr);
    assert.equal(dev(55,index,addr),0);
  };
  plane(0,[1,0,0,-0.25]);
  plane(5,[0,-1,0,0.5]);
  guest.fill(0,addr,addr+16);
  assert.equal(dev(55,6,addr),invalid);
  assert.equal(dev(55,0,0),invalid);
  assert.equal(dev(55,0,guest.length-15),invalid);
  assert.equal(call(get(out),55,[0,addr],1,{start:addr+15,end:addr+24}),invalid);
  assert.equal(dev(56,0,addr),invalid);
  let planes;
  target.drawProgrammable=p=>{planes=p.clipPlanes;return 0;};
  assert.equal(dev(41),0);
  const draw=()=>dev(82,5,0,0,4,0,2);
  assert.equal(draw(),0);
  assert.equal(planes,undefined);
  assert.equal(dev(57,152,33),0);
  assert.equal(draw(),0);
  const first=planes;
  assert.deepEqual([...first],[1,0,0,-0.25,...Array(16).fill(0),0,-1,0,0.5]);
  assert.equal(draw(),0);
  assert.equal(planes,first);
  plane(0,[0,0,1,1]);
  assert.equal(draw(),0);
  assert.deepEqual([...planes.slice(0,4)],[0,0,1,1]);
  assert.equal(first[3],-0.25);
  assert.equal(dev(57,152,1),0);
  assert.equal(draw(),0);
  assert.deepEqual([...planes.slice(20)],[0,0,0,0]);
  assert.equal(dev(57,136,0),0);
  assert.equal(draw(),0);
  assert.equal(planes,undefined);
  assert.equal(dev(57,136,1),0);
  assert.equal(dev(57,152,63),0);
  assert.equal(draw(),0);
  assert.equal(planes[23],0.5);
  assert.equal(dev(57,152,64),0);
  assert.match(draw().pending,/programmable render state/);
});

test('programmable draws share texture descriptors until LOD or GPU storage changes',()=>{
  const {dev,call,get,target,dst}=stripFixture();
  let gpu;
  target.createTexture=()=>gpu={texture:{},upload(){},destroy(){}};
  const images=[];
  target.drawProgrammable=packet=>{ images.push(packet.images[0].image); return 0; };
  assert.equal(dev(23,4,4,3,0,21,1,dst,0),0);
  const ptr=get(dst);
  assert.equal(dev(65,4,ptr),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,5,0,0,4,0,2);
  for (let i=0;i<16;i++) assert.equal(draw(),0);
  const first=images[0];
  assert.equal(new Set(images).size,1);
  assert.ok(Object.isFrozen(first));
  assert.equal(first.ptr,ptr);
  assert.equal(call(ptr,19,[0,out+32,0,0]),0);
  assert.match(draw().pending,/texture 4 unavailable/);
  assert.equal(call(ptr,20,[0]),0);
  assert.equal(draw(),0);
  assert.equal(images.at(-1),first);

  assert.equal(call(ptr,11,[9]),0);
  assert.equal(draw(),0);
  const coarse=images.at(-1);
  assert.equal(coarse.lod,2);
  assert.equal(first.lod,0);
  assert.equal(coarse.texture,first.texture);
  assert.equal(call(ptr,11,[2]),2);
  assert.equal(draw(),0);
  assert.equal(images.at(-1),coarse);
  gpu.texture={};
  assert.equal(draw(),0);
  const replacement=images.at(-1);
  assert.equal(replacement.texture,gpu.texture);
  assert.notEqual(replacement.texture,first.texture);
  assert.equal(dev(5),0);
  assert.equal(draw(),0);
  assert.notEqual(images.at(-1).texture,replacement.texture);
  assert.equal(images.at(-1).texture,gpu.texture);
  assert.equal(images.at(-1).lod,2);
  assert.equal(new Set(images).size,4);
});

test('program strip decoder validates geometry and sends live registers and sampler bindings on retry',()=>{
  const {dev,target,put,call,get,src,dst,sampler}=stripFixture();
  const args=[5,0,0,4,0,2];
  assert.equal(dev(82,...args),invalid); // no scene
  assert.equal(dev(41),0);
  assert.match(dev(82,...args).pending,/programmable pipeline/); // missing backend
  let submissions=0,expectedAlpha=null,expectedStrip=true,expectedBlend,expectedDepth=true;
  target.drawProgrammable=packet=>{
    assert.deepEqual(packet.alphaTest,expectedAlpha);
    assert.equal(packet.depth,expectedDepth);
    if (!expectedDepth) assert.equal(packet.write,false);
    assert.equal(packet.strip,expectedStrip);
    assert.deepEqual(packet.blend,expectedBlend);
    assert.deepEqual(packet.elements,[[0,0,2,0,0,0],[0,12,1,0,5,0]]);
    assert.equal(packet.images[0].s.index,4);
    assert.equal(packet.images[0].u,'clamp-to-edge');
    if (sampler.type==='cube' || submissions===18) assert.equal(packet.images[0].image,null);
    assert.equal(packet.constants.vs.F[0],75);
    assert.deepEqual(packet.viewport,[0,0,640,480,0,1]);
    return ++submissions===1?{pending:'io',ready:Promise.resolve()}:0;
  };
  const draw=(n=2)=>dev(82,5,0,0,4,0,n);
  assert.equal(draw(3),invalid);
  target.createTexture=()=>({texture:{},upload(){},destroy(){}});
  assert.equal(dev(23,4,4,3,0,21,1,dst,0),0);
  assert.equal(dev(65,4,get(dst)),0);
  assert.equal(call(get(dst),19,[0,out+32,0,0]),0);
  assert.equal(call(get(dst),19,[2,out+40,0,0]),0);
  assert.match(draw().pending,/texture 4 unavailable/);
  assert.equal(call(get(dst),20,[0]),0);
  assert.match(draw().pending,/texture 4 unavailable/);
  assert.equal(call(get(dst),20,[2]),0);
  assert.equal(dev(69,4,1,3),0);
  put(src,75);
  assert.equal(dev(94,0,src,1),0);
  assert.equal(draw().pending,'io');
  assert.equal(draw(),0);
  assert.equal(submissions,2);
  assert.equal(dev(57,15,1),0);
  assert.equal(dev(57,24,0x164),0);
  for (let func=1;func<=8;func++) {
    assert.equal(dev(57,25,func),0);
    expectedAlpha=func===8?null:{func,reference:100};
    assert.equal(draw(),0);
  }
  assert.equal(dev(57,25,5),0);
  assert.equal(dev(57,15,0),0);
  assert.equal(draw(),0);
  assert.equal(submissions,11);
  expectedStrip=false;
  assert.equal(dev(82,4,0,0,4,0,2),invalid);
  assert.equal(dev(82,4,0,0,4,1,1),0);
  const unsupported=dev(82,3,0,0,4,0,1).pending;
  assert.match(unsupported,/topology/);
  const details=JSON.parse(unsupported.slice(unsupported.indexOf('{')));
  assert.equal(details.primitive,3);
  assert.equal(details.programmable,true);
  assert.deepEqual(details.elements,[[0,0,2,0,0,0],[0,12,1,0,5,0]]);
  assert.deepEqual(details.streams[0].slice(0,4),[0,20,0,80]);
  assert.equal(submissions,12);
  expectedStrip=true;
  assert.equal(dev(57,27,1),0);
  for (const [src,dst] of [[2,2],[5,6],[1,10],[7,8]]) {
    assert.equal(dev(57,19,src),0);
    assert.equal(dev(57,20,dst),0);
    expectedBlend={src,dst};
    assert.equal(draw(),0);
  }
  assert.equal(dev(57,171,6),0);
  assert.match(draw().pending,/blend mode/);
  assert.equal(dev(57,171,1),0);
  assert.equal(dev(57,20,11),0);
  assert.match(draw().pending,/blend mode/);
  assert.equal(submissions,16);
  assert.equal(dev(57,27,0),0);
  expectedBlend=undefined;
  sampler.type='cube';
  assert.match(draw().pending,/bound cube sampler 4 2D 4x4 format 21/);
  assert.equal(dev(65,4,0),0);
  assert.equal(draw(),0);
  assert.equal(submissions,17);
  assert.equal(dev(40,p),0);
  const depthSurface=get(p);
  assert.equal(dev(39,0),0);
  assert.match(draw().pending,/attachments/);
  assert.equal(dev(57,7,0),0);
  expectedDepth=false;
  assert.equal(draw(),0);
  assert.equal(dev(57,52,1),0);
  assert.match(draw().pending,/programmable render state/);
  assert.equal(submissions,18);
  assert.equal(dev(57,52,0),0);
  sampler.type='2d';
  assert.equal(draw(),0);
  assert.equal(submissions,19);
  assert.equal(dev(57,27,1),0);
  assert.equal(dev(57,19,5),0);
  assert.equal(dev(57,20,2),0);
  for (const [op,operation] of [[2,'subtract'],[3,'reverse-subtract'],[4,'min'],[5,'max']]) {
    assert.equal(dev(57,171,op),0);
    expectedBlend={src:op>=4?2:5,dst:2,operation};
    assert.equal(draw(),0);
  }
  assert.equal(dev(57,171,1),0);
  assert.equal(dev(57,19,11),0);
  expectedBlend={src:11,dst:2};
  assert.equal(draw(),0);
  assert.equal(dev(57,27,0),0);
  expectedBlend=undefined;
  let actual;
  target.drawProgrammable=packet=>{actual=packet;return 0;};
  for (const [bits,bias] of [[0xbe800000,-0.25],[0x3fc00000,1.5],[0,0]]) {
    assert.equal(dev(69,4,8,bits),0);
    assert.equal(draw(),0);
    assert.equal(actual.lodBias,bias!==0);
    assert.equal(actual.images[0].bias,bias);
  }
  for (const bits of [0x7fc00000,0x7f800000,0x41800000]) {
    assert.equal(dev(69,4,8,bits),0);
    assert.match(draw().pending,/programmable sampler 4/);
  }
  assert.equal(dev(69,4,8,0),0);
  assert.equal(dev(39,depthSurface),0);
  call(depthSurface,2,[]);
  // Captured at 0x6cbf07. Both values are IEEE-754 bits, not integers.
  assert.equal(dev(57,7,1),0);
  assert.equal(dev(57,175,0x3f800000),0);
  assert.equal(dev(57,195,973279855),0);
  assert.equal(draw(),0);
  assert.deepEqual(actual.rasterBias,{depthBias:8389,depthBiasSlopeScale:1});
  assert.equal(dev(57,195,973279855+0x80000000),0);
  assert.equal(draw(),0);
  assert.deepEqual(actual.rasterBias,{depthBias:-8389,depthBiasSlopeScale:1});
  assert.equal(dev(57,7,0),0);
  assert.equal(draw(),0);
  assert.equal(actual.rasterBias,undefined);
  for (const key of [175,195]) {
    assert.equal(dev(57,key,0x7fc00000),0);
    assert.match(draw().pending,/depth bias/);
    assert.equal(dev(57,key,0x80000000),0);
    assert.equal(draw(),0);
  }
  for (const key of [7,28,152,194,206]) {
    const previous=actual;
    assert.equal(dev(57,key,key===7?2:0x80000000),0);
    assert.match(draw().pending,/programmable render state/);
    assert.equal(actual,previous);
    assert.equal(dev(57,key,0),0);
    assert.equal(draw(),0);
    assert.notEqual(actual,previous);
  }
  for (const [key,val] of [[52,1],[53,1],[54,1],[55,3],[56,3],[57,0xa5],[58,0xffffffff],[59,0x0f]])
    assert.equal(dev(57,key,val),0);
  assert.equal(draw(),0);
  assert.deepEqual(actual.stencil,{fail:1,depthFail:1,pass:3,compare:3,reference:165,readMask:255,writeMask:15});
  assert.equal(actual.depth,true);
  assert.equal(actual.compare,8);
  assert.equal(actual.write,false);
  assert.equal(dev(25,4,1,0,21,1,dst,0),0);
  assert.equal(dev(65,4,get(dst)),0);
  assert.equal(draw(),0);
  assert.equal(actual.cubeMask,16);
  assert.equal(actual.images[0].s.type,'cube');
  assert.equal(sampler.type,'2d');
  assert.equal(dev(65,4,0),0);
  assert.equal(draw(),0);
  assert.equal(actual.cubeMask,0);
  assert.equal(actual.images[0].s.type,'2d');
});

test('cube render textures expose separate face/mip surfaces and share owner lifetime',()=>{
  const {dev,call,target,put,get,heap,stats,invoke}=textureFixture({cube:true});
  assert.equal(invoke(10,0,1,22,1,5,21),0);
  assert.equal(invoke(10,0,1,22,2,5,75),0x8876086a);
  assert.equal(invoke(10,0,1,22,1,5,0),0x8876086a);
  let releases=0;
  const texture={};
  target.createRenderTexture=layout=>{
    assert.equal(layout.cube,true);
    assert.equal(layout.bytes,6*4*(256**2+128**2));
    return {texture,destroy:()=>releases++};
  };
  const create=()=>dev(25,256,2,1,21,0,out+4,0);
  assert.equal(create(),0);
  const cube=get(out+4);
  assert.equal(call(cube,10,[]),5);
  assert.equal(call(cube,13,[]),2);
  assert.equal(heap.stats().used,0);
  const faces=[];
  for (let face=0;face<6;face++) for (let mip=0;mip<2;mip++) {
    assert.equal(call(cube,18,[face,mip,out+8]),0);
    const ptr=get(out+8);
    assert.equal(call(cube,18,[face,mip,out+8]),0);
    assert.equal(get(out+8),ptr);
    assert.equal(call(ptr,2,[]).eax,1);
    assert.equal(call(ptr,12,[out+16]),0);
    assert.deepEqual([get(out+40),get(out+44)],[256>>mip,256>>mip]);
    faces.push(ptr);
  }
  assert.equal(new Set(faces).size,12);
  assert.equal(dev(18,0,0,0,out+16),0);
  const clear=flags=>dev(43,0,0,flags,0x30f1d,0x3f800000,0);
  const seen=[];
  target.clear=(flags,argb,z,stencil,surface)=>{seen.push([flags,surface.face]);return 0;};
  assert.equal(dev(37,0,faces[0]),0);
  assert.match(clear(2).pending,/depth clear extent/);
  assert.equal(clear(7),0);
  assert.equal(clear(2),0);
  assert.equal(dev(37,0,faces[2]),0);
  assert.match(clear(4).pending,/depth clear extent/);
  assert.equal(clear(6),0);
  assert.equal(dev(37,0,faces[1]),0);
  assert.match(clear(7).pending,/depth clear extent/);
  assert.deepEqual(seen,[[7,0],[2,0],[6,1]]);
  assert.equal(dev(37,0,get(out+16)),0);
  call(get(out+16),2,[]);
  put(out+8,42);
  for (const args of [[6,0],[0,2]]) assert.equal(call(cube,18,[...args,out+8]),invalid);
  assert.equal(get(out+8),42);
  assert.equal(call(cube,19,[0,0,out+16,0,0]),invalid);
  assert.equal(call(cube,2,[]).eax,12);
  for (const ptr of faces) assert.equal(call(ptr,2,[]).eax,0);
  assert.equal(releases,1);
  assert.equal(stats().targetBytes,0);
});

test('managed cube locks map to disjoint faces and survive eviction',()=>{
  const {dev,call,guest,get,target,stats,invoke}=textureFixture({cube:true});
  const uploads=[];
  target.createTexture=layout=>({destroy(){},upload(mip,rect,bytes,face){
    uploads.push([face,mip,bytes[0]]);
  }});
  assert.equal(invoke(10,0,1,22,0,5,21),0);
  assert.equal(dev(25,4,2,0,21,1,out+4,0),0);
  const cube=get(out+4);
  const touched=new Set();
  for (let face=0;face<6;face++) for (let mip=0;mip<2;mip++) {
    assert.equal(call(cube,19,[face,mip,out+16,0,0]),0);
    const ptr=get(out+20);
    touched.add(ptr);
    guest[ptr]=face*2+mip;
    assert.equal(call(cube,18,[face,mip,out+12]),0);
    const surface=get(out+12);
    assert.equal(call(surface,13,[out+32,0,0]),invalid);
    assert.equal(call(surface,14,[]),0);
    assert.equal(call(surface,2,[]).eax,0);
    assert.equal(call(cube,20,[face,mip]),invalid);
  }
  assert.equal(touched.size,12);
  assert.equal(stats().cpuBytes,6*80);
  assert.equal(dev(5),0);
  assert.equal(call(cube,9,[]),0);
  const expected=Array.from({length:12},(_,i)=>[i>>1,i%2,i]);
  assert.deepEqual(uploads,[...expected,...expected]);
  assert.equal(call(cube,2,[]).eax,0);
  assert.equal(stats().cpuBytes,0);
});

test('a rejected cube upload leaves the last face locked until a successful retry',()=>{
  const {dev,call,get,target}=textureFixture({cube:true});
  let failures=1,destroyed=0;
  target.createTexture=()=>({destroy(){destroyed++;},upload(){
    if (failures) {failures--;throw Error('upload failed');}
  }});
  assert.equal(dev(25,8,0,0,21,1,out+4,0),0);
  const cube=get(out+4);
  assert.equal(call(cube,19,[5,3,p,0,0]),0);
  assert.equal(call(cube,19,[0,0,p,0,0x10]),0);
  assert.equal(call(cube,18,[5,3,p]),0);
  const surface=get(p);
  assert.equal(call(cube,20,[0,0]),0);
  assert.throws(()=>call(surface,14,[]),/upload failed/);
  assert.equal(call(cube,19,[5,3,p,0,0]),invalid);
  assert.equal(call(cube,21,[1,0]),invalid);
  assert.equal(dev(5),0);
  assert.equal(destroyed,0);
  assert.equal(call(cube,20,[5,3]),0);
  assert.equal(call(cube,21,[1,0]),0);
  assert.equal(dev(5),0);
  assert.equal(destroyed,1);
});

test('StretchRect resolves the full 4x back buffer into the scene texture',()=>{
  const {attach,target,create,dev,call,get,put}=fixture();
  const texture={},resolved=[];
  target.createRenderTexture=()=>({texture,destroy(){}});
  target.resolveBackBuffer=view=>{resolved.push(view.texture);return 0;};
  attach(target);
  put(p+16,4);
  assert.equal(create(),0);
  assert.equal(dev(18,0,0,0,out+4),0);
  assert.equal(dev(23,640,480,1,1,21,0,out+8,0),0);
  assert.equal(call(get(out+8),18,[0,out+12]),0);
  const src=get(out+4),dst=get(out+12);
  assert.equal(dev(34,src,0,dst,0,0),0);
  [0,0,640,480].forEach((v,i)=>put(p+i*4,v));
  assert.equal(dev(34,src,p,dst,p,1),0);
  put(p,2);
  assert.match(dev(34,src,p,dst,0,0).pending,/StretchRect/);
  assert.match(dev(34,dst,0,src,0,0).pending,/StretchRect/);
  assert.deepEqual(resolved,[texture,texture]);
});

test('MSAA world uses a larger single-sample depth surface for small offscreen targets',()=>{
  const {attach,target,create,dev,call,get,put}=fixture();
  const samples=[];
  target.createDepthSurface=(width,height,count)=>{
    samples.push(count);
    return {width,height,destroy(){}};
  };
  target.bindDepthSurface=()=>{};
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  attach(target);
  put(p+16,4);
  assert.equal(create(),0);
  assert.equal(dev(29,640,480,75,4,0,1,out+4,0),0);
  assert.equal(dev(29,640,480,75,0,0,1,out+8,0),0);
  assert.deepEqual(samples,[4,1]);
  const clear=flags=>dev(43,0,0,flags,0,0x3f800000,0);
  assert.equal(dev(39,get(out+4)),0);
  assert.equal(clear(7),0);
  assert.equal(dev(39,get(out+8)),0);
  assert.match(clear(7).pending,/depth clear extent/);
  assert.equal(dev(23,256,256,1,1,21,0,out+12,0),0);
  assert.equal(call(get(out+12),18,[0,out+16]),0);
  assert.equal(dev(37,0,get(out+16)),0);
  assert.match(clear(2).pending,/depth clear extent/);
  assert.equal(clear(7),0);
  assert.equal(clear(2),0);
  assert.equal(dev(39,get(out+4)),0);
  assert.match(clear(7).pending,/depth clear extent/);
});

test('explicit D24S8 surface retries, follows RT extent and retains a single binding reference',()=>{
  const {dev,call,get,put,target}=textureFixture();
  const depthOut=out+32;
  const create=(format=75,samples=0)=>dev(29,256,256,format,samples,0,1,depthOut,0);
  const clear=()=>dev(43,0,0,6,0,0x3f800000,0);
  let destroyed=0;
  const gpu={destroy(){destroyed++;}},binds=[];
  target.bindDepthSurface=next=>binds.push(next);
  target.createDepthSurface=()=>({pending:'io',ready:Promise.resolve()});
  put(depthOut,42);
  assert.equal(create(21),invalid);
  assert.equal(create(75,1),invalid);
  assert.equal(create().pending,'io');
  target.createDepthSurface=()=>null;
  assert.equal(create(),0x8876017c);
  assert.equal(get(depthOut),42);
  target.createDepthSurface=(w,h)=>{assert.deepEqual([w,h],[256,256]);return gpu;};
  assert.equal(create(),0);
  const depth=get(depthOut);
  assert.equal(dev(16,p),invalid);
  assert.equal(call(depth,12,[out+64]),0);
  assert.deepEqual(Array.from({length:8},(_,i)=>get(out+64+4*i)),[75,1,2,0,0,0,256,256]);
  assert.equal(call(depth,13,[out+64,0,0]),invalid);
  assert.equal(dev(40,out+4),0);
  const main=get(out+4);
  assert.equal(dev(39,depth),0);
  assert.equal(dev(39,depth),0);
  assert.equal(dev(40,out+8),0);
  assert.equal(get(out+8),depth);
  assert.equal(call(depth,2,[]).eax,2);
  assert.equal(call(depth,2,[]).eax,1);
  assert.match(clear().pending,/depth clear extent/);
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  assert.equal(dev(23,256,256,1,1,21,0,out+12,0),0);
  const tex=get(out+12);
  assert.equal(call(tex,18,[0,out+16]),0);
  assert.equal(dev(37,0,get(out+16)),0);
  assert.equal(clear(),0);
  assert.equal(destroyed,0);
  assert.equal(dev(39,main),0);
  assert.deepEqual(binds,[gpu,undefined]);
  assert.equal(destroyed,1);
  assert.equal(dev(39,depth),invalid);
  assert.match(clear().pending,/depth clear extent/);
  assert.equal(dev(18,0,0,0,out+20),0);
  assert.equal(dev(37,0,get(out+20)),0);
  call(get(out+20),2,[]);
  call(main,2,[]);
  call(get(out+16),2,[]);
  call(tex,2,[]);
  assert.equal(dev(16,p),0);
});

test('system memory readback publishes once on the owning retry and shares the guest lock',async()=>{
  const {dev,call,get,put,guest,heap,target}=textureFixture();
  const desc=out+64,base=heap.stats().used;
  const create=(w=5,h=3,fmt=22,pool=2)=>dev(36,w,h,fmt,pool,out+4,0);
  put(out+4,42);
  assert.equal(create(0),invalid);
  assert.equal(create(5,3,21),invalid);
  assert.equal(create(5,3,22,1),invalid);
  assert.equal(create(256,256),0x8876017c);
  assert.equal(get(out+4),42);
  assert.equal(create(),0);
  const dst=get(out+4);
  assert.equal(call(dst,12,[desc]),0);
  assert.deepEqual(Array.from({length:8},(_,i)=>get(desc+4*i)),[22,1,0,2,0,0,5,3]);
  const lock=()=>call(dst,13,[desc,0,0x800]);
  assert.equal(lock(),0);
  assert.equal(get(desc),20);
  const pixels=get(desc+4);
  assert.equal(lock(),invalid);
  put(pixels,42);
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  assert.equal(dev(23,10,6,2,1,22,0,out+8,0),0);
  const texture=get(out+8);
  assert.equal(call(texture,18,[0,out+12]),0);
  assert.equal(call(texture,18,[1,out+16]),0);
  const big=get(out+12),src=get(out+16);
  const copy=()=>dev(32,src,dst);
  assert.equal(copy(),invalid);
  assert.equal(call(dst,14,[]),0);
  assert.equal(call(dst,14,[]),invalid);
  assert.equal(dev(32,big,dst),invalid);
  assert.equal(dev(32,src,big),invalid);
  let calls=0;
  const data=Uint8Array.from({length:60},(_,i)=>i+1);
  target.readTarget=async view=>{
    calls++;
    assert.equal(view.mip,1);
    return data;
  };
  const pending=copy();
  assert.equal(pending.pending,'io');
  assert.equal(copy().ready,pending.ready);
  assert.equal(call(get(out),32,[src,dst],2),invalid);
  assert.equal(lock(),invalid);
  await pending.ready;
  assert.equal(get(pixels),42);
  assert.equal(copy(),0);
  assert.equal(calls,1);
  assert.equal(lock(),0);
  assert.equal(get(desc+4),pixels);
  assert.deepEqual(guest.slice(pixels,pixels+60),data);
  assert.equal(call(dst,14,[]),0);
  target.readTarget=async()=>data.slice(1);
  await copy().ready;
  assert.equal(copy(),invalid);
  assert.deepEqual(guest.slice(pixels,pixels+60),data);
  const late=copy();
  assert.equal(call(dst,2,[]).eax,0);
  assert.equal(create(),0);
  const other=get(out+4);
  await late.ready;
  assert.equal(call(other,13,[desc,0,0]),0);
  assert.equal(get(desc+4),pixels);
  assert.equal(get(pixels),0);
  assert.equal(call(other,14,[]),0);
  for (const ptr of [other,big,src,texture]) assert.equal(call(ptr,2,[]).eax,0);
  assert.equal(heap.stats().used,base);
  assert.equal(dev(2).eax,0);
});

test('0x142 places packed color at 12 and UV at 16 without reading a normal',()=>{
  const {dev,call,get,target,guest}=bufferFixture();
  const dst=out+4;
  assert.equal(dev(89,0x142),0);
  assert.equal(dev(90,dst),0);
  assert.equal(get(dst),0x142);
  assert.equal(dev(88,dst),0);
  const declaration=get(dst);
  assert.equal(call(declaration,4,[p+80,dst]),0);
  assert.equal(get(dst),4);
  assert.deepEqual([...guest.slice(p+80,p+112)],[
    0,0,0,0,2,0,0,0, 0,0,12,0,4,0,10,0, 0,0,16,0,1,0,5,0, 255,0,0,0,17,0,0,0]);
  assert.equal(dev(26,96,8,0x142,0,out+8,0),0);
  assert.equal(dev(27,12,0,101,1,out+12,0),0);
  assert.equal(dev(100,0,get(out+8),0,24),0);
  assert.equal(dev(104,get(out+12)),0);
  for (const [key,value] of [[1,2],[2,0],[5,0]]) assert.equal(dev(67,0,key,value),0);
  let packet;
  target.drawIndexed=p=>{packet=p;return 0;};
  assert.equal(dev(41),0);
  const draw=()=>dev(82,4,0,0,4,0,2);
  assert.equal(dev(57,137,0),0);
  assert.equal(draw(),0);
  assert.equal(packet.colorOnly,true);
  assert.equal(packet.lighting,undefined);
  assert.equal(dev(57,137,1),0);
  assert.equal(dev(57,147,1),0);
  assert.equal(draw(),0);
  assert.deepEqual([...packet.lighting.normal],Array(12).fill(0));
  assert.equal(dev(100,0,get(out+8),0,20),0);
  assert.match(draw().pending,/stride/);
  assert.equal(dev(42),0);
});

test('smaller 2D render targets require all three clear bits on every rebind',()=>{
  const {dev,call,get,target}=textureFixture();
  const seen=[];
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  target.clear=(flags,argb,z,stencil,surface)=>{
    seen.push([flags,surface.width,surface.height]);
    return 0;
  };
  assert.equal(dev(18,0,0,0,out+24),0);
  const main=get(out+24);
  const clear=flags=>dev(43,0,0,flags,0x223129,0x3f800000,0);
  for (const [w,h] of [[320,240],[256,256],[1024,256]]) {
    assert.equal(dev(23,w,h,1,1,21,0,out+4,0),0);
    const tex=get(out+4);
    assert.equal(call(tex,18,[0,out+8]),0);
    const rt=get(out+8);
    assert.equal(dev(37,0,rt),0);
    for (const flags of [2,4,6]) assert.match(clear(flags).pending,/depth clear extent/);
    if (w>640) assert.match(clear(7).pending,/depth clear extent/);
    else {
      assert.equal(clear(7),0);
      assert.equal(clear(2),0);
      assert.deepEqual(seen.at(-1),[2,w,h]);
    }
    assert.equal(dev(37,0,main),0);
    assert.equal(dev(37,0,rt),0);
    assert.match(clear(2).pending,/depth clear extent/);
    assert.equal(dev(37,0,main),0);
    call(rt,2,[]);
    call(tex,2,[]);
  }
  call(main,2,[]);
});

test('exterior L8 creation and locks keep a one-byte texel and padded rows',()=>{
  const {texture,dev,call,guest,get,uploads}=textureFixture();
  for (const [w,h,pitch] of [[64,64,64],[7,3,8]]) {
    assert.equal(texture(w,h,1,50),0);
    const tex=get(out+4);
    assert.equal(call(tex,17,[0,p]),0);
    assert.equal(get(p),50);
    assert.equal(call(tex,19,[0,p,0,0]),0);
    assert.equal(get(p),pitch);
    guest.fill(127,get(p+4),get(p+4)+pitch*h);
    assert.equal(call(tex,20,[0]),0);
    const upload=uploads.at(-1);
    assert.equal(upload.rect.rowBytes,w);
    assert.equal(upload.bytes.length,pitch*(h-1)+w);
    assert.equal(upload.bytes.at(-1),127);
    assert.equal(call(tex,2,[]).eax,0);
  }
  assert.equal(dev(23,64,64,1,1,50,0,out+4,0),invalid);
});

test('occlusion query probe and creation agree when no sample counts are available',()=>{
  const {attach,target,create,dev,put,get,call}=fixture();
  attach(target);
  assert.equal(create(),0);
  const result=out+8;
  put(result,0xdeadbeef);
  put(result+4,0xaaaaaaaa);
  assert.equal(dev(118,9,0),0x8876086a);
  assert.equal(dev(118,9,1),invalid);
  assert.equal(call(get(out),118,[9,result],1,{start:result+3,end:result+12}),invalid);
  assert.equal(get(result),0xdeadbeef);
  assert.equal(dev(118,9,result),0x8876086a);
  assert.equal(get(result),0);
  assert.equal(get(result+4),0xaaaaaaaa);
  assert.equal(dev(118,8,0).pending,'unimplemented COM method');
});

test('a color-only offscreen strip never inherits the main depth surface',()=>{
  const {dev,call,get,target}=bufferFixture();
  let packet;
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  target.drawIndexed=value=>{packet=value;return 0;};
  assert.equal(dev(26,128,8,0x112,0,out+4,0),0);
  assert.equal(dev(27,8,0,101,1,out+8,0),0);
  assert.equal(dev(100,0,get(out+4),0,32),0);
  assert.equal(dev(104,get(out+8)),0);
  assert.equal(dev(89,0x112),0);
  assert.equal(dev(23,256,256,1,1,21,0,out+12,0),0);
  assert.equal(call(get(out+12),18,[0,out+16]),0);
  assert.equal(dev(40,out+20),0);
  const depth=get(out+20);
  assert.equal(dev(39,0),0);
  assert.equal(dev(37,0,get(out+16)),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,5,0,0,4,0,2);
  assert.equal(draw(),0);
  assert.equal(packet.depth,false);
  assert.equal(packet.write,false);
  assert.equal(dev(39,depth),0);
  assert.match(draw().pending,/depth draw extent/);
  assert.equal(dev(43,0,0,7,0,0x3f800000,0),0);
  assert.equal(draw(),0);
  assert.equal(packet.depth,true);
  assert.equal(packet.write,true);
});

test('fullscreen gamma round-trips all channels and rejects bad swap chains and spans',()=>{
  const {attach,target,guest,create,dev,invoke,get,call}=fixture();
  const calls=[];
  target.setGammaRamp=ramp=>calls.push(ramp.slice());
  attach(target);
  assert.equal(invoke(14,0,1,p+128),0);
  assert.ok(get(p+128+12)&0x20000);
  assert.equal(create(),0);
  const at=0x10000;
  const words=new Uint16Array(guest.buffer,at,768);
  assert.equal(dev(22,0,at),0);
  assert.deepEqual(words,Uint16Array.from({length:768},(_,i)=>(i%256)*257));
  words[20]=1;
  words[256+20]=200;
  words[512+20]=300;
  const expected=words.slice();
  assert.equal(dev(21,0,1,at),0);
  words.fill(0);
  assert.equal(dev(21,1,0,at),invalid);
  assert.equal(dev(21,0,2,at),invalid);
  assert.equal(dev(21,0,0,0x4fa01),invalid);
  assert.equal(call(get(out),22,[0,at],1,{start:at+1535,end:at+1543}),invalid);
  assert.ok(words.every(n=>!n));
  assert.equal(dev(22,0,at),0);
  assert.deepEqual(words,expected);
  assert.deepEqual(calls,[expected]);
});

test('live display change publishes dimensions only after successful allocation',async()=>{
  const {attach,target,create,dev,get}=fixture();
  attach(target);
  assert.equal(create(),0);
  const mode=()=>{
    assert.equal(dev(8,0,out+4),0);
    return [get(out+4),get(out+8)];
  };
  await assert.rejects(target.setOutputSize(800,768),/invalid/);
  target.resize=()=>invalid;
  await assert.rejects(target.setOutputSize(800,600),/failed/);
  assert.deepEqual(mode(),[640,480]);
  let ready;
  target.resize=()=>({ready:new Promise(resolve=>{ready=resolve;})});
  const change=target.setOutputSize(1024,768);
  assert.deepEqual(mode(),[640,480]);
  target.resize=()=>0;
  ready();
  await change;
  assert.deepEqual(mode(),[1024,768]);
});

test('only word-aligned dynamic NOOVERWRITE locks allow upload without submission',()=>{
  const {dev,call,get,target}=bufferFixture();
  const writes=[];
  target.createBuffer=()=>({upload:(at,data,append)=>writes.push([at,data.length,append]),destroy(){}});
  assert.equal(dev(27,32,0x208,101,0,out+4,0),0);
  const ib=get(out+4);
  for (const [at,size,flags] of [[0,4,0x2000],[4,8,0x1000],[12,2,0x1000],[14,6,0x1000],[20,4,0]]) {
    assert.equal(call(ib,11,[at,size,out+8,flags]),0);
    assert.equal(call(ib,12,[]),0);
  }
  assert.deepEqual(writes,[[0,4,false],[4,8,true],[12,4,false],[12,8,false],[20,4,false]]);
  assert.equal(call(ib,2,[]).eax,0);
});

test('R32F shadow pass after character creation has no implicit depth writes',()=>{
  const {dev,call,get,target,dst}=stripFixture();
  let packet;
  target.createRenderTexture=()=>({texture:{},destroy(){}});
  target.drawProgrammable=p=>{packet=p;return 0;};
  assert.equal(dev(23,1024,1024,1,1,114,0,dst,0),0);
  assert.equal(call(get(dst),18,[0,dst+4]),0);
  assert.equal(dev(39,0),0);
  assert.equal(dev(37,0,get(dst+4)),0);
  assert.equal(dev(41),0);
  const draw=()=>dev(82,5,0,0,4,0,2);
  assert.equal(draw(),0);
  assert.equal(packet.color.format,114);
  assert.equal(packet.depth,false);
  assert.equal(packet.write,false);
  assert.equal(dev(57,52,1),0);
  assert.match(draw().pending,/stencil/);
});
