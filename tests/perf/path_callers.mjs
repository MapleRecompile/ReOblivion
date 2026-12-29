// The Python test prepends the runtime's collector functions.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';

const module=await WebAssembly.compile(await readFile(process.argv[2]));
const guest=65536,bytes=0xb00000,stack=0x10100;
const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
const regs=new Uint32Array(memory.buffer,256,9);
const enter=0xc00010,leave=0xc00020,tid=0xc00030,task=0xae5180,heap=0xad4980;
const unexpected=()=>assert.fail('unexpected callback');
const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
  scan_pairs:unexpected,advance:()=>0,charge(n){assert.equal(n,1);},pathMark,activity};
const candidate=new WebAssembly.Instance(module,{env}).exports;
candidate.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,tid,enter,leave,0,0,0);
new Uint32Array(memory.buffer,36,1)[0]=2;
function step(op,pc,lock,values,id=1) {
  const words=new Uint32Array(memory.buffer,guest+stack,16);
  words.fill(0);
  words.set([pc,lock]);
  for (const [offset,value] of Object.entries(values)) words[offset/4]=value;
  regs[4]=stack;
  regs[8]=op;
  assert.equal(candidate.burst(65536,1,id,0x10000),65536+4099);
}
candidate.lockMode(1);
candidate.lockSet(0,task,0,0,0);
candidate.lockSet(1,heap,0,0,0);
watchStart();
const start=performance.now();
step(enter,0x497b2a,task,{8:0x66ca59,28:0x631e04,32:0x171000});
step(leave,0x401027,task,{8:0x66cb06,28:0x631e04});
step(tid,0x4529b2,0,{12:0x4d0ffb},2);
step(tid,0x4529b2,0,{12:0x4d0ffb});
step(tid,0x4529b2,0,{8:0x171000,12:0x5f614e});
step(enter,0x497b2a,task,{8:0x66c4c2,28:0x63474d,32:0x27c000});
step(leave,0x401027,task,{8:0x66c51e,28:0x63474d});
step(enter,0x401a67,heap,{20:0x401eb1,32:0x5db967,56:0x5ee9ed});
step(enter,0x401d11,heap,{20:0x401ed3,28:0x5dba14,52:0x5ee9ed});
for (let j=0;j<16;j++) {
  step(enter,0x497b2a,task,{8:0x66d46a,40:0x631dee,44:0x171000});
  step(leave,0x401027,task,{8:0x66d67c});
}
watchPresent(1,start);
const trace=watchTake();
assert.deepEqual(trace.points.slice(0,3),[[0x631e04,0],[0x631e04,0],[0x631dee,6]]);
assert.deepEqual(trace.rows.map(e=>e.slice(1)),[[1,0x4d0ffb],[1,0x5f614e],[2,0x63474d],[3,0x63474d],
  [6,0x5ee9ed],[7,0x5ee9ed]]);
assert.deepEqual(trace.marks,[1,0,...Array(16).fill([1,0]).flat()]);
assert.deepEqual(trace.activityIds,[0,1,2,0,0,0]);
assert.equal(watchTake(),null);
