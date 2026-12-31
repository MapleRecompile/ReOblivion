import {modes} from './d3d9.mjs';

// TES4 1.0.228 writes Gameplay and key bindings through the profile API.
// Audio, Video and the mouse options update Setting objects in memory and
// normally rely on a later game shutdown, which closing a tab skips.
const menus=new Map([
  [1017,[
    [0xae63fc,'fDefaultMasterVolume:Audio'],[0xae646c,'fDefaultVoiceVolume:Audio'],
    [0xae6440,'fDefaultEffectsVolume:Audio'],[0xae63ec,'fDefaultFootVolume:Audio'],
    [0xae647c,'fDefaultMusicVolume:Audio']
  ]],
  [1018,[
    [0xad940c,'iSize W:Display'],[0xad9404,'iSize H:Display'],[0xad9304,'fGamma:Display'],
    [0xad9548,'iTexMipMapSkip:Display'],[0xad9b90,'fLODMultTrees:LOD'],
    [0xad9bbc,'fLODFadeOutMultActors:LOD'],[0xad9b88,'fLODFadeOutMultItems:LOD'],
    [0xad9bcc,'fLODFadeOutMultObjects:LOD'],[0xadb5e4,'fGrassEndDistance:Grass'],
    [0xadb630,'fGrassStartFadeDistance:Grass'],[0xad5544,'fNoLODFarDistancePct:Display'],
    [0xad5208,'bDisplayLODLand:LOD'],[0xadb650,'bDisplayLODBuildings:LOD'],
    [0xadb680,'bDisplayLODTrees:LOD'],[0xad92a0,'iActorShadowCountInt:Display'],
    [0xad9530,'iActorShadowCountExt:Display'],[0xad95dc,'bDrawShadows:Display'],
    [0xad94d4,'bActorSelfShadowing:Display'],[0xad92b8,'bShadowsOnGrass:Display'],
    [0xad93fc,'bDoCanopyShadowPass:Display'],[0xad9558,'iShadowFilter:Display'],
    [0xad92d8,'fSpecularLOD1:Display'],[0xad961c,'fSpecularLOD2:Display'],
    [0xad94e4,'bDoHighDynamicRange:BlurShaderHDR'],[0xad95d4,'bUseBlurShader:BlurShader'],
    [0xad97ac,'bUseWaterHiRes:Water'],[0xad984c,'bUseWaterReflections:Water'],
    [0xad97e8,'bUseWaterDisplacements:Water'],[0xad9388,'bDynamicWindowReflections:Display'],
    [0xadb1d8,'fDecalLifetime:Display'],[0xad9550,'bDecalsOnSkinnedGeometry:Display'],
    [0xad94c4,'iMultiSample:Display']
  ]],
  [1021,[[0xae484c,'fMouseSensitivity:Controls'],[0xae4844,'bInvertYValues:Controls']]]
]);

// A registered TileMenu points back to its Menu owner. Ignore transient
// dialogs above the options page, including the restart notification.
function owner(view,id) {
  const table=view.getUint32(0xabee6c,true),count=view.getUint16(0xabee72,true);
  const index=id-1001;
  if (index>=count || count>128 || table<65536 || table+4*count>view.byteLength) return false;
  const root=view.getUint32(table+4*index,true);
  if (root<65536 || root+72>view.byteLength) return false;
  const menu=view.getUint32(root+68,true);
  return menu>=65536 && menu+36<=view.byteLength && view.getUint32(menu+4,true)===root &&
    view.getUint32(menu+32,true)===id ? menu : 0;
}

