// Interior 0x1FBB9. Aim down the centre of the tunnel, take the east
// detour at the bottom, then descend the westbound stairs under the hall.
const waypoints=[
  [674,82,40],[681,370,62],[679,750,72],[669,1250,66],
  [681,1411,45],[1416,1412,51],[1412,1660,43],[1070,1664,62],
  [90,1664,57],[33,2045,62]
];

// Walk down the two pit stairs, stopping south of Baurus (C2 marker
// 0x33332). The guest quest handles the warning and rat activation.
const pit=[[8,2346,47],[-26,2640,59],[-21,2900,52],[28,3148,52]];

export function passageWalk({follow=false,continuous=false}={}) {
  const leg=()=>({reached:[],polls:0,trail:[]});
  const route=leg();
  if (follow) route.follow=leg();
  let active=route;
  function present(rt,n,state,party) {
    if (!route.turn) {
      if (n<80 || !party || party.cg<19 || party.open!==false ||
          party.positions.some(p=>!p || p[1]<400)) return;
      route.turn=n;
    }
    if (!route.up) return advance(route,waypoints,rt,n,state);
    if (!follow || route.reached.length!==waypoints.length || route.follow.up) return;
    if (!route.follow.turn) {
      if (party?.cg!==28 || !party.positions[2] || !state.menus.includes(1004) ||
          state.menus.includes(1009)) return;
      active=route.follow;
      active.turn=n;
    }
    advance(active,pit,rt,n,state);
  }
  function advance(route,waypoints,rt,n,{x,y,z,yaw,menus}) {
    const step=n-route.turn;
    if (step%10===0) route.trail.push([n,Math.round(x),Math.round(y),Math.round(z),+yaw.toFixed(3)]);
    const input=(type,code)=>rt.receiveInput({type,code});
    let next=waypoints[route.reached.length];
    if (next && Math.hypot(x-next[0],y-next[1])<=next[2]) {
      route.reached.push({n,x,y,z});
      next=waypoints[route.reached.length];
    }
    if (!next || step>=(continuous?3000:900) || !menus.includes(1004) || menus.includes(1009)) {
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
  return {route,present,observe(){active.polls++;}};
}
