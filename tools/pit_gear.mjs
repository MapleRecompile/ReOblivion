import {tileCenter} from './dialogue_input.mjs';
import {inventoryState,trait} from './inventory_input.mjs';
import {actorItemCount,baseWeapon,cellReference,completedStages,playerEquipped,playerItemCount} from './player_items.mjs';

const swords=new Map([[0x47abf,'Steel Shortsword'],[0x66c44,"Renault's Akaviri Katana"]]);

const inventoryNames=[...swords,[0x9310,'Weak Potion of Healing'],[0x9310,'Weak Potion of Healing (3)'],
  [0x9310,'Weak Potion of Healing (2)']];

// Tile's child list is not in drawing order. Confirm ownership throughout
// the tree and never use a tile from a previous menu instance.
function* children(view,root) {
  const word=p=>view.getUint32(p,true),stack=[root],seen=new Set(stack);
  while (stack.length) {
    const parent=stack.pop();
    let node=word(parent+0x34);
    while (node) {
      const tile=word(node+8);
      if (!tile || seen.has(tile) || seen.size>=4096 || word(tile+16)!==parent)
        throw Error('invalid gear menu tree');
      seen.add(tile);
      stack.push(tile);
      yield tile;
      node=word(node);
    }
  }
}

// Inventory rows have an item-name string. 0057C71F reads the string
// pointer at +8. Keep only a matched form ID in diagnostic output.
function inventoryName({view,guest},tile) {
  const word=p=>view.getUint32(p,true);
  let node=word(tile+0x18);
  for (let i=0;node && i<256;i++,node=word(node)) {
    const value=word(node+8),key=view.getUint16(value+0x18,true);
    if (key<0xfaf || key>0xfbb) continue;
    const ptr=word(value+8);
    if (!ptr) continue;
    for (const [id,name] of inventoryNames) {
      if (guest[ptr]!==name.charCodeAt(0) || guest[ptr+name.length]!==0) continue;
      if ([...name].every((c,j)=>guest[ptr+j]===c.charCodeAt(0))) return id;
    }
  }
  return 0;
}

export function gearTarget(rt,container,owned,probe,source=0x32a15) {
  const {view,guest}=rt,word=p=>view.getUint32(p,true);
  const root=word(word(0xabee6c)+(container?28:4));
  if (!root) return null;
  const menu=word(root+0x44);
  if (word(menu)!==(container?0xa27b0c:0xa28794) || word(menu+4)!==root ||
      word(menu+32)!==(container?1008:1002)) return null;
  // 0058E0F5: button 32 transfers in the direction selected at +64.
  if (probe && container) Object.assign(probe,{direction:guest[menu+0x64],actor:word(word(menu+0x44)+12)});
  if (container && (!guest[menu+0x64] || !word(menu+0x44) || word(menu+0x44)!==cellReference(rt,source))) return null;
  const rows=[];
  for (const tile of children(view,root)) {
    const id=trait(view,tile,0xfa8);
    if (container?id!==32:id<1001) continue;
    const visible=trait(view,tile,0xfa1),target=trait(view,tile,0xfc9);
    if (probe && probe.rows.length<24) probe.rows.push({id,visible,target,form:container?0:inventoryName(rt,tile)});
    if (visible===1 || target!==2) continue;
    const form=container?0:inventoryName(rt,tile);
    if (!container && !owned.includes(form)) continue;
    rows.push({tile,id,form,center:tileCenter(view,tile,{scrollable:form===0x9310})});
  }
  return rows.find(r=>r.form===0x47abf)??rows[0]??null;
}

