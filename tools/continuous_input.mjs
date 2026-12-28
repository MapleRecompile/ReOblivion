import {gateRoute} from './gate_input.mjs';

// Chain input drivers only. The game, devices, resident cells and task state
// stay live across the F5 checkpoint. Each driver has its own frame origin.
export function continuousGear({dialogue,walk,progress},route=gateRoute) {
  if (!dialogue || !walk?.gear) throw Error('expected dialogue and pit equipment');
  const start=route(undefined,{dialogue,passage:true,progress});
  const pit=route(undefined,{passage:true,walk,progress,fromPrison:true});
  const record={prison:start.passage,pit:pit.passage};
  let active=start,prison;
  function present(rt,n,state) {
    if (active===start && n===start.end+1) {
      if (start.passage.start===undefined) throw Error('no prison checkpoint');
      prison=start.summary();
      record.pitAt=n;
      active=pit;
    }
    active.present(rt,n-(record.pitAt??0),state);
  }
  return {name:'gate',record,present,tracksMovement:true,tracksCursor:true,
    soundProfile:{...start.soundProfile,traceEnds:true,emit:event=>active.soundProfile.emit(event)},
    observe:(rt,r)=>active.observe(rt,r),
    get stages(){return active.stages;},
    get states(){return active.states;},
    get party(){return active.party;},
    get back(){return active.back;},
    get audio(){return active.audio;},
    get end(){return (record.pitAt??(start.end+1))+pit.end;},
    summary() {
      if (!prison) throw Error('incomplete prison dialogue');
      return {...pit.summary(),prison};
    }
  };
}
