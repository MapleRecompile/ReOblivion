import {relative} from './readonly.mjs';
import {GAME_DIR} from '../host/process.mjs';

const player='C:\\Documents and Settings\\Player';
export const documents=player+'\\My Documents';
export const localData=player+'\\Local Settings\\Application Data';
const folders=new Map([[5,documents],[0x1c,localData],[0x1a,player+'\\Application Data']]);
const entries=new Map([['WritePrivateProfileStringA',4],['GetPrivateProfileIntA',4],['GetPrivateProfileStringA',6],['CreateDirectoryA',2],['GetFileAttributesA',1],['CopyFileA',3]]);
const key=path=>path.replaceAll('/','\\').toLowerCase();
const root=key(GAME_DIR);
export const userIni=documents+'\\My Games\\Oblivion\\Oblivion.ini';
export const saveDir=documents+'\\My Games\\Oblivion\\Saves';
// Only a direct child of the virtual player's Saves folder can be a save.
// Validate the original leaf before any folding or extension matching.
export function saveLeaf(path) {
  const prefix=key(saveDir)+'\\';
  if (typeof path!=='string' || !/^[ -~]{1,259}$/.test(path) || !key(path).startsWith(prefix)) return;
  const leaf=path.slice(prefix.length);
  if (!/^[^\\/]+\.(?:ess|bak)$/i.test(leaf)) return;
  try { return relative(leaf); } catch { return; }
}
const ini=root+'\\oblivion.ini';
const objectFade='lod\0flodfadeoutmultobjects';
const reducedKeys=new Set(['display\0bdotallgrasseffect','water\0busewaterreflections',objectFade]);
const distanceKeys=new Set([...reducedKeys,'lod\0bdisplaylodbuildings','lod\0bdisplaylodtrees']);
const allowedDirs=new Set([localData+'\\Oblivion',documents+'\\My Games',
  documents+'\\My Games\\Oblivion',saveDir].map(key));

function absolute(name) {
  const path=key(name);
  if (/^[a-z]:\\/.test(path)) {
    relative(path.slice(3));
    return path;
  }
  const tail=path.startsWith('.\\')?path.slice(2):path;
  return root+'\\'+key(relative(tail));
}

