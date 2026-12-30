import {mainMenuRun,activeMenuSnapshot} from '../../tools/hud_snapshot.mjs';

// Fresh English 1.0.228 profile. Drive the guest mouse, including dragging the
// brightness thumb and scrolling Video. Some changes open a message box.
const clicks=[
  [303,378],[320,208],[490,134],...[165,196,227,258,289,320].map(y=>[378,y,12]),[455,350,65],
  [320,272],...[149,188,227,266,305].map(y=>[286,y,12]),[480,343,65],
  [320,304],[430,171],[380,220],[218,359,35],
  [221,360],{reset:true},[393,149,13],
  {code:'KeyK',key:'k',type:'keydown'},{code:'KeyK',key:'k',type:'keyup'},
  [413,358,55],[417,360,60],
  [320,240],[270,125],{width:800},[270,125],{width:640},
  [383,156,20,433,156],[490,125],{width:800},[480,369,65],{returned:true},
  [320,240],[380,192],
  [490,224],[490,258],[490,291],[490,325],[530,149,22,530,194],
  [490,156],[383,258],[383,292],[270,190],[490,325],
  [530,338],{wheel:-720},[490,124],[383,157],[383,191],[383,225],[383,258],[490,292],[383,325],
  {wheel:-720},{wheel:-720},...[158,191,225,258,291].map(y=>[380,y,15]),
  [490,325],[480,369,65],[320,176,80]
];

function verify(rt,target,restored,gamma) {
  const ini=new TextDecoder().decode(rt.profileIni());
  const expected={
    fDifficulty:.02,bGeneralSubtitles:1,bDialogueSubtitles:0,bCrossHair:0,
    bSaveOnRest:0,bSaveOnWait:0,bSaveOnTravel:0,
    fDefaultMasterVolume:.99,fDefaultVoiceVolume:.79,fDefaultEffectsVolume:.79,
    fDefaultFootVolume:.79,fDefaultMusicVolume:.29,
    fMouseSensitivity:.002095,bInvertYValues:1,Forward:'0025FFFF',
    iMultiSample:4,'iSize W':800,'iSize H':600,fGamma:.736,iTexMipMapSkip:1,fLODMultTrees:1.2198,
    fLODFadeOutMultActors:5.13,fLODFadeOutMultItems:2.14,fLODFadeOutMultObjects:5.14,
    fGrassEndDistance:3076,fGrassStartFadeDistance:2076,bDisplayLODBuildings:0,bDisplayLODTrees:0,
    bDisplayLODLand:0,fNoLODFarDistancePct:.99,iActorShadowCountInt:5,iActorShadowCountExt:3,
    bActorSelfShadowing:1,bDoCanopyShadowPass:0,fSpecularLOD1:510,fSpecularLOD2:810,
    bShadowsOnGrass:0,iShadowFilter:0,bDoHighDynamicRange:0,bUseBlurShader:0,
    bUseWaterHiRes:1,bUseWaterReflections:0,bUseWaterDisplacements:0,
    bDynamicWindowReflections:0,fDecalLifetime:0,bDecalsOnSkinnedGeometry:0
  };
  for (const [key,value] of Object.entries(expected)) {
    const raw=ini.split(/\r?\n/).find(line=>line.startsWith(key+'='))?.slice(key.length+1);
    if ((typeof value==='number'?Number(raw):raw)!==value) throw Error(key+' got '+raw);
  }
  // Cross-check live engine values independently of the saved INI.
  const f=p=>+rt.view.getFloat32(p,true).toFixed(6);
  if (f(0xae47ec)!==.02 || !rt.guest[0xae1488] || rt.guest[0xae14a8] || rt.guest[0xae14e4] ||
      rt.guest[0xae14b8] || rt.guest[0xae147c] || rt.guest[0xae1490] ||
      !rt.guest[0xae4844] || f(0xae484c)!==.002095 || f(0xad9304)!==.736 ||
      f(0xae63fc)!==.99 || f(0xae646c)!==.79 || f(0xae6440)!==.79 ||
      f(0xae63ec)!==.79 || f(0xae647c)!==.29) throw Error('guest settings mismatch');
  const {width,height}=target.colorTexture();
  if (width!==800 || height!==600 || gamma!==39461) throw Error('display mismatch '+[width,height,gamma]);
  return {checked:Object.keys(expected).length,width,height,gamma};
}

