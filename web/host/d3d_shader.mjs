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
  const {guest,span,get,put,retain,drop}=com;
  com.define(types.vs,'7e55c5ef656213468a9443857889eb36',methods);
  com.define(types.ps,'dcdb3b6d025b1544b852ce5e8bccb289',methods);
  const live=new Map();
  const totals={vs:0,ps:0};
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
    const bytes=guest.slice(p,p+size);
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
    const ptr=com.make(types[stage],query,()=>{live.delete(ptr);drop(device);});
    retain(device);
    live.set(ptr,{stage,compiled});
    totals[stage]++;
    put(out,ptr);
    return 0;
  }
  return {create,lookup:ptr=>live.get(ptr),stats:()=>({...totals,live:live.size})};
}
