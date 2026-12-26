// Node diagnostic only. Check the allocation/retry protocol without a GPU.
// A draw, present, or a different resolution must stop the trace.
export function mockDisplay() {
  let waiting=false,bytes;
  function unexpected() { throw Error('unexpected frame on mock display'); }
  const target={
    createTexture() {
      bytes=[];
      return {upload:(i,rect,data)=>{bytes[i]=data.slice();},destroy(){}};
    },
    resize(w,h) {
      if (w!==640 || h!==480) throw Error('unexpected guest dimensions');
      if (waiting) return 0;
      waiting=true;
      return {pending:'io',ready:Promise.resolve()};
    },
    close:unexpected,present:unexpected,clear:unexpected,lost:()=>false
  };
  function verifyUpload(data,w,h,format,mip=0) {
    if (data.length!==bytes?.[mip]?.length || bytes[mip].some((v,i)=>v!==data[i]))
      throw Error('mock upload mismatch');
  }
  return {target,verifyUpload};
}
