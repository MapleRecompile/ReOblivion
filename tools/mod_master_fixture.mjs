import {strict as assert} from 'node:assert';
import {createHash} from 'node:crypto';
import {testPlugin} from '../tests/host/test_plugin.mjs';
import {cup,readCup,renameCup,verifyTarget} from './mod_cup_fixture.mjs';
import {hash} from './mod_probe_inputs.mjs';
import {modSession,resolveModLaunch} from '../web/mods/launch.mjs';

// English 1.0.228. Only the original CELL and one existing temporary
// reference are needed. Pin their identity before creating any in-memory Mod.
const cell=0x1fbb9,local=0x01000800;
const inputs=[
  [25913542,122,'cabd5c7b5939f642de0625ad4f9af38a80a7e8a4f4a326bc6bca2bdc1917dd79'],
  [25947564,60,'ce4858de35864db2b1989e6f1ec89f8094fa9c6645766d921882e97904777817']
];

function group(label,type,...records) {
  const head=Buffer.alloc(20);
  head.write('GRUP');
  if (typeof label==='string') head.write(label,8);else head.writeUInt32LE(label,8);
  head.writeUInt32LE(type,12);
  const data=Buffer.concat([head,...records]);
  data.writeUInt32LE(data.length,4);
  return data;
}

function master(original,name,editor) {
  const bytes=renameCup(original,name);
  bytes.writeUInt32LE(1,8); // ESM
  bytes.writeUInt32LE(0x801,34);
  const offset=91;
  assert.equal(bytes.readUInt32LE(offset+12),cup.id);
  bytes.writeUInt32LE(local,offset+12);
  assert.equal(bytes.toString('ascii',offset+20,offset+24),'EDID');
  assert.equal(bytes.readUInt16LE(offset+24),editor.length+1);
  bytes.write(editor,offset+26,'ascii');
  return bytes;
}

function vessel(parent,ref,masterSize) {
  const header=Buffer.from(testPlugin().bytes);
  const name=Buffer.from('Lapis.esm\0'),dependency=Buffer.alloc(6+name.length+14);
  dependency.write('MAST');
  dependency.writeUInt16LE(name.length,4);
  name.copy(dependency,6);
  dependency.write('DATA',6+name.length);
  dependency.writeUInt16LE(8,10+name.length);
  dependency.writeUInt32LE(masterSize,12+name.length);
  header.writeUInt32LE(header.length+dependency.length-20,4);
  header.writeUInt32LE(7,30); // Five groups, CELL and REFR
  assert.equal(parent.readUInt32LE(12),cell);
  assert.equal(ref.readUInt32LE(12),cup.ref);
  assert.equal(ref.toString('ascii',20,24),'NAME');
  assert.equal(ref.readUInt16LE(24),4);
  assert.equal(ref.readUInt32LE(26),cup.id);
  const override=Buffer.from(ref);
  override.writeUInt32LE(local,26);
  const children=group(cell,6,group(cell,9,override));
  const data=group('CELL',0,group(cell%10,2,group(Math.floor(cell/10)%10,3,parent,children)));
  return Buffer.concat([header,dependency,data]);
}

export async function masterPack(base) {
  const original=await readCup(base);
  const [parent,ref]=await Promise.all(inputs.map(async([offset,bytes,digest])=>{
    const record=await base.readAt('Data/Oblivion.esm',offset,bytes);
    assert.equal(hash(record),digest);
    return Buffer.from(record);
  }));
  const lapis=master(original,'Lapis Cup','ReLapisCup001');
  const copper=master(original,'Copper Cup','ReCopperCup01');
  return new Map([['Copper.esm',copper],['Lapis.esm',lapis],['Vessel.esp',vessel(parent,ref,lapis.length)]]);
}

// Use the same File directory, package selection and launch preflight
// as the local manager. Wrong request order tests dependency resolution.
export const masterModes=['linked','shifted','detached'];
export async function masterSession(base,pack,mode) {
  assert.ok([...masterModes,'missing'].includes(mode));
  const options={base,createHash:()=>createHash('sha256')};
  const session=modSession(options);
  const report=session.add([...pack].map(([name,bytes])=>{
    const file=new File([bytes],name,{lastModified:Date.UTC(2020,0,1)});
    Object.defineProperty(file,'webkitRelativePath',{value:'Vessel/Data/'+name});
    return file;
  }));
  assert.equal(report.ready,true);
  session.setPackage(report.id,true);
  if (mode==='linked') session.setPlugin('copper.esm',false);
  if (mode==='detached') session.setPlugin('vessel.esp',false);
  if (mode==='missing') session.setPlugin('lapis.esm',false);
  if (mode==='shifted') {
    session.movePlugin('vessel.esp',-1);
    session.movePlugin('vessel.esp',-1);
  }
  await session.preview();
  return resolveModLaunch(base,session.launch(),options);
}

export function verifyMaster(row) {
  const {mode}=row;
  const names={linked:['Lapis.esm','Vessel.esp'],shifted:['Copper.esm','Lapis.esm','Vessel.esp'],
    detached:['Copper.esm','Lapis.esm']}[mode];
  assert.deepEqual(row.plugins.slice(1).map(p=>p.name),names);
  assert.equal(row.localReference,local);
  const form=mode==='detached'?cup.id:mode==='shifted'?0x02000800:local;
  return verifyTarget(row,form,mode==='detached'?cup.name:'Lapis Cup');
}
