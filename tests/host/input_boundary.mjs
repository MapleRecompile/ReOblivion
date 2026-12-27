import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';

export async function verifyInput(w,layout,imports,mount,
                                  {personal,master=true,throughAudio=false,graphicsProfile,target,verifyUpload,renderer=false,facegen=false,thread=false,runWorker=false,loadShaders=false,environment=false,effects=false,programs=false,targets=false,diagnoseIntro=false,loadingMenu=false,lighting=false,draws=false,layers=false,firstFrame=false,atmosphere=false,clouds=false,havok=false,world=false,plugin,motion=false,forms=false,meshFields,afterFrame,menuFrame}={}) {
  throughAudio ||= !!graphicsProfile;
  const check=(v,msg)=>{if (!v) throw Error(msg);};
  if (plugin && !master) throw Error('the plugin test requires a master');
  const pluginPlan=master?await previewPlugins(mount,plugin?[plugin.name,'Oblivion.esm']:['Oblivion.esm']):undefined;
  const services=graphicsProfile?[]:throughAudio?[{dll:'ole32.dll',words:n=>n==='CoInitialize'?1:undefined,
    call:()=>({pending:'listener checkpoint'})}]:[{dll:'dsound.dll',words:n=>n==='#11'?3:undefined,
    call:()=>({pending:'sound checkpoint'})}];
  if (thread && !runWorker) services.push({dll:'kernel32.dll',words:n=>n==='CreateThread'?6:undefined,
    call:()=>({pending:'first thread'})});
  const bink=diagnoseIntro?(await import('../../tools/bink_fixture.mjs')).unavailableBink(w,imports):null;
  if (bink) services.push(bink.provider);
  if (menuFrame) services.push(menuFrame.provider);
  if (menuFrame?.route) services.push(menuFrame.route.provider);
  const rt=createRuntime(menuFrame?.route?.driver??w,{layout,imports,services,graphicsProfile,profile:{mount,pluginPlan,existingIni:personal?.existingIni,saveIni:personal?.saveIni}});
  const get=p=>rt.view.getUint32(p,true);
  const types=[],results=[],audio=[];
  let stop,pointer,primary;
  for (let i=0;i<2048;i++) {
    stop=rt.run({limit:2048,observe(r) {
      if (r.symbol==='dinput8.dll!DirectInput8Create') {
        check(r.handled && r.eax===0,'DirectInput8Create failed');
        pointer=get(r.esp+16);
      }
      if (r.symbol==='ole32.dll!CoInitialize') primary=get(rt.registers[6]+4);
      if (!r.symbol?.startsWith('@com!')) return;
      if (graphicsProfile && r.symbol.startsWith('@com!IDirect3D9#')) return;
      if (r.symbol.startsWith('@com!IDirectSound')) {
        const expected=r.site===0x694ace?0x80070057:0;
        check(r.handled && r.eax===expected,'sound result '+r.symbol);
        if (expected) check(get(get(r.esp+8))===0,'invalid caps length not observed');
        audio.push(r.symbol.split('.')[1]);
        return;
      }
      if (r.callback) {
        check(r.next===0x403ad0 && r.depth===1 && get(r.args[0])===580,'invalid enumeration');
        types.push(get(r.args[0]+36));
      } else {
        check(r.handled && r.eax===0,'input call failed '+r.symbol+' '+r.eax);
        results.push(r.symbol.split('.')[1]);
      }
    }});
    if (stop.reason==='io') await stop.ready;
    else if (!['budget','call-budget'].includes(stop.reason)) break;
    if (globalThis.scheduler?.yield) await scheduler.yield();
    else if (typeof setImmediate==='function') await new Promise(r=>setImmediate(r));
    else await new Promise(r=>setTimeout(r,0));
  }
  const stats=rt.stats();
  const graphics=graphicsProfile?checkGraphics(stop,stats,get,check):{};
  if (throughAudio) {
    const {sound,calls}=stats;
    const dev=sound[0];
    if (!graphicsProfile) check(stop.reason==='listener checkpoint' && get(stop.esp)===0x694bc5 &&
      get(stop.esp+4)===0,'unexpected stop '+stop.reason);
    check(audio.join(',')==='SetCooperativeLevel,GetCaps,GetCaps,CreateSoundBuffer,QueryInterface,'+
      'SetPosition,SetRolloffFactor','audio sequence '+audio);
    check(calls['dsound.dll!#11']===1 && dev.level===2 && dev.flags===0x91 && dev.primary===primary &&
      dev.listener.Position.every(x=>x===Math.fround(3.4028234663852886e38)) &&
      dev.listener.RolloffFactor[0]===4,'listener state');
  } else check(stop.reason==='sound checkpoint' && stop.symbol==='dsound.dll!#11' &&
    stop.site===0x6a1e36 && get(stop.esp)===0x694a3a && get(stop.esp+4)===0 &&
    get(stop.esp+8)>=0x9000000 && get(stop.esp+12)===0,'unexpected stop '+stop.reason+' '+stop.symbol);
  const {com,input,windows,callbackDepth}=stats;
  check(types.join(',')==='530,1043' && !callbackDepth,'device callback sequence');
  check(results.join(',')==='EnumDevices,CreateDevice,SetCooperativeLevel,SetDataFormat,SetProperty,'+
    'CreateDevice,GetCapabilities,SetCooperativeLevel,SetDataFormat','input call order '+results);
  const [kb,mouse]=input;
  check(com.length===(graphicsProfile?7:throughAudio?6:3) && com.slice(0,3).every(o=>o.refs===1) && get(pointer)===com[0].ptr &&
    get(pointer+0x24)===kb.ptr && get(pointer+0x28)===mouse.ptr,'guest device fields');
  check(kb.kind==='keyboard' && kb.format===256 && kb.capacity===32 && kb.flags===21 &&
    mouse.kind==='mouse' && mouse.format===20 && mouse.flags===5 &&
    input.every(o=>o.hwnd===windows[0].hwnd && !o.active),'input configuration');
  const display=target?await verifyDisplayDevice(rt,stop,get,check,target):{};
  const texture=verifyUpload?await sourceTexture(rt,get,check,verifyUpload,0):{};
  const info=renderer?rendererReady(rt,get,check):{};
  const member=facegen?await firstFaceGenRead(rt,get,check):{};
  const worker=thread?await firstThread(rt,get,check,verifyUpload,runWorker):{};
  const catalog=programs?new Map():undefined;
  const shaders=loadShaders?await verifyPackage(rt,get,check,catalog):{};
  const dds=environment?await environmentMap(rt,get,check,verifyUpload,graphicsProfile.bc,effects):{};
  const modules=programs?await verifyShaders(rt,get,check,catalog,target.shaders):{};
  const offscreen=targets?await verifyTargets(rt,get,check,verifyUpload.cubes):{};
  const intro=bink?await verifyIntro(rt,get,check,bink.events):{};
  const menu=loadingMenu?await verifyMenu(rt,get,check,verifyUpload):{};
  const lit=lighting?await verifyLighting(rt,get,check):{};
  const geometry=draws?await verifyDraws(rt,get,check,target):{};
  const overlay=layers?await verifyLayers(rt,get,check,target):{};
  const frame=firstFrame?await verifyPresent(rt,get,check,target):{};
  if (atmosphere && afterFrame) await afterFrame();
  const mesh=atmosphere?await verifyAtmosphere(rt,get,check,meshFields,clouds,verifyUpload,graphicsProfile?.bc):{};
  if (havok) Object.assign(mesh,await verifyHavok(rt,get,check,Number(layout.regions.tebTls.startVA)));
  if (world) Object.assign(mesh,verifyWorld(rt,w,get,check));
  if (plugin) Object.assign(mesh,await verifyPlugin(rt,get,check,plugin));
  if (motion) Object.assign(mesh,await verifyMotion(rt,w,get,check,forms,plugin));
  if (menuFrame) {
    check(mesh.stop==='Check.esp','main menu requires override milestone');
    await menuFrame.run(rt);
    mesh.stop=menuFrame.result.scene?.present?'Scene.Present':menuFrame.result.scene?'Scene.Strip':menuFrame.result.loading?'Loading.Present':menuFrame.result.newGame?'NewGame.Start':'MainMenu.Present';
  }
  return {stop:stop.symbol,...throughAudio?{audioMethods:audio.length}:{},callbacks:types.length,methods:results.length,
    keyboardBytes:kb.format,keyboardBuffer:kb.capacity,mouseBytes:mouse.format,...graphics,...display,...texture,...info,...member,...worker,...shaders,...dds,...modules,...offscreen,...intro,...menu,...lit,...geometry,...overlay,...frame,...mesh};
}

function checkGraphics(stop,stats,get,check) {
  const {calls,libraries,com,windows,apartments}=stats;
  check(stop.reason==='D3D9 device creation' && stop.symbol==='@com!IDirect3D9#16.CreateDevice' &&
    stop.site===0x6cf167 && !stop.handled,'unexpected graphics stop '+stop.reason+' '+stop.symbol);
  const [ret,self,adapter,type,hwnd,flags,params,out]=Array.from({length:8},(_,i)=>get(stop.esp+4*i));
  const owner=com.find(o=>o.ptr===self);
  check(ret===0x6cf1a0 && owner?.type==='IDirect3D9' && owner.refs===1 && adapter===0 &&
    type===1 && hwnd===windows[0].hwnd && flags===0x54 && get(out)===0,'CreateDevice frame');
  const present=Array.from({length:14},(_,i)=>get(params+i*4));
  check(present.join() === [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].join(),'presentation '+present);
  check(apartments[1]===1 && libraries['d3d9.dll']===1 && calls['d3d9.dll!Direct3DCreate9']===2 &&
    calls['@com!IDirect3D9#2.Release']===1,'adapter lifetime');
  const modes=calls['@com!IDirect3D9#7.EnumAdapterModes'];
  const formats=calls['@com!IDirect3D9#10.CheckDeviceFormat'];
  const samples=calls['@com!IDirect3D9#11.CheckDeviceMultiSampleType'];
  check(modes===6 && formats===35 && samples===193,'adapter enumeration');
  return {modes,formats,samples,flags,present};
}

