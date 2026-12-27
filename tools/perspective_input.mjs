// TES4 1.0.228. The default control table (00403689) maps action 14 to
// DIK_R. On release 0065D6C6 distinguishes a short tap from free look.
export function perspectiveRoute() {
  const keys=[],wheel=[],states=[],checkpoints=[75,110,150,185],end=210;
  let elapsed=0;
  function observe({guest,view},r) {
    if (elapsed<75 || r.eax!==0 || !r.handled || !r.symbol?.endsWith('.GetDeviceState')) return;
    const size=view.getUint32(r.esp+8,true),dst=view.getUint32(r.esp+12,true);
    if (size===256 && guest[dst+0x13]&128) keys.push(elapsed);
    if (size===16 || size===20) {
      const z=view.getInt32(dst+8,true);
      if (z) wheel.push([elapsed,z]);
    }
  }
  function present(rt,n,sample) {
    if (n<75) return;
    elapsed=n;
    if (checkpoints.includes(n) || n===end) {
      const {guest,view}=rt;
      const word=p=>view.getUint32(p,true);
      const player=word(0xad51d4),arms=word(player+0x5d0),body=word(player+0x3c);
      // 0040661F supplies the world graph's NiCamera to the culling
      // process. 004990B4 reads its world translation at +170.
      const graph=word(0xad52dc),camera=graph && word(graph+0x280);
      if (!arms || !body || arms===body || !camera || word(camera)!==0xa3b528)
        throw Error('missing player models or world camera');
      const position=[0,4,8].map(i=>view.getFloat32(camera+0x170+i,true));
      const offset=position.map((x,i)=>x-[sample.x,sample.y,sample.z][i]);
      if (!offset.every(Number.isFinite)) throw Error('invalid player camera position');
      states.push({n,third:guest[player+0x588],freeLook:guest[0xae475d],
        armsCulled:guest[arms+0x100]&1,bodyCulled:guest[body+0x100]&1,
        position,offset,behind:-offset[0]*Math.sin(sample.yaw)-offset[1]*Math.cos(sample.yaw)});
    }
    if (n===150 || n===190)
      rt.receiveInput({type:'wheel',wheel:n===150?-120:1200});
    if ([75,76,115,116].includes(n))
      rt.receiveInput({type:n===75 || n===115?'keydown':'keyup',code:'KeyR'});
  }
  function summary() {
    const [before,third,after,zoom,back]=states;
    const mode=(s,n,t)=>s?.n===n && s.third===t && !s.freeLook &&
      s.armsCulled===t && s.bodyCulled===1-t;
    const moved=(a,b,c)=>b.behind>a.behind+10 && b.behind>c.behind+10 &&
      Math.hypot(...a.offset.map((x,i)=>x-c.offset[i]))<=10;
    if (keys.join()!=='75,115' || wheel.join()!=='150,-120,190,1200' ||
        states.length!==5 || !mode(before,75,0) || !mode(third,110,1) ||
        !mode(after,150,0) || !mode(zoom,185,1) || !mode(back,end,0) ||
        !moved(before,third,after) || !moved(after,zoom,back))
      throw Error('incomplete perspective round trip '+JSON.stringify({keys,wheel,states}));
    return {keys,wheel,states};
  }
  return {name:'perspective',keys,wheel,states,observe,present,summary,checkpoints,end};
}
