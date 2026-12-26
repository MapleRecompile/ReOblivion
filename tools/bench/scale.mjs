import { readFile } from 'node:fs/promises';

const bytes = await readFile(process.argv[2]);
const start = performance.now();
if (!WebAssembly.validate(bytes)) throw new Error('invalid Wasm');
const validated = performance.now();
const module = await WebAssembly.compile(bytes);
const compiled = performance.now();
if (WebAssembly.Module.imports(module).length) throw new Error('unexpected imports');
console.log(JSON.stringify({
  node: process.version, v8: process.versions.v8,
  validateMs: +(validated - start).toFixed(3),
  compileMs: +(compiled - validated).toFixed(3)
}));