// Stop directly after the guest reads the first render target description.
// Future coverage of later calls must not weaken this checkpoint.
async function verifyDisplayDevice(rt,stop,get,check,target) {
  const output=get(stop.esp+28);
  rt.attachDisplay(target);
  const wait=rt.step();
  check(wait.reason==='io' && wait.pc===stop.pc && wait.esp===stop.esp &&
    !get(output),'device allocation changed guest frame');
  await wait.ready;
  const created=rt.step();
  check(created.handled && !created.eax && created.symbol===stop.symbol && get(output),'CreateDevice failed');
  const dev=get(output);
  let surface,queried=false,retained=false;
  for (let i=0;i<4096;i++) {
    const r=rt.step();
    if (r.reason==='budget') continue;
    check(r.handled,'unexpected device stop '+r.reason+' '+r.symbol);
    switch (r.symbol) {
      case '@com!IDirect3DDevice9#7.GetDeviceCaps':
        queried=r.eax===0 && get(r.esp+4)===dev;
        break;
      case '@com!IDirect3DDevice9#1.AddRef':
        retained=r.eax===2 && get(r.esp+4)===dev;
        break;
      case '@com!IDirect3DDevice9#38.GetRenderTarget':
        check(queried && retained && r.eax===0 && get(r.esp+4)===dev && !get(r.esp+8),'color target');
        surface=get(get(r.esp+12));
        break;
      case '@com!IDirect3DSurface9#12.GetDesc': {
        check(r.eax===0 && r.site===0x6d2cc0 && surface && get(r.esp+4)===surface,'surface receiver');
        const desc=Array.from({length:8},(_,j)=>get(get(r.esp+8)+4*j));
        check(desc.join()==='22,1,1,0,0,0,640,480','color description '+desc);
        return {stop:r.symbol,desc};
      }
    }
  }
  throw Error('no color surface description');
}

async function sourceTexture(rt,get,check,verify,index,expected) {
  const [width,height]=expected?[expected.side,expected.side]:index>=3?[16,16]:index?[32,32]:[2,1];
  const format=expected?.format??(index===4?21:22),count=width*height*4;
  const total=expected?expected.before+count:8+Math.min(index,2)*4096+Math.max(0,index-2)*1024;
  let tex,surface,pixels,checked=0;
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'unexpected texture stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    switch (r.symbol) {
      case '@com!IDirect3D9#10.CheckDeviceFormat':
        if (r.site===0x6c888e) checked++;
        break;
      case '@com!IDirect3DDevice9#23.CreateTexture':
        check((index!==0 || checked===80) && !tex && r.eax===0 && r.site===0x6c50aa && arg(9)===0 &&
          [2,3,4,5,6,7].map(arg).join()===[width,height,1,0,format,1].join(),'unexpected source texture');
        tex=get(arg(8));
        break;
      case '@com!IDirect3DTexture9#18.GetSurfaceLevel':
        check(tex && arg(1)===tex && arg(2)===0 && r.eax===0,'mip selection');
        surface=get(arg(3));
        break;
      case '@com!IDirect3DSurface9#13.LockRect':
        check(surface && arg(1)===surface && r.eax===0 && !arg(3) && !arg(4) &&
          get(arg(2))===4*width,'source lock');
        pixels=get(arg(2)+4);
        break;
      case '@com!IDirect3DSurface9#14.UnlockRect':
        check(pixels && arg(1)===surface && r.eax===0 && r.site===0x6c52db,'source unlock');
        await verify(rt.guest.slice(pixels,pixels+count),width,height,format);
        pixels=0;
        break;
      case '@com!IDirect3DSurface9#2.Release': {
        const stats=rt.stats();
        check(r.site===0x6c5678 && !pixels && surface && arg(1)===surface && !r.eax &&
          stats.textures.created===index+1 && stats.textures.uploads===(expected?.uploads??index+1) && stats.textures.uploadedBytes===total &&
          stats.com.find(o=>o.ptr===tex)?.refs===1 && !stats.com.some(o=>o.ptr===surface),'source lifetime');
        return {stop:r.symbol,formatChecks:checked,texture:[width,height,format,1],uploadedBytes:total};
      }
    }
  }
  throw Error('missing guest texture upload');
}

function rendererReady(rt,get,check) {
  let handle,written=0;
  for (let i=0;i<16384;i++) {
    const r=rt.step();
    if (r.reason==='budget') continue;
    check(r.handled,'unexpected renderer stop '+r.reason+' '+r.symbol);
    if (r.symbol?.startsWith('@com!IDirect3DDevice9#') &&
        r.symbol.includes('.Set')) check(r.eax===0,'state failure '+r.symbol);
    if (r.symbol==='kernel32.dll!WriteFile') {
      check(r.eax===1 && get(get(r.esp+16))===get(r.esp+12),'renderer write');
      handle=get(r.esp+4);
      written+=get(r.esp+12);
    }
    if (r.symbol!=='kernel32.dll!CloseHandle' || get(r.esp+4)!==handle) continue;
    const bytes=rt.rendererInfo();
    check(r.eax===1 && bytes?.length===732 && written===bytes.length,'renderer diagnostic length');
    const lines=new TextDecoder().decode(bytes).split('\r\n').map(s=>s.trim());
    const fields=new Map(lines.filter(s=>s.includes(':')).map(s=>s.split(/\s*:\s*/)));
    const renderPath=fields.get('RenderPath'),shaderPackage=Number(fields.get('Shader Package'));
    check(lines.includes('ReOblivion WebGPU') && renderPath==='BSSM_SV_2_0' &&
      fields.get('VStarget')==='vs_2_0' && fields.get('PStarget')==='ps_2_0' &&
      fields.get('Multisample Type')==='0' && shaderPackage===2,'guest renderer choices');
    const {calls,renderState:s}=rt.stats();
    const renderCalls=['57.SetRenderState','67.SetTextureStageState','69.SetSamplerState']
      .map(name=>calls['@com!IDirect3DDevice9#'+name]);
    check(renderCalls.join()==='112,56,40' && s.writes===207 && s.changes===9 && s.debugTokens===1 &&
      s.transforms.join()==='2,3' && s.viewport.join()==='0,0,640,480,0,1065353216','renderer state');
    return {stop:'RendererInfo.txt',logBytes:written,renderPath,shaderPackage,renderCalls,
      stateChanges:s.changes,transforms:s.transforms};
  }
  throw Error('renderer log did not close');
}

// The CRT reads complete 4 KiB blocks. Hash both destinations immediately,
// before guest code can modify or recycle either buffer.
async function firstFaceGenRead(rt,get,check) {
  const bytes=new Uint8Array(0x53000);
  let handle,archiveOffset,used=0;
  for (let i=0;i<16384;i++) {
    const r=rt.step();
    if (r.reason==='budget') continue;
    if (r.reason==='io') { await r.ready; continue; }
    check(r.handled,'unexpected FaceGen stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    if (r.symbol==='kernel32.dll!SetFilePointer' && arg(4)===0) {
      check(!handle && arg(0)===0x96c0d2 && !arg(3) && r.eax===arg(2) && r.eax===6708535,'FaceGen seek');
      handle=arg(1);
      archiveOffset=r.eax;
    }
    if (r.symbol!=='kernel32.dll!ReadFile') continue;
    const length=used?4096:0x52000;
    check(handle && arg(1)===handle && arg(0)===0x96f557 && !arg(5) && r.eax===1 &&
          arg(3)===length && get(arg(4))===length && arg(2)+length<=rt.guest.length,'FaceGen read');
    bytes.set(rt.guest.subarray(arg(2),arg(2)+length),used);
    used+=length;
    if (used===bytes.length) {
      const hash=new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
      const archiveSha256=Array.from(hash,b=>b.toString(16).padStart(2,'0')).join('');
      check(archiveSha256==='ce3e08f4a8b78fee2e6ff1cfff9daf3bdcdfb8e8297d72de857dcfe269cf669d','FaceGen bytes');
      return {stop:'FaceGen/si.ctl',archiveOffset,archiveReadBytes:used,archiveSha256};
    }
  }
  throw Error('FaceGen read did not complete');
}

async function firstThread(rt,get,check,verify,runWorker) {
  await sourceTexture(rt,get,check,verify,1);
  const last=await sourceTexture(rt,get,check,verify,2);
  for (let i=0;i<8192;i++) {
    const r=rt.step();
    if (r.reason==='budget' || (r.handled && r.symbol!=='kernel32.dll!CreateThread')) continue;
    const arg=n=>get(r.esp+4*n);
    check((runWorker?r.handled:r.reason==='first thread') && r.symbol==='kernel32.dll!CreateThread' && arg(0)===0x475de2 &&
          !arg(1) && !arg(2) && arg(3)===0x475d30 && arg(4)>65536 && !arg(5) &&
          arg(6)===arg(4)+16 && arg(6)+4<=rt.guest.length,'thread request '+r.reason+' '+r.symbol);
    check(rt.stats().textures.live===3 && rt.stats().textures.cpuBytes===last.uploadedBytes,'texture backing');
    const result={stop:r.symbol,threadEntry:'00475D30',additionalTextures:2,uploadedBytes:last.uploadedBytes};
    if (!runWorker) return result;
    check(r.thread===1 && r.eax && get(arg(6))===2 && get(arg(4))===0x9f20fc &&
      get(0x9f2100)===0x42e310,'worker receiver');
    return {...result,...workerWait(rt,get,check,r.eax,arg(4))};
  }
  throw Error('missing first thread request');
}

function workerWait(rt,get,check,handle,object) {
  const sem=get(object+0x28);
  const teb=rt.locals.teb(2),main=rt.locals.teb(1);
  check(get(teb+0x24)===2 && get(main+0x24)===1 && get(teb)===0xffffffff &&
    get(teb+8)>=get(main+4) && get(get(teb+0x2c))!==get(get(main+0x2c)),'worker TLS and stack');
  let waiting=false,priority=false,resumed=false,esp;
  for (let i=0;i<256;i++) {
    const r=rt.step();
    if (r.blocked==='wait') {
      esp=r.esp;
      check(!waiting && r.thread===2 && r.symbol==='kernel32.dll!WaitForSingleObject' &&
        r.site===0x42e330 && get(esp)===0x42e33f && get(esp+4)===sem && get(esp+8)===0xffffffff &&
        esp>=get(teb+8) && esp+12<=get(teb+4),'worker wait');
      waiting=true;
      continue;
    }
    if (r.reason==='budget') continue;
    check(r.handled && r.thread===1,'unexpected scheduling '+r.reason+' '+r.symbol);
    if (r.symbol==='kernel32.dll!SetThreadPriority') {
      check(waiting && get(r.esp+4)===handle && get(r.esp+8)===0xffffffff && r.eax===1,'worker priority');
      priority=true;
    }
    if (r.symbol==='kernel32.dll!ResumeThread') {
      check(priority && get(r.esp+4)===handle && r.eax===0,'worker resume');
      resumed=true;
    }
    if (r.symbol!=='kernel32.dll!RaiseException') continue;
    const {threadNames,threads}=rt.stats();
    const child=threads.tasks[1];
    check(resumed && threadNames[1]==='Main' && threadNames[2]==='FaceGen' && threads.switches===2 &&
      threads.active===1 && threads.handles===1 && child.esp===esp && child.wait?.handle===sem &&
      child.wait.deadline===Infinity && child.priority===-1 && !child.suspended && get(object+8)===handle &&
      get(esp)===0x42e33f && get(esp+4)===sem,'worker state');
    return {stop:'FaceGen worker named',workerWait:'0042E33F',workerPriority:child.priority,threadSwitches:threads.switches};
  }
  throw Error('worker initialization did not complete');
}

