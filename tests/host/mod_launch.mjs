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

try {
  history.replaceState(null,'','/?mods=1');
  await import('/web/play.mjs');
  await until(()=>$('#mod-directory'),'picker');
  const transfer=new DataTransfer();
  const file=new File([testPlugin({records:true}).bytes],'Sample.esp',{lastModified:1600000000000});
  Object.defineProperty(file,'webkitRelativePath',{value:'Trial/Data/Sample.esp'});
  transfer.items.add(file);
  const picker=$('#mod-directory');
  picker.files=transfer.files;
  picker.dispatchEvent(new Event('change',{bubbles:true}));
  const enabled=()=>$('#mod-packages [data-package] input[type=checkbox]');
  await until(()=>enabled(),'package');
  if (enabled().checked || !$('#mod-launch').disabled) throw Error('unexpected preselection');
  enabled().click();
  await until(()=>$('#mod-plugins').textContent.toLowerCase().includes('sample.esp'),'plugin');
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled,'preview');
  if (performance.getEntriesByName(location.origin+'/game.wasm').length) throw Error('early engine load');
  $('#mod-launch').click();
  await until(()=>$('#loading').hidden && $('#status').textContent.includes(' FPS'),'first presentation',180000);
  const label=$('header small'),fingerprint=label.dataset.fingerprint,plugins=label.title.split('\n');
  const stores=(await indexedDB.databases()).filter(d=>d.name.startsWith('ReOblivion-saves-'));
  if (!$('#mods').hidden || $('#stage').hidden || !$('canvas').getBoundingClientRect().width ||
      stores.length!==1 || stores[0].name!=='ReOblivion-saves-m0:lab:'+fingerprint)
    throw Error('missing isolated saves or canvas');
  await report({plugins,fingerprint,profile:label.textContent,bytes:file.size,playerVisible:true,
    userAgent:navigator.userAgent.match(/(?:Headless)?Chrome\/[\d.]+/)?.[0]});
} catch (error) {
  await report({error:String(error),stack:error.stack?.slice(0,500)});
}
