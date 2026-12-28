// Only retain hot-block IDs. ID 0 aggregates every non-hot destination,
// including imports. Do not run or read another instruction at a sample.
export function dynamicTrace(sources,targets) {
  const index=pcs=>new Map(pcs.map((pc,i)=>[pc,i+1]));
  const from=index(sources),to=index(targets),stride=to.size+1;
  return (driver,record)=>pc=>{
    const i=from.get(pc);
    record(i?i*stride+(to.get(driver.pc()>>>0)??0):0);
  };
}
