import {test} from 'node:test';
import {strict as assert} from 'node:assert';
import {cup,readCup,renameCup} from '../../tools/mod_cup_fixture.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {readHeader} from '../../web/vfs/plugins.mjs';
import {imageProfile} from '../../tools/profile_source.mjs';

function field(tag,bytes) {
  const header=Buffer.alloc(6);
  header.write(tag);
  header.writeUInt16LE(bytes.length,4);
  return Buffer.concat([header,bytes]);
}
function sample() {
  const record=Buffer.concat([Buffer.alloc(20),field('EDID',Buffer.from('TestCup\0')),
    field('FULL',Buffer.from(cup.name+'\0')),field('DATA',Buffer.from([1,2,3,4]))]);
  record.write('MISC');
  record.writeUInt32LE(record.length-20,4);
  record.writeUInt32LE(cup.id,12);
  return record;
}
test('cup fixture changes only FULL and the records containing its new length',async()=>{
  const original=sample();
  const bytes=renameCup(original,'Copper Cup');
  assert.deepEqual(original,sample());
  const source={files:[{path:'Data/Test.esp',bytes:bytes.length}],
    async readAt(path,pos,size){return bytes.subarray(pos,pos+size);}};
  const {masters}=await readHeader(mountReadOnly([{id:'test',source}],1),'Test.esp');
  assert.deepEqual(masters,['Oblivion.esm']);
  assert.equal(bytes.readUInt32LE(30),2);
  assert.equal(bytes.readUInt32LE(75),bytes.length-71);
  assert.equal(bytes.toString('ascii',79,83),'MISC');
  assert.equal(bytes.readUInt32LE(95),bytes.length-111);
  const name=original.indexOf('Tan Cup');
  const record=bytes.subarray(91);
  assert.deepEqual(record.subarray(8,name-2),original.subarray(8,name-2));
  assert.equal(record.readUInt16LE(name-2),11);
  assert.equal(record.toString('ascii',name,name+11),'Copper Cup\0');
  assert.deepEqual(record.subarray(name+11),original.subarray(name+8));
});
test('reject non-target forms and incomplete or ambiguous fields',()=>{
  const bad=sample();
  bad.writeUInt32LE(1,12);
  const duplicate=sample();
  duplicate.write('FULL',duplicate.indexOf('DATA'));
  const truncated=sample();
  truncated.writeUInt16LE(0xffff,truncated.indexOf('FULL')+4);
  for (const input of [bad,duplicate,truncated,sample().subarray(0,-1),Buffer.alloc(8)]) assert.throws(()=>renameCup(input,'New Cup'));
  assert.throws(()=>renameCup(sample(),'A\0B Cup'));
});
const image=process.env.REOBLIVION_IMAGE;
test('local cup fixture uses only the pinned original 208-byte record',{skip:!image},async()=>{
  const reads=[];
  const {mount}=await imageProfile(image,{onRead:r=>reads.push(r)});
  const record=await readCup({async readAt(path,pos,size){
    const h=mount.open(path);
    try {return await mount.readAt(h,pos,size);} finally {mount.close(h);}
  }});
  assert.equal(renameCup(record,'Lapis Cup').length,301);
  assert.deepEqual(reads,[{name:'Data/Oblivion.esm',offset:5986957,size:208}]);
});
