// Instantiate the actual host provider set, without starting the guest.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
import {createRuntime} from '../../web/host/runtime.mjs';
const [source,build,profile]=process.argv.slice(2);
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json(join(source,'initializers/initializers.json'));
const imports=await json(join(profile,'imports.json'));
const wasm=await readFile(join(build,'oblivion.wasm'));
const {instance}=await WebAssembly.instantiate(wasm,{});
const runtime=createRuntime(instance.exports,{layout,imports});
console.log(JSON.stringify({wasmSha256:createHash('sha256').update(wasm).digest('hex'),
  total:imports.length,unbound:runtime.importGaps()}));
