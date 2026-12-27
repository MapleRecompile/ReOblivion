// Keep both copies until the end of the short run. Never serialize the
// measured Present calls on mapAsync or count an identical image twice.
export function compareFrames(words,rows,pixels) {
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
      if (i && ((v^words[j-2*pixels])&0xffffff)) changed++;
      bins[((v>>>12)&0xf00)|((v>>>8)&0xf0)|((v>>>4)&15)]++;
    }
    const colorBins=bins.filter(x=>x>0).length,largestBin=Math.max(...bins);
    if (!visible || colorBins<=1 || largestBin>=pixels-1000) throw Error('blank scene '+i);
    Object.assign(rows[i],{checked:pixels,visible,colorBins,largestBin,changed:i?changed:null});
  }
}

export function sceneSequence(device,count) {
  if (!Number.isInteger(count) || count<2 || count>24) throw RangeError('scene frames');
  const rows=[],pixels=640*480,bytes=pixels*4;
  const buffer=device.createBuffer({size:2*count*bytes,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  return {
    capture(images,sample) {
      if (rows.length>=count || images.length!==2) throw Error('unexpected scene swap');
      const enc=device.createCommandEncoder();
      images.forEach((texture,i)=>enc.copyTextureToBuffer({texture},
        {buffer,offset:(2*rows.length+i)*bytes,bytesPerRow:2560},[640,480]));
      device.queue.submit([enc.finish()]);
      rows.push(sample);
    },
    returned(event) {
      if (!event.handled || event.eax!==0 || event.symbol!=='@com!IDirect3DDevice9#17.Present' ||
          event.next!==0x6d22f1) throw Error('scene Present did not return '+JSON.stringify(event));
      rows.at(-1).returnPC=event.next;
      return rows.length===count;
    },
    async finish() {
      if (rows.length!==count || rows.some(r=>!r.returnPC)) throw Error('incomplete scene capture');
      const start=performance.now();
      await buffer.mapAsync(GPUMapMode.READ);
      const drainUs=Math.round((performance.now()-start)*1000);
      try {compareFrames(new Uint32Array(buffer.getMappedRange()),rows,pixels);}
      finally {buffer.unmap();}
      return {rows,drainUs};
    },
    close(){buffer.destroy();}
  };
}
