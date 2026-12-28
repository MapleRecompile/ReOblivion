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

function select(picker,...files) {
  const transfer=new DataTransfer();
  for (const file of files) transfer.items.add(file);
  picker.files=transfer.files;
  picker.dispatchEvent(new Event('change',{bubbles:true}));
}

function directory(lastModified) {
  return ['Sample.esp','Second.esp','Spare.esp'].map(name=>{
    const file=new File([testPlugin({records:name==='Sample.esp'}).bytes],name,{lastModified});
    Object.defineProperty(file,'webkitRelativePath',{value:'Trial/Data/'+name});
    return file;
  });
}

// Synthetic 0.125 header and name table. Never launch the game in the test namespaces.
function save(names) {
  const bytes=new Uint8Array(1024);
  const put=(i,n)=>new DataView(bytes.buffer).setUint32(i,n,true);
  const text=(i,s)=>bytes.set(new TextEncoder().encode(s),i);
  text(0,'TES4SAVEGAME');
  bytes[13]=125;
  bytes.set([2,65,0,1,0,2,66,0],42);
  const start=50,side=4,size=8+side*side*3,end=start+28+size;
  put(34,end-38);
  put(start+24,size);
  put(start+28,side);
  put(start+32,side);
  let cursor=end;
  bytes[cursor++]=names.length;
  for (const name of names) {
    bytes[cursor++]=name.length;
    text(cursor,name);
    cursor+=name.length;
  }
  return new File([bytes.slice(0,cursor+4)],'Test.ess');
}

async function checkSaveOrder() {
  const view=()=>$('#mod-save-report').textContent,apply=()=>$('#mod-save-apply');
  const before=$('#mod-result').dataset.fingerprint;
  select($('#mod-save-file'),save(['Oblivion.esm','Absent.esp']));
  await until(()=>view().includes('Absent.esp · 请添加') && !apply(),'missing dependency');
  const wanted=['Oblivion.esm','Second.esp','Sample.esp'];
  select($('#mod-save-file'),save(wanted));
  await until(()=>view().includes('相对顺序不同') && view().includes('额外启用 · Spare.esp') && apply(),'order mismatch');
  if ($('#mod-launch').disabled || $('#mod-result').dataset.fingerprint!==before) throw Error('read changed preview');
  const plugin=name=>$('#mod-plugins [data-plugin="'+name+'"] input');
  plugin('second.esp').click();
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled && view().includes('Second.esp · 插件已停用'),'disabled dependency');
  apply().click();
  if (!$('#mod-launch').disabled || !$('#mod-export').disabled || $('#mod-result').dataset.fingerprint ||
      !plugin('second.esp').checked || plugin('spare.esp').checked || apply())
    throw Error('stale configuration after order change');
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled && view().includes('预检生效顺序与存档同名同序'),'save recheck');
  if ($('#mod-result').dataset.fingerprint===before || !$('#mod-result').textContent.includes(wanted.join(' → ')))
    throw Error('unexpected resolved order');
  return {missing:true,reordered:true,extra:true,disabled:true,rechecked:true,matched:true};
}

