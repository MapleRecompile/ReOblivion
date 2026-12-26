// Header-only TES4 data plugin. No executable code or game records.
export function testPlugin() {
  const name='Check.esp',path='Data/'+name;
  const bytes=new Uint8Array(71);
  const view=new DataView(bytes.buffer);
  const text=(offset,s)=>bytes.set(new TextEncoder().encode(s),offset);
  text(0,'TES4');
  view.setUint32(4,bytes.length-20,true);
  text(20,'HEDR');
  view.setUint16(24,12,true);
  view.setFloat32(26,0.8,true);
  view.setUint32(34,0x800,true);
  text(38,'MAST');
  view.setUint16(42,13,true);
  text(44,'Oblivion.esm');
  text(57,'DATA');
  view.setUint16(61,8,true);
  const source={files:[{path,bytes:bytes.length}],async readAt(file,start,n) {
    if (file!==path) throw Error('unexpected plugin file');
    return bytes.slice(start,start+n);
  }};
  return {name,bytes,layer:{id:'check',source}};
}
