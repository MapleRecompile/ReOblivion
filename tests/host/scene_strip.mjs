// Observe the original device submission in order. The copies are read-only:
// neither the guest color target nor the shared depth surface is replaced.
export function sceneStrip(device,target,throughList=false,throughPass=false,drawCount=0) {
  let pixels=640*480,bytes=pixels*4;
  const mainCount=Math.min(527,drawCount);
  let main,screen,back;
  const trailingFixed=[];
  const out=device.createBuffer({size:2*bytes,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  const draw=target.drawProgrammable;
  const sequence=[];
  const batch=()=>({draws:0,primitives:0,lists:0,alphaDraws:0,retries:0});
  let tail=batch(),firstPass;
  const programs=new Map();
  async function digest(words) {
    const data=await crypto.subtle.digest('SHA-256',words);
    return Array.from(new Uint8Array(data),b=>b.toString(16).padStart(2,'0')).join('');
  }
  let surface,depth,fixed=0,clear=0,retries=0,submitted=false,packet;
  function copy(offset) {
    target.flush?.();
    const enc=device.createCommandEncoder();
    enc.copyTextureToBuffer({texture:surface.texture,mipLevel:surface.mip},
      {buffer:out,offset,bytesPerRow:surface.width*4},[surface.width,surface.height]);
    device.queue.submit([enc.finish()]);
  }
  function check(color) {
    if (!surface || color?.texture!==surface.texture || color.mip!==surface.mip ||
        depth!==target.depthView()) throw Error('changed scene attachments');
  }
  target.drawProgrammable=function(p) {
    if (back) {
      if (submitted || p.color || p.depth!==false || p.write || p.strip || p.stride!==20 ||
          p.indexSize!==2 || p.primitives!==2 || p.images.map(i=>i.s.index).join()!=='0,1' ||
          p.viewport.join()!=='0,0,640,480,0,1' || target.colorTexture()!==surface.texture)
        throw Error('unexpected back buffer composite');
      if (!back.retries) copy(0);
      const status=draw.call(target,p);
      if (status?.pending==='io') back.retries++;
      if (status===0) {
        packet=p;
        submitted=true;
        copy(bytes);
      }
      return status;
    }
    if (screen && p.color?.texture!==surface.texture) {
      if (submitted || screen.retries || !screen.passes.length || p.color?.width!==256 ||
          p.color.height!==256 || p.color.mip || p.color.texture.format!=='bgra8unorm')
        throw Error('unexpected screen quad target');
      surface=p.color;
    }
    check(p.color);
    if (main) {
      if (!screen || submitted || p.depth!==false || p.write || p.strip || p.stride!==20 ||
          p.indexSize!==2 || p.primitives!==2 || p.images.length!==1 || p.images[0].s.index!==0 ||
          p.viewport.join()!=='0,0,256,256,0,1') throw Error('unexpected screen quad');
      if (!screen.retries) copy(0);
      const status=draw.call(target,p);
      if (status?.pending==='io') screen.retries++;
      if (status===0) {
        packet=p;
        submitted=true;
        copy(bytes);
      }
      return status;
    }
    const i=sequence.length;
    if (i===5) {
      const number=firstPass?44+tail.draws:6+tail.draws;
      const samplers=number<66?'0,1,4':p.ps.result.reflection.samplers.map(s=>s.index).join();
      if (submitted || fixed!==1 || !throughPass || (p.stride!==72 && !(number>=66 && p.stride===88)) ||
          p.indexSize!==2 || !p.primitives || p.images.map(i=>i.s.index).join()!==samplers)
        throw Error('unexpected scene pass draw '+JSON.stringify([number,p.stride,p.primitives,p.indexSize]));
      if (!tail.draws && !tail.retries) copy(0);
      const status=draw.call(target,p);
      if (status?.pending==='io') tail.retries++;
      if (status===0) {
        packet=p;
        tail.draws++;
        tail.primitives+=p.primitives;
        if (!p.strip) tail.lists++;
        if (p.alphaTest) tail.alphaDraws++;
        submitted=true;
        if (firstPass) {
          let stage=programs.get(p.vs);
          if (!stage) programs.set(p.vs,stage=new Map());
          if (!stage.has(p.ps)) stage.set(p.ps,{draws:0,primitives:0,first:43+tail.draws,stride:p.stride});
          if (stage.get(p.ps).stride!==p.stride) throw Error('unexpected layout change');
          const row=stage.get(p.ps);
          row.draws++;
          row.primitives+=p.primitives;
          if (p.mask&8) row.alphaWrites=(row.alphaWrites??0)+1;
          for (const item of p.images) if (item.image===null) {
            const unbound=row.unbound??={};
            const key=item.s.type+'/'+item.s.index;
            unbound[key]=(unbound[key]??0)+1;
          }
          if (p.blend) {
            row.blended=(row.blended??0)+1;
            row.firstBlend??={...p.blend,base:p.base,write:p.write,mask:p.mask,primitives:p.primitives,draw:number};
          }
          if (p.compare!==4) {
            const depth=row.depthTests??={};
            depth[p.compare]=(depth[p.compare]??0)+1;
          }
        }
        if (tail.draws===(firstPass?mainCount-43:38)) copy(bytes);
      }
      return status;
    }
    if (submitted || fixed!==1 || p.stride!==72 || p.indexSize!==2 ||
        p.primitives!==[109,24,670,106,1720][i] || p.strip!==(i<4) ||
        (!i && p.alphaTest) || (i===1 && (p.alphaTest?.func!==5 || p.alphaTest.reference!==100)) ||
        p.base || p.offset || p.start || p.images.map(i=>i.s.index).join()!=='0,1,4')
      throw Error('unexpected scene draw '+i+' '+JSON.stringify([p.stride,p.primitives,p.images.map(i=>i.s.index),p.alphaTest]));
    if (!retries) copy(0);
    const status=draw.call(target,p);
    if (status?.pending==='io') retries++;
    if (status===0) {
      packet=p;
      submitted=true;
      copy(bytes);
    }
    return status;
  };
  return {
    clear(flags,argb,z,stencil,color) {
      if (!color) {
        if (!screen) return;
        if (back && flags===6 && z===1 && !stencil) return;
        if (back || flags!==1 || screen.passes.length!==3 || argb!==0x121b1b)
          throw Error('unexpected back buffer clear');
        surface={texture:target.colorTexture(),mip:0,width:640,height:480};
        clear=(argb|0xff000000)>>>0;
        pixels=surface.width*surface.height;
        bytes=pixels*4;
        back={clear,retries:0};
        return;
      }
      if (main) {
        if (screen || flags!==1 || color.width!==256 || color.height!==256 || color.mip ||
            color.texture===surface.texture || color.texture.format!=='bgra8unorm')
          throw Error('unexpected screen target');
        screen={width:color.width,height:color.height,clear:argb,retries:0,trailingFixed,passes:[]};
        surface=color;
        clear=argb;
        pixels=color.width*color.height;
        bytes=pixels*4;
        return;
      }
      if (sequence.length || flags!==7 || z!==1 || stencil || color.width!==640 || color.height!==480 ||
          color.mip || color.texture.format!=='bgra8unorm') throw Error('unexpected scene clear');
      surface=color;
      clear=argb;
      fixed=0;
      depth=target.depthView();
    },
    fixed(p) {
      if (!p.color) return;
      check(p.color);
      if (main && !screen) {
        trailingFixed.push({primitives:p.primitives,strip:p.strip});
        return;
      }
      if (p.primitives!==38 || !p.strip) throw Error('unexpected scene fixed strip');
      fixed++;
    },
    get stepping(){return sequence.length>0 || retries>0;},
    get submitted(){return submitted;},
    async finish(event) {
      if (!event.handled || event.symbol!=='@com!IDirect3DDevice9#82.DrawIndexedPrimitive' ||
          event.next!==(packet.stride===88?0x6cc1f8:0x6cbf2a) || event.eax!==0 || (!sequence.length && !retries))
        throw Error('scene call did not return '+JSON.stringify(event));
      if (!main && sequence.length===5 && tail.draws<(firstPass?mainCount-43:38)) {
        submitted=false;
        return null;
      }
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint32Array(out.getMappedRange());
      let prior=0,changed=0,alphaChanges=0;
      for (let i=0;i<pixels;i++) {
        if (data[i]!==clear) prior++;
        if (data[i]!==data[i+pixels]) changed++;
        if ((data[i]^data[i+pixels])>>>24) alphaChanges++;
      }
      out.unmap();
      if (back) {
        submitted=false;
        delete screen.retries;
        Object.assign(back,{prior,changed,alphaChanges,returnPC:event.next,depth:packet.depth,
          mask:packet.mask,stride:packet.stride,primitives:packet.primitives,
          inputs:packet.images.map(({image:{layout:l}})=>[l.format,l.width,l.height]),
          vs:await digest(packet.vs.words),ps:await digest(packet.ps.words)});
        return {...main,screen,back,programStats:target.programStats?.()};
      }
      if (screen) {
        const image=packet.images[0].image;
        screen.passes.push({prior,changed,alphaChanges,returnPC:event.next,depth:packet.depth,retries:screen.retries,
          mask:packet.mask,stride:packet.stride,primitives:packet.primitives,
          input:[image.layout.format,image.layout.width,image.layout.height],
          vs:await digest(packet.vs.words),ps:await digest(packet.ps.words)});
        if (screen.passes.length===drawCount-mainCount) {
          delete screen.retries;
          return {...main,screen,programStats:target.programStats?.()};
        }
        screen.retries=0;
        submitted=false;
        return null;
      }
      if (sequence.length===5) {
        const row={...tail,prior,changed,alphaChanges};
        if (firstPass) {
          row.programs=[];
          for (const [vs,stage] of programs) for (const [ps,counts] of stage)
            row.programs.push({...counts,vs:await digest(vs.words),ps:await digest(ps.words)});
          const result={...firstPass,extra:row,programStats:target.programStats?.()};
          if (drawCount===mainCount) return result;
          main=result;
          submitted=false;
          return null;
        }
        firstPass={...sequence[0],following:sequence.slice(1),tail:row};
        if (!drawCount) return firstPass;
        tail=batch();
        submitted=false;
        return null;
      }
      const result={prior,changed,alphaChanges,clear,fixed,retries,primitives:packet.primitives,
        stride:packet.stride,indexSize:packet.indexSize,returnPC:event.next,
        textures:packet.images.map(({image,s})=>[s.index,image.layout.format,image.layout.width,image.layout.height])};
      if (!throughList) return result;
      sequence.push({...result,strip:packet.strip,alphaTest:packet.alphaTest});
      if (sequence.length===5 && !throughPass) return {...sequence[0],following:sequence.slice(1)};
      retries=0;
      submitted=false;
      return null;
    },
    close(){target.drawProgrammable=draw;out.destroy();}
  };
}
