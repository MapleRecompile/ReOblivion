// Only advance from a randomly selected, already retired head. The next
// random gap begins after the observations, never inside a followed path.
// Each block owns four bins: taken, fallthrough, no budget, interrupted.
export function followBranches(chains) {
  const heads=new Map();
  for (const [i,chain] of chains.entries()) {
    if (!chain.length || chain.length>8 || heads.has(chain[0][0])) throw Error('invalid branch chain');
    heads.set(chain[0][0],{chain,i});
  }
  return (driver,record)=>(pc,left)=>{
    const head=heads.get(pc);
    if (!head) return;
    const {chain,i}=head;
    let used=0;
    for (const [j,[addr,a,b]] of chain.entries()) {
      const base=32*i+4*j;
      if (j) {
        if (used===left) {record(base+2);break;}
        const status=driver.run(1);
        if (status) {record(base+3);return {used,status};}
        if ((driver.last()>>>0)!==addr) throw Error('unexpected retired branch');
        used++;
      }
      const next=driver.pc()>>>0;
      if (next!==a && next!==b) throw Error('unexpected branch successor');
      record(base+Number(next!==a));
      if (next!==chain[j+1]?.[0]) break;
    }
    return {used,status:0};
  };
}
