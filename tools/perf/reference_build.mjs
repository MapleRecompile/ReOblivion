// This optional lookup build appends one object after libc. Keep the
// original object-by-object dispatch validation for the rest of the module.
export const scanEngine='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
const prefix='0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe';

export function dispatchObjects(trial) {
  const rows=trial.objects;
  if (trial.wasm?.sha256!==scanEngine) {
    if (trial.latePrefix) throw Error('incompatible dispatch build');
    return rows;
  }
  const last=rows.at(-1);
  if (trial.latePrefix!==true || last?.source!=='prefix.cpp' || last.sha256!==prefix ||
      rows.filter(row=>row.source==='prefix.cpp').length!==1)
    throw Error('unverified reference scan object');
  return rows.slice(0,-1);
}
