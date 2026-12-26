import {mockDisplay} from '../../tools/display_fixture.mjs';
import {readFile} from 'node:fs/promises';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyInput} from './input_boundary.mjs';

const config=async file=>JSON.parse(await readFile(file));
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance}=await WebAssembly.instantiate(await readFile('build/post/oblivion.wasm'),{});
const forms=process.argv.includes('--forms');
const motion=forms || process.argv.includes('--motion');
const plugin=motion || process.argv.includes('--plugin')?(await import('./test_plugin.mjs')).testPlugin():null;
const world=plugin!==null || process.argv.includes('--world');
const havok=world || process.argv.includes('--havok');
const clouds=havok || process.argv.includes('--clouds');
const atmosphere=clouds || process.argv.includes('--atmosphere');
const firstFrame=atmosphere || process.argv.includes('--first-frame');
const layers=firstFrame || process.argv.includes('--layers');
const draws=layers || process.argv.includes('--draws');
const lighting=draws || process.argv.includes('--lighting');
const loadingMenu=lighting || process.argv.includes('--loading-menu');
const diagnoseIntro=loadingMenu || process.argv.includes('--diagnose-intro');
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE,{layers:plugin?[plugin.layer]:[],onRead({name}) {
  if (diagnoseIntro && /\.bik$/i.test(name)) throw Error('video read during unavailable diagnostic');
}});
const targets=diagnoseIntro || process.argv.includes('--mock-targets');
const programs=targets || process.argv.includes('--mock-programs');
const effects=programs || process.argv.includes('--mock-effects');
const environment=effects || process.argv.includes('--mock-environment');
const loadShaders=environment || process.argv.includes('--mock-shader-package');
const runWorker=loadShaders || process.argv.includes('--mock-facegen-worker');
const thread=runWorker || process.argv.includes('--mock-thread');
const facegen=thread || process.argv.includes('--mock-facegen');
const renderer=facegen || process.argv.includes('--mock-renderer');
const texture=renderer || process.argv.includes('--mock-texture');
const {target,verifyUpload}=texture || process.argv.includes('--mock-display')?mockDisplay({firstFrame}):{};
if (programs) target.shaders=await (await import('../../tools/display_fixture.mjs')).localShaders();
console.log(JSON.stringify(await verifyInput(instance.exports,layout,imports,mount,
  {master:!process.argv.includes('--vanilla'),throughAudio:process.argv.includes('--devices'),
    verifyUpload:texture?verifyUpload:undefined,
    renderer,facegen,thread,runWorker,loadShaders,environment,effects,programs,targets,diagnoseIntro,loadingMenu,lighting,draws,layers,firstFrame,atmosphere,clouds,havok,world,plugin,motion,forms,target,graphicsProfile:target || process.argv.includes('--graphics')?{bc:process.argv.includes('--bc')}:undefined})));
