// Only loaded by the private exterior probe. One game device per worker.
let current;
export function timedPass(encoder,descriptor,clear=false) {
  if (!current) return encoder.beginRenderPass(descriptor);
  // A clear-only pass can have no end timestamp on Metal. Keep it in
  // the rendering stream, and explicitly count it outside draw timings.
  if (clear) {current.clears++;return encoder.beginRenderPass(descriptor);}
  const i=current.count++;
  if (i>=1024) return encoder.beginRenderPass(descriptor);
  return encoder.beginRenderPass({...descriptor,timestampWrites:{
    querySet:current.query,beginningOfPassWriteIndex:2*i,endOfPassWriteIndex:2*i+1
  }});
}

export function durations(times,count) {
  let sum=0n,zero=0,peak=0n;
  const spans=[];
  for (let i=0;i<count;i++) {
    const a=times[2*i],b=times[2*i+1];
    if (!a || !b || b<a) return;
    spans.push([a,b]);
    const d=b-a;
    if (!d) zero++;
    if (d>peak) peak=d;
    sum+=d;
  }
  if (!sum) return;
  // Adjacent render passes can overlap on the GPU. Combine intervals
  // before counting observed time covered by at least one pass.
  spans.sort((x,y)=>Number(x[0]-y[0]));
  let covered=0n,hi=0n;
  for (const [a,b] of spans) {
    if (b<=hi) continue;
    covered+=b-(a>hi?a:hi);
    hi=b;
  }
  return [count,zero,Number(sum),Number(hi-spans[0][0]),Number(peak),Number(covered)];
}

export function samplePasses(device,stride=7) {
  if (current || !Number.isSafeInteger(stride) || stride<1) throw Error('GPU probe configuration');
  const supported=device.features.has('timestamp-query');
  const stats={supported,stride,busy:0,overflow:0,invalid:0,rows:[]};
  if (!supported) return {present(){},async finish(){return stats;},close(){}};
  const slots=[],pending=new Set();
  let failure,closed=false;
  function close() {
    current=undefined;
    if (closed) return;
    closed=true;
    for (const s of slots) {
      s.query?.destroy();
      s.resolve?.destroy();
      s.copy?.destroy();
    }
  }
  function start() {
    current=slots.find(s=>!s.busy);
    if (!current) return;
    current.count=0;
    current.clears=0;
  }
  try {
    const size=2048*8,U=GPUBufferUsage;
    for(let i=0;i<8;i++) {
      const s={};
      slots.push(s);
      s.query=device.createQuerySet({type:'timestamp',count:2048});
      s.resolve=device.createBuffer({size,usage:U.QUERY_RESOLVE|U.COPY_SRC});
      s.copy=device.createBuffer({size,usage:U.COPY_DST|U.MAP_READ});
    }
    start();
  } catch(error) {close();throw error;}
  // Never wait for mapAsync in the Present loop. A full ring drops that
  // sample. Resolve only once all command encoders for this frame have
  // been submitted. Readbacks can finish in any order.
  async function read(slot,frame,us) {
    const bytes=slot.count*16;
    const cmd=device.createCommandEncoder();
    cmd.resolveQuerySet(slot.query,0,2*slot.count,slot.resolve,0);
    cmd.copyBufferToBuffer(slot.resolve,0,slot.copy,0,bytes);
    device.queue.submit([cmd.finish()]);
    await slot.copy.mapAsync(GPUMapMode.READ,0,bytes);
    try {
      const times=new BigUint64Array(slot.copy.getMappedRange(0,bytes));
      const row=durations(times,slot.count);
      if (row) stats.rows.push([frame,us,...row,slot.clears]);
      else stats.invalid++;
    } finally {slot.copy.unmap();}
  }
  return {
    present(frame,ms) {
      if (failure) throw failure;
      if (!current && (frame-1)%stride===0) stats.busy++;
      if (current) {
        const slot=current;
        current=undefined;
        if (slot.count>1024) stats.overflow++;
        else if (!slot.count) stats.invalid++;
        else {
          slot.busy=true;
          const task=read(slot,frame,Math.round(ms*1000))
            .catch(error=>{failure=error;})
            .finally(()=>{slot.busy=false;pending.delete(task);});
          pending.add(task);
        }
      }
      if (frame%stride===0) start();
    },
    async finish() {
      await Promise.all(pending);
      if (failure) throw failure;
      stats.rows.sort((a,b)=>a[0]-b[0]);
      return stats;
    },
    close
  };
}
