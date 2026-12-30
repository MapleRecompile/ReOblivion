import {scanModDirectory,verifyModDirectory} from '../vfs/mod_directory.mjs';
import {resolveModProfile} from '../vfs/mod_profile.mjs';
import {saveKeys} from './save.mjs';
import {inspectPluginList,pluginList} from './plugin_list.mjs';
import {compareSelection,readSelection,writeSelection} from './config.mjs';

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
  if (message.startsWith('dependency cycle ')) return 'Circular plugin dependency · '+message.slice('dependency cycle '.length);
  if (!message.startsWith('missing or disabled ')) return message;
  const chain=message.slice('missing or disabled '.length).split(' -> ');
  const key=chain.at(-1).toLowerCase();
  const candidates=packages.filter(p=>p.report.ready && p.report.plugins.some(name=>name.toLowerCase()===key));
  const prefix='Missing or disabled dependency · '+chain.join(' → ')+'. ';
  if (candidates.some(p=>p.enabled)) return prefix+'Enable '+key+' in the Plugins list.';
  if (!candidates.length) return prefix+'Add a folder containing '+key+'.';
  return prefix+'Available packages · '+candidates.map(p=>p.title).join(', ')+'.';
}

// Only snapshots whose preview succeeded may leave the configuration screen.
export function modSession({base,createHash}) {
  const packages=new Map(),disabled=new Set();
  let priority=[],order=[],plugins=new Map(),generation=1,profileId='lab',ready,saved,restoring=false;
  let textOrder;
  const visiblePlugins=()=>order.map(key=>({key,...plugins.get(key),enabled:!disabled.has(key)}));
  const installedPackages=()=>priority.map(id=>{
    const {title,report,enabled}=packages.get(id);
    return {id,title,report,enabled};
  });
  const pending=()=>restoring && saved.packages.some(p=>!packages.get(p.id)?.report.ready);
  function requireComplete() {
    if (pending()) throw Error('Select all folders in the profile again.');
  }
  function change(restore=false) {
    restoring=restore;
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
  function select(selection,slot) {
    const files=Array.from(selection);
    if (!files.length) throw Error('empty directory');
    const title=files[0].webkitRelativePath?.split('/')[0] || files[0].name;
    let id=slot;
    if (!id) {
      const slug=title.toLowerCase().replace(/[^a-z0-9]+/g,'-').replace(/^-+|-+$/g,'').slice(0,48);
      const stem='mod-'+(slug || 'pack');
      id=stem;
      for (let i=2;packages.has(id);i++) id=stem+'-'+i;
    }
    const report=scanModDirectory(id,files);
    packages.set(id,{title,report,enabled:!!slot && report.ready,entries:report.ready?
      files.map(file=>({file,path:file.webkitRelativePath})):[]});
    if (slot) {
      // Directory labels (often "Data") need not be unique. Assign by
      // explicit slot, never by picker order or a filename heuristic.
      priority=saved.packages.map(p=>p.id).filter(k=>packages.has(k));
      change(true);
      const wanted=saved.pluginsEarlyToLate.slice(1).map(p=>p.toLowerCase());
      const extra=[...plugins.keys()].filter(key=>!wanted.includes(key));
      order=[...wanted.filter(key=>plugins.has(key)),...extra];
      disabled.clear();
      for (const key of extra) disabled.add(key);
    } else {
      priority.push(id);
      change();
    }
    return report;
  }
  function selectPlugins(names) {
    requireComplete();
    const requested=saveKeys(names).slice(1);
    if (requested.some(key=>!plugins.has(key))) throw Error('Enable the packages containing the required plugins first.');
    // Never enable a package, reorder resources or choose a different save
    // namespace here. All changes must pass the ordinary preview again.
    const selected=new Set(requested),others=order.filter(key=>!selected.has(key));
    order=[...requested,...others];
    for (const key of requested) disabled.delete(key);
    for (const key of others) disabled.add(key);
    change();
  }
  async function preview({signal}={}) {
    requireComplete();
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
    const orderAdjusted=!!textOrder && lock.ordered.length===textOrder.length &&
      lock.config.pluginsEarlyToLate.every((name,i)=>name.toLowerCase()===textOrder[i]) &&
      lock.ordered.some((p,i)=>p.key!==textOrder[i]);
    const comparison=saved?compareSelection(saved,lock):undefined;
    ready={lock,orderAdjusted,changed:comparison?.matches===false,packet:{
      profile:lock.config,generation:revision,fingerprint:lock.fingerprint,
      packages:packagesLowToHigh.map(id=>({id,entries:packages.get(id).entries}))
    }};
    return {lock,saveKey,saveContext:result.saveContext,comparison,orderAdjusted};
  }
  return {
    add(selection){requireComplete();return select(selection);},
    preview,
    get saved(){return saved;},
    get restoring(){return restoring;},
    get pending(){return pending();},
    importConfig(text) {
      const next=readSelection(text);
      packages.clear();
      disabled.clear();
      priority=[];
      textOrder=undefined;
      saved=next;
      profileId=saved.id==='vanilla'?'lab':saved.id;
      change(!!saved.packages.length);
    },
    restorePackage(id,selection) {
      if (!restoring || !saved.packages.some(p=>p.id===id)) throw Error('unknown restore slot');
      return select(selection,id);
    },
    exportConfig() {
      if (!ready) throw Error('preview the current selection first');
      return writeSelection(ready.lock);
    },
    get packages(){return installedPackages();},
    get plugins(){return visiblePlugins();},
    get id(){return profileId;},
    set id(id){requireComplete();profileId=id;change();},
    setPackage(id,enabled) {
      requireComplete();
      const p=packages.get(id);
      if (!p?.report.ready) throw Error('unknown or blocked package');
      p.enabled=!!enabled;
      change();
    },
    setPlugin(key,enabled) {
      requireComplete();
      if (!plugins.has(key)) throw Error('unknown plugin');
      if (enabled) disabled.delete(key);else disabled.add(key);
      change();
    },
    selectSavePlugins:selectPlugins,
    inspectPluginList(text) {
      requireComplete();
      const revision=generation;
      const plan=inspectPluginList(text,installedPackages(),visiblePlugins());
      const {names,blocked}=plan,duplicateProviders=plan.overrides.length>0;
      return {...plan,apply({acceptOverrides=false}={}) {
        if (revision!==generation) throw Error('The profile has changed. Review the plugin list again.');
        if (blocked) throw Error('Resolve duplicate entries, missing plugins and disabled packages first.');
        if (duplicateProviders && acceptOverrides!==true) throw Error('Check which version of each duplicate plugin will load.');
        selectPlugins(names);
        textOrder=names.map(name=>name.toLowerCase());
      }};
    },
    exportPluginList() {
      if (!ready) throw Error('preview the current selection first');
      return pluginList(ready.lock);
    },
    movePackage(id,offset){requireComplete();move(priority,id,offset);change();},
    movePlugin(key,offset){requireComplete();move(order,key,offset);change();},
    remove(id) {
      requireComplete();
      if (!packages.delete(id)) throw Error('unknown package');
      priority=priority.filter(k=>k!==id);
      change();
    },
    reset() {
      textOrder=undefined;
      saved=undefined;
      packages.clear();
      disabled.clear();
      priority=[];
      profileId='lab';
      change();
    },
    launch({acceptChanged=false,acceptOrder=false}={}) {
      if (!ready) throw Error('preview the current selection first');
      if (ready.changed && acceptChanged!==true) throw Error('The profile fingerprint has changed. Confirm that you want to use a separate set of saves.');
      if (ready.orderAdjusted && acceptOrder!==true) throw Error('Confirm the final load order after dependency checks.');
      return ready.packet;
    }
  };
}
