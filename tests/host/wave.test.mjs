import test from 'node:test';
import assert from 'node:assert/strict';
import {waveReader} from '../../web/host/wave.mjs';
import {guestCom} from '../../web/host/com.mjs';

function reader(bytes) {
  const guest=new Uint8Array(0x60000);
  const com=guestCom(guest,{regions:{callbacks:{startVA:0x40000,endVA:0x60000}}});
  const {get,put}=com,info=0x11000,path=0x10000;
  guest.set(new TextEncoder().encode('data/sound/fx/test.wav'),path);
  put(info+4,0x564157);put(info+8,0x691950);
  let disposed=0,pos=0;
  const wave=waveReader(com,n=>({ptr:0x20000,dispose(){disposed++;}}));
  function call(name,...args) {
    const {sequence}=wave.call('mmio'+name,args);
    let reply;
    for (;;) {
      const {value,done}=sequence.next(reply);
      if (done) return value;
      assert.equal(value.target,0x691950);
      const [p,msg,a,b]=value.args;
      let eax=0;
      if (msg===3) {assert.equal(a,path);pos=0;}
      else if (msg===0) {
        const part=bytes.subarray(pos,pos+b);
        guest.set(part,a);eax=part.length;pos+=eax;
      } else if (msg===2) pos=a;
      else assert.equal(msg,4);
      put(p+44,pos);
      reply={eax};
    }
  }
  const handle=call('OpenA',path,info,0x10000);
  assert.ok(handle);
  return {get,put,guest,info,handle,run:(name,...args)=>call(name,handle,...args),disposed:()=>disposed};
}

function wave() {
  const bytes=Buffer.alloc(54+18000);
  bytes.write('RIFF');bytes.writeUInt32LE(bytes.length-8,4);bytes.write('WAVEJUNK',8);
  bytes.writeUInt32LE(1,16);bytes.write('fmt ',22);bytes.writeUInt32LE(16,26);
  bytes.writeUInt16LE(1,30);bytes.write('data',46);bytes.writeUInt32LE(18000,50);
  for (let i=54;i<bytes.length;i++) bytes[i]=i&255;
  return bytes;
}

test('WinMM follows padded RIFF chunks and fills bounded windows via guest IOProc',()=>{
  const bytes=wave();
  const {info,get,put,run,guest,disposed}=reader(bytes);
  const root=0x13000,chunk=0x13100;
  assert.equal(run('Descend',root,0,0),0);
  put(chunk,0x20746d66);
  assert.equal(run('Descend',chunk,root,16),0);
  assert.equal(run('Read',0x13200,16),16);
  assert.equal(get(0x13200),1);
  assert.equal(run('Ascend',chunk,0),0);
  put(chunk,0x61746164);
  assert.equal(run('Descend',chunk,root,16),0);
  assert.equal(get(chunk+4),18000);
  assert.equal(run('GetInfo',info,0),0);
  assert.equal(get(info+28),get(info+32));
  let p=54;
  for (const n of [16384,1616]) {
    assert.equal(run('Advance',info,0),0);
    const start=get(info+28),end=get(info+32);
    assert.equal(end-start,n);
    assert.deepEqual(guest.subarray(start,end),new Uint8Array(bytes.subarray(p,p+n)));
    p+=n;
  }
  assert.notEqual(run('Advance',info,0),0);
  assert.equal(run('Close',0),0);
  assert.notEqual(run('Close',0),0);
  assert.equal(disposed(),1);
});

test('WinMM rejects a chunk extending past the RIFF and truncated headers',()=>{
  for (const n of [6,20,54]) {
    const bytes=wave().subarray(0,n);
    if (n===54) bytes.writeUInt32LE(0xfffffff0,26);
    const {run,put}=reader(bytes);
    const root=0x13000,chunk=0x13100;
    put(chunk,0x20746d66);
    assert.equal(run('Descend',root,0,0)||run('Descend',chunk,root,16),0x109);
    assert.equal(run('Close',0),0);
  }
});
