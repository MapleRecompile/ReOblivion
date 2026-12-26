import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';

function setup(profile) {
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout), d3d=direct3D(api,profile,new Map([[0x65000000,{}]]));
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider,d3d.provider]);
  api.bind(table);
  assert.equal(d3d.provider.call('Direct3DCreate9',[31]),0);
  const ptr=d3d.provider.call('Direct3DCreate9',[32]);
  const call=(ptr,index,args,thread=1,frame)=>{
    const row=table.find(x=>x.stubVA===api.get(api.get(ptr)+index*4));
    assert.equal(row.stackWords,args.length+1);
    return api.provider.call(row.name,[ptr,...args],thread,frame);
  };
  return {guest,api,invoke:(index,...args)=>call(ptr,index,args),ptr,call,attach:d3d.attach};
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
  assert.equal(invoke(10,0,1,22,0,3,0x31545844),0);
  assert.equal(setup().invoke(10,0,1,22,0,3,0x31545844),0x8876086a);
  assert.equal(invoke(10,0,1,22,2,1,75),0);
  assert.equal(invoke(12,0,1,22,21,80),0);
  assert.equal(invoke(12,0,1,22,21,77),0x8876086a);
  api.put(p,42);
  assert.equal(invoke(11,0,1,21,1,4,p),0x8876086a);
  assert.equal(api.get(p),42);
  assert.equal(invoke(11,0,1,21,1,0,p),0);
  assert.equal(api.get(p),1);
});

const hwnd=0x65000000, p=0x11000,out=0x12000,invalid=0x8876086c;
function fixture() {
  const root=setup(), {api,invoke,call,ptr}=root;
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
  put(p+16,4);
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
