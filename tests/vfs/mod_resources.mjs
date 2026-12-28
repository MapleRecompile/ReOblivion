import {strict as assert} from 'node:assert';
import {test} from 'node:test';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {auditModResources} from '../../web/vfs/mod_resources.mjs';
import {imageProfile} from '../../tools/profile_source.mjs';

const a='Data/Menus/Menu.xml',b='Data/Menus/x.xml',archive='Data/One.bsa';
const paths=[a,b],archives=[archive],selection={paths,archives};
const names=Buffer.from('Menu.xml\0x.xml\0'),folder=Buffer.from('Menus\0');
const block=53+folder.length,namesStart=block+32,indexBytes=namesStart+names.length;
function makeBsa() {
  const out=Buffer.alloc(indexBytes+12);
  const put=(n,v)=>out.writeUInt32LE(v,n);
  [0x415342,103,36,7,1,2,folder.length,names.length,0].forEach((v,i)=>put(i*4,v));
  put(44,2);put(48,52+names.length);
  out[52]=folder.length;
  folder.copy(out,53);
  put(block+8,8);put(block+12,indexBytes);
  put(block+24,0x40000004);put(block+28,indexBytes+8);
  names.copy(out,namesStart);
  return out;
}

function layer(id,files,calls=[]) {
  return {id,source:{
    files:Object.entries(files).map(([path,data])=>({path,bytes:data.length,fatTime:11})),
    async readAt(path,pos,size) {
      calls.push([path,pos,size]);
      return files[path].slice(pos,pos+size);
    }
  }};
}

test('explicit, metadata-only BSA scan separates loose precedence from completed reads',async()=>{
  const calls=[];
  const base=layer('base',{[archive]:makeBsa()},calls);
  const red=layer('red',{[a]:Buffer.from('red')},calls);
  const blue=layer('blue',{[a.toUpperCase()]:Buffer.from('blue'),'Data/Two.bsa':makeBsa()},calls);
  const plain=await auditModResources(mountReadOnly([base,red],1),{paths});
  assert.deepEqual(plain.snapshot().resources[0].members,[]);
  assert.deepEqual(calls,[]);
  const {mount,snapshot}=await auditModResources(mountReadOnly([base,red,blue],2),
    {paths,archives:[archive,'Data/Two.bsa']});
  const initial=snapshot();
  assert.equal(initial.generation,2);
  for (const [path,pos,size] of calls) assert.ok(path.endsWith('.bsa') && pos+size<=indexBytes);
  assert.equal(calls.reduce((sum,r)=>sum+r[2],0),2*indexBytes);
  const [first,second]=initial.resources;
  assert.deepEqual(first.loose.providers,['red','blue']);
  assert.equal(first.loose.provider,'blue');
  assert.equal(first.checks,0);
  assert.equal(first.loose.reads,0);
  assert.equal(second.loose,null);
  assert.deepEqual(first.members.map(r=>[r.provider,r.compressed,r.reads]),
    [['base',true,0],['blue',true,0]]);
  assert.equal(second.members[0].compressed,false);
  assert.equal(mount.has(b),false);
  assert.equal(mount.stat(a).provider,'blue');
  assert.equal(mount.list('Data/Menus','*.xml').length,1);
  assert.throws(()=>mount.open(b),/not found/);
  const h=mount.open(a.replaceAll('/','\\'));
  assert.equal(String(await mount.readAt(h,0,50)),'blue');
  mount.close(h);
  const f=mount.open(archive);
  await mount.readAt(f,indexBytes-10,12);
  await mount.readAt(f,indexBytes+2,10);
  await mount.readAt(f,indexBytes+8,4);
  await assert.rejects(mount.readAt(f,indexBytes,-1),/invalid read/);
  mount.close(f);
  const [r,s]=snapshot().resources;
  assert.deepEqual([r.listings,r.checks,r.opens,r.loose.exact,r.loose.overlapBytes],[1,1,1,1,4]);
  assert.deepEqual([s.listings,s.checks,s.opens],[0,1,0]);
  assert.deepEqual(r.members.map(m=>[m.reads,m.exact,m.overlapBytes]),[[2,0,8],[0,0,0]]);
  assert.deepEqual(s.members.map(m=>[m.reads,m.exact,m.overlapBytes]),[[2,1,8],[0,0,0]]);
  assert.equal(first.members[0].reads,0);
  const reverse=await auditModResources(mountReadOnly([base,blue,red],3),selection);
  assert.equal(reverse.snapshot().resources[0].loose.provider,'red');
  const rollback=await auditModResources(mountReadOnly([base],4),selection);
  assert.equal(rollback.snapshot().resources[0].loose,null);
  assert.equal(snapshot().resources[0].loose.provider,'blue');
});