// Watch the original job handoff. No test code signals either semaphore.
async function verifyPackage(rt,get,check,catalog) {
  const bytes=new Uint8Array(671604);
  let file,request,complete,waiting=false,started=false,closed=false,notified=false;
  let reads=0,used=0,pending=0;
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget' && !r.blocked) continue;
    check(r.handled || r.blocked,'unexpected package stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    if (r.symbol==='kernel32.dll!CreateThread') {
      check(!request && r.thread===1 && r.eax && arg(3)===0x475d30 && get(arg(6))===3,'I/O thread');
      request=get(arg(4)+0x28);
    }
    if (r.symbol==='kernel32.dll!WaitForSingleObject' && r.thread===3 && arg(1)===request) {
      check(arg(0)===0x42e33f && arg(2)===0xffffffff,'I/O worker wait frame');
      if (r.blocked) waiting=true;
      else {
        check(waiting && started && !r.eax,'worker wakeup');
        waiting=false;
      }
    }
    if (r.symbol==='kernel32.dll!ReleaseSemaphore' && arg(1)===request) {
      check(waiting && r.thread===1 && arg(0)===0x42e5be && arg(2)===1 && r.eax,'job submission');
      started=true;
    }
    if (r.symbol==='kernel32.dll!CreateFileA') {
      const path=new TextDecoder().decode(rt.guest.subarray(arg(1),arg(1)+260)).split('\0')[0];
      check(started && !waiting && r.thread===3 && r.eax!==0xffffffff && !file &&
        path==='Data\\Shaders\\shaderpackage002.sdp','shader file selection');
      file=r.eax;
    }
    if (r.symbol==='kernel32.dll!ReadFile') {
      check(file && arg(1)===file && r.thread===3 && arg(0)===0x96f557,'shader reader');
      if (r.blocked==='io') { pending++; continue; }
      const n=get(arg(4));
      check(r.eax===1 && arg(3)===[4096,663552,4096][reads] && n===[4096,663552,3956][reads] &&
            arg(2)+n<=rt.guest.length,'shader CRT read');
      bytes.set(rt.guest.subarray(arg(2),arg(2)+n),used);
      used+=n;
      reads++;
    }
    if (r.symbol==='kernel32.dll!CloseHandle' && arg(1)===file) {
      check(r.thread===3 && r.eax && used===bytes.length && reads===3 && pending===3,'shader close');
      closed=true;
    }
    if (r.symbol==='kernel32.dll!ReleaseSemaphore' && arg(1)===complete) {
      check(closed && r.thread===3 && r.eax && arg(0)===0x432494 && arg(2)===1,'job completion');
      notified=true;
    }
    if (r.symbol!=='kernel32.dll!WaitForSingleObject' || r.thread!==1 || arg(0)!==0x432559) continue;
    if (r.blocked==='wait') { complete=arg(1); continue; }
    const {threads,threadNames}=rt.stats();
    check(notified && arg(1)===complete && !r.eax && threadNames[3]==='IOManager' &&
          threads.tasks[1].wait?.handle && threads.active===1,'main thread did not resume');
    const header=new DataView(bytes.buffer);
    const shaderCount=header.getUint32(4,true);
    check(header.getUint32(0,true)===100 && shaderCount===533 &&
          header.getUint32(8,true)===used-12,'shader package header');
    const shaderSha256=await digest(bytes);
    if (catalog) {
      let p=12;
      for (let i=0;i<shaderCount;i++) {
        const size=header.getUint32(p+256,true);
        p+=260;
        check(size>=8 && size%4===0 && p+size<=used,'invalid SDP record');
        const key=await digest(bytes.subarray(p,p+size));
        catalog.set(key,(catalog.get(key)??0)+1);
        p+=size;
      }
      check(p===used,'SDP end');
    }
    check(shaderSha256==='c9762edef264f285244897eec7d466a06d8d803239f970c746d1dc4102ef5aa7','shader bytes');
    return {stop:'IOManager shader read',shaderCount,shaderBytes:used,shaderSha256,
      shaderReads:reads,threadSwitches:threads.switches};
  }
  throw Error('shader package read did not complete');
}

const digest=async data=>Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',data)),
  b=>b.toString(16).padStart(2,'0')).join('');

