// IGraphBuilder subset used by the retail soundtrack player. Only accept
// mounted Data/Music tracks. No URL resolution, native filters or host paths.
const graph='IGraphBuilder',suffix='68a856d40ace11b03a0020af0ba770';
const automation=[['GetTypeInfoCount',2],['GetTypeInfo',4],['GetIDsOfNames',6],['Invoke',9]];
const types=[
  ['IMediaControl','b1',[['Run',1],['Pause',1],['Stop',1],['GetState',3]]],
  ['IMediaPosition','b2',[['get_Duration',2],['put_CurrentPosition',3],['get_CurrentPosition',2]]],
  ['IBasicAudio','b3',[['put_Volume',2],['get_Volume',2],['put_Balance',2],['get_Balance',2]]],
  ['IMediaEvent','b6',[['GetEventHandle',2],['GetEvent',5],['WaitForCompletion',3],
    ['CancelDefaultHandling',2],['RestoreDefaultHandling',2],['FreeEventParams',4]]]
];
const invalid=0x80070057,abort=0x80004004;
const page=65536,rate=44100,frameSamples=1152;

// All 28 original files consist of MPEG-1 Layer III stereo frames at
// 192 kb/s and 44100 Hz. Carry partial frames across VFS pages.
export function musicFrames(bytes,last) {
  let offset=0,count=0;
  while (offset+4<=bytes.length) {
    if (bytes[offset]!==255 || bytes[offset+1]!==251 || (bytes[offset+2]&253)!==176 ||
        bytes[offset+3]>>6===3) throw Error('unsupported soundtrack frame');
    const end=offset+626+((bytes[offset+2]>>1)&1);
    if (end>bytes.length) break;
    count++;
    offset=end;
  }
  if (last && offset!==bytes.length) throw Error('truncated soundtrack frame');
  return {count,offset};
}

