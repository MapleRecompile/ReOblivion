// Inspect a suspended guest. Scan for TileMenu roots once and
// require reciprocal ownership before interpreting subclass fields.
const layouts=new Map([
  [0xa284c4,[1004,[1,2,3,4,5,6,7,14,8,91,16,18,20]]],
  [0xa28a9c,[1007,[]]],
  [0xa2952c,[1001,[1,2,3,4,5,6,7,8,9,10,11,12,13]]],
  [0xa282e4,[1020,[1,2,3,4,5,6,7,8,10]]],
  [0xa29694,[1015,[2,5,6,7,8,9]]],
  [0xa291a4,[1044,[2,null,3,4,5,6,7,8]]]
]);

export function menuSnapshot(guest,pools,withRoot=false) {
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
      if (!layout) continue;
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
