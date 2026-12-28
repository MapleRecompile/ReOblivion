import {test} from 'node:test';
import {readFile} from 'node:fs/promises';
import {strict as assert} from 'node:assert';
import {cup,readCup,renameCup,verifyCup} from '../../tools/mod_cup_fixture.mjs';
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

test('prison cup evidence ties plugin order to targeting, pickup and both displayed names',async()=>{
  const path=new URL('../../reports/tes4-1.0.228-cb6aa2fb/mod-cup.json',import.meta.url);
  const {game,wasmSha256,sourceSha256,results}=JSON.parse(await readFile(path));
  assert.equal(game,'tes4-1.0.228-cb6aa2fb');
  assert.match(wasmSha256,/^[a-f0-9]{64}$/);
  assert.equal(sourceSha256,cup.sha256);
  assert.deepEqual(results.map(r=>r.mode),['base','single','forward','reverse','disabled']);
  assert.deepEqual(results.map(verifyCup),['Tan Cup','Copper Cup','Lapis Cup','Copper Cup','Tan Cup']);
  assert.equal(new Set(results.map(r=>r.fingerprint)).size,5);
  const [base,single,forward,reverse,disabled]=results;
  assert.deepEqual(disabled.plugins,base.plugins);
  assert.equal(single.plugins[1].sha256,forward.plugins[1].sha256);
  assert.equal(forward.plugins[1].sha256,reverse.plugins[2].sha256);
  assert.equal(forward.plugins[2].sha256,reverse.plugins[1].sha256);
  for (const mutate of [
    r=>r.hud[0].text='Copper Cup',
    r=>r.inventory[1].text='Tan Cup',
    r=>r.inventory[1].parent[0]++,
    r=>r.pickup.states[1].selected++,
    r=>r.pickup.states[2].count=0,
    r=>r.aimDraws=[],
    r=>r.bagDraws=[]
  ]) {
    const copy=structuredClone(forward);
    mutate(copy);
    assert.throws(()=>verifyCup(copy));
  }
});