async function checkPluginList(initial) {
  const view=()=>$('#mod-list-report').textContent;
  const load=text=>select($('#mod-list-file'),new File([text],'Plugins.txt',{type:'text/plain'}));
  load('Sample.esp\r\nsample.esp\r\nAbsent.esp\r\n');
  await until(()=>view().includes('清单重名') && view().includes('缺少插件'),'duplicate plugin lines');
  if ($('#mod-list-apply') || !$('#mod-launch').disabled || !$('#mod-list-export').disabled ||
      $('#mod-result').dataset.fingerprint!==initial) throw Error('applied incomplete plugin list');
  $('#mod-list-dismiss').click();
  if ($('#mod-launch').disabled) throw Error('cancelled plugin list lost original preview');
  load('Oblivion.esm\nSample.esp\n');
  await until(()=>view().includes('将停用 · Second.esp') && $('#mod-list-apply'),'plugin removal');
  $('#mod-list-apply').click();
  if (!$('#mod-launch').disabled || !$('#mod-list-export').disabled) throw Error('stale list preview');
  $('#mod-preview').click();
  await until(()=>$('#mod-confirm-change'),'plugin list isolation');
  if (!$('#mod-launch').disabled || $('#mod-result').dataset.fingerprint===initial)
    throw Error('different plugin list entered original save namespace');
  load('\ufeff# Classic list\r\nSECOND.ESP\r\nsample.esp\r\n');
  await until(()=>view().includes('将启用 · Second.esp') && view().includes('补入') && $('#mod-list-apply'),'plugin restoration');
  $('#mod-list-apply').click();
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled && !$('#mod-list-export').disabled,'verified plugin text');
  if ($('#mod-result').dataset.fingerprint!==initial || $('#mod-confirm-change') ||
      !$('#mod-save-report').textContent.includes('预检生效顺序与存档同名同序'))
    throw Error('plugin list did not restore the original order');
  let blob;
  const click=HTMLAnchorElement.prototype.click;
  try {
    HTMLAnchorElement.prototype.click=function(){
      if (this.download==='Plugins.txt') blob=fetch(this.href).then(r=>r.arrayBuffer());
    };
    $('#mod-list-export').click();
  } finally {HTMLAnchorElement.prototype.click=click;}
  if (!blob || String.fromCharCode(...new Uint8Array(await blob))!=='Oblivion.esm\r\nSecond.esp\r\nSample.esp\r\n')
    throw Error('incorrect Plugins.txt export');
  return {blockedPartial:true,isolated:true,restored:true,exportedCRLF:true};
}

