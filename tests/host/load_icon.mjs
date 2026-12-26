import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyArchives} from './archives.mjs';

const config=async file=>JSON.parse(await readFile(file));
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const bytes=await readFile('build/post/oblivion.wasm');
const {instance}=await WebAssembly.instantiate(bytes,{});
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE);
const args=process.argv.slice(2);
const evidence=args.includes('--evidence')?{}:undefined;
const result=await verifyArchives(instance.exports,layout,imports,mount,
  !args.includes('--vanilla'),args.includes('--window'),evidence);
const sha=data=>createHash('sha256').update(data).digest('hex');
console.log(JSON.stringify(evidence?{result,evidence,wasmSha256:sha(bytes),
  importsSha256:sha(JSON.stringify(imports)),layoutSha256:sha(JSON.stringify(layout)),
  cpuBytes:instance.exports.cpu_bytes()}:result));
