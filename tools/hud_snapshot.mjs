// Offline only, after the final stop. Do not poll the guest heap per frame.
// Keep just reciprocal TileMenu/HUDMainMenu links in the requested memory ranges.
export function hudSnapshot(guest,pools) {
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const get=p=>mem.getUint32(p,true);
  const valid=(p,size)=>p>=0x10000 && p+size<=guest.length && !(p&3);
  const matches=new Map();
  const ids=[1,2,3,4,5,6,7,14,8,91,16,18,20];
  for (const {base,size} of pools) {
    if (!valid(base,size) || size<0x5c) continue;
    const pool=new Uint32Array(guest.buffer,guest.byteOffset+base,Math.floor(size/4));
    for (let i=pool.indexOf(0xa284c4);i>=0;i=pool.indexOf(0xa284c4,i+1)) {
      const menu=base+i*4,root=pool[i+1];
      if (i+23>pool.length || pool[i+8]!==1004 || !valid(root,0x48) ||
          get(root)!==0xa273ac || get(root+0x44)!==menu) continue;
      const children=new Set(),bound=[];
      for (const [j,id] of ids.entries()) {
        const tile=pool[i+10+j];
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
      matches.set(menu,{menuId:1004,bound});
    }
  }
  return [...matches.values()];
}
