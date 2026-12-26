// Browser diagnostic only. Keep the native menu traversal and drawing intact.
import {unavailableGraph} from '../../tools/graph_fixture.mjs';
import {menuSnapshot} from '../../tools/hud_snapshot.mjs';

export function menuFrame(w,layout,device,canvas,target,createTexture,mount) {
  const graph=unavailableGraph(new Uint8Array(w.memory.buffer,w.guest(),w.capacity()),layout);
  const result={},extra=new Map();
  let tracking=false;
  const tracked={...mount,async readAt(h,pos,size) {
    const name=mount.info(h).path;
    const data=await mount.readAt(h,pos,size);
    if (tracking && data.length && /\.bsa$/i.test(name)) {
      if (!extra.has(name)) extra.set(name,new Set());
      const pages=extra.get(name);
      for (let i=Math.floor(pos/65536);i<Math.ceil((pos+data.length)/65536);i++) pages.add(i);
    }
    return data;
  }};
  async function run(rt) {
    tracking=true;
    // The earlier hook verifies a fixed set of startup uploads only.
    target.createTexture=createTexture;
    const {present,clear,drawIndexed}=target;
    const pixels=640*480,bytes=pixels*4;
    const out=device.createBuffer({size:2*bytes,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    let clears=0,captured=false,draws=0,presents=0,scissored=0;
    const history=[];
    target.clear=(...args)=>{
      const status=clear(...args);
      if (!status && args[0]===7 && !args[4]) clears++;
      return status;
    };
    target.drawIndexed=packet=>{
      const status=drawIndexed(packet);
      if (!status) {
        draws++;
        if (packet.scissor) scissored++;
      }
      return status;
    };
    target.present=()=>{
      const status=present();
      if (status) return status;
      presents++;
      history.push([presents,draws,clears]);
      if (!draws || !clears) { draws=0; return 0; }
      // A packed install may have no loose music files. Detect the menu
      // via its own bound tile tree, independently of media requests.
      const {startVA,endVA}=layout.regions.heap;
      const menus=menuSnapshot(rt.guest,[{base:Number(startVA),size:Number(endVA)-Number(startVA)}]);
      const main=menus.find(m=>m.menuId===1044);
      if (main?.bound.join()!=='2,3,4,5,6,7,8') { draws=0; return 0; }
      result.bound=main.bound;
      const enc=device.createCommandEncoder();
      const images=[target.colorTexture(),canvas.getContext('webgpu').getCurrentTexture()];
      images.forEach((texture,i)=>enc.copyTextureToBuffer({texture},
        {buffer:out,offset:i*bytes,bytesPerRow:2560},[640,480]));
      device.queue.submit([enc.finish()]);
      // Stop on this exact call. A further host slice could advance a
      // second presentation or dispatch another thread before readback.
      captured=true;
      return {pending:'menu frame captured'};
    };
    try {
      for (let i=0;i<45000 && !captured && presents<240;i++) {
        const stop=rt.run({limit:2048,blockBudget:65536});
        if (captured && stop.reason==='menu frame captured') break;
        if (stop.reason==='io') await stop.ready;
        else if (!['budget','call-budget'].includes(stop.reason))
          throw Error('menu '+stop.reason+' @'+stop.pc.toString(16)+' '+stop.symbol+' presents='+presents+' draws='+draws+' history='+JSON.stringify(history.slice(-6)));
      }
      if (!captured) throw Error('missing menu Present '+presents+' draws='+draws);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint32Array(out.getMappedRange());
      // Count 4-bit RGB bins, ignoring alpha and low-bit noise.
      const colors=new Uint32Array(4096);
      let visible=0;
      for (let i=0;i<pixels;i++) {
        if (data[i]!==data[i+pixels]) throw Error('menu swap mismatch '+i);
        const pixel=data[i];
        if (pixel&0xffffff) visible++;
        colors[((pixel>>>12)&0xf00)|((pixel>>>8)&0xf0)|((pixel>>>4)&0xf)]++;
      }
      out.unmap();
      Object.assign(result,{presents,clears,draws,scissored,visible,checked:pixels,
        colorBins:colors.filter(n=>n>0).length,largestBin:Math.max(...colors),
        graphUnavailable:graph.events.length,
        pages:Object.fromEntries([...extra].map(([k,v])=>[k,[...v].sort((a,b)=>a-b)]))});
    } finally {
      Object.assign(target,{present,clear,drawIndexed});
      out.destroy();
    }
  }
  return {provider:graph.provider,run,result,mount:tracked};
}
