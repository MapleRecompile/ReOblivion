import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {bytes,dest,get,put,r,rt,w} from './stream_fixture.mjs';

const seeds=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/post-window.json'));
const {tables}=seeds.find(s=>s.kind==='scene-releases');
const obj=dest+256;
function resume(popped) {
  const saved=r.slice();
  w.enter(get(saved[4]));
  r.set(saved);
  r[4]+=4+popped;
}
assert.equal(tables.length,62);
for (const [table,,entry,kind] of tables) for (const flag of [0,1]) {
  const pc=Number(entry)+0x400000;
  const aligned=kind==='aligned';
  for (const adjustment of aligned?[1,7,16]:[0]) {
    put(obj,Number(table)+0x400000);
    bytes[obj-1]=adjustment;
    w.enter(get(get(obj)));
    assert.equal(w.pc(),pc);
    const sp=r[4];
    r[1]=obj;
    put(sp+4,flag);
    // Intercept class-specific cleanup but verify the original receiver and return site.
    assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),r[1],get(r[4])],[(pc+8+get(pc+4))>>>0,obj,pc+8]);
    resume(0);
    if (flag) {
      const free=aligned?0x401dd0:0x401ec0;
      for (let n=0;n<8 && w.pc()!==free;n++) assert.equal(w.run(1),0);
      assert.equal(w.pc(),free);
      assert.equal(get(r[4]+4),obj-adjustment);
      if (aligned) assert.equal(r[1],0xaae940);
      resume(aligned?4:0);
    }
    assert.equal(w.run(8),1);
    assert.deepEqual([r[4],r[0]],[sp+8,obj]);
  }
}
// Run the complete bhkAvoidBox cleanup too, intercepting only its final aligned free.
for (const flag of [0,1]) {
  bytes.fill(0,obj,obj+1024);
  put(obj,0xa3b2e0);
  bytes[obj-1]=12;
  w.enter(get(get(obj)));
  const sp=r[4];
  r[1]=obj;
  put(sp+4,flag);
  let frees=0,returned=false;
  for (let i=0;i<1024;i++) {
    if (w.pc()===0x401dd0) {
      assert.equal(r[1],0xaae940);
      assert.equal(get(r[4]+4),obj-12);
      frees++;
      resume(4);
    }
    const step=rt.step(1);
    if (step.reason==='returned') {returned=true;break;}
    assert.ok(step.handled || step.reason==='budget',step.reason);
  }
  assert.deepEqual([returned,r[0],r[4],get(obj),frees],[true,obj,sp+8,0x9fba10,flag]);
}
console.log('59 CRT and 3 aligned release wrappers plus full bhkAvoidBox cleanup passed');
