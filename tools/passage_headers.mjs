// Assertions for this diagnostic's generated 1.0.228 saves only. Do not
// apply these fixed character, location or screenshot expectations to users.
function requireField(ok,field) {
  if (!ok) throw Error('unexpected passage ESS '+field);
}

function header(bytes,masters,place) {
  requireField(bytes instanceof Uint8Array && bytes.length>=100,'length');
  const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
  const word=i=>view.getUint32(i,true);
  const matches=(i,text)=>[...text].every((ch,j)=>bytes[i+j]===ch.charCodeAt(0));
  requireField(matches(0,'TES4SAVEGAME') && bytes[12]===0 && bytes[13]===125,'signature or version');
  const end=38+word(34);
  requireField(bytes[42]===2 && matches(43,'r\0') && view.getUint16(45,true)===1,'character or level');
  place+='\0';
  const start=48+place.length;
  requireField(bytes[47]===place.length && matches(48,place) && bytes.length>=start+36,'location');
  const days=view.getFloat32(start,true),ticks=word(start+4);
  requireField(Number.isFinite(days) && days>0 && ticks>0,'time');
  requireField(word(start+28)===256 && word(start+32)===192 && word(start+24)===8+256*192*3 &&
    end===start+28+word(start+24) && end<bytes.length,'screenshot bounds');
  let cursor=end;
  requireField(bytes[cursor++]===masters.length,'master count');
  for (const name of masters) {
    const n=bytes[cursor++];
    requireField(n===name.length && cursor+n<=bytes.length &&
      bytes.subarray(cursor,cursor+n).every((c,i)=>c<128 && String.fromCharCode(c).toLowerCase()===name[i]),
      'master order');
    cursor+=n;
  }
  requireField(cursor+4<=bytes.length,'master table end');
  return {days,ticks};
}

// Index by F5 generation. Both the current and backup locations follow
// from one table, including consecutive saves taken in the same cell.
const quickLocations=[null,'Imperial Prison','Imperial Prison',
  'Imperial Substructure','Imperial Substructure','Natural Caverns','Natural Caverns',
  'Natural Caverns','Imperial Subterrane','Imperial Subterrane','The Sanctum','The Sanctum','Sewers','Sewers'];

export function passageHeaders(files,plan,quick=files['quicksave.bak']?2:1,auto=quick>=11?4:quick>=6?3:2) {
  requireField(Number.isInteger(quick) && quick>0 && quick<quickLocations.length &&
    (auto===2 && quick<=5 || auto===3 && quick>=5 && quick<=10 || auto===4 && quick>=10) && !!files['quicksave.bak']===(quick>1),'generations');
  const masters=plan.ordered.map(p=>p.key);
  const locations={
    'autosave.bak':auto===4?'Natural Caverns':'Imperial Prison',
    'autosave.ess':auto===4?'The Sanctum':auto===3?'Natural Caverns':'Imperial Prison',
    'quicksave.bak':quickLocations[quick-1],
    'quicksave.ess':quickLocations[quick]
  };
  // The second autosave falls between F5 #1 and #2, the third between
  // #5 and #6, and the fourth between #10 and #11.
  const order=['autosave.bak','quicksave.ess'];
  if (quick>1) order.splice(1,0,'quicksave.bak');
  const lastQuickBeforeAuto=auto===4?10:auto===3?5:1;
  order.splice(quick<=lastQuickBeforeAuto?order.length:quick===lastQuickBeforeAuto+1?2:1,0,'autosave.ess');
  const timeline=order.map(leaf=>header(files[leaf],masters,locations[leaf]));
  requireField(timeline.slice(1).every((v,i)=>v.days>timeline[i].days && v.ticks>timeline[i].ticks),
    'clock progression');
  return {verifiedHeaders:timeline.length,characterAndLevel:true,location:true,
    masters:masters.length,gameClockAdvanced:true,elapsedTicksAdvanced:true};
}
