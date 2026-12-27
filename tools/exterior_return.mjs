import {activationTarget} from './inventory_input.mjs';

// Mirrored XTEL records in the original master. Never hold a guest
// reference across the loading screen, or move the player directly.
const doors=[
  {cell:0x5e3d,id:0xa395,base:0x35a51,x:47031.027,y:82917.633},
  {cell:0x272f2,id:0x4bed7,base:0x4bed6,x:3872,y:2048}
];

export function sewerReturns(count) {
  if (!Number.isInteger(count) || count<1 || count>10) throw RangeError('sewer return count');
  const record={count,doors:[],polls:[],cells:[]};
  let walking=false,previous;
  function present(rt,n,state,rest) {
    const {id,x,y,z,yaw,pitch,menus,playerState,cg,mq,amulet,stages}=state;
    const send=e=>rt.receiveInput(e);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      send({type:down?'keydown':'keyup',code:'KeyW'});
    }
    const current=record.doors.at(-1);
    if (n===current?.down+2) {
      current.up=n;
      send({type:'keyup',code:'Space'});
    }
    const pos={n,id,x,y,z};
    if (id!==previous) {
      record.cells.push(pos);
      previous=id;
    }
    const live=menus.includes(1004) && !menus.some(i=>[1001,1007,1008,1009,1011].includes(i));
    const next=doors[record.doors.length%2];
    if (playerState || cg!==88 || mq!==100 || amulet.count!==1 || !stages.includes(100))
      throw Error('interrupted sewer return '+JSON.stringify({pos,playerState,cg,mq,menus}));
    if (current && !current.hud) {
      if (menus.includes(1007)) current.loading??=n;
      if (id===next.cell) current.arrival??=pos;
      if (n>current.down+600) throw Error('door transition stalled '+JSON.stringify({current,pos,menus}));
      // A cached cell can become playable without showing menu 1007.
      // Wait past the one-frame gap between transfer and a cold load.
      if (!live || id!==next.cell) return;
      if (!current.loading && n<current.arrival.n+3) return;
      current.hud=n;
      current.position=[x,y,z];
      if (record.doors.length===count*2) record.end=n+60;
    }
    if (!live || id!==next.cell) throw Error('unexpected sewer return HUD '+JSON.stringify({pos,menus}));
    const dt=n-(current?.hud??rest);
    if (dt===40) {
      const stats=rt.stats();
      (record.samples??=[]).push({n,id,heap:stats.heap.used,reserved:stats.virtual.reserved,
        files:stats.readFiles.handles,objects:stats.com.length,buffers:stats.buffers.live,
        bufferBytes:stats.buffers.bytes,shaders:stats.shaders.live,textures:stats.textures.live,
        cpuBytes:stats.textures.cpuBytes,targetBytes:stats.textures.targetBytes});
    }
    if (record.end || dt<48 || dt%3) return;
    const word=p=>rt.view.getUint32(p,true);
    const target=activationTarget(rt),ref=target && word(target+12);
    const range=Math.hypot(next.x-x,next.y-y);
    record.last={...pos,ref,range,yaw,pitch};
    if (dt>240) throw Error('door out of reach '+JSON.stringify(record.last));
    // The exterior reference is at the center of the gate. On the slope
    // the collision mesh can stop us 156 units from that point.
    if (ref===next.id && range<(id===0x5e3d?180:140)) {
      const base=word(target+28);
      if (!base || word(base+12)!==next.base) throw Error('unexpected door base');
      walk(false);
      record.doors.push({id:ref,range,down:n,space:[]});
      send({type:'keydown',code:'Space'});
      return;
    }
    const angle=Math.atan2(next.x-x,next.y-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((0.12-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid return steering');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(range>90 && Math.abs(dx)<110);
  }
  return {record,present};
}
