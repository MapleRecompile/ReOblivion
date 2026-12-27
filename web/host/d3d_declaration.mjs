const invalid=0x8876086c,failed=0x80004005;
const type='IDirect3DVertexDeclaration9';
const end=[255,0,0,0,17,0,0,0];

// These are the layouts supported by the current fixed-function pipeline.
// Explicit declarations can be drawn there only on an exact layout match.
function fixedElements(fvf) {
  const data=[0,0,0,0,2,0,0,0];
  let offset=12;
  if (fvf&16) {data.push(0,0,offset,0,2,0,3,0);offset+=12;}
  if (fvf&64) {data.push(0,0,offset,0,4,0,10,0);offset+=4;}
  data.push(0,0,offset,0,1,0,5,0,...end);
  return Uint8Array.from(data);
}

export function declarationFactory(com,{limits={}}={}) {
  com.define(type,'9cc513ddfa369840a8fbc7ed39dc8546',[['GetDevice',2],['GetDeclaration',3]]);
  const {span,get,put,guest,view,retain,drop}=com;
  const streams=Math.min(8,limits.maxVertexBuffers??8);
  const live=new Map(),fixed=new Map();
  for (const fvf of [0x102,0x112,0x142,0x152])
    fixed.set(fvf,{bytes:fixedElements(fvf),fvf,layout:fvf});
  let current;
  // The device holds the data, not a public COM reference. If the guest
  // releases its last reference while bound, a later Get can expose it again.
  function expose(device,row,out) {
    if (!row) { put(out,0); return 0; }
    if (row.ptr) {
      retain(row.ptr);
      put(out,row.ptr);
      return 0;
    }
    function query(method,[dest,count],thread,frame) {
      if (method==='GetDevice') {
        if (!span(dest,4,frame)) return invalid;
        retain(device);
        put(dest,device);
        return 0;
      }
      if (method==='GetDeclaration') {
        const n=row.bytes.length;
        if (!span(count,4,frame)) return invalid;
        if (dest) {
          if (!span(dest,n,frame) || (dest<count+4 && count<dest+n)) return invalid;
          guest.set(row.bytes,dest);
        }
        put(count,n/8);
        return 0;
      }
    }
    const ptr=com.make(type,query,()=>{
      row.ptr=0;
      live.delete(ptr);
      drop(device);
    });
    retain(device);
    row.ptr=ptr;
    live.set(ptr,row);
    put(out,ptr);
    return 0;
  }
  function create(device,p,out,frame) {
    if (!span(out,4,frame)) return invalid;
    for (let i=0;i<=64;i++) {
      const at=p+8*i;
      if (!span(at,8,frame) || (at<out+4 && out<at+8)) return invalid;
      const stream=view.getUint16(at,true);
      if (stream===255) {
        const bytes=guest.slice(p,at+8);
        bytes.set(end,8*i);
        let layout=0,fvf=0;
        for (const candidate of fixed.values())
          if (candidate.bytes.length===bytes.length && candidate.bytes.every((v,j)=>v===bytes[j]))
            layout=candidate.layout;
        if (i===1 && !get(p) && !bytes[7]) {
          if (bytes[4]===2 && bytes[6]===0) fvf=2;
          if (bytes[4]===3 && bytes[6]===9) fvf=4;
        }
        const elements=[];
        for (let j=p;j<at;j+=8)
          elements.push([view.getUint16(j,true),view.getUint16(j+2,true),...guest.subarray(j+4,j+8)]);
        return expose(device,{bytes,layout,fvf,elements},out);
      }
      const offset=view.getUint16(at+2,true),format=guest[at+4];
      if (offset%4 || format===17) return failed;
      if (stream>=streams || format>16 || guest[at+5] || guest[at+6]>13 || guest[at+7]>15)
        return invalid;
    }
    return invalid;
  }
  function bind(ptr) {
    const next=live.get(ptr);
    if (ptr && !next) return invalid;
    current=next;
    return 0;
  }
  function setFVF(fvf) {
    const row=fixed.get(fvf);
    if (!row) return {pending:'unsupported D3D9 vertex format'};
    current=row;
    return 0;
  }
  return {create,bind,setFVF,read:(device,out,frame)=>span(out,4,frame)?expose(device,current,out):invalid,
    elements:()=>current?.elements,snapshot:()=>current?.bytes.slice(),fvf:()=>current?.fvf??0,layout:()=>current?.layout??0};
}
