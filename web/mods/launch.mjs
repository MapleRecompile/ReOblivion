import {scanModDirectory,verifyModDirectory} from '../vfs/mod_directory.mjs';
import {resolveModProfile} from '../vfs/mod_profile.mjs';

// Structured cloning preserves File bytes but not necessarily the picker path.
// Retain paths separately and recheck them against each received File name.
export async function resolveModLaunch(base,launch,{createHash,signal}={}) {
  const {profile,packages,generation,fingerprint}=launch;
  const ids=profile.packagesLowToHigh;
  if (!Array.isArray(packages) || !Array.isArray(ids) || packages.length!==ids.length ||
      packages.some(({id},i)=>id!==ids[i]) || !/^[0-9a-f]{64}$/.test(fingerprint))
    throw Error('invalid mod launch');
  const installed=[];
  for (const {id,entries} of packages) {
    const files=entries.map(({file,path})=>{
      if (!(file instanceof File) || typeof path!=='string' ||
          file.webkitRelativePath && file.webkitRelativePath!==path) throw Error('invalid mod file');
      if (!file.webkitRelativePath) Object.defineProperty(file,'webkitRelativePath',{value:path});
      return file;
    });
    const report=scanModDirectory(id,files);
    installed.push(await verifyModDirectory(report,{createHash,signal}));
  }
  const result=await resolveModProfile({base,profile,installed,generation});
  if (result.lock.fingerprint!==fingerprint) throw Error('mod configuration changed after preview');
  return result;
}

function move(list,key,offset) {
  const from=list.indexOf(key),to=from+offset;
  if (from<0 || ![-1,1].includes(offset) || to<0 || to>=list.length) throw RangeError('invalid order');
  [list[from],list[to]]=[list[to],list[from]];
}

// previewPlugins reports the complete traversal path. A plugin filename
// cannot contain '>', so the final component identifies the missing master.
export function explainModError(error,packages) {
  const message=error.message??String(error);
  if (message.startsWith('dependency cycle ')) return '插件依赖成环 · '+message.slice('dependency cycle '.length);
  if (!message.startsWith('missing or disabled ')) return message;
  const chain=message.slice('missing or disabled '.length).split(' -> ');
  const key=chain.at(-1).toLowerCase();
  const candidates=packages.filter(p=>p.report.ready && p.report.plugins.some(name=>name.toLowerCase()===key));
  const prefix='缺少已启用的依赖 · '+chain.join(' → ')+'。';
  if (candidates.some(p=>p.enabled)) return prefix+'请在插件栏勾选 '+key+'。';
  if (!candidates.length) return prefix+'请添加包含 '+key+' 的目录。';
  return prefix+'可启用的资源包 · '+candidates.map(p=>p.title).join('、')+'。';
}

// Only snapshots whose preview succeeded may leave the configuration screen.
export function modSession({base,createHash}) {
  const packages=new Map(),disabled=new Set();
  let priority=[],order=[],plugins=new Map(),generation=1,profileId='lab',ready;
  function change() {
    generation++;
    ready=undefined;
    const visible=new Map();
    for (const id of priority) {
      const p=packages.get(id);
      if (p.enabled) for (const name of p.report.plugins)
        visible.set(name.toLowerCase(),{name,provider:id});
    }
    order=order.filter(key=>visible.has(key));
    for (const key of visible.keys()) if (!plugins.has(key)) order.push(key);
    plugins=visible;
  }
  function add(selection) {
    const files=Array.from(selection);
    if (!files.length) throw Error('empty directory');
    const title=files[0].webkitRelativePath?.split('/')[0] || files[0].name;
    const slug=title.toLowerCase().replace(/[^a-z0-9]+/g,'-').replace(/^-+|-+$/g,'').slice(0,48);
    const stem='mod-'+(slug || 'pack');
    let id=stem;
    for (let i=2;packages.has(id);i++) id=stem+'-'+i;
    const report=scanModDirectory(id,files);
    packages.set(id,{title,report,enabled:false,entries:report.ready?
      files.map(file=>({file,path:file.webkitRelativePath})):[]});
    priority.push(id);
    change();
    return report;
  }
  async function preview({signal}={}) {
    ready=undefined;
    const revision=generation;
    const packagesLowToHigh=priority.filter(id=>packages.get(id).enabled);
    const profile={id:packagesLowToHigh.length?profileId:'vanilla',packagesLowToHigh,
      pluginsEarlyToLate:['Oblivion.esm',...order.filter(k=>!disabled.has(k)).map(k=>plugins.get(k).name)]};
    const installed=[];
    for (const id of packagesLowToHigh) {
      const p=packages.get(id);
      if (!p.layer) p.layer=await verifyModDirectory(p.report,{createHash,signal});
      if (revision!==generation) throw Error('mod selection changed');
      installed.push(p.layer);
    }
    const result=await resolveModProfile({base,installed,generation:revision,profile});
    signal?.throwIfAborted();
    if (revision!==generation) throw Error('mod selection changed');
    const {lock,saveKey}=result;
    ready={profile:lock.config,generation:revision,fingerprint:lock.fingerprint,
      packages:packagesLowToHigh.map(id=>({id,entries:packages.get(id).entries}))};
    return {lock,saveKey};
  }
  return {
    add,preview,
    get packages() {
      return priority.map(id=>{
        const {title,report,enabled}=packages.get(id);
        return {id,title,report,enabled};
      });
    },
    get plugins(){return order.map(key=>({key,...plugins.get(key),enabled:!disabled.has(key)}));},
    get id(){return profileId;},
    set id(id){profileId=id;change();},
    setPackage(id,enabled) {
      const p=packages.get(id);
      if (!p?.report.ready) throw Error('unknown or blocked package');
      p.enabled=!!enabled;
      change();
    },
    setPlugin(key,enabled) {
      if (!plugins.has(key)) throw Error('unknown plugin');
      if (enabled) disabled.delete(key);else disabled.add(key);
      change();
    },
    movePackage(id,offset){move(priority,id,offset);change();},
    movePlugin(key,offset){move(order,key,offset);change();},
    remove(id) {
      if (!packages.delete(id)) throw Error('unknown package');
      priority=priority.filter(k=>k!==id);
      change();
    },
    reset() {
      packages.clear();
      disabled.clear();
      priority=[];
      profileId='lab';
      change();
    },
    launch() {
      if (!ready) throw Error('preview the current selection first');
      return ready;
    }
  };
}
