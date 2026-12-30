// Only served on the disposable acceptance origin. Capture the download in
// memory and restart the actual player without writing to Downloads.
import {listSaveExports,playerSaves} from '../../web/vfs/save_export.mjs';
import {planInsert} from '../../web/vfs/save_insert.mjs';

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
    for (const {latest} of rows) {
      const insert=await planInsert(playerSaves,latest);
      await insert(Uint8Array.fromBase64(latest.bytes));
    }
  }
  await import('/web/play.mjs');
  await wait(()=>!$('#saves').hidden && $('#loading').hidden);
  $('#saves').click();
  await wait(()=>$('.save-row') && !$('#save-close').disabled);
  const entries=await listSaveExports(playerSaves);
  if (original) {
    const restored=entries.find(e=>e.key==='restored 1.ess');
    if (entries.length!==3 || restored?.sha256!==original.quick ||
        !original.checksums.every(c=>entries.some(e=>e.checksum===c)) ||
        restored.modifiedMs<=Math.max(...entries.filter(e=>e!==restored).map(e=>e.modifiedMs)) ||
        !$('.save-row').textContent.startsWith('Restored 1')) throw Error('Wrong saves after restart');
    $('#save-close').click();
    await wait(()=>Number(document.body.dataset.restored)===restored.size);
    return report('restored');
  }
  $('#save-close').click();
  await wait(()=>!$('#save-panel').open);
  await new Promise(resolve=>setTimeout(resolve,100));
  $('#saves').click();
  await wait(()=>$('.save-row') && !$('#save-close').disabled);
  let backup;
  HTMLAnchorElement.prototype.click=async function() {
    const blob=await fetch(this.href).then(r=>r.blob());
    backup=new File([blob],this.download);
  };
  const quick=Array.from(document.querySelectorAll('.save-row')).find(row=>row.textContent.startsWith('Quick save'));
  quick.querySelector('button').click();
  await wait(()=>backup && !$('#save-close').disabled);
  const pick=async()=>{
    const transfer=new DataTransfer();
    transfer.items.add(backup);
    $('#restore-file').files=transfer.files;
    $('#restore-file').dispatchEvent(new Event('change'));
    await wait(()=>!$('#save-review').hidden && !$('#restore-confirm').disabled);
  };
  await pick();
  $('#restore-cancel').click();
  if ((await listSaveExports(playerSaves)).length!==2) throw Error('Cancel changed storage');
  await pick();
  sessionStorage.original=JSON.stringify({quick:entries.find(e=>e.key==='quicksave.ess').sha256,
    checksums:entries.map(e=>e.checksum)});
  $('#restore-confirm').click();
}
check().catch(error=>report(String(error).slice(0,1000)));
