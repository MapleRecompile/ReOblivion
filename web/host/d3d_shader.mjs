// CreateVertexShader and CreatePixelShader receive a pointer without a size.
// Follow d3d9proxy's token walk, bounded by the caller's view and 64K DWORDs.
// This only determines the span. D9WG still has to validate and translate it.
export function shaderSpan(words,stage) {
  if (!(words instanceof Uint32Array) || words.length<2) return;
  const version=words[0],kind=version>>>16,major=(version>>>8)&255;
  const actual=kind===0xfffe?'vs':kind===0xffff?'ps':undefined;
  if (!actual || (stage!==undefined && stage!==actual) || major<1 || major>3) return;
  const limit=Math.min(words.length,65536);
  for (let i=1;i<limit;) {
    const token=words[i++],op=token&65535;
    if (token===0xffff) return {stage:actual,count:i};
    // SM1 operands carry bit 31. Never mistake a register for an opcode.
    if (token>>>31) continue;
    if (op===0xffff) return;
    if (op===0xfffe) i+=(token>>>16)&32767;
    else if (op===81 || op===48) i+=5; // DEF, DEFI
    else if (op===47) i+=2;            // DEFB
    else if (major>=2) i+=(token>>>24)&15;
  }
}

const invalid=0x8876086c;
const types={vs:'IDirect3DVertexShader9',ps:'IDirect3DPixelShader9'};
const methods=[['GetDevice',2],['GetFunction',3]];

export function shaderFactory(com) {
  const {guest,span,view,get,put,retain,drop}=com;
  com.define(types.vs,'7e55c5ef656213468a9443857889eb36',methods);
  com.define(types.ps,'dcdb3b6d025b1544b852ce5e8bccb289',methods);
  const live=new Map();
  const totals={vs:0,ps:0};
  const bound={vs:null,ps:null};
  const constants={};
  for (const [stage,count] of [['vs',256],['ps',224]])
    constants[stage]={F:new Uint8Array(16*count),I:new Uint8Array(16*16),B:new Uint8Array(4*16)};
  function reset() {
    bound.vs=bound.ps=null;
    for (const bank of Object.values(constants))
      for (const data of Object.values(bank)) data.fill(0);
  }
  // Most float writes are one register or a 3/4-row matrix. Keep the
  // original words, including NaN payloads, without a temporary subarray.
  const vs=new DataView(constants.vs.F.buffer),ps=new DataView(constants.ps.F.buffer);
  function copyFloats(method,start,p,size,frame) {
    const dst=method==='SetVertexShaderConstantF'?vs:ps,offset=start*16;
    if (offset+size>dst.byteLength || !span(p,size,frame)) return invalid;
    for (let i=0;i<size;i+=16) {
      dst.setBigUint64(offset+i,view.getBigUint64(p+i,true),true);
      dst.setBigUint64(offset+i+8,view.getBigUint64(p+i+8,true),true);
    }
    return 0;
  }
  function transfer(method,start,p,count,frame) {
    if (method==='SetVertexShaderConstantF' || method==='SetPixelShaderConstantF') {
      // Keep a fixed 16-byte loop bound for the common single-register upload.
      if (count===1) return copyFloats(method,start,p,16,frame);
      if (count>=2 && count<=4) return copyFloats(method,start,p,count*16,frame);
    }
    const stage=method.startsWith('SetVertex') || method.startsWith('GetVertex')?'vs':'ps';
    const kind=method.at(-1),bank=constants[stage][kind];
    const stride=kind==='B'?4:16,offset=start*stride,size=count*stride;
    if (!count || offset+size>bank.length || !span(p,size,frame)) return invalid;
    if (method.startsWith('Get')) guest.set(bank.subarray(offset,offset+size),p);
    else if (kind==='B') {
      for (let i=0;i<size;i+=4) bank[offset+i]=get(p+i)?1:0;
    } else bank.set(guest.subarray(p,p+size),offset);
    return 0;
  }
  function bind(stage,ptr) {
    const shader=live.get(ptr);
    if (ptr && shader?.stage!==stage) return invalid;
    bound[stage]=shader??null;
    return 0;
  }
  function read(stage,out,frame) {
    if (!span(out,4,frame)) return invalid;
    const row=bound[stage];
    if (!row) { put(out,0); return 0; }
    return expose(row,out);
  }
  function create(device,target,stage,p,out,frame) {
    if (p%4 || !span(p,8,frame) || !span(out,4,frame)) return invalid;
    const words=new Uint32Array(guest.buffer,guest.byteOffset+p,Math.min(65536,(guest.length-p)>>>2));
    const parsed=shaderSpan(words,stage);
    if (!parsed) return invalid;
    const size=parsed.count*4;
    if (!span(p,size,frame) || (p<out+4 && out<p+size)) return invalid;
    if (!target.shaders) return {pending:'D3D9 shader translator unavailable'};
    if (target.lost()) return 0x88760868;
    const compiled=target.shaders.prepare(words.subarray(0,parsed.count));
    if (compiled.pending) return compiled;
    totals[stage]++;
    return expose({device,stage,compiled,bytes:guest.slice(p,p+size)},out);
  }
  // Keep compiled modules bound independently of public COM references.
  function expose(row,out) {
    if (row.ptr) {
      retain(row.ptr);
      put(out,row.ptr);
      return 0;
    }
    const {device,stage,bytes}=row,size=bytes.length;
    function query(method,[dest,length],thread,frame) {
      if (method==='GetDevice') {
        if (!span(dest,4,frame)) return invalid;
        retain(device);
        put(dest,device);
        return 0;
      }
      if (method==='GetFunction') {
        if (!span(length,4,frame)) return invalid;
        if (dest) {
          if (get(length)<size || !span(dest,size,frame) ||
              (dest<length+4 && length<dest+size)) return invalid;
          guest.set(bytes,dest);
        }
        put(length,size);
        return 0;
      }
    }
    const ptr=com.make(types[stage],query,()=>{row.ptr=0;live.delete(ptr);drop(device);});
    retain(device);
    row.ptr=ptr;
    live.set(ptr,row);
    put(out,ptr);
    return 0;
  }
  return {create,bind,read,reset,transfer,bound,constants,stats:()=>({...totals,live:live.size})};
}