// In the browser, a loading screen can stop guest GetEvent polling for
// seconds. Keep the current stream fed on the worker's own task queue.
export function mediaGraph(com,mount,now,emit,timers=typeof WorkerGlobalScope==='undefined'?null:globalThis,
                           asyncStart=false) {
  // One 64 KiB packet lasts ~2.73 s. Allow two refill periods for
  // worker / VFS stalls at cell switches. Keep reads serial and stop
  // when the remaining lead first crosses this threshold.
  const refillSeconds=timers?6:3;
  // Real-time playback schedules a short lead on Run and on recovery.
  // The guest polls for completion on the worker, before Web Audio's
  // onended callbacks. Include the same lead in its presentation clock.
  const delay=timers?{run:0.08,recovery:0.04}:undefined;
  // Background timers and guest event polling can both fall behind.
  // Only active browser streams participate in the worker's frame pump.
  const playing=new Set();
  function service() {
    let pending=false;
    for (const refill of playing) if (refill()) pending=true;
    return pending;
  }
  // Check every active stream. A deferred Run or a low lead always keeps
  // the original background yield, even when a second track is buffered.
  service.buffered=()=>{
    for (const refill of playing) if (!refill.buffered()) return false;
    return playing.size>0;
  };
  const {guid,put,view,span}=com;
  com.define(graph,'a9'+suffix,[['AddFilter',3],['RemoveFilter',2],['EnumFilters',2],
    ['FindFilterByName',3],['ConnectDirect',4],['Reconnect',2],['Disconnect',2],
    ['SetDefaultSyncSource',1],['Connect',3],['Render',2],['RenderFile',3]]);
  for (const [name,code,slots] of types) com.define(name,code+suffix,[...automation,...slots]);

  function create() {
    // Pending Run is separate from playing (2): neither the media clock
    // nor the decoder should advance while the first packet is in flight.
    const waitingForData=3;
    let file,volume=0,status=0,elapsed=0,stamp=0,reported=false;
    const send=(type,detail)=>emit({id,type,...detail});
    let wake,preroll=0;
    function cancelWake() {
      if (wake!==undefined) timers.clearTimeout(wake);
      wake=undefined;
    }
    function schedule(refilling=false) {
      cancelWake();
      if (!timers || status!==2 || !file || file.failed || file.loading || file.at>=file.bytes) return;
      const ms=Math.ceil(1000*(file.samples/rate-position()-refillSeconds));
      if (refilling && ms<=0) return read(file);
      wake=timers.setTimeout(()=>{
        wake=undefined;
        if (status===2 && file) read(file);
      },Math.max(0,ms));
    }
    function refill() {
      if (status===waitingForData) return true;
      if (!file || status!==2 || file.failed || file.at>=file.bytes) return false;
      if (file.loading) return true;
      if (file.samples/rate-position()>=refillSeconds) return false;
      cancelWake();
      read(file);
      return true;
    }
    refill.buffered=()=>status===2 && file && !file.failed && file.samples/rate-position()>=3;
    function close() {
      playing.delete(refill);
      cancelWake();
      if (!file) return;
      mount.close(file.handle);
      file=null;
      send('close');
    }
    function startPlayback() {
      stamp=now();status=2;preroll=delay?.run??0;
      send('run',delay?{delay}:undefined);
    }
    function read(track) {
      const n=Math.min(page,track.bytes-track.at);
      if (!n || track.loading || track.failed) return;
      const begin=now();
      track.loading=mount.readAt(track.handle,track.at,n).then(data=>{
        if (track!==file) return;
        if (data.length!==n) throw Error('short soundtrack read');
        const all=new Uint8Array(track.tail.length+n);
        all.set(track.tail);all.set(data,track.tail.length);
        const last=track.at+n===track.bytes;
        const {count,offset}=musicFrames(all,last);
        track.tail=all.slice(offset);
        track.at+=n;
        if (last) playing.delete(refill);
        const start=track.samples;
        const at=now(),lead=start/rate-position(at);
        // A stalled page cannot have played. Rebase before extending the
        // available media range, but report the original miss for diagnostics.
        if (status===2 && lead+preroll<0) {
          elapsed=start/rate;
          stamp=at;
          preroll=delay?.recovery??0;
        }
        track.samples+=count*frameSamples;
        send('data',{start,last,bytes:all.subarray(0,offset),readMs:Math.round(at-begin),
          ...(track.starting?{asyncStart:true}:{}),
          leadMs:Math.round(1000*lead)});
        if (track.starting) {
          track.starting=false;
          if (track===file && status===waitingForData) startPlayback();
        }
      }).catch(e=>{
        track.failed=String(e)||'soundtrack read failed';
        if (track===file) playing.delete(refill);
      }).finally(()=>{
        track.loading=null;
        if (track===file) {
          service.onRead?.();
          schedule(true);
        }
      });
    }
    function render(p,playlist,frame) {
      if (!p || playlist) return invalid;
      let path='';
      for (let i=0;i<260;i++) {
        if (!span(p+2*i,2,frame)) return invalid;
        const c=view.getUint16(p+2*i,true);
        if (!c) break;
        if (i===259 || c<32 || c>126) return invalid;
        path+=String.fromCharCode(c);
      }
      path=path.replaceAll('\\','/').toLowerCase();
      // Special tracks (e.g. death) use a single current-directory prefix.
      if (path.startsWith('./')) path=path.slice(2);
      if (!/^data\/music\/[a-z0-9 _-]+\/[a-z0-9 _()-]+\.mp3$/.test(path))
        return {pending:'unsupported media path '+path};
      if (!file) {
        if (!mount.has(path)) return 0x80070002;
        const meta=mount.stat(path),bytes=meta.bytes;
        if (!Number.isSafeInteger(bytes) || bytes<626 || bytes>64*1024*1024) return invalid;
        const starting=asyncStart===true && !!timers && meta.provider==='base';
        file={path,bytes,handle:mount.open(path),at:0,samples:0,tail:new Uint8Array(),starting};
        send('open',{size:bytes,volume});
        read(file);
      }
      if (file.path!==path) return invalid;
      if (file.failed) return {pending:file.failed};
      if (file.loading && !file.starting) return {pending:'io',ready:file.loading};
      return 0;
    }
    function position(at=now()) {
      return elapsed+(status===2?(at-stamp)/1000:0);
    }
    function run(name,[a,b,c,d],thread,frame) {
      if (file?.starting && file.failed) return {pending:file.failed};
      if (name==='RenderFile') return render(a,b,frame);
      if (!file) return 0x80040227;
      if (file.failed) return {pending:file.failed};
      if (name==='put_Volume') {
        if ((a|0)<-10000 || (a|0)>0) return invalid;
        if (volume!==(a|0)) {volume=a|0;send('volume',{volume});}
        return 0;
      }
      if (name==='get_Volume') {
        if (!span(a,4,frame)) return invalid;
        put(a,volume);return 0;
      }
      if (name==='put_CurrentPosition') {
        if ((a|b)!==0 || status!==0) return invalid;
        if (elapsed) {
          if (file.loading) return {pending:'io',ready:file.loading};
          Object.assign(file,{at:0,samples:0,tail:new Uint8Array()});
          elapsed=0;reported=false;
          send('open',{size:file.bytes,volume});
          read(file);
          return {pending:'io',ready:file.loading};
        }
        return 0;
      }
      if (name==='Run') {
        if (status!==2 && status!==waitingForData) {
          if (file.starting) status=waitingForData;
          else startPlayback();
          if (timers && file.at<file.bytes) playing.add(refill);
          schedule();
        }
        return 0;
      }
      if (name==='Pause' || name==='Stop') {
        playing.delete(refill);
        cancelWake();
        if (status===2)
          elapsed=Math.min(file.samples/rate,elapsed+Math.max(0,(now()-stamp)/1000-preroll));
        preroll=0;
        status=name==='Pause'?1:0;
        send(name.toLowerCase());return 0;
      }
      if (name==='GetEvent') {
        if (d || ![a,b,c].every(p=>span(p,4,frame))) return invalid;
        if (status!==2 || reported) return abort;
        const ahead=file.samples/rate-position();
        if (file.at<file.bytes) {
          if (ahead<refillSeconds) read(file);
          return abort;
        }
        if (ahead+preroll>0) return abort;
        reported=true;
        put(a,1);put(b,0);put(c,0);
        return 0;
      }
      if (name==='FreeEventParams') return a===1 && !b && !c?0:invalid;
    }
    const id=com.make(graph,run,close);
    for (const [name] of types) com.make(name,run,undefined,id);
    return id;
  }
  return {service,dll:'ole32.dll',words:n=>n==='CoCreateInstance'?5:undefined,
    call(name,[cls,outer,context,iid,out],thread,frame) {
      if (outer || context!==1 || guid(cls)!=='b3eb36e44f52ce119f530020af0ba770' ||
          guid(iid)!=='a9'+suffix) return {pending:'unknown COM activation'};
      if (!span(out,4,frame) || [cls,iid].some(p=>out<p+16 && p<out+4)) return invalid;
      put(out,create());
      return 0;
    }};
}