// The guest issues its own CRT reads. Check every requested length and byte
// before comparing the in-memory D3DX source and the adapter's managed mips.
async function environmentMap(rt,get,check,verify,bc,effects,clouds=false) {
  const {ddsInfo,expandBC}=await import('../../web/host/d3dx.mjs');
  const {textureLayout}=await import('../../web/gpu/texture.mjs');
  let handle,reads=0,descriptors=0;
  let {created,uploads,uploadedBytes}=rt.stats().textures;
  async function cube(side) {
    const bytes=side*side*4;
    let tex,surface,pixels,face=0;
    for (let i=0;i<131072;i++) {
      const r=rt.step();
      if (r.reason==='io') { await r.ready; continue; }
      if (r.reason==='budget') continue;
      check(r.handled,'unexpected cube stop '+r.reason+' '+r.symbol);
      const arg=n=>get(r.esp+n*4);
      switch (r.symbol) {
        case '@com!IDirect3DDevice9#25.CreateCubeTexture':
          check(!tex && !r.eax && r.site===0x6d9250 && !arg(8) &&
            [2,3,4,5,6].map(arg).join()===[side,1,0,21,1].join(),'cube layout '+side);
          tex=get(arg(7));
          break;
        case '@com!IDirect3DCubeTexture9#18.GetCubeMapSurface':
          check(tex && !surface && !r.eax && r.site===0x6d9326 && arg(1)===tex &&
                arg(2)===face && !arg(3),'cube face '+face);
          surface=get(arg(4));
          break;
        case '@com!IDirect3DSurface9#13.LockRect':
          check(surface && !pixels && !r.eax && arg(1)===surface && !arg(3) && !arg(4) &&
                get(arg(2))===4*side,'cube face lock');
          pixels=get(arg(2)+4);
          break;
        case '@com!IDirect3DSurface9#14.UnlockRect':
          check(pixels && !r.eax && arg(1)===surface && r.site===0x6c52db,'cube face unlock');
          await verify(rt.guest.slice(pixels,pixels+bytes),side,side,21,0,1,face);
          pixels=0;
          break;
        case '@com!IDirect3DSurface9#2.Release': {
          const stats=rt.stats(),t=stats.textures;
          check(!pixels && surface && arg(1)===surface && !r.eax && r.site===0x6d9348 &&
            t.created===created+1 && t.uploads===uploads+face+1 &&
            t.uploadedBytes===uploadedBytes+bytes*(face+1) &&
            stats.com.find(o=>o.ptr===tex)?.refs===1 && !stats.com.some(o=>o.ptr===surface),
            'cube face lifetime '+face);
          surface=0;
          if (++face===6) {
            created++;
            uploads+=6;
            uploadedBytes+=6*bytes;
            return;
          }
        }
      }
    }
    throw Error('missing cube upload');
  }
  if (!clouds) {
    check(created===3 && uploads===3 && uploadedBytes===8200,'pre-environment state');
    if (verify.cubes) await cube(128);
    for (const format of [22,21,22]) await single(16,format);
    check(uploadedBytes===11272+(verify.cubes?393216:0),'initial DDS state');
  }
  const next=async()=>{
    for (let i=0;i<65536;i++) {
      const r=rt.step();
      if (r.reason==='io') { await r.ready; continue; }
      if (r.reason==='budget') continue;
      check(r.handled,'unexpected DDS stop '+r.reason+' '+r.symbol);
      const arg=n=>get(r.esp+n*4);
      const s=r.symbol;
      if (s==='kernel32.dll!SetFilePointer' && arg(4)===1) {
        check((!handle || arg(1)===handle) && !arg(2) && !arg(3),'texture tell');
        continue;
      }
      if (s==='kernel32.dll!SetFilePointer' || s==='kernel32.dll!ReadFile' ||
          s.startsWith('d3dx9_27.dll!') || s.startsWith('@com!IDirect3DTexture9#')) {
        check(r.thread===1,'unexpected texture thread');
        return {r,arg};
      }
    }
    throw Error('DDS operation timeout');
  };
  async function read(offset,lengths,hash) {
    const {r,arg}=await next();
    check(r.symbol==='kernel32.dll!SetFilePointer' && arg(0)===0x96c0d2 && arg(1) &&
          (!handle || handle===arg(1)) && r.eax===offset && arg(2)===offset && !arg(3) && !arg(4),
          'texture seek '+offset);
    handle=arg(1);
    const packed=new Uint8Array(lengths.reduce((sum,n)=>sum+n,0));
    let used=0;
    for (const n of lengths) {
      const {r,arg}=await next();
      check(r.symbol==='kernel32.dll!ReadFile' && handle===arg(1) && r.eax && arg(0)===0x96f557 &&
            arg(3)===n && get(arg(4))===n && arg(2)+n<=rt.guest.length,'texture read '+offset);
      packed.set(rt.guest.subarray(arg(2),arg(2)+n),used);
      used+=n;
      reads++;
    }
    check(await digest(packed)===hash,'compressed bytes '+offset);
  }
  async function upload(side,count,format,size,hash) {
    const {r,arg}=await next();
    check(r.symbol==='d3dx9_27.dll!D3DXGetImageInfoFromFileInMemory' && !r.eax &&
          arg(0)===0x6c5851 && arg(2)===size &&
          [side,side,1,count,format,3,4].every((v,j)=>get(arg(3)+j*4)===v),'DDS info '+side);
    const address=arg(1),source=rt.guest.slice(address,address+size);
    check(await digest(source)===hash,'inflated DDS '+side);
    const {r:call,arg:a}=await next();
    check(call.symbol==='d3dx9_27.dll!D3DXCreateTextureFromFileInMemory' && !call.eax &&
          a(0)===0x6c5a59 && a(2)===address && a(3)===size && get(a(4)),'DDS texture result');
    const tex=get(a(4)),info=ddsInfo(source);
    const layout=textureLayout(side,side,count,bc?format:21,bc);
    const pixels=bc?source.subarray(128):new Uint8Array(layout.bytes);
    if (!bc) expandBC(source,info,pixels,layout);
    for (const [index,l] of layout.levels.entries())
      await verify(pixels.subarray(l.offset,l.offset+l.size),l.w,l.h,layout.format,index,count);
    created++; uploads+=count; uploadedBytes+=layout.bytes;
    const stats=rt.stats(),t=stats.textures;
    check(t.created===created && t.uploads===uploads && t.uploadedBytes===uploadedBytes &&
          stats.com.some(o=>o.ptr===tex && o.refs===1),'DDS upload count and lifetime');
    if (!effects) return;
    for (const [method,site,value] of [['13.GetLevelCount',0x6c52f0,count],['10.GetType',0x6c5303,3]]) {
      const {r,arg}=await next();
      check(r.symbol==='@com!IDirect3DTexture9#'+method && r.site===site && arg(1)===tex &&
            r.eax===value,'DDS '+method);
    }
    for (const [i,l] of layout.levels.entries()) {
      const {r,arg}=await next();
      check(r.symbol==='@com!IDirect3DTexture9#17.GetLevelDesc' && r.site===0x6c5330 &&
            !r.eax && arg(1)===tex && arg(2)===i &&
            [layout.format,1,0,1,0,0,l.w,l.h].every((v,j)=>get(arg(3)+4*j)===v),'mip descriptor '+i);
      descriptors++;
    }
  }
  async function single(side,format) {
    await sourceTexture(rt,get,check,verify,created,{side,format,before:uploadedBytes,uploads:uploads+1});
    created++; uploads++; uploadedBytes+=4*side*side;
  }
  if (clouds) {
    await read(982322621,[1180672,512],'8c7b37f7953ebcf3a29bfe995672d2483b0a639fc284b11df9cf5c0c6721f47e');
    await upload(1024,11,0x35545844,1398256,'41dba2b281a7d7d539ef3708ff69d3ac4a3f4d088e032b489e287f794e79bd56');
    await read(975138540,[1132544,512],'b31c4b43d59f2b90506c522c7dd0696530d0db03129a7cf668733ebb0db067e1');
    await upload(1024,11,0x35545844,1398256,'dc6b72a0d3c1d208737050bb2c655c608f76dd30c851ffa2adba10f58a81c091');
    check(reads===4 && descriptors===22 && created===(verify.cubes?32:29) && uploads===(verify.cubes?134:116),'cloud textures');
    return {created,uploads,uploadedBytes};
  }
  const ddsOffset=666147335,ddsSha256='41c2e0c424d6eef617f4d84d7b04039b855079d048721f974bdea6143d7c526a';
  await read(ddsOffset,[16384,4096],'d2f1f5bb031653bfe98daeee3eed98c378b6ab1a198b7507b8b4c09067c32218');
  await upload(256,9,0x31545844,43832,ddsSha256);
  const first={stop:'d3dx9_27.dll!D3DXCreateTextureFromFileInMemory',ddsOffset,ddsSha256,
    ddsLevels:9,uploadedBytes,threadSwitches:rt.stats().threads.switches};
  if (!effects) return first;
  // The second member is already in CRT look-ahead. No intervening file read.
  await upload(4,3,0x31545844,152,'5059cd1ef18bfdf4f9573c573959f254bc881ad76158de723569c1693db7e835');
  await single(4,21);
  await single(4,21);
  for (let i=0;i<6;i++)
    await read(666501905,[512],'3a8e8e0891e3ec99c40b22e09a38c6cd87c1f86ea886f0d5a241a09d05abef76');
  if (verify.cubes) await cube(64);
  for (let i=0;i<6;i++)
    await read(665764864,[512],'6125c6ad77a1d38a4302b93d1f1ea4eb3b16d9edfe5727d42a91aa0c24c817af');
  if (verify.cubes) await cube(64);
  await read(666167085,[34816,512],'cfbf0abd149e76875bb32589162b3868a664ee689f774f30ec307a14632d299f');
  await upload(256,9,0x35545844,87536,'76772bcc6cb59812446611f6e3c50799e529ea3e42509279a4bf66ed7882a666');
  await read(665848401,[27136,512],'1b426a87898406e025fde763f987055620b63d44654f88e4e8b6b840d97a35c8');
  await upload(256,9,0x33545844,87536,'ad87ab3ac23e7969576d4d21d8ee16f71b5c5efb0f7ab5dc66678fc62f5bf662');
  await single(128,22);
  const stats=rt.stats();
  check(stats.textures.live===created && stats.textures.cpuBytes===uploadedBytes,'effects backing');
  return {...first,stop:'@com!IDirect3DSurface9#2.Release',textureReads:reads,descriptors,
    created,uploads,uploadedBytes,threadSwitches:stats.threads.switches};
}

async function verifyShaders(rt,get,check,catalog,compiler) {
  const {shaderSpan}=await import('../../web/host/d3d_shader.mjs');
  const sequence=[],objects=new Map(),released=new Set();
  const prefixes=new Map([
    [237,'97951acc47a9f9c226b3638c2f26f60b8380c54abd6c92838a6c871470440daa'],
    [262,'8df41cafdbe28b344e96f73788cb1b445922e4c7b17264b5a946334f266591ba']
  ]);
  const device=rt.stats().com.find(o=>o.type==='IDirect3DDevice9').ptr;
  let stop;
  for (let i=0;i<262144 && sequence.length<533;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget' || r.blocked==='io') continue;
    check(r.handled,'unexpected shader stop '+r.reason+' '+r.symbol);
    if (r.symbol==='@com!IDirect3DVertexShader9#2.Release') {
      const ptr=get(r.esp+4);
      check(r.thread===1 && r.site===0x6c7c48 && !r.eax && sequence.length===262+released.size &&
            objects.get(ptr)==='vs' && !released.has(ptr),'shader release');
      released.add(ptr);
      continue;
    }
    const vertex=r.symbol==='@com!IDirect3DDevice9#91.CreateVertexShader';
    if (!vertex && r.symbol!=='@com!IDirect3DDevice9#106.CreatePixelShader') continue;
    const arg=n=>get(r.esp+n*4);
    check(r.thread===1 && !r.eax && arg(1)===device && r.site===(vertex?0x8b1066:0x8b17e8) &&
          arg(0)===(vertex?0x8b1081:0x8b1802),'shader dispatch');
    const ptr=get(arg(3)),src=arg(2);
    check(ptr && !objects.has(ptr),'shader COM identity');
    objects.set(ptr,vertex?'vs':'ps');
    const words=new Uint32Array(rt.guest.buffer,rt.guest.byteOffset+src,Math.min(65536,(rt.guest.length-src)>>>2));
    const span=shaderSpan(words,vertex?'vs':'ps');
    check(span,'missing shader span');
    const hash=await digest(rt.guest.subarray(src,src+span.count*4));
    const remaining=catalog.get(hash);
    check(remaining>0,'shader absent or overused in selected SDP');
    if (remaining===1) catalog.delete(hash);
    else catalog.set(hash,remaining-1);
    sequence.push(hash);
    if (prefixes.has(sequence.length)) {
      const prefix=await digest(new TextEncoder().encode(sequence.join('')));
      check(prefix===prefixes.get(sequence.length),'shader prefix order');
    }
    stop=r.symbol;
  }
  const stats=rt.stats(),{vs,ps,live}=stats.shaders;
  const {translations,modules,hits,cached}=compiler.stats();
  const unique=new Set(sequence).size;
  check(!catalog.size && sequence.length===533 && live===531 && released.size===2 &&
        !stats.com.some(o=>released.has(o.ptr)) && vs===296 && ps===237 && unique===470 &&
        translations===unique && cached===unique && hits===sequence.length-unique &&
        stats.com.filter(o=>objects.has(o.ptr) && o.refs===1).length===live,'shader lifetime or cache');
  const programSha256=await digest(new TextEncoder().encode(sequence.join('')));
  check(programSha256==='9faf605310c249149be8c2a2f7f6009ce0ed695d798e26d7edb68d34aed6ab4f','shader order');
  return {stop,vs,ps,live,released:released.size,translations,modules,hits,programSha256,threadSwitches:stats.threads.switches};
}

async function verifyTargets(rt,get,check,cubes) {
  const before=rt.stats(),device=before.com.find(o=>o.type==='IDirect3DDevice9').ptr;
  const frames=[
    ['IDirect3DDevice9#23.CreateTexture',0x6c6153,0x6c617e,0],
    ['IDirect3DTexture9#0.QueryInterface',0x6c6331,0x6c634c,0],
    ['IDirect3DTexture9#1.AddRef',0x6d24f3,0x6d2500,3],
    ['IDirect3DTexture9#18.GetSurfaceLevel',0x6d2500,0x6d250b,0],
    ['IDirect3DSurface9#12.GetDesc',0x6d2535,0x6d2542,0],
    ['IDirect3DTexture9#2.Release',0x6c6384,0x6c6393,3]
  ];
  let step=0,texture,surface,stop;
  const objects=new Map();
  for (let i=0;i<65536 && step<3*frames.length;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget' || r.blocked==='io') continue;
    check(r.handled,'unexpected target stop '+r.reason+' '+r.symbol);
    if (!r.symbol?.startsWith('@com!') || r.symbol==='@com!IDirect3DDevice9#1.AddRef') continue;
    const stage=step++%frames.length,[name,site,ret,eax]=frames[stage];
    const arg=n=>get(r.esp+n*4);
    check(r.symbol==='@com!'+name && r.site===site && arg(0)===ret && r.eax===eax && r.thread===1,
          'target dispatch '+step+' '+r.symbol+' '+r.eax);
    check(arg(1)===(stage===0?device:stage===4?surface:texture),'target owner');
    if (stage===0) {
      check([640,480,1,1,21,0].every((x,i)=>arg(i+2)===x) && !arg(9),'target layout');
      texture=get(arg(8));
      objects.set(texture,3);
    } else if (stage===1) {
      check(arg(2)===0xa66b70 && get(arg(3))===texture,'target query');
    } else if (stage===3) {
      check(!arg(2),'target mip');
      surface=get(arg(3));
      objects.set(surface,1);
    } else if (stage===4) {
      check([21,1,1,0,0,0,640,480].every((x,i)=>get(arg(2)+4*i)===x),'target surface description');
    }
    stop=r.symbol;
  }
  const {textures,com,threads}=rt.stats(),{created,targets,targetBytes}=textures;
  check(step===18 && objects.size===6 && com.filter(o=>objects.get(o.ptr)===o.refs).length===6,'target identities');
  check(created===(cubes?19:16) && textures.live===created && targets===3 && targetBytes===3*640*480*4 &&
    ['cpuBytes','uploadedBytes','uploads'].every(k=>textures[k]===before.textures[k]),'target residency');
  return {stop,created,targets,targetBytes,threadSwitches:threads.switches};
}

