// The controller belongs to the player's current process. Avoid scanning
// the heap for vptrs, which would include other actors in the cell.
export function playerContacts({guest,view}) {
  const word=p=>view.getUint32(p,true);
  const player=word(0xad51d4),process=player && word(player+0x58);
  const controller=process && word(process+0x118),proxy=controller && word(controller+8);
  if (!proxy || word(controller)!==0xa3d120 || word(controller+0x1f0)!==0xa3d0fc ||
      word(proxy)!==0xa41cc8 || word(proxy+0xb0)!==controller)
    throw Error('invalid player contact proxy');
  // 00754C6A walks the manifold in 48-byte steps. 00753990 compares
  // normals at +10h, and 00719F50 masks the collidable's layer.
  const data=word(proxy+0x74),count=word(proxy+0x78),capacity=word(proxy+0x7c)&0x3fffffff;
  if (count>capacity || count>256 || count && (!data || data+48*count>guest.length))
    throw Error('invalid contact array');
  return Array.from({length:count},(_,i)=>{
    const at=data+48*i,object=word(at+0x28);
    const normal=[16,20,24].map(offset=>view.getFloat32(at+offset,true));
    const distance=view.getFloat32(at+28,true);
    if (!object || !normal.every(Number.isFinite) || !Number.isFinite(distance) ||
        Math.abs(Math.hypot(...normal)-1)>0.02)
      throw Error('invalid contact record');
    return {normal,distance,layer:word(object+0x1c)&63};
  });
}

export function contactRoute() {
  const keys={forward:[],back:[]},states=[];
  let elapsed=0;
  function observe({guest,view},r) {
    if (elapsed<72 || !r.handled || r.eax!==0 || !r.symbol?.endsWith('.GetDeviceState') ||
        view.getUint32(r.esp+8,true)!==256) return;
    const dst=view.getUint32(r.esp+12,true);
    if (guest[dst+17]&128) keys.forward.push(elapsed);
    if (guest[dst+31]&128) keys.back.push(elapsed);
  }
  function present(rt,n,{x,y,z,yaw}) {
    if (n<72) return;
    elapsed=n;
    const contacts=playerContacts(rt);
    const facing=({normal:[a,b]})=>a*Math.sin(yaw)+b*Math.cos(yaw);
    const wall=contacts.filter(c=>c.layer===1 && facing(c)<-0.8)
      .sort((a,b)=>facing(a)-facing(b))[0];
    states.push({n,x,y,z,ground:contacts.some(c=>c.normal[2]>0.8),wall});
    if ([75,195,210,230].includes(n))
      rt.receiveInput({type:n===75 || n===210?'keydown':'keyup',code:n<210?'KeyW':'KeyS'});
  }
  function summary() {
    const held=(rows,start,count)=>rows.length===count && rows.every((n,i)=>n===start+i);
    if (!held(keys.forward,75,120) || !held(keys.back,210,20))
      throw Error('missing contact input '+JSON.stringify(keys));
    const start=states[0],end=states.at(-1),release=states.find(s=>s.n===210);
    const pushing=states.filter(s=>s.n>=175 && s.n<195);
    if (start?.n!==72 || start.wall || !start.ground || end.n!==245 || end.wall || !end.ground ||
        !release || pushing.length!==20 || !pushing.every(s=>s.wall))
      throw Error('incomplete contact sequence '+JSON.stringify(states.filter(s=>s.n%20===0)));
    const [a,b]=pushing[0].wall.normal;
    const project=s=>a*s.x+b*s.y;
    const approach=project(start)-project(pushing[0]);
    const spread=Math.max(...pushing.map(project))-Math.min(...pushing.map(project));
    const retreat=project(end)-project(release);
    if (!(approach>20 && spread<12 && retreat>10))
      throw Error('missing collision response '+JSON.stringify({approach,spread,retreat}));
    return {forwardPolls:keys.forward.length,backPolls:keys.back.length,approach,spread,retreat,
      firstContact:states.find(s=>s.wall).n,samples:[start,pushing[0],pushing.at(-1),release,end]};
  }
  return {name:'contact',tracksMovement:true,checkpoints:[72,175,194,210],end:245,keys,states,present,observe,summary};
}
