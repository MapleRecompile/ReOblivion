// The Python harness prepends the injected collector and pathMark callback.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';

const module=await WebAssembly.compile(await readFile(process.argv[2]));
const guest=65536,bytes=0xb00000,stack=0x10100;
const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
const regs=new Uint32Array(memory.buffer,256,9);
const enter=0xc00010,leave=0xc00020,submit=0xae5180,inventory=0xad5b00,heap=0xad4980;
const unexpected=()=>assert.fail('unexpected callback');
const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
  scan_pairs:unexpected,advance:()=>0,charge(n){assert.equal(n,1);},pathMark,pathHit};
const candidate=new WebAssembly.Instance(module,{env}).exports;
candidate.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
new Uint32Array(memory.buffer,36,1)[0]=2;
function step(op,pc,lock,parent=0,id=1,ok=true) {
  const words=new Uint32Array(memory.buffer,guest+stack,9);
  words.fill(0);
  words.set([pc,lock,parent]);
  if (pc===0x401a67) { words[5]=0x401eb1; words[8]=0x66d4ef; }
  if (pc===0x401d11) { words[5]=0x401ed3; words[7]=0x66caf7; }
  if (pc===0x41cd8e) { words[6]=0x41d1b7; words[8]=0x4ae41b; }
  regs[4]=stack;
  regs[8]=op;
  assert.equal(candidate.burst(65536,1,id,0x10000),65536+(ok?4099:2));
}
function pair() {
  step(enter,0x497b2a,submit,0x66d46a);
  step(leave,0x401027,submit,0x66d67c);
}
candidate.lockMode(1);
candidate.lockSet(0,inventory,0,0,0);
candidate.lockSet(1,submit,0,0,0);
candidate.lockSet(2,heap,0,0,0);
siteStart();
pair();
step(enter,0x41cd8e,inventory);
sitePresent(1);
pathEvents.length=0;
assert.equal(siteTake(),null);
pair();
step(enter,0x401a67,heap);
step(enter,0x401a67,heap);
step(enter,0x401d11,heap);
step(enter,0x41cd8e,inventory);
step(enter,0x41cd8e,inventory,0,2,false);
step(leave,0x401027,heap);
pair();
step(enter,0x41e5d2,inventory);
step(enter,0x401a67,heap);
for (let i=0;i<14;i++) pair();
sitePresent(2);
const trace=siteTake();
assert.equal(trace.frame,2);
assert.equal(trace.hitCount,4);
assert.equal(trace.rows.length,14);
assert.deepEqual(trace.rows[0],[1,4,[[0x401a67,0x66d4ef,2],[0x401d11,0x66caf7,1],[0x41cd8e,0x4ae41b,1]]]);
pathEvents.length=0;
pair();
step(enter,0x401a67,heap);
assert.equal(hitCount,4);
assert.equal(siteTake(),null);