test('invalid archives fail closed and release the handle, including cancelled scans',async()=>{
  for (const corrupt of [
    d=>d[4]=104,d=>d[12]=4,d=>d.writeUInt32LE(400000,20),
    d=>d[48]++,d=>d[52]=250,d=>d[block+12]=0,
    d=>d[block+8]=255,d=>d[namesStart]=47,d=>d[namesStart]=255,
    d=>d[indexBytes-1]=32,d=>d.write('../xx',53)
  ]) {
    const data=makeBsa();
    corrupt(data);
    const m=mountReadOnly([layer('base',{[archive]:data})],1);
    let closed=0;
    await assert.rejects(auditModResources({...m,close(h){closed++;m.close(h);}},selection));
    assert.equal(closed,1);
  }
  const ctrl=new AbortController();
  const m=mountReadOnly([layer('base',{[archive]:makeBsa()})],1);
  let calls=0,closed=0;
  await assert.rejects(auditModResources({...m,close(h){closed++;m.close(h);},
    readAt(...args){calls++;ctrl.abort();return m.readAt(...args);}},
    {...selection,signal:ctrl.signal}),{name:'AbortError'});
  assert.deepEqual([calls,closed],[1,1]);
  await assert.rejects(auditModResources(m,{paths,signal:ctrl.signal}),{name:'AbortError'});
  for (const bad of [{paths:[]},{paths:[a,a.toUpperCase()]},{paths:[archive]},
    {paths:[a,'Data/../x']},{paths,archives:[archive,archive]},
    {paths:new Array(2049).fill(a)},{paths,archives:new Array(33).fill(archive)}])
    await assert.rejects(auditModResources(m,bad));
});

const image=process.env.REOBLIVION_IMAGE;
test('local image scans the six archive tables in bounded ranges, no payloads',{skip:!image},async()=>{
  const requests=[];
  const {mount}=await imageProfile(image,{onRead:r=>requests.push(r)});
  const audit=await auditModResources(mount,{
    paths:['Data/Menus/Options/Main_Menu.xml','Data/Textures/Menus/Loading/tes_oblivion_logo_final.dds',
      'Data/Music/Special/tes4title.mp3'],
    archives:mount.list('Data','*.bsa').map(row=>row.path)
  });
  const {indexes,resources:[menu,logo,title]}=audit.snapshot();
  assert.deepEqual(indexes.map(i=>[i.indexBytes,i.count]),[
    [744500,20182],[4244,115],[78213,1533],[686689,18041],[1802544,33198],[2409590,44582]]);
  assert.equal(menu.loose,null);
  assert.deepEqual([menu,logo].map(r=>r.members.map(m=>[m.offset,m.bytes,m.compressed,m.reads])),
    [[[6425136,6554,false,0]],[[580352539,107178,true,0]]]);
  assert.equal(title.loose.bytes,2662609);
  assert.deepEqual(title.members,[]);
  for (const {name,offset,size} of requests) {
    const index=indexes.find(i=>i.archive===name);
    assert.ok(size<=65536 && offset+size<=index.indexBytes);
  }
  assert.equal(requests.reduce((n,r)=>n+r.size,0),indexes.reduce((n,r)=>n+r.indexBytes,0));
});