export function settingsTrial(w,layout,settings,target) {
  const restored=!!settings.existingIni,actions=restored?[]:clicks.slice();
  const confirmVideo=[320,260,95],confirmReset=[320,272,140];
  let x=320,y=240,frames=0,start=6,done=false,gamma,dialogs=0;
  const draw=target.drawIndexed,set=target.setGammaRamp,resize=target.resize;
  let samples;
  target.resize=(width,height,count)=>{
    const result=resize(width,height,count);
    if (result===0) samples=count;
    return result;
  };
  target.setGammaRamp=ramp=>{gamma=ramp[128];set(ramp);};
  target.drawIndexed=p=>{
    if ([32,64].includes(p.image?.layout.width) && p.image.layout.height===p.image.layout.width && !p.colored) {
      x=Math.round(320+p.world[12]/2);
      y=Math.round(240-p.world[14]/2);
    }
    return draw(p);
  };
  return {driver:w,voice(){},observe(rt,batchStats) {
    const ready=mainMenuRun(rt.guest,layout.regions.heap),present=target.present;
    target.present=()=>{
      const result=present();
      if (result || done || (!frames && !ready()) || ++frames<start) return result;
      const t=frames-start;
      if (!t) {
        const ids=activeMenuSnapshot(rt).map(row=>row.menuId);
        if (frames===6 && !restored && target.colorTexture().width!==1024) throw Error('wrong first-run mode');
        if (frames===6) {
          const enabled=restored?0:1;
          if (rt.view.getUint32(0xb4f240,true)<5 || rt.guest[0xad92b8]!==enabled ||
              rt.view.getUint32(0xb4f3a0,true)!==enabled*2 || rt.guest[0xb4f365]!==enabled ||
              rt.guest[0xb4f368]!==0) throw Error('unexpected active shadow or lighting settings');
        }
        if (actions[0]?.width || actions[0]?.returned) {
          const {width,returned}=actions.shift(),texture=target.colorTexture();
          if (ids.includes(1001) || (width && (texture.width!==width || texture.height!==width*3/4)) ||
              (returned && (!ids.includes(1015) || new TextDecoder().decode(rt.profileIni()).indexOf('iSize W=800')<0)))
            throw Error('live mode switch failed '+[width,texture.width,ids]);
        }
        if (actions[0]?.reset) {
          if (!ids.includes(1001)) throw Error('missing key reset dialog');
          // The reset dialog is registered before its buttons accept clicks.
          // It uses a different confirmation position from the Video dialogs.
          actions[0]=confirmReset;
          start=frames+60;
          return result;
        } else if (ids.includes(1001) && actions[0]!==confirmVideo && actions[0]!==confirmReset) {
          // Enabling MSAA can show both an HDR warning and a restart
          // notice. Wait for the dialog fade before clicking OK.
          if (++dialogs>16) throw Error('stuck in Video dialog '+[frames,x,y,actions[0]]);
          start=frames+45;
          actions.unshift(confirmVideo);
          return result;
        } else if (!actions.length) {
          if (!ready() || ids.includes(1015)) throw Error('failed to return to main menu');
          if (samples!==(restored?4:1)) throw Error('unexpected display sample count '+samples);
          done=true;
          postMessage({settingsResult:{restored,revision:settings.revision,frames,dialogs,samples,
            ...verify(rt,target,restored,gamma),...batchStats?.()}});
          return result;
        }
      }
      const action=actions[0],send=e=>rt.receiveInput(e);
      if (!Array.isArray(action)) {
        send(action.wheel?{type:'wheel',...action}:action);
        start=frames+12;
        actions.shift();
      } else {
        const [a,b,wait=20,u,v]=action;
        const scale=target.colorTexture().width/640;
        if (!t || t===2) send({type:'mousemove',dx:Math.round((a-x)*scale),dy:Math.round((b-y)*scale)});
        if (t===4) send({type:'mousedown',button:0});
        if (t===6 && u) send({type:'mousemove',dx:Math.round((u-x)*scale),dy:Math.round((v-y)*scale)});
        if (t===(u?10:6)) send({type:'mouseup',button:0});
        if (t===wait) {start=frames+1;actions.shift();}
      }
      return result;
    };
  }};
}
