import {d3dx} from './d3dx.mjs';
import {direct3D} from './d3d9.mjs';
import {mediaGraph} from './media_graph.mjs';
import {waveReader} from './wave.mjs';
import {directSound} from './dsound.mjs';
import {inputEvents} from './input_events.mjs';
import {guestCom} from './com.mjs';
import {directInput} from './dinput.mjs';
import {scheduler} from './scheduler.mjs';
import {threadHandles} from './threads.mjs';
import {callbackStack} from './callbacks.mjs';
import {fileVersion} from './file_version.mjs';
import {windowClasses} from './windows.mjs';
import {saveVolume} from '../vfs/saves.mjs';
import {fileSearch} from '../vfs/search.mjs';
import {readFiles} from '../vfs/read_files.mjs';
import {registry} from './registry.mjs';
import {desktop} from './desktop.mjs';
import {profileServices} from '../vfs/profile.mjs';
import {semaphores} from './semaphore.mjs';
import {resumeQuery,timestamp} from './cpu.mjs';
import {processClock} from './time.mjs';
import {englishLocale} from './locale.mjs';
import {processInfo} from './process.mjs';
import {startupHost,XP_FIXTURE} from './startup.mjs';
import {threadLocals} from './locals.mjs';
import {guestHeaps} from './heap.mjs';
import {criticalSections} from './critical.mjs';
import {boundModules,dynamicImports} from './modules.mjs';
import {codePages} from './codepage.mjs';
import {virtualMemory,allocatorLayout} from './virtual.mjs';

