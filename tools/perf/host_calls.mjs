// Sample the runtime's existing counters only at phase boundaries. Do not
// instrument every guest block. Frequency does not measure time in handlers.
export function hostCalls(before,after) {
  const changes=[];
  let total=0;
  for (const name of new Set([...Object.keys(before),...Object.keys(after)])) {
    const count=(after[name]??0)-(before[name]??0);
    if (!Number.isSafeInteger(count) || count<0) throw RangeError('invalid call delta for '+name);
    if (count) {
      changes.push({name,count});
      total+=count;
    }
  }
  changes.sort((a,b)=>b.count-a.count || a.name.localeCompare(b.name,'en'));
  const top=changes.slice(0,12);
  return {total,distinct:changes.length,top,other:total-top.reduce((n,x)=>n+x.count,0)};
}
