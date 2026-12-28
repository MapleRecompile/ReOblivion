import assert from 'node:assert/strict';
import test from 'node:test';
import {compare,verifyCopy} from '../../tools/perf/spike_entries.mjs';

const input={baseline:'base',minimum:8,added:[0x401010],existing:[0x401020],excluded:[0x401030]};
function mock(hash,modify=()=>{}) {
  const memory={buffer:new ArrayBuffer(16384)};
  const words=new Uint32Array(memory.buffer);
  let pc,calls=0;
  function run(n) {
    assert.equal(n,1);
    assert.ok([...input.added,...input.existing].includes(pc));
    modify(words);
    if(++calls%2===0) throw new WebAssembly.RuntimeError('test trap');
    return 0;
  }
  return {hash,calls:()=>calls,w:{memory,enter:value=>{pc=value;},regs:()=>0,cpu_bytes:()=>256,
    initialize_sections(){},bind_imports(){},guest:()=>8192-0x9000000,
    last:()=>pc,pc:()=>0xdeadbeef,stop_reason:()=>0,[hash==='base'?'run':'run_prefix']:run}};
}

test('one-block trials never follow the next PC and count matching traps',()=>{
  const a=mock('base'),b=mock('trial');
  const result=compare(input,a,b);
  assert.equal(a.calls(),16);
  assert.equal(b.calls(),16);
  assert.equal(result.added.complete,4);
  assert.equal(result.existing.traps,4);
});

test('trap, CPU and memory mismatches always fail',()=>{
  for(const [field,modify] of [
    ['reason',()=>{throw new WebAssembly.RuntimeError('changed trap');}],
    ['cpu',words=>{words[7]++;}],['scratch',words=>{words[2048]++;}]
  ]) assert.throws(()=>compare(input,mock('base'),mock('trial',modify)),new RegExp('mismatch: '+field));
  assert.throws(()=>compare(input,mock('base'),mock('trial',()=>{throw new TypeError('bad run');})),/bad run/);
});

test('standalone candidate uses run and still verifies the independent baseline',()=>{
  const b=mock('trial');
  b.w.run=b.w.run_prefix;
  delete b.w.run_prefix;
  assert.equal(compare(input,mock('base'),b).entry,'run');
  assert.equal(b.calls(),16);
  assert.throws(()=>compare({...input,baseline:'other'},mock('base'),b));
});

test('bounded copy checks both directions, all alignments and the ninth word',()=>{
  const base=0x9000000;
  for(let k=0;k<8;k++) {
    const obj=base+(k>>1),delta=k&1?-4:4;
    const words=new Map(),regs=new Uint32Array(16);
    regs.set([obj+0x170,0,0,0,base+4096+k,0,0xad0b10+9*delta,base]);
    regs[15]=k&1;
    for(let i=0;i<9;i++) words.set(0xad0b10+i*delta,i).set(obj+0x14c+i*delta,i);
    for(let i=0;i<3;i++) words.set(0xb482d0+i*4,19+i).set(obj+0x170+i*4,19+i);
    const read=addr=>{assert.ok(words.has(addr));return words.get(addr);};
    verifyCopy(read,regs,base,k);
    words.set(obj+0x14c+8*delta,42);
    assert.throws(()=>verifyCopy(read,regs,base,k));
  }
});

function branch(hash,{escape=false,trap=false,wrongLast=false}={}) {
  const m=mock(hash),log=[];
  const src=input.added[0],dst=input.existing[0];
  let pc,n;
  const run=budget=>{
    n=budget;
    log.push([pc,n]);
    if(n===2 && trap) throw new WebAssembly.RuntimeError('second block fault');
    return 0;
  };
  Object.assign(m.w,{enter:p=>{pc=p;},last:()=>n===2&&!wrongLast?dst:pc,
    pc:()=>pc===src && n===1 && !escape?dst:0xdeadbeef,
    [hash==='base'?'run':'run_prefix']:run});
  return {...m,log};
}
const edgeInput={...input,edges:[[input.added[0],input.existing[0]]]};

test('two-block probes require a fresh successful single step for every seed',()=>{
  const a=branch('base'),b=branch('trial');
  const {two}=compare(edgeInput,a,b);
  assert.deepEqual(two,{sources:1,edges:1,covered:1,complete:8,traps:0,other:0,skipped:0});
  assert.deepEqual(a.log,b.log);
  for(let i=0;i<8;i++) assert.deepEqual(a.log.slice(16+2*i,18+2*i),[[0x401010,1],[0x401010,2]]);
});

test('stop before a second step on an unexpected PC or unapproved edge',()=>{
  const a=branch('base',{escape:true}),b=branch('trial',{escape:true});
  assert.throws(()=>compare(edgeInput,a,b),/unexpected target/);
  assert.ok(a.log.every(([,n])=>n===1));
  for(const pc of [0x401030,0x402010,0x72f872]) {
    const input={...edgeInput,edges:[[0x401010,pc]]};
    assert.throws(()=>compare(input,branch('base'),branch('trial')));
  }
});

test('second-block traps and last-PC differences fail comparisons',()=>{
  assert.throws(()=>compare(edgeInput,branch('base'),branch('trial',{trap:true})),/budget 2 mismatch: reason/);
  assert.throws(()=>compare(edgeInput,branch('base'),branch('trial',{wrongLast:true})),/budget 2 mismatch: last/);
});

test('directed EAX input runs only after a missing CMP EAX,1 edge is confirmed',()=>{
  const pc=0x47d6ce,wanted=0x47d6d3,other=0x47d6ff;
  const inventory={...input,added:[pc],existing:[wanted,other],edges:[[pc,wanted,other]]};
  function module(hash,mode) {
    const m=mock(hash),regs=new Uint32Array(m.w.memory.buffer);
    let entry,next,last;
    m.w.enter=value=>{entry=value;};
    m.w.last=()=>last;
    m.w.pc=()=>next;
    m.w[hash==='base'?'run':'run_prefix']=n=>{
      const hit=mode==='already'?!regs[0]:mode==='never'?false:regs[0]===1;
      next=hit?wanted:other;
      last=n===2?next:entry;
      if(n===2) assert.equal(entry,pc);
      return 0;
    };
    return m;
  }
  const run=mode=>compare(inventory,module('base',mode),module('trial',mode),true).two;
  const result=run('normal');
  assert.equal(result.covered,1);
  assert.equal(result.directed.complete,1);
  assert.equal(result.totalCovered,2);
  assert.deepEqual(result.missing,[]);
  assert.equal(run('already').directed.attempts,0);
  assert.throws(()=>run('never'),/directed target mismatch/);
});