async function verifyIntro(rt,get,check,events) {
  const movies=['bethesda softworks HD720p.bik','2k games.bik','game studios.bik','Oblivion Legal.bik'];
  const probes=new Set();
  let handle,resumed=false,peeks=0,opens=0;
  const read=p=>{
    const bytes=rt.guest.subarray(p,p+260);
    check(bytes.includes(0),'unterminated string');
    return new TextDecoder().decode(bytes.subarray(0,bytes.indexOf(0)));
  };
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget' || r.blocked==='io') continue;
    check(r.handled,'intro stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    if (r.reason==='thread-exit') {
      const {threads}=rt.stats();
      check(r.thread===4 && !r.eax && opens===4 && peeks===4 && events.length===5 &&
        !get(0xad5448) && threads.exits===1 && threads.active===1 &&
        !threads.tasks.some(t=>t.id===4),'movie thread teardown');
      return {stop:r.reason,unavailableIntros:opens,threadSwitches:threads.switches};
    }
    if (r.symbol==='kernel32.dll!GetFileAttributesA' && r.site===0x961409) {
      const path=read(arg(1)).replaceAll('\\','/').toLowerCase();
      if (path==='meshes/testsphere.nif' || path==='data/meshes/testsphere.nif') {
        check(r.eax===0xffffffff && !events.length,'unexpected loose sphere');
        probes.add(path);
      }
    } else if (r.symbol==='binkw32.dll!_BinkSetSoundSystem@8') {
      check(probes.size===2 && r.thread===1 && r.site===0x40fd25 && arg(0)===0x40fd34 &&
        events.length===1 && events[0].sound==='unavailable' && !r.eax,'movie sound diagnostic');
    } else if (r.symbol==='kernel32.dll!CreateThread' && r.site===0x410930) {
      handle=r.eax;
      check(handle && r.thread===1 && !arg(1) && !arg(2) && arg(3)===0x410900 && arg(5)===4 &&
        get(arg(6))===4 && read(arg(4))===movies.join(',') && arg(0)===0x41094b &&
        rt.stats().threads.tasks.find(t=>t.id===4)?.suspended===1,'movie thread creation');
    } else if (r.symbol==='kernel32.dll!ResumeThread' && r.site===0x410982) {
      check(handle && !resumed && r.thread===1 && r.eax===1 && arg(1)===handle &&
        get(0xad5448)===handle && arg(0)===0x410992,'movie thread resume');
      resumed=true;
    } else if (r.thread===4 && r.symbol==='user32.dll!PeekMessageA') {
      check(resumed && peeks===opens && r.site===0x40fe00 && !r.eax && !arg(2) && !arg(3) &&
        !arg(4) && arg(5)===1,'movie message pump');
      peeks++;
    } else if (r.symbol==='binkw32.dll!_BinkOpen@8') {
      const item=events.at(-1);
      check(r.thread===4 && peeks===opens+1 && !r.eax && r.site===0x40fc93 && arg(0)===0x40fc9f &&
        item.path==='Data/Video/'+movies[opens] && item.flags===0x8002000 && item.decoder==='unavailable',
        'unexpected movie attempt '+[r.thread,peeks,opens,r.eax,r.site.toString(16),arg(0).toString(16),
          movies.indexOf(item.path?.slice(11)),item.flags?.toString(16),item.decoder].join('/'));
      opens++;
    }
  }
  throw Error('intro did not exit');
}

// Separate reference reduction for the generated (non-file) mips.
function smaller(bytes,w,h) {
  const width=Math.max(1,w>>1),height=Math.max(1,h>>1);
  const result=new Uint8Array(width*height*4);
  for (let y=0;y<height;y++) for (let x=0;x<width;x++) for (let c=0;c<4;c++) {
    let sum=0,count=0;
    for (let j=2*y;j<Math.min(h,2*y+2);j++) for (let i=2*x;i<Math.min(w,2*x+2);i++) {
      sum+=bytes[(j*w+i)*4+c];
      count++;
    }
    result[(y*width+x)*4+c]=Math.round(sum/count);
  }
  return result;
}

async function verifyMenu(rt,get,check,verify) {
  const {ddsInfo,expandBC}=await import('../../web/host/d3dx.mjs');
  const {textureLayout}=await import('../../web/gpu/texture.mjs');
  let {created,uploads,uploadedBytes}=rt.stats().textures;
  for (const side of [512,512,256,512,512]) {
    const result=await sourceTexture(rt,get,check,verify,created++,{side,format:21,before:uploadedBytes,uploads:++uploads});
    uploadedBytes=result.uploadedBytes;
  }
  const shapes=[
    [128,32,0x33545844,'f21e40d6471922ac61b125ef73b938dfa51724f506206e5632558c807f657253'],
    [128,16,0x35545844,'4a183b069b4bc6b1dd674229882b76229289b59ca9542f6b870c1c23bf338d6a'],
    [8,16,0x33545844,'642f92219b47e427b7b0643997cdd8d9dfe4cbfbc5b13d9c7ceec9fb692e2080'],
    [512,256,0x33545844,'03c7e36c384887a7a64c323bdfe5cda0ad56b2c6ae2850dad0b8fb5da6567f0a'],
    [512,512,0x33545844,'e254c17e592bb08e1354892af3be31eb64bffa907bd02ad004adbe4907715adf'],
    [256,256,0x33545844,'50d6d5e09796dc559d98b6e9b607393775786466701cb8dab97b3a47aedc408e']
  ];
  let menu,index=0;
  for (let i=0;i<1048576 && index<shapes.length;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'loading menu stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    if (r.symbol==='kernel32.dll!GetTickCount' && r.site===0x59f3db) {
      menu=rt.registers[7];
      check(r.thread===1 && get(menu)===0xa28a9c && arg(3)===1007,'LoadingMenu constructor');
    }
    if (r.symbol!=='d3dx9_27.dll!D3DXCreateTextureFromFileInMemory') continue;
    check(menu && get(menu)===0xa28a9c && get(menu+0x20)===1007 && r.thread===1 &&
      r.site===0x974bfc && !r.eax && arg(0)===0x6c5a59 && get(arg(4)),'LoadingMenu registration');
    const [width,height,format,hash]=shapes[index++];
    const data=rt.guest.subarray(arg(2),arg(2)+arg(3)),info=ddsInfo(data);
    check(info?.width===width && info.height===height && info.format===format &&
      info.levels.length===1 && await digest(data)===hash,'loading menu DDS '+index);
    const layout=textureLayout(width,height,0,21),count=layout.levels.length;
    let pixels=new Uint8Array(layout.levels[0].size);
    expandBC(data,info,pixels,layout);
    for (const [mip,{w,h}] of layout.levels.entries()) {
      await verify(pixels,w,h,21,mip,count);
      if (mip+1<count) pixels=smaller(pixels,w,h);
    }
    created++;
    uploadedBytes+=layout.bytes;
    uploads+=count;
  }
  const {textures:t,threads}=rt.stats();
  check(index===6 && created===(verify.cubes?30:27) && uploads===(verify.cubes?112:94) && t.created===created && t.live===created &&
    t.uploads===uploads && t.cpuBytes===uploadedBytes && t.uploadedBytes===uploadedBytes,'menu texture accounting '+JSON.stringify({index,created,uploads,uploadedBytes,t}));
  const menuId=get(menu+0x20);
  const device=rt.stats().com.find(o=>o.type==='IDirect3DDevice9').ptr;
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'menu render target stop '+r.reason+' '+r.symbol);
    if (r.symbol!=='@com!IDirect3DDevice9#37.SetRenderTarget') continue;
    const arg=n=>get(r.esp+4*n),stats=rt.stats();
    check(!r.eax && r.thread===1 && r.site===0x6d2029 && arg(0)===0x6d2038 &&
      arg(1)===device && !arg(2) && stats.com.some(o=>o.type==='IDirect3DSurface9' && o.ptr===arg(3)) &&
      stats.renderState.viewport.join()===[0,0,640,480,0,0x3f800000].join() &&
      stats.textures.uploads===uploads && threads.switches===stats.threads.switches,'menu target binding');
    return {stop:r.symbol,menuId,created,uploads,uploadedBytes,threadSwitches:stats.threads.switches};
  }
  throw Error('missing menu render target');
}

