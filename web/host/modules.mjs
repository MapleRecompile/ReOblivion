// Resolve symbols already bound by the static loader. Module tokens are
// opaque and never represent a second copy of the guest executable.
export function boundModules(imports, layout, guest) {
  const region=layout.regions.imports;
  const end=Number(region.endVA), first=end-0x10000;
  if (first<Number(region.startVA) || end>guest.length ||
      imports.some(i=>Number(i.stubVA)>=first)) throw RangeError('module token collision');
  const names=[...new Set(imports.map(i=>i.dll.toLowerCase()))].sort();
  if (names.length>256) throw RangeError('module token range');
  const handles=new Map(names.map((name,i)=>[name,first+i*256]));
  const symbols=new Map();
  for (const row of imports) {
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
    handle(ptr) { return handles.get(ansi(ptr).toLowerCase()); },
    address(handle,ptr) {
      const name=ptr<=65535 ? ptr : ansi(ptr);
      return symbols.get(JSON.stringify([handle,name]));
    }
  };
}
