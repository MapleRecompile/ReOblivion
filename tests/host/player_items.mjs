import assert from 'node:assert/strict';
import {bytes as guest,v as view,put,dest as player,invoke} from './stream_fixture.mjs';
import {cellReference,playerItemCount} from '../../tools/player_items.mjs';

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
console.log('player cell lookup and 24 comparisons with the original item count method passed');