export function pitGear(extraFrames=0) {
  const record={changes:[],clicks:[],keys:[]};
  let previous,release,up,items,pending,phase;
  function present(rt,n,{menus,main,cursor},loot) {
    if (!loot.activate) return;
    const {view}=rt,word=p=>view.getUint32(p,true),manager=word(0xae14f0);
    const send=e=>rt.receiveInput(e);
    if (release===n) send({type:'mouseup',button:0});
    if (up===n) send({type:'keyup',code:record.keys.at(-1)[1]});
    const actor=cellReference(rt,0x32a15);
    if (!actor || word(word(actor+28)+12)!==0x2349f) throw Error('missing captain');
    items??=Array.from(swords.keys(),id=>[id,baseWeapon(rt,actor,id)]).filter(([,item])=>item);
    const weapons=items.map(([id,item])=>({id,source:actorItemCount(rt,actor,item),
      count:playerItemCount(rt,item),equipped:playerEquipped(rt,item)}));
    const stages=completedStages(rt,main),ui=inventoryState(rt);
    const state={weapons,stages,ui,menus};
    const label=JSON.stringify(state);
    if (previous!==label) {
      record.changes.push({n,...state});
      previous=label;
    }
    if (n>2230+extraFrames || !stages.includes(18)) return;
    function key(code) {
      send({type:'keydown',code});
      record.keys.push([n,code]);
      up=n+2;
    }
    function click(kind,center,detail={}) {
      record.clicks.push({n,kind,center,...detail});
      send({type:'mousedown',button:0});
      release=n+3;
    }
    function move(center) {
      const f=i=>view.getFloat32(manager+i,true);
      const [x,y]=[f(0x2c),f(0x34)];
      if (!(x>=0 && x<=640 && y>=0 && y<=480)) throw Error('invalid gear cursor');
      send({type:'mousemove',dx:Math.round(center[0]-x),dy:Math.round(center[1]-y)});
    }
    if (menus.includes(1011)) {
      pending=null;
      const stage=[22,20].find(id=>stages.includes(id));
      const root=word(word(0xabee6c)+40),menu=word(root+0x44);
      if (!stage || !cursor || word(menu)!==0xa28384 || word(menu+4)!==root ||
          word(menu+32)!==1011 || word(menu+0x28) || word(menu+0x34) ||
          word(word(0xad51d4)+0x5f4)!==main) return;
      if (phase?.stage!==stage) phase={stage,n};
      const dt=n-phase.n,y=[312,326,340,298][Math.floor(dt/40)];
      if (!y) return;
      if ([15,17].includes(dt%40)) send({type:'mousemove',dx:320-cursor[0],dy:y-cursor[1]});
      if (dt%40===20) click('prompt',cursor,{stage});
      return;
    }
    const owned=weapons.filter(w=>w.count>0).map(w=>w.id);
    const container=menus.includes(1008);
    if (!container && !owned.length) return;
    if (!container) {
      record.taken??=n;
      if (!record.journal) {
        if (stages.includes(20) && ui.mode===1 && !ui.top && n-record.taken>12) {
          record.journal=n;
          key('Tab');
        }
        return;
      }
      if (weapons.some(w=>w.equipped)) {
        record.equipped??=n;
        if (ui.active && !record.leave && n-record.equipped>=12) {
          key('Tab');
          record.leave=n;
        }
        if (record.leave && !ui.top && ui.mode===1) record.hud??=n;
        return;
      }
      if (!ui.active && ui.top===1 && n-record.journal>16 && !record.inventory) {
        record.inventory=n;
        key('F2');
      }
      if (!ui.active || ui.visible!==2) return;
    }
    const kind=container?'take':'equip';
    if (record.clicks.some(c=>c.kind===kind)) return;
    if (pending?.kind!==kind) pending={kind,n};
    const dt=n-pending.n;
    if (dt<15 || dt%4) return;
    const probe=dt===20?{n,rows:[]}:null;
    if (probe) record[kind+'Menu']=probe;
    const row=gearTarget(rt,container,owned,probe);
    if (!row) return;
    const {tile,center,id,form}=row;
    if (probe) {
      const hovered=word(manager+0x98);
      Object.assign(probe,{center,hovered:hovered?trait(view,hovered,0xfa8):null});
    }
    if (word(manager+0x98)===tile && trait(view,tile,0xfdd)===1) {
      click(kind,center,{id,form});
      pending=null;
    } else move(center);
  }
  return {record,present};
}
