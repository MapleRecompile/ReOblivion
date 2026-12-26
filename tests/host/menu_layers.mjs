// Capture the actual color attachment around selected guest draws. Slots 0
// and 1 hold the final swap pair. Only keep aggregate pixel counts and bounds.
const pixels=640*480;
export function difference(data,a,b) {
  let count=0,left=640,right=-1,top=480,bottom=-1;
  for (let i=0;i<pixels;i++) {
    if (!((data[a*pixels+i]^data[b*pixels+i])&0xffffff)) continue;
    const x=i%640,y=Math.floor(i/640);
    count++;
    left=Math.min(left,x);
    right=Math.max(right,x);
    top=Math.min(top,y);
    bottom=y;
  }
  if (!count) throw Error('invisible guest layer '+a);
  return [left,top,right,bottom,count];
}

export function menuLayers(device,target) {
  const pointers=[],labels=[];
  const samples=[20,60,100];
  let cursor;
  function copy(out,slot) {
    const enc=device.createCommandEncoder();
    enc.copyTextureToBuffer({texture:target.colorTexture()},
      {buffer:out,offset:slot*pixels*4,bytesPerRow:2560},[640,480]);
    device.queue.submit([enc.finish()]);
  }
  return {
    slots:10,
    before(out,frame,index,packet) {
      if (!samples.includes(frame)) return;
      const {width,height,format}=packet.image?.layout??{};
      if (index===18) {
        if (packet.primitives!==2 || packet.colored || width!==32 || height!==32 || format!==21)
          throw Error('unexpected cursor draw');
        cursor=[packet.world[12],packet.world[14]];
        copy(out,9);
      }
      if (frame!==20 || (index!==6 && (index<13 || index>17))) return;
      const glyphs=index===6?7:[4,3,4,7,7][index-13];
      if (!packet.colored || packet.primitives!==2*glyphs ||
          width!==(index===6?256:512) || height!==width || format!==21)
        throw Error('unexpected font draw '+index);
      copy(out,index===6?2:index-9);
    },
    after(out,frame,index) {
      if (frame===20 && index===6) copy(out,3);
    },
    check(data,frame,draws,rt) {
      if (!samples.includes(frame)) return;
      if (draws!==19 || !cursor) throw Error('missing cursor draw');
      if (frame===20) {
        for (const i of [2,4,5,6,7,8]) labels.push(difference(data,i,i+1));
      }
      const box=difference(data,9,0);
      const [x,y]=cursor;
      const dx=frame===60?64:0,dy=frame===60?-36:0;
      const [left,top]=pointers[0]??box;
      if (Math.abs(x-2*dx)>.01 || Math.abs(y+2*dy)>.01 ||
          Math.abs(box[0]-left-dx)>1 || Math.abs(box[1]-top-dy)>1)
        throw Error('cursor movement '+JSON.stringify({frame,x,y,box,left,top}));
      pointers.push(box);
      cursor=null;
      if (frame!==100) rt.receiveInput({type:'mousemove',dx:frame===20?64:-64,dy:frame===20?-36:36});
    },
    result:{pointers,labels}
  };
}
