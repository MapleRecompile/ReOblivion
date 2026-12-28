import {saveDir,saveLeaf} from '../vfs/profile.mjs';
import {profileFingerprint} from '../vfs/mod_profile.mjs';
import {saveHash,saveChecksum} from '../vfs/save_store.mjs';
import {planInsert,saveCapacity} from '../vfs/save_insert.mjs';
import {compareSavePlugins,readSavePlugins} from './save.mjs';

const same=(a,b)=>JSON.stringify(a)===JSON.stringify(b);

async function checkSource(meta,lock) {
  const id=meta.profile?.id;
  const config={...lock.config,id,saveNamespace:id};
  if (typeof id!=='string' || !/^[a-z0-9][a-z0-9_-]{0,47}$/.test(id) ||
      (id==='vanilla')!==(lock.config.id==='vanilla') || !same(config,meta.profile))
    throw Error('游戏版本、资源包或插件请求顺序不同，请恢复原配置');
  const plugins=lock.ordered.map(({name,sha256,masters})=>({name,sha256,masters}));
  if (!same(plugins,meta.plugins)) throw Error('插件内容、依赖或生效顺序不同');
  if (!same(lock.packages.map(({id,digest})=>({id,digest})),meta.packages))
    throw Error('资源包摘要不符');
  if (await profileFingerprint(config,lock.packages,lock.ordered)!==meta.fingerprint ||
      await profileFingerprint(lock.config,lock.packages,lock.ordered)!==lock.fingerprint)
    throw Error('来源或当前配置指纹不符');
  return id;
}

async function checkNames(meta,id,ess,json) {
  const {leaf,revision,modifiedMs,size,sha256,backupLeaf}=meta;
  if (typeof leaf!=='string' || !/\.ess$/i.test(leaf) || saveLeaf(saveDir+'\\'+leaf)!==leaf ||
      !Number.isSafeInteger(revision) || revision<1 || !['latest','previous'].includes(meta.part) ||
      !Number.isSafeInteger(modifiedMs) || size!==ess.size ||
      typeof sha256!=='string' || !/^[0-9a-f]{64}$/.test(sha256))
    throw Error('备份文件名、代次或大小无效');
  const bak=leaf.slice(0,-4)+'.bak';
  if (backupLeaf!==undefined && (typeof backupLeaf!=='string' || backupLeaf.toLowerCase()!==bak.toLowerCase()))
    throw Error('备份轮换文件名不符');
  const context=JSON.stringify([meta.profile.gameProfile,id,id,meta.fingerprint]);
  // The first v1 exports didn't carry backupLeaf. Match the original stem
  // against the standard rotation spellings in addition to unrotated saves.
  const aliases=backupLeaf===undefined?[undefined,bak,bak.toLowerCase(),bak.toUpperCase()]:[backupLeaf];
  for (const alias of aliases) {
    const checksum=await saveChecksum({context,leaf,revision,modifiedMs,size,sha256,backupLeaf:alias});
    const stem='ReOblivion-'+id+'-r'+revision+'-'+checksum.slice(0,16);
    if (meta.file===stem+'.ess' && ess.name===meta.file && json.name===stem+'.json') return;
  }
  throw Error('请选择同一次导出的原名 ESS 和校验 JSON');
}

// A matching pair establishes consistency, not authorship. No path, database
// key or context from the sidecar is used to select the destination.
export async function inspectBackup(preview,files,alternate='',storage) {
  const pair=Array.from(files);
  const ess=pair.find(f=>/\.ess$/i.test(f.name)),json=pair.find(f=>/\.json$/i.test(f.name));
  if (pair.length!==2 || !ess || !json || !(ess instanceof File) || !(json instanceof File))
    throw Error('请同时选择一个 ESS 和一个校验 JSON');
  if (json.size>1024*1024 || ess.size>saveCapacity) throw Error('备份超过大小限制');
  let meta;
  try {meta=JSON.parse(await json.text());} catch {throw Error('校验 JSON 无法读取');}
  if (meta?.schema!=='reoblivion-ess-export-v1') throw Error('请选择此管理器导出的存档校验 JSON');
  const source=await checkSource(meta,preview.lock);
  await checkNames(meta,source,ess,json);
  const names=await readSavePlugins(ess);
  if (!same(names,meta.savePlugins) || !compareSavePlugins(names,preview.lock.ordered.map(p=>p.name)).matches)
    throw Error('ESS 中的插件或顺序与配置不符');
  if (await saveHash(new Uint8Array(await ess.arrayBuffer()))!==meta.sha256)
    throw Error('ESS 内容摘要不符');
  const leaf=alternate===''?meta.leaf:alternate+'.ess';
  if (alternate!=='' && (typeof alternate!=='string' || !/^[a-z0-9][a-z0-9 _-]{0,47}$/i.test(alternate) ||
      / $/.test(alternate))) throw Error('新槽名须以英文或数字开头，可含空格、短横线和下划线');
  const insert=await planInsert(preview,{leaf,modifiedMs:meta.modifiedMs,size:meta.size,sha256:meta.sha256},storage);
  let consumed=false;
  return Object.freeze({source,destination:preview.lock.config.id,original:meta.leaf,leaf,
    part:meta.part,revision:meta.revision,sha256:meta.sha256,size:meta.size,
    async commit({confirmed=false}={}) {
      if (confirmed!==true || consumed) throw Error('请先检查并确认本次恢复');
      consumed=true;
      // The user may have replaced the file after inspecting it. The insert
      // path verifies this fresh copy again before opening a write transaction.
      await insert(new Uint8Array(await ess.arrayBuffer()));
    }});
}
