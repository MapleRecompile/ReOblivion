import {attachBackups} from './backups.mjs';
import {explainModError,modSession} from './launch.mjs';
import {listLimit} from './plugin_list.mjs';
import {configLimit} from './config.mjs';
import {readSavePlugins,compareSavePlugins} from './save.mjs';

const size=n=>n<1024?n+' B':n<1048576?Math.ceil(n/1024)+' KiB':(n/1048576).toFixed(1)+' MiB';
const count=(n,noun)=>n+' '+noun+(n===1?'':'s');
const reasons=new Map([
  ['native code or installer unsupported','Native code and installers are not supported'],
  ['invalid directory entry','Invalid folder entry'],
  ['inconsistent directory selection','Choose files from a single folder'],
  ['unsafe path','Unsafe file path'],
  ['mixed Data and package roots','Files appear in both the package root and its Data folder'],
  ['protected base content','Mods cannot replace the base master file or archives'],
  ['unsupported XP file size','File exceeds the 4 GiB limit'],
  ['unsupported XP path','Game path is too long or contains non-ASCII characters'],
  ['unsupported game data','Unsupported file type or path'],
  ['duplicate path','Duplicate file path'],
  ['no supported files','No supported game files found']
]);

function element(tag,text,cls) {
  const el=document.createElement(tag);
  if (text!==undefined) el.textContent=text;
  if (cls) el.className=cls;
  return el;
}

