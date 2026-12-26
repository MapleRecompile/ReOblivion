// Drive the original parent walk, TileMenu type query, ID conversion and
// menu bindings. Only the tile tree and menu instance are synthetic.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const tile=0x9000000,root=tile+256,parent=root+256,hud=parent+256;
mem.setUint32(tile+0x10,root,true);
mem.setUint32(root,0xa273ac,true);
mem.setUint32(root+0x10,parent,true);
mem.setUint32(parent+0x10,0,true);
const fields=new Uint32Array(w.memory.buffer,w.guest()+hud,40);
const bindings=[
  [0xa284c4,[1,2,3,4,5,6,7,14,8,91,16,18,20]],
  [0xa291a4,[2,null,3,4,5,6,7,8]],
  [0xa2952c,[1,2,3,4,5,6,7,8,9,10,11,12,13]],
  [0xa282e4,[1,2,3,4,5,6,7,8,10]],
  [0xa29694,[2,5,6,7,8,9]],
  // Each position is a pointer field from +0x28. Nulls are untouched gaps.
  [0xa276f4,[2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21]], // Alchemy
  [0xa27b0c,[11,12,13,14,15]], // Container
  [0xa27ef4,[1,2,3,31,32,33,34,14,15,36,16,17,18,19,21,22,23]], // EffectSetting
  [0xa27fdc,[null,null,null,null,null,2,24,3,5,13,4,6,7,8,9,10,12,11,14,15,16,17,20,22,26,25]], // Enchantment
  [0xa28794,[9,10,11,12,13]], // Inventory
  [0xa28d1c,[1,2,null,3,4,5,6,7,9]], // Loadgame
  [0xa28fec,[9,10,11,12]], // Magic
  [0xa290cc,[1,11,12,13,14,15,16,17,18,21]], // MagicPopup
  [0xa29324,[9,1,2,3,4,5,11,12,13,23,31,32,41,42,46,47,48,61,62,63]], // Map
  [0xa298fc,[6,7,8,9,10,11,12,13,14,15]], // QuickKeys
  [0xa29b8c,[1,3,4,5,6]], // Recharge
  [0xa29cf4,[1,2,16,3,5,7,6,8,11,15,17]], // Repair
  [0xa29d6c,[1,2,null,3,4,5,6,7,9]], // Save
  [0xa29dbc,[null,null,2,3,6,7,8,9,10,12,11,14,15,20,22,26,25]], // SigilStone
  [0xa29e7c,[1,2,3,4,5]], // Skills
  [0xa29fdc,[1,6,7,8,9,10,11,12,14,15,2,20]], // SpellMaking
  [0xa2a054,[1,3,6,2,4,5,7,8]], // SpellPurchase
  [0xa2a44c,[1,2,3,4,6,7,8,9,10,11,12]] // Training
];
let checks=0;
for (const [table,order] of bindings) for (const owner of [hud,0]) for (let id=-1;id<128;id++) {
  mem.setUint32(root+0x44,owner,true);
  fields.fill(0xcccccccc);
  fields[0]=table;
  const expected=fields.slice();
  if (owner && order.includes(id)) expected[10+order.indexOf(id)]=tile;
  w.enter(0x57d29d);
  const sp=regs[4];
  regs[7]=tile;
  mem.setFloat32(sp+0x14,id,true);
  for (let n=0;n<100 && w.pc()!==0x57d2bc;n++)
    assert.equal(w.run(1),0,'unexpected stop at '+w.pc().toString(16));
  assert.deepEqual([w.pc(),regs[4]],[0x57d2bc,sp]);
  assert.deepEqual(fields,expected,JSON.stringify({table,owner,id}));
  checks++;
}
console.log(checks,'translated tile bindings across',bindings.length,'menu tables passed');