async function verifyLighting(rt,get,check) {
  const states=(key,value=1)=>['57.SetRenderState',0x6dfe56,0x6dfe67,key,value];
  const calls=[
    ['48.GetViewport',0x6c9981,0x6c9995],['47.SetViewport',0x6c99b5,0x6c99d1],
    ['43.Clear',0x6c99d1,0x6c99fd],['47.SetViewport',0x6c99fd,0x6c9a11],
    ['44.SetTransform',0x6c7239,0x6c73c4,2],['44.SetTransform',0x6c7732,0x6c7744,3],
    ['47.SetViewport',0x6c77cb,0x6c77f8],states(27),states(23,4),
    ['49.SetMaterial',0x6e5967,0x6e597b],states(147),states(145),states(137),
    ['51.SetLight',0x6db431,0x6db442,0],['53.LightEnable',0x6db44d,0x6db45f,0,1],states(139,0xff000000)
  ];
  const device=rt.stats().com.find(o=>o.type==='IDirect3DDevice9').ptr;
  let i=0,stop;
  for (let step=0;step<65536 && i<calls.length;step++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'lighting stop '+r.reason+' '+r.symbol);
    if (!r.symbol?.startsWith('@com!')) continue;
    const [name,site,ret,...args]=calls[i++];
    const arg=n=>get(r.esp+4*n);
    check(r.symbol==='@com!IDirect3DDevice9#'+name && r.thread===1 && !r.eax &&
      r.site===site && arg(0)===ret && arg(1)===device && args.every((x,j)=>arg(j+2)===x),
      'lighting dispatch '+name+' '+r.symbol);
    if (name.endsWith('Viewport'))
      check([0,0,640,480,0,0x3f800000].every((v,j)=>get(arg(2)+4*j)===v),'lighting viewport');
    if (name==='43.Clear')
      check(arg(2)===1 && [0,0,640,480].every((v,j)=>get(arg(3)+4*j)===v) &&
        arg(4)===6 && arg(5)===0xff000000 && arg(6)===0x3f800000 && !arg(7),'depth/stencil clear');
    stop=r.symbol;
  }
  const {renderState:s,threads}=rt.stats(),light=s.lights.get(0);
  const white=[1,1,1,0],bright=[1.9921875,1.9921875,1.9921875,0];
  check(i===calls.length && s.material.join()===[...bright,...bright,...white,...white,4].join() &&
    s.lights.size===1 && light?.type===3 && light.enabled &&
    light.values.join()===[...Array(12).fill(1),0,0,0,1,...Array(9).fill(0)].join(),
    'loading material or directional light');
  return {stop,lightType:light.type,threadSwitches:threads.switches};
}

async function verifyDraws(rt,get,check,target) {
  const submit=target.drawIndexed,packets=[];
  target.drawIndexed=packet=>{
    const status=submit(packet);
    if (!status) packets.push(packet);
    return status;
  };
  const stats=rt.stats(),device=stats.com.find(o=>o.type==='IDirect3DDevice9').ptr;
  let vb,ib,previous,locked,draws=0,uploads=0;
  try {
    for (let step=0;step<65536;step++) {
      const r=rt.step();
      if (r.reason==='io') { await r.ready; continue; }
      if (r.reason==='budget') continue;
      check(r.handled,'geometry stop '+r.reason+' '+r.symbol);
      if (!r.symbol?.startsWith('@com!')) continue;
      const arg=n=>get(r.esp+4*n);
      const call=(site,ret,ptr,...args)=>check(!r.eax && r.thread===1 && r.site===site &&
        arg(0)===ret && arg(1)===ptr && args.every((v,i)=>v===arg(2+i)),'geometry call '+r.symbol);
      switch (r.symbol) {
        case '@com!IDirect3DDevice9#26.CreateVertexBuffer':
          call(0x6e78ce,0x6e78e6,device,2048,520,258,0);
          check(!vb && !arg(7),'shared or duplicate VB');
          vb=get(arg(6));
          break;
        case '@com!IDirect3DDevice9#27.CreateIndexBuffer':
          call(0x6dcf52,0x6dcf77,device,12,0,101,1);
          previous=ib;
          ib=get(arg(6));
          check(ib && previous!==ib && !arg(7),'shared or reused IB');
          break;
        case '@com!IDirect3DVertexBuffer9#11.Lock':
          call(0x6dbaa0,0x6dbacc,vb,80*draws,80,arg(4),draws?4096:8192);
          locked=get(arg(4));
          break;
        case '@com!IDirect3DVertexBuffer9#12.Unlock':
          call(0x6dbbe0,0x6dbbea,vb);
          for (let i=0;i<4;i++) {
            const at=locked+20*i;
            check(rt.view.getFloat32(at,true)===(i>=2?1280:0) && get(at+4)===0 &&
              rt.view.getFloat32(at+8,true)===(i%2?-960:0),'guest vertex '+i);
          }
          uploads++;
          break;
        case '@com!IDirect3DIndexBuffer9#11.Lock':
          call(0x6dcfbb,0x6dcfd3,ib,0,12,arg(4),0);
          locked=get(arg(4));
          break;
        case '@com!IDirect3DIndexBuffer9#12.Unlock':
          call(0x6dcfe7,0x6dcff0,ib);
          check([0,1,2,2,1,3].every((x,i)=>rt.view.getUint16(locked+2*i,true)===x),'guest indices');
          uploads++;
          break;
        case '@com!IDirect3DDevice9#100.SetStreamSource':
          call(0x6df20b,0x6df21f,device,0,vb,0,20);
          break;
        case '@com!IDirect3DDevice9#104.SetIndices':
          call(0x6df228,0x6df238,device,ib);
          break;
        case '@com!IDirect3DDevice9#89.SetFVF':
          call(0x6e0245,0x6c4633,device,258);
          break;
        case '@com!IDirect3DDevice9#82.DrawIndexedPrimitive': {
          call(0x6cbf07,0x6cbf2a,device,4,draws*4,0,4,0,2);
          const packet=packets[draws],{buffers,renderState,threads}=rt.stats();
          check(packet && packet.base===4*draws && packet.primitives===2 && packet.mask===7 &&
            !packet.write && packet.compare===4 && packet.cull===2 && packet.blend &&
            packet.diffuse.join()===(draws?'0,0,0,1':'1,1,1,0') &&
            packet.world[12]===(draws?-640:0) && packet.world[14]===(draws?480:0) &&
            renderState.bindings.find(b=>b.slot===0)?.ptr===vb &&
            renderState.bindings.find(b=>b.slot===-1)?.ptr===ib,'draw state '+draws);
          if (++draws===2) {
            check(packets.length===2 && packets[0].vertices===packet.vertices &&
              packets[0].indices!==packet.indices && buffers.live===3 && buffers.created===3 &&
              uploads===4 && buffers.uploads===4 && buffers.uploadedBytes===184,'geometry uploads');
            return {stop:r.symbol,draws,geometryBytes:buffers.uploadedBytes,threadSwitches:threads.switches};
          }
        }
      }
    }
    throw Error('missing indexed draws');
  } finally { target.drawIndexed=submit; }
}

async function verifyLayers(rt,get,check,target) {
  const submit=target.drawIndexed,packets=[];
  target.drawIndexed=packet=>{
    const status=submit(packet);
    if (!status) packets.push(packet);
    return status;
  };
  const device=rt.stats().com.find(o=>o.type==='IDirect3DDevice9').ptr;
  let texture,locked,draws=0;
  try {
    for (let step=0;step<65536;step++) {
      const r=rt.step();
      if (r.reason==='io') { await r.ready; continue; }
      if (r.reason==='budget') continue;
      check(r.handled,'layer stop '+r.reason+' '+r.symbol);
      const arg=n=>get(r.esp+4*n);
      if (r.symbol==='@com!IDirect3DDevice9#65.SetTexture') {
        check(r.site===0x6e0092 && arg(0)===0x6e00aa && arg(1)===device && arg(2)===0 &&
          arg(3) && arg(3)!==texture && !r.eax,'stage zero binding');
        texture=arg(3);
      }
      if (r.symbol==='@com!IDirect3DVertexBuffer9#11.Lock' && draws>0) {
        check(!r.eax && arg(2)===(draws+1)*80 && arg(3)===80 && arg(5)===4096,'overlay append');
        locked=get(arg(4));
      }
      if (r.symbol==='@com!IDirect3DVertexBuffer9#12.Unlock' && draws>0) {
        const [w,h,u,v]=draws===1?[1280,960,1,1]:[330,466,330/512,466/512];
        for (let i=0;i<4;i++) {
          const expected=[i>=2?w:0,0,i%2?-h:0,i>=2?u:0,i%2?v:0];
          check(expected.every((x,j)=>rt.view.getFloat32(locked+20*i+4*j,true)===x),'overlay UV');
        }
      }
      if (r.symbol!=='@com!IDirect3DDevice9#82.DrawIndexedPrimitive') continue;
      const packet=packets[draws],base=[0,8,12][draws];
      check(!r.eax && r.thread===1 && r.site===0x6cbf07 && arg(0)===0x6cbf2a &&
        [device,4,base,0,4,0,2].every((x,i)=>arg(1+i)===x) && packet?.base===base &&
        packet.mask===7 && packet.blend && !packet.write,'layer draw '+draws);
      if (!draws) check(!packet.image && packet.diffuse.join()==='0,0,0,0','transparent pass');
      else {
        const {layout,ptr,lod}=packet.image;
        check(ptr===texture && lod===0 && layout.width===(draws===1?512:256) && layout.height===layout.width &&
          layout.format===21 && packet.diffuse.join()==='1,1,1,1',
          'layer texture '+[draws,layout.width,layout.height,layout.format,packet.diffuse]);
      }
      if (++draws===3) {
        const {buffers,threads}=rt.stats();
        check(packets.length===3 && buffers.uploads===10 && buffers.uploadedBytes===460 &&
          packets[1].vertices===packets[2].vertices,'layer uploads');
        return {draws:5,geometryBytes:460,threadSwitches:threads.switches};
      }
    }
    throw Error('missing menu layers');
  } finally { target.drawIndexed=submit; }
}

async function verifyPresent(rt,get,check,target) {
  const submit=target.drawIndexed,packets=[];
  target.drawIndexed=packet=>{
    const status=submit(packet);
    if (!status) packets.push(packet);
    return status;
  };
  const device=rt.stats().com.find(o=>o.type==='IDirect3DDevice9').ptr;
  let ended=false,i=0;
  try {
    for (let step=0;step<131072;step++) {
      const r=rt.step();
      if (r.reason==='io') { await r.ready; continue; }
      if (r.reason==='budget') continue;
      check(r.handled,'first frame stop '+r.reason+' '+r.symbol);
      if (!r.symbol?.startsWith('@com!IDirect3DDevice9#')) continue;
      const arg=n=>get(r.esp+4*n);
      check(r.thread===1 && !r.eax && arg(1)===device,'frame device '+r.symbol);
      if (r.symbol.endsWith('#82.DrawIndexedPrimitive')) {
        const base=[0,16,20,0,24][i],colored=i===0 || i===3,n=i===3?40:4;
        const packet=packets[i];
        check(!ended && packet && r.site===0x6cbf07 && arg(0)===0x6cbf2a &&
          [4,base,0,n,0,n/2].every((v,j)=>arg(j+2)===v) && packet.base===base &&
          packet.primitives===n/2 && packet.image && packet.colored===colored &&
          (!colored || (packet.repeat && packet.lighting?.toward.join()==='-1,0,0')),
          'final geometry '+i);
        i++;
      }
      if (r.symbol.endsWith('#42.EndScene')) {
        check(!ended && i===5 && r.site===0x6c712d && arg(0)===0x6c713c,'EndScene');
        ended=true;
      }
      if (r.symbol.endsWith('#17.Present')) {
        const {buffers,threads}=rt.stats();
        check(ended && packets.length===5 && r.site===0x6d22e0 && arg(0)===0x6d22f1 &&
          [2,3,4,5].every(j=>!arg(j)) && buffers.uploads===20 && buffers.uploadedBytes===2452,
          'guest Present');
        return {stop:r.symbol,draws:10,geometryBytes:2452,threadSwitches:threads.switches};
      }
    }
    throw Error('missing guest Present');
  } finally { target.drawIndexed=submit; }
}

