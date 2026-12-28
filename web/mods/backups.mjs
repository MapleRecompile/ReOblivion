import {listSaveExports,readSaveExport} from '../vfs/save_export.mjs';
import {readSavePlugins,compareSavePlugins} from './save.mjs';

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
    size,sha256,savePlugins:names,profile:lock.config,fingerprint:lock.fingerprint,plugins,
    packages:lock.packages.map(({id,digest})=>({id,digest}))};
  return {stem,bytes,sidecar};
}

export function attachBackups(result,preview,{controls,element,button,download,size}) {
  const panel=element('div',undefined,'mod-backups');
  const list=element('div'),status=element('p');
  status.setAttribute('role','status');
  const show=button('查看存档','只读检查当前配置的本地存档',()=>run(refresh));
  show.id='mod-backups';
  panel.append(show,status,list);
  result.append(panel);

  async function run(work) {
    controls.disabled=true;
    status.classList.remove('mod-warning');
    status.textContent='正在核对本机存档…';
    try {await work();}
    catch (e) {
      status.classList.add('mod-warning');
      status.textContent='未导出 · '+e.message;
    } finally {controls.disabled=false;}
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