export function profileServices(guest,{gameIni,mount,saves,existingIni,saveIni,archiveInvalidation,bindMenuSettings,defaultDisplay=false,
    reducedGraphics=false,shortDistance=false,reducedLighting=false,backgroundPathing=false}={}) {
  const userKey=key(userIni);
  const userDir=userKey.slice(0,userKey.lastIndexOf('\\'));
  const template='Oblivion_default.ini';
  let user=existingIni?.slice(),ready,data;
  if (user!==undefined && (!(user instanceof Uint8Array) || user.length>1048576))
    throw Error('invalid existing INI');
  // The original template and legacy player profiles lack both shadow
  // controls. Once added, even an explicit Off survives subsequent launches.
  function displayDefaults(bytes,fresh) {
    if (bytes.some(c=>!c || c>127)) throw Error('unsupported personal INI encoding');
    const contents=new TextDecoder().decode(bytes);
    if (!fresh) {
      const settings=parse(contents);
      if (settings.has('display\0bshadowsongrass') || settings.has('display\0ishadowfilter')) return bytes;
    }
    const lines=contents.split(/(?<=\n)/);
    if (fresh) {
      edit(lines,'Display','iSize W','1024');
      edit(lines,'Display','iSize H','768');
    }
    edit(lines,'Display','bDrawShadows','1');
    edit(lines,'Display','bShadowsOnGrass','1');
    edit(lines,'Display','iShadowFilter','2');
    // TES4's HDR path excludes both Bloom and multisampling.
    edit(lines,'BlurShaderHDR','bDoHighDynamicRange','1');
    edit(lines,'BlurShader','bUseBlurShader','0');
    edit(lines,'Display','iMultiSample','0');
    const result=new TextEncoder().encode(lines.join(''));
    if (result.length>1048576) throw Error('profile too large');
    return result;
  }
  if (defaultDisplay && user) user=displayDefaults(user,false);
  async function load() {
    const h=mount.open(template);
    try {
      const n=mount.info(h).bytes;
      if (!n || n>1048576) throw RangeError('invalid template length');
      const bytes=await mount.readAt(h,0,n);
      if (bytes.length!==n) throw Error('incomplete INI');
      data=defaultDisplay?displayDefaults(bytes,true):Uint8Array.from(bytes);
    } finally {
      mount.close(h);
    }
  }
  const dirs=new Set([...folders.values()].map(key));
  if (gameIni!==undefined && (typeof gameIni!=='string' || gameIni.length>1048576 ||
      /[^\x01-\x7f]/.test(gameIni))) throw Error('invalid game INI');
  function parse(contents) {
    const keys=new Map();
    let section='';
    for (const line of contents.split(/\r?\n/)) {
      const trim=line.trim();
      if (!trim || trim.startsWith(';')) continue;
      if (trim.startsWith('[') && trim.endsWith(']')) {
        section=trim.slice(1,-1).trim().toLowerCase();
        continue;
      }
      const i=trim.indexOf('=');
      if (i<1) continue;
      const id=section+'\0'+trim.slice(0,i).trim().toLowerCase();
      if (!keys.has(id)) keys.set(id,trim.slice(i+1).trim());
    }
    return keys;
  }
  const keys=parse(gameIni??'');
  // Keep temporary settings out of the personal bytes used for snapshots
  // and durable writes. A game edit takes precedence for this session.
  const pathing='pathfinding\0bbackgroundpathing';
  const session=reducedGraphics===true || reducedLighting===true || backgroundPathing===true?new Map():null;
  const short=reducedGraphics===true && shortDistance===true;
  const temporaryKeys=new Set(reducedGraphics===true?(short?distanceKeys:reducedKeys):[]);
  if (reducedLighting===true) {
    temporaryKeys.add('display\0bdocanopyshadowpass');
    temporaryKeys.add('display\0bdospecularpass');
    temporaryKeys.add('water\0busewaterdepth');
  }
  if (backgroundPathing===true) temporaryKeys.add(pathing);
  const fadeLimit=short?1:3;
  let sessionDelta=0;
  let personal;
  function lookup(path,section,item) {
    const id=section.toLowerCase()+'\0'+item.toLowerCase();
    if (path===ini) return keys.get(id);
    if (!user) return undefined;
    if (!personal) {
      if (user.some(c=>c===0 || c>127)) throw Error('unsupported personal INI encoding');
      personal=parse(new TextDecoder().decode(user));
    }
    if (session && temporaryKeys.has(id) && personal.has(id)) {
      if (session.has(id)) return session.get(id).value;
      if (id===pathing) return '1';
      if (id!==objectFade) return '0';
      const raw=personal.get(id);
      const n=Number(raw.length>=2 && ['"',"'"].includes(raw[0]) && raw.at(-1)===raw[0]
        ?raw.slice(1,-1):raw);
      if (Number.isFinite(n) && n>fadeLimit) return fadeLimit.toFixed(4);
    }
    return personal.get(id);
  }
  let saving;
  function commit(bytes,thread,frame) {
    if (saveIni) {
      if (!saving) {
        const op=saving={bytes,thread,sp:frame?.start};
        op.ready=Promise.resolve().then(()=>saveIni(bytes.slice())).then(
          ()=>{op.done=true;},
          e=>{op.done=true;op.error=e?.name==='QuotaExceededError'?112:5;});
      }
      if (saving.thread!==thread || saving.sp!==frame?.start) return {eax:0,error:32};
      if (!saving.done) return {pending:'io',ready:saving.ready};
      const op=saving;
      saving=undefined;
      if (op.error) return {eax:0,error:op.error};
      if (bytes.length!==op.bytes.length || !bytes.every((b,i)=>b===op.bytes[i]))
        throw Error('changed INI request during commit');
      bytes=op.bytes;
    }
    user=bytes;
    personal=undefined;
    return {eax:1};
  }
  // Update the same first key as lookup(), preserving other lines. Some
  // guest keys (fDifficulty, Attack, Ready Weapon) are missing on first run.
  function edit(lines,section,item,value) {
    let match=false,insert=-1;
    for (let i=0;i<lines.length;i++) {
      const line=lines[i],trim=line.trim();
      if (trim.startsWith('[') && trim.endsWith(']')) {
        match=trim.slice(1,-1).trim().toLowerCase()===section.toLowerCase();
        if (match && insert<0) insert=i;
        continue;
      }
      const pos=line.indexOf('=');
      if (!match || pos<1 || line.slice(0,pos).trim().toLowerCase()!==item.toLowerCase()) continue;
      const ending=line.endsWith('\r\n')?'\r\n':line.endsWith('\n')?'\n':'';
      lines[i]=line.slice(0,pos+1)+value+ending;
      return lines[i].length-line.length;
    }
    if (insert<0) return;
    const ending=lines[insert].endsWith('\n') && !lines[insert].endsWith('\r\n')?'\n':'\r\n';
    if (!lines[insert].endsWith('\n')) lines[insert]+=ending;
    const line=item+'='+value+ending;
    lines.splice(insert+1,0,line);
    return line.length;
  }
  const split=()=>new TextDecoder().decode(user).split(/(?<=\n)/);
  function writeSetting(section,item,value,thread,frame) {
    if (!user || user.some(c=>!c || c>127) || /[\r\n]/.test(value) ||
        !/^[a-z0-9_ ]+$/i.test(section) || !/^[a-z0-9_ ]+$/i.test(item))
      return {pending:'unsupported profile write'};
    const lines=split(),id=section.toLowerCase()+'\0'+item.toLowerCase();
    const delta=edit(lines,section,item,value);
    if (delta===undefined) return {pending:'missing profile setting'};
    if (temporaryKeys.has(id)) {
      lookup(userKey,section,item);
      if (!personal.has(id)) return {pending:'missing profile setting'};
      const size=sessionDelta-(session.get(id)?.delta??0)+delta;
      if (user.length+size>1048576) return {eax:0,error:112};
      if (saving) return {eax:0,error:32};
      session.set(id,{value:value.trim(),delta});
      sessionDelta=size;
      return {eax:1};
    }
    const bytes=new TextEncoder().encode(lines.join(''));
    if (bytes.length>1048576 || bytes.length+sessionDelta>1048576) return {eax:0,error:112};
    return commit(bytes,thread,frame);
  }
  // Called between frames with the guest paused. Commit the changed menu
  // fields together (including both dimensions of a new display mode).
  async function saveOptions(changes) {
    if (!user || saving) throw Error('profile unavailable');
    const lines=split(),local=new Map();
    let size=sessionDelta;
    for (const [section,item,value] of changes) {
      const id=section.toLowerCase()+'\0'+item.toLowerCase();
      if (!/^[a-z0-9_ ]+$/i.test(section) || !/^[a-z0-9_ ]+$/i.test(item) ||
          !/^-?\d+(?:\.\d+)?$/.test(value)) throw Error('invalid menu setting');
      const temporary=temporaryKeys.has(id);
      const delta=edit(temporary?lines.slice():lines,section,item,value);
      if (delta===undefined) throw Error('missing menu section');
      if (temporary) {
        size+=delta-(session.get(id)?.delta??0);
        local.set(id,{value,delta});
      }
    }
    const bytes=new TextEncoder().encode(lines.join(''));
    if (bytes.length>1048576 || bytes.length+size>1048576) throw Error('profile too large');
    if (user.length!==bytes.length || !user.every((b,i)=>b===bytes[i])) {
      await saveIni?.(bytes.slice());
      user=bytes;
      personal=undefined;
    }
    for (const [id,change] of local) session.set(id,change);
    sessionDelta=size;
  }
  function text(ptr,empty=false) {
    if (ptr<65536 || ptr>=guest.length) throw RangeError('invalid profile string');
    const data=guest.subarray(ptr,ptr+260);
    const end=data.indexOf(0);
    if (end<(empty?0:1) || data.subarray(0,end).some(c=>c>127)) throw RangeError('unsupported profile string');
    return String.fromCharCode(...data.subarray(0,end));
  }
  const shell={
    dll:'shell32.dll',words:name=>name==='SHGetFolderPathA'?5:undefined,
    call(name,[window,id,token,flags,out],thread,frame) {
      const dir=folders.get(id);
      if (!dir || window || token || flags) return {pending:'unverified user folder'};
      if (out<65536 || out+260>guest.length || (frame && out<frame.end && out+260>frame.start))
        throw RangeError('invalid folder path output');
      guest.set(new TextEncoder().encode(dir+'\0'),out);
      return {eax:0};
    }
  };
  const kernel={
    words:name=>entries.get(name),
    call(name,[a,b,c,d,e,f],thread,frame) {
      if (name==='WritePrivateProfileStringA') {
        try {
          if (absolute(text(d))!==userKey) return {pending:'outside personal INI'};
          return writeSetting(text(a),text(b),text(c,true),thread,frame);
        } catch { return {pending:'invalid profile write'}; }
      }
      let path,target,directory=false;
      try {
        let source=text(name==='GetPrivateProfileIntA'?d:name==='GetPrivateProfileStringA'?f:a);
        if (name==='CreateDirectoryA') source=source.replace(/[\\/]$/,'');
        if (name==='GetFileAttributesA' && /[\\/]$/.test(source)) {
          directory=true;
          source=source.slice(0,-1);
        }
        path=absolute(source);
        if (name==='CopyFileA') target=absolute(text(b));
      } catch { return {pending:'unverified profile path'}; }
      if (name==='CopyFileA') {
        if (path!==absolute(template) || target!==userKey) return {pending:'outside INI copy'};
        if (!dirs.has(userDir)) return {eax:0,error:3};
        if (user && c) return {eax:0,error:80};
        if (!mount) return {pending:'missing template mount'};
        if (!data) {
          ready??=load().catch(error=>{ready=undefined; throw error;});
          return {pending:'io',ready};
        }
        const result=commit(data.slice(),thread,frame);
        if (result.eax) {
          session?.clear();
          sessionDelta=0;
        }
        return result;
      }
      if (name==='GetFileAttributesA') {
        if (dirs.has(path)) return {eax:16};
        // A relative FX search probes the installation tree separately
        // from Data/Sound. Resolve the exact directory, never an alias.
        const fx=['fx','sound\\fx'].some(name=>
          path===root+'\\'+name || path.startsWith(root+'\\'+name+'\\'));
        // The exterior loader probes Textures\ before Data\Textures\.
        // Resolve metadata only, preserving the game's own fallback order.
        const textureDir=path===root+'\\textures' || path.startsWith(root+'\\textures\\');
        const lodRoot=root+'\\distantlod';
        if (directory && mount && (fx || textureDir || path===lodRoot || path.startsWith(root+'\\data\\'))) {
          const rel=path.slice(root.length+1);
          return mount.has(rel) && mount.stat(rel).directory?{eax:16}:{eax:0xffffffff,error:3};
        }
        if (directory) return {pending:'unmounted directory attributes'};
        // Never resolve player files from game assets or mods.
        if (saveLeaf(path)) return saves?.stat(path)?{eax:32}:
          {eax:0xffffffff,error:dirs.has(key(saveDir))?2:3};
        if (path===absolute('ArchiveInvalidation.txt'))
          return archiveInvalidation instanceof Uint8Array?{eax:32}:{eax:0xffffffff,error:2};
        if (mount && path.startsWith(root+'\\') &&
            /^[^\\]+\.bsa$/.test(path.slice(root.length+1)))
          return {eax:0xffffffff,error:2};
        // The game probes the install directory before Data. Loose mods only
        // live in Data and must not satisfy an install-root mesh lookup.
        // Some meshes reference a bare texture filename. Probe only
        // the install root here, leaving Data and archive lookup to the game.
        if (mount && path.startsWith(root+'\\') && /^[^\\]+\.dds$/.test(path.slice(root.length+1))) {
          const leaf=path.slice(root.length+1);
          if (!mount.has(leaf)) return {eax:0xffffffff,error:2};
          return {eax:mount.stat(leaf).directory?16:32};
        }
        const texture=path.endsWith('.dds') &&
          ['characters','facegen','textures'].some(dir=>path.startsWith(root+'\\'+dir+'\\'));
        const distant=path.startsWith(lodRoot+'\\') &&
          /^[^\\]+\.lod$/.test(path.slice(lodRoot.length+1));
        if (mount && (texture || distant || (path.startsWith(root+'\\meshes\\') && /\.(?:nif|tri|egm|egt)$/.test(path)) ||
            (fx && path.endsWith('.wav')))) {
          const rel=path.slice(root.length+1);
          if (mount.has(rel)) return {eax:mount.stat(rel).directory?16:32};
          const dir=rel.slice(0,rel.lastIndexOf('\\'));
          return {eax:0xffffffff,error:mount.has(dir) && mount.stat(dir).directory?2:3};
        }
        if (mount && path.startsWith(root+'\\data\\')) {
          const rel=path.slice(root.length+1);
          if (!mount.has(rel)) return {eax:0xffffffff,error:2};
          return {eax:mount.stat(rel).directory?16:32};
        }
        if ((path===ini && gameIni!==undefined) || (path===userKey && user)) return {eax:32};
        if (path===ini || path===key(userIni)) return {eax:0xffffffff,error:2};
        return {pending:'unmounted profile attributes'};
      }
      if (name==='CreateDirectoryA') {
        if (b || !allowedDirs.has(path)) return {pending:'outside profile directories'};
        if (dirs.has(path)) return {eax:0,error:183};
        if (!dirs.has(path.slice(0,path.lastIndexOf('\\')))) return {eax:0,error:3};
        dirs.add(path);
        return {eax:1};
      }
      // The verified installation contains no optional BlendSettings.ini.
      if (path===absolute('BlendSettings.ini') && name==='GetPrivateProfileIntA' && a && b)
        return {eax:c};
      if (path!==ini && path!==userKey) return {pending:'unmounted INI'};
      if (!a || !b) return {pending:'INI enumeration'};
      const value=lookup(path,text(a),text(b));
      if (name==='GetPrivateProfileStringA') {
        if (!e) return {eax:0};
        let result=value??(c?text(c,true).replace(/ +$/,''):'');
        if (value!==undefined && result.length>=2 && ['"',"'"].includes(result[0]) &&
            result.at(-1)===result[0]) result=result.slice(1,-1);
        const n=Math.min(e-1,result.length);
        if (d<65536 || d+n>=guest.length || (frame && d<frame.end && d+n+1>frame.start))
          throw RangeError('invalid profile string output');
        guest.set(new TextEncoder().encode(result.slice(0,n)+'\0'),d);
        return {eax:n};
      }
      if (value===undefined) return {eax:c};
      if (!/^[+-]?\d{1,10}$/.test(value)) return {pending:'unverified INI integer'};
      return {eax:Number(value)>>>0};
    }
  };
  bindMenuSettings?.(saveOptions);
  return Object.assign([kernel,shell],{snapshot:()=>user?.slice(),saveOptions});
}