async function checkBackups(id,initial) {
  const stores=async()=>(await indexedDB.databases()).filter(d=>d.name.startsWith('ReOblivion-saves-'));
  if (location.hostname!=='127.0.0.1' || !/^backup-[a-f0-9]{16}$/.test(id) || (await stores()).length)
    throw Error('disposable backup trial requires a new loopback profile');
  const {openSaveStore}=await import('/web/vfs/save_store.mjs');
  const {saveDir}=await import('/web/vfs/profile.mjs');
  const path=saveDir+'\\QuickSave.ess',backup=saveDir+'\\QuickSave.bak';
  async function inspect(value) {
    const profile=$('#mod-profile');
    profile.value=value;
    profile.dispatchEvent(new Event('input',{bubbles:true}));
    if ($('#mod-backups')) throw Error('stale backup view');
    $('#mod-preview').click();
    await until(()=>$('#mod-backups'),'backup controls');
    $('#mod-backups').click();
    await until(()=>$('.mod-backups').textContent.includes('没有可用存档'),'empty backup view');
    return $('#mod-result').dataset.fingerprint;
  }
  const fingerprint=await inspect(id);
  if (fingerprint===initial || (await stores()).length) throw Error('inspection created a save database');
  const key='m0:'+id+':'+fingerprint,context=JSON.stringify(['tes4-1.0.228-cb6aa2fb',id,id,fingerprint]);
  const first=new Uint8Array(await save(['Oblivion.esm','Second.esp','Sample.esp']).arrayBuffer());
  const second=first.slice();
  first[38]=1;
  second[38]=2;
  // Only write synthetic fixtures in the disposable random test namespaces.
  const db=await openSaveStore(key,context);
  try {
    if (db.revisions().length) throw Error('unexpected existing fixture');
    for (const data of [first,second]) {
      if (data===second && db.saves.rotate(path,backup)!==0) throw Error('backup fixture rotation');
      const writer=db.saves.create(path);
      if (!writer.write(0,data)) throw Error('backup fixture write');
      await writer.prepare();
      writer.close();
    }
  } finally {db.close();}
  $('#mod-backups').click();
  await until(()=>$('.mod-backups [data-generation="previous"]'),'verified backup generations');
  async function download(generation,kind) {
    const btn=$('.mod-backups [data-generation="'+generation+'"] [data-export="'+kind+'"]');
    const click=HTMLAnchorElement.prototype.click;
    let bytes,filename;
    try {
      HTMLAnchorElement.prototype.click=function(){
        filename=this.download;
        bytes=fetch(this.href).then(r=>r.arrayBuffer());
      };
      btn.click();
      await until(()=>bytes || $('.mod-backups .mod-warning'),'save export');
      if (!bytes) throw Error('save export failed');
      return {filename,data:new Uint8Array(await bytes)};
    } finally {HTMLAnchorElement.prototype.click=click;}
  }
  const latest=await download('latest','ess'),previous=await download('previous','ess');
  const meta=await download('latest','json'),side=JSON.parse(new TextDecoder().decode(meta.data));
  const olderMeta=await download('previous','json');
  const same=(a,b)=>a?.length===b.length && a.every((v,i)=>v===b[i]);
  if (!same(latest.data,second) || !same(previous.data,first) || latest.filename===previous.filename ||
      !previous.filename.endsWith('.ess') || !latest.filename.endsWith('.ess') ||
      side.file!==latest.filename || side.leaf!=='QuickSave.ess' || side.fingerprint!==fingerprint ||
      side.revision!==2 || side.size!==second.length || side.savePlugins.join()!=='Oblivion.esm,Second.esp,Sample.esp' ||
      side.sha256!==new Uint8Array(await crypto.subtle.digest('SHA-256',second)).toHex())
    throw Error('save bytes or sidecar mismatch');
  async function prepare(ess,json,alias='',error) {
    $('.mod-backups details').open=true;
    const slot=$('#mod-backup-slot');
    slot.value=alias;
    slot.dispatchEvent(new Event('input',{bubbles:true}));
    select($('#mod-backup-files'),new File([ess.data],ess.filename),new File([json.data],json.filename));
    if ($('#mod-backup-confirm')) throw Error('stale confirmation');
    $('#mod-backup-check').click();
    await until(()=>$('#mod-backup-confirm') || $('.mod-backups .mod-warning'),'inspect backup');
    const warning=$('.mod-backups .mod-warning');
    if (error) {
      if (!warning?.textContent.includes(error) || $('#mod-backup-restore')) throw Error('unexpected backup approval');
    } else if (warning || !$('#mod-backup-restore').disabled) throw Error(warning?.textContent??'missing confirmation gate');
  }
  async function commit(leaf) {
    $('#mod-backup-confirm').click();
    $('#mod-backup-restore').click();
    await until(()=>!$('#mod-backups').matches(':disabled') && !$('#mod-backup-confirm'),'insert backup');
    const status=$('.mod-backups [role="status"]');
    if (leaf?status.dataset.restored!==leaf:!status.textContent.includes('已变化'))
      throw Error('unexpected insert result '+status.textContent);
  }
  await prepare(latest,meta,'','已存在');
  const check=await openSaveStore(key,context);
  try {
    if (check.revisions().join()!=='2' || !same(check.saves.read(path),second) || !same(check.saves.read(backup),first))
      throw Error('backup inspection changed the source');
  } finally {check.close();}
  const target='restore-'+id.slice(7),targetFingerprint=await inspect(target);
  const targetKey='m0:'+target+':'+targetFingerprint;
  const targetContext=JSON.stringify(['tes4-1.0.228-cb6aa2fb',target,target,targetFingerprint]);
  await prepare(latest,meta);
  if ((await stores()).length!==1) throw Error('inspection created a target store');
  await commit('QuickSave.ess');
  await prepare(previous,olderMeta,'Recovered');
  await commit('Recovered.ess');
  await prepare(latest,meta,'Race');
  // Simulate a second tab winning the race after the preview.
  const racePath=saveDir+'\\Race.ess',other=await openSaveStore(targetKey,targetContext);
  try {
    const writer=other.saves.create(racePath);
    if (!writer.write(0,first)) throw Error('concurrent save fixture failed');
    await writer.prepare();
    writer.close();
  } finally {other.close();}
  await commit(null);
  const reopened=await openSaveStore(targetKey,targetContext);
  try {
    if (reopened.revisions().join()!=='1,1,1' || reopened.saves.stat(backup) ||
        !same(reopened.saves.read(path),second) || !same(reopened.saves.read(saveDir+'\\Recovered.ess'),first) ||
        !same(reopened.saves.read(racePath),first)) throw Error('inserted saves or concurrent winner changed');
  } finally {reopened.close();}
  if (await inspect('lab')!==initial || (await stores()).length!==2 || $('#mod-launch').disabled)
    throw Error('backup leaked into game namespace');
  return {emptyReadOnly:true,latest:true,previous:true,metadata:true,unchanged:true,isolated:true,
    refusedOccupied:true,restoredNew:true,restoredAlias:true,raceBlocked:true};
}

