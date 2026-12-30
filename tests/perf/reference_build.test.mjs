import test from 'node:test';
import assert from 'node:assert/strict';
import {dispatchObjects,scanEngine,leanEngine,coldEngine,coldLeanEngine,zeroEngine,zeroLeanEngine,planeEngine,frontierEngine,frontierLeanEngine,watchEngine,watchLeanEngine,bitmapEngine,bitmapLeanEngine,combinedEngine,combinedLeanEngine,combinedTransformEngine,combinedTransformLeanEngine,storePairLeanEngine,
  listMissEngine,listMissLeanEngine,objectListEngine,objectListLeanEngine,pairedBlockLengths,expectedEngineParent,isScanEngine}
  from '../../tools/perf/reference_build.mjs';

test('only the measured scan build can append its one verified reference object',()=>{
  const driver={source:'driver.cpp'},prefix={source:'prefix.cpp',
    sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const trial={objects:[driver,prefix],latePrefix:true,wasm:{sha256:scanEngine}};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  assert.equal(trial.objects.length,2);
  for(const override of [{objects:[prefix,driver]},{objects:[driver,prefix,prefix]},
      {objects:[driver,{...prefix,sha256:'0'.repeat(64)}]},{latePrefix:false},
      {wasm:{sha256:'0'.repeat(64)}}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object|dispatch build/);
  assert.equal(dispatchObjects({objects:trial.objects}),trial.objects);
});

test('bind plane controls to their own late object and reject swapped builds',()=>{
  const driver={source:'driver.cpp'};
  const plane={source:'prefix.cpp',sha256:'fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4'};
  const scan={source:'prefix.cpp',sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const trial={objects:[driver,plane],latePrefix:true,wasm:{sha256:planeEngine}};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  for (const override of [{objects:[driver,scan]},{wasm:{sha256:scanEngine}},
      {objects:[driver,scan,plane]},{objects:[plane,driver]},{latePrefix:false}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object/);
});

test('only the pinned lean derivative shares the original scan prefix and must identify its base',()=>{
  assert.equal(leanEngine,'6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc');
  const driver={source:'driver.cpp'},prefix={source:'prefix.cpp',
    sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const raw={objects:[driver,prefix],latePrefix:true,wasm:{sha256:leanEngine}};
  const postLink={mode:'lean',base:scanEngine};
  const trial={...raw,postLink};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  assert.deepEqual(trial.objects,[driver,prefix]);
  assert.throws(()=>dispatchObjects(raw),/postLink/);
  for (const bad of [null,false,{},[],{mode:'lean'},{base:scanEngine},{...postLink,base:leanEngine},
      {...postLink,base:planeEngine},{...postLink,mode:'other'},{...postLink,extra:true}])
    assert.throws(()=>dispatchObjects({...raw,postLink:bad}),/postLink/);
  for (const sha256 of [scanEngine,planeEngine,leanEngine.toUpperCase(),'0'.repeat(64)])
    assert.throws(()=>dispatchObjects({...trial,wasm:{sha256}}),/postLink/);
  for (const override of [{objects:[prefix,driver]},{objects:[driver,prefix,prefix]},
      {objects:[driver,{...prefix,sha256:'0'.repeat(64)}]},{latePrefix:false}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object/);
});

test('pin measured cold scan and zero STOS engine hashes',()=>{
  assert.equal(coldEngine,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
  assert.equal(coldLeanEngine,'76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822');
  assert.equal(zeroEngine,'1956dce27cc8f7e9f6bf803548cf185cc021a1c2b848c2c6dbe2daa6b30fe842');
  assert.equal(zeroLeanEngine,'c27e4838ac534993221fb1a7a3459efbaa179958f37d9066b6574df5c209ce89');
});

const cold={source:'driver.cpp',sha256:'42fa4aa3adb51b9e5a507a7b02b52cf6ed58cca06baef4ae6ad4c227733cb3d8'};
const zero={source:'driver.cpp',sha256:'b499669b28b13782e21b1e9221f9625299a07a08cc90f198dae3fc1fc74ae0c2'};
for (const [name,engine,stripped,driver,other,otherBase] of [
  ['combined-transform',combinedTransformEngine,combinedTransformLeanEngine,{source:'driver.cpp',sha256:'0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40'},cold,combinedEngine],
  ['combined',combinedEngine,combinedLeanEngine,{source:'driver.cpp',sha256:'9472f99aa794a91483f3f2555ed6a368e005c685a13c1948cd256380a668ea97'},cold,coldEngine],
  ['bitmap wrappers',bitmapEngine,bitmapLeanEngine,{source:'driver.cpp',sha256:'71ba1ded953fb31fb6b6ed1b0e3e48a8b9308069bbdcb10f526fd346fa2f1851'},cold,coldEngine],
  ['watch pair',watchEngine,watchLeanEngine,cold,zero,coldEngine],
  ['frontier',frontierEngine,frontierLeanEngine,cold,zero,coldEngine],
  ['cold scan',coldEngine,coldLeanEngine,cold,zero,zeroEngine],
  ['zero STOS',zeroEngine,zeroLeanEngine,zero,cold,coldEngine]
]) test('pin '+name+' driver, late prefix and exact full/lean pairing together',()=>{
  const prefix={source:'prefix.cpp',sha256:engine===frontierEngine?
    '10fe775c7a92d4feda518e149ed401faca5ad621f04ee86bed3a8511b6019f5b':'a846585b0a93c85fb883773f7c62b1f5fbec85b29469174403ff2da1139fea96'};
  const scan={...prefix,sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const original={...driver,sha256:'2718012145692c6c608cc1e095a84f2bd6d47464e5414c916d99abce105e1d97'};
  const full={objects:[driver,prefix],latePrefix:true,wasm:{sha256:engine}};
  if (engine===watchEngine) {
    assert.throws(()=>dispatchObjects(full),/watchPair/);
    full.watchPair={baseline:coldEngine,sites:606063,functions:240460,savedBytes:6099604};
    assert.throws(()=>dispatchObjects({...full,watchPair:{...full.watchPair,sites:1}}),/watchPair/);
  }
  const postLink={mode:'lean',base:engine};
  const lean={...full,wasm:{sha256:stripped},postLink};
  for (const trial of [full,lean]) {
    assert.deepEqual(dispatchObjects(trial),[driver]);
    assert.equal(trial.objects.length,2);
    for (const objects of [[other,prefix],[original,prefix],[prefix],[driver,driver,prefix],[driver,original,prefix]])
      assert.throws(()=>dispatchObjects({...trial,objects}),/scan driver/);
    for (const objects of [[driver,scan],[prefix,driver],[driver,prefix,prefix],[driver]])
      assert.throws(()=>dispatchObjects({...trial,objects}),/scan object/);
    assert.throws(()=>dispatchObjects({...trial,latePrefix:false}),/scan object/);
  }
  for (const wrong of [{...full,postLink},{...full,wasm:lean.wasm},
      {...lean,postLink:{mode:'lean',base:scanEngine}},{...lean,postLink:{...postLink,extra:0}},
      {...lean,postLink:{mode:'lean',base:otherBase}},
      {...lean,postLink:{mode:'other',base:engine}},{...lean,wasm:{sha256:leanEngine}}])
    assert.throws(()=>dispatchObjects(wrong),/postLink|watchPair/);
  for (const sha256 of [scanEngine,planeEngine,engine.toUpperCase()])
    assert.throws(()=>dispatchObjects({...full,wasm:{sha256}}),/scan object|dispatch build/);
});

test('store-pair lean requires its exact edit count and the original transform objects',()=>{
  assert.equal(storePairLeanEngine,'ae8bf5ca791f347f332d06c665018f8b0c40697c4c6d7a489eec2db1194cd1ec');
  assert.equal(isScanEngine(storePairLeanEngine),true);
  const driver={source:'driver.cpp',sha256:'0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40'};
  const prefix={source:'prefix.cpp',sha256:'a846585b0a93c85fb883773f7c62b1f5fbec85b29469174403ff2da1139fea96'};
  const raw={objects:[driver,prefix],latePrefix:true,wasm:{sha256:storePairLeanEngine}};
  const postLink={mode:'store-pair-lean',base:combinedTransformEngine,sites:12185};
  const trial={...raw,postLink};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  assert.throws(()=>dispatchObjects(raw),/postLink/);
  for (const bad of [null,{mode:'lean',base:combinedTransformEngine},{...postLink,mode:'lean'},
      {mode:postLink.mode,base:postLink.base},{...postLink,sites:'12185'},{...postLink,sites:12184},
      {...postLink,base:combinedTransformLeanEngine},{...postLink,base:combinedEngine},{...postLink,extra:true}])
    assert.throws(()=>dispatchObjects({...raw,postLink:bad}),/postLink/);
  for (const sha256 of [combinedTransformEngine,combinedTransformLeanEngine,combinedLeanEngine,'0'.repeat(64)])
    assert.throws(()=>dispatchObjects({...trial,wasm:{sha256}}),/postLink/);
  for (const objects of [[cold,prefix],[driver,driver,prefix],[prefix]])
    assert.throws(()=>dispatchObjects({...trial,objects}),/scan driver/);
  for (const objects of [[driver,{...prefix,sha256:'0'.repeat(64)}],[prefix,driver],[driver,prefix,prefix]])
    assert.throws(()=>dispatchObjects({...trial,objects}),/scan object/);
  assert.throws(()=>dispatchObjects({...trial,latePrefix:false}),/scan object/);
  assert.throws(()=>dispatchObjects({...trial,watchPair:{}}),/watchPair/);
});

test('list miss pins its late object and rejects mixed store pair metadata',()=>{
  assert.equal(listMissEngine,'de112dd2c70560930a4a346a7aeec2e42dbb77e219b0a0ace27436eec7a7ecb2');
  assert.equal(listMissLeanEngine,'7059923b76d058f8fa73e5332d563f3b846a0f933e3f58558b85e2a1900cd7b0');
  const driver={source:'driver.cpp',sha256:'0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40'};
  const prefix={source:'prefix.cpp',sha256:'1809b1681c920fcf16aa8ce87ac24235c80540c0d58dcfb16fc8572ac279852e'};
  const other={...prefix,sha256:'a846585b0a93c85fb883773f7c62b1f5fbec85b29469174403ff2da1139fea96'};
  const full={objects:[driver,prefix],latePrefix:true,wasm:{sha256:listMissEngine}};
  const postLink={mode:'list-miss-lean',base:listMissEngine,sites:12185};
  const lean={...full,wasm:{sha256:listMissLeanEngine},postLink};
  for (const trial of [full,lean]) {
    assert.equal(isScanEngine(trial.wasm.sha256),true);
    assert.deepEqual(dispatchObjects(trial),[driver]);
    for (const objects of [[cold,prefix],[driver,driver,prefix],[prefix]])
      assert.throws(()=>dispatchObjects({...trial,objects}),/scan driver/);
    for (const objects of [[driver,other],[prefix,driver],[driver,prefix,prefix]])
      assert.throws(()=>dispatchObjects({...trial,objects}),/scan object/);
    assert.throws(()=>dispatchObjects({...trial,latePrefix:false}),/scan object/);
    assert.throws(()=>dispatchObjects({...trial,watchPair:{}}),/watchPair/);
  }
  assert.throws(()=>dispatchObjects({...full,postLink}),/postLink/);
  assert.throws(()=>dispatchObjects({...full,wasm:lean.wasm}),/postLink/);
  assert.throws(()=>dispatchObjects({...full,wasm:{sha256:combinedTransformEngine}}),/scan object/);
  for (const bad of [null,{...postLink,mode:'store-pair-lean'},{...postLink,mode:'lean'},
      {...postLink,base:combinedTransformEngine},{...postLink,base:listMissLeanEngine},
      {mode:postLink.mode,base:listMissEngine},{...postLink,sites:'12185'},
      {...postLink,sites:12184},{...postLink,extra:true}])
    assert.throws(()=>dispatchObjects({...lean,postLink:bad}),/postLink/);
  assert.throws(()=>dispatchObjects({...lean,wasm:{sha256:storePairLeanEngine}}),/postLink/);
});

test('object chain requires both the new driver and the existing list prefix',()=>{
  const driver={source:'driver.cpp',sha256:'319730cb56a0251953ed2a6f8f7f74c1dcc0eed400655134c031b2afdc9d3ec1'};
  const prefix={source:'prefix.cpp',sha256:'1809b1681c920fcf16aa8ce87ac24235c80540c0d58dcfb16fc8572ac279852e'};
  const older={...driver,sha256:'0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40'};
  const full={objects:[driver,prefix],latePrefix:true,wasm:{sha256:objectListEngine}};
  const postLink={mode:'object-list-lean',base:objectListEngine,sites:12185};
  const lean={...full,wasm:{sha256:objectListLeanEngine},postLink};
  for(const build of [full,lean]) {
    assert.ok(isScanEngine(build.wasm.sha256));
    assert.deepEqual(dispatchObjects(build),[driver]);
    for(const objects of [[older,prefix],[driver,{...prefix,sha256:driver.sha256}],[driver,driver,prefix]])
      assert.throws(()=>dispatchObjects({...build,objects}));
  }
  for(const bad of [{base:listMissEngine},{mode:'list-miss-lean'},{sites:12186}])
    assert.throws(()=>dispatchObjects({...lean,postLink:{...postLink,...bad}}),/postLink/);
  assert.throws(()=>dispatchObjects({...full,wasm:{sha256:listMissEngine}}));
});

test('compression anchors select the full parent for the exact paired engine only',()=>{
  const stack='d8300c31d25649b5425a759a1aaa6086d89ab307fa9ce464c9de91ad1e7a110e';
  assert.equal(expectedEngineParent(objectListLeanEngine,stack),objectListEngine);
  assert.throws(()=>expectedEngineParent(objectListLeanEngine,listMissEngine),/wrong previous/);
  assert.equal(expectedEngineParent(listMissLeanEngine,stack),listMissEngine);
  assert.equal(expectedEngineParent(storePairLeanEngine,stack),combinedTransformEngine);
  for (const sha of [listMissEngine,combinedTransformEngine,combinedTransformLeanEngine,leanEngine,stack])
    assert.throws(()=>expectedEngineParent(sha,stack),/unexpected engine parent/);
  for (const sha of [listMissLeanEngine,storePairLeanEngine])
    assert.throws(()=>expectedEngineParent(sha,undefined),/unexpected engine parent/);
  for (const previous of [listMissEngine,storePairLeanEngine,combinedTransformEngine])
    assert.throws(()=>expectedEngineParent(listMissLeanEngine,previous),/wrong previous/);
});

test('only the pinned object pair moves the driver growth ahead of the old suffix',()=>{
  const layout=Array(115).fill(1<<20);
  layout[4]=926720;
  layout[107]=162639;
  layout[114]=753053;
  const sibling=layout.slice();
  sibling[107]=160984;
  const result=pairedBlockLengths(objectListLeanEngine,objectListEngine,layout);
  assert.deepEqual(result,[1<<20,1655,...sibling.slice(1)]);
  assert.equal(result.reduce((s,n)=>s+n,0),119282924);
  assert.equal(layout[107],162639);
  assert.equal(pairedBlockLengths(listMissLeanEngine,objectListEngine,layout),layout);
  assert.equal(pairedBlockLengths(objectListLeanEngine,listMissEngine,layout),layout);
  for (const bad of [layout.slice(1),layout.with(4,926721),layout.with(107,160984),layout.with(1,0)])
    assert.throws(()=>pairedBlockLengths(objectListLeanEngine,objectListEngine,bad),/anchor layout/);
});
