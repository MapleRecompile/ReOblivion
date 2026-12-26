// A deliberately narrow, independent decoder for the uncompressed GLOB
// group in the 1.0.228 English master. Input is captured CRT output only.
export function globalsFromGroup(bytes) {
  const v=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
  const u16=i=>v.getUint16(i,true),u32=i=>v.getUint32(i,true);
  function expect(ok) { if (!ok) throw Error('invalid GLOB group'); }
  function tag(i,s) {
    for (let j=0;j<4;j++) expect(bytes[i+j]===s.charCodeAt(j));
  }
  tag(0,'GRUP');
  tag(8,'GLOB');
  expect(u32(4)===bytes.length && u32(12)===0 && bytes.length>=20);
  const records=new Map();
  for (let i=20;i<bytes.length;) {
    tag(i,'GLOB');
    const id=u32(i+12),end=i+20+u32(i+4);
    expect(end<=bytes.length && !records.has(id) && !(u32(i+8)&0x40000));
    let p=i+20;
    function field(name) {
      tag(p,name);
      const start=p+6;
      p=start+u16(p+4);
      expect(p<=end);
      return bytes.subarray(start,p);
    }
    const name=field('EDID'),type=field('FNAM'),value=field('FLTV');
    expect(p===end && name.length>1 && !name.at(-1) && !name.subarray(0,-1).includes(0) &&
      type.length===1 && value.length===4);
    records.set(id,{name:name.subarray(0,-1),type:type[0],valueBits:u32(p-4)});
    i=end;
  }
  return records;
}

export function checkGlobals(records,guest,get,head) {
  const seen=new Set();
  for (let node=head;node;node=get(node+4)) {
    const form=get(node),id=get(form+12),row=records.get(id);
    if (!row || seen.has(id) || guest[form+4]!==4) throw Error('unexpected global form '+id);
    const name=get(form+24);
    if ((get(form+28)&65535)!==row.name.length || guest[name+row.name.length]!==0 ||
        !row.name.every((v,i)=>guest[name+i]===v) || guest[form+32]!==row.type ||
        get(form+36)!==row.valueBits) throw Error('global data mismatch '+id);
    seen.add(id);
  }
  if (seen.size!==records.size) throw Error('incomplete global list');
  return seen.size;
}

export async function verifyOverride(rt,get,head,records,plugin) {
  const changes=globalsFromGroup(plugin.subarray(71));
  if (changes.size!==2 || records.get(0x14d24)?.valueBits!==0 || records.has(0x01000800))
    throw Error('unexpected master or override');
  const expected=new Map([...records,...changes]);
  const original=get(head);
  // The ESP inserts its new global at the list head. Observe the change
  // only after the guest has processed the file, without patching its state.
  for (let i=0;i<45000;i++) {
    const r=rt.run({limit:2048,blockBudget:65536});
    if (r.reason==='io') await r.ready;
    else if (!['budget','call-budget'].includes(r.reason))
      throw Error('override stop '+r.reason+' '+r.pc?.toString(16)+' '+r.symbol);
    if (get(head)===original) continue;
    const total=checkGlobals(expected,rt.guest,get,head);
    let hasGrace,probeValue;
    for (let node=head;node;node=get(node+4)) {
      const form=get(node),id=get(form+12);
      if (id===0x14d24) hasGrace=rt.view.getFloat32(form+36,true);
      if (id===0x01000800) probeValue=rt.view.getFloat32(form+36,true);
    }
    if (total!==67 || hasGrace!==7 || probeValue!==123) throw Error('wrong ESP globals');
    return {stop:'Check.esp',loadedGlobals:total,hasGrace,probeValue};
  }
  throw Error('ESP was not applied');
}
