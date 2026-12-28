// Checkpoint immediately after Baurus joins the party. No guest memory
// writes: saving goes through the same F5 polling path as normal gameplay.
// Live escort and combat timing vary with host frame rate. Keep enough time
// for the two rats to arrive even on faster runs without moving the player.
export const livePitExtra=4150;
export function passageCheckpoint(resumed,follow=false,loot=false,gear=false,check,breach=false,shaman=false,{dungeon,fromPrison=false,fromPit=false,fromDoor=false,liveCell=false,restoreDungeon=false,fromHall=false,fromCavern=false,fromTripwire=false,fromSubterrane=false,fromSign=false,fromSanctum=false,detour,cavern,sneak,magic}={}) {
  if (fromPrison && (!resumed || !gear || !follow)) throw Error('invalid continuous prison route');
  if (fromPit && (!resumed || !breach || check || fromPrison || follow || restoreDungeon))
    throw Error('invalid continuous pit route');
  if (fromDoor && (!restoreDungeon || !magic || fromPrison || fromPit || breach))
    throw Error('invalid continuous dungeon route');
  if (liveCell && (!restoreDungeon || fromPrison || fromPit || fromDoor || breach ||
      !(fromHall && cavern || fromCavern && (sneak || fromTripwire && detour) ||
        fromSubterrane && !fromSign && detour))) throw Error('invalid live cell transition');
  const record={resumed:resumed && !fromPrison && !fromPit && !fromDoor && !liveCell,polls:0,frames:[]};
  if (gear && !loot) throw Error('gear requires captain search');
  if (loot && !follow) throw Error('captain search requires pit walk');
  if (follow && !resumed) throw Error('ambush follow requires Continue');
  const restore=check?.restore;
  if (check && (!resumed || (restore?follow:!gear))) throw Error('invalid gear checkpoint mode');
  if (breach && !restore && !fromPit) throw Error('breach walk requires restored gear');
  if (shaman && !breach) throw Error('shaman requires breach');
  if (dungeon && !shaman) throw Error('dungeon requires shaman');
  const save=dungeon?.save;
  if (restoreDungeon && (!resumed || follow || check || dungeon)) throw Error('invalid dungeon checkpoint mode');
  if (magic && !restoreDungeon) throw Error('magic walk requires dungeon checkpoint');
  if (fromHall && (!restoreDungeon || magic)) throw Error('invalid west landing checkpoint');
  if (fromCavern && (!restoreDungeon || fromHall || cavern || magic)) throw Error('invalid cavern checkpoint');
  if (sneak && !fromCavern) throw Error('invalid patrol checkpoint');
  if (fromSanctum && (!restoreDungeon || fromSubterrane || fromCavern || fromHall || magic))
    throw Error('invalid Sanctum checkpoint');
  if (fromSign && (!fromSubterrane || !restoreDungeon)) throw Error('invalid birthsign checkpoint');
  if (detour && !fromSanctum && !fromSubterrane && (!fromTripwire || !fromCavern || sneak)) throw Error('invalid fire checkpoint');
  const duration=fromPit?4800:detour?detour.duration:sneak?sneak.tripwire?.duration??sneak.duration:cavern?cavern.duration:magic?.zombie?magic.zombie.duration:magic?650:restoreDungeon?100:
    save?2400:dungeon?2100:shaman?1500:breach?850:restore?100:gear?2250+(fromPrison?livePitExtra:0):loot?1800:follow?1550:1100;
  function begin(n) {
    if (record.start!==undefined || (n===0)!==resumed) throw Error('invalid passage start');
    record.start=n;
    return n+duration;
  }
  function present(rt,n,{cg,mq,open,player,menus}) {
    const dt=n-record.start;
    if (dt===4 || dt%25===0) record.frames.push({
      n,cg,mq,open,player,menus,ms:performance.now()});
    if (!resumed && (dt===4 || dt===6))
      rt.receiveInput({type:dt===4?'keydown':'keyup',code:'F5'});
  }
  function summary(n) {
    const {start,polls,frames}=record;
    const anchor=frames.find(row=>row.n===start+(resumed?0:4));
    const end=detour?.record.exterior?.end??(detour?.record.farewell && detour.record.save ? detour.record.save.down+150 : record.settled??start+duration);
    const hasKey=fromSanctum && anchor?.cg===88 && anchor.mq===84;
    if (n!==end || polls!==(!resumed || check?.down || save?.down || detour?.record.save?.down || cavern?.record.save?.down || sneak?.tripwire?.record.save?.down || magic?.zombie?.record.save?.down?2:0) ||
        !anchor || (restoreDungeon? !hasKey && ((fromSanctum?!(anchor.cg>=58 && anchor.cg<=68):fromSign?![50,52].includes(anchor.cg):anchor.cg!==30) || (fromSanctum || fromSubterrane?anchor.mq!==82:fromCavern?anchor.mq!==(fromTripwire?82:76):!(anchor.mq===52 || fromHall && anchor.mq===72))):
          fromPit?(![29,30].includes(anchor.cg) || anchor.mq!==28 || anchor.open):
          !restore && (anchor.cg!==(fromPrison?20:19) || anchor.mq!==10 || anchor.open)) ||
        !anchor.menus.includes(1004) || anchor.menus.includes(1009))
      throw Error('invalid passage checkpoint '+JSON.stringify({n,start,polls,anchor}));
  }
  return {record,begin,present,summary};
}
