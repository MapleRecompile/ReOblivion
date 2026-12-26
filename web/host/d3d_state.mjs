// Store the original D3D DWORDs (including floats and colors) losslessly.
// Stage and sampler keys use the same 64-slot stride as the BF2 executor.
const invalid=0x8876086c;
const masks=0xffffffff, one=0x3f800000;
export function defaults() {
  const render=new Map(),stage=new Map(),sampler=new Map();
  for (const [v,keys] of [
    [0,[15,24,26,27,28,29,34,35,36,48,52,57,128,129,130,131,132,133,134,135,139,140,
      143,147,148,151,152,156,157,159,160,163,167,170,174,175,176,180,181,183,184,185,
      194,195,198,199,200,201,202,203,204,205,206]],
    [1,[7,14,16,20,53,54,55,136,137,141,142,145,161,171,173,186,187,188,208,209]],
    [2,[9,19,146,207]],[3,[8,22,172]],[4,[23]],[8,[25,56,189]],[15,[168,190,191,192]],
    [masks,[58,59,60,162,193]],[one,[37,38,154,155,158,178,179,182]],[0x42800000,[166]]
  ]) for (const key of keys) render.set(key,v);
  for (let i=0;i<8;i++) {
    const values={1:i?1:4,2:2,3:1,4:i?1:2,5:2,6:1,7:0,8:0,9:0,10:0,
      11:i,22:0,23:0,24:0,26:1,27:1,28:1,32:0};
    for (const [id,v] of Object.entries(values)) stage.set(i*64+Number(id),v);
  }
  // Pixel samplers only. The active shader model 2 profile has no vertex samplers.
  for (let i=0;i<16;i++) for (let id=1;id<=13;id++)
    sampler.set(i*64+id,[1,2,3,5,6,10].includes(id)?1:0);
  return {render,stage,sampler};
}

export function deviceState() {
  const state=defaults();
  let changes=0,writes=0,debugMonitor=false,debugTokens=0;
  function set(map,key,value) {
    if (!map.has(key)) return invalid;
    writes++;
    if (map.get(key)!==value) {
      map.set(key,value);
      changes++;
    }
    return 0;
  }
  function call(op,a,b,c) {
    switch (op) {
      case 'SetRenderState':
        // D3DRS_DEBUGMONITORTOKEN is an event, not a pipeline property.
        if (a===165) {
          debugTokens++;
          if (b===0 || b===1) debugMonitor=b===0;
          return 0;
        }
        return set(state.render,a,b);
      case 'SetTextureStageState': return a>=8 || b>=64?invalid:set(state.stage,a*64+b,c);
      case 'SetSamplerState': return a>=16 || b>=64?invalid:set(state.sampler,a*64+b,c);
      // The only supported creation flags include D3DCREATE_PUREDEVICE.
      case 'GetRenderState': case 'GetTextureStageState': case 'GetSamplerState': return invalid;
    }
  }
  return {call,stats:()=>({writes,changes,debugTokens,debugMonitor}),snapshot:()=>({
    render:new Map(state.render),stage:new Map(state.stage),sampler:new Map(state.sampler)
  })};
}
