import {listSaveExports,playerSaves} from './vfs/save_export.mjs';
import {downloadBackup,prepareRestore} from './vfs/player_backup.mjs';

const $=selector=>document.querySelector(selector);
const label=entry=>entry.key==='quicksave.ess'?'Quick save':entry.key==='autosave.ess'?'Autosave':
  (entry.leaf??entry.key).replace(/\.ess$/i,'');

export function openSaves(worker,context,restart=()=>location.reload()) {
  if (context!==playerSaves.saveContext) throw Error('This game uses a different set of saves.');
  const dialog=$('#save-panel'),close=$('#save-close'),message=$('#save-message');
  const browse=$('#save-browse'),list=$('#save-list'),pick=$('#restore-pick'),file=$('#restore-file');
  const review=$('#save-review'),confirm=$('#restore-confirm'),cancel=$('#restore-cancel');
  const id=Number(dialog.dataset.session??0)+1;
  dialog.dataset.session=id;
  let plan;
  function reset() {
    plan=undefined;
    review.hidden=true;
    browse.hidden=false;
    file.value='';
    message.textContent='';
  }
  function busy(value) {
    for (const button of dialog.querySelectorAll('button')) button.disabled=value;
  }
  async function run(text,work) {
    busy(true);
    message.textContent=text;
    try {await work();}
    catch (error) {
      reset();
      message.textContent=error.name==='QuotaExceededError'?'Your browser is out of space.':error.message;
    } finally {busy(false);}
  }
  function row(entry) {
    const item=document.createElement('div'),name=document.createElement('span');
    item.className='save-row';
    item.append(name);
    name.textContent=label(entry);
    if (entry.invalid) {
      name.append(' · Damaged save');
      return item;
    }
    const date=document.createElement('small'),button=document.createElement('button');
    date.textContent=new Date(entry.modifiedMs).toLocaleString();
    name.append(date);
    button.textContent='Download backup';
    button.onclick=()=>run('Preparing backup…',async()=>{
      const backup=await downloadBackup(entry);
      const a=document.createElement('a');
      a.href=URL.createObjectURL(backup);
      a.download=backup.name;
      a.click();
      setTimeout(()=>URL.revokeObjectURL(a.href),30000);
      message.textContent='Keep this file to restore your progress later.';
    });
    item.append(button);
    return item;
  }
  async function showList() {
    const entries=await listSaveExports(playerSaves);
    entries.sort((a,b)=>(b.modifiedMs??0)-(a.modifiedMs??0));
    const latest=entries.filter(e=>e.part==='latest'),older=entries.filter(e=>e.part==='previous');
    list.replaceChildren(...latest.map(row));
    if (!entries.length) list.textContent='No saves yet. Start a new game and press F5 after creating your character.';
    if (older.length) {
      const details=document.createElement('details'),summary=document.createElement('summary');
      summary.textContent='Previous saves';
      details.append(summary,...older.map(row));
      list.append(details);
    }
    message.textContent='';
  }
  pick.onclick=()=>file.click();
  file.onchange=()=>{
    const [backup]=file.files;
    if (!backup) return;
    run('Checking backup…',async()=>{
      plan=await prepareRestore(backup);
      $('#restore-name').textContent=backup.name;
      browse.hidden=true;
      review.hidden=false;
      message.textContent='';
    });
  };
  cancel.onclick=()=>{reset();pick.focus();};
  confirm.onclick=()=>run('Restoring…',async()=>{
    await plan.commit();
    restart();
  });
  close.onclick=()=>dialog.close();
  dialog.oncancel=e=>{if (close.disabled) e.preventDefault();};
  dialog.onclose=()=>{
    worker.removeEventListener('message',paused);
    worker.postMessage({savePanel:0});
    list.replaceChildren();
    reset();
  };
  function paused({data}) {
    if (data.savePanel!==id || !dialog.open) return;
    worker.removeEventListener('message',paused);
    browse.hidden=false;
    run('Reading saves…',showList);
  }
  reset();
  browse.hidden=true;
  message.textContent='Waiting for the game to pause…';
  dialog.showModal();
  worker.addEventListener('message',paused);
  worker.postMessage({savePanel:id});
}
