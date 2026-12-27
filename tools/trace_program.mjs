import {alphaProgram,vertexProgram} from '../web/gpu/programmable.mjs';

// The shader compiler owns immutable copies of the token arrays. Cache only
// artifacts of those copies. Layout checks and constant packing still run
// on every draw, including when the bound shader pair is unchanged.
export function tracePrograms(hash) {
  const hashes=new WeakMap(),pixels=new WeakMap(),vertices=new WeakMap();
  const stats={hashes:0,alphaVariants:0,vertexVariants:0};
  return {
    stats,
    digest(words) {
      if (!hashes.has(words)) { hashes.set(words,hash(words)); stats.hashes++; }
      return hashes.get(words);
    },
    pixel(translator,ps,alpha) {
      if (!alpha) return ps;
      if (!pixels.has(ps)) {
        pixels.set(ps,{result:alphaProgram(translator,ps)});
        stats.alphaVariants++;
      }
      return pixels.get(ps);
    },
    vertex(translator,vs,layout) {
      const locations=[];
      for (const buffer of layout) for (const attr of buffer.attributes)
        if (attr.format==='unorm8x4') locations.push(attr.shaderLocation);
      if (!locations.length) return vs.result;
      const key=locations.join(',');
      if (!vertices.has(vs)) vertices.set(vs,new Map());
      const variants=vertices.get(vs);
      if (!variants.has(key)) {
        variants.set(key,vertexProgram(translator,vs,layout));
        stats.vertexVariants++;
      }
      return variants.get(key);
    }
  };
}
