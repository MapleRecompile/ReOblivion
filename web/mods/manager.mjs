import {explainModError,modSession} from './launch.mjs';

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
    '<label class="mod-pick">＋ 添加目录<input id="mod-directory" type="file" webkitdirectory multiple></label></div>'+
    '<div class="mod-columns"><div><h3>资源包 <small>低 → 高</small></h3>'+
    '<p>勾选启用，同一路径由下方的包覆盖。</p><div id="mod-packages"></div></div>'+
    '<div><h3>插件 <small>早 → 晚</small></h3><p>选择启用的插件，主文件和依赖优先。</p>'+
    '<div id="mod-plugins"></div></div></div>'+
    '<label class="mod-identity">存档配置 <input id="mod-profile" maxlength="48" autocomplete="off" spellcheck="false">'+
    '<small id="mod-context"></small></label>'+
    '<div id="mod-result"></div><div class="mod-buttons"><button type="button" id="mod-reset">清空选择</button>'+
    '<button type="button" id="mod-preview">预检配置</button>'+
    '<button type="button" id="mod-launch" disabled>启动游戏</button></div></fieldset>'+
    '<div class="mod-feedback"><span id="mod-status" role="status" aria-live="polite"></span>'+
    '<button type="button" id="mod-cancel" hidden>取消预检</button></div>';
  const get=id=>root.querySelector('#mod-'+id);
  const controls=root.querySelector('fieldset'),input=get('directory'),profile=get('profile');
  const status=get('status'),result=get('result'),start=get('launch'),cancel=get('cancel');
  let controller;

  function message(text,error=false) {
    status.textContent=text;
    status.classList.toggle('mod-warning',error);
  }
  function invalidate() {
    result.replaceChildren();
    start.disabled=true;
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
  function render() {
    invalidate();
    const packages=session.packages,plugins=session.plugins;
    const entries=get('packages'),list=get('plugins');
    entries.replaceChildren();
    list.replaceChildren();
    if (!packages.length) entries.append(element('p','尚未添加目录，可直接预检原版。','mod-empty'));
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
    profile.disabled=!packages.some(p=>p.enabled);
    profile.value=profile.disabled?'vanilla':session.id;
    get('context').textContent=profile.disabled?'原版独立存档':'使用小写字母、数字、短横线或下划线。配置变化时分开保存。';
  }

  input.onchange=()=>{
    try { if (input.files.length) {session.add(input.files);render();} }
    catch (e) {message('导入失败 · '+e.message,true);}
    finally {input.value='';}
  };
  profile.oninput=()=>{session.id=profile.value;invalidate();};
  get('reset').onclick=()=>{session.reset();render();};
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
      const {lock}=await session.preview({signal:controller.signal});
      const {ordered,conflicts,fingerprint,config}=lock;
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
      message('预检通过。BSA 内部覆盖及脚本兼容性仍需在游戏中验证。');
      start.disabled=false;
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
    try {await onLaunch(session.launch());}
    catch (e) {
      controls.disabled=false;
      message('启动失败 · '+e.message,true);
    }
  };
  render();
  return ()=>{controller?.abort();session.reset();root.replaceChildren();};
}
