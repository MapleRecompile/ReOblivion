import {listSaveExports,readSaveExport} from '../vfs/save_export.mjs';
import {readSavePlugins,compareSavePlugins} from './save.mjs';
import {inspectBackup} from './restore.mjs';

export async function prepareBackup(preview,entry,storage) {
  const {lock}=preview;
  const {metadata,bytes}=await readSaveExport(preview,entry,storage);
  const {leaf,part,revision,modifiedMs,size,sha256,checksum}=metadata;
  const names=await readSavePlugins(new File([bytes],leaf));
  const plugins=lock.ordered.map(({name,sha256,masters})=>({name,sha256,masters}));
  if (!compareSavePlugins(names,plugins.map(p=>p.name)).matches)
    throw Error('Export stopped. The plugin names or load order in this save differ from the verified profile.');
  const stem='ReOblivion-'+lock.config.id+'-r'+revision+'-'+checksum.slice(0,16);
  const sidecar={schema:'reoblivion-ess-export-v1',file:stem+'.ess',leaf,part,revision,modifiedMs,
    size,sha256,backupLeaf:metadata.backupLeaf,savePlugins:names,profile:lock.config,fingerprint:lock.fingerprint,plugins,
    packages:lock.packages.map(({id,digest})=>({id,digest}))};
  return {stem,bytes,sidecar};
}

export function attachBackups(result,preview,{controls,element,button,download,size}) {
  const panel=element('div',undefined,'mod-backups');
  const list=element('div'),status=element('p');
  status.setAttribute('role','status');
  const show=button('View Saves','List local saves for this profile without changing them',()=>run(refresh));
  show.id='mod-backups';
  const restore=element('details');
  restore.innerHTML='<summary>Restore a Backup to an Empty Slot</summary>'+
    '<p>Close any game using this profile. Select the ESS file and its matching JSON file from your own export. Verification cannot prove where the files came from.</p>'+
    '<div class="mod-tools"><label class="mod-pick">Choose Backup Files<input type="file" id="mod-backup-files" accept=".ess,.json" multiple></label>'+
    '<small id="mod-backup-names" aria-live="polite">No files selected</small></div>'+
    '<label class="mod-identity">New slot name <input id="mod-backup-slot" maxlength="48" autocomplete="off" placeholder="Use original name">'+
    '<small>Leave blank to use the original name. Omit the extension. The slot must be empty.</small></label>';
  const files=restore.querySelector('#mod-backup-files'),slot=restore.querySelector('#mod-backup-slot');
  const names=restore.querySelector('#mod-backup-names'),empty=names.textContent;
  const review=element('div');
  const check=button('Verify Backup','Check the backup files, dependencies and destination slot',()=>run(inspect));
  check.id='mod-backup-check';
  restore.append(check,review);
  files.onchange=()=>{
    names.textContent=Array.from(files.files,f=>f.name).join(', ') || empty;
    invalidate();
  };
  slot.oninput=invalidate;
  function invalidate() {
    review.replaceChildren();
    status.textContent='';
    delete status.dataset.restored;
  }
  panel.append(show,list,restore,status);
  result.append(panel);

  async function run(work) {
    controls.disabled=true;
    delete status.dataset.restored;
    status.classList.remove('mod-warning');
    status.textContent='Checking local saves…';
    try {await work();}
    catch (e) {
      status.classList.add('mod-warning');
      status.textContent='Operation failed · '+e.message;
    } finally {controls.disabled=false;}
  }
  async function inspect() {
    review.replaceChildren();
    const plan=await inspectBackup(preview,files.files,slot.value);
    if (!panel.isConnected) return;
    status.textContent='Files, plugins and profile verified. Review the source and destination.';
    const generation=plan.part==='latest'?'Latest':'Previous';
    review.append(element('p',plan.source+' / '+plan.original+' · '+generation+' #'+plan.revision+
      ' → '+plan.destination+' / '+plan.leaf+' · New copy #1'),
      element('small',size(plan.size)+' · SHA-256 '+plan.sha256));
    const actions=element('div',undefined,'mod-tools');
    const label=element('label'),confirm=element('input');
    confirm.id='mod-backup-confirm';
    confirm.type='checkbox';
    label.append(confirm,'I have checked the source and destination and want to create this copy.');
    const apply=button('Restore to Empty Slot','Create a verified copy without replacing any saves',()=>run(async()=>{
      if (!apply.isConnected || !confirm.checked) throw Error('Verify the backup again and confirm the restore.');
      review.replaceChildren();
      await plan.commit({confirmed:true});
      files.value=slot.value='';
      names.textContent=empty;
      status.dataset.restored=plan.leaf;
      try {
        await refresh();
        status.textContent='Restored '+plan.leaf+'. Existing saves are unchanged.';
      } catch {
        status.textContent='Restored '+plan.leaf+'. Refresh the save list.';
      }
    }),true);
    apply.id='mod-backup-restore';
    confirm.onchange=()=>{apply.disabled=!confirm.checked;};
    actions.append(label,apply);
    review.append(actions);
  }
  async function refresh() {
    list.replaceChildren();
    const entries=await listSaveExports(preview);
    if (!panel.isConnected) return;
    show.textContent='Refresh Saves';
    status.textContent=entries.length?'Downloads create copies. If the game is running, wait for it to finish saving, then refresh this list.':
      'No saves for this profile in this browser.';
    for (const entry of entries) {
      const generation=entry.part==='latest'?'Latest':'Previous';
      if (entry.invalid) {
        list.append(element('p',entry.key+' · '+generation+' · Missing or failed verification. Export unavailable.','mod-warning'));
        continue;
      }
      const row=element('div',undefined,'mod-slot');
      row.dataset.save=entry.key;
      row.dataset.generation=entry.part;
      const title=entry.leaf+' · '+generation+' #'+entry.revision;
      const caption=element('span',title);
      caption.append(element('small',new Date(entry.modifiedMs).toLocaleString('en')+' · '+
        size(entry.size)+' · SHA-256 '+entry.sha256.slice(0,12)));
      const save=sidecar=>run(async()=>{
        const data=await prepareBackup(preview,entry);
        if (!panel.isConnected) return;
        const ok=sidecar?download(data.stem+'.json','application/json',()=>JSON.stringify(data.sidecar,null,2)+'\n'):
          download(data.stem+'.ess','application/octet-stream',()=>data.bytes);
        if (!ok) throw Error('The browser could not start the download.');
        status.textContent='Download requested · '+title+(sidecar?' · Verification JSON':' · ESS copy');
      });
      const ess=button('Download ESS','Download the original ESS for '+title,()=>save(false));
      const json=button('Download JSON','Download the verification JSON for '+title,()=>save(true));
      ess.dataset.export='ess';
      json.dataset.export='json';
      row.append(caption,ess,json);
      list.append(row);
    }
  }
}
