import assert from 'node:assert/strict';
import test from 'node:test';
import {deviceFixture} from './batch_device.mjs';
import {fixture,sp} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const src=0x13001,dst=0x15003,owner=0x20001,table=0x21003,items=0x22000;
const site=[0,0x933ac4,0x933af8],slot=[0,94,109];

test('consecutive shader uploads match the original compiled blocks at every poll boundary',
  {skip:!root || !build?'run tools.perf.constant_resume':false},async()=>{
  const create=await fixture(root,build);
  async function setup(on) {
    const ctx=await create(true);
    const {w,rt,regs,cpu,put}=ctx;
    const {display,device,table:vt,dev,issue}=deviceFixture(ctx,{locked:true});
    const hooks=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),8);
    rt.resumeMode(on);
    assert.equal(rt.resumeCount(0),0);
    function bank(index) {
      issue(index,0,dst,16);
      return rt.guest.slice(dst,dst+256);
    }
    function run({first=1,stage=2,budget=65536,limit=2,offset=0,bad}) {
      const stack=sp+offset;
      hooks.fill(0);
      display.offline=bad==='lost';
      rt.guest.fill(0,sp-64,sp+160);
      for(let i=0;i<64;i++) put(src+4*i,(i&1)?0x7f801011+i:0x80000000+i);
      put(owner+16,table);
      rt.view.setUint16(owner+22,32,true);
      put(owner+40,device);
      for(let i=0;i<32;i++) {
        const item=items+i*64+offset;
        put(table+4*i,item);
        put(item+8,1);put(item+20,0x10000001);
        put(item+24,i%2?stage:3-stage);
        put(item+28,i%16);put(item+32,1);put(item+48,src+16*(i%16));
      }
      const item=items+64+offset;
      if(bad==='alias') put(item+48,stack-20);
      if(bad==='badSource') put(item+48,0x40000001);
      if(bad==='badCount') put(item+32,400);
      if(bad==='badSlot') put(item+28,999);
      if(bad==='wrongDevice') {put(owner+40,items-8);put(items-8,vt);}
      if(bad==='frame') hooks[3]=1;
      if(bad==='overlap') {put(owner+16,stack+60);put(stack+64,item);}
      if(bad==='watch') hooks.set([src,4]);
      if(bad==='dirty') hooks[2]=1;
      if(bad==='redirect') {
        put(owner+40,items-8);put(items-8,items+4096);
        put(items+4096+slot[stage]*4,dev(slot[3-stage])[0]);
      }
      const [stub,...args]=dev(slot[first],0,src,1);
      regs.set([items,device,0,0x55,stack-20,0x11,owner,0x1234,stub]);
      new Uint32Array(w.memory.buffer,w.last_address(),1)[0]=bad==='site'?0:site[first];
      const pc=first===1?0x933ae5:0x933b19;
      [pc,...args].forEach((v,i)=>put(stack-20+i*4,v));
      const before=rt.resumeCount(0),progress={};
      let result;
      if(bad==='exception') {
        let reads=0;
        Object.defineProperty(display,'offline',{configurable:true,get(){
          if(++reads===2) throw Error('device callback failed');
          return false;
        }});
        assert.throws(()=>rt.pollBatch(limit,budget,progress),/device callback failed/);
        Object.defineProperty(display,'offline',{configurable:true,value:false,writable:true});
        assert.equal(progress.count,2);
      } else result=rt.pollBatch(limit,budget,progress);
      const snap={result,progress,cpu:cpu.slice(),stack:rt.guest.slice(sp-64,sp+160),
        stop:w.stop_reason(),last:w.last(),calls:rt.stats().calls,threads:rt.stats().threads};
      const hits=rt.resumeCount(0)-before;
      hooks.fill(0);
      display.offline=false;
      return {snap:{...snap,vs:bank(95),ps:bank(110)},hits};
    }
    return run;
  }
  const a=await setup(false),b=await setup(true);
  let checks=0,hits=0;
  function compare(args,expected) {
    const left=a(args),right=b(args),key=JSON.stringify(args);
    assert.deepEqual(right.snap,left.snap,key);
    assert.equal(left.hits,0,key);
    assert.equal(right.hits,expected,key);
    checks++;hits+=right.hits;
  }
  for(const first of [1,2]) for(const stage of [1,2]) for(let offset=0;offset<4;offset++) {
    const base={first,stage,offset};
    for(let budget=1;budget<=13;budget++) compare({...base,budget},+(budget>=10+stage));
    for(const limit of [1,2,3,8,17,31]) compare({...base,limit},limit-1);
    for(const bad of ['frame','site','lost','overlap','watch','dirty','redirect']) compare({...base,bad},0);
    for(const bad of ['badSlot','badCount','alias','badSource','wrongDevice','exception']) compare({...base,bad},1);
  }
  console.log({checks,hits});
});