try {
  const {pace,ioWorker,ioWindow,backupTrial,packed}=await fetch('/profile').then(r=>r.json());
  const mode=packed?pace+'-engine-io3-packed':[pace,ioWindow===3?'io3':ioWorker?'io':undefined].filter(Boolean).join('-');
  history.replaceState(null,'','/?mods=1'+(mode?'#'+mode:''));
  await import('/web/play.mjs');
  await until(()=>$('#mod-directory'),'picker');
  const files=directory(1600000000000);
  select($('#mod-directory'),...files);
  const enabled=()=>$('#mod-packages [data-package] input[type=checkbox]');
  await until(()=>enabled(),'package');
  if (enabled().checked || !$('#mod-launch').disabled) throw Error('unexpected preselection');
  enabled().click();
  await until(()=>$('#mod-plugins').textContent.toLowerCase().includes('sample.esp'),'plugin');
  $('#mod-preview').click();
  await until(()=>!$('#mod-launch').disabled,'preview');
  const checkedSave=await checkSaveOrder();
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
    select(picker(),...directory);
    await until(()=>!$('#mod-preview').disabled && enabled()?.checked,'restored package');
    $('#mod-preview').click();
  }
  await restore(directory(files[0].lastModified+1000));
  await until(()=>$('#mod-confirm-change'),'changed package');
  if (!$('#mod-launch').disabled || $('#mod-result').dataset.fingerprint===initial)
    throw Error('modified package not isolated');
  await restore(files);
  await until(()=>!$('#mod-launch').disabled,'verified original');
  if ($('#mod-result').dataset.fingerprint!==initial || $('#mod-confirm-change')) throw Error('restore mismatch');
  const checkedList=await checkPluginList(initial);
  const checkedBackups=await checkBackups(backupTrial,initial);
  if (performance.getEntriesByName(location.origin+'/game.wasm').length) throw Error('early engine load');
  $('#mod-launch').click();
  await until(()=>$('#loading').hidden && $('#status').textContent.includes(' FPS'),'first presentation',180000);
  const label=$('header small'),fingerprint=label.dataset.fingerprint,plugins=label.title.split('\n');
  const stores=(await indexedDB.databases()).filter(d=>d.name.startsWith('ReOblivion-saves-'));
  if (fingerprint!==initial || $('#mod-directory') || !$('#mods').hidden || $('#stage').hidden || !$('canvas').getBoundingClientRect().width ||
      stores.length!==3 || !stores.some(d=>d.name==='ReOblivion-saves-m0:lab:'+fingerprint) ||
      !stores.some(d=>d.name.startsWith('ReOblivion-saves-m0:restore-'+backupTrial.slice(7)+':')) ||
      !stores.some(d=>d.name.startsWith('ReOblivion-saves-m0:'+backupTrial+':')))
    throw Error('missing isolated saves or canvas');
  const paceShown=$('#status').textContent.includes('限速') && $('#status').title.includes('最高 1 秒请求') &&
    $('#status').title.includes('空闲后加速')===(pace==='balanced-recovery') &&
    $('#status').title.includes('音频优先使用空闲额度')===(pace==='balanced-audio');
  const workerShown=$('#status').title.includes('独立读取 Worker');
  const windowShown=$('#status').title.includes('每次最多并行 3 页');
  const packsShown=$('#status').title.includes('压缩资源包');
  await report({...(packed?{packsShown}:{}),...(ioWindow===3?{windowShown}:{}),...(ioWorker?{workerShown}:{}),...(pace?{paced:pace,paceShown}:{}),plugins,fingerprint,profile:label.textContent,bytes:files.reduce((n,f)=>n+f.size,0),checkedSave,checkedList,checkedBackups,playerVisible:true,restored:true,blockedChanged:true,
    userAgent:navigator.userAgent.match(/(?:Headless)?Chrome\/[\d.]+/)?.[0]});
} catch (error) {
  await report({error:String(error),stack:error.stack?.slice(0,500)});
}
