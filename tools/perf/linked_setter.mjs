import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000,globalPtr=0xae7144;
function instance(enabled) {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),regs=new Uint32Array(m,w.regs(),16);
  const page=new Uint8Array(m,w.guest()+base,4096);
  const globalPage=new Uint8Array(m,w.guest()+globalPtr-64,128);
  const dirty=new Uint32Array(m,w.dirty(),4),view=new DataView(m,w.guest());
  const put=(p,x)=>view.setUint32(p,x,true);
  w.route_select(+enabled);
  function init({length=10,changed=-1,offset=0,watch=0,alias='',cycle=false,trap='',other=false}={}) {
    w.reset(watch);cpu.fill(0x5a);page.fill(0xa7);globalPage.fill(0xcd);
    const sp=alias==='global'?globalPtr+28:base+1024+offset;
    const obj=alias==='object'?sp-12:base+128+offset;
    const vt=alias==='vtable'?sp-0x68:base+2048+offset;
    const head=alias==='node'?sp-28:base+2304+offset;
    put(globalPtr,obj);put(obj,trap==='vtable'?0x40000000:vt);
    put(vt+0x64,other?0x456789:0x6dfe40);
    for(let i=0;i<length;i++) {
      const node=head+16*i;
      const key=alias==='slot'?(sp-8-obj-0x120)/8:i%13;
      const value=0xabcdef00+key;
      put(obj+0x120+8*key,value);
      put(node,trap==='index'&&i===2?0x8000000:key);
      put(node+4,i===changed?value+1:value);
      put(node+8,trap==='node'&&i===1?0x40000000:i+1<length?node+16:cycle?head:0);
    }
    regs.set([0x44332211,0x100,0x891,0x12345678,sp,0xff00ff00,head,0x76543210,0x6d7510]);
  }
  function step(n) {
    const saved=w.__stack_pointer.value;
    let left;
    try {left=w.probe(1,n)>>>0;}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      left='trap';
      w.__stack_pointer.value=saved;
    }
    return [left,w.last(),w.watch(),dirty.slice(),cpu.slice(),page.slice(),globalPage.slice()];
  }
  return {init,step,w,regs};
}
const engines=[instance(false),instance(true)];
let checks=0,matched=0,traps=0;
function compare(input,budgets,expected=null) {
  for(const n of budgets) {
    const [old,fast]=engines.map(e=>{e.init(input);return e.step(n);});
    assert.deepEqual(fast,old,JSON.stringify({input,n}));
    const candidate=engines[1].w;
    assert.equal(engines[0].w.linked_nodes(),0);
    assert.ok(candidate.linked_hits()<=candidate.linked_attempts());
    assert.ok(candidate.linked_nodes()*5<=n);
    if(expected!==null)assert.equal(candidate.linked_nodes(),expected(n),JSON.stringify({input,n}));
    matched+=candidate.linked_nodes();checks++;
    traps+=old[0]==='trap';
  }
}
for(const length of [1,2,3,8,10,31,32,33,63]) {
  const budgets=[...new Set([0,1,2,3,4,5,6,7,9,10,11,5*length-1,5*length,5*length+1,0xffffffff])];
  for(let offset=0;offset<4;offset++) for(const changed of [-1,0,length>>1,length-1])
    compare({length,changed,offset},budgets,n=>Math.min(changed<0?length:changed,Math.floor(n/5)));
}
for(const watch of [1,2,4,7,8,15]) compare({watch},[1,5,15,50],()=>0);
for(const alias of ['global','object','vtable','node','slot'])
  compare({alias,length:1},[1,2,3,4,5],()=>0);
compare({cycle:true,length:3},[4,5,32,159,160,161,319,320,321,1003],n=>Math.floor(n/5));
compare({other:true},[4,5,50],()=>0);
for(const trap of ['vtable','index','node']) compare({trap},[5,10,11,12,13,14,15,50]);
assert.ok(traps && matched);
console.log({checks,matched,traps});
if(process.argv.includes('--bench')) {
  for(const input of [{length:1},{length:10},{length:10,changed:0},{length:10,changed:6}]) {
    const rounds=20000,times=[[],[]];
    for(let k=0;k<21;k++)for(let j=0;j<2;j++){
      const i=(k+j)%2,e=engines[i];
      e.init(input);
      const start=performance.now();
      e.w.probe(rounds,input.length*5);
      const ns=(performance.now()-start)*1e6/rounds;
      assert.equal(e.w.linked_nodes(),i*rounds*(input.changed??input.length));
      if(k>=6)times[i].push(ns);
    }
    console.log(input,times.map(a=>a.sort((a,b)=>a-b)[7]));
  }
}
