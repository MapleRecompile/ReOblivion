import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {bytes,dest,get,put,r,rt,w,slot,releases} from './stream_fixture.mjs';

const seeds=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/post-window.json'));
const {tables}=seeds.find(s=>s.kind==='scene-releases');
const obj=dest+256;
function resume(popped) {
  const saved=r.slice();
  w.enter(get(saved[4]));
  r.set(saved);
  r[4]+=4+popped;
}
assert.equal(tables.length,64);
for (const [table,,entry,kind] of tables) for (const flag of [0,1]) {
  const pc=Number(entry)+0x400000;
  if (kind==='five-references') {
    const [a,b,c,shared]=[48,64,80,96].map(offset=>obj+offset);
    bytes.fill(0,obj,obj+128);
    const counter=get(0xb493c8);
    put(0xb493c8,9);
    put(obj,Number(table)+0x400000);
    put(obj+12,0x12345678);
    put(obj+16,0x87654321);
    for (const [offset,p] of [[8,a],[20,b],[24,shared],[28,0],[32,c]]) put(obj+offset,p);
    for (const p of [a,b,c,shared]) {
      put(p,0xa3af8c);
      put(p+4,p===shared?2:1);
    }
    releases.push(c,b,a);
    if (flag) releases.push(obj);
    assert.equal(slot(obj,0,flag),obj);
    assert.equal(releases.length,0);
    assert.deepEqual([a,b,c,shared].map(p=>get(p+4)),[0,0,0,1]);
    assert.deepEqual([get(obj),get(obj+12),get(obj+16),get(0xb493c8)],[0x9fba10,0x12345678,0x87654321,8]);
    put(0xb493c8,counter);
    continue;
  }
  if (kind==='reference-array') {
    const header=obj+48,child=obj+96,shared=obj+112,last=obj+128;
    for (const size of [0,4]) {
      bytes.fill(0,obj,obj+144);
      put(obj,Number(table)+0x400000);
      if (size) {
        put(obj+4,header+4);
        put(header,size);
        [child,0,shared,last].forEach((p,i)=>put(header+4+4*i,p));
        // Slot zero is called only after the reference count reaches
        // zero. Use this same mapped null-array thunk for the two leaves.
        for (const p of [child,last]) {put(p,get(obj));put(p+4,1);}
        put(shared+4,2);
        releases.push(last,child,header);
      }
      if (flag) releases.push(obj);
      assert.equal(slot(obj,0,flag),obj);
      assert.equal(get(obj),0xa3af8c);
      assert.equal(releases.length,0);
      assert.deepEqual([get(child+4),get(shared+4),get(last+4)],[0,size?1:0,0]);
    }
    continue;
  }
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
console.log('59 CRT, 2 reference and 3 aligned release wrappers plus full bhkAvoidBox cleanup passed');
