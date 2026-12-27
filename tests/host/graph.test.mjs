import {test} from 'node:test';
import assert from 'node:assert/strict';
import {unavailableGraph} from '../../tools/graph_fixture.mjs';

test('only the observed in-process graph request gets a class-not-registered response',()=>{
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000}}};
  const {provider,events}=unavailableGraph(guest,layout);
  const cls=0x10000,iid=cls+16,out=iid+17;
  guest.set(Buffer.from('b3eb36e44f52ce119f530020af0ba770','hex'),cls);
  guest.set(Buffer.from('a968a856d40ace11b03a0020af0ba770','hex'),iid);
  guest.fill(0xcc,out-1,out+5);
  const args=[cls,0,1,iid,out];
  const call=(a,frame)=>provider.call('CoCreateInstance',a,2,frame);
  assert.equal(provider.words('CoInitialize'),undefined);
  assert.equal(provider.words('CoCreateInstance'),5);
  for (const [i,value] of [[0,iid],[1,1],[2,3],[3,cls],[3,0],[4,cls+15],[4,0],[4,0x50000],[4,0xfffffffe]]) {
    const a=args.slice();
    a[i]=value;
    assert.ok(call(a).pending);
  }
  assert.ok(call(args,{start:out+3,end:out+12}).pending);
  assert.equal(events.length,0);
  assert.equal(guest[out],0xcc);
  assert.equal(call(args).eax,0x80040154);
  assert.deepEqual([...guest.subarray(out-1,out+5)],[204,0,0,0,0,204]);
  assert.equal(events[0].thread,2);
  for (let i=1;i<32;i++) assert.equal(call(args).eax,0x80040154);
  assert.ok(call(args).pending);
});

test('long traces require genuine frame progress to extend the graph retry window',()=>{
  const guest=new Uint8Array(0x90000),cls=0x10000,iid=cls+16;
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000}}};
  guest.set(Buffer.from('b3eb36e44f52ce119f530020af0ba770','hex'),cls);
  guest.set(Buffer.from('a968a856d40ace11b03a0020af0ba770','hex'),iid);
  let frame=0;
  const {provider,events}=unavailableGraph(guest,layout,()=>frame);
  const call=()=>provider.call('CoCreateInstance',[cls,0,1,iid,iid+16],1);
  for (let i=0;i<32;i++) assert.equal(call().eax,0x80040154);
  assert.equal(call().pending,'COM activation limit');
  frame=1;
  assert.equal(call().eax,0x80040154);
  frame=0;
  for (let i=1;i<32;i++) assert.equal(call().eax,0x80040154);
  assert.equal(call().pending,'COM activation limit');
  for (frame=2;events.length<512;frame++) assert.equal(call().eax,0x80040154);
  assert.equal(call().pending,'COM activation limit');
});
