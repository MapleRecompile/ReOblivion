// Only code addresses and read-only table coordinates may leave the guest.
// A return PC can survive a tail jump. Treat it as a hint, not a caller.
export const inCode=p=>Number.isInteger(p) && p>=0x401000 && p<0x9ea142;
export const inTable=(p,offset)=>Number.isInteger(p) && p>=0x9eb000 && !(p%4) &&
  Number.isInteger(offset) && offset>=0 && offset<2048 && !(offset%4) && p+offset+4<=0xaa15d6;

export function indirectHints({view,registers},{pc,esp}) {
  if (!inCode(pc) || registers[4]!==esp) return {};
  const read=p=>p>=65536 && p+4<=view.byteLength?view.getUint32(p,true):0;
  const hints={},ret=read(esp);
  if (inCode(ret)) hints.returnPC=ret;
  const seen=new Set(),candidates=[];
  // Cover both an object receiver and a register holding the vptr itself.
  for (const i of [1,0,2,6,7,3,5]) {
    for (const base of [read(registers[i]),registers[i]]) {
      if (seen.has(base) || !inTable(base,0)) continue;
      seen.add(base);
      for (let offset=0;inTable(base,offset);offset+=4) {
        const target=read(base+offset);
        if (!inCode(target)) break;
        if (target===pc) candidates.push({base,offset});
        if (candidates.length===4) return {...hints,candidates};
      }
    }
  }
  if (candidates.length) hints.candidates=candidates;
  return hints;
}
