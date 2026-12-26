import {test} from 'node:test';
import assert from 'node:assert/strict';
import {unavailableBink} from '../../tools/bink_fixture.mjs';

test('movie diagnostic fails closed and never creates a decoder handle',()=>{
  const memory=new WebAssembly.Memory({initial:2});
  const w={memory,guest:()=>0,capacity:()=>memory.buffer.byteLength};
  const callback={dll:'binkw32.dll',name:'_BinkOpenDirectSound@4',stackWords:1,stubVA:'0xC00C10'};
  assert.throws(()=>unavailableBink(w,[]),/callback/);
  const {provider,events}=unavailableBink(w,[callback]);
  const sound='_BinkSetSoundSystem@8',open='_BinkOpen@8';
  assert.equal(provider.words(open),2);
  assert.equal(provider.words(sound),2);
  assert.equal(provider.words('_BinkCopyToBufferRect@44'),undefined);
  assert.ok(provider.call(sound,[1,0],1).pending);
  assert.ok(provider.call(sound,[0xc00c10,1],1).pending);
  assert.equal(provider.call(sound,[0xc00c10,0],1).eax,0);
  const bytes=new Uint8Array(memory.buffer),ptr=65536;
  const read=p=>provider.call(open,[p,0x8002000],4);
  for (const p of [0,ptr-1,bytes.length,0xffffffff]) assert.ok(read(p).pending);
  for (const name of ['Data/Video/../file.bik','C:/file.bik','Data/Video/file.exe','A'.repeat(260)]) {
    bytes.set(new TextEncoder().encode(name+'\0'),ptr);
    assert.ok(read(ptr).pending);
  }
  bytes.set(new TextEncoder().encode('Data/Video/test.bik\0'),ptr);
  assert.equal(read(ptr).eax,0);
  assert.deepEqual(events,[{thread:1,sound:'unavailable'},
    {thread:4,path:'Data/Video/test.bik',flags:0x8002000,decoder:'unavailable'}]);
});
