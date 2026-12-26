import {readFile} from 'node:fs/promises';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyInput} from './input_boundary.mjs';

const config=async file=>JSON.parse(await readFile(file));
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance}=await WebAssembly.instantiate(await readFile('build/post/oblivion.wasm'),{});
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE);
console.log(JSON.stringify(await verifyInput(instance.exports,layout,imports,mount,
  {master:!process.argv.includes('--vanilla'),throughAudio:process.argv.includes('--devices'),
    graphicsProfile:process.argv.includes('--graphics')?{bc:process.argv.includes('--bc')}:undefined})));
