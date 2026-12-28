import {gateRoute} from './gate_input.mjs';

// Change the input driver's clock only. All legs share the game, devices,
// resident cells, sound buffers, saves and scheduler, including across doors.
export function continuousGear({dialogue,walk,progress,breach,magic,cavern,sneak,detour,trapState,camp,chestState,ambush},route=gateRoute) {
  if (!dialogue || !walk?.gear) throw Error('expected dialogue and pit equipment');
  const reply=breach?.dungeon?.record.tutorial;
  if (magic && !reply) throw Error('missing live dungeon tutorial');
  if (cavern && !magic?.zombie?.record.hall) throw Error('missing live lower hall');
  if (sneak && !cavern) throw Error('missing live cavern entry');
  if (detour && (!sneak?.tripwire || !trapState)) throw Error('missing live tripwire');
  if (camp && (!detour?.record?.chest?.samples || !chestState)) throw Error('missing live chest');
  if (ambush && ![8700,12000].includes(camp?.duration)) throw Error('missing live Subterrane route');
  const legs=[],record={},completed={};
  function add(name,options,ready) {
    const driver=route(undefined,{passage:true,progress,...options});
    legs.push({name,driver,ready});
    record[name]=driver.passage;
  }
  add('prison',{dialogue},()=>{
    if (record.prison.start===undefined) throw Error('no prison checkpoint');
  });
  add('pit',{walk,fromPrison:true},()=>{
    if (!walk.gear.record.hud) throw Error('no equipped HUD before breach');
  });
  if (breach) add('wall',{breach,fromPit:true},()=>{
    if (!reply.closed || !reply.payloadMatches || reply.button!==1 || active.end<reply.closed+25)
      throw Error('incomplete live tutorial');
  });
  if (magic) add('magic',{restoreDungeon:true,fromDoor:true,magic},()=>{
    if (magic.zombie.record.hall.length!==17) throw Error('incomplete lower hall');
  });
  if (cavern) add('cavern',{restoreDungeon:true,fromHall:true,liveCell:true,cavern},()=>{
    const last=cavern.record.trail.at(-1);
    if (!cavern.record.up || last?.id!==0x380bd || last.back!==0x2485c)
      throw Error('incomplete cavern entry');
  });
  if (sneak) add('sneak',{restoreDungeon:true,fromCavern:true,liveCell:true,sneak},()=>{
    const trip=sneak.tripwire.record;
    const last=trip.changes.at(-1);
    if (last?.playerState!==0 || last.scripts?.length!==5 || trip.reached.at(-1)?.node!==11 ||
        !last.scripts.slice(2).every(([stage,damage])=>stage===3 && damage===5))
      throw Error('incomplete live tripwire crossing');
  });
  if (detour) add('fire',{restoreDungeon:true,fromCavern:true,fromTripwire:true,liveCell:true,detour,trapState},()=>{
    const {chest,save}=detour.record;
    const sample=chest.samples.at(-1);
    if (save || !chest.closed || chest.samples.length!==3 || !chest.samples.every((r,i)=>r.n===[2105,2150,2250][i]) ||
        sample.chest.count!==3 || sample.chest.source!==0 || sample.chest.rolling!==2 ||
        !sample.chest.destroyed || sample.chest.runners.length!==2 || sample.chest.runners.some(d=>d!==2))
      throw Error('incomplete live chest transfer');
  });
  if (camp) add('camp',{restoreDungeon:true,fromCavern:true,fromTripwire:true,liveCell:true,detour:camp,chestState},()=>{
    const {samples,save}=camp.record;
    if (save || samples?.length!==3 || !samples.every((s,i)=>s.n===camp.duration-100+50*i && s.id===0x22288 &&
        s.back===0x2485c && s.cg===30 && s.mq===82 && s.menus.includes(1004) &&
        !s.menus.includes(1007) && s.items.at(-1)?.id===0x9310 && s.items.at(-1).count===1))
      throw Error('incomplete live Subterrane arrival');
  });
  if (ambush) add('ambush',{restoreDungeon:true,fromSubterrane:true,liveCell:true,detour:ambush});
  let index=0,origin=0,active=legs[0].driver;
  function present(rt,n,state) {
    if (index+1<legs.length && n===origin+active.end+1) {
      const leg=legs[index];
      leg.ready();
      completed[leg.name]=active.summary();
      const next=legs[++index];
      record[next.name+'At']=origin=n;
      active=next.driver;
    }
    active.present(rt,n-origin,state);
  }
  return {name:'gate',record,present,tracksMovement:true,tracksCursor:true,
    soundProfile:{...active.soundProfile,traceEnds:true,
      ...(magic?{onNaturalEnd:id=>active.soundProfile.onNaturalEnd?.(id)}:{}),
      emit:event=>active.soundProfile.emit(event)},
    observe:(rt,r)=>active.observe(rt,r),
    get stages(){return active.stages;},
    get states(){return active.states;},
    get party(){return active.party;},
    get back(){return active.back;},
    get audio(){return active.audio;},
    get end(){
      // Drivers can shorten a leg at a verified checkpoint. Completed legs
      // have fixed origins and are never polled again.
      let end=origin+active.end;
      for (let i=index+1;i<legs.length;i++) end+=1+legs[i].driver.end;
      return end;
    },
    summary() {
      if (index!==legs.length-1) throw Error('incomplete '+legs[index].name);
      const {pit,...other}={...completed,[legs[index].name]:active.summary()};
      return {...pit,...other};
    }
  };
}