export function attachModManager(root,{base,createHash,onLaunch}) {
  const session=modSession({base,createHash});
  root.classList.add('mod-manager');
  // All picker and plugin text below goes through textContent.
  root.innerHTML='<fieldset><div class="mod-title"><div><h2>Mod Manager</h2>'+
    '<p>Choose unpacked mod folders. Files stay on your device and the base game stays intact.</p></div>'+
    '<div class="mod-tools"><label class="mod-pick" title="Replace the current selection with a local JSON profile">Import Profile'+
    '<input id="mod-import" type="file" accept=".json,application/json"></label>'+
    '<label class="mod-pick">+ Add Folder<input id="mod-directory" type="file" webkitdirectory multiple></label></div></div>'+
    '<div id="mod-restore"></div>'+
    '<fieldset class="mod-columns"><div><h3>Mod Packages <small>Low priority → High priority</small></h3>'+
    '<p>Enable packages with the checkboxes. If files share a path, the lower package wins.</p><div id="mod-packages"></div></div>'+
    '<div><h3>Plugins <small>Load first → Load last</small></h3><p>Choose which plugins to load. Masters and dependencies load first.</p>'+
    '<div id="mod-plugins"></div></div></fieldset>'+
    '<div class="mod-tools"><label class="mod-pick">Import Plugins.txt'+
    '<input id="mod-list-file" type="file" accept=".txt,text/plain"></label>'+
    '<button type="button" id="mod-list-export" disabled>Export Plugins.txt</button>'+
    '<small>Importing updates plugin selection and load order. Package order stays the same.</small></div>'+
    '<div id="mod-list-report" aria-live="polite"></div>'+
    '<label class="mod-identity">Save profile <input id="mod-profile" maxlength="48" autocomplete="off" spellcheck="false">'+
    '<small id="mod-context"></small></label>'+
    '<div class="mod-tools mod-save"><label class="mod-pick">Check Save Dependencies'+
    '<input id="mod-save-file" type="file" accept=".ess,.bak"></label>'+
    '<small>Reads the plugin list from a local .ess or .bak file without importing the save.</small></div>'+
    '<div id="mod-save-report" aria-live="polite"></div>'+
    '<div id="mod-result"></div><div class="mod-buttons"><button type="button" id="mod-reset">Clear Selection</button>'+
    '<button type="button" id="mod-export" title="Export enabled packages, plugin order and profile fingerprint without game files" disabled>Export Profile</button>'+
    '<button type="button" id="mod-preview">Verify Profile</button>'+
    '<button type="button" id="mod-launch" disabled>Launch Game</button></div></fieldset>'+
    '<div class="mod-feedback"><span id="mod-status" role="status" aria-live="polite"></span>'+
    '<button type="button" id="mod-cancel" hidden>Cancel Verification</button></div>';
  const get=id=>root.querySelector('#mod-'+id);
  const controls=root.querySelector('fieldset'),input=get('directory'),profile=get('profile');
  const status=get('status'),result=get('result'),start=get('launch'),cancel=get('cancel');
  const load=get('import'),save=get('export'),restore=get('restore');
  const saveFile=get('save-file'),saveReport=get('save-report');
  const listFile=get('list-file'),listExport=get('list-export'),listReport=get('list-report');
  let controller,disposed=false,saveNames,resolved,listText;

  function updateLaunch() {
    listExport.disabled=!resolved || listText!==undefined;
    start.disabled=listExport.disabled || get('confirm-change')?.checked===false ||
      get('confirm-order')?.checked===false;
  }

  function message(text,error=false) {
    status.textContent=text;
    status.classList.toggle('mod-warning',error);
  }
  function invalidate() {
    resolved=undefined;
    listExport.disabled=true;
    renderList();
    renderSave();
    result.replaceChildren();
    delete result.dataset.fingerprint;
    start.disabled=true;
    save.disabled=true;
    message('Verify your profile before launching the game.');
  }
  function button(label,hint,action,disabled=false) {
    const b=element('button',label);
    b.type='button';
    b.title=hint;
    b.setAttribute('aria-label',hint);
    b.disabled=disabled;
    b.onclick=action;
    return b;
  }
  function row(title,note,enabled,change,blocked=false) {
    const box=element('div',undefined,'mod-row');
    const label=element('label'),check=element('input');
    check.type='checkbox';
    check.checked=enabled;
    check.disabled=blocked;
    check.onchange=()=>{change(check.checked);render();};
    const caption=element('span',title);
    caption.append(element('small',note));
    label.append(check,caption);
    box.append(label);
    return box;
  }
  function arrows(box,title,i,count,move) {
    const shift=offset=>()=>{move(offset);render();};
    box.append(button('↑','Move '+title+' up',shift(-1),!i),button('↓','Move '+title+' down',shift(1),i===count-1));
  }
  function renderList() {
    listFile.disabled=session.pending;
    listReport.replaceChildren();
    updateLaunch();
    if (listText===undefined) return;
    const plan=session.inspectPluginList(listText);
    listReport.append(element('h3','Review Plugins.txt'),
      element('p',plan.names.join(' → ')),
      element('small','Plugins are matched by filename. The list cannot verify versions or restore a save profile fingerprint.'));
    if (plan.addedBase) listReport.append(element('p','Added Oblivion.esm as the required first entry.'));
    for (const [label,items] of [['Duplicate entries',plan.duplicates],['Missing plugins',plan.missing],
        ['Disabled packages',plan.inactive],['Will enable',plan.enable],['Will disable',plan.disable],
        ['Plugins in multiple packages',plan.overrides]])
      if (items.length) listReport.append(element('p',label+' · '+items.join(', '),'mod-warning'));
    const actions=element('div',undefined,'mod-tools');
    if (!plan.blocked) {
      let confirm;
      const apply=button('Apply List','Enable and order the listed plugins and disable all others',()=>{
        try {
          plan.apply({acceptOverrides:confirm?.checked});
          listText=undefined;
          render();
          message('List applied. Verify the profile again and review the final load order.');
        } catch (e) {message(e.message,true);}
      },!!plan.overrides.length);
      apply.id='mod-list-apply';
      if (plan.overrides.length) {
        const label=element('label');
        confirm=element('input');
        confirm.type='checkbox';
        confirm.id='mod-list-confirm';
        confirm.onchange=()=>{apply.disabled=!confirm.checked;};
        label.append(confirm,'I have checked which version of each duplicate plugin will load.');
        actions.append(label);
      }
      actions.append(apply);
    }
    const dismiss=button('Cancel Import','Discard the pending plugin list',()=>{listText=undefined;renderList();});
    dismiss.id='mod-list-dismiss';
    actions.append(dismiss);
    listReport.append(actions);
  }
  listFile.onchange=async()=>{
    const [file]=listFile.files;
    if (!file) return;
    controls.disabled=true;
    try {
      if (file.size>listLimit) throw Error('Plugins.txt exceeds 128 KiB.');
      const text=new TextDecoder('utf-8',{fatal:true}).decode(await file.arrayBuffer());
      if (disposed) return;
      listText=text;
      renderList();
    } catch (e) {
      if (!disposed) {
        listText=undefined;
        renderList();
        listReport.append(element('p','List not applied · '+e.message,'mod-warning'));
      }
    } finally {listFile.value='';controls.disabled=false;}
  };
  function renderSave() {
    saveReport.replaceChildren();
    if (!saveNames) return;
    const plugins=session.plugins;
    const requested=['Oblivion.esm',...plugins.filter(p=>p.enabled).map(p=>p.name)];
    const diff=compareSavePlugins(saveNames,resolved??requested);
    const list=element('details');
    list.append(element('summary','Saved load order · '+count(saveNames.length,'plugin')),
      element('p',saveNames.join(' → ')));
    saveReport.append(list);
    const scope=resolved?'The verified load order':'The current selection';
    saveReport.append(element('p',scope+(diff.matches?' matches the plugin names and order in the save. ':' differs from the save. ')+
      'The save cannot verify plugin versions, file contents or script compatibility.',diff.matches?'':'mod-warning'));
    const packages=session.packages;
    let available=true;
    for (const name of diff.missing) {
      const key=name.toLowerCase();
      let note='Plugin disabled';
      if (!plugins.some(p=>p.key===key)) {
        available=false;
        const candidates=packages.filter(p=>p.report.ready &&
          p.report.plugins.some(n=>n.toLowerCase()===key));
        note=candidates.length?'Enable a package · '+candidates.map(p=>p.title).join(', '):'Add a folder containing this plugin.';
      }
      saveReport.append(element('p',name+' · '+note,'mod-warning'));
    }
    if (diff.extra.length) saveReport.append(element('p','Extra plugins · '+diff.extra.join(', ')));
    if (diff.reordered) saveReport.append(element('p','Shared plugins are in a different order.'));
    const actions=element('div',undefined,'mod-tools');
    if (resolved && !diff.matches && compareSavePlugins(saveNames,requested).matches)
      saveReport.append(element('p','Dependencies changed the load order. Check the master files and plugin versions.','mod-warning'));
    else if (!diff.matches && available && !session.pending) {
      const apply=button('Match Save','Use the saved plugin order and disable extra plugins',()=>{
        session.selectSavePlugins(saveNames);
        render();
        message('Plugins updated. Verify the profile again. Dependencies may change the final order.');
      });
      apply.id='mod-save-apply';
      actions.append(apply,element('small','Disables extra plugins and keeps the package order.'));
    }
    actions.append(button('Clear Comparison','Clear the save comparison',()=>{saveNames=undefined;renderSave();}));
    saveReport.append(actions);
  }
  saveFile.onchange=async()=>{
    const [file]=saveFile.files;
    if (!file) return;
    controls.disabled=true;
    try {
      const names=await readSavePlugins(file);
      if (!disposed) {saveNames=names;renderSave();}
    } catch (e) {
      if (!disposed) {
        saveNames=undefined;
        saveReport.replaceChildren(element('p','Save check failed · '+e.message,'mod-warning'));
      }
    } finally {saveFile.value='';controls.disabled=false;}
  };
  function renderRestore(packages) {
    restore.replaceChildren();
    const {saved,restoring,pending}=session;
    input.disabled=pending;
    root.querySelector('.mod-columns').disabled=pending;
    get('preview').disabled=pending;
    if (!saved) return;
    restore.append(element('h3','Imported profile '+saved.id+' · '+saved.fingerprint.slice(0,12)));
    if (!restoring) return;
    const selected=new Map(packages.map(p=>[p.id,p]));
    restore.append(element('p','Choose a local folder for each package in any order. Verification checks the files again. Plugins disabled in the profile stay off by default.'));
    for (const {id,title,digest} of saved.packages) {
      const pkg=selected.get(id),box=element('div',undefined,'mod-slot');
      box.dataset.restore=id;
      const caption=element('span',title+' · '+id);
      const detail=pkg?(pkg.report.ready?'Selected · '+pkg.title:'Blocked. Check the files and choose another folder.'):'No folder selected';
      caption.append(element('small',detail+' · '+digest.slice(0,12)));
      const pick=element('label',pkg?'Change Folder':'Choose Folder','mod-pick');
      const picker=element('input');
      picker.type='file';
      picker.multiple=true;
      picker.setAttribute('webkitdirectory','');
      picker.setAttribute('aria-label','Choose a folder for '+title+' ('+id+')');
      picker.onchange=()=>{
        if (!picker.files.length) return;
        try {session.restorePackage(id,picker.files);render();}
        catch (e) {message('Folder selection failed · '+e.message,true);}
        finally {picker.value='';}
      };
      pick.append(picker);
      box.append(caption,pick);
      restore.append(box);
    }
    if (pending) message('Select all folders above, then verify the profile. Choose Clear Selection to cancel the import.');
  }
  function render() {
    invalidate();
    const packages=session.packages,plugins=session.plugins;
    const entries=get('packages'),list=get('plugins');
    entries.replaceChildren();
    list.replaceChildren();
    renderRestore(packages);
    if (!packages.length) entries.append(element('p',session.pending?'Choose the folders listed in the profile.':'No folders added. You can verify and launch the base game without mods.','mod-empty'));
    packages.forEach(({id,title,report,enabled},i)=>{
      const note=report.ready?count(report.files.length,'file')+' · '+size(report.bytes)+' · '+count(report.plugins.length,'plugin'):
        'Disabled · '+count(report.issues.length,'issue');
      const box=row(title,note,enabled,on=>session.setPackage(id,on),!report.ready);
      box.dataset.package=id;
      arrows(box,title,i,packages.length,d=>session.movePackage(id,d));
      box.append(button('×','Remove '+title,()=>{session.remove(id);render();}));
      entries.append(box);
      if (report.ready) {
        const details=element('details');
        details.append(element('summary','View files and plugins'));
        details.ontoggle=()=>{
          if (!details.open || details.childElementCount>1) return;
          if (report.plugins.length) details.append(element('p','Plugins · '+report.plugins.join(', ')));
          for (const ignored of report.ignored) details.append(element('p','Ignored · '+ignored));
          let next=0;
          function more() {
            for (const file of report.files.slice(next,next+100))
              details.append(element('p',file.path+' · '+size(file.bytes)));
            next+=100;
            if (next<report.files.length) {
              const load=button('Show More','Show the next 100 files',()=>{load.remove();more();});
              details.append(load);
            }
          }
          more();
        };
        entries.append(details);
      } else {
        const issues=element('details',undefined,'mod-warning');
        issues.append(element('summary','View files blocking this package'));
        for (const {path,reason} of report.issues.slice(0,30))
          issues.append(element('p',path+' · '+(reasons.get(reason)??reason)));
        if (report.issues.length>30) issues.append(element('p','Showing the first 30 issues.'));
        entries.append(issues);
      }
    });
    const original=row('Oblivion.esm','Base game master file',true,null,true);
    original.dataset.plugin='oblivion.esm';
    list.append(original);
    const names=new Map([['base','Base game'],...packages.map(p=>[p.id,p.title])]);
    plugins.forEach(({key,name,provider,enabled},i)=>{
      const box=row(name,names.get(provider),enabled,on=>session.setPlugin(key,on));
      box.dataset.plugin=key;
      arrows(box,name,i,plugins.length,d=>session.movePlugin(key,d));
      list.append(box);
    });
    profile.disabled=session.pending || !packages.some(p=>p.enabled);
    profile.value=session.pending || !profile.disabled?session.id:'vanilla';
    get('context').textContent=session.pending?'Restoring profile…':profile.disabled?'The base game uses a separate set of saves.':
      'Use lowercase letters, digits, hyphens or underscores. Changes to the profile create a separate set of saves.';
  }

  load.onchange=async()=>{
    const [file]=load.files;
    if (!file) return;
    controls.disabled=true;
    try {
      if (file.size>configLimit) throw Error('Profile exceeds 1 MiB.');
      const text=await file.text();
      if (disposed) return;
      session.importConfig(text);
      listText=undefined;
      render();
    } catch (e) {message('Import failed · '+e.message,true);}
    finally {load.value='';controls.disabled=false;}
  };
  function download(name,type,content) {
    try {
      const link=element('a');
      link.download=name;
      const url=URL.createObjectURL(new Blob([content()],{type}));
      link.href=url;
      try {link.click();} finally {setTimeout(()=>URL.revokeObjectURL(url),30000);}
      return true;
    } catch(e) {message('Export failed · '+e.message,true);return false;}
  }
  save.onclick=()=>download('reoblivion-'+profile.value+'-'+result.dataset.fingerprint.slice(0,12)+'.json',
    'application/json',()=>session.exportConfig());
  listExport.onclick=()=>download('Plugins.txt','text/plain',()=>session.exportPluginList());
  input.onchange=()=>{
    try { if (input.files.length) {session.add(input.files);render();} }
    catch (e) {message('Import failed · '+e.message,true);}
    finally {input.value='';}
  };
  profile.oninput=()=>{
    session.id=profile.value;
    invalidate();
    if (session.saved) renderRestore(session.packages);
  };
  get('reset').onclick=()=>{listText=saveNames=undefined;session.reset();render();};
  cancel.onclick=()=>controller?.abort();
  get('preview').onclick=async()=>{
    invalidate();
    if (!profile.disabled && (!/^[a-z0-9][a-z0-9_-]{0,47}$/.test(profile.value) || profile.value==='vanilla'))
      return message('Use 1–48 characters starting with a lowercase letter or digit. The name “vanilla” is reserved for the base game.',true);
    controller=new AbortController();
    controls.disabled=true;
    cancel.hidden=false;
    message('Verifying files and plugin dependencies…');
    try {
      const preview=await session.preview({signal:controller.signal});
      const {lock,comparison,orderAdjusted}=preview;
      const {ordered,conflicts,fingerprint,config}=lock;
      resolved=ordered.map(p=>p.name);
      renderSave();
      result.append(element('h3','Final Load Order'),element('p',ordered.map(p=>p.name).join(' → ')));
      const details=element('details');
      details.append(element('summary','Dependencies and sources · '+count(ordered.length,'plugin')));
      for (const p of ordered)
        details.append(element('p',p.name+' · '+p.provider+' · '+(p.masters.length?'Requires '+p.masters.join(', '):'No dependencies')));
      result.append(details);
      if (conflicts.length) {
        const conflictsList=element('details');
        conflictsList.append(element('summary',count(conflicts.length,'file conflict')+' · Last package wins'));
        for (const c of conflicts.slice(0,100))
          conflictsList.append(element('p',c.path+' · '+c.providers.join(' → ')));
        if (conflicts.length>100) conflictsList.append(element('p','Showing the first 100 conflicts.'));
        result.append(conflictsList);
      }
      result.append(element('small','Save location · '+config.saveNamespace+' · '+fingerprint.slice(0,12)));
      result.dataset.fingerprint=fingerprint;
      attachBackups(result,preview,{controls,element,button,download,size});
      save.disabled=listExport.disabled=false;
      if (orderAdjusted) {
        const label=element('label',undefined,'mod-warning'),check=element('input');
        check.type='checkbox';
        check.id='mod-confirm-order';
        check.onchange=updateLaunch;
        label.append(check,'Masters or dependencies changed the order. I have reviewed the final load order above.');
        result.append(element('p','Requested order · '+config.pluginsEarlyToLate.join(' → ')),label);
      }
      if (comparison && !comparison.matches) {
        const warning=element('div',undefined,'mod-warning');
        warning.append(element('p','The original profile fingerprint '+comparison.previous.slice(0,12)+' differs from this one. Existing saves will stay with the original profile.'));
        if (comparison.baseChanged) warning.append(element('p','The base game file list has changed.'));
        for (const {title,id} of comparison.changed) warning.append(element('p','Files or timestamps changed · '+title+' · '+id));
        for (const {title,id} of comparison.missing) warning.append(element('p','Disabled package · '+title+' · '+id));
        if (comparison.inactive.length) warning.append(element('p','Previously enabled plugins now disabled · '+comparison.inactive.join(', ')));
        const confirm=element('label'),check=element('input');
        check.type='checkbox';
        check.id='mod-confirm-change';
        check.onchange=updateLaunch;
        confirm.append(check,'I have reviewed the changes and agree to use a separate set of saves.');
        warning.append(confirm);
        result.append(warning);
        message('The profile has changed. Select the original folders again or confirm the changes to launch.',true);
      } else {
        message((comparison?'The profile fingerprint matches the original. ':'Profile verified. ')+'Check file conflicts inside BSA archives and script compatibility in the game.');
      }
      updateLaunch();
      if (listText!==undefined) message('Profile verified. Apply the plugin list or cancel the import before launching.',true);
      else if (orderAdjusted) message('The plugin order changed. Review the final load order.',true);
    } catch (e) {
      if (controller.signal.aborted) message('Verification canceled.');
      else message('Verification failed · '+explainModError(e,session.packages),true);
    } finally {
      controls.disabled=false;
      cancel.hidden=true;
      controller=undefined;
    }
  };
  start.onclick=async()=>{
    controls.disabled=true;
    message('Launching game…');
    try {await onLaunch(session.launch({acceptChanged:get('confirm-change')?.checked,
      acceptOrder:get('confirm-order')?.checked}));}
    catch (e) {
      controls.disabled=false;
      message('Launch failed · '+e.message,true);
    }
  };
  render();
  return ()=>{disposed=true;controller?.abort();session.reset();root.replaceChildren();};
}
