import {cellReference,questForm} from './player_items.mjs';
import {activationTarget} from './inventory_input.mjs';

// Ordered as Renault (Renote in the ESM), Glenroy, Baurus and the Emperor.
export function checkEscort(stages,party) {
  const required=[6,9,10,12,13];
  let next=0;
  for (const {cg,mq} of stages) {
    if (cg===required[next] && mq===10) next++;
  }
  const start=party[0],arrival=party.find(row=>row.cg>=13);
  if (next!==required.length || !start || !arrival || start.cg!==6 ||
      ![start,arrival].every(row=>row.positions.length===4 &&
        row.positions.every(p=>p?.length===3 && p.every(Number.isFinite))))
    throw Error('incomplete escort progression');
  for (let i=0;i<4;i++) {
    const p=arrival.positions[i];
    if (Math.hypot(...p.map((v,k)=>v-start.positions[i][k]))<400 ||
        (i!==2 && Math.hypot(p[0]-352,p[1]+64)>350))
      throw Error('escort did not approach the cell');
  }
}

// Follow the route from the initial quest prompt to the cell gate.
// Watch the other prisoner and the tutorial quest separately from MQ01.
export function gateRoute(send,{escort=false,progress}={}) {
  const end=escort?1250:310,keys=[],states=[],stages=[],audio=[],party=[];
  const actors=[[0x32a15,0x2349f],[0x32a16,0x23f2b],[0x32a17,0x23f2a],[0x32a18,0x23f2e]];
  let elapsed=0,door,prisoner,marker,tutorial,main;
  const soundProfile={emit(event) {
    const {type,id,channels,bits,rate,frequency,volume,loop,offset,pcm}=event;
    if (type==='update') {send?.(event);return;}
    const row={n:elapsed,type,id};
    if (pcm) {
      let peak=0,active=0;
      const samples=bits===16?new Int16Array(pcm.buffer):pcm;
      for (const x of samples) {
        const v=Math.abs(bits===16?x:x-128);
        if (v) active++;
        peak=Math.max(peak,v);
      }
      Object.assign(row,{channels,bits,rate,frequency,volume,loop,offset,frames:samples.length/channels,peak,active});
    }
    audio.push(row);
    send?.(event);
  }};
  function observe({guest,view},r) {
    if (elapsed<72 || !r.handled || r.eax!==0 || !r.symbol?.endsWith('.GetDeviceState') ||
        view.getUint32(r.esp+8,true)!==256) return;
    if (guest[view.getUint32(r.esp+12,true)+17]&128) keys.push(elapsed);
  }
  function present(rt,n,{x,y,z,yaw}) {
    if (n<72) return;
    elapsed=n;
    const {view,guest}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    if (n===72) {
      door=cellReference(rt,0x1fc44);
      prisoner=cellReference(rt,0x1fc43);
      marker=cellReference(rt,0x4f702);
      tutorial=questForm(rt,0x2466e);
      main=questForm(rt,0x1e723);
      if (!door || !prisoner || !marker || word(word(door+28)+12)!==0x32b42 ||
          word(word(prisoner+28)+12)!==0x25200) throw Error('missing prison actors or gate');
    }
    const cg=guest[tutorial+0x5c],mq=guest[main+0x5c],last=stages.at(-1);
    if (cg!==last?.cg || mq!==last?.mq) stages.push({n,cg,mq});
    if (n===72 || n%10===0) {
      const target=activationTarget(rt);
      const npc=[44,48,52].map(i=>f(prisoner+i));
      const range=Math.hypot(x-f(marker+44),y-f(marker+48),z-f(marker+52));
      if (![...npc,range].every(Number.isFinite)) throw Error('invalid prison position');
      states.push({n,x,y,z,range,npc,target:target?word(target+12):0});
    }
    if (escort && (n===72 || n%25===0)) {
      const positions=actors.map(([ref,base])=>{
        const p=cellReference(rt,ref);
        if (!p) return null;
        if (word(word(p+28)+12)!==base) throw Error('unexpected escort actor');
        return [44,48,52].map(i=>Math.round(f(p+i)));
      });
      const row={n,cg,mq,positions,doorFlags:word(door+8)};
      party.push(row);
      progress?.(row);
    }
    if (n===75 || n===80) {
      const camera=word(word(0xad52dc)+0x280);
      if (!camera || word(camera)!==0xa3b528) throw Error('missing world camera');
      const angle=Math.atan2(f(door+44)-f(camera+0x170),f(door+48)-f(camera+0x174))-yaw;
      rt.receiveInput({type:'mousemove',dx:Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500),dy:0});
    }
    if (n===86 || n===211)
      rt.receiveInput({type:n===86?'keydown':'keyup',code:'KeyW'});
  }
  function summary() {
    if (elapsed!==end || keys.length!==125 || keys.some((n,i)=>n!==86+i) ||
        !(states.at(-1).range<610 && states[0].range-states.at(-1).range>100))
      throw Error('incomplete gate approach');
    const plays=audio.filter(e=>e.type==='play');
    if (!plays.some(e=>e.n>=86 && e.channels===1 && e.rate===44100 && e.bits===16 &&
        e.frames===658944 && e.active>500000 && e.peak>0 && e.volume> -10000 && !e.loop))
      throw Error('missing prison dialogue');
    if (escort) checkEscort(stages,party);
    return {forwardPolls:keys.length,stages,audio,states,...(escort?{party}:{})};
  }
  return {name:'gate',checkpoints:[72,120,210],end,states,stages,audio,party,soundProfile,tracksMovement:true,present,observe,summary};
}
