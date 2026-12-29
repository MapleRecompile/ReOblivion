// Decode only the active track's complete MPEG frames. The worker owns the
// VFS cursor. Pausing silences scheduled nodes but retains their unplayed PCM.
const rate=44100,frameSamples=1152,batchFrames=12;

export function musicOutput(context,destination=context?.destination) {
  const tracks=new Map();
  const stats={opened:0,runs:0,closed:0,packets:0,decoded:0,nonzero:0,peak:0,underruns:0};
  let error;
  function open(id,volume) {
    stats.opened++;
    let playing=false,closed=false,origin,paused=0,submitted=0,decoded=0,used=0,lastPacket,packetGapMs,readMs,leadMs;
    let delay={run:0.08,recovery:0.04};
    let left=new Float32Array(batchFrames*frameSamples),right=new Float32Array(left.length);
    const queue=new Set(),packetEnds=new Set(),gain=context?.createGain();
    function setVolume(value) {
      if (!gain) return;
      const level=value<=-10000?0:10**(value/2000);
      if (playing) gain.gain.setTargetAtTime(level,context.currentTime,0.006);
      else gain.gain.setValueAtTime(level,context.currentTime);
    }
    if (gain) {gain.connect(destination);setVolume(volume);}
    function startTime(when) {
      // Converting whole sample offsets back to seconds can put a start
      // just before the intended frame. Web Audio then interpolates the
      // entire clip. Correct only roundoff, preserving sub-frame starts.
      const sample=when*context.sampleRate,next=Math.round(sample);
      const epsilon=Number.EPSILON*next;
      return next>sample && next-sample<=2*epsilon?(next+epsilon)/context.sampleRate:when;
    }
    function schedule(entry) {
      if (!context || !playing || entry.source) return;
      const now=context.currentTime;
      if (origin===undefined) origin=now+delay.run-paused;
      const skip=Math.max(0,paused-entry.start);
      if (skip>=entry.clip.duration) {queue.delete(entry);return;}
      let when=startTime(origin+entry.start+skip);
      if (when<now) {
        stats.underruns++;
        const lateMs=Math.ceil(1000*(now-when));
        stats.maxLateMs=Math.max(stats.maxLateMs??0,lateMs);
        stats.firstLate??={second:Math.floor(now),sample:Math.round(entry.start*rate),lateMs,packetGapMs,readMs,leadMs,
          decodeLagMs:Math.round(1000*(now-lastPacket)),remaining:submitted-decoded};
        origin=now+delay.recovery-entry.start-skip;
        when=startTime(now+delay.recovery);
      }
      const source=context.createBufferSource();
      source.buffer=entry.clip;
      source.connect(gain);
      source.onended=()=>{
        source.disconnect();
        if (entry.source!==source) return;
        queue.delete(entry);
        // A decoder still working on a packet can hold a partial batch
        // when the playback queue is nearly empty.
        if (playing && (queue.size===2 || queue.size===1) && used) publish();
      };
      entry.source=source;
      source.start(when,skip);
    }
    function publish() {
      if (context && used) {
        const clip=context.createBuffer(2,used,rate);
        clip.copyToChannel(left.subarray(0,used),0);
        clip.copyToChannel(right.subarray(0,used),1);
        const entry={clip,start:(decoded-used)/rate};
        queue.add(entry);
        schedule(entry);
      }
      used=0;
    }
    function output(frame) {
      try {
        if (closed) return;
        if (frame.sampleRate!==rate || frame.numberOfChannels!==2 || frame.numberOfFrames!==frameSamples)
          throw Error('unexpected music decoder output');
        for (let c=0;c<2;c++) {
          const dst=(c?right:left).subarray(used,used+frameSamples);
          frame.copyTo(dst,{planeIndex:c,format:'f32-planar'});
          // Accumulate per plane, retaining the valid prefix on decoder errors.
          let peak=stats.peak,nonzero=stats.nonzero,i=0;
          for (;i<dst.length;i++) {
            const x=dst[i];
            if (!Number.isFinite(x)) break;
            if (x) nonzero++;
            peak=Math.max(peak,Math.abs(x));
          }
          stats.peak=peak;stats.nonzero=nonzero;
          if (i!==dst.length) throw Error('invalid music sample');
        }
        used+=frameSamples;decoded+=frameSamples;stats.decoded+=frameSamples;
        // Release every complete packet, even with onended callbacks
        // backlogged. Several packets may be queued in the decoder.
        if (packetEnds.delete(decoded) || used===left.length) publish();
        else if (origin!==undefined) {
          // End callbacks can lag the audio clock. If less than one MPEG
          // frame remains, bridge the boundary with the available PCM.
          // An already missed deadline keeps the normal recovery batch.
          const lead=startTime(origin+(decoded-used)/rate)-context.currentTime;
          if (lead>=0 && lead<frameSamples/rate) publish();
        }
      } catch (e) {error=e;}
      finally {frame.close();}
    }
    const decoder=new AudioDecoder({output,error:e=>{error=e;}});
    decoder.configure({codec:'mp3',sampleRate:rate,numberOfChannels:2});
    function pause() {
      if (playing && origin!==undefined) {
        // The audio clock can keep running after scheduled PCM runs out.
        // Never skip samples still awaiting the network or the next batch.
        const scheduled=(decoded-used)/rate;
        paused=Math.max(paused,Math.min(scheduled,context.currentTime-origin));
      }
      playing=false;origin=undefined;
      for (const entry of queue) {
        if (entry.source) {
          entry.source.stop();entry.source=null;
        }
        if (entry.start+entry.clip.duration<=paused) queue.delete(entry);
      }
    }
    function close() {
      closed=true;
      pause();queue.clear();packetEnds.clear();
      if (decoder.state!=='closed') decoder.close();
      gain?.disconnect();
      stats.closed++;
      tracks.delete(id);
    }
    function receive({type,volume,bytes,start,last,readMs:read,leadMs:lead,delay:timing,asyncStart}) {
      if (type==='volume') setVolume(volume);
      if (type==='run') {
        if (timing) delay=timing;
        stats.runs++;
        playing=true;
        for (const entry of queue) schedule(entry);
      }
      if (type==='pause' || type==='stop') pause();
      if (type==='close') close();
      if (type==='data') {
        if (start!==submitted) throw Error('non-contiguous music packet');
        if (asyncStart===true) {
          if (start!==0) throw Error('unexpected async music restart');
          stats.asyncStarts=(stats.asyncStarts??0)+1;
          stats.maxStartReadMs=Math.max(stats.maxStartReadMs??0,read??0);
        }
        stats.packets++;
        readMs=read;leadMs=lead;
        if (read!==undefined) stats.maxReadMs=Math.max(stats.maxReadMs??0,read);
        if (lead!==undefined && start) stats.minLeadMs=Math.min(stats.minLeadMs??Infinity,lead);
        if (context) {
          const now=context.currentTime;
          if (lastPacket!==undefined) packetGapMs=Math.round((now-lastPacket)*1000);
          lastPacket=now;
        }
        for (let i=0;i<bytes.length;) {
          const end=i+626+((bytes[i+2]>>1)&1);
          if (i+4>bytes.length || end>bytes.length) throw Error('partial music frame');
          if (end===bytes.length) packetEnds.add(submitted+frameSamples);
          decoder.decode(new EncodedAudioChunk({type:'key',timestamp:Math.round(submitted*1e6/rate),
            data:bytes.subarray(i,end)}));
          submitted+=frameSamples;i=end;
        }
        if (last) decoder.flush().then(()=>{if (!closed) publish();},e=>{if (!closed) error=e;});
      }
    }
    return {receive,close,async finish() {
      await decoder.flush();
      if (decoded!==submitted) throw Error('incomplete music decode '+decoded+'/'+submitted);
      publish();
    }};
  }
  return {
    receive(event) {
      if (error) throw error;
      if (event.type==='open') {
        tracks.get(event.id)?.close();
        tracks.set(event.id,open(event.id,event.volume));
      } else {
        const track=tracks.get(event.id);
        if (!track) throw Error('unknown music graph');
        track.receive(event);
      }
    },
    stats:()=>({...stats}),
    async finish() {
      if (error) throw error;
      await Promise.all([...tracks.values()].map(track=>track.finish()));
      if (error) throw error;
      return {...stats};
    },
    close(){for (const track of tracks.values()) track.close();}
  };
}
