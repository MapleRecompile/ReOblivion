import {listSaveExports,playerSaves,readSaveExport} from './save_export.mjs';
import {planInsert,saveCapacity} from './save_insert.mjs';
import {saveHash} from './save_store.mjs';
import {readSavePlugins,compareSavePlugins} from '../mods/save.mjs';

// One portable file: fixed installation marker, 64 ASCII digest bytes, then
// the unmodified ESS. No filenames, paths or database keys from the download.
const marker=new TextEncoder().encode('ReOblivion 1\n'+playerSaves.saveContext+'\n');
const offset=marker.length+64;
const plugins=JSON.parse(playerSaves.saveContext)[1].map(([name])=>name);

async function checkPlugins(bytes) {
  const names=await readSavePlugins(new File([bytes],'game.ess'));
  if (!compareSavePlugins(names,plugins).matches)
    throw Error('This save uses different game files. Choose a backup from the regular game page.');
}

export async function downloadBackup(entry,storage) {
  const {metadata,bytes}=await readSaveExport(playerSaves,entry,storage);
  await checkPlugins(bytes);
  const date=new Date(metadata.modifiedMs).toISOString().slice(0,19).replaceAll(':','-');
  return new File([marker,metadata.sha256,bytes],'ReOblivion-'+date+'.reoblivion',
    {type:'application/octet-stream'});
}

export async function prepareRestore(file,storage) {
  if (!(file instanceof File) || file.size<=offset || file.size>offset+saveCapacity)
    throw Error('Choose a .reoblivion backup downloaded from the game page.');
  const header=new Uint8Array(await file.slice(0,offset).arrayBuffer());
  if (!marker.every((value,i)=>header[i]===value))
    throw Error('Choose a .reoblivion backup from this version of the game.');
  const bytes=new Uint8Array(await file.slice(offset).arrayBuffer());
  const sha256=await saveHash(bytes);
  if (sha256!==new TextDecoder().decode(header.subarray(marker.length)))
    throw Error('This backup is damaged. Try another copy.');
  await checkPlugins(bytes);

  // Leave quicksave and autosave free for the game to rotate. Give the new
  // copy a fresh timestamp so Continue can find it after a restart.
  const entries=await listSaveExports(playerSaves,storage);
  const used=new Set(entries.map(e=>e.key));
  let number=1;
  while (used.has('restored '+number+'.ess')) number++;
  const leaf='Restored '+number+'.ess';
  const insert=await planInsert(playerSaves,{leaf,modifiedMs:Date.now(),size:bytes.length,sha256},storage);
  return {leaf,size:bytes.length,commit:()=>insert(bytes)};
}
