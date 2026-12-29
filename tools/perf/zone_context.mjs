// Verify that the by-value budget never confuses a valid RET with a slot miss.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const {hash,w}=await load(process.argv[2]);
assert.equal(hash,'b8c804770f2bebc1aea887694095784653b8ee3a78326249236d5c67184302ff');
w.initialize_sections();
w.bind_imports();
const mem=w.memory.buffer,regs=new Uint32Array(mem,w.regs(),8);
const stack=new DataView(mem,w.guest()+0x9000000,8);
const ret=0x401027;
let checks=0,selected=0;
for(const budget of [0,1,2,0x7fffffff,0x80000000,0xfffffffe,0xffffffff]) {
  for(const [pc,reason] of [[0x20000,1],[0xc00000,2],[0xce0010,2],[0x401001,3],[0xffffffff,4]]) {
    for(const offset of [0,1,2,3]) {
      const sp=0x9000000+offset;
      let reference;
      for(const enabled of [0,1]) {
        w.route_select(enabled);
        w.enter(ret);
        regs[4]=sp;
        stack.setUint32(offset,pc,true);
        const status=w.run(budget);
        assert.equal(status,budget>1?reason:0);
        assert.equal(w.stop_reason(),status);
        assert.equal(w.pc()>>>0,budget?pc:ret);
        assert.equal(regs[4],budget?sp+4:sp);
        if(budget) assert.equal(w.last(),budget>1 && reason===3?pc:ret);
        const result=[w.last(),Buffer.from(new Uint8Array(mem,w.regs(),w.cpu_bytes()))];
        if(enabled) assert.deepEqual(result,reference);
        else reference=result;
        selected+=enabled;
        assert.equal(w.route_count(),selected);
        checks++;
      }
    }
  }
}
console.log({hash,checks,selected});
