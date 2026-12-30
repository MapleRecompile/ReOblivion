// Only served on the disposable acceptance origin. Include both generations
// and interact with the actual player controls on a disposable database.
import {listSaveExports,playerSaves,saveDatabaseName} from '../../web/vfs/save_export.mjs';

const $=selector=>document.querySelector(selector);
const report=body=>fetch('/result',{method:'POST',body});
async function wait(predicate) {
  const deadline=performance.now()+75000;
  while (!predicate()) {
    if ($('#error').textContent) throw Error($('#error').textContent.slice(0,500));
    if (performance.now()>deadline) throw Error('Timed out · '+document.body.innerText.slice(-500));
    await new Promise(resolve=>setTimeout(resolve,25));
  }
}

async function check() {
  const original=JSON.parse(sessionStorage.original??'null');
  if (!original) {
    if ((await indexedDB.databases()).length) throw Error('Requires an empty browser profile');
    const rows=await fetch('/checkpoint').then(r=>r.json());
    await new Promise((resolve,reject)=>{
      const request=indexedDB.open(saveDatabaseName(playerSaves),1);
      request.onupgradeneeded=()=>{
        const slots=request.result.createObjectStore('slots',{keyPath:'key'});
        for (const row of rows) {
          for (const part of [row.latest,row.previous]) part.bytes=Uint8Array.fromBase64(part.bytes);
          slots.add(row);
        }
      };
      request.onerror=()=>reject(request.error);
      request.onsuccess=()=>{request.result.close();resolve();};
    });
  }
  await import('/web/play.mjs');
  await wait(()=>!$('#saves').hidden && $('#loading').hidden);
  if (original) {
    await wait(()=>document.body.dataset.restored);
    if (document.body.dataset.restored!==original.hash) throw Error('Loaded the wrong generation');
    const after=await listSaveExports(playerSaves);
    if (JSON.stringify(after)!==original.snapshot) throw Error('Load changed the save list');
    return report('restored');
  }
  $('#saves').click();
  await wait(()=>$('.save-row'));
  const entries=await listSaveExports(playerSaves);
  const rows=()=>Array.from(document.querySelectorAll('#save-list > .save-row'));
  const ordered=entries.toSorted((a,b)=>b.modifiedMs-a.modifiedMs);
  if (rows().length!==4 || entries.length!==4 || entries.filter(e=>e.part==='previous').length!==2 ||
      rows().some((row,i)=>!row.checkVisibility() || row.querySelector('small').textContent!==
        new Date(ordered[i].modifiedMs).toLocaleString() ||
        Array.from(row.querySelectorAll('button'),b=>b.textContent).join()!=='Load,Delete,Export') ||
      $('#save-panel details, #save-panel input:not([hidden])') || !$('#save-import + #save-close') || $('#save-panel').innerText.includes('Continue'))
    throw Error('Unexpected save list or controls');
  const button=(entry,action)=>rows()[ordered.indexOf(entry)].querySelector('[data-action='+action+']');
  const chosen=entries.find(e=>e.key==='autosave.ess' && e.part==='previous');
  const load=button(chosen,'load'),del=button(entries.find(e=>e.key==='quicksave.ess' && e.part==='latest'),'delete');
  if (matchMedia('(hover:hover) and (pointer:fine)').matches) {
    if (getComputedStyle(load.parentNode).opacity!=='0') throw Error('Actions visible at rest');
    load.focus();
    if (getComputedStyle(load.parentNode).opacity!=='1' || getComputedStyle(del.parentNode).opacity!=='0')
      throw Error('Keyboard focus did not reveal just one row');
  }
  let backup;
  HTMLAnchorElement.prototype.click=async function() {
    backup=new File([await fetch(this.href).then(r=>r.blob())],this.download);
  };
  button(chosen,'export').click();
  await wait(()=>backup && !load.disabled);

  window.confirm=()=>false;
  del.click();
  load.click();
  if ((await listSaveExports(playerSaves)).length!==4) throw Error('Cancel removed a save');
  window.confirm=()=>true;
  del.click();
  await wait(()=>rows().length===3 && !$('#save-close').disabled);
  const remaining=await listSaveExports(playerSaves);
  const previous=entries.find(e=>e.key==='quicksave.ess' && e.part==='previous');
  if (remaining.find(e=>e.key===previous.key)?.sha256!==previous.sha256) throw Error('Lost previous generation');
  async function pick(file) {
    const transfer=new DataTransfer();
    transfer.items.add(file);
    const input=$('#save-file');
    input.click=()=>{
      input.files=transfer.files;
      input.dispatchEvent(new Event('change'));
    };
    $('#save-import').click();
    await wait(()=>!$('#save-import').disabled);
  }
  await pick(new File([backup.slice(0,-1)],backup.name));
  if (!$('#save-message').textContent.includes('damaged') || rows().length!==3)
    throw Error('Damaged import not rejected');
  await pick(backup);
  await pick(backup);
  if (rows().length!==5 || !$('#save-message').textContent.includes('Restored 2'))
    throw Error('Repeated import failed '+$('#save-message').textContent);
  const copy=rows().find(row=>row.textContent.startsWith('Restored 2'));
  copy.querySelector('[data-action=delete]').click();
  await wait(()=>rows().length===4 && !$('#save-import').disabled);
  const imported=await listSaveExports(playerSaves);
  const restored=imported.find(e=>e.key==='restored 1.ess');
  if (restored?.sha256!==chosen.sha256 ||
      !remaining.every(e=>imported.some(item=>item.checksum===e.checksum)))
    throw Error('Import changed an existing save or did not match the exported generation');
  const index=imported.toSorted((a,b)=>b.modifiedMs-a.modifiedMs).findIndex(e=>e.key===restored.key);
  sessionStorage.original=JSON.stringify({hash:chosen.sha256,snapshot:JSON.stringify(imported)});
  rows()[index].querySelector('[data-action=load]').click();
}
check().catch(error=>report(String(error).slice(0,1000)));
