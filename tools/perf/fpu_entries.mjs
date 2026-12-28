// Installed on ordinaryBlocks' private base, never on the scheduler's driver.
// Only a geometrically selected gap uses sampleEntry. Unselected tails run whole.
export function fpuTrace(pcs) {
  const index=new Map(pcs.map((pc,i)=>[pc,i+1]));
  return (driver,record)=>{
    const cpu=new DataView(driver.memory.buffer,driver.regs(),driver.cpu_bytes());
    let pending;
    driver.sampleEntry=n=>{
      if (n>1) {
        const status=driver.run(n-1);
        if (status) return status;
      }
      const pc=driver.pc()>>>0;
      const id=index.get(pc);
      const top=id?cpu.getUint32(208,true):0;
      const cw=id?cpu.getUint16(212,true):0;
      const status=driver.run(1);
      if (status) return status;
      if ((driver.last()>>>0)!==pc || top>7) throw Error('invalid x87 sample');
      pending=id?id*524288+top*65536+cw:0;
      return 0;
    };
    return ()=>{
      if (pending===undefined) throw Error('missing x87 entry');
      record(pending);
      pending=undefined;
    };
  };
}
