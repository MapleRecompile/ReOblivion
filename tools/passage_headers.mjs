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

export function passageHeaders(files,plan,dungeon=false,hall=false,cavern=false,patrol=false,tripwire=false,chest=false,subterrane=false,sign=false) {
  const masters=plan.ordered.map(p=>p.key);
  const order=tripwire?['autosave.bak','quicksave.bak','autosave.ess','quicksave.ess']:
    patrol?['autosave.bak','quicksave.bak','quicksave.ess','autosave.ess']:
    dungeon?['autosave.bak','autosave.ess','quicksave.bak','quicksave.ess']:files['quicksave.bak']
    ? ['autosave.bak','quicksave.bak','autosave.ess','quicksave.ess']
    : ['autosave.bak','quicksave.ess','autosave.ess'];
  const timeline=order.map(leaf=>{
    const current=leaf==='quicksave.ess';
    const underground=dungeon && (current || hall && leaf==='quicksave.bak');
    const postAmbush=sign && (current || leaf==='quicksave.bak');
    const natural=tripwire || chest || subterrane || sign?leaf!=='autosave.bak':cavern && current || patrol && leaf==='autosave.ess';
    return header(files[leaf],masters,postAmbush || subterrane && current?'Imperial Subterrane':natural?'Natural Caverns':
      underground?'Imperial Substructure':'Imperial Prison');
  });
  requireField(timeline.slice(1).every((v,i)=>v.days>timeline[i].days && v.ticks>timeline[i].ticks),
    'clock progression');
  return {verifiedHeaders:timeline.length,characterAndLevel:true,location:true,
    masters:masters.length,gameClockAdvanced:true,elapsedTicksAdvanced:true};
}
