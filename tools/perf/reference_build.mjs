// This optional lookup build appends one object after libc. Keep the
// original object-by-object dispatch validation for the rest of the module.
export const scanEngine='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
export const leanEngine='6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc';
export const planeEngine='3f73b7b18a8fae92ed0e44f93c4fb5559bbc0a6626249050164ee667733aaaf5';
const planePrefix='fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4';
const prefix='0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe';

export function dispatchObjects(trial) {
  const rows=trial.objects;
  const sha=trial.wasm?.sha256,plane=sha===planeEngine,lean=sha===leanEngine;
  // Only this exact derivative shares the scan object's provenance.
  const post=trial.postLink;
  if (lean!==Object.hasOwn(trial,'postLink') || (lean &&
      (post?.mode!=='lean' || post.base!==scanEngine || Object.keys(post).length!==2)))
    throw Error('incompatible dispatch build postLink');
  if (!plane && !lean && sha!==scanEngine) {
    if (trial.latePrefix) throw Error('incompatible dispatch build');
    return rows;
  }
  const last=rows.at(-1);
  if (trial.latePrefix!==true || last?.source!=='prefix.cpp' || last.sha256!==(plane?planePrefix:prefix) ||
      rows.filter(row=>row.source==='prefix.cpp').length!==1)
    throw Error('unverified reference scan object');
  return rows.slice(0,-1);
}
