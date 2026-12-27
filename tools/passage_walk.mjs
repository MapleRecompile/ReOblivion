// Interior 0x1FBB9. Aim down the centre of the tunnel, take the east
// detour at the bottom, then descend the westbound stairs under the hall.
const waypoints=[
  [674,82,40],[681,370,62],[679,750,72],[669,1250,66],
  [681,1411,45],[1416,1412,51],[1412,1660,43],[1070,1664,62],
  [90,1664,57],[33,2045,62]
];

export function passageWalk() {
  const route={reached:[],polls:0,trail:[]};
  function present(rt,n,{x,y,z,yaw,menus},party) {
    if (route.up) return;
    if (!route.turn) {
      if (n<80 || !party || party.cg<19 || party.open!==false ||
          party.positions.some(p=>!p || p[1]<400)) return;
      route.turn=n;
    }
    const step=n-route.turn;
    if (step%10===0) route.trail.push([n,Math.round(x),Math.round(y),Math.round(z),+yaw.toFixed(3)]);
    const input=(type,code)=>rt.receiveInput({type,code});
    let next=waypoints[route.reached.length];
    if (next && Math.hypot(x-next[0],y-next[1])<=next[2]) {
      route.reached.push({n,x,y,z});
      next=waypoints[route.reached.length];
    }
    if (!next || step>=900 || !menus.includes(1004) || menus.includes(1009)) {
      if (route.down) input('keyup','KeyW');
      route.up=n;
      return;
    }
    if (step%3===0) {
      const delta=Math.atan2(next[0]-x,next[1]-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(delta),Math.cos(delta))*500);
      if (dx) rt.receiveInput({type:'mousemove',dx,dy:0});
    }
    if (step===6) {
      route.down=n;
      input('keydown','KeyW');
    }
  }
  return {route,present};
}
