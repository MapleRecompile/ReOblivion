// A value equal to a vptr is only evidence for triage. Neither the heap
// address nor the allocation contents leave the suspended runtime.
export function liveTables(rt,audit,wasmSha256) {
  if (!wasmSha256 || audit.imports?.wasmSha256!==wasmSha256 || !audit.virtualPreflight)
    throw Error('run aot_gaps --virtual on this Wasm build first');
  const eligible=new Set(audit.virtualPreflight.filter(t=>t.result.startsWith('review-')).map(t=>t.target));
  const tables=new Map();
  for (const row of audit.vtables) {
    const targets=row.missing.filter(e=>eligible.has(e.target)).map(e=>e.target);
    if ((row.stores.length || row.destructorBoundary) && targets.length)
      tables.set(Number(row.table),{table:row.table,targets:[...new Set(targets)],hits:[]});
  }
  const words=new Uint32Array(rt.guest.buffer,rt.guest.byteOffset,rt.guest.byteLength/4);
  const controls=new Map([[0xa291a4,'main'],[0xa284c4,'hud']]);
  const addresses=[...tables.keys(),...controls.keys()];
  const lo=Math.min(...addresses),hi=Math.max(...addresses);
  const stages=[];
  function sample(stage) {
    const hits=new Map();
    const check={main:0,hud:0};
    function scan(p,size,head=true) {
      for (let i=p/4,end=i+Math.floor(size/4);i<end;i++) {
        const value=words[i];
        if (value<lo || value>hi || value%4) continue;
        if (controls.has(value)) check[controls.get(value)]++;
        if (!tables.has(value)) continue;
        let hit=hits.get(value);
        if (!hit) hits.set(value,hit={stage,head:0,inner:0});
        if (head && i===p/4) hit.head++;
        else hit.inner++;
      }
    }
    rt.visitAllocations(scan);
    rt.visitCommitted(scan);
    for (const [address,hit] of hits) tables.get(address).hits.push(hit);
    stages.push({stage,tables:hits.size,check});
  }
  function summary() {
    const rows=[...tables.values()].filter(t=>t.hits.length).map(row=>({...row,
      headStages:row.hits.filter(h=>h.head).length}));
    rows.sort((a,b)=>b.headStages-a.headStages || b.hits.length-a.hits.length || Number(a.table)-Number(b.table));
    const distinct=list=>new Set(list.flatMap(t=>t.targets)).size;
    return {stages,eligibleTables:tables.size,eligibleTargets:distinct([...tables.values()]),
      seenTargets:distinct(rows),headTargets:distinct(rows.filter(t=>t.headStages)),rows};
  }
  const sampled=new Set();
  function once(stage) {
    if (sampled.has(stage)) return;
    sampled.add(stage);
    sample(stage);
  }
  function passage(cg,mq,menus=[],combat,loot) {
    if (!Number.isInteger(cg) || cg<19 || cg>255) return;
    once('passage-'+cg);
    // CharacterGen can stay at 29 throughout combat. Sample only the
    // first presentation of each event, never the full heap every frame.
    if (cg!==29 && cg!==30) return;
    if (mq===24 || mq===28) once('mq01-'+mq);
    if (combat?.attacks.length) once('pit-attack');
    if (combat?.closed && menus.includes(1011)) once('pit-notification');
    if (loot?.activate && menus.includes(1008)) once('pit-container');
  }
  return {sample,passage,summary};
}