async function verifyAtmosphere(rt,get,check,meshFields,clouds,verifyUpload,bc) {
  const bytes=new Uint8Array(8192),offset=685478637;
  const u16=p=>rt.view.getUint16(p,true);
  let presented=false,handle,used=0,root;
  for (let i=0;i<131072;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'atmosphere stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+4*n);
    if (r.symbol==='@com!IDirect3DDevice9#17.Present') {
      check(!presented && !r.eax && r.thread===1 && arg(0)===0x6d22f1,'second Present');
      presented=true;
    }
    if (r.symbol==='kernel32.dll!SetFilePointer' && arg(2)===offset) {
      check(presented && !handle && r.eax===offset && arg(0)===0x96c0d2 && !arg(3),'mesh seek');
      handle=arg(1);
    }
    if (r.symbol==='kernel32.dll!ReadFile') {
      check(handle && handle===arg(1) && r.eax && arg(0)===0x96f557 &&
        arg(3)===4096 && get(arg(4))===4096 && used<8192,'mesh split read');
      bytes.set(rt.guest.subarray(arg(2),arg(2)+4096),used);
      used+=4096;
    }
    if (r.site===0x70fb96 && r.symbol==='kernel32.dll!EnterCriticalSection') {
      check(used===8192 && new DataView(bytes.buffer).getUint32(0,true)===15746 &&
        await digest(bytes)==='ffb945c49d3be96b536fd29042ccd1ed731269ec6033322a16e289637d604c62',
        'atmosphere BSA input');
      root=get(get(rt.registers[6]+0x208));
    }
    if (r.site!==0x70fbe3 || r.symbol!=='kernel32.dll!LeaveCriticalSection') continue;
    const stream=rt.registers[6];
    check(r.thread===1 && arg(0)===0x70fbee && arg(1)===0xb48600 && get(stream+0xd8)===0x14000005 &&
      get(stream+0x210)===1 && root && get(get(stream+0x208))===root &&
      get(root)===0xa3af90 && get(root+4)===1 && u16(root+0x20a)===1,'atmosphere root');
    const child=get(get(root+0x204)),data=get(child+0x208);
    check(get(child)===0xa3e830 && get(child+4)===1 && get(data)===0xa3e8d8 && get(data+4)===1 &&
      u16(data+8)===337 && u16(data+64)===874 && u16(data+68)===1 && u16(get(data+72))===876,
      'atmosphere strips');
    const ranges=[[28,4044,'08ec8886ea4608dfcc84db2bcfd1ee10838fe2b7a6892a3f815a41bb13a7ef29'],
      [32,4044,'3b2e3c7a4a5b317b88746b77fdd340e1095f43e6baa12c216892fb087326ed8d'],
      [36,5392,'ff1c08a7978d9768b8197f3f2301be43aa23a9c83a4d47d1837d5026009c24d7'],
      [76,1752,'f0012f96de3365b9cdcd374f6b9a9637ce1e0417a4620337b8154767ee641f97']];
    if (meshFields) check(meshFields.join()===ranges.map(row=>row[2]).join(),'offline mesh comparison');
    for (const [field,length,expected] of ranges) {
      const ptr=get(data+field);
      check(ptr>=65536 && ptr+length<=rt.guest.length &&
        await digest(rt.guest.subarray(ptr,ptr+length))===expected,'mesh field '+field);
    }
    if (clouds) return verifyClouds(rt,get,check,handle,bytes,verifyUpload,bc);
    return {stop:'atmosphere.nif',presents:2,meshBytes:used,threadSwitches:rt.stats().threads.switches};
  }
  throw Error('missing atmosphere mesh');
}

async function verifyClouds(rt,get,check,handle,first,verify,bc) {
  // The first 1425 bytes of clouds.nif are already in the atmosphere read.
  const bytes=new Uint8Array(28672);
  bytes.set(first);
  let used=first.length;
  for (let i=0;i<131072 && used<bytes.length;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled && r.symbol!=='kernel32.dll!SetFilePointer','cloud mesh stop '+r.reason+' '+r.symbol);
    if (r.symbol!=='kernel32.dll!ReadFile') continue;
    const arg=n=>get(r.esp+4*n),size=used===8192?16384:4096;
    check(r.thread===1 && arg(0)===0x96f557 && r.eax && arg(1)===handle && arg(3)===size &&
      get(arg(4))===size,'cloud mesh split read');
    bytes.set(rt.guest.subarray(arg(2),arg(2)+size),used);
    used+=size;
  }
  check(used===bytes.length && await digest(bytes)==='e55b5bbad389ab988cbb43904f62d3bfde9516cc0a1b9fe431b701459b024127',
    'cloud mesh read-ahead');
  const textures=await environmentMap(rt,get,check,verify,bc,true,true);
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled && r.symbol!=='kernel32.dll!ReadFile','cloud link stop '+r.reason+' '+r.symbol);
    if (r.site!==0x70fbe3 || r.symbol!=='kernel32.dll!LeaveCriticalSection') continue;
    const stream=rt.registers[6],root=get(get(stream+0x208)),children=get(root+0x204);
    const u16=p=>rt.view.getUint16(p,true);
    check(get(stream+0xd8)===0x14000005 && get(stream+0x210)===1 && get(root)===0xa3af90 &&
      u16(root+0x20a)===2,'cloud root');
    for (const [i,n,triangles] of [[0,289,771],[1,145,342]]) {
      const child=get(children+4*i),data=get(child+0x208);
      check(get(child)===0xa3e830 && get(data)===0xa3e8d8 && u16(data+8)===n &&
        u16(data+64)===triangles && u16(data+68)===1 && u16(get(data+72))===triangles+2,
        'cloud geometry '+i);
    }
    return {...textures,stop:'clouds.nif',presents:2,meshBytes:used,threadSwitches:rt.stats().threads.switches};
  }
  throw Error('missing cloud mesh');
}

async function verifyHavok(rt,get,check,teb) {
  for (let i=0;i<65536;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'Havok stop '+r.reason+' '+r.site.toString(16));
    if (r.thread!==1) continue;
    const tls=get(get(teb+0x2c)+4*get(0xb54440)),arena=get(tls+0x19c);
    if (!arena || !get(arena+0x20)) continue;
    const begin=get(arena+0x20),end=get(arena+0x2c),fallback=get(0xb4946c);
    check(get(arena)===0xa3f884 && get(fallback)===get(arena) && arena!==fallback &&
      begin===0xae8080 && end-begin===0x60000,'Havok thread arena');
    const objects=new Set();
    for (const [cell,table,size] of [[0xb49788,0xa401d8,24],[0xb4b9f0,0xa44454,8],
      [0xb4d850,0xa4f790,20],[0xb4ea08,0xa53d34,28],[0xb4eaa8,0xa54b20,20],
      [0xb4ead4,0xa54c5c,8],[0xb4eaf4,0xa54dd8,28],[0xb4eaf8,0xa54fa0,20],[0xb4eafc,0xa54fa0,20]]) {
      const p=get(cell);
      check(p>=65536 && !(p&15) && !objects.has(p) && get(p)===table &&
        rt.view.getUint16(p+4,true)===size,'Havok factory '+cell.toString(16));
      objects.add(p);
    }
    const root=get(0xb4eaa8);
    const classes=Array.from({length:94},(_,j)=>get(0xa4aed0+4*j));
    const types=Array.from({length:76},(_,j)=>get(0xa4ad98+4*j));
    // Read the guest's open-addressed tables linearly. No use of its lookup
    // functions, hash or probing algorithm to reconstruct the expected pairs.
    function registry(offset,table,records,paired=false) {
      const p=get(root+offset),base=get(p+8),count=get(p+12),capacity=get(p+16)+1;
      check(get(p)===table && count===records.length && capacity===256,'Havok table '+offset);
      const expected=new Map(records.map((record,j)=>paired?[get(record+8),classes[j]]:[get(record),record]));
      check(expected.size===count,'Havok keys '+offset);
      for (let k=0;k<capacity;k++) {
        const slot=base+4*k,first=get(slot);
        if (first===(paired?0:0xffffffff)) continue;
        const key=paired?first:get(slot+4*capacity),value=get(slot+(paired?4:8)*capacity);
        check(key && value && expected.get(key)===value,'Havok entry '+offset+' '+k);
        expected.delete(key);
      }
      check(!expected.size,'missing Havok records '+offset);
      return count;
    }
    const registries=[registry(8,0xa54af0,classes),registry(12,0xa54b00,types),registry(16,0xa54b10,types,true)];
    return {stop:'havok',registries,arenaBytes:end-begin,threadSwitches:rt.stats().threads.switches};
  }
  throw Error('missing Havok thread arena');
}

