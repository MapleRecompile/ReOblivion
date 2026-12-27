// Device-local D9WG modules. Keep the prepared program for input layout and
// sampler specialization. Hashes only select candidates, never establish equality.
export function shaderCompiler(pipeline,device,limit=1024) {
  if (!Number.isInteger(limit) || limit<1 || limit>4096) throw RangeError('shader cache size');
  const cache=new Map();
  let translations=0,hits=0,modules=0;
  async function validate(row) {
    try {
      device.pushErrorScope('validation');
      try {
        row.module=device.createShaderModule({code:row.result.wgsl});
      } finally {
        const validation=await device.popErrorScope();
        if (validation) throw Error(validation.message);
      }
      const info=await row.module.getCompilationInfo();
      const error=info.messages.find(m=>m.type==='error');
      if (error) throw Error(error.message);
      modules++;
    } catch (e) {
      row.error=String(e);
    } finally { row.done=true; }
  }
  function prepare(words) {
    const {low,high}=pipeline.hashTokens(words);
    const key=high+':'+low;
    let row=cache.get(key);
    if (row && row.words.length===words.length && row.words.every((w,i)=>words[i]===w)) {
      cache.delete(key);
      if (row.delivered) hits++;
    } else {
      const copy=words.slice();
      const result=pipeline.compileShader(copy);
      translations++;
      if (!result.ok || !result.wgsl?.trim()) return {pending:'D9WG: '+(result.error||'empty WGSL')};
      row={words:copy,result,done:!device};
      if (device) row.ready=validate(row);
    }
    cache.set(key,row);
    if (cache.size>limit) cache.delete(cache.keys().next().value);
    if (!row.done) return {pending:'io',ready:row.ready};
    if (row.error) return {pending:'WebGPU shader: '+row.error};
    row.delivered=true;
    return row;
  }
  return {prepare,translator:pipeline,stats:()=>({translations,modules,hits,cached:cache.size})};
}
