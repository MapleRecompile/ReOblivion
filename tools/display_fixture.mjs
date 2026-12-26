// Node diagnostic only. Check the allocation/retry protocol without a GPU.
// A draw, present, or a different resolution must stop the trace.
export function mockDisplay() {
  let waiting=false,bytes;
  function unexpected() { throw Error('unexpected frame on mock display'); }
  const target={
    createTexture:()=>({upload:(i,rect,data)=>{bytes=data.slice();},destroy(){}}),
    resize(w,h) {
      if (w!==640 || h!==480) throw Error('unexpected guest dimensions');
      if (waiting) return 0;
      waiting=true;
      return {pending:'io',ready:Promise.resolve()};
    },
    close:unexpected,present:unexpected,clear:unexpected,lost:()=>false
  };
  function verifyUpload(data) {
    if (bytes?.length!==8 || data.length!==bytes.length || bytes.some((v,i)=>v!==data[i]))
      throw Error('mock upload mismatch');
  }
  return {target,verifyUpload};
}
