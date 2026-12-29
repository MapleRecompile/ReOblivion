import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {test} from 'node:test';
import {pathToFileURL} from 'node:url';
import {setup,sp,src} from '../../tools/perf/constant_direct.mjs';

const root=process.env.REOBLIVION_DIRECT_HOST;
const options={skip:root?false:'run tools.perf.constant_direct'};
const ret=0x933ae5;

test('direct writes preserve the two banks, HRESULT, completion count and source boundaries',options,async()=>{
  const {createRuntime}=await import(pathToFileURL(resolve(root,'web/host/runtime.mjs')));
  assert.equal(typeof createRuntime,'function');
  const a=await setup(root,5),b=await setup(root,5);
  for(const [stage,end] of [[0,256],[1,224]]) {
    const base=a.slots[stage],direct=b.slots[stage];
    for(const n of [0,1,2,3,4,5,16,0xffffffff]) {
      for(const source of [src,src+7,65535,sp-16*n,sp-16*n+1,sp+19,sp+20,
                           0x50000-16*n,0x50001-16*n,0x90000-16*n,0xffffffff]) {
        for(const ctx of [a,b]) {
          ctx.com.put(sp+8,end-n);
          ctx.com.put(sp+12,source);
          ctx.com.put(sp+16,n);
        }
        assert.equal(base.commitConstant(1,sp,ret),true);
        assert.equal(direct.commitDirect(sp,ret),true);
        assert.deepEqual(a.cpu,b.cpu);
        assert.deepEqual(a.banks(),b.banks());
      }
    }
  }
  assert.deepEqual(a.actual.completed(),b.actual.completed());
});

test('direct writes recheck receiver, vtable, display and lifetime',options,async()=>{
  const {com,cpu,device,display,host,slots,call,create,actual}=await setup(root);
  const write=()=>slots[0].commitDirect(sp,ret);
  const original=com.get(device);
  com.put(device,0);
  assert.equal(write(),false);
  com.put(device,original);
  com.put(sp+4,device+1);
  assert.equal(write(),false);
  com.put(sp+4,device);
  assert.equal(actual.completed().size,0);
  display.offline=true;
  assert.ok(write());
  assert.equal(cpu[0],0x88760868);
  display.offline=false;
  assert.equal(call(device,2).eax,0);
  com.put(device,original);
  assert.equal(write(),false);
  com.put(sp+4,create());
  assert.ok(write());
  assert.equal(cpu[0],0);
  for (const service of [{mutableBindings:true,words:()=>undefined},{...com.provider}])
    assert.deepEqual(host([service,com.provider]).constantSlots(com.provider),[undefined,undefined]);
});
