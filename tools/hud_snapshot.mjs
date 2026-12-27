// Inspect a suspended guest. Scan for TileMenu roots once and
// require reciprocal ownership before interpreting subclass fields.
const layouts=new Map([
  [0xa28a9c,[1007,[]]],
  [0xa284c4,[1004,[1,2,3,4,5,6,7,14,8,91,16,18,20]]],
  [0xa291a4,[1044,[2,null,3,4,5,6,7,8]]],
  [0xa2952c,[1001,[1,2,3,4,5,6,7,8,9,10,11,12,13]]],
  [0xa282e4,[1020,[1,2,3,4,5,6,7,8,10]]],
  [0xa29694,[1015,[2,5,6,7,8,9]]],
  // Each position is a pointer field from +0x28. Nulls are untouched gaps.
  [0xa276f4,[1040,[2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21]]], // Alchemy
  [0xa27b0c,[1008,[11,12,13,14,15]]], // Container
  [0xa27e34,[1009,[1,2,3,4,5,6,7,14,15,8,9,13,12,16]]], // Dialog
  [0xa27ef4,[1043,[1,2,3,31,32,33,34,14,15,36,16,17,18,19,21,22,23]]], // EffectSetting
  [0xa27fdc,[1042,[null,null,null,null,null,2,24,3,5,13,4,6,7,8,9,10,12,11,14,15,16,17,20,22,26,25]]], // Enchantment
  [0xa28794,[1002,[9,10,11,12,13]]], // Inventory
  [0xa28d1c,[1038,[1,2,null,3,4,5,6,7,9]]], // Loadgame
  [0xa28fec,[1022,[9,10,11,12]]], // Magic
  [0xa290cc,[1024,[1,11,12,13,14,15,16,17,18,21]]], // MagicPopup
  [0xa29324,[1023,[9,1,2,3,4,5,11,12,13,23,31,32,41,42,46,47,48,61,62,63]]], // Map
  [0xa298fc,[1046,[6,7,8,9,10,11,12,13,14,15]]], // QuickKeys
  [0xa29ab4,[1036,[1,2,10,20,21,90]]], // RaceSex
  [0xa2a174,[1003,[10,20,30,40,50,31,32,41,42,51,52,60,61]]], // Stats
  [0xa29b8c,[1049,[1,3,4,5,6]]], // Recharge
  [0xa29cf4,[1035,[1,2,16,3,5,7,6,8,11,15,17]]], // Repair
  [0xa29d6c,[1039,[1,2,null,3,4,5,6,7,9]]], // Save
  [0xa29dbc,[1048,[null,null,2,3,6,7,8,9,10,12,11,14,15,20,22,26,25]]], // SigilStone
  [0xa29e7c,[1032,[1,2,3,4,5]]], // Skills
  [0xa29fdc,[1041,[1,6,7,8,9,10,11,12,14,15,2,20]]], // SpellMaking
  [0xa2a054,[1037,[1,3,6,2,4,5,7,8]]], // SpellPurchase
  [0xa2a44c,[1028,[1,2,3,4,6,7,8,9,10,11,12]]] // Training
]);

// The loading screen has no reviewed field list. Yield copies so tests and
// other diagnostics cannot alter the live snapshot interpretation.
export function* menuBindings() {
  for (const [table,[menuId,ids]] of layouts)
    if (ids.length) yield [table,menuId,ids.slice()];
}

export function menuSnapshot(guest,pools,withRoot=false,unreviewed) {
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const get=p=>mem.getUint32(p,true);
  const valid=(p,size)=>p>=0x10000 && p+size<=guest.length && !(p&3);
  const matches=new Map();
  for (const {base,size} of pools) {
    if (!valid(base,size) || size<0x48) continue;
    const pool=new Uint32Array(guest.buffer,guest.byteOffset+base,Math.floor(size/4));
    for (let i=pool.indexOf(0xa273ac);i>=0;i=pool.indexOf(0xa273ac,i+1)) {
      if (i+18>pool.length) break;
      const root=base+i*4,menu=pool[i+17];
      if (!valid(menu,40) || get(menu+4)!==root) continue;
      const layout=layouts.get(get(menu));
      if (!layout) {
        // Candidate identities only, never infer fields from a different class.
        if (unreviewed) unreviewed.set(menu,{table:get(menu),menuId:get(menu+32)});
        continue;
      }
      const [menuId,ids]=layout;
      if (get(menu+32)!==menuId || !valid(menu,40+ids.length*4)) continue;
      const children=new Set(),bound=[];
      for (const [j,id] of ids.entries()) {
        if (id===null) continue;
        const tile=get(menu+40+4*j);
        if (tile===root || children.has(tile)) continue;
        let node=tile;
        for (let n=0;n<64 && valid(node,20);n++) {
          node=get(node+16);
          if (node===root) {
            bound.push(id);
            children.add(tile);
            break;
          }
        }
      }
      matches.set(menu,withRoot?{menuId,bound,root,menu}:{menuId,bound});
    }
  }
  return [...matches.values()];
}

// Find the main menu once, then revalidate only its root and seven parent
// chains on each Present. A replaced owner or missing tile breaks continuity.
export function mainMenuRun(guest,heap) {
  const base=Number(heap.startVA),size=Number(heap.endVA)-base;
  let pinned;
  return ()=>{
    const pools=pinned?[{base:pinned.root,size:0x48}]:[{base,size}];
    const main=menuSnapshot(guest,pools,true).find(row=>row.menuId===1044);
    if (main?.bound.join()!=='2,3,4,5,6,7,8' || (pinned && main.menu!==pinned.menu))
      return null;
    pinned??=main;
    return main.bound;
  };
}

// TES4 1.0.228 keeps live TileMenu pointers in menuId-1001 order.
// Full pool discovery remains available at the final stop. During play,
// missing or inconsistent slots must never resurrect a retired owner.
export function activeMenuSnapshot({guest,view},unreviewed) {
  const table=view.getUint32(0xabee6c,true),count=view.getUint16(0xabee72,true);
  if (count>128 || (count && (table<0x10000 || (table&3) || table+4*count>guest.length)))
    throw Error('invalid live menu table');
  const roots=[];
  for (let i=0;i<count;i++) {
    const root=view.getUint32(table+4*i,true);
    if (!root || (root&3) || root<0x10000 || root+0x48>guest.length) continue;
    const menu=view.getUint32(root+0x44,true);
    if (menu<0x10000 || menu+36>guest.length || view.getUint32(menu+32,true)!==1001+i) continue;
    roots.push({base:root,size:0x48});
  }
  return menuSnapshot(guest,roots,false,unreviewed);
}
