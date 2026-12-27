import assert from 'node:assert/strict';
import {dest as obj,put,get,bytes,w,rt,r,v} from './stream_fixture.mjs';

const x=obj+512,y=x+4,tls=y+12;
const f=p=>v.getFloat32(p,true),set=(p,value)=>v.setFloat32(p,value,true);
const index=rt.locals.call('TlsAlloc',[],1).eax;
put(0xad3c4c,index);
put(0xb54658,get(0x9eb1e0));
bytes[0xab2e97]=0;
const targets=[0x53f051,0x53f17f,0x53f0ce,0x53f12c];
const entries=[0,0,1,2,3,2,0,0,0,0,2,2,2,2];
function run(input,timer,expected) {
  w.enter(0x53f010);
  rt.locals.call('TlsSetValue',[index,tls],1);
  put(tls+20,73);
  const sp=r[4];
  r[1]=obj;
  r[6]=0x123456;
  r[7]=0xabcdef;
  [input,x,y,0x3f800000].forEach((n,i)=>put(sp+4+i*4,n));
  set(obj+0x1c8,timer);
  set(obj+0x1cc,0.5);
  set(obj+0x1d0,-0.5);
  set(x,10);
  set(y,20);
  const entered=[];
  for (let i=0;i<512;i++) {
    if (targets.includes(w.pc())) entered.push(w.pc());
    const event=rt.step(1);
    if (!event.handled && event.reason!=='budget') {
      assert.equal(event.reason,'returned','stop '+w.pc().toString(16));
      break;
    }
  }
  assert.deepEqual(entered,expected);
  assert.deepEqual([r[4],r[6],r[7]],[sp+20,0x123456,0xabcdef]);
  assert.equal(f(x),Math.fround(10+f(obj+0x1cc)));
  assert.equal(f(y),Math.fround(20+f(obj+0x1d0)));
  if (expected.length) {
    assert.ok(f(obj+0x1c8)>0);
    assert.notEqual(get(tls+20),73);
  } else {
    assert.deepEqual([f(obj+0x1c8),get(tls+20),f(x),f(y)],[timer-1,73,10.5,19.5]);
  }
}
entries.forEach((entry,i)=>run(i-1,0,[targets[entry]]));
for (const i of [-2,13,0x7fffffff]) run(i,0,[]);
run(0,2,[]);
console.log('all timed offset mappings, unsigned defaults, timer and nonvolatile registers passed');