// VideoMenu keeps its selected mode at +0x110. The original Return handler
// compares this pair with the active screen dimensions at 005D0D78 before
// offering a restart. Publish the new dimensions only after GPU allocation.
function preview(view,menu,display) {
  if (menu+0x114>view.byteLength) return;
  const mode=view.getUint32(menu+0x110,true);
  if (mode<65536 || mode+16>view.byteLength) return;
  const width=view.getUint32(mode+8,true),height=view.getUint32(mode+12,true);
  if (!modes.some(([w,h])=>width===w && height===h) ||
      (view.getUint32(0xab3104,true)===width && view.getUint32(0xab3108,true)===height)) return;
  // Picking (006F2FD0) normalizes the cursor against the primary
  // NiRenderTargetGroup's Ni2DBuffer, independently of the menu globals.
  const get=p=>view.getUint32(p,true);
  const valid=(p,size)=>p>=65536 && !(p&3) && p+size<=view.byteLength;
  const renderer=get(0xae8000);
  if (!valid(renderer,0xa60) || get(renderer)!==0xa36bf0) return;
  const group=get(renderer+0x878);
  if (!valid(group,32) || get(group)!==0xa41fb0) return;
  const color=get(group+8),depth=get(group+28);
  if (!valid(color,16) || get(color)!==0xa42050 || !valid(depth,16) || get(depth)!==0xa3b050) return;
  const pairs=[0xab3104,renderer+0x6c8,renderer+0xa58,color+8,depth+8];
  if (!pairs.every(p=>get(p)===get(0xab3104) && get(p+4)===get(0xab3108)))
    return;
  // InterfaceManager (00575404) draws the pointer in UI units but picks
  // tiles using cached pixel coordinates (005731E1), even without motion.
  const ui=get(0xae14f0);
  if (!valid(ui,0x38)) return;
  return display.setOutputSize(width,height).then(()=>{
    view.setFloat32(ui+0x2c,view.getFloat32(ui+0x2c,true)*width/get(0xab3104),true);
    view.setFloat32(ui+0x34,view.getFloat32(ui+0x34,true)*height/get(0xab3108),true);
    for (const p of pairs) {
      view.setUint32(p,width,true);
      view.setUint32(p+4,height,true);
    }
  });
}

function values(view,fields) {
  return fields.map(([address,label])=>{
    const ptr=view.getUint32(address+4,true);
    if (ptr<65536 || ptr+label.length>=view.byteLength || view.getUint8(ptr+label.length) ||
        [...label].some((ch,i)=>view.getUint8(ptr+i)!==ch.charCodeAt(0)))
      throw Error('unexpected menu setting '+label);
    switch (label[0]) {
      case 'b': return String(Number(!!view.getUint8(address)));
      case 'i': return String(view.getInt32(address,true));
      case 'f': return view.getFloat32(address,true).toFixed(6);
    }
  });
}

export function menuSettings({view,saveOptions,display}) {
  let page,initial;
  return ()=>{
    if (!page) {
      if (!owner(view,1015)) return;
      for (const [id,fields] of menus) if (owner(view,id)) {
        initial=values(view,fields);
        page=id;
        break;
      }
      return;
    }
    const menu=owner(view,page);
    if (menu) return page===1018?preview(view,menu,display):undefined;
    const fields=menus.get(page),changes=[];
    page=undefined;
    values(view,fields).forEach((value,i)=>{
      if (initial[i]===value) return;
      const [item,section]=fields[i][1].split(':');
      changes.push([section,item,value]);
    });
    if (changes.length) return saveOptions(changes);
  };
}

// Some player engines omit Options, mouse spring, virtual and console handlers.
// The static player also serves older, hash-pinned experimental engines.
export async function legacyMenu(w,timestamp) {
  const response=await fetch(new URL('./menu_blocks_local.mjs',import.meta.url));
  if (!response.ok) return;
  return verifiedMenu(w,await response.text(),timestamp);
}

export async function verifiedMenu(w,text,timestamp) {
  const encoded=/^export default '([A-Za-z0-9+/=]+)';\n$/.exec(text)?.[1];
  if (!encoded) throw Error('invalid menu blocks');
  const bytes=Uint8Array.from(atob(encoded),c=>c.charCodeAt(0));
  const hash=new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
  if (Array.from(hash,n=>n.toString(16).padStart(2,'0')).join('')!==
      '3a8d369e0dcc2a72c16c545fe6202247ee549ce88d89eaf49159a83b465b1936')
    throw Error('unverified menu blocks');
  const {instance}=await WebAssembly.instantiate(bytes,{env:{memory:w.memory}});
  const dispatch=instance.exports.menu;
  return (regs,guest)=>{
    const result=dispatch(regs,guest);
    if (result===-6 && timestamp) {
      // The verified block already advanced EIP past the two-byte RDTSC.
      const cpu=new Uint32Array(w.memory.buffer,regs,3);
      [cpu[0],cpu[2]]=timestamp();
      return 1;
    }
    if (result<0) {
      const reason=({5:'int3',6:'rdtsc',9:'div-error'})[-result]??'supplement fault';
      throw Error(reason+' · 0x'+(w.pc()>>>0).toString(16));
    }
    return result;
  };
}