// Traverse a mixture of null, unowned and live tiles through the original
// menu list. HUDMainMenu exits after checking the session's +0x40 field.
const list=tile+4096,session=list+4096;
const put=(p,x)=>mem.setUint32(p,x,true);
put(0xad51d4,session);
put(session+0x40,0);
const sequence=[null,0,0xa284c4,0xa291a4,0xa29694,0xa284c4];
const expected=[];
for (const [i,table] of sequence.entries()) {
  const node=list+512*i,child=node+32,owner=node+64,menu=node+192;
  put(node,i+1<sequence.length?node+512:0);
  put(node+8,table===null?0:child);
  put(child+0x10,owner);
  put(owner,0xa273ac);
  put(owner+0x10,parent);
  put(owner+0x44,table?menu:0);
  if (table) {
    put(menu,table);
    expected.push([table===0xa284c4?0x5996f0:0x463110,menu]);
  }
}
w.enter(0x576d10);
regs[7]=list;
regs[3]=123; regs[5]=234; regs[6]=345;
const sp=regs[4],seen=[];
for (let n=0;n<500 && w.pc()!==0x576d30;n++) {
  if (w.pc()===0x5996f0 || w.pc()===0x463110) {
    assert.equal(mem.getUint32(regs[4],true),0x576d2c);
    seen.push([w.pc(),regs[1]]);
  }
  assert.equal(w.run(1),0,'menu update stop '+w.pc().toString(16));
}
assert.deepEqual(seen,expected);
assert.deepEqual([w.pc(),...regs.slice(3)],[0x576d30,123,sp,234,345,0]);
console.log('translated menu list, HUD early return and receiver order passed');

// Follow the compiled MainMenu switch. Stop at each original action before
// it needs a live interface manager. Disabled and unknown IDs must return.
const actions=[0x5a8075,0x5a80a2,0x5a80d2,0x5a80ed,0x5a8103,0x5a8119];
for (const disabled of [0,1]) for (let id=-1;id<=9;id++) {
  fields.fill(0);
  fields[0]=0xa291a4;
  mem.setUint8(hud+0x49,disabled);
  w.enter(mem.getUint32(fields[0]+12,true));
  const sp=regs[4];
  regs[1]=hud;
  regs[6]=345;
  put(sp+4,id);
  put(sp+8,tile);
  let status=0;
  for (let i=0;i<20 && !status && !actions.includes(w.pc());i++) status=w.run(1);
  if (!disabled && actions[id-2]) {
    assert.deepEqual([status,w.pc(),regs[6],regs[4]],[0,actions[id-2],hud,sp-4]);
    if (id===5) {
      for (let i=0;i<12 && w.pc()!==0x5aee00;i++) assert.equal(w.run(1),0);
      assert.deepEqual([w.pc(),mem.getUint32(regs[4],true)],[0x5aee00,0x5a80ff]);
    }
  } else assert.deepEqual([status,regs[4],regs[6]],[1,sp+12,345]);
}
console.log('translated MainMenu six actions, disabled guard and Options call passed');

// Inspect each event at the common call, without constructing an audio device.
const manager=tile+8192;
put(0xad51a8,manager);
put(manager+32,manager+128);
const named=new Set();
for (let id=0;id<=37;id++) {
  w.enter(0x572650);
  const sp=regs[4];
  put(sp+4,id);
  let status=0;
  for (let i=0;i<32 && !status && w.pc()!==0x572898;i++) status=w.run(1);
  if (id<1 || id>36) {
    assert.deepEqual([status,regs[4]],[1,sp+4]);
    continue;
  }
  assert.deepEqual([status,w.pc(),regs[4]],[0,0x572898,sp-16]);
  const p=mem.getUint32(regs[4],true);
  named.add(p);
  if (id===4) assert.equal(p,0xa25494);
}
assert.equal(named.size,34);
console.log('translated menu events 1..36, two aliases and out-of-range returns passed');

const gameplay=[0x5961f3,0x596227,0x59625b,0x596290,0x5962c5,0x5962fa,0x59631c,0x59618b];
for (let id=0;id<=11;id++) {
  fields[0]=0xa282e4;
  w.enter(mem.getUint32(fields[0]+12,true));
  const sp=regs[4];
  regs[1]=hud;
  regs[3]=123;
  regs[6]=345;
  put(sp+4,id);
  put(sp+8,tile);
  let status=0;
  for (let i=0;i<12 && !status && !gameplay.includes(w.pc());i++) status=w.run(1);
  if (gameplay[id-3]) {
    assert.deepEqual([status,w.pc(),regs[6],regs[4]],[0,gameplay[id-3],hud,sp-8]);
    if (id===3) {
      for (const initial of [0,1]) {
        w.enter(gameplay[0]);
        regs[6]=hud;
        put(regs[4]+16,tile);
        mem.setUint8(0xae1488,initial);
        assert.equal(w.run(1),0);
        assert.deepEqual([w.pc(),mem.getUint8(0xae1488),mem.getUint32(regs[4]+4,true)],
          [0x58e2e0,1-initial,tile]);
      }
    }
  } else assert.deepEqual([status,regs[4],regs[3],regs[6]],[1,sp+12,123,345]);
}
console.log('translated gameplay actions and both general subtitle transitions passed');