// One guest process per fresh Wasm instance. The loop is bounded by both
// block work and host calls. A pending call may be retried without popping it.
export function createRuntime(w, {layout, imports, version=XP_FIXTURE, clock, profile, services=[], graphicsProfile, soundProfile, mark}) {
  if (w.capacity()!==layout.guestBytes) throw Error('guest layout mismatch');
  const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
  // The fixed CPU window keeps EIP immediately after the eight GPRs.
  // Thread switches copy into this window. Keep the public GPR view narrow.
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
  // Older snapshots expose only last(). Thread switches restore the
  // current context in place, just as they do for cpu above.
  const last=w.last_address?new Uint32Array(w.memory.buffer,w.last_address(),1):null;
  const registers=cpu.subarray(0,8);
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  // Leave the CRT heap and initial game allocation at stable addresses
  // across trials. Extra guest bytes are available for fixed-address pools.
  layout=allocatorLayout(layout,layout.guestBytes-0x10000000);
  const heaps=guestHeaps(guest,layout.regions.heap);
  const critical=criticalSections(guest);
  const locals=threadLocals(guest,layout);
  const virtual=virtualMemory(guest,layout);
  const time=processClock(guest,clock);
  const process=processInfo(guest,virtual,layout,heaps);
  const sync=semaphores(guest,time);
  const saves=profile?.saves??saveVolume();
  profile={...profile,saves};
  const config=profileServices(guest,profile);
  const hive=registry(guest);
  const threads=w.thread_prepare?threadHandles(w,guest,layout,locals,time,sync):undefined;
  const files=readFiles(guest,profile,process,threads??sync);
  const search=fileSearch(guest,profile);
  const gui=windowClasses(guest);
  const com=guestCom(guest,layout);
  const events=inputEvents(()=>time.microseconds()/1000);
  const input=directInput(com,gui.windows,events);
  // Keep small allocations in the 16-byte heap. Larger graphics and audio resources
  // would otherwise exhaust it even with space left in the 1 GiB arena.
  const reserveGraphics=bytes=>(bytes>=65536 && layout.guestBytes>=0x40000000
    ? virtual.reserveBacking(bytes) : undefined) ?? heaps.reserve(bytes);
  const sound=directSound(com,gui.windows,{...soundProfile,reserve:reserveGraphics,now:()=>time.microseconds()/1000});
  const graphics=direct3D(com,graphicsProfile,gui.windows,reserveGraphics);
  const providers=[...services,fileVersion(guest,virtual),d3dx(guest,graphics,graphicsProfile?.bc),graphics.provider,com.ole,input.provider,sound.provider,waveReader(com,heaps.reserve),gui.user,gui.gdi,files,search,hive,...(threads?[threads]:[]),sync,time,virtual,codePages(guest),englishLocale(guest),process,...config,...desktop(guest,{windows:gui.windows}),com.provider];
  const music=soundProfile?.music && profile.mount?
    mediaGraph(com,profile.mount,()=>time.microseconds()/1000,soundProfile.music,
               undefined,soundProfile.asyncMusicStart===true):null;
  if (music) providers.push(music);
  const table=dynamicImports(w,layout,imports,providers);
  const modules=boundModules(table,layout,guest);
  providers.push(modules.provider);
  w.initialize_sections();
  mark?.('initialize_sections');
  w.bind_imports();
  if (w.dynamic_base) com.bind(table);
  mark?.('bind_imports');
  const entry=new DataView(w.memory.buffer,w.module_table(),12).getUint32(8,true);
  w.enter(entry);
  mark?.('enter_and_init_tls');
  locals.attach(1,0);
  mark?.('attach');
  const scheduling=threads?scheduler(w,guest,locals,threads,critical,time):undefined;
  const host=startupHost(w,table,{version,heaps,critical,modules,locals,scheduling,
    services:providers});
  const single=threads?null:{id:1,callbacks:callbackStack(w,guest,locals.teb(1))};
  const calls=new Map();
  // Both ends of the dynamic stub range are fixed when the module binds.
  const dynamicBase=w.dynamic_base?.()??Infinity;
  const firstUnbound=dynamicBase+16*(table.length-imports.length);
  const dynamicEnd=dynamicBase+65536;
  const stops=['budget','returned','import','unmapped','invalid','int3','rdtsc','cpuid','seh','div-error','unexpected-return'];
  // poll() reports full stops, but successful scheduled imports only need
  // a completion flag in the play loop. step() always returns full events.
  const success=Object.freeze({handled:true});
  function poll(budget=4096) {
    return turn(budget,success);
  }
  function step(budget=4096) { return turn(budget); }
  // Opt-in only. Count poll attempts, including a final non-scalar stop or
  // an idle scheduler. The caller supplies a plain reusable progress object
  // and caps the batch at its next input, music or yield check.
  function pollBatch(limit,budget,progress) {
    if (!Number.isInteger(limit) || limit<1 || limit>2048) throw RangeError('poll limit');
    progress.count=1;
    return turn(budget,success,progress,limit);
  }
  function boundImport(pc) {return pc<firstUnbound || pc>=dynamicEnd;}
  function turn(budget,marker,progress,limit) {
    if (!Number.isInteger(budget) || budget<1 || budget>1e6) throw RangeError('block budget');
    const idle=scheduling?.before();
    if (idle) return idle;
    const task=scheduling?scheduling.current():single;
    const reason=w.run(budget);
    let status=reason,pending;
    if (progress && scheduling && status===2) {
      const bound=scheduling.batchLimit(limit);
      let count=0,lastSite,lastPC,lastSP;
      try {
        while (status===2 && boundImport(cpu[8])) {
          const result=host.advance(task.id,cpu[8]);
          if (result!==true) { pending=result;break; }
          count++;
          lastSite=last?last[0]:w.last()>>>0;
          lastPC=cpu[8];
          lastSP=registers[4];
          if (count===bound) return success;
          progress.count=count+1;
          status=w.run(budget);
        }
      } finally {
        // The next run can overwrite the registers, trap or block. Publish
        // only the committed prefix, before any ordinary provider runs.
        if (count) scheduling.chargeBatch(count,lastSite,lastPC,lastSP);
      }
    }
    const pc=cpu[8], site=last?last[0]:w.last()>>>0, esp=registers[4];
    let event;
    if (status===2 && boundImport(pc)) {
      const result=pending??host.handle(task.id,scheduling?site:undefined,marker);
      if (result.handled) {
        // Committed stdcall imports already charged their scheduler turn.
        if (!scheduling) result.site=site;
        return result;
      }
      event=result.sequence?task.callbacks.start({site,...result}):{site,esp,...result};
    } else {
      event=stop(status,pc,site,esp,task.callbacks);
    }
    if (!scheduling) return event;
    const result=scheduling.after(event);
    if (result.reason==='thread-exit') gui.retire(result.thread);
    return result;
  }
  function stop(reason,pc,site,esp,callbacks) {
    if (reason===2) return {reason:'unbound-dynamic-stub',pc,site,esp};
    if ((reason===6 || reason===7) && resumeQuery(w,registers,time,pc,reason)) {
      const symbol='x86!'+stops[reason];
      calls.set(symbol,(calls.get(symbol)??0)+1);
      return {handled:true,pc,site,esp,symbol,next:pc+2};
    }
    if (reason===1 && callbacks.depth()) {
      const event=callbacks.resume();
      if (!event.callback) calls.set(event.symbol,(calls.get(event.symbol)??0)+1);
      return event;
    }
    return {reason:stops[reason]??'unknown-stop',pc,site,esp};
  }
  function run({limit=16384,blockBudget=4096,observe}={}) {
    if (!Number.isInteger(limit) || limit<1 || limit>1e6) throw RangeError('call budget');
    for (let i=0;i<limit;i++) {
      const result=turn(blockBudget,observe==null?success:undefined);
      observe?.(result);
      if (!result.handled && !result.blocked) return result;
    }
    return {reason:'call-budget',pc:w.pc()>>>0};
  }
  function stats() {
    const {callbacks}=scheduling?.current()??single;
    const totals=host.completed();
    for (const [name,n] of calls) totals.set(name,(totals.get(name)??0)+n);
    return {calls:Object.fromEntries(totals),heap:heaps.stats(),criticalSections:critical.count(),
            virtual:virtual.stats(),exceptionFilter:process.filter(),semaphores:sync.count(),registry:hive.stats(),readFiles:files.stats(),searchHandles:search.count(),
            renderState:graphics.stateStats(),buffers:graphics.bufferStats(),textures:graphics.textureStats(),shaders:graphics.shaderStats(),libraries:modules.references(),com:com.stats(),apartments:com.apartments(),sound:sound.stats(),input:input.stats(),callbackDepth:callbacks.depth(),threads:scheduling?.stats(),threadNames:locals.names(),windows:[...gui.windows.values()].map(win=>({...win}))};
  }
  function postMessage(thread,msg) {
    if (threads?!threads.tasks.has(thread):thread!==1) return false;
    return gui.post(thread,msg);
  }
  return {step,poll,pollBatch,run,stats,saves,timestamp:()=>timestamp(time),serviceMusic:music?.service,visitAllocations:heaps.visitAllocations,visitCommitted:virtual.visitCommitted,importGaps:host.importGaps,drawSnapshot:graphics.drawSnapshot,rendererInfo:files.rendererInfo,attachDisplay:graphics.attach,receiveInput:events.receive,postMessage,profileIni:config.snapshot,guest,view,registers,locals};
}
