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
  function query(handle,ptr) {
    const name=ptr<=65535 ? ptr : ansi(ptr);
    return {name,address:symbols.get(JSON.stringify([handle,name])),
            dll:names.find(n=>handles.get(n)===handle)};
  }
  return {
    query,
    handle(ptr) {
      const name=ansi(ptr).toLowerCase();
      return handles.get(name.includes('.') ? name : name+'.dll');
    },
    address(handle,ptr) {
      const name=ptr<=65535 ? ptr : ansi(ptr);
      return symbols.get(JSON.stringify([handle,name]));
    }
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
      table.push({dll,name,stackWords,...provider.privateStubs?{privateStub:true}:{},callingConvention:'stdcall',stubVA:ptr});
      ptr+=16;
    }
  }
  return table;
}
