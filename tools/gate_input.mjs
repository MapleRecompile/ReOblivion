import {cellReference,questForm,doorOpenBit} from './player_items.mjs';
import {passageCheckpoint} from './passage_input.mjs';
import {dungeonState} from './dungeon_input.mjs';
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

export function checkRetreat(stages,party,back) {
  const i=stages.findIndex(s=>s.cg===13);
  const steps=stages.slice(i,i+5);
  if (i<0 || steps.length!==5 || steps.some(({n,cg,mq},k)=>
      cg!==13+k || mq!==10 || !(n>(steps[k-1]?.n??0))))
    throw Error('missing cell entry stages');
  if (!(back.turn===steps[0].n && back.down>back.turn && back.up===steps[1].n &&
      back.polls>0 && back.up>back.down && back.at?.[0]-back.from?.[0]>300))
    throw Error('missing retreat input or displacement');
  // The cell lies on the positive X side of the gate at X=352.
  const cleared=party.find(s=>s.cg===17 && s.n>=steps[4].n && s.open===true && s.player?.[0]>650);
  const outside=party.find(s=>s.cg>=12 && s.n<back.down && s.open===false &&
    [0,1,3].every(k=>s.positions[k]?.[0]<352));
  if (!outside || !cleared || ![0,1,3].every(k=>cleared.positions[k]?.[0]>450))
    throw Error('missing open gate or escort crossing');
}

