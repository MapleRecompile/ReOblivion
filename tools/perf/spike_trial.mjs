// Only the private burst experiment uses this driver. Both kernels receive
// the actual budget; switching happens between completed driver calls.
export function burstFrames(driver,w,reverse=false,clock=()=>performance.now()) {
  const normal=driver.run,pattern=reverse?'BAABABBA':'ABBABAAB';
  if(typeof w.run!=='function'||typeof w.run_prefix!=='function'||w.run===w.run_prefix)
    throw Error('two distinct kernels required');
  const kernels={A:w.run_prefix,B:w.run};
  const threshold=80000,width=512;
  let rows=[],bursts=[],entries=0,priorWait=0,priorPark=0;
  let run=kernels[pattern[0]],begin,groups;
  driver.run=n=>{
    if(++entries>threshold && (entries-threshold-1)%width===0) {
      const now=clock();
      if(groups) {
        if(groups.length>=2048) throw Error('burst exceeds probe bound');
        groups.push(Math.round((now-begin)*1000));
      } else groups=[];
      begin=now;
      run=kernels[pattern[groups.length%8]];
    }
    return run(n);
  };
  return {
    record(ms,draws,wait,parked) {
      if(!entries || !(ms>0) || !draws || wait<priorWait || parked<priorPark)
        throw Error('incomplete burst frame');
      // No closing timestamp for the partial batch at Present.
      if(groups) bursts.push({index:rows.length,groups});
      rows.push([Math.round(ms*1000),entries,draws,Math.round((wait-priorWait)*1000),
                 Math.round((parked-priorPark)*1000)]);
      priorWait=wait;
      priorPark=parked;
      entries=0;
      groups=undefined;
      run=kernels[pattern[rows.length%8]];
    },
    take(){
      const result={pattern,rows,bursts,threshold,width};
      rows=[];
      bursts=[];
      priorWait=priorPark=0;
      run=kernels[pattern[0]];
      return result;
    },
    restore(){driver.run=normal;}
  };
}
