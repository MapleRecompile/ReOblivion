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
    throw Error('存档中的插件名或顺序与预检配置不符，已停止导出');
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
  const show=button('查看存档','只读检查当前配置的本地存档',()=>run(refresh));
  show.id='mod-backups';
  const restore=element('details');
  restore.innerHTML='<summary>从备份恢复到空槽</summary>'+
    '<p>请先关闭同配置的游戏。同时选择自己导出的同名 ESS 和校验 JSON。校验无法证明文件来源。</p>'+
    '<label>备份文件 <input type="file" id="mod-backup-files" accept=".ess,.json" multiple></label>'+
    '<label class="mod-identity">新槽名 <input id="mod-backup-slot" maxlength="48" autocomplete="off" placeholder="留空沿用原槽名">'+
    '<small>无需扩展名。仅当槽位不存在时才能恢复。</small></label>';
  const files=restore.querySelector('#mod-backup-files'),slot=restore.querySelector('#mod-backup-slot');
  const review=element('div');
  const check=button('检查备份','核对备份文件、依赖和目标槽位',()=>run(inspect));
  check.id='mod-backup-check';
  restore.append(check,review);
  files.onchange=slot.oninput=()=>{
    review.replaceChildren();
    status.textContent='';
    delete status.dataset.restored;
  };
  panel.append(show,list,restore,status);
  result.append(panel);

  async function run(work) {
    controls.disabled=true;
    delete status.dataset.restored;
    status.classList.remove('mod-warning');
    status.textContent='正在核对本机存档…';
    try {await work();}
    catch (e) {
      status.classList.add('mod-warning');
      status.textContent='操作失败 · '+e.message;
    } finally {controls.disabled=false;}
  }
  async function inspect() {
    review.replaceChildren();
    const plan=await inspectBackup(preview,files.files,slot.value);
    if (!panel.isConnected) return;
    status.textContent='文件、插件和配置校验通过。请核对来源和目标。';
    const generation=plan.part==='latest'?'当前代':'上一代';
    review.append(element('p',plan.source+' / '+plan.original+' · '+generation+' #'+plan.revision+
      ' → '+plan.destination+' / '+plan.leaf+' · 新建 #1'),
      element('small',size(plan.size)+' · SHA-256 '+plan.sha256));
    const actions=element('div',undefined,'mod-tools');
    const label=element('label'),confirm=element('input');
    confirm.id='mod-backup-confirm';
    confirm.type='checkbox';
    label.append(confirm,'我确认来源和目标，创建此存档副本');
    const apply=button('恢复到空槽','仅新增已核对的存档副本',()=>run(async()=>{
      if (!apply.isConnected || !confirm.checked) throw Error('请重新检查备份并确认');
      review.replaceChildren();
      await plan.commit({confirmed:true});
      files.value=slot.value='';
      status.dataset.restored=plan.leaf;
      try {
        await refresh();
        status.textContent='已恢复 '+plan.leaf+'，原有存档未变。';
      } catch {
        status.textContent='已恢复 '+plan.leaf+'，请重新刷新存档列表。';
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
    show.textContent='刷新存档';
    status.textContent=entries.length?'仅下载副本。游戏若仍在运行，请先完成保存，再刷新列表。':
      '此浏览器在当前配置下没有可用存档。';
    for (const entry of entries) {
      const generation=entry.part==='latest'?'当前代':'上一代';
      if (entry.invalid) {
        list.append(element('p',entry.key+' · '+generation+'缺失或校验失败，无法导出。','mod-warning'));
        continue;
      }
      const row=element('div',undefined,'mod-slot');
      row.dataset.save=entry.key;
      row.dataset.generation=entry.part;
      const title=entry.leaf+' · '+generation+' #'+entry.revision;
      const caption=element('span',title);
      caption.append(element('small',new Date(entry.modifiedMs).toLocaleString()+' · '+
        size(entry.size)+' · SHA-256 '+entry.sha256.slice(0,12)));
      const save=sidecar=>run(async()=>{
        const data=await prepareBackup(preview,entry);
        if (!panel.isConnected) return;
        const ok=sidecar?download(data.stem+'.json','application/json',()=>JSON.stringify(data.sidecar,null,2)+'\n'):
          download(data.stem+'.ess','application/octet-stream',()=>data.bytes);
        if (!ok) throw Error('浏览器下载请求失败');
        status.textContent='已请求下载 '+title+(sidecar?' 的校验信息。':' 的原始 ESS 副本。');
      });
      const ess=button('下载 ESS','下载 '+title+' 的原始 ESS',()=>save(false));
      const json=button('校验信息','下载 '+title+' 的校验信息 JSON',()=>save(true));
      ess.dataset.export='ess';
      json.dataset.export='json';
      row.append(caption,ess,json);
      list.append(row);
    }
  }
}
