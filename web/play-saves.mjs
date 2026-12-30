import {listSaveExports,playerSaves,readSaveExport} from './vfs/save_export.mjs';
import {downloadBackup} from './vfs/player_backup.mjs';

const $=selector=>document.querySelector(selector);
const label=entry=>entry.key==='quicksave.ess'?'Quick save':entry.key==='autosave.ess'?'Autosave':
  (entry.leaf??entry.key).replace(/\.ess$/i,'');

function row(entry,act) {
  const item=document.createElement('li'),name=document.createElement('span'),date=document.createElement('small');
  item.className='save-row';
  name.textContent=label(entry);
  date.textContent=entry.invalid?'Damaged save':new Date(entry.modifiedMs).toLocaleString();
  name.append(date);
  item.append(name);
  if (entry.invalid) return item;
  const actions=document.createElement('span');
  actions.className='save-actions';
  const description=label(entry)+' · '+date.textContent;
  for (const text of ['Load','Delete','Export']) {
    const button=document.createElement('button');
    button.textContent=text;
    button.dataset.action=text.toLowerCase();
    button.setAttribute('aria-label',text+' '+description);
    button.onclick=()=>act(button.dataset.action,entry,description);
    actions.append(button);
  }
  item.append(actions);
  return item;
}

function updateSave(worker,id,change) {
  return new Promise((resolve,reject)=>{
    const {port1,port2}=new MessageChannel();
    port1.onmessage=({data})=>{
      port1.close();
      if (data.error) reject(Error(data.error));
      else resolve(data.leaf);
    };
    worker.postMessage({...change,id,reply:port2},[port2]);
  });
}

export function openSaves(worker,context) {
  if (context!==playerSaves.saveContext) throw Error('This game uses a different set of saves.');
  const dialog=$('#save-panel'),message=$('#save-message'),list=$('#save-list');
  const pick=$('#save-import'),file=$('#save-file');
  const id=Number(dialog.dataset.session??0)+1;
  dialog.dataset.session=id;
  const active=()=>dialog.open && Number(dialog.dataset.session)===id;
  let busy=false;
  async function refresh() {
    const entries=await listSaveExports(playerSaves);
    if (!active()) return;
    entries.sort((a,b)=>(b.modifiedMs??0)-(a.modifiedMs??0));
    list.replaceChildren(...entries.map(entry=>row(entry,act)));
    message.textContent=entries.length?'':'No saves yet.';
  }
  async function act(action,entry,description) {
    if (busy || !active()) return;
    if (action==='delete' && !confirm('Delete '+description+'? This cannot be undone.')) return;
    if (action==='load' && !confirm('Load '+description+'? The game will restart and unsaved progress will be lost.')) return;
    busy=true;
    for (const button of dialog.querySelectorAll('button')) button.disabled=true;
    try {
      if (action==='import') {
        message.textContent='Checking save…';
        const leaf=await updateSave(worker,id,{importSave:entry});
        await refresh();
        message.textContent='Imported '+label({leaf})+'.';
        dialog.scrollTop=0;
      } else if (action==='delete') {
        message.textContent='Deleting…';
        await updateSave(worker,id,{deleteSave:entry});
        $('#saved-at').textContent='';
        await refresh();
      } else if (action==='load') {
        message.textContent='Loading save…';
        await readSaveExport(playerSaves,entry);
        const {key,part,checksum}=entry;
        sessionStorage.setItem('ReOblivion-load',JSON.stringify({key,part,checksum}));
        location.reload();
      } else {
        message.textContent='Exporting…';
        const backup=await downloadBackup(entry);
        const a=document.createElement('a');
        a.href=URL.createObjectURL(backup);
        a.download=backup.name;
        a.click();
        setTimeout(()=>URL.revokeObjectURL(a.href),30000);
        message.textContent='';
      }
    } catch (error) {
      message.textContent=error.message;
    } finally {
      busy=false;
      for (const button of dialog.querySelectorAll('button')) button.disabled=false;
    }
  }
  async function paused({data}) {
    if (data.savePanel!==id || !active()) return;
    worker.removeEventListener('message',paused);
    message.textContent='Reading saves…';
    try {await refresh();}
    catch (error) {if (active()) message.textContent=error.message;}
    finally {if (active()) pick.disabled=false;}
  }
  pick.disabled=true;
  pick.onclick=()=>file.click();
  file.onchange=()=>{
    const [backup]=file.files;
    file.value='';
    if (backup) act('import',backup);
  };
  $('#save-close').onclick=()=>dialog.close();
  dialog.oncancel=e=>{if (busy) e.preventDefault();};
  dialog.onclose=()=>{
    worker.removeEventListener('message',paused);
    worker.postMessage({savePanel:0});
    list.replaceChildren();
  };
  message.textContent='Waiting for the game to pause…';
  dialog.showModal();
  worker.addEventListener('message',paused);
  worker.postMessage({savePanel:id});
}
