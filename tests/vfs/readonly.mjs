import {test} from 'node:test';
import assert from 'node:assert/strict';
import {mountReadOnly,relative} from '../../web/vfs/readonly.mjs';

const layer=(id,obj)=>({id,source:{
  files:Object.entries(obj).map(([path,data])=>({path,bytes:data.length})),
  readAt:async(path,p,n)=>new TextEncoder().encode(obj[path].slice(p,p+n))
}});
const base=layer('game',{'Data/Oblivion.esm':'tes4','Data/game.bsa':'bsa','Data/Textures/X.dds':'first'});
const mod=layer('red',{'data/textures/x.DDS':'second'});
test('consistent overlay, fixed handle generation and shared duplicate cursor',async()=>{
  const v=mountReadOnly([base,mod],3);
  const h=v.open('DATA\\TEXTURES\\X.DDS'), dup=v.duplicate(h), other=v.open('data/textures/x.dds');
  const next=mountReadOnly([base],4);
  assert.equal(next.stat('data/textures/x.dds').provider,'game');
  assert.deepEqual(v.list('Data/Textures','?.dds'),[v.info(h)]);
  assert.deepEqual(v.info(h).providers,['game','red']);
  assert.equal(v.list('Data','*.*').length,3);
  const data=await Promise.all([v.read(h,2),v.read(dup,2),v.read(other,2),v.readAt(h,0,1)]);
  assert.deepEqual(data.map(x=>new TextDecoder().decode(x)),['se','co','se','s']);
  v.close(h);
  assert.equal(await v.seek(dup,-1,2),5);
  assert.deepEqual([...(await v.read(dup,8))],[100]);
  assert.equal((await v.read(dup,1)).length,0);
  assert.throws(()=>v.info(h),/closed/);
  assert.throws(()=>v.open('Data/game.bsa','w'),/read only/);
  await assert.rejects(v.seek(dup,-1),/seek/);
});
test('reject aliases, unsafe paths, native files and base replacements',()=>{
  for (const path of ['../x','C:/game','/data','Data/NUL.txt','Data//x','Data/a.','Data/../x','Data/test:stream'])
    assert.throws(()=>relative(path));
  for (const path of ['Data/oblivion.ESM','Data/game.BSA','Data/plugin.dll','Data/x.ess','Data/game.bsa/x'])
    assert.throws(()=>mountReadOnly([base,layer('bad',{[path]:'x'})],2));
  assert.throws(()=>mountReadOnly([layer('dup',{'Data/A':'x','data/a':'y'})],1),/collision/);
});
