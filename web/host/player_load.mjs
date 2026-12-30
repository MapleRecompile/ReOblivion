import {playerSaves,readSaveExport} from '../vfs/save_export.mjs';
import {saveDir} from '../vfs/profile.mjs';
import {saveVolume} from '../vfs/saves.mjs';

// TES4 1.0.228, the same live TileMenu and TileValue layout as the menu
// probes. Only aim at the original Continue and its own Yes confirmation.
function menu(view,confirm) {
  const word=p=>view.getUint32(p,true),valid=(p,n)=>p>=65536 && !(p&3) && p+n<=view.byteLength;
  const index=confirm?0:43,table=word(0xabee6c);
  if (view.getUint16(0xabee72,true)<=index || !valid(table,4*(index+1))) return;
  const root=word(table+4*index);
  if (!valid(root,72) || word(root)!==0xa273ac) return;
  const owner=word(root+68);
  if (!valid(owner,100) || word(owner)!==(confirm?0xa2952c:0xa291a4) ||
      word(owner+4)!==root || word(owner+32)!==1001+index ||
      (confirm && word(owner+92)!==0x5a7fc0)) return;
  const tile=word(owner+(confirm?52:40));
  if (valid(tile,28)) return {root,tile};
}

function aim(view,{root,tile}) {
  const word=p=>view.getUint32(p,true),float=p=>view.getFloat32(p,true);
  function trait(node,id) {
    let link=word(node+24);
    for (let i=0;link && i<256;i++,link=word(link)) {
      const value=word(link+8),key=view.getUint16(value+24,true);
      if (key===id) return float(value+4);
      if (key>id) break;
    }
    return 0;
  }
  const width=trait(tile,0xfcb),height=trait(tile,0xfca);
  if (!(width>0 && height>0)) return;
  let x=trait(tile,0xfad)+width/2,y=trait(tile,0xfac)+height/2;
  let node=tile;
  for (let i=0;node!==root && i<64;i++) {
    node=word(node+16);
    if (!node) return;
    if (trait(node,0xfa6)) {x+=trait(node,0xfad);y+=trait(node,0xfac);}
  }
  const scale=word(0xab3108)/960,ui=word(0xae14f0);
  if (node!==root || !ui || !(scale>0 && x>=0 && x*scale<word(0xab3104) && y>=0 && y<960)) return;
  return {type:'mousemove',dx:Math.round(Math.floor(x*scale)-float(ui+44)),
    dy:Math.round(Math.floor(y*scale)-float(ui+52))};
}

export async function selectPlayerSave(saves,context,entry) {
  if (context!==playerSaves.saveContext) throw Error('Wrong game profile.');
  const {metadata,bytes}=await readSaveExport(playerSaves,entry);
  // Continue sees just the selected generation, even for a rotated BAK.
  // Pin its bytes for open readers without changing either durable generation.
  const selected=saveVolume({initial:[{path:saveDir+'\\'+metadata.leaf,bytes,modifiedMs:metadata.modifiedMs}]});
  const original={list:saves.list,stat:saves.stat,reader:saves.reader};
  let frames=0,step=0,confirm=false,pressed=false,done=false;
  saves.list=selected.list;
  saves.stat=selected.stat;
  saves.reader=path=>{
    const read=selected.reader(path);
    if (!read || !confirm || step<10) return read;
    let end=0;
    return (at,n)=>{
      const data=read(at,n);
      if (at<=end) end=Math.max(end,at+data.length);
      if (end===metadata.size) done=true;
      return data;
    };
  };
  return rt=>{
    if (done || ++frames>600) {
      if (pressed) rt.receiveInput({type:'mouseup',button:0});
      Object.assign(saves,original);
      return done?'loaded':'timeout';
    }
    if (pressed && ++step===13) {
      rt.receiveInput({type:'mouseup',button:0});
      pressed=false;
      if (!confirm) {confirm=true;step=0;}
      return;
    }
    if (pressed || step>=13) return;
    const target=menu(rt.view,confirm);
    if (!target) {step=0;return;}
    if (++step===(confirm?9:6)) {
      const move=aim(rt.view,target);
      if (!move) {step=0;return;}
      rt.receiveInput({type:'focus'});
      rt.receiveInput(move);
    }
    if (step===11) {
      rt.receiveInput({type:'mousedown',button:0});
      pressed=true;
    }
  };
}
