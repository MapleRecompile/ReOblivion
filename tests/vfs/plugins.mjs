import { test } from 'node:test';
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mountReadOnly } from '../../web/vfs/readonly.mjs';
import { previewPlugins, readHeader } from '../../web/vfs/plugins.mjs';

function record(tag,data) {
  const head=Buffer.alloc(6);
  head.write(tag);
  head.writeUInt16LE(data.length,4);
  return Buffer.concat([head,data]);
}
function plugin(master,...deps) {
  const head=Buffer.alloc(20), hedr=Buffer.alloc(12);
  hedr.writeFloatLE(0.8);
  const body=Buffer.concat([record('HEDR',hedr),...deps.flatMap(name=>[
    record('MAST',Buffer.from(name+'\0')),record('DATA',Buffer.alloc(8))])]);
  head.write('TES4');
  head.writeUInt32LE(body.length,4);
  head.writeUInt32LE(Number(master),8);
  return Buffer.concat([head,body]);
}
function layer(id,files) {
  return {id,source:{files:Object.entries(files).map(([path,b])=>({path:'Data/'+path,bytes:b.length})),
    readAt:async(path,pos,size)=>files[path.slice(5)].subarray(pos,pos+size)}};
}
const game=layer('base',{'Oblivion.esm':plugin(true)});
const mount=extra=>mountReadOnly([game,layer('mod',extra)],42);
test('stable master-first preview keeps declared dependency order and virtual times',async()=>{
  const v=mount({'A.esm':plugin(true,'Oblivion.esm'),'B.esp':plugin(false,'A.esm','Oblivion.esm'),
    'C.esp':plugin(false,'B.esp'),'Side.esp':plugin(false)});
  const preview=await previewPlugins(v,['C.esp','Side.esp','B.esp','a.esm','Oblivion.esm']);
  assert.deepEqual(preview.ordered.map(p=>p.name),['Oblivion.esm','A.esm','Side.esp','B.esp','C.esp']);
  assert.deepEqual(preview.ordered[3].masters,['A.esm','Oblivion.esm']);
  assert.equal(preview.ordered[1].modifiedMs-preview.ordered[0].modifiedMs,120000);
});
test('missing dependency, cycle, inconsistent flags, corrupt pairs and sizes',async()=>{
  const v=mount({'b.esp':plugin(false,'a.esp'),'a.esp':plugin(false,'b.esp')});
  await assert.rejects(previewPlugins(v,['Oblivion.esm','a.esp']),/a.esp -> b.esp/);
  await assert.rejects(previewPlugins(v,['Oblivion.esm','a.esp','b.esp']),/cycle/);
  await assert.rejects(previewPlugins(v,['Oblivion.esm','a.esp','A.ESP']),/unique/);
  const bad=plugin(false,'Oblivion.esm');
  bad.write('XXXX',bad.length-14);
  for (const p of [bad,plugin(true),plugin(false).subarray(0,23),plugin(false,'a.esp','A.esp')])
    await assert.rejects(readHeader(mount({'bad.esp':p}),'bad.esp'));
});
test('real S1 master, reading only its TES4 header',{skip:!process.env.REOBLIVION_IMAGE},async()=>{
  const raw=execFileSync('python3',['-c',`
from tools.image.source import open_source
from pathlib import Path
import os,sys
with open_source(Path(os.environ['REOBLIVION_IMAGE']),image=True) as s:
    sys.stdout.buffer.write(s.read_at('Data/Oblivion.esm',0,764))
`]);
  const v=mountReadOnly([layer('game',{'Oblivion.esm':raw})],1);
  const {ordered:[entry]}=await previewPlugins(v,['Oblivion.esm']);
  assert.equal(entry.version,Math.fround(.8));
  assert.equal(entry.master,true);
  assert.deepEqual(entry.masters,[]);
});
