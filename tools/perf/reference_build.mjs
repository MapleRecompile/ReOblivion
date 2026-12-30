import measured from './dispatch_builds.json' with {type:'json'};

// This optional lookup build appends one object after libc. Keep the
// original object-by-object dispatch validation for the rest of the module.
export const scanEngine='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
export const leanEngine='6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc';
export const coldEngine='da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9';
export const coldLeanEngine='76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822';
export const zeroEngine='1956dce27cc8f7e9f6bf803548cf185cc021a1c2b848c2c6dbe2daa6b30fe842';
export const zeroLeanEngine='c27e4838ac534993221fb1a7a3459efbaa179958f37d9066b6574df5c209ce89';
export const frontierEngine='29c0e6d9f4cb6f3e1a144d66232b20e49ba8cfd3deb527aa99c298c951434ce0';
export const frontierLeanEngine='9a1080ba89291029b44af786060bad7e34773cc67494521bb338d4826207335a';
export const combinedTransformEngine='f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314';
export const combinedTransformLeanEngine='16ad377fe41f76c44b1c058460a4b9c825402f1058d1ee34e2b49c7a546baba3';
export const storePairLeanEngine='ae8bf5ca791f347f332d06c665018f8b0c40697c4c6d7a489eec2db1194cd1ec';
export const listMissEngine='de112dd2c70560930a4a346a7aeec2e42dbb77e219b0a0ace27436eec7a7ecb2';
export const listMissLeanEngine='7059923b76d058f8fa73e5332d563f3b846a0f933e3f58558b85e2a1900cd7b0';
export const objectListEngine='14650ca66371848843eaf97df63f43a1711ed60843e5f1ae7d63039988e3bca2';
export const objectListLeanEngine='f7d07887f5632003cd21a9aa877a6ae6a9eae03feed7c7a3199bbda5395b8106';
export const combinedEngine='e8b7a1af0eedbc8db0dab04f6e8f39ef5933a55793918648cc9a34be3274554c';
export const combinedLeanEngine='7a071cbb656db39a6c135d8e68bd4eced77abda46513c26f823326f2bbfe839c';
export const bitmapEngine='f8a55c0d7ca5062d56e0a34daee9243d751621da7f606607d0a0d72213c7a8ce';
export const bitmapLeanEngine='1212b34e95f52d1735c205be1c9b003f3b7bad95fe962da85b5a4e3e1471a96a';
export const watchEngine='efd842b8df80b46d48d4c710383620fca9d4e2e85332bb7f848f69acfa4b8200';
export const watchLeanEngine='94a192e9c511c2139fdfeaf47571a40af97da519c71db7e13f61183268a04a80';
export const planeEngine='3f73b7b18a8fae92ed0e44f93c4fb5559bbc0a6626249050164ee667733aaaf5';
const planePrefix='fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4';
const coldPrefix='a846585b0a93c85fb883773f7c62b1f5fbec85b29469174403ff2da1139fea96';
const bases=new Map([[leanEngine,scanEngine],[coldLeanEngine,coldEngine],[zeroLeanEngine,zeroEngine],[frontierLeanEngine,frontierEngine],[watchLeanEngine,watchEngine],
  [bitmapLeanEngine,bitmapEngine],[combinedLeanEngine,combinedEngine],
  [combinedTransformLeanEngine,combinedTransformEngine],[storePairLeanEngine,combinedTransformEngine],
  [listMissLeanEngine,listMissEngine],[objectListLeanEngine,objectListEngine]]);
const pairedModes=new Map([[storePairLeanEngine,'store-pair-lean'],[listMissLeanEngine,'list-miss-lean'],
  [objectListLeanEngine,'object-list-lean']]);
