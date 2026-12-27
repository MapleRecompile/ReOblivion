// Read the live 1.0.228 structures without invoking the guest. The game's
// GetItemCount entry may allocate a change list on first access.
function find(view,node,match,link=4) {
  const seen=new Set();
  while (node) {
    if (seen.size>=8192 || seen.has(node)) throw Error('invalid item list');
    seen.add(node);
    if (match(node)) return node;
    node=view.getUint32(node+link,true);
  }
  return 0;
}

function formInList(view,head,id) {
  const word=p=>view.getUint32(p,true);
  const node=find(view,head,node=>word(node) && word(word(node)+12)===id);
  return node?word(node):0;
}

// 00505311 walks all quests, including ones other than the player's
// current objective. 0051E760 reads the stage as an unsigned byte.
export function questForm({view},id) {
  const handler=view.getUint32(0xad76b4,true);
  const quest=handler && formInList(view,handler+0x84,id);
  if (!quest || view.getUint32(quest,true)!==0xa10224) throw Error('missing quest '+id.toString(16));
  return quest;
}

// 004C4040 iterates the current cell's embedded list of references.
export function cellReference({view},id) {
  const word=p=>view.getUint32(p,true);
  const player=word(0xad51d4),cell=player && word(player+0x40);
  if (!cell) throw Error('missing player cell');
  return formInList(view,cell+0x48,id);
}

// 004EACF0 -> 004819A0 combines base count and the first matching
// ExtraContainerChanges entry.
export function playerItemCount(rt,item) {
  return actorItemCount(rt,rt.view.getUint32(0xad51d4,true),item);
}

export function actorItemCount({guest,view},actor,item) {
  const word=p=>view.getUint32(p,true);
  const base=actor && word(actor+0x1c);
  if (!item || !base || ![0x23,0x24].includes(guest[base+4])) throw Error('invalid player container');
  return countItem({guest,view},actor,item,base+0x4c);
}

// 004CD4D0 selects TESContainer at +24h on CONT, +44h on actors.
// The list head is another 8 bytes into TESContainer. ALCH is type 28h.
export function chestPotion({guest,view},ref,id) {
  const word=p=>view.getUint32(p,true),base=ref && word(ref+0x1c);
  if (!base || guest[base+4]!==0x17) throw Error('invalid chest base');
  const list=base+0x2c;
  const row=find(view,list,node=>{
    const form=word(node) && word(word(node)+4);
    return form && guest[form+4]===0x28 && word(form+12)===id;
  });
  if (!row) throw Error('missing chest potion');
  const item=word(word(row)+4);
  return {source:countItem({guest,view},ref,item,list),count:playerItemCount({guest,view},item)};
}

function countItem({guest,view},actor,item,list) {
  const word=p=>view.getUint32(p,true),signed=p=>view.getInt32(p,true);
  const row=find(view,list,node=>word(node) && word(word(node)+4)===item);
  const count=row?Math.abs(signed(word(row))):0;
  const entry=changedItem({guest,view},actor,item);
  if (!entry) return count;
  const delta=signed(entry+4);
  return !count && !delta?1:count+delta;
}

function changedItem({guest,view},actor,item,byID=false) {
  const word=p=>view.getUint32(p,true);
  const list=actor+0x44;
  if (!(guest[list+8+3]&4)) return 0;
  const extra=find(view,word(list+4),p=>guest[p+4]===0x1a,8);
  const changes=extra && word(extra+12);
  if (!changes || word(changes+4)!==actor) throw Error('invalid container changes');
  const change=find(view,word(changes),node=>{
    const form=word(node) && word(word(node)+8);
    return byID?form && word(form+12)===item:form===item;
  });
  return change?word(change):0;
}

// No references to the original corpses are needed after leaving their cell.
export function acquiredItem(rt,id) {
  const word=p=>rt.view.getUint32(p,true);
  const entry=changedItem(rt,word(0xad51d4),id,true);
  if (!entry) return {id,count:0,equipped:false};
  const form=word(entry+8);
  return {id,count:playerItemCount(rt,form),equipped:playerEquipped(rt,form)};
}

// 004D35BB -> 0041E210 reads flag 4 from extra type 0x13. This is the
// persistent open bit only. Animated opening and closing use other checks.
export function doorOpenBit({guest,view},reference) {
  const word=p=>view.getUint32(p,true);
  if (!reference || !word(reference+28) || guest[word(reference+28)+4]!==0x18)
    throw Error('invalid door reference');
  const list=reference+0x44;
  if (!(guest[list+8+2]&8)) return false;
  const flags=find(view,word(list+4),p=>guest[p+4]===0x13,8);
  return !!(flags && (guest[flags+12]&4));
}

// MQ01 completes lower-numbered stages after stage 28. GetStageDone
// (0051EAF0) checks the individual stage flag, independent of GetStage.
export function completedStages({view,guest},quest) {
  const stages=[];
  find(view,quest+0x40,node=>{
    const stage=view.getUint32(node,true);
    if (!stage) return true;
    if (guest[stage+1]) stages.push(guest[stage]);
    return false;
  });
  return stages;
}

// GetDead(1), GetDeadCount and GetPCMiscStat(5) on the 1.0.228 layout.
// Keep the raw actor states so dying (1) and dead (2) remain distinct.
export function pitActors(rt) {
  const {view}=rt,word=p=>view.getUint32(p,true);
  const rats=[0x37e42,0x37e41].map(id=>cellReference(rt,id));
  const base=rats[0] && word(rats[0]+28),world=word(0xad51b0),player=word(0xad51d4);
  if (!world || !player || !base || word(base+12)!==0x4e870 ||
      rats.some(p=>!p || word(p+28)!==base || word(word(p)+0x198)!==0x5d8470))
    throw Error('invalid pit actors');
  const row=find(view,world+0x8c,node=>word(node) && word(word(node))===base);
  return {states:rats.map(p=>word(p+0xb0)),deadCount:row?view.getInt16(word(row)+4,true):0,
    kills:word(player+0x66c)};
}

// GetEquipped -> 0047F5E0(item,0) -> 0041D4A0(0). The first matching
// change contains a linked list of instances, each with its own worn bits.
export function playerEquipped(rt,item) {
  const {view,guest}=rt,word=p=>view.getUint32(p,true);
  const player=word(0xad51d4);
  if (!item || !player) throw Error('missing player or item');
  const entry=changedItem(rt,player,item);
  const node=entry && find(view,word(entry),p=>!word(p) || (guest[word(p)+11]&0x18));
  return !!(node && word(node));
}

export const baseWeapon=(rt,actor,id)=>baseItem(rt,actor,id,0x21);
// The 1.0.228 form table at 00AB25BC maps KEYM to type 0x27.
export const baseKey=(rt,actor,id)=>baseItem(rt,actor,id,0x27);

function baseItem({view,guest},actor,id,type) {
  const word=p=>view.getUint32(p,true),base=actor && word(actor+0x1c);
  if (!base || ![0x23,0x24].includes(guest[base+4])) throw Error('invalid actor container');
  const row=find(view,base+0x4c,p=>{
    const form=word(p) && word(word(p)+4);
    return form && guest[form+4]===type && word(form+12)===id;
  });
  return row?word(word(row)+4):0;
}
