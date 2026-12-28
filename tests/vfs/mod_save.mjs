import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readSavePlugins,compareSavePlugins} from '../../web/mods/save.mjs';

const master='Oblivion.esm',width=256,height=192;
function fixture(names,location='Testing',player='A') {
  const bstr=text=>Buffer.concat([Buffer.of(text.length),Buffer.from(text,'latin1')]);
  const header=Buffer.concat([Buffer.alloc(42),bstr(player+'\0'),Buffer.of(1,0),bstr(location+'\0')]);
  const end=header.length+36+width*height*3;
  const bytes=Buffer.concat([header,Buffer.alloc(end-header.length),Buffer.of(names.length),
    ...names.map(bstr),Buffer.alloc(4)]);
  bytes.write('TES4SAVEGAME');
  bytes[13]=125;
  bytes.writeUInt32LE(end-38,34);
  bytes.writeUInt32LE(width*height*3+8,header.length+24);
  bytes.writeUInt32LE(width,header.length+28);
  bytes.writeUInt32LE(height,header.length+32);
  return {end,bytes};
}
test('read variable-length header and 255 plugin slots without loading screenshot or entire save',async()=>{
  const names=[master,...Array.from({length:254},(_,i)=>String(i).padStart(251,'a')+'.esp')];
  const {bytes,end}=fixture(names,'x'.repeat(254),'y'.repeat(254));
  const reads=[];
  const file={size:bytes.length,name:'old.BAK',slice(start,stop) {
    reads.push([start,stop]);
    return new Blob([bytes.subarray(start,stop)]);
  }};
  assert.deepEqual(await readSavePlugins(file),names);
  assert.deepEqual(reads,[[0,592],[end,end+1],[end+1,bytes.length]]);
  assert.ok(reads.every(([a,b])=>b-a<=65536));
  const normal=new File([fixture([master,'Check.esp']).bytes],'quicksave.ESS');
  assert.deepEqual(await readSavePlugins(normal),[master,'Check.esp']);
});

test('reject malformed headers, out-of-bounds sizes, unsafe names and partial name tables',async()=>{
  const read=(bytes,name='test.ess')=>readSavePlugins(new File([bytes],name));
  const {bytes,end}=fixture([master,'A.esp']);
  for (const offset of [0,13,34,42,44,end-4-width*height*3,end,end+1]) {
    const damaged=Buffer.from(bytes);
    damaged[offset]^=255;
    await assert.rejects(read(damaged));
  }
  for (const length of [12,14,42,54,end,end+5,bytes.length-1]) await assert.rejects(read(bytes.subarray(0,length)));
  for (const names of [[],['A.esp'],[master,'x.esp','X.ESP'],[master,'A.DLL'],[master,'../A.esp'],
    [master,'a\\b.esp'],[master,'NUL.ESP'],[master,'#a.esp'],[master,'a\0.esp'],[master,'é.esp']])
    await assert.rejects(read(fixture(names).bytes));
  await assert.rejects(read(bytes,'test.exe'));
});

test('added or missing plugins do not imply relative order changed',()=>{
  const names=[master,'A.esp','B.esp','C.esp'];
  assert.equal(compareSavePlugins(names,names.map(x=>x.toUpperCase())).matches,true);
  const diff=compareSavePlugins(names,[master,'Extra.esp','B.esp','C.esp']);
  assert.deepEqual(diff,{matches:false,missing:['A.esp'],extra:['Extra.esp'],reordered:false});
  assert.equal(compareSavePlugins(names,[master,'C.esp','B.esp']).reordered,true);
});
