import {testPlugin} from './test_plugin.mjs';

const $=s=>document.querySelector(s);
const report=result=>fetch('/result',{method:'POST',body:JSON.stringify(result)});
async function until(match,label,ms=20000) {
  const limit=performance.now()+ms;
  while (performance.now()<limit) {
    if ($('#error').textContent) throw Error($('#error').textContent);
    if (match()) return;
    await new Promise(r=>setTimeout(r,50));
  }
  throw Error(label+' timed out '+$('#mod-status')?.textContent+' '+$('#loading').textContent);
}

function select(picker,file) {
  const transfer=new DataTransfer();
  transfer.items.add(file);
  picker.files=transfer.files;
  picker.dispatchEvent(new Event('change',{bubbles:true}));
}

function plugin(lastModified) {
  const file=new File([testPlugin({records:true}).bytes],'Sample.esp',{lastModified});
  Object.defineProperty(file,'webkitRelativePath',{value:'Trial/Data/Sample.esp'});
  return file;
}

try {
  const {pace,ioWorker,ioWindow}=await fetch('/profile').then(r=>r.json());
  const mode=[pace,ioWindow===3?'io3':ioWorker?'io':undefined].filter(Boolean).join('-');
  history.replaceState(null,'','/?mods=1'+(mode?'#'+mode:''));
  await import('/web/play.mjs');
  await until(()=>$('#mod-directory'),'picker');
  const file=plugin(1600000000000);
  select($('#mod-directory'),file);
  const enabled=()=>$('#mod-packages [data-package] input[type=checkbox]');
  await until(()=>enabled(),'package');
  if (enabled().checked || !$('#mod-launch').disabled) throw Error('unexpected preselection');
  enabled().click();
  await until(()=>$('#mod-plugins').textContent.toLowerCase().includes('sample.esp'),'plugin');
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled,'preview');
  const initial=$('#mod-result').dataset.fingerprint;
  const click=HTMLAnchorElement.prototype.click;
  let blob;
  try {
    // Keep the download inside this test origin.
    HTMLAnchorElement.prototype.click=function(){blob=fetch(this.href).then(r=>r.blob());};
    $('#mod-export').click();
  } finally {HTMLAnchorElement.prototype.click=click;}
  if (!blob) throw Error('no exported recipe');
  const recipe=new File([await blob],'selection.json');
  if (JSON.parse(await recipe.text()).fingerprint!==initial) throw Error('wrong recipe');
  async function restore(directory) {
    const picker=()=>$('#mod-restore [data-restore="mod-trial"] input');
    const old=picker();
    select($('#mod-import'),recipe);
    await until(()=>picker() && picker()!==old,'restore picker');
    select(picker(),directory);
    await until(()=>!$('#mod-preview').disabled && enabled()?.checked,'restored package');
    $('#mod-preview').click();
  }
  await restore(plugin(file.lastModified+1000));
  await until(()=>$('#mod-confirm-change'),'changed package');
  if (!$('#mod-launch').disabled || $('#mod-result').dataset.fingerprint===initial)
    throw Error('modified package not isolated');
  await restore(file);
  await until(()=>!$('#mod-launch').disabled,'verified original');
  if ($('#mod-result').dataset.fingerprint!==initial || $('#mod-confirm-change')) throw Error('restore mismatch');
  if (performance.getEntriesByName(location.origin+'/game.wasm').length) throw Error('early engine load');
  $('#mod-launch').click();
  await until(()=>$('#loading').hidden && $('#status').textContent.includes(' FPS'),'first presentation',180000);
  const label=$('header small'),fingerprint=label.dataset.fingerprint,plugins=label.title.split('\n');
  const stores=(await indexedDB.databases()).filter(d=>d.name.startsWith('ReOblivion-saves-'));
  if (fingerprint!==initial || $('#mod-directory') || !$('#mods').hidden || $('#stage').hidden || !$('canvas').getBoundingClientRect().width ||
      stores.length!==1 || stores[0].name!=='ReOblivion-saves-m0:lab:'+fingerprint)
    throw Error('missing isolated saves or canvas');
  const paceShown=$('#status').textContent.includes('限速') && $('#status').title.includes('最高 1 秒请求') &&
    $('#status').title.includes('空闲后加速')===(pace==='balanced-recovery');
  const workerShown=$('#status').title.includes('独立读取 Worker');
  const windowShown=$('#status').title.includes('每次最多并行 3 页');
  await report({...(ioWindow===3?{windowShown}:{}),...(ioWorker?{workerShown}:{}),...(pace?{paced:pace,paceShown}:{}),plugins,fingerprint,profile:label.textContent,bytes:file.size,playerVisible:true,restored:true,blockedChanged:true,
    userAgent:navigator.userAgent.match(/(?:Headless)?Chrome\/[\d.]+/)?.[0]});
} catch (error) {
  await report({error:String(error),stack:error.stack?.slice(0,500)});
}
