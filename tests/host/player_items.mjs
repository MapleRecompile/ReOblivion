import assert from 'node:assert/strict';
import {bytes as guest,v as view,put,dest as player,invoke} from './stream_fixture.mjs';
import {cellReference,playerItemCount,questForm,doorOpenBit,completedStages,pitActors,playerEquipped,baseWeapon,baseKey,chestPotion} from '../../tools/player_items.mjs';

const rt={guest,view};
const base=player+2048,item=base+512,other=item+128,entry=other+128;
const extra=entry+128,changes=extra+64,node=changes+64,delta=node+64;
const cell=delta+64,ref=cell+512;
guest.fill(0,player,ref+128);
put(0xad51d4,player);
put(player,0xa302ac);
put(player+0x1c,base);
put(player+0x40,cell);
put(cell+0x48,ref);
put(ref+12,0x1fc19);
assert.equal(cellReference(rt,0x1fc19),ref);
assert.equal(cellReference(rt,0x1fc18),0);
put(cell+0x4c,cell+0x48);
assert.throws(()=>cellReference(rt,0x1fc18),/invalid item list/);
guest[base+4]=0x23;
put(base+0x4c,entry);
put(entry+4,item);
put(changes+4,player);
put(changes,node);
put(node,delta);
put(delta+8,item);
put(extra+12,changes);
guest[extra+4]=0x1a;
put(player+0x48,extra);
guest[player+0x4f]=4;
for (const n of [0,1,-3]) for (const diff of [-1,0,1,2]) {
  put(entry,n);
  put(delta+4,diff);
  for (const target of [item,other]) {
    const expected=invoke(changes,0x4819a0,target)|0;
    assert.equal(playerItemCount(rt,target),expected);
  }
}
put(changes+4,other);
assert.throws(()=>playerItemCount(rt,item),/changes/);
guest[player+0x4f]=0;
assert.equal(playerItemCount(rt,item),3);
const handler=ref+128,mq=handler+512,cg=mq+128;
put(0xad76b4,handler);
put(handler+0x84,mq);
put(handler+0x88,handler+256);
put(handler+256,cg);
put(handler+260,0);
for (const [p,id] of [[mq,0x1e723],[cg,0x2466e]]) {
  put(p,0xa10224);
  put(p+12,id);
  assert.equal(questForm(rt,id),p);
  for (const stage of [0,6,10,200,255]) {
    put(p+0x5c,(0x12345600|stage));
    assert.equal(invoke(p,0x51e760),guest[p+0x5c]);
  }
}
put(cg,0);
assert.throws(()=>questForm(rt,0x2466e),/missing quest/);
console.log('independent main and character generation quest lookup and unsigned stage reads passed');
console.log('player cell lookup and 24 comparisons with the original item count method passed');

assert.throws(()=>doorOpenBit(rt,ref),/invalid door/);
put(ref+28,other);
guest[other+4]=0x18;
put(ref+0x48,extra);
put(extra+8,node);
guest[node+4]=0x13;
put(node+8,0);
invoke(0xad5b00,0x401000); // Initialize the guest's extra-data lock.
for (const present of [false,true]) {
  guest[ref+0x4e]=present?8:0;
  for (const bits of [0,1,4,5,0xfb,255]) {
    guest[node+12]=bits;
    assert.equal(doorOpenBit(rt,ref),present && !!(bits&4));
    assert.equal(doorOpenBit(rt,ref),!!(invoke(ref+0x44,0x41e210,4)&255));
  }
}
console.log('door bit matched 12 guest extra-data flag queries');

