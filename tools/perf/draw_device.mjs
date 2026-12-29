// Replay the recorded outdoor sampler counts through actual D3D9 COM frames.
// Synthetic textures and declarations, no GPU submissions or game files.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

const [base='.',candidate='.']=process.argv.slice(2).filter(x=>!x.startsWith('--'));
const order=process.argv.includes('--reverse')?[1,0]:[0,1];
const trace=JSON.parse(await readFile(new URL('../../tests/perf/fixtures/program_walk.json',import.meta.url)));
const slots=Math.max(...trace.samplers);
const samples=trace.runs.reduce((n,[id,count])=>n+trace.samplers[id]*count,0);
const updates=process.argv.includes('--updates');
const split=process.argv.includes('--split');
const counts={};
if (updates) {
  const path='../../reports/tes4-1.0.228-cb6aa2fb/walk-steady.json';
  const {calls}=JSON.parse(await readFile(new URL(path,import.meta.url)));
  const count=id=>calls.top.find(x=>x.name.startsWith('@com!IDirect3DDevice9#'+id+'.')).count;
  for (const id of [94,109,65,69]) counts[id]=Math.floor(trace.draws*count(id)/count(82));
}
const rounds=13;
async function prepare(path,mode) {
  const load=name=>import(pathToFileURL(resolve(path,'web/host/'+name+'.mjs')));
  const {guestCom}=await load('com'),{direct3D}=await load('d3d9'),{dynamicImports}=await load('modules');
  const guest=new Uint8Array(2<<20);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const com=guestCom(guest,layout),{get,put}=com;
  let next=0x90000;
  const reserve=n=>{
    const ptr=next;
    next+=n;
    assert.ok(next<=guest.length);
    return {ptr,dispose(){}};
  };
  const hwnd=0x65000000,p=0x11000,out=0x12000;
  const device=direct3D(com,{cube:true},new Map([[hwnd,{}]]),reserve);
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[com.provider,device.provider]);
  com.bind(table);
  const method=(receiver,index)=>table.find(i=>i.stubVA===get(get(receiver)+index*4));
  function setup(receiver,index,...args) {
    const slot=method(receiver,index);
    assert.equal(slot.stackWords,args.length+1);
    assert.equal(com.provider.call(slot.name,[receiver,...args],1),0,slot.name);
  }
  let serial=0,samplers=[],draws,images,sum;
  const inputs=split?[{usage:0,usageIndex:0},{usage:5,usageIndex:0}]:undefined;
  device.attach({resize:()=>0,clear:()=>0,present:()=>0,lost:()=>false,close(){},
    createTexture:()=>({texture:{id:++serial},upload(){},destroy(){}}),
    createBuffer:()=>({upload(){},destroy(){}}),
    shaders:{prepare:()=>({result:{reflection:split?{samplers,inputs}:{samplers}}})},
    drawProgrammable(packet) {
      if (split && (packet.streams?.length!==2 || packet.streams[0].slot!==2 ||
          packet.streams[1].slot!==6)) throw Error('unexpected vertex streams');
      draws++;
      images+=packet.images.length;
      for (const {image} of packet.images) if (image)
        sum+=image.texture.id+image.layout.levels.length+image.lod;
      return 0;
    }});
  const root=device.provider.call('Direct3DCreate9',[32]);
  [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+i*4,v));
  setup(root,16,0,1,hwnd,0x54,p,out);
  const dev=get(out);
  const command=(index,...args)=>setup(dev,index,...args);
  // Replay the same position/UV semantics using two out-of-order slots.
  // The outdoor trace supplies sampler ordering only, not vertex layouts.
  guest.set(split?[6,0,0,0,2,0,0,0,2,0,0,0,1,0,5,0,255,0,0,0,17,0,0,0]:
    [0,0,0,0,2,0,0,0,0,0,12,0,1,0,5,0,255,0,0,0,17,0,0,0],p);
  command(86,p,out);
  command(87,get(out));
  command(26,80,520,0,0,out,0);
  if (split) {
    command(100,2,get(out),0,8);
    command(26,80,520,0,0,out,0);
    command(100,6,get(out),0,12);
  } else command(100,0,get(out),0,20);
  command(27,12,0,101,1,out,0);
  command(104,get(out));
  const count=mode==='single'?1:7,cube=mode==='cube',textures=[];
  if (mode!=='empty') for (let i=0;i<slots;i++) {
    if (cube && !i) command(25,64,count,0,21,1,out,0);
    else command(23,64,64,count,0,21,1,out,0);
    const tex=get(out);
    textures.push(tex);
    if (mode==='touched') for (let j=0;j<count;j++) {
      setup(tex,19,j,p,0,0);
      setup(tex,20,j);
    }
    command(65,i,tex);
  }
  put(p,0xfffe0200);
  put(p+4,0xffff);
  command(91,p,out);
  command(92,get(out));
  put(p,0xffff0200);
  const shaders=trace.samplers.map(n=>{
    samplers=Array.from({length:n},(_,index)=>({index,type:cube && !index?'cube':'2d'}));
    command(106,p,out);
    return get(out);
  });
  command(41);
  // Prepare once outside timing. Each invocation still validates the receiver,
  // reads the complete argument list and enters the normal device method.
  let stack=0x13000;
  function frame(index,...args) {
    const slot=method(dev,index),call=com.provider.bindFrame(slot.name);
    assert.equal(slot.stackWords,args.length+1);
    const at=stack;
    stack+=4*(1+slot.stackWords);
    put(at+4,dev);
    args.forEach((v,i)=>put(at+8+i*4,v));
    const span={start:at,end:stack};
    return ()=>{
      if (call(dev,1,span,get)!==0) throw Error(slot.name);
    };
  }
  const draw=frame(82,4,0,0,4,0,2);
  const runs=trace.runs.map(([id,n])=>({set:frame(107,shaders[id]),n}));
  const commands=[],constants=mode==='constants'||mode==='combined';
  const states=mode==='states'||mode==='combined';
  const src=p+129;
  if (updates) {
    // Use the outdoor method frequencies. Ordering, addresses and state
    // changes are synthetic. Space updates evenly between recorded draws.
    const groups=[];
    function add(id,frames) {groups.push({frames,total:counts[id],cursor:0});}
    if (constants) {
      for (let i=0;i<16;i++) put(src+4*i,0x7f800001+i);
      add(94,Array.from({length:25},(_,i)=>frame(94,4*i,src,i===0?3:i<=5?4:1)));
      add(109,Array.from({length:11},(_,i)=>frame(109,i,src,1)));
    }
    if (states) {
      add(65,textures.map((tex,i)=>frame(65,i,tex)));
      add(69,[1,2].flatMap(filter=>textures.map((_,i)=>frame(69,i,5,filter))));
    }
    let index=0;
    for (const {set,n} of runs) {
      commands.push(set);
      for (let i=0;i<n;i++) {
        index++;
        for (const g of groups) {
          const end=Math.floor(index*g.total/trace.draws);
          while (g.cursor<end) commands.push(g.frames[g.cursor++%g.frames.length]);
        }
        commands.push(draw);
      }
    }
    for (const {cursor,total} of groups) assert.equal(cursor,total);
  }
  const checksum=mode==='empty'?0:trace.runs.reduce((sum,[id,n])=>{
    const m=trace.samplers[id];
    return sum+n*m*(count+(m+1)/2);
  },0);
  let round=0;
  return ()=>{
    draws=images=sum=0;
    const before=process.threadCpuUsage(),start=performance.now();
    if (updates) {
      for (const invoke of commands) invoke();
    } else for (const {set,n} of runs) {
      set();
      for (let i=0;i<n;i++) draw();
    }
    const wall=performance.now()-start,{user,system}=process.threadCpuUsage(before);
    assert.deepEqual([draws,images,sum],[trace.draws,samples,checksum]);
    round++;
    if (states) assert.equal(device.stateStats().writes,counts[69]*round);
    if (constants) for (const [slot,start,n] of [[95,0,3],[95,20,4],[95,96,1],[110,10,1]]) {
      guest.fill(0,out,out+n*16);
      command(slot,start,out,n);
      assert.deepEqual(guest.subarray(out,out+n*16),guest.subarray(src,src+n*16));
    }
    return {cpu:(user+system)/1000,wall};
  };
}

const median=a=>a.sort((x,y)=>x-y)[a.length>>1];
const timings={},fixtures=[];
for (const mode of updates?['control','constants','states','combined']:['empty','single','chain','touched','cube']) {
  const run=[];
  for (const i of order) run[i]=await prepare(i?candidate:base,mode);
  fixtures.push({mode,run,pairs:[]});
}
// Exercise all image and level shapes before timing any one of them.
for (let r=-4;r<rounds;r++) {
  for (const {run,pairs} of fixtures) {
    const pair=[];
    for (const i of r%2?order.toReversed():order) pair[i]=run[i]();
    if (r>=0) pairs.push(pair);
  }
}
for (const {mode,pairs} of fixtures) {
  timings[mode]=Object.fromEntries(['cpu','wall'].map(key=>[key,{
    ms:[0,1].map(i=>median(pairs.map(pair=>pair[i][key]))),
    ratio:median(pairs.map(([a,b])=>b[key]/a[key]))
  }]));
}
console.log(JSON.stringify({rounds,draws:trace.draws,samples,counts,split,timings}));
