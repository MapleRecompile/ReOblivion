// Only for the private, two-process acceptance harness. First launch uses a
// fresh profile. Second launch reopens the target without a /checkpoint route.
import {assets} from '../../web/play-assets.mjs';
import {attachModManager} from '../../web/mods/manager.mjs';
import {modSession,resolveModLaunch} from '../../web/mods/launch.mjs';
import {createHash} from '../../web/mods/hash.mjs';
import {prepareBackup} from '../../web/mods/backups.mjs';
import {restoreSaves} from '../../web/vfs/save_store.mjs';
import {listSaveExports} from '../../web/vfs/save_export.mjs';
import {planInsert} from '../../web/vfs/save_insert.mjs';
import {testPlugin} from './test_plugin.mjs';

const names=['autosave.ess','quicksave.ess'];
function guard(id) {
  if (location.hostname!=='127.0.0.1' || !/^[a-f0-9]{16}$/.test(id))
    throw Error('requires disposable restore trial');
}
function pluginFile() {
  const {name,bytes}=testPlugin();
  const file=new File([bytes],name,{lastModified:1600000000000});
  const path='Check/Data/'+name;
  Object.defineProperty(file,'webkitRelativePath',{value:path});
  return {file,path};
}

async function snapshot(preview) {
  const entries=await listSaveExports(preview);
  if (entries.length!==2 || entries.some((e,i)=>e.key!==names[i] || e.invalid ||
      e.part!=='latest' || e.revision!==1 || e.backupLeaf)) throw Error('wrong restore generations');
  return Object.fromEntries(entries.map(e=>[e.key,{sha256:e.sha256,size:e.size,modifiedMs:e.modifiedMs}]));
}

// Rebuild the same local File as the first process. The manager launch lock
// must match before any game save store can be opened.
export async function restoredMount(base,{nonce,packet,expected}) {
  guard(nonce);
  if (packet.profile.id!=='target-'+nonce) throw Error('unexpected restore target');
  const packages=[{id:'mod-check',entries:[pluginFile()]}];
  const result=await resolveModLaunch(base,{...packet,packages},{createHash});
  if (JSON.stringify(await snapshot(result))!==JSON.stringify(expected)) throw Error('restore changed on restart');
  return result;
}

async function prepareSource(base,nonce) {
  const rows=await fetch('/checkpoint').then(r=>r.json());
  for (const row of rows) for (const part of [row.latest,row.previous])
    part.bytes=Uint8Array.fromBase64(part.bytes);
  const original=JSON.stringify(['tes4-1.0.228-cb6aa2fb',[['oblivion.esm','base'],['check.esp','check']]]);
  const verified=await restoreSaves({load:()=>rows},original);
  if (verified.recovered.length || verified.revisions().join()!=='4,13' || verified.saves.stats().files!==4)
    throw Error('wrong original checkpoint');
  const source=modSession({base,createHash});
  source.add([pluginFile().file]);
  source.setPackage('mod-check',true);
  source.id='source-'+nonce;
  const preview=await source.preview();
  // Re-register only the two current ESS in a private manager source. Keep
  // their true modification times and bytes. No original database is opened.
  for (const {latest} of rows) {
    const insert=await planInsert(preview,latest);
    await insert(latest.bytes);
  }
  return preview;
}

async function restore() {
  const {files,restoreNonce:nonce}=await fetch('/profile').then(r=>r.json());
  guard(nonce);
  if ((await indexedDB.databases()).some(d=>d.name.startsWith('ReOblivion-saves-')))
    throw Error('requires empty disposable profile');
  const base=assets(files),source=await prepareSource(base,nonce);
  const expected=await snapshot(source);
  const $=selector=>document.querySelector(selector);
  const pick=(input,...files)=>{
    const transfer=new DataTransfer();
    for (const file of files) transfer.items.add(file);
    input.files=transfer.files;
    input.dispatchEvent(new Event('change',{bubbles:true}));
  };
  async function wait(predicate) {
    const deadline=performance.now()+15000;
    while (!predicate()) {
      const message=$('.mod-backups .mod-warning')??$('#mod-status.mod-warning');
      if (message || performance.now()>deadline) throw Error(message?.textContent??'manager timeout');
      await new Promise(resolve=>setTimeout(resolve,20));
    }
  }
  let launch;
  attachModManager(document.querySelector('main'),{base,createHash,onLaunch:packet=>{launch=packet;}});
  pick($('#mod-directory'),pluginFile().file);
  const enable=()=>$('#mod-packages [data-package] input[type=checkbox]');
  await wait(enable);
  enable().click();
  const profile=$('#mod-profile');
  profile.value='target-'+nonce;
  profile.dispatchEvent(new Event('input',{bubbles:true}));
  $('#mod-preview').click();
  await wait(()=>$('#mod-backup-files'));
  $('.mod-backups details').open=true;
  for (const entry of await listSaveExports(source)) {
    const {stem,sidecar,bytes}=await prepareBackup(source,entry);
    pick($('#mod-backup-files'),new File([bytes],sidecar.file),new File([JSON.stringify(sidecar)],stem+'.json'));
    $('#mod-backup-check').click();
    await wait(()=>$('#mod-backup-confirm'));
    if (!$('#mod-backup-restore').disabled) throw Error('no confirmation gate');
    $('#mod-backup-confirm').click();
    $('#mod-backup-restore').click();
    await wait(()=>!$('#mod-backups').matches(':disabled') &&
      $('.mod-backups [role=status]').dataset.restored===entry.leaf);
  }
  $('#mod-launch').click();
  await wait(()=>launch);
  const {profile:selection,generation,fingerprint}=launch;
  const packet={profile:selection,generation,fingerprint};
  const target=await resolveModLaunch(base,launch,{createHash});
  if (target.saveKey===source.saveKey || JSON.stringify(await snapshot(target))!==JSON.stringify(expected) ||
      JSON.stringify(await snapshot(source))!==JSON.stringify(expected)) throw Error('restore contents changed');
  return {packet,expected};
}

export async function prepare() {
  let result;
  try {result=await restore();}
  catch (e) {result={error:String(e),stack:e.stack?.slice(0,500)};}
  await fetch('/result',{method:'POST',body:JSON.stringify(result)});
}