const one=cg+256,two=one+512,table=two+512,world=table+512;
const data=world+512,link=data+16,stage=link+16;
guest.fill(0,one,stage+64);
put(mq+0x40,stage);
put(mq+0x44,link);
put(link,stage+8);
guest[stage]=15;
guest[stage+8]=28;
guest[mq+0x5c]=28;
for (const flags of [0,1,2,3]) {
  guest[stage+1]=flags&1;
  guest[stage+9]=flags>>1;
  assert.deepEqual(completedStages(rt,mq),[15,18,28].filter(id=>invoke(mq,0x51eaf0,id)&255));
}
put(cell+0x48,one);
put(cell+0x4c,link);
put(link,two);
put(table+0x198,0x5d8470);
put(base+12,0x4e870);
put(0xad51b0,world);
put(player+0x66c,7);
for (const [p,id] of [[one,0x37e42],[two,0x37e41]]) {
  put(p,table);
  put(p+12,id);
  put(p+28,base);
}
for (const count of [0,1,2,-1]) {
  put(world+0x8c,count?data:0);
  put(data,base);
  put(data+4,count);
  for (const status of [0,1,2,6]) {
    put(one+0xb0,status);
    const {states,deadCount,kills}=pitActors(rt);
    assert.deepEqual(states,[status,0]);
    assert.equal(kills,7);
    assert.equal(deadCount,invoke(world,0x43d700,base)<<16>>16);
    assert.equal([1,2].includes(states[0]),!!(invoke(one,0x5d8470,1)&255));
  }
}
put(two+28,other);
assert.throws(()=>pitActors(rt),/invalid pit actors/);
console.log('quest completion, actor state and dead count matched guest queries');

const instances=stage+64,instance=instances+16;
guest.fill(0,instances,instance+128);
put(extra+8,0);
put(changes+4,player);
put(player+0x48,extra);
guest[player+0x4f]=4;
put(delta,instances);
put(instances,instance);
put(instances+4,instances+8);
put(instances+8,instance+32);
put(item+12,0x47abf);
guest[item+4]=0x21;
assert.equal(baseWeapon(rt,player,0x47abf),item);
assert.equal(baseWeapon(rt,player,0x66c44),0);
guest[base+4]=0x24;
assert.equal(baseWeapon(rt,player,0x47abf),item);
assert.equal(baseKey(rt,player,0x47abf),0);
guest[item+4]=0x27;
assert.equal(baseWeapon(rt,player,0x47abf),0);
assert.equal(baseKey(rt,player,0x47abf),item);
guest[item+4]=0x21;
guest[base+4]=0x21;
assert.throws(()=>baseWeapon(rt,player,0x47abf),/invalid actor/);
guest[base+4]=0x23;
for (const bits of [0,4,8,16,24,32,255]) for (const index of [0,1]) {
  guest[instance+11]=index?0:bits;
  guest[instance+43]=index?bits:0;
  for (const query of [item,other])
    assert.equal(playerEquipped(rt,query),!!invoke(changes,0x47f5e0,query,0));
}
console.log('weapon lookup and worn instances matched the guest GetEquipped helper');

const box=instance+256,boxBase=box+256;
guest.fill(0,box,boxBase+256);
put(box,0xa302ac);
put(box+28,boxBase);
put(boxBase+0x2c,entry);
put(boxBase+0x4c,0);
put(entry,3);
put(base+0x4c,0);
guest[player+0x4f]=0;
guest[boxBase+4]=0x17;
put(item+12,0x9310);
guest[item+4]=0x28;
put(changes+4,box);
put(box+0x48,extra);
guest[box+0x4f]=4;
for (const n of [0,-1,-3,2]) {
  put(delta+4,n);
  const count=invoke(changes,0x4819a0,item)|0;
  assert.equal(count,3+n);
  assert.deepEqual(chestPotion(rt,box,0x9310),{source:count,count:0});
}
put(changes+4,player);
assert.throws(()=>chestPotion(rt,box,0x9310),/changes/);
guest[box+0x4f]=0;
guest[player+0x4f]=4;
put(delta+4,3);
assert.deepEqual(chestPotion(rt,box,0x9310),{source:3,count:3});
assert.throws(()=>chestPotion(rt,box,0x9311),/missing chest potion/);
guest[item+4]=0x27;
assert.throws(()=>chestPotion(rt,box,0x9310),/missing chest potion/);
guest[boxBase+4]=0x23;
assert.throws(()=>chestPotion(rt,box,0x9310),/invalid chest base/);
console.log('chest contents and delta counts matched the guest GetItemCount helper');
