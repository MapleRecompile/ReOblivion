// Continue northeast from the settled sewer exit across the water to Vilverin.
// Keep the first short movement sample intact. All motion uses ordinary input.
export function crossWater() {
  const record={cells:[],samples:[],polls:[]};
  let previous;
  function present(rt,n,{id,x,y,z,pitch,yaw,menus,playerState,mq,amulet,stages},rest) {
    const sample={n,id,x,y,z,pitch,yaw};
    if (id!==previous) {
      record.cells.push(sample);
      previous=id;
    }
    if ((n-rest)%20===0) record.samples.push(sample);
    if (n===record.end) record.rest=sample;
    if (playerState || mq!==100 || !stages.includes(100) || amulet.count!==1 || !menus.includes(1004) || menus.some(i=>[1001,1007,1008,1009,1011].includes(i)))
      throw Error('interrupted outdoor crossing '+JSON.stringify({sample,menus,playerState,mq}));
    if (n===rest+8) {
      record.start=sample;
      rt.receiveInput({type:'keydown',code:'KeyW'});
    }
    if (!record.start || record.release) return;
    if (id===0x5e1f && x>=49280 && y>=86144) {
      record.release=sample;
      rt.receiveInput({type:'keyup',code:'KeyW'});
      record.end=n+24;
      return;
    }
    if (n>=rest+1900) throw Error('Vilverin not reached '+JSON.stringify({sample,cells:record.cells}));
    if ((n-rest)%4===0) {
      // Angle up as we wade in. A level camera keeps the player submerged.
      const delta=Math.atan2(51400-x,86700-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(delta),Math.cos(delta))*500);
      const dy=Math.round(((z<32?-0.48:0)-pitch)*500);
      if (!Number.isFinite(dx+dy)) throw Error('invalid outdoor steering');
      if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    }
  }
  return {record,present};
}
