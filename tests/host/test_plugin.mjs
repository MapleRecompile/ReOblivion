// The default probe only declares a dependency. The optional data test
// overrides a master global and creates a second, plugin-owned global.
export function testPlugin({records=false}={}) {
  const name='Check.esp',path='Data/'+name;
  const rows=records?[[0x14d24,'HasGrace',7],[0x01000800,'ReOblivionProbe',123]]:[];
  const bytes=new Uint8Array(71+(records?20:0)+rows.reduce((n,[,key])=>n+44+key.length,0));
  const view=new DataView(bytes.buffer);
  const text=(offset,s)=>bytes.set(new TextEncoder().encode(s),offset);
  text(0,'TES4');
  view.setUint32(4,51,true);
  text(20,'HEDR');
  view.setUint16(24,12,true);
  view.setFloat32(26,0.8,true);
  view.setUint32(30,records?3:0,true);
  view.setUint32(34,records?0x801:0x800,true);
  text(38,'MAST');
  view.setUint16(42,13,true);
  text(44,'Oblivion.esm');
  text(57,'DATA');
  view.setUint16(61,8,true);
  if (records) {
    text(71,'GRUP');
    view.setUint32(75,bytes.length-71,true);
    text(79,'GLOB');
    let p=91;
    for (const [id,key,value] of rows) {
      text(p,'GLOB');
      view.setUint32(p+4,24+key.length,true);
      view.setUint32(p+12,id,true);
      text(p+20,'EDID');
      view.setUint16(p+24,key.length+1,true);
      text(p+26,key);
      p+=27+key.length;
      text(p,'FNAM');
      view.setUint16(p+4,1,true);
      text(p+6,'s');
      text(p+7,'FLTV');
      view.setUint16(p+11,4,true);
      view.setFloat32(p+13,value,true);
      p+=17;
    }
    if (p!==bytes.length) throw Error('bad fixture size');
  }
  const source={files:[{path,bytes:bytes.length}],async readAt(file,start,n) {
    if (file!==path) throw Error('unexpected plugin file');
    return bytes.slice(start,start+n);
  }};
  return {name,bytes,records,layer:{id:'check',source}};
}
