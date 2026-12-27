// Assertions for this diagnostic's generated 1.0.228 saves only. Do not
// apply these fixed character, location or screenshot expectations to users.
function requireField(ok,field) {
  if (!ok) throw Error('unexpected passage ESS '+field);
}

function header(bytes,masters) {
  requireField(bytes instanceof Uint8Array && bytes.length>=100,'length');
  const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
  const word=i=>view.getUint32(i,true);
  const matches=(i,text)=>[...text].every((ch,j)=>bytes[i+j]===ch.charCodeAt(0));
  requireField(matches(0,'TES4SAVEGAME') && bytes[12]===0 && bytes[13]===125,'signature or version');
  const end=38+word(34);
  requireField(bytes[42]===2 && matches(43,'r\0') && view.getUint16(45,true)===1,'character or level');
  requireField(bytes[47]===16 && matches(48,'Imperial Prison\0'),'location');
  const days=view.getFloat32(64,true),ticks=word(68);
  requireField(Number.isFinite(days) && days>0 && ticks>0,'time');
  requireField(word(92)===256 && word(96)===192 && word(88)===8+256*192*3 &&
    end===92+word(88) && end<bytes.length,'screenshot bounds');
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

export function passageHeaders(files,plan) {
  const masters=plan.ordered.map(p=>p.key);
  const order=files['quicksave.bak']
    ? ['autosave.bak','quicksave.bak','autosave.ess','quicksave.ess']
    : ['autosave.bak','quicksave.ess','autosave.ess'];
  const timeline=order.map(leaf=>header(files[leaf],masters));
  requireField(timeline.slice(1).every((v,i)=>v.days>timeline[i].days && v.ticks>timeline[i].ticks),
    'clock progression');
  return {verifiedHeaders:timeline.length,characterAndLevel:true,location:true,
    masters:masters.length,gameClockAdvanced:true,elapsedTicksAdvanced:true};
}
