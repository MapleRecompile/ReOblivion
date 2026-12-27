// Drive the original parent walk, TileMenu type query, ID conversion and
// menu bindings. Only the tile tree and menu instance are synthetic.
import {menuBindings} from '../../tools/hud_snapshot.mjs';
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
const bindings=[...menuBindings()];
assert.equal(bindings.length,26);
for (const [table,menuId] of bindings) {
  w.enter(mem.getUint32(table+52,true));
  regs[1]=hud;
  assert.equal(w.run(2),1);
  assert.equal(regs[0],menuId);
}
let checks=0;
for (const [table,,order] of bindings) for (const owner of [hud,0]) for (let id=-1;id<128;id++) {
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

// Enter the real menu slot with an inactive editor. With focus, check the
// character buffer before the menu refresh (which needs a live player).
const editor=session+512,buffer=editor+64;
fields[0]=0xa29ab4;
put(hud+0x8ec,editor);
put(editor+12,-1); // no font width constraint in this fixture
put(editor+24,buffer);
mem.setUint16(editor+30,32,true);
function edit(key,expected,position,active=true) {
  w.enter(mem.getUint32(fields[0]+48,true));
  regs[1]=hud;
  const sp=regs[4];
  put(sp+4,key);
  let status=0;
  for (let i=0;i<256 && !status && w.pc()!==0x5b4940;i++) status=w.run(1);
  if (active) assert.deepEqual([status,w.pc(),regs[1],regs[4]],[0,0x5b4940,hud,sp-8]);
  else assert.deepEqual([status,regs[0]&255,regs[4]],[1,0,sp+8]);
  assert.deepEqual([mem.getUint32(editor+4,true),mem.getUint16(editor+28,true)],
    [position,expected.length]);
  assert.equal(mem.getUint32(editor+24,true),buffer);
  assert.deepEqual([...new Uint8Array(w.memory.buffer,w.guest()+buffer,expected.length+1)],
    [...new TextEncoder().encode(expected),0]);
}
edit(114,'',0,false);
mem.setUint8(editor,1);
edit(114,'r',1);
edit(101,'re',2);
const special=0x80000000;
edit(special+1,'re',1);
edit(97,'rae',2);
edit(special,'re',1);
edit(special+5,'re',0);
edit(special,'re',0);
edit(special+2,'re',1);
edit(special+7,'r',1);
edit(special+6,'r',1);
edit(special+8,'r',1);
assert.equal(mem.getUint8(editor),0);
edit(120,'r',1,false);
console.log('translated name entry, navigation, backspace, delete and focus checks passed');

// Resolve the menu from the live table and let the guest RTTI cast and
// InterfaceManager consume the answer. Only the second button closes it.
const interfaceManager=session+1024,roots=interfaceManager+512;
put(0xae14f0,interfaceManager);
put(0xabee6c,roots);
mem.setUint16(0xabee72,51,true);
put(root+0x44,hud);
for (const table of [0,0xa2952c,0xa29ab4]) for (const reply of [0,1,2,3,255]) {
  put(roots+(1036-1001)*4,table?root:0);
  fields[0]=table;
  mem.setUint8(interfaceManager+0xb0,reply);
  w.enter(0x5b4730);
  const sp=regs[4];
  let status=0;
  for (let i=0;i<1024 && !status && w.pc()!==0x5b4140;i++) status=w.run(1);
  const valid=table===0xa29ab4;
  assert.equal(mem.getUint8(interfaceManager+0xb0),valid?255:reply,w.pc().toString(16));
  if (valid && reply===2) assert.deepEqual([w.pc(),regs[4],status],[0x5b4140,sp,0]);
  else assert.deepEqual([regs[4],status],[sp+4,1]);
}
console.log('translated race confirmation, missing menu and wrong-class replies passed');

// After character creation, a sparse 24-byte map selects 11 branches
// and a shared default. Exercise both sides of the unsigned range check.
const transitions=new Map([[19,0x5e69f3],[20,0x5e6735],[21,0x5e6b19],[22,0x5e6804],
  [25,0x5e68e3],[26,0x5e67a4],[33,0x5e6666],[34,0x5e68ab],[38,0x5e6c2f],
  [40,0x5e696b],[42,0x5e6b80]]);
for (let value=0;value<256;value++) {
  w.enter(0x5e6643);
  regs[7]=tile;
  mem.setUint8(tile+4,value);
  mem.setUint8(regs[4]+0x14,99);
  assert.equal(w.run(1),0);
  assert.equal(mem.getUint8(regs[4]+0x14),0);
  if (value>=19 && value<=42) {
    assert.equal(w.pc(),0x5e6658);
    assert.equal(w.run(1),0);
  }
  assert.equal(w.pc(),transitions.get(value)??0x5e6d2d);
}
for (const pc of [0x5e6d2d,0x5e6d32]) {
  w.enter(pc);
  const flag=regs[4]+0x13;
  mem.setUint8(flag,0);
  if (pc===0x5e6d2d) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x5e6d32);
  assert.equal(w.run(1),0);
  assert.equal(mem.getUint8(flag),pc===0x5e6d2d?1:0);
}
console.log('actor transition, 256 selectors and shared default join passed');

const counters=[0xb480a8,0xb480ac,0xb480b0,0xb480b4,0xb480b8];
for (let value=0;value<64;value++) {
  w.enter(0x6f6685);
  regs[6]=tile;
  mem.setUint32(tile+0x24,0xffffffc0|value,true);
  for (const p of counters) mem.setUint32(p,0,true);
  for (let i=0;i<4 && w.pc()!==0x6f672b;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x6f672b);
  const first=value===21 || value===27,second=value===26,third=value===29;
  assert.deepEqual(counters.map(p=>mem.getUint32(p,true)),[
    +(value!==20),+first,+second,+third,first||second||third||value===20?0:value
  ]);
}
console.log('masked counters cover all six-bit inputs and three distinct subcounts');
