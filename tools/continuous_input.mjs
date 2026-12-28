import {gateRoute} from './gate_input.mjs';

// Chain input drivers only. The game, devices, resident cells and task state
// stay live across the F5 checkpoint. Each driver has its own frame origin.
export function continuousGear({dialogue,walk,progress,breach,magic},route=gateRoute) {
  if (!dialogue || !walk?.gear) throw Error('expected dialogue and pit equipment');
  const start=route(undefined,{dialogue,passage:true,progress});
  const pit=route(undefined,{passage:true,walk,progress,fromPrison:true});
  const record={prison:start.passage,pit:pit.passage};
  const wall=breach?route(undefined,{passage:true,breach,progress,fromPit:true}):null;
  if (wall) record.wall=wall.passage;
  const reply=breach?.dungeon?.record.tutorial;
  if (magic && !reply) throw Error('missing live dungeon tutorial');
  const next=magic?route(undefined,{passage:true,restoreDungeon:true,fromDoor:true,magic,progress}):null;
  if (next) record.magic=next.passage;
  let active=start,prison,gear,arrival;
  function present(rt,n,state) {
    if (active===start && n===start.end+1) {
      if (start.passage.start===undefined) throw Error('no prison checkpoint');
      prison=start.summary();
      record.pitAt=n;
      active=pit;
    } else if (active===pit && wall && n===record.pitAt+pit.end+1) {
      if (!walk.gear.record.hud) throw Error('no equipped HUD before breach');
      gear=pit.summary();
      record.wallAt=n;
      active=wall;
    } else if (active===wall && next && n===record.wallAt+wall.end+1) {
      if (!reply.closed || !reply.payloadMatches || reply.button!==1 || wall.end<reply.closed+25)
        throw Error('incomplete live tutorial');
      arrival=wall.summary();
      record.magicAt=n;
      active=next;
    }
    active.present(rt,n-(record.magicAt??record.wallAt??record.pitAt??0),state);
  }
  return {name:'gate',record,present,tracksMovement:true,tracksCursor:true,
    soundProfile:{...start.soundProfile,traceEnds:true,
      ...(next?{onNaturalEnd:id=>active.soundProfile.onNaturalEnd?.(id)}:{}),
      emit:event=>active.soundProfile.emit(event)},
    observe:(rt,r)=>active.observe(rt,r),
    get stages(){return active.stages;},
    get states(){return active.states;},
    get party(){return active.party;},
    get back(){return active.back;},
    get audio(){return active.audio;},
    get end(){
      const pitEnd=(record.pitAt??(start.end+1))+pit.end;
      const wallEnd=wall?pitEnd+1+wall.end:pitEnd;
      return next?wallEnd+1+next.end:wallEnd;
    },
    summary() {
      if (!prison) throw Error('incomplete prison dialogue');
      if (wall && !gear) throw Error('incomplete pit');
      if (next && !arrival) throw Error('incomplete dungeon entry');
      return {...(gear??pit.summary()),prison,...(wall?{wall:arrival??wall.summary()}:{}),
        ...(next?{magic:next.summary()}:{})};
    }
  };
}
