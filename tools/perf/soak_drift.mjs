// Optional local diagnostic. Retain only a short trace around movement,
// even for a long soak. Keys are the four in-game movement bits only.
import {playerContacts} from '../contact_input.mjs';

const round=n=>Math.round(n*100)/100;
let polls=0,keys=0;
export function keyboard(guest,p) {
  polls++;
  keys|=(guest[p+17]>>>7) | ((guest[p+30]>>>7)<<1) |
    ((guest[p+31]>>>7)<<2) | ((guest[p+32]>>>7)<<3);
}

export function driftProbe(rt,start,contacts=playerContacts) {
  let due=0,worst=0,remaining=Infinity;
  const rows=[];
  polls=keys=0;
  function record(frame,at,ms,origin) {
    if (!remaining) return;
    worst=Math.max(worst,ms);
    if (at<due) return;
    const player=rt.view.getUint32(0xad51d4,true);
    const [x,y,z,yaw]=[44,48,52,40].map(k=>rt.view.getFloat32(player+k,true));
    const distance=Math.hypot(x-origin[0],y-origin[1]);
    let support;
    try {
      // A steep side contact is more informative than the floor normal.
      support=contacts(rt).sort((a,b)=>a.normal[2]-b.normal[2]).slice(0,2)
        .map(c=>[c.layer,...c.normal.map(round),round(c.distance)]);
    } catch { support=null; }
    if (remaining===Infinity) {
      if (distance>1) remaining=5;
      else if (rows.length>=4) rows.shift();
    }
    rows.push([frame,Math.round(at-start),round(worst),polls,keys,...[x,y,z,yaw,distance].map(round),support]);
    remaining--;
    due=at+250;
    worst=polls=keys=0;
  }
  return {record,rows};
}
