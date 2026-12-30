import {relative} from '../vfs/readonly.mjs';

const signature=new TextEncoder().encode('TES4SAVEGAME');
const lower=name=>name.toLowerCase();

export function saveKeys(names) {
  if (!Array.isArray(names) || !names.length || names.length>255) throw Error('Invalid plugin count in the save.');
  const keys=names.map(name=>{
    if (typeof name!=='string' || !/^[ -~]+\.es[mp]$/i.test(name) ||
        /^[#; ]/.test(name) || /[\\/]/.test(name)) throw Error('Unsupported plugin name in the save.');
    relative(name);
    return lower(name);
  });
  if (keys[0]!=='oblivion.esm' || new Set(keys).size!==keys.length)
    throw Error('The save is missing Oblivion.esm or contains duplicate plugins.');
  return keys;
}

// Only inspect the TES4 0.125 header and length-prefixed names. Skip the bulk of
// the screenshot and cap reads independently of save size and untrusted length fields.
export async function readSavePlugins(file) {
  const invalid=()=>{throw Error('The save header or plugin list is damaged.');};
  if (!/\.(ess|bak)$/i.test(file.name)) throw Error('Choose an .ess or .bak save file.');
  async function bytes(start,count) {
    const end=Math.min(start+count,file.size);
    const data=new Uint8Array(await file.slice(start,end).arrayBuffer());
    if (data.length!==end-start) invalid();
    return data;
  }
  // First string starts at 42. Two one-byte length prefixes, each followed
  // by at most 255 bytes, a level word, then 36 bytes through image height.
  const head=await bytes(0,592);
  if (!signature.every((b,i)=>b===head[i]) || head[12]!==0 || head[13]!==125)
    throw Error('Only TES4SAVEGAME version 0.125 is supported.');
  if (head.length<42) invalid();
  const v=new DataView(head.buffer),word=i=>v.getUint32(i,true);
  const end=38+word(34);
  function afterString(i) {
    const n=head[i];
    if (!n || head[i+n]!==0) invalid();
    return i+1+n;
  }
  const p=afterString(afterString(42)+2);
  if (p+36>head.length || end+5>file.size) invalid();
  const width=word(p+28),height=word(p+32),size=word(p+24);
  if (size!==8+width*height*3 || end!==p+28+size) invalid();
  // Even a maximum-length list fits in one 64 KiB window.
  const count=(await bytes(end,1))[0],names=[];
  const table=await bytes(end+1,count*256);
  let cursor=0;
  for (let i=0;i<count;i++) {
    const n=table[cursor++];
    if (!n || cursor+n>table.length) invalid();
    names.push(String.fromCharCode(...table.subarray(cursor,cursor+n)));
    cursor+=n;
  }
  if (end+1+cursor+4>file.size) invalid();
  saveKeys(names);
  return Object.freeze(names);
}

export function compareSavePlugins(names,active) {
  const wanted=saveKeys(names),enabled=active.map(lower);
  const previous=new Set(wanted),current=new Set(enabled);
  const missing=names.filter((_,i)=>!current.has(wanted[i]));
  const extra=active.filter((_,i)=>!previous.has(enabled[i]));
  const common=enabled.filter(key=>previous.has(key));
  const reordered=wanted.filter(key=>current.has(key)).some((key,i)=>key!==common[i]);
  return {missing,extra,reordered,matches:!missing.length && !extra.length && !reordered};
}