// Follow the route from the initial quest prompt to the cell gate.
// Watch the other prisoner and the tutorial quest separately from MQ01.
export function gateRoute(send,{escort=false,retreat=false,progress,dialogue,passage=false,walk,gearCheck,breach,fromPrison=false,fromPit=false,fromDoor=false,liveCell=false,restoreDungeon=false,fromHall=false,fromCavern=false,fromTripwire=false,fromSubterrane=false,fromSign=false,fromSanctum=false,fromSewer=false,trapState,chestState,detour,cavern,sneak,magic}={}) {
  const fromExterior=detour?.fromExterior;
  if (fromExterior && (passage || dialogue || restoreDungeon)) throw Error('incompatible exterior checkpoint');
  const resumed=fromExterior || passage && !dialogue;
  const checkpoint=passage?passageCheckpoint(resumed,!!walk?.route.follow,!!walk?.loot,!!walk?.gear,gearCheck?.record,!!breach,
    !!breach?.shaman,{dungeon:breach?.dungeon?.record,fromPrison,fromPit,fromDoor,liveCell,restoreDungeon,fromHall,fromCavern,fromTripwire,fromSubterrane,fromSign,fromSanctum,detour,cavern,sneak,magic}):null;
  retreat ||= !!dialogue;
  escort ||= retreat || passage;
  let end=passage?9000:dialogue?8000:retreat?1900:escort?1250:310;
  const keys=[],states=[],stages=[],audio=[],party=[],checkpoints=[72,120,210];
  const actors=[[0x32a15,0x2349f],[0x32a16,0x23f2b],[0x32a17,0x23f2a],[0x32a18,0x23f2e]];
  let elapsed=0,door,prisoner,marker,tutorial,main;
  const back={polls:0};
  const muted=new Map();
  // This route and its menu/quest addresses target 1.0.228 only.
  const soundProfile={lateVoiceReturnVA:0x6962ae,traceEnds:!!walk?.route.follow || !!breach || !!magic || !!cavern || !!sneak || !!detour,emit(event) {
    const {type,id,channels,bits,rate,frequency,volume,loop,offset,pcm}=event;
    if (type==='update') {
      // DirectSound may start a reusable buffer at silence and then set
      // its gain. Keep the initial value, annotate only the first increase.
      if (volume> -10000 && muted.size && muted.has(id)) {
        muted.get(id).firstNonMuted={n:elapsed,volume};
        muted.delete(id);
      }
      send?.(event);
      return;
    }
    if (type==='stop' || type==='dispose' || type==='play') muted.delete(id);
    const row={n:elapsed,type,id};
    if (breach || magic || cavern || sneak || detour) row.ms=performance.now();
    if (event.remainingFrames!==undefined) row.remainingFrames=event.remainingFrames;
    if (pcm) {
      let peak=0,active=0;
      const samples=bits===16?new Int16Array(pcm.buffer,pcm.byteOffset,pcm.byteLength/2):pcm;
      let skippedPeak=0,skippedActive=0;
      for (let i=0;i<samples.length;i++) {
        const x=samples[i];
        const v=Math.abs(bits===16?x:x-128);
        if (v) active++;
        peak=Math.max(peak,v);
        if (i<offset*channels) {
          if (v) skippedActive++;
          skippedPeak=Math.max(skippedPeak,v);
        }
      }
      Object.assign(row,{channels,bits,rate,frequency,volume,loop,offset,frames:samples.length/channels,peak,active});
      if (event.restoredFrames) Object.assign(row,{restoredFrames:event.restoredFrames,positionOrigin:event.positionOrigin});
      if (offset) Object.assign(row,{skippedPeak,skippedActive,positionOrigin:event.positionOrigin});
    }
    if (type==='play' && volume<=-10000) muted.set(id,row);
    audio.push(row);
    send?.(event);
  }};
  if (magic || cavern || sneak || detour) soundProfile.onNaturalEnd=id=>{
    muted.delete(id);
    audio.push({n:elapsed,type:'ended',id,ms:performance.now(),remainingFrames:0});
  };
  function observe({guest,view},r) {
    if ((!resumed && elapsed<72) || !r.handled || r.eax!==0 || !r.symbol?.endsWith('.GetDeviceState') ||
        view.getUint32(r.esp+8,true)!==256) return;
    const keyboard=view.getUint32(r.esp+12,true);
    if (detour?.record.meeting && (guest[keyboard+29]&128)) detour.record.meeting.control.push(elapsed);
    if (detour?.record.meeting && (guest[keyboard+57]&128)) detour.record.meeting.polls.push(elapsed);
    if (guest[keyboard+18]&128) detour?.record.jumps?.at(-1)?.polls.push(elapsed);
    const door=detour?.record.crossing?.doors?.at(-1)??detour?.record.exit??detour?.record.hatch??detour?.record.door;
    if (door?.space && (guest[keyboard+57]&128)) door.space.push(elapsed);
    if (detour?.record.logs && guest[keyboard+57]&128) {
      const action=detour.record.chest?.down?detour.record.chest:detour.record.logs;
      action.space.push(elapsed);
    }
    if (guest[keyboard+17]&128) {
      if (detour?.record.crossing) detour.record.crossing.polls.push(elapsed);
      else if (detour?.record.exterior) detour.record.exterior.polls.push(elapsed);
      if (detour) detour.record.polls++;
      else if (sneak?.tripwire && elapsed>sneak.duration) sneak.tripwire.record.polls++;
      else if (sneak) sneak.record.polls++;
      else if (cavern) cavern.record.polls++;
      else if (magic?.zombie && elapsed>(magic.record.handoff??magic.record.limit??650)) magic.zombie.record.polls++;
      else if (magic) magic.record.polls++;
      else if (breach) breach.observe();
      else if (walk) walk.observe();
      else keys.push(elapsed);
    }
    if (sneak && (guest[keyboard+29]&128)) sneak.record.crouchPolls++;
    if (sneak?.tripwire && (guest[keyboard+46]&128)) sneak.tripwire.record.castPolls++;
    if (detour?.record.casts && (guest[keyboard+46]&128)) detour.record.castPolls++;
    if (magic && (guest[keyboard+46]&128)) magic.record.castPolls++;
    if (guest[keyboard+31]&128) back.polls++;
    if (checkpoint && (guest[keyboard+63]&128)) checkpoint.record.polls++;
  }
  function present(rt,n,{x,y,z,yaw,pitch,menus,cursor}) {
    if (n<(resumed?0:72)) return;
    elapsed=n;
    const {view,guest}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    if (n===(resumed?0:72)) {
      tutorial=questForm(rt,0x2466e);
      main=questForm(rt,0x1e723);
    }
    if (!fromExterior && !restoreDungeon && n===(resumed?0:72)) {
      door=cellReference(rt,0x1fc44);
      prisoner=cellReference(rt,0x1fc43);
      marker=cellReference(rt,0x4f702);
      if (!door || !prisoner || !marker || word(word(door+28)+12)!==0x32b42 ||
          word(word(prisoner+28)+12)!==0x25200) throw Error('missing prison actors or gate');
    }
    const cg=guest[tutorial+0x5c],mq=guest[main+0x5c],last=stages.at(-1);
    if (cg!==last?.cg || mq!==last?.mq) stages.push({n,cg,mq});
    if (fromExterior) {
      detour.present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main,cursor});
      if (detour.record.exterior) end=detour.end;
      return;
    }
    if (restoreDungeon) {
      if (!n) end=checkpoint.begin(0);
      checkpoint.present(rt,n,{cg,mq,player:[x,y,z],menus});
      if (detour && n>=100) {
        detour.present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main,cursor});
        if (detour.record.exterior) end=detour.record.exterior.end;
        if (detour.record.farewell && detour.record.save) end=detour.record.save.down+150;
        if (n%50===0) progress?.({n,x,y,z,cg,mq,menus,node:detour.record.reached.at(-1)?.node,
          state:detour.record.changes?.at(-1)?.playerState,dead:detour.record.changes?.at(-1)?.dead,
          fire:detour.record.trail.at(-1)?.fire,logs:detour.record.logs?.changes.at(-1)});
      }
      if (sneak && n>=100) {
        const section=n>sneak.duration?sneak.tripwire:sneak;
        section.present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus,cursor},sneak.record);
        if (section.record.liveEnd) end=checkpoint.record.settled=section.record.liveEnd;
        if (n%50===0) progress?.({n,x,y,z,cg,mq,menus,node:section.record.reached.at(-1)?.node,
          dead:section.record.changes.at(-1)?.dead});
      }
      if (cavern && n>=100) {
        cavern.present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus,cursor});
        if (n%50===0) progress?.({n,x,y,z,cg,mq,menus,node:cavern.record.reached.at(-1)?.node});
      }
      if (magic && n>=100) {
        const sample={x,y,z,yaw,pitch,main,cg,mq,menus,cursor};
        if (magic.record.limit && n>=650 && !magic.record.handoff) {
          // Keep the same clock and input stream. Never transfer control
          // while a surviving target or a held button still owns the fight.
          const settled=magic.record.changes.at(-1)?.dead===2;
          if (settled && n%10===0 && n>(magic.record.attacks.at(-1)??0)+4)
            magic.record.handoff=n;
          else if (n>=magic.record.limit) throw Error('live tutorial fight timed out');
        }
        if (magic.zombie && n>(magic.record.handoff??magic.record.limit??650)) {
          // A late kill can still be playing its death animation at 650.
          // Keep watching the actual rat without extending the input window.
          if (magic.record.changes.at(-1)?.dead===1) {
            if (n>800) throw Error('tutorial rat death did not settle');
            magic.present(rt,n,sample);
          }
          magic.zombie.present(rt,n,sample,magic.record);
        } else magic.present(rt,n,sample);
        if (n%50===0) progress?.({n,x,y,z,cg,mq,menus,rat:magic.record.changes.at(-1)?.dead,
          ramps:magic.zombie?.record.reached.length,hall:magic.zombie?.record.hall?.length});
      }
      if (n===0 || n===25 || n===100) {
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},fromCavern,fromSubterrane,fromSanctum,fromSewer);
        if (fromSign) {
          const sign=word(word(0xad51d4)+0x644);
          sample.sign=sign && word(sign+12);
        }
        if (chestState) sample.chest=chestState(rt);
        else if (fromTripwire) {
          const {actors,wire,scripts}=trapState(rt,{x,y,z});
          Object.assign(sample,{dead:actors.map(a=>a.dead),wire,scripts});
        }
        if (fromHall) {
          sample.dead=[0x38172,0x38173,0x38171,0x38175,0x38176,0x38818].map(id=>{
            const p=cellReference(rt,id);
            if (!p || word(word(p+28)+12)!==0x2509b) throw Error('missing hall rat');
            return word(p+0xb0);
          });
        }
        (checkpoint.record.samples??=[]).push(sample);
        progress?.(sample);
      }
      return;
    }
    if (breach?.dungeon && breach.shaman.record.door) {
      const state={x,y,z,cg,mq,menus,main,cursor};
      checkpoint.present(rt,n,{cg,mq,player:[x,y,z],menus});
      breach.dungeon.present(rt,n,state,breach.shaman.record.door);
      // Wait for six verified samples of the reverse door in the new cell.
      const reply=breach.dungeon.record.tutorial;
      if (fromPit && n>=2100 && n%50===0 &&
          (!reply || (reply.payloadMatches && reply.button===1 && n>=reply.closed+25 && !menus.includes(1011)))) {
        const last=breach.dungeon.record.trail.slice(-6);
        if (last.length===6 && last.at(-1).n===n && last.every(p=>p.id===0x22ff6 && p.back===0x2485c))
          end=checkpoint.record.settled=n;
      }
      if (n%25===0) progress?.({n,cg,mq,player:[x,y,z].map(Math.round),cell:breach.dungeon.record.changes.at(-1)?.id});
      return;
    }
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
      if (retreat || passage) Object.assign(row,{open:doorOpenBit(rt,door),player:[x,y,z].map(Math.round)});
      if (walk?.route.follow && cg>=28) {
        row.rats=[0x37e42,0x37e41].map(id=>{
          const p=cellReference(rt,id);
          if (!p) return null;
          if (word(word(p+28)+12)!==0x4e870) throw Error('unexpected pit actor');
          return [44,48,52].map(i=>Math.round(f(p+i)));
        });
      }
      party.push(row);
      if (progress && fromPrison && cg>=28) {
        const {loot,gear,combat}=walk;
        const ui=gear.record.changes.at(-1)?.ui;
        progress({...row,menus,killed:combat.record.completed,aim:loot.record.aim.at(-1),
          activate:loot.record.activate,ui:ui && [ui.mode,ui.top,ui.active,ui.visible],
          cursor,lastClick:gear.record.clicks.at(-1)?.kind,lastKey:gear.record.keys.at(-1)});
      } else progress?.(row);
    }
    if (resumed && n===0) end=checkpoint.begin(0);
    if (checkpoint?.record.start!==undefined) {
      checkpoint.present(rt,n,{cg,mq,open:doorOpenBit(rt,door),player:[x,y,z],menus});
      walk?.present(rt,n,{x,y,z,yaw,menus},party.at(-1));
      const live=walk?.loot?.present(rt,n,{cg,mq,main,x,y,z,yaw,pitch,menus,cursor},walk.combat.record);
      walk?.gear?.present(rt,n,{menus,main,cursor},walk.loot.record);
      if (fromPrison && n>=2250 && n%25===0 && n>=walk.gear.record.hud+100)
        end=checkpoint.record.settled=n;
      breach?.present(rt,n,{x,y,z,yaw,pitch,menus,cg,mq,cursor,main});
      gearCheck?.present(rt,n,{cg,mq,main,x,y,z,menus},walk?.gear?.record.hud);
      walk?.combat?.present(rt,n,{cg,mq,x,y,z,yaw,menus,cursor},live?{rats:live}:party.at(-1),!!walk.loot);
      return;
    }
    if (retreat && cg===13 && !back.turn) {
      const zone=cellReference(rt,0x97a3b);
      if (!zone || word(word(zone+28)+12)!==0x97a3c) throw Error('missing cell trigger');
      Object.assign(back,{turn:n,from:[x,y,z],to:[44,48,52].map(i=>f(zone+i))});
    }
    if (back.turn && !back.up) {
      const step=n-back.turn;
      // Walk around the table at (637,-115) instead of aiming through it.
      // Hold S and turn the view away from each successive waypoint.
      if (!back.leg) back.leg=1;
      if (back.leg===1 && x>568) back.leg=2;
      if (back.leg===2 && x>777) back.leg=3;
      if (step%6===0 && cg===13) {
        const [tx,ty]=back.leg===1?[590,-10]:back.leg===2?[817,-8]:[back.to[0],-180];
        const delta=Math.atan2(x-tx,y-ty)-yaw;
        rt.receiveInput({type:'mousemove',dx:Math.round(Math.atan2(Math.sin(delta),Math.cos(delta))*500),dy:0});
      }
      if (step===9 && cg===13) {
        back.down=n;
        rt.receiveInput({type:'keydown',code:'KeyS'});
      }
      if (back.down && (cg>=14 || step>=270)) {
        back.up=n;
        back.at=[x,y,z];
        rt.receiveInput({type:'keyup',code:'KeyS'});
      }
    }
    if (dialogue) {
      dialogue.present(rt,n,cg,menus);
      const event=dialogue.events.at(-1);
      // Present already captured frame n. The next frame shows the selected topic.
      if (event?.type==='click' && event.n===n) checkpoints.push(n+1);
      const row=party.at(-1);
      if (event?.type==='closed' && row?.cg>=19 && row.open===false && row.positions[2]?.[0]>450)
        end=checkpoint?checkpoint.begin(n):Math.min(end,n+3);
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
    checkpoint?.summary(elapsed);
    if (resumed) return {stages,audio,states,party};
    const approach=states.find(row=>row.n===310);
    if (elapsed!==end || keys.length!==125 || keys.some((n,i)=>n!==86+i) ||
        !(approach?.range<610 && states[0].range-approach.range>100))
      throw Error('incomplete gate approach');
    const plays=audio.filter(e=>e.type==='play');
    if (!plays.some(e=>e.n>=86 && e.channels===1 && e.rate===44100 && e.bits===16 &&
        e.frames===658944 && e.active>500000 && e.peak>0 && e.volume> -10000 && !e.loop))
      throw Error('missing prison dialogue');
    if (escort) checkEscort(stages,party);
    if (retreat) checkRetreat(stages,party,back);
    return {forwardPolls:keys.length,stages,audio,states,...(escort?{party}:{}),...(retreat?{back}:{}),
      ...(dialogue?{dialogue:dialogue.summary(stages,party,audio)}:{})};
  }
  return {name:'gate',...(fromExterior?{resumeNotice:detour.resumeNotice,noticeMotion:detour.noticeMotion}:{}),passage:checkpoint?.record,passive:resumed,checkpoints,get end(){return end;},states,stages,audio,party,back,soundProfile,tracksMovement:true,tracksCursor:!!detour?.record.heal || !!detour?.record.casts || !!sneak || !!cavern || !!magic || !!walk?.combat || !!breach?.shaman,present,observe,summary};
}
