// Keep both copies until the end of a short run. For longer input routes,
// retain only the previous RGB image across readback batches.
export function compareFrames(words,rows,pixels,previous) {
  if (words.length!==2*pixels*rows.length) throw Error('scene capture length');
  const bins=new Uint32Array(4096);
  for (let i=0;i<rows.length;i++) {
    const base=2*i*pixels;
    let visible=0,changed=0;
    bins.fill(0);
    for (let j=base;j<base+pixels;j++) {
      const v=words[j];
      if (v!==words[j+pixels]) throw Error('scene swap mismatch '+i+' at '+(j-base));
      if (v&0xffffff) visible++;
      if ((i || previous) && ((v^(i?words[j-2*pixels]:previous[j]))&0xffffff)) changed++;
      bins[((v>>>12)&0xf00)|((v>>>8)&0xf0)|((v>>>4)&15)]++;
    }
    const colorBins=bins.filter(x=>x>0).length,largestBin=Math.max(...bins);
    if (!visible || colorBins<=1 || largestBin>=pixels-1000) throw Error('blank scene '+JSON.stringify({i,...rows[i],visible,colorBins,largestBin}));
    Object.assign(rows[i],{checked:pixels,visible,colorBins,largestBin,changed:i || previous?changed:null});
  }
}

export function sceneSequence(device,count,batch=Math.min(count,24),endpointsOnly=false,first=1,
                              extent={width:640,height:480}) {
  if (!Number.isInteger(first) || first<1 || first>=count || (first!==1 && !endpointsOnly) ||
      !Number.isInteger(count) || count<2 || count>(endpointsOnly?8240:120) ||
      !Number.isInteger(batch) || batch<1 || batch>Math.min(count,24)) throw RangeError('scene frames');
  const {width,height}=extent;
  if (!Number.isInteger(width) || !Number.isInteger(height) || width<1 || height<1 ||
      width>1920 || height>1080 || width*height<=1000) throw RangeError('scene extent');
  // WebGPU copies require a 256-byte pitch. Keep both surfaces under
  // the previous readback budget even at 1080p; strip row padding below.
  const pitch=Math.ceil(width/64)*64,bytes=pitch*height*4;
  const rows=[],pending=[],pixels=width*height;
  batch=endpointsOnly?2:Math.min(batch,Math.floor(2*24*640*480*4/(2*bytes)));
  const buffer=device.createBuffer({size:2*batch*bytes,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  let previous,drainUs=0,mapping=false,hasIntermediate=false;
  async function drain() {
    const size=pending.length;
    if (!size || mapping || !rows.at(-1).returnPC) throw Error('invalid readback boundary');
    mapping=true;
    const start=performance.now();
    await buffer.mapAsync(GPUMapMode.READ);
    drainUs+=Math.round((performance.now()-start)*1000);
    try {
      const mapped=new Uint32Array(buffer.getMappedRange(),0,2*size*pitch*height);
      let words=mapped;
      if (pitch!==width) {
        words=new Uint32Array(2*size*pixels);
        for (let y=0;y<2*size*height;y++) words.set(mapped.subarray(y*pitch,y*pitch+width),y*width);
      }
      compareFrames(words,pending,pixels,previous);
      if (rows.length<count) previous=words.slice(-pixels);
      pending.length=0;
    } finally {buffer.unmap();mapping=false;}
  }
  return {
    capture(images,sample,last=false,checkpoint=false) {
      if (mapping || rows.length>=count || pending.length>=batch || images.length!==2 ||
          rows.length && !rows.at(-1).returnPC) throw Error('unexpected scene swap');
      if (images.some(t=>(t.width!==undefined && t.width!==width) ||
                         (t.height!==undefined && t.height!==height)))
        throw Error('scene texture size mismatch');
      if (last) {
        if (!endpointsOnly || rows.length<first) throw Error('invalid final endpoint');
        count=rows.length+1;
      }
      rows.push(sample);
      if (rows.length<first) return;
      if (endpointsOnly && rows.length!==first && rows.length!==count) {
        if (!checkpoint) return;
        hasIntermediate=true;
      }
      const enc=device.createCommandEncoder();
      images.forEach((texture,i)=>enc.copyTextureToBuffer({texture},
        {buffer,offset:(2*pending.length+i)*bytes,bytesPerRow:pitch*4},[width,height]));
      device.queue.submit([enc.finish()]);
      pending.push(sample);
    },
    returned(event,stopHere=false) {
      if (!rows.length || rows.at(-1).returnPC || !event.handled || event.eax!==0 || event.symbol!=='@com!IDirect3DDevice9#17.Present' ||
          event.next!==0x6d22f1) throw Error('scene Present did not return '+JSON.stringify(event));
      rows.at(-1).returnPC=event.next;
      if (stopHere && endpointsOnly) throw Error('unexpected timing cutoff');
      if (stopHere) count=rows.length;
      return rows.length===count;
    },
    flushIfFull() {
      if (pending.length===batch && rows.length<count) return drain();
    },
    async finish() {
      if (rows.length!==count || rows.some(r=>!r.returnPC)) throw Error('incomplete scene capture');
      await drain();
      return {rows,drainUs,...(endpointsOnly && !hasIntermediate?{endpointsOnly:true}:{})};
    },
    close(){buffer.destroy();}
  };
}
