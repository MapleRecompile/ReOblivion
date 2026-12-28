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
