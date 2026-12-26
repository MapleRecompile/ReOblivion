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
