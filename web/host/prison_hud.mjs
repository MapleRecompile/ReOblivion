// TES4 1.0.228 fixed-function HUD. Only the ordinary unlit four-vertex
// NiTriShape path is eligible. Text, queries and the scene's transparent
// meshes continue to execute in the game.
export function prisonHud({get,valid,mem,draw}) {
  const rows=new Map();
  let current,frame=0,hits=0,reference;
  function present() {
    current=reference=undefined;
    frame++;
  }
  function clear() {
    rows.clear();
    present();
  }
  // A cached quad can outlive the guest's NOOVERWRITE window. Report
  // overlaps so the backend submits earlier uses before reusing bytes.
  function mutate(resource,offset,bytes) {
    let overlap=false;
    for (const row of rows.values()) {
      const p=row.packet;
      if (!p) continue;
      if (p.image.texture===resource || p.indices.buffer===resource ||
          (p.vertices.buffer===resource && (!bytes || (offset<p.base*20+80 && offset+bytes.length>p.base*20)))) {
        row.packet=undefined;
        if (row.replayed===frame) overlap=true;
      }
    }
    return overlap;
  }
  // Compare the guest inputs by value, including tile position, UVs,
  // material alpha and the base texture descriptor.
  function same(row,save) {
    const obj=row.obj,data=get(obj+0x208),props=get(obj+0x200);
    if (!valid(data,76) || get(data)!==0xa3f038 || get(data+44)!==0x80000001 ||
        (get(data+8)&65535)!==4 || get(data+68)!==6 || !valid(props,40) ||
        get(props)!==0xa4204c || get(props+12)) return false;
    const material=get(props+16),texture=get(props+32);
    if (!valid(material,320) || get(material)!==0xa3ae20 ||
        !valid(texture,276) || get(texture)!==0xa3a690) return false;
    const maps=get(texture+264);
    if (!valid(maps,4)) return false;
    let n=0;
    function range(ptr,size) {
      if (!valid(ptr,size*4)) return false;
      for (let j=0;j<size;j++) {
        const v=mem[ptr/4+j];
        if (save) row.words[n]=v;
        else if (row.words[n]!==v) return false;
        n++;
      }
      return true;
    }
    return range(obj+0x14c,13) && range(obj+0x200,5) && range(props,10) &&
      range(material+256,16) && range(texture+256,5) && range(maps,1) && range(get(maps),5) &&
      range(data+8,17) && range(get(data+28),12) && range(get(data+40),8) && range(get(data+72),3);
  }
  function prepare(sp,obj) {
    current=undefined;
    if (!valid(sp,56) || get(sp)!==0x72c138 || get(sp+16)!==0x85a476 || get(sp+52)!==0x85c7db ||
        !valid(obj,0x214) || get(obj)!==0xa3e100 || get(obj+0x20c) || get(obj+0x210)) return false;
    let row=rows.get(obj);
    if (!row) {
      if (rows.size>=64) return false;
      rows.set(obj,row={obj,words:new Uint32Array(96)});
    }
    if (row.frame===frame) {row.packet=undefined;return false;}
    row.frame=frame;
    const p=row.packet;
    if (p && reference && same(row,false)) {
      p.view=reference.view;
      p.projection=reference.projection;
      if (draw(p)===0) {row.replayed=frame;hits++;return true;}
    }
    row.packet=undefined;
    current=row;
    return false;
  }
  function record(p,query) {
    const row=current;
    current=undefined;
    if (!row || query || p.color || p.write || !p.depth || p.primitives!==2 || p.indexSize!==2 ||
        p.offset || p.start || !Number.isInteger(p.base) || p.base<0 || p.colored || p.colorOnly || p.normalOnly || p.strip ||
        p.scissor || p.alphaTest || p.lighting || p.textureTransform || !p.image?.texture ||
        p.blend?.src!==5 || p.blend.dst!==6 || p.mask!==7 || p.compare!==4 ||
        p.cull!==2 || p.repeat || p.nullStage || p.viewport[0] || p.viewport[1] ||
        p.viewport[2]!==1024 || p.viewport[3]!==768 || !same(row,true)) return;
    reference=p;
    row.packet={...p,world:p.world.slice(),diffuse:p.diffuse.slice(),viewport:p.viewport.slice()};
  }
  return {present,clear,mutate,prepare,record,hits:()=>hits};
}
