import { readFiles, listPath } from '../../web/vfs/read_files.mjs';
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { imageProfile } from '../../tools/profile_source.mjs';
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
  const reads=[];
  const {mount:v}=await imageProfile(process.env.REOBLIVION_IMAGE,{onRead:r=>reads.push(r)});
  const {ordered:[entry]}=await previewPlugins(v,['Oblivion.esm']);
  assert.deepEqual(reads.map(r=>[r.name,r.offset,r.size]),
    [['Data/Oblivion.esm',0,20],['Data/Oblivion.esm',20,744]]);
  const h=v.open('Data/Oblivion.esm');
  await assert.rejects(v.readAt(h,0,131073),/unsupported/);
  v.close(h);
  assert.equal(entry.version,Math.fround(.8));
  assert.equal(entry.master,true);
  assert.deepEqual(entry.masters,[]);
});

test('optional Plugins.txt follows preview order and has independent read-only cursors',async()=>{
  const v=mount({'Addon.esp':plugin(false,'Oblivion.esm')});
  const pluginPlan=await previewPlugins(v,['Addon.esp','Oblivion.esm']);
  const guest=new Uint8Array(131072), view=new DataView(guest.buffer);
  const path=65536, out=69000, count=70000;
  guest.set(Buffer.from(listPath),path);
  const open=[path,0x80000000,3,0,3,128,0];
  assert.deepEqual(readFiles(guest).call('CreateFileA',open),{eax:0xffffffff,error:2});
  assert.throws(()=>readFiles(guest,{mount:v,pluginPlan:{...pluginPlan,generation:1}}),/generation/);
  assert.throws(()=>readFiles(guest,{mount:v,pluginPlan:{...pluginPlan,ordered:[...pluginPlan.ordered].reverse()}}),/invalid/);
  const {call,stats}=readFiles(guest,{mount:v,pluginPlan},{call:()=>2},{call:()=>3});
  assert.equal(call('GetFileType',[1]),2);
  assert.equal(call('CloseHandle',[1]),3);
  assert.ok(call('CreateFileA',[path,0x40000000,...open.slice(2)]).pending);
  const h=call('CreateFileA',open).eax;
  const setPath=s=>guest.set(Buffer.from(s+'\0'),path);
  for (const part of ['..','other','../Oblivion']) {
    setPath(listPath.replace('Plugins.txt',part+'/Plugins.txt'));
    assert.equal(call('CreateFileA',open).pending,'unmounted file');
  }
  setPath(listPath.replace('Plugins.txt','.\\PLUGINS.TXT'));
  assert.deepEqual(readFiles(guest).call('CreateFileA',open),{eax:0xffffffff,error:2});
  assert.ok(call('CreateFileA',[path,0x40000000,...open.slice(2)]).pending);
  const h2=call('CreateFileA',open).eax;
  const expected='Oblivion.esm\r\nAddon.esp\r\n';
  assert.equal(call('GetFileSize',[h,0]).eax,expected.length);
  assert.equal(call('GetFileType',[h]).eax,1);
  const read=(handle,n)=> {
    assert.equal(call('ReadFile',[handle,out,n,count,0]).eax,1);
    return Buffer.from(guest.subarray(out,out+view.getUint32(count,true))).toString();
  };
  assert.equal(read(h,4),'Obli');
  assert.equal(read(h2,256),expected);
  assert.equal(read(h2,256),'');
  assert.equal(call('SetFilePointer',[h,-5>>>0,0,1]).error,131);
  assert.equal(read(h,256),expected.slice(4));
  assert.equal(call('SetFilePointer',[h,-2>>>0,0,2]).eax,expected.length-2);
  assert.equal(read(h,3),'\r\n');
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.equal(call('ReadFile',[h,out,1,count,0]).error,6);
  assert.equal(call('CloseHandle',[h2]).eax,1);
  assert.equal(stats().handles,0);
});
