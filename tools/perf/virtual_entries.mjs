// Exercise real indirect instructions and vtable lookups, including guard misses.
// Run with the immutable stack base and a paired build. Each cut is a fresh call.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const [original,candidate]=process.argv.slice(2);
const base=await load(original),trial=await load(candidate);
const single=[
  '3bf9e7ce585665e3156d59610e007e82ce55ac9bfbc80da93fe90417a2ae89fd',
  '03c602c1ac017ba11c18f084028c2f37b160658a7dbf42366c0c4be47a98bcd0',
  'e498f94dc7f19fadcf580524590ca15c69c878b5b924a77c8ea2a52406c13c11',
  '895a29cfee4dc46be2b2742950b66ee3fe69a624c78827b3cd1f6cb1ae7a4d43',
  'a7ac99989bec994f1d688950d1a3bceeb54474018b73bf942d6ec3dd3ff7e3fc',
  '53337ca4dae0bc421ee4f619e4f6d05af94b78abee4d7c4eabe56e296c95ac36',
  'f7b15433fdf7de8f835146488eea93141fae16a6de428a9866221b051b0016c0'
].includes(trial.hash);
assert.ok(single || [
  '1765d91a0f19ba897ef7c89f11fcae197a83c501494d7cb2646a7e29bada6306',
  '7a0b3f5bd06df20af302fdffa1cacb4266534788d1f390150213c8ce508f79d7'
].includes(trial.hash));
assert.equal(base.hash,pins['stack-single']);
const paths=[
  [0x6d8117,0xc8,0x6dff70,0x6dffc3,0x6d8132,0xae7180],
  [0x6d817d,0xd0,0x6e03f0,0x6e0446,0x6d8197,0xae7150]
];
function make(w,run) {
  w.initialize_sections();
  w.bind_imports();
  assert.equal(w.guest()+w.capacity(),1080994624);
  const controls=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),8);
  const guest=new DataView(w.memory.buffer,w.guest());
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const area=0x9000000,scratch=new Uint8Array(guest.buffer,w.guest()+area,16384);
  const put=(p,v)=>guest.setUint32(p,v,true);
  return ([pc,slot,t,ret,k,table],mode,n)=>{
    w.enter(pc);
    scratch.fill(0);
    regs.fill(area,0,8);
    regs[3]=0;
    regs[4]=area+12000;
    regs[6]=0;
    put(0xae71d4,area);
    put(area,area+4096);
    put(area+4096+slot,mode==='miss'?ret:t);
    put(0xae716c,0);
    guest.setUint16(0xae71c4,0,true);
    guest.setUint16(table,mode==='branch'?0:0xffff,true);
    // ESP still holds the caller's actual return address. A near-zero
    // pointer would wrap, so explicitly point into unmapped Wasm instead.
    if(mode==='trap' && pc===0x6d817d) put(0xae716c,0x30000000);
    const watched=mode==='watch',dirty=mode==='dirty';
    controls.set([regs[4]-4,+watched,+dirty,0,area,scratch.length,0xffffffff,0]);
    let reason;
    try { reason=run(n); }
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
    }
    const range=controls.slice(6);
    controls.fill(0);
    return {cpu,scratch,range,last:w.last(),pc:w.pc(),stop:w.stop_reason(),reason};
  };
}
assert.equal(typeof trial.w.run_prefix,single?'undefined':'function');
const ref=make(base.w,base.w.run),test=make(trial.w,single?trial.w.run:trial.w.run_prefix);
let checks=0,traps=0;
for(const path of paths) {
  const [pc,,target,ret,k]=path;
  for(const mode of ['return','branch','miss','watch','dirty',...(pc===0x6d817d?['trap']:[])]) {
    const limit={return:4,branch:3,miss:2,trap:2,watch:1,dirty:4}[mode];
    for(let n=1;n<=limit;n++) {
      const expected=ref(path,mode,n);
      assert.deepEqual(test(path,mode,n),expected,`${pc.toString(16)} ${mode} ${n}`);
      if(mode==='watch') {assert.equal(typeof expected.reason,'string');checks++;traps++;continue;}
      if(mode==='dirty') assert.ok(expected.range[0]<expected.range[1]);
      if(n===1) assert.equal(expected.pc,mode==='miss'?ret:target);
      if(mode==='return') {
        assert.equal(expected.last,[pc,target,ret,k][n-1]);
        if(n===3) assert.equal(expected.pc,k);
      }
      if(mode==='trap' && n===2) {
        assert.equal(typeof expected.reason,'string');
        assert.equal(expected.last,target);
        traps++;
      } else assert.equal(expected.reason,0,JSON.stringify({pc,mode,n}));
      checks++;
    }
  }
}
console.log({checks,traps,sha256:trial.hash});
