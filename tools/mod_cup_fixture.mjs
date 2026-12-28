import {strict as assert} from 'node:assert';
import {testPlugin} from '../tests/host/test_plugin.mjs';
import {hash} from './mod_probe_inputs.mjs';

// Only the English 1.0.228 MISC record at this offset is supported.
// It never leaves the local process. The generated ESP refers to the base
// model, attributes and icon; the only changed field is FULL.
export const cup={offset:5986957,bytes:208,id:0x1f1dc,ref:0x1fc19,
  name:'Tan Cup',sha256:'91fd1ec8e10740e7f2f1bd1c3a3797b3420ee5acf343787dfbf00760a439f52d'};
export async function readCup(source) {
  const record=await source.readAt('Data/Oblivion.esm',cup.offset,cup.bytes);
  assert.equal(hash(record),cup.sha256);
  return record;
}
export function renameCup(original,name) {
  assert.ok(/^[A-Za-z ]{1,32} Cup$/.test(name));
  const record=Buffer.from(original);
  assert.equal(record.toString('ascii',0,4),'MISC');
  assert.equal(record.readUInt32LE(4),record.length-20);
  assert.equal(record.readUInt32LE(8),0);
  assert.equal(record.readUInt32LE(12),cup.id);
  const fields=new Map();
  for (let pos=20;pos<record.length;) {
    const tag=record.toString('ascii',pos,pos+4);
    const end=pos+6+record.readUInt16LE(pos+4);
    assert.ok(!fields.has(tag) && end<=record.length);
    fields.set(tag,[pos+6,end]);
    pos=end;
  }
  const [start,end]=fields.get('FULL');
  assert.ok(record.subarray(start,end).equals(Buffer.from(cup.name+'\0')));
  const text=Buffer.from(name+'\0');
  const data=Buffer.concat([record.subarray(0,start),text,record.subarray(end)]);
  data.writeUInt16LE(text.length,start-2);
  data.writeUInt32LE(data.length-20,4);
  const header=Buffer.from(testPlugin().bytes);
  header.writeUInt32LE(2,30);
  const group=Buffer.alloc(20);
  group.write('GRUP');
  group.writeUInt32LE(data.length+20,4);
  group.write('MISC',8);
  return Buffer.concat([header,group,data]);
}

// Each run is independent. The last enabled file owns the FULL override.
// Tile string and user0 are separate from the actual indexed draw packets.
export function verifyCup(row) {
  const active=row.plugins.slice(1).map(p=>p.name);
  const a='Copper Cup.esp',b='Lapis Cup.esp';
  assert.deepEqual(active,{base:[],single:[a],forward:[a,b],reverse:[b,a],disabled:[]}[row.mode]);
  return verifyTarget(row,cup.id,active.length?active.at(-1).slice(0,-4):cup.name);
}

export function verifyTarget(row,form,expected) {
  const {hud,inventory,aimDraws,bagDraws,pickup}=row;
  assert.equal(pickup.reference,cup.ref);
  assert.equal(pickup.form,form);
  assert.deepEqual(pickup.keys,[106,107]);
  const [,aim,after]=pickup.states;
  assert.deepEqual(pickup.states.map(r=>[r.n,r.count,r.model]),[[72,0,true],[106,0,true],[136,1,false]]);
  assert.equal(aim.selected,cup.ref);
  assert.notEqual(after.selected,cup.ref);
  assert.equal(row.plugins[0].name,'Oblivion.esm');
  assert.equal(hud.length,1);
  const [name]=hud;
  assert.deepEqual([name.menuId,name.key,name.text,name.tile[0],name.tile[1],name.parent[1]],
    [1005,0xfde,expected,1,2,2]);
  assert.equal(inventory.length,2);
  const item=inventory.find(e=>e.key===0xfaf),label=inventory.find(e=>e.key===0xfde);
  assert.ok(item && label);
  assert.deepEqual([item.menuId,item.text,item.tile[1],item.parent[0]],[1002,expected,2,10]);
  assert.ok(item.tile[0]>1000);
  assert.deepEqual([label.menuId,label.text,label.parent],[1002,expected,item.tile]);
  // Check the observed font batches for the aim label and item-name column.
  // Their quad counts back up the exact live strings, not a pixel comparison.
  assert.equal(aimDraws.filter(([n,x,z])=>n===expected.length && x===600 && z===-371).length,1);
  assert.equal(bagDraws.filter(([n,x,z])=>n===expected.length && x===-493 && z===-159.5).length,1);
  return expected;
}
