// Exercise the world -> simulation -> pair walker -> streamed agent path.
// Supply only the temporary pointer map requested by the guest allocator.
import assert from 'node:assert/strict';
import {w,r,bytes,get,put,dest} from './stream_fixture.mjs';

const sim=dest,world=sim+128,info=world+256,dispatcher=info+128;
const heap=dispatcher+8192,initial=heap+128,storage=initial+256,list=storage+256;
const a=list+128,b=a+128,c=b+128,agent=c+128,pair=agent+128,other=pair+64;
put(0xb49468,heap);
put(heap,heap+16);
put(heap+32,0x401ea0);
put(heap+36,0x401ec0);
put(sim,0xa4b41c);
put(sim+12,world);
put(world+8,sim);
put(world+0x74,info);
put(info,dispatcher);
put(dispatcher+0x16b0+52,0x81d200);
put(agent,0xa4df90);
for (const p of [pair,other]) {
  put(p,0x106);
  put(p+4,agent);
}
function link(entity,entries) {
  const data=entity+80;
  put(entity+0x14+0x24,data);
  put(entity+0x14+0x28,entries.length);
  entries.forEach(([p,peer],i)=>{
    put(data+8*i,p);
    put(data+8*i+4,peer+0x14);
  });
}
link(a,[[pair,b],[other,c]]);
link(b,[[pair,a]]);
link(c,[[other,a]]);
function resume(pop,result) {
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=4+pop;
  r[0]=result;
}
for (const [entities,expected] of [[[],[]],[[a],[pair,other]],[[b,a],[pair,other]],
                                     [[c,a,b],[other,pair]],[[b,c,a],[pair,other]]]) {
  const size=entities.length<=1?32:entities.length===2?64:128;
  bytes.fill(0xcd,initial-4,initial+132);
  bytes.fill(0xcd,storage-4,storage+size+4);
  entities.forEach((p,i)=>put(list+4*i,p));
  const visits=[],resets=[];
  let allocated=0,freed=0,drained=0,status=0;
  w.enter(get(get(sim)+28));
  const sp=r[4];
  r[1]=sim;
  put(sp+4,list);
  put(sp+8,entities.length);
  put(sp+12,world);
  for (let i=0;!status && i<2000;i++) {
    const arg=n=>get(r[4]+4*n);
    switch(w.pc()) {
      case 0x401ea0:
        assert.deepEqual([r[1],arg(1),arg(2)],[heap,allocated?size:128,20]);
        allocated++;
        resume(8,allocated===1?initial:storage);
        break;
      case 0x401ec0:
        assert.deepEqual([r[1],arg(1),arg(2),arg(3)],[heap,freed?storage:initial,freed?size:128,20]);
        freed++;
        resume(12,0);
        break;
      case 0x7c02a0:
        assert.deepEqual([r[1],arg(2)],[sim,info]);
        visits.push(arg(1));
        break;
      case 0x7f82f0:
        assert.deepEqual([r[1],arg(1)],[agent,info]);
        resets.push(visits.at(-1));
        break;
      case 0x7bcb10:
        assert.deepEqual([r[1],arg(1),arg(2),freed],[sim,list,entities.length,2]);
        drained++;
        break;
    }
    status=w.run(1);
  }
  assert.deepEqual([status,r[4],allocated,freed,drained],[1,sp+16,2,2,1],w.pc().toString(16));
  assert.deepEqual(visits,expected);
  assert.deepEqual(resets,expected);
  assert.deepEqual([get(initial-4),get(initial+128)],[0xcdcdcdcd,0xcdcdcdcd]);
  assert.deepEqual([get(storage-4),get(storage+size)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('narrow phase pair order, symmetric deduplication and agent forwarding passed');
