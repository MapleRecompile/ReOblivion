import {readFile} from 'node:fs/promises';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyInput} from './input_boundary.mjs';

const config=async file=>JSON.parse(await readFile(file));
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance}=await WebAssembly.instantiate(await readFile('build/post/oblivion.wasm'),{});
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE);
// A Node test double only checks the asynchronous allocation protocol. The
// --display Chrome test is mandatory for claims about actual WebGPU resources.
let waiting=false,bytes;
const facegen=process.argv.includes('--mock-facegen');
const renderer=facegen || process.argv.includes('--mock-renderer');
const texture=renderer || process.argv.includes('--mock-texture');
function unexpected() { throw Error('unexpected frame before surface query'); }
const target=texture || process.argv.includes('--mock-display')?{
  createTexture:()=>({upload:(i,rect,data)=>{bytes=data.slice();},destroy(){}}),
  resize(w,h) {
    if (w!==640 || h!==480) throw Error('unexpected guest dimensions');
    if (waiting) return 0;
    waiting=true;
    return {pending:'io',ready:Promise.resolve()};
  },
  close:unexpected,present:unexpected,clear:unexpected,lost:()=>false
}:undefined;
console.log(JSON.stringify(await verifyInput(instance.exports,layout,imports,mount,
  {master:!process.argv.includes('--vanilla'),throughAudio:process.argv.includes('--devices'),
    verifyUpload:texture?data=>{
      if (bytes?.length!==8 || bytes.some((v,i)=>v!==data[i])) throw Error('mock upload mismatch');
    }:undefined,
    renderer,facegen,target,graphicsProfile:target || process.argv.includes('--graphics')?{bc:process.argv.includes('--bc')}:undefined})));