// The calls between the arena and the grid are internal guest calls. Single
// step only this stretch in the diagnostic to sample returned objects before
// their owners can replace them. Never patch memory or install guest hooks.
function verifyWorld(rt,w,get,check) {
  let budget=400000;
  function reach(pc) {
    while (w.pc()!==pc && budget-->0) {
      const r=rt.step(1);
      check(r.handled || r.reason==='budget','world stop '+r.reason+' '+r.symbol);
    }
    check(w.pc()===pc,'missing world site '+pc.toString(16));
  }
  reach(0x6f4a62);
  const world=rt.registers[6],wrapper=rt.registers[7];
  const body=get(world+0x34),sweep=get(world+0x64),timer=get(world+0x5c);
  check(get(wrapper)===0xa39f08 && get(wrapper+8)===world &&
    get(world)===0xa39e94 && get(world+4)===0x202c0,'bhkWorld binding');
  check(get(body)===0xa407a0 && get(body+8)===world && get(get(body+0x50))===0xa4bb80 &&
    get(sweep)===0xa4bab0 && get(sweep+4)===0x10080,'world body and sweep');
  check(get(world+0x78)===get(0xb48084) && get(get(world+0x78))===0xa39efc,'world filter');
  check(get(timer)===0xa4b8c4 && get(timer+8)===0x42040000 &&
    [12,16,20,24].every(i=>get(world+i)===get(timer+8)),'world times');
  reach(0x6f7497);
  check(rt.registers[0]===world && rt.registers[6]===wrapper && rt.registers[7]===world &&
    get(wrapper+8)===world && get(world+4)===0x102c0,'world shift owner');
  for (let i=0;i<12;i+=4) {
    check((get(wrapper+0x50+i)&0x7fffffff)===0 &&
      get(world+0x280+i)===0xc6249810 && get(world+0x290+i)===0x46249810,'world bounds');
  }
  reach(0x47ca34);
  const grid=rt.registers[5],side=get(rt.registers[6]+12),gridEntries=get(grid-4);
  check(side===get(0xad84c0)+2*get(0xad8544) && side===55 && gridEntries===side*side &&
    gridEntries===rt.registers[7],'square grid layout');
  for(let j=0;j<gridEntries;j++) check(get(grid+j*16+4)===0,'grid reference '+j);
  reach(0x4b4aa9);
  const owner=rt.registers[6],tables=new Set();
  check(get(owner)===0xa01a5c,'table owner');
  for(let i=0;i<3;i++) {
    const p=owner+8+i*16,base=get(p+8);
    check(get(p)===0xa01a3c && get(p+4)===37 && get(p+12)===0 &&
      base>=65536 && !tables.has(base),'table allocation '+i);
    tables.add(base);
    for(let j=0;j<37;j++) check(get(base+j*4)===0,'table bucket '+j);
  }
  return {stop:'world',gridEntries,buckets:37*tables.size,threadSwitches:rt.stats().threads.switches};
}

async function verifyPlugin(rt,get,check,plugin) {
  const master=new Uint8Array(12288),names=['Oblivion.esm',plugin.name];
  const list=new TextEncoder().encode(names.join('\r\n')+'\r\n');
  const read=p=>new TextDecoder().decode(rt.guest.subarray(p,p+260)).split('\0')[0];
  const found=[],handles=new Map();
  let masterBytes=0,pluginReads=0,pluginListBytes=0;
  for (let i=0;i<32768;i++) {
    const r=rt.step();
    if (r.reason==='io') { await r.ready; continue; }
    if (r.reason==='budget') continue;
    check(r.handled,'plugin stop '+r.reason+' '+r.symbol);
    const arg=n=>get(r.esp+n*4);
    if (r.symbol==='kernel32.dll!FindFirstFileA') {
      const mask=read(arg(1));
      if (mask==='Data\\*.esm' || mask==='Data\\*.esp') {
        const name=read(arg(2)+44);
        check(r.eax!==0xffffffff && name===names[found.length] && name.endsWith(mask.slice(-4)),'plugin enumeration');
        found.push(name);
      }
    }
    if (r.symbol==='kernel32.dll!CreateFileA') {
      const file=read(arg(1)).split('\\').at(-1);
      if (names.includes(file) || file==='Plugins.txt') {
        check(r.eax!==0xffffffff && arg(2)===0x80000000 && arg(5)===3,'read-only plugin open');
        handles.set(r.eax,file);
      }
    }
    if (r.symbol!=='kernel32.dll!ReadFile') continue;
    const file=handles.get(arg(1)),n=get(arg(4)),bytes=rt.guest.subarray(arg(2),arg(2)+n);
    check(file && r.site===0x96f542 && r.eax && r.thread===1,'plugin CRT read');
    if (file===names[0]) {
      check(n===(masterBytes?4096:8192) && arg(3)===n,'master split read');
      master.set(bytes,masterBytes);
      masterBytes+=n;
    } else if (file===plugin.name) {
      check(arg(3)===8192,'ESP read size');
      if (n) {
        check(n===plugin.bytes.length && plugin.bytes.every((v,j)=>v===bytes[j]),'ESP data');
        pluginReads++;
      }
    } else if (n) {
      check(arg(3)===4096 && !pluginListBytes && n===list.length && list.every((v,j)=>v===bytes[j]),
        'master-first plugin order');
      pluginListBytes=n;
    } else {
      check(pluginListBytes===list.length && found.length===2 && pluginReads===(plugin.records?1:2) && masterBytes===master.length &&
        await digest(master)==='53be965eee7272ed5d771650c0671ca9bc48ccd199fe2439aab3bb94c6f3f1f4','plugin list EOF');
      return {stop:'Plugins.txt',masterBytes,pluginReads,pluginListBytes,threadSwitches:rt.stats().threads.switches};
    }
  }
  throw Error('missing plugin list');
}

async function verifyMotion(rt,w,get,check,forms,plugin) {
  let budget=forms?3000000:500000,used=0,inserted=0;
  const reads=forms?new Uint8Array(3*10240):null;
  async function reach(pc) {
    while (w.pc()!==pc && budget-->0) {
      const r=rt.step(1);
      if (r.reason==='io') { await r.ready; continue; }
      check(r.handled || r.reason==='budget','motion stop '+r.reason+' '+r.symbol);
      if (forms && w.pc()===0x448ded) inserted++;
      // The scheduler also emits a budget stop for the blocked attempt.
      // Only the completed retry has written the output buffer and count.
      if (forms && r.handled && r.symbol==='kernel32.dll!ReadFile' && get(r.esp+12)===10240) {
        const p=get(r.esp+8),n=get(get(r.esp+16));
        check(r.eax && n===10240 && used+n<=reads.length,'master block size '+[r.site,r.eax,n,used,get(r.esp+4)]);
        reads.set(rt.guest.subarray(p,p+n),used);
        used+=n;
      }
    }
    check(w.pc()===pc,'missing motion site '+pc.toString(16)+' at '+w.pc().toString(16));
  }
  await reach(0x751032);
  const kind=rt.registers[3];
  check(kind===6 && rt.registers[0]===5,'motion selector');
  await reach(0x751914);
  const [motion,,,,,,body,info]=rt.registers;
  check(motion && !(motion%16) && get(motion)===0xa4bc00 && (get(motion+4)&0xffff)===256,
    'motion factory result');
  const vectors=rt.guest.slice(info+0x30,info+0x50);
  for (const [setter,offset] of [[0x72b1f0,0x30],[0x72b210,0x40]]) {
    await reach(setter);
    check(rt.registers[1]===motion && get(rt.registers[4]+4)===info+offset,'motion setter arguments');
  }
  await reach(0x751969);
  check(get(body+0x50)===motion && get(body+0x1c)===motion+0x10,'rigid body motion pointers');
  check(vectors.length===32 && vectors.every((v,i)=>v===rt.guest[motion+0xd0+i]),'motion vectors');
  const result={stop:'motion',motionKind:kind,vectorBytes:vectors.length,threadSwitches:rt.stats().threads.switches};
  if (!forms) return result;
  // The first box is queried with an identity transform, zero tolerance and
  // zero center of mass. Recompute in scalar double precision from its shape.
  await reach(0x79f440);
  const shape=rt.registers[1],sp=rt.registers[4],transform=get(sp+4),out=get(sp+12);
  const f=p=>rt.view.getFloat32(p,true),axes=[0,4,8];
  check(get(body+0x14)===shape && get(shape)===0xa45f80 && get(sp+8)===0,'box receiver');
  for (let i=0;i<16;i++) check(f(transform+i*4)===Number(i%5===0),'box transform');
  const margin=f(shape+12),extents=axes.map(i=>f(shape+16+i)+margin);
  check(margin>0 && extents.every(x=>x>margin && Number.isFinite(x)),'box extents');
  await reach(0x75124a);
  check(out===rt.registers[4]+0x20 && axes.every((i,j)=>
    f(out+i)===-Math.fround(extents[j]) && f(out+16+i)===Math.fround(extents[j])),'box bounds');
  await reach(0x7519a4);
  const size=get(rt.registers[4]+4),radius=f(motion+0xb0);
  check(axes.every((i,j)=>f(size+i)===Math.fround(2*extents[j]) && f(motion+0x90+i)===0),
    'box dimensions and center');
  check(Math.abs(radius-Math.hypot(...extents))<1e-6,'box radius');
  await reach(0x704e50);
  const avoid=rt.registers[1],owner=get(avoid+8);
  check(get(avoid)===0xa3b2e0 && owner && !get(owner+8) && !get(rt.registers[4]+4) &&
    rt.guest[avoid+0x68]===0,'avoid box without a world');
  await reach(0x71c773);
  check(!(rt.registers[0]&255) && !get(owner+8),'avoid box remained detached');
  await reach(0x462d28);
  const parent=rt.registers[6],components=[8,32,56,80,104,116];
  check(rt.registers[3]===parent+104 && components.every(offset=>
    get(parent+offset)===(offset<104?0x9f7df0:0x9ee040)),'component constructors');
  await reach(0x462d62);
  check([104,116].every(i=>!get(parent+i+4) && !get(parent+i+8)),'component reset');
  // Predefined globals can be updated in place, so compare the whole list
  // with the source group at the first CLAS dispatch, not just new entries.
  await reach(0x448d0a);
  check(get(rt.registers[6]+12)===0xcf06 && used===reads.length &&
    await digest(reads)==='9888bc7dd2625b8547c880b99fd412006a9ef7a1cdf0c150426a4164e2ea4636',
    'master reads through first class');
  const {globalsFromGroup,checkGlobals}=await import('./form_records.mjs');
  const records=globalsFromGroup(reads.subarray(28041-10240,31954-10240));
  const globals=checkGlobals(records,rt.guest,get,rt.registers[7]+0x74);
  check(globals===66 && inserted===60,'global forms');
  const group={...result,stop:'GLOB',globals,inserted,masterEnd:10240+used,threadSwitches:rt.stats().threads.switches};
  if (!plugin.records) return group;
  const {verifyOverride}=await import('./form_records.mjs');
  const applied=await verifyOverride(rt,get,rt.registers[7]+0x74,records,plugin.bytes);
  return {...group,...applied,threadSwitches:rt.stats().threads.switches};
}
