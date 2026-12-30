// Disposable WebGPU worker only. Observe dynamic state without retaining
// passes or resources across Present. Count attempts separately from calls
// so the same probe can verify an optimized path.
export function drawStates() {
  let pass,pipeline,group,vs,ps,reference,scissor,before;
  const rows=[];
  const counts={bindRepeats:0,stencilRepeats:0,scissorRepeats:0,
    bindCalls:0,stencilCalls:0,scissorCalls:0,stencilRequests:0,scissorRequests:0,
    pipelines:0,bufferWrites:0,bufferBytes:0};
  function draw(open,row,offsets,packet,target) {
    if (!before || rows.length===44) return;
    if (pass!==open.pass) {
      pass=open.pass;
      group=scissor=undefined;
      reference=0;
    }
    if (group===row.group && pipeline===row.pipeline && vs===offsets[0] && ps===offsets[1])
      counts.bindRepeats++;
    group=row.group;
    pipeline=row.pipeline;
    [vs,ps]=offsets;
    if (packet.stencil) {
      counts.stencilRequests++;
      if (reference===packet.stencil.reference) counts.stencilRepeats++;
      reference=packet.stencil.reference;
    }
    const rect=packet.scissor;
    if (rect || scissor) {
      counts.scissorRequests++;
      // The original encoder also requested an explicit reset after a
      // full-size rectangle. Compare effective state across that reset.
      const extent=packet.color??target;
      const full=[0,0,extent?.width,extent?.height];
      const old=scissor??full;
      if ((rect??full).every((n,i)=>n===old[i])) counts.scissorRepeats++;
    }
    scissor=rect?[...rect]:undefined;
  }
  function mark(n,target) {
    if (!Number.isFinite(n) || n<0 || rows.length===44) return;
    if (n!==rows.length+Number(!!before)) throw Error('non-consecutive GPU measurement');
    const {translations}=target.shaders.stats();
    const stats={...target.programStats(),...counts,translations};
    if (before) rows.push(Object.fromEntries(Object.entries(stats).map(([k,v])=>[k,v-before[k]])));
    before=stats;
    pass=group=pipeline=undefined;
  }
  return {counts,draw,mark,rows};
}
