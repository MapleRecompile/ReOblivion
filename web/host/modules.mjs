// Resolve symbols already bound by the static loader. Module tokens are
// opaque and never represent a second copy of the guest executable.
export function boundModules(imports, layout, guest) {
  const region=layout.regions.imports;
  const end=Number(region.endVA), first=end-0x10000;
  if (first<Number(region.startVA) || end>guest.length ||
      imports.some(i=>Number(i.stubVA)>=first)) throw RangeError('module token collision');
  const exposed=imports.filter(i=>!i.privateStub);
  const names=[...new Set(exposed.map(i=>i.dll.toLowerCase()))].sort();
  if (names.length>256) throw RangeError('module token range');
  const handles=new Map(names.map((name,i)=>[name,first+i*256]));
  const permanent=new Set(exposed.filter(i=>!i.loadRequired).map(i=>handles.get(i.dll.toLowerCase())));
  const refs=new Map();
  const loaded=h=>permanent.has(h) || refs.has(h);
  const symbols=new Map();
  for (const row of exposed) {
    const handle=handles.get(row.dll.toLowerCase());
    const key=JSON.stringify([handle,row.name ?? row.ordinal]);
    if (!symbols.has(key)) symbols.set(key, Number(row.stubVA));
  }
  function ansi(ptr) {
    if (ptr < 65536 || ptr >= guest.length) throw RangeError('invalid ANSI name');
    const bytes=guest.subarray(ptr,ptr+512);
    const end=bytes.indexOf(0);
    if (end<0 || end===0 || bytes.subarray(0,end).some(c=>c>127))
      throw RangeError('not a terminated ASCII module or export name');
    return String.fromCharCode(...bytes.subarray(0,end));
  }
  function resolve(ptr) {
    const name=ansi(ptr).toLowerCase();
    if (!/^[a-z0-9_.-]+$/.test(name)) return;
    return handles.get(name.includes('.')?name:name+'.dll');
  }
  function query(handle,ptr) {
    if (!loaded(handle)) return {};
    const name=ptr<=65535 ? ptr : ansi(ptr);
    return {name,address:symbols.get(JSON.stringify([handle,name])),
            dll:names.find(n=>handles.get(n)===handle)};
  }
  return {
    query,
    handle(ptr) {
      const h=resolve(ptr);
      return loaded(h)?h:undefined;
    },
    provider:{words:n=>['LoadLibraryA','FreeLibrary'].includes(n)?1:undefined,
      call(name,[p]) {
        if (name==='LoadLibraryA') {
          const h=resolve(p);
          // TES4 probes the optional NVIDIA control panel for multi-GPU settings.
          if (!h && ansi(p).toLowerCase()==='nvcpl.dll') return {eax:0,error:126};
          if (!h) return {pending:'unmounted library'};
          refs.set(h,(refs.get(h)??0)+1);
          return {eax:h};
        }
        const count=refs.get(p);
        if (!count) return {eax:0,error:6};
        if (count===1) refs.delete(p);
        else refs.set(p,count-1);
        return {eax:1};
      }},
    references:()=>Object.fromEntries([...handles].filter(([,h])=>refs.has(h))
      .map(([dll,h])=>[dll,refs.get(h)])),
    address(handle,ptr) { return query(handle,ptr).address; }
  };
}


// Entries are resolved by name, never written into the original IAT.
export function dynamicImports(w,layout,imports,providers) {
  if (!w.dynamic_base) return imports;
  const base=w.dynamic_base();
  if (base!==Number(layout.regions.imports.endVA)-0x20000 ||
      base<Number(layout.regions.imports.startVA) || imports.some(i=>Number(i.stubVA)>=base))
    throw RangeError('dynamic stub collision');
  const table=[...imports];
  let ptr=base;
  for (const provider of providers) {
    const dll=provider.dll??'kernel32.dll';
    for (const name of provider.dynamic??[]) {
      if (table.some(row=>row.dll===dll && row.name===name)) continue;
      const stackWords=provider.words(name);
      if (ptr>=base+65536 || !Number.isInteger(stackWords) || stackWords<0 || stackWords>64)
        throw RangeError('invalid dynamic signature or stub capacity');
      table.push({dll,name,stackWords,...(provider.privateStubs?{privateStub:true}:{}),
        ...(provider.loadRequired?{loadRequired:true}:{}),callingConvention:'stdcall',stubVA:ptr});
      ptr+=16;
    }
  }
  return table;
}
