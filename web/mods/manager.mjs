import {attachBackups} from './backups.mjs';
import {explainModError,modSession} from './launch.mjs';
import {listLimit} from './plugin_list.mjs';
import {configLimit} from './config.mjs';
import {readSavePlugins,compareSavePlugins} from './save.mjs';

const size=n=>n<1024?n+' B':n<1048576?Math.ceil(n/1024)+' KiB':(n/1048576).toFixed(1)+' MiB';
const reasons=new Map([
  ['native code or installer unsupported','不支持原生代码或安装器'],
  ['invalid directory entry','无效的目录项'],
  ['inconsistent directory selection','请选择同一个目录'],
  ['unsafe path','路径不安全'],
  ['mixed Data and package roots','包根和 Data 中均有文件'],
  ['protected base content','不能覆盖原版主文件或基础归档'],
  ['unsupported XP file size','文件超过 4 GiB 限制'],
  ['unsupported XP path','游戏路径过长或含非 ASCII 字符'],
  ['unsupported game data','不支持此类文件或路径'],
  ['duplicate path','路径重复'],
  ['no supported files','没有可用的游戏文件']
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
  root.innerHTML='<fieldset><div class="mod-title"><div><h2>启动配置</h2>'+
    '<p>选择已解压的 Mod 目录。文件保留在本机，原版内容不变。</p></div>'+
    '<div class="mod-tools"><label class="mod-pick" title="从本机读取 JSON，替换当前选择">导入配置'+
    '<input id="mod-import" type="file" accept=".json,application/json"></label>'+
    '<label class="mod-pick">＋ 添加目录<input id="mod-directory" type="file" webkitdirectory multiple></label></div></div>'+
    '<div id="mod-restore"></div>'+
    '<fieldset class="mod-columns"><div><h3>资源包 <small>低 → 高</small></h3>'+
    '<p>勾选启用，同一路径由下方的包覆盖。</p><div id="mod-packages"></div></div>'+
    '<div><h3>插件 <small>早 → 晚</small></h3><p>选择启用的插件，主文件和依赖优先。</p>'+
    '<div id="mod-plugins"></div></div></fieldset>'+
    '<div class="mod-tools"><label class="mod-pick">导入 Plugins.txt'+
    '<input id="mod-list-file" type="file" accept=".txt,text/plain"></label>'+
    '<button type="button" id="mod-list-export" disabled>导出生效清单</button>'+
    '<small>仅调整可见插件，不改变资源包顺序。</small></div>'+
    '<div id="mod-list-report" aria-live="polite"></div>'+
    '<label class="mod-identity">存档配置 <input id="mod-profile" maxlength="48" autocomplete="off" spellcheck="false">'+
    '<small id="mod-context"></small></label>'+
    '<div class="mod-tools mod-save"><label class="mod-pick">检查存档依赖'+
    '<input id="mod-save-file" type="file" accept=".ess,.bak"></label>'+
    '<small>只读本机 .ess 或 .bak 的插件列表，不导入存档。</small></div>'+
    '<div id="mod-save-report" aria-live="polite"></div>'+
    '<div id="mod-result"></div><div class="mod-buttons"><button type="button" id="mod-reset">清空选择</button>'+
    '<button type="button" id="mod-export" title="保存已启用的包、插件顺序和指纹，不含游戏文件" disabled>导出配置</button>'+
    '<button type="button" id="mod-preview">预检配置</button>'+
    '<button type="button" id="mod-launch" disabled>启动游戏</button></div></fieldset>'+
    '<div class="mod-feedback"><span id="mod-status" role="status" aria-live="polite"></span>'+
    '<button type="button" id="mod-cancel" hidden>取消预检</button></div>';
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
    message('预检通过后即可启动。');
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
    box.append(button('↑','上移 '+title,shift(-1),!i),button('↓','下移 '+title,shift(1),i===count-1));
  }
  function renderList() {
    listFile.disabled=session.pending;
    listReport.replaceChildren();
    updateLaunch();
    if (listText===undefined) return;
    const plan=session.inspectPluginList(listText);
    listReport.append(element('h3','待应用 · Plugins.txt'),
      element('p',plan.names.join(' → ')),
      element('small','按文件名匹配，清单无法核对版本或还原存档指纹。'));
    if (plan.addedBase) listReport.append(element('p','已在首位补入必需的 Oblivion.esm。'));
    for (const [label,items] of [['清单重名',plan.duplicates],['缺少插件',plan.missing],
        ['资源包未启用',plan.inactive],['将启用',plan.enable],['将停用',plan.disable],
        ['多个包同名',plan.overrides]])
      if (items.length) listReport.append(element('p',label+' · '+items.join('、'),'mod-warning'));
    const actions=element('div',undefined,'mod-tools');
    if (!plan.blocked) {
      let confirm;
      const apply=button('应用清单','按清单勾选并排序，停用未列出的插件',()=>{
        try {
          plan.apply({acceptOverrides:confirm?.checked});
          listText=undefined;
          render();
          message('已应用清单，请重新预检并核对生效顺序。');
        } catch (e) {message(e.message,true);}
      },!!plan.overrides.length);
      apply.id='mod-list-apply';
      if (plan.overrides.length) {
        const label=element('label');
        confirm=element('input');
        confirm.type='checkbox';
        confirm.id='mod-list-confirm';
        confirm.onchange=()=>{apply.disabled=!confirm.checked;};
        label.append(confirm,'我已核对同名插件的生效版本。');
        actions.append(label);
      }
      actions.append(apply);
    }
    const dismiss=button('取消导入','放弃待应用清单',()=>{listText=undefined;renderList();});
    dismiss.id='mod-list-dismiss';
    actions.append(dismiss);
    listReport.append(actions);
  }
  listFile.onchange=async()=>{
    const [file]=listFile.files;
    if (!file) return;
    controls.disabled=true;
    try {
      if (file.size>listLimit) throw Error('插件清单超过 128 KiB');
      const text=new TextDecoder('utf-8',{fatal:true}).decode(await file.arrayBuffer());
      if (disposed) return;
      listText=text;
      renderList();
    } catch (e) {
      if (!disposed) {
        listText=undefined;
        renderList();
        listReport.append(element('p','清单未应用 · '+e.message,'mod-warning'));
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
    list.append(element('summary','存档中的 '+saveNames.length+' 个插件 · 展开查看顺序'),
      element('p',saveNames.join(' → ')));
    saveReport.append(list);
    const scope=resolved?'预检生效顺序':'当前勾选顺序';
    saveReport.append(element('p',scope+(diff.matches?'与存档同名同序。':'与存档不同。')+
      '无法从存档确认插件版本、内容和脚本兼容性。',diff.matches?'':'mod-warning'));
    const packages=session.packages;
    let available=true;
    for (const name of diff.missing) {
      const key=name.toLowerCase();
      let note='插件已停用';
      if (!plugins.some(p=>p.key===key)) {
        available=false;
        const candidates=packages.filter(p=>p.report.ready &&
          p.report.plugins.some(n=>n.toLowerCase()===key));
        note=candidates.length?'请启用资源包 · '+candidates.map(p=>p.title).join('、'):'请添加包含此插件的目录';
      }
      saveReport.append(element('p',name+' · '+note,'mod-warning'));
    }
    if (diff.extra.length) saveReport.append(element('p','额外启用 · '+diff.extra.join('、')));
    if (diff.reordered) saveReport.append(element('p','共有插件的相对顺序不同。'));
    const actions=element('div',undefined,'mod-tools');
    if (resolved && !diff.matches && compareSavePlugins(saveNames,requested).matches)
      saveReport.append(element('p','依赖规则调整了生效顺序，请核对主文件及插件版本。','mod-warning'));
    else if (!diff.matches && available && !session.pending) {
      const apply=button('按存档勾选并排序','按存档勾选并排序，停用额外插件',()=>{
        session.selectSavePlugins(saveNames);
        render();
        message('已调整插件。请重新预检，依赖规则可能改变最终顺序。');
      });
      apply.id='mod-save-apply';
      actions.append(apply,element('small','会停用额外插件，保留资源包顺序。'));
    }
    actions.append(button('清除对照','清除存档对照',()=>{saveNames=undefined;renderSave();}));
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
        saveReport.replaceChildren(element('p','检查失败 · '+e.message,'mod-warning'));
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
    restore.append(element('h3','已导入 '+saved.id+' · '+saved.fingerprint.slice(0,12)));
    if (!restoring) return;
    const selected=new Map(packages.map(p=>[p.id,p]));
    restore.append(element('p','逐项选择本机目录，可按任意顺序。预检会重新核对文件，配置中未启用的插件默认关闭。'));
    for (const {id,title,digest} of saved.packages) {
      const pkg=selected.get(id),box=element('div',undefined,'mod-slot');
      box.dataset.restore=id;
      const caption=element('span',title+' · '+id);
      const detail=pkg?(pkg.report.ready?'已选择 '+pkg.title:'已阻止，请检查文件并重选'):'待选择';
      caption.append(element('small',detail+' · '+digest.slice(0,12)));
      const pick=element('label',pkg?'重选目录':'选择目录','mod-pick');
      const picker=element('input');
      picker.type='file';
      picker.multiple=true;
      picker.setAttribute('webkitdirectory','');
      picker.setAttribute('aria-label','为 '+title+' '+id+' 选择目录');
      picker.onchange=()=>{
        if (!picker.files.length) return;
        try {session.restorePackage(id,picker.files);render();}
        catch (e) {message('选择失败 · '+e.message,true);}
        finally {picker.value='';}
      };
      pick.append(picker);
      box.append(caption,pick);
      restore.append(box);
    }
    if (pending) message('请在上方选齐目录后预检。清空选择可退出恢复。');
  }
  function render() {
    invalidate();
    const packages=session.packages,plugins=session.plugins;
    const entries=get('packages'),list=get('plugins');
    entries.replaceChildren();
    list.replaceChildren();
    renderRestore(packages);
    if (!packages.length) entries.append(element('p',session.pending?'等待选择配置中的目录。':'尚未添加目录，可直接预检原版。','mod-empty'));
    packages.forEach(({id,title,report,enabled},i)=>{
      const note=report.ready?report.files.length+' 个文件 · '+size(report.bytes)+' · '+report.plugins.length+' 个插件':
        '已停用 · '+report.issues.length+' 个问题';
      const box=row(title,note,enabled,on=>session.setPackage(id,on),!report.ready);
      box.dataset.package=id;
      arrows(box,title,i,packages.length,d=>session.movePackage(id,d));
      box.append(button('×','移除 '+title,()=>{session.remove(id);render();}));
      entries.append(box);
      if (report.ready) {
        const details=element('details');
        details.append(element('summary','查看文件与插件'));
        details.ontoggle=()=>{
          if (!details.open || details.childElementCount>1) return;
          if (report.plugins.length) details.append(element('p','插件 · '+report.plugins.join('、')));
          for (const ignored of report.ignored) details.append(element('p','忽略 · '+ignored));
          let next=0;
          function more() {
            for (const file of report.files.slice(next,next+100))
              details.append(element('p',file.path+' · '+size(file.bytes)));
            next+=100;
            if (next<report.files.length) {
              const load=button('显示更多','显示下 100 个文件',()=>{load.remove();more();});
              details.append(load);
            }
          }
          more();
        };
        entries.append(details);
      } else {
        const issues=element('details',undefined,'mod-warning');
        issues.append(element('summary','查看阻止启用的文件'));
        for (const {path,reason} of report.issues.slice(0,30))
          issues.append(element('p',path+' · '+(reasons.get(reason)??reason)));
        if (report.issues.length>30) issues.append(element('p','仅显示前 30 项。'));
        entries.append(issues);
      }
    });
    const original=row('Oblivion.esm','原版主文件',true,null,true);
    original.dataset.plugin='oblivion.esm';
    list.append(original);
    const names=new Map([['base','原版'],...packages.map(p=>[p.id,p.title])]);
    plugins.forEach(({key,name,provider,enabled},i)=>{
      const box=row(name,names.get(provider),enabled,on=>session.setPlugin(key,on));
      box.dataset.plugin=key;
      arrows(box,name,i,plugins.length,d=>session.movePlugin(key,d));
      list.append(box);
    });
    profile.disabled=session.pending || !packages.some(p=>p.enabled);
    profile.value=session.pending || !profile.disabled?session.id:'vanilla';
    get('context').textContent=session.pending?'正在恢复配置':profile.disabled?'原版独立存档':
      '使用小写字母、数字、短横线或下划线。配置变化时分开保存。';
  }

  load.onchange=async()=>{
    const [file]=load.files;
    if (!file) return;
    controls.disabled=true;
    try {
      if (file.size>configLimit) throw Error('配置文件超过 1 MiB');
      const text=await file.text();
      if (disposed) return;
      session.importConfig(text);
      listText=undefined;
      render();
    } catch (e) {message('导入失败 · '+e.message,true);}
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
    } catch(e) {message('导出失败 · '+e.message,true);return false;}
  }
  save.onclick=()=>download('reoblivion-'+profile.value+'-'+result.dataset.fingerprint.slice(0,12)+'.json',
    'application/json',()=>session.exportConfig());
  listExport.onclick=()=>download('Plugins.txt','text/plain',()=>session.exportPluginList());
  input.onchange=()=>{
    try { if (input.files.length) {session.add(input.files);render();} }
    catch (e) {message('导入失败 · '+e.message,true);}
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
      return message('请使用 1 至 48 个字符，以小写字母或数字开头。vanilla 为原版保留。',true);
    controller=new AbortController();
    controls.disabled=true;
    cancel.hidden=false;
    message('正在分块校验文件并检查插件依赖…');
    try {
      const preview=await session.preview({signal:controller.signal});
      const {lock,comparison,orderAdjusted}=preview;
      const {ordered,conflicts,fingerprint,config}=lock;
      resolved=ordered.map(p=>p.name);
      renderSave();
      result.append(element('h3','生效顺序'),element('p',ordered.map(p=>p.name).join(' → ')));
      const details=element('details');
      details.append(element('summary','查看 '+ordered.length+' 个插件的依赖与来源'));
      for (const p of ordered)
        details.append(element('p',p.name+' · '+p.provider+' · '+(p.masters.length?'依赖 '+p.masters.join('、'):'无依赖')));
      result.append(details);
      if (conflicts.length) {
        const conflictsList=element('details');
        conflictsList.append(element('summary',conflicts.length+' 处同名文件 · 展开查看最终提供者'));
        for (const c of conflicts.slice(0,100))
          conflictsList.append(element('p',c.path+' · '+c.providers.join(' → ')));
        if (conflicts.length>100) conflictsList.append(element('p','仅显示前 100 项。'));
        result.append(conflictsList);
      }
      result.append(element('small','存档空间 '+config.saveNamespace+' · '+fingerprint.slice(0,12)));
      result.dataset.fingerprint=fingerprint;
      attachBackups(result,preview,{controls,element,button,download,size});
      save.disabled=listExport.disabled=false;
      if (orderAdjusted) {
        const label=element('label',undefined,'mod-warning'),check=element('input');
        check.type='checkbox';
        check.id='mod-confirm-order';
        check.onchange=updateLaunch;
        label.append(check,'主文件或依赖规则调整了清单顺序。我已核对上方生效顺序。');
        result.append(element('p','请求顺序 · '+config.pluginsEarlyToLate.join(' → ')),label);
      }
      if (comparison && !comparison.matches) {
        const warning=element('div',undefined,'mod-warning');
        warning.append(element('p','原配置指纹 '+comparison.previous.slice(0,12)+' 与本次不同，原存档将保留在原配置下。'));
        if (comparison.baseChanged) warning.append(element('p','原版资源清单已变化。'));
        for (const {title,id} of comparison.changed) warning.append(element('p','文件或时间变化 · '+title+' · '+id));
        for (const {title,id} of comparison.missing) warning.append(element('p','未启用资源包 · '+title+' · '+id));
        if (comparison.inactive.length) warning.append(element('p','未启用原插件 · '+comparison.inactive.join('、')));
        const confirm=element('label'),check=element('input');
        check.type='checkbox';
        check.id='mod-confirm-change';
        check.onchange=updateLaunch;
        confirm.append(check,'我已核对变化，同意使用独立存档。');
        warning.append(confirm);
        result.append(warning);
        message('配置已变化。可重新选择原目录，或确认后启动。',true);
      } else {
        message((comparison?'与原配置指纹一致。':'预检通过。')+'BSA 内部覆盖及脚本兼容性仍需在游戏中验证。');
      }
      updateLaunch();
      if (listText!==undefined) message('当前配置预检完成。请应用清单或取消导入后再启动。',true);
      else if (orderAdjusted) message('插件顺序有调整，请核对预检结果。',true);
    } catch (e) {
      if (controller.signal.aborted) message('已取消预检。');
      else message('预检失败 · '+explainModError(e,session.packages),true);
    } finally {
      controls.disabled=false;
      cancel.hidden=true;
      controller=undefined;
    }
  };
  start.onclick=async()=>{
    controls.disabled=true;
    message('正在启动游戏…');
    try {await onLaunch(session.launch({acceptChanged:get('confirm-change')?.checked,
      acceptOrder:get('confirm-order')?.checked}));}
    catch (e) {
      controls.disabled=false;
      message('启动失败 · '+e.message,true);
    }
  };
  render();
  return ()=>{disposed=true;controller?.abort();session.reset();root.replaceChildren();};
}