// The frontier variant changes the late object only. Zero STOS changes only the driver.
const coldDriver='42fa4aa3adb51b9e5a507a7b02b52cf6ed58cca06baef4ae6ad4c227733cb3d8';
const transformDriver='0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40';
const listPrefix='1809b1681c920fcf16aa8ce87ac24235c80540c0d58dcfb16fc8572ac279852e';
const scans=new Map([
  [scanEngine,{prefix:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'}],
  [coldEngine,{prefix:coldPrefix,driver:coldDriver}],
  [watchEngine,{prefix:coldPrefix,driver:coldDriver}],
  [combinedTransformEngine,{prefix:coldPrefix,driver:transformDriver}],
  [listMissEngine,{prefix:listPrefix,driver:transformDriver}],
  [objectListEngine,{prefix:listPrefix,driver:'319730cb56a0251953ed2a6f8f7f74c1dcc0eed400655134c031b2afdc9d3ec1'}],
  [combinedEngine,{prefix:coldPrefix,driver:'9472f99aa794a91483f3f2555ed6a368e005c685a13c1948cd256380a668ea97'}],
  [bitmapEngine,{prefix:coldPrefix,driver:'71ba1ded953fb31fb6b6ed1b0e3e48a8b9308069bbdcb10f526fd346fa2f1851'}],
  [frontierEngine,{prefix:'10fe775c7a92d4feda518e149ed401faca5ad621f04ee86bed3a8511b6019f5b',driver:coldDriver}],
  [zeroEngine,{prefix:coldPrefix,driver:'b499669b28b13782e21b1e9221f9625299a07a08cc90f198dae3fc1fc74ae0c2'}]
]);

export function isScanEngine(sha) {
  return scans.has(bases.get(sha)??sha);
}

// Only paired builds use two generations of local compression anchors.
export function expectedEngineParent(sha,previous) {
  if (!previous || !pairedModes.has(sha)) throw Error('unexpected engine parent');
  if ((sha===listMissLeanEngine || sha===objectListLeanEngine) && previous!==measured['stack-single'])
    throw Error('wrong previous list engine');
  return bases.get(sha);
}

// The full parent shares its first unchanged stack blocks only near the
// end of the code section. The preceding lean sibling instead shares every
// byte from 1 MiB onward. Move just the driver growth out of that late gap
// so all subsequent sibling boundaries follow the shifted code.
export function pairedBlockLengths(sha,parent,lengths) {
  if (sha!==objectListLeanEngine || parent!==objectListEngine) return lengths;
  const block=1<<20, growth=1655;
  const gaps=new Map([[4,926720],[107,160984+growth],[114,753053]]);
  if (lengths.length!==115 || lengths.some((n,i)=>n!==(gaps.get(i)??block)))
    throw Error('unexpected object list anchor layout');
  const adjusted=lengths.slice();
  adjusted[107]-=growth;
  adjusted.splice(1,0,growth);
  return adjusted;
}

export function dispatchObjects(trial) {
  const rows=trial.objects;
  const sha=trial.wasm?.sha256,base=bases.get(sha),full=base??sha;
  // A stripped build shares only its own full build's object pair.
  const post=trial.postLink,paired=pairedModes.get(sha);
  if ((base!==undefined)!==Object.hasOwn(trial,'postLink') || (base &&
      (post?.mode!==(paired??'lean') || post.base!==base ||
       (paired && post.sites!==12185) || Object.keys(post).length!==(paired?3:2))))
    throw Error('incompatible dispatch build postLink');
  const scan=scans.get(full);
  const info=trial.watchPair;
  if (Object.hasOwn(trial,'watchPair')!==(full===watchEngine) ||
      (full===watchEngine && (info?.baseline!==coldEngine || info.sites!==606063 ||
        info.functions!==240460 || info.savedBytes!==6099604)))
    throw Error('incompatible dispatch build watchPair');
  if (sha!==planeEngine && !scan) {
    if (trial.latePrefix) throw Error('incompatible dispatch build');
    return rows;
  }
  const last=rows.at(-1);
  if (trial.latePrefix!==true || last?.source!=='prefix.cpp' || last.sha256!==(scan?.prefix??planePrefix) ||
      rows.filter(row=>row.source==='prefix.cpp').length!==1)
    throw Error('unverified reference scan object');
  if (scan?.driver) {
    const drivers=rows.filter(row=>row.source==='driver.cpp');
    if (drivers.length!==1 || drivers[0].sha256!==scan.driver)
      throw Error('unverified reference scan driver');
  }
  return rows.slice(0,-1);
}
