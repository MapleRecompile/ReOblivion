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
function active(view,id) {
  const table=view.getUint32(0xabee6c,true),count=view.getUint16(0xabee72,true);
  const index=id-1001;
  if (index>=count || count>128 || table<65536 || table+4*count>view.byteLength) return false;
  const root=view.getUint32(table+4*index,true);
  if (root<65536 || root+72>view.byteLength) return false;
  const menu=view.getUint32(root+68,true);
  return menu>=65536 && menu+36<=view.byteLength && view.getUint32(menu+4,true)===root &&
    view.getUint32(menu+32,true)===id;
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

export function menuSettings({view,saveOptions}) {
  let page,initial;
  return ()=>{
    if (!page) {
      if (!active(view,1015)) return;
      for (const [id,fields] of menus) if (active(view,id)) {
        initial=values(view,fields);
        page=id;
        break;
      }
      return;
    }
    if (active(view,page)) return;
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

// New post-window engines include these entries in their ordinary dispatcher.
// The static player also serves older, hash-pinned experimental engines.
export async function legacyMenu(w) {
  const response=await fetch(new URL('./menu_blocks_local.mjs',import.meta.url));
  if (!response.ok) return;
  const encoded=/^export default '([A-Za-z0-9+/=]+)';\n$/.exec(await response.text())?.[1];
  if (!encoded) throw Error('invalid menu blocks');
  const bytes=Uint8Array.from(atob(encoded),c=>c.charCodeAt(0));
  const hash=new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
  if (Array.from(hash,n=>n.toString(16).padStart(2,'0')).join('')!==
      '0c666d350adbdb652b54f0c110af216f777bdbd5046c8e15816b9964262b0812')
    throw Error('unverified menu blocks');
  const {instance}=await WebAssembly.instantiate(bytes,{env:{memory:w.memory}});
  return instance.exports.menu;
}
