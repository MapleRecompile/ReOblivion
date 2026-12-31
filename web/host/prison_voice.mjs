// TES4 1.0.228, 0x692255..0x692294. A successful DirectSound lock is
// followed by a synchronous MP3 loop that copies 1,152 samples at a time.
// Only accept complete 64 kbps mono MPEG-1 Layer III streams. The game's
// allocation can be longer than the stream. Keep its silent tail intact.
const samples=1152,rate=44100,voiceRoot='data\\sound\\voice\\oblivion.esm\\';

function packets(input,capacity) {
  const offsets=[];
  for (let i=0;i<input.length;) {
    // Sync, MPEG version, layer, no CRC, bitrate, sample rate and mode.
    if (i+4>input.length || input[i]!==255 || input[i+1]!==251 ||
        (input[i+2]&252)!==80 || input[i+3]>>>6!==3 ||
        offsets.length>=capacity) return;
    offsets.push(i);
    i+=208+((input[i+2]>>>1)&1);
    if (i>input.length) return;
  }
  if (offsets.length) return offsets;
}

async function decode(input,offsets,{AudioDecoder,EncodedAudioChunk}) {
  const pcm=new Int16Array(offsets.length*samples);
  let used=0,decoder,timer,failed=false;
  try {
    decoder=new AudioDecoder({
      output(frame) {
        try {
          if (frame.numberOfChannels!==1 || frame.sampleRate!==rate ||
              frame.numberOfFrames!==samples || used+samples>pcm.length) {
            failed=true;
            return;
          }
          frame.copyTo(pcm.subarray(used,used+samples),{planeIndex:0,format:'s16'});
          used+=samples;
        } catch {failed=true;}
        finally {frame.close();}
      },
      error(){failed=true;}
    });
    decoder.configure({codec:'mp3',sampleRate:rate,numberOfChannels:1});
    for (let i=0;i<offsets.length;i++) {
      const data=input.subarray(offsets[i],offsets[i+1]??input.length);
      decoder.decode(new EncodedAudioChunk({type:'key',timestamp:Math.round(i*samples*1e6/rate),data}));
    }
    const flushed=await Promise.race([decoder.flush().then(()=>true),
      new Promise(resolve=>{timer=setTimeout(()=>resolve(false),100);})]);
    if (flushed && !failed && used===pcm.length) return pcm;
  } catch {
    // A rejected configuration, packet or flush must replay the whole
    // original loop, with no partially decoded bytes in guest memory.
  } finally {
    clearTimeout(timer);
    if (decoder && decoder.state!=='closed') decoder.close();
  }
}

// Read-ahead hints only, from the uncompressed Voices2 members in the
// pinned base image. Warm LIP through the ordinary page cache. The game
// still chooses and reads both files. Only identical MP3 bytes can reuse PCM.
const archive='Data/Oblivion - Voices2.bsa';
const guard=voiceRoot+'imperial\\m\\charactergen_chargenvoice_';
const nextLine=new Map([
  ['arrival',[204829733,7371,205189656,46812]],
  [guard+'0004f12b_1.mp3',[378233328,5237,378589062,31138]],
  [guard+'00024de6_1.mp3',[375674739,2976,375821406,20898]]
]);

export function guardVoices(source,codecs=globalThis) {
  if (!codecs.AudioDecoder || !codecs.EncodedAudioChunk ||
      !source.files?.some(f=>f.path===archive && f.bytes===1005007382)) return;
  const requested=new Set(),clips=[];
  return {
    async warm(path) {
      const hint=nextLine.get(path);
      if (!hint || requested.has(hint)) return;
      requested.add(hint);
      const [lip,length,mp3,size]=hint;
      try {
        await source.readAt(archive,lip,length);
        const input=await source.readAt(archive,mp3,size);
        const offsets=packets(input,512);
        const pcm=offsets && await decode(input,offsets,codecs);
        if (pcm) clips.push({input,pcm});
      } catch {
        // Read-ahead failure never delays or replaces the real request.
      }
    },
    lookup(bytes) {
      for (const {input,pcm} of clips) {
        if (bytes.length!==input.length) continue;
        let i=0;
        while (i<input.length && bytes[i]===input[i]) i++;
        if (i===input.length) return pcm;
      }
    }
  };
}

// The worker awaits this between polls. No guest thread can run or
// release the lock while WebCodecs owns the packet copies.
export async function prisonVoice(cpu,guest,{sp,id,base,bytes},codecs=globalThis,cache) {
  const valid=(p,n)=>p>=65536 && !(p&3) && p<=guest.length-n;
  if (!codecs.AudioDecoder || !codecs.EncodedAudioChunk || cpu[8]!==0x692255 ||
      cpu[0] || cpu[3] || cpu[4]!==sp || cpu[7]!==id || !valid(sp-36,0x180) ||
      !valid(base,bytes) || bytes<2304 || bytes>2304*512 || bytes%2304) return false;
  const mem=new Uint32Array(guest.buffer,guest.byteOffset,guest.length>>>2);
  const get=p=>mem[p>>>2],reader=cpu[6],decoder=cpu[5];
  if (get(sp-36)!==0x692255 || get(sp+16)!==id || get(sp+20)!==base ||
      get(sp+28)!==reader || get(sp+32)!==bytes || get(sp+36)!==0x10001 ||
      get(sp+40)!==rate || get(sp+48)!==0x100002 || !valid(reader,28) ||
      !valid(decoder,0x413c) || get(decoder)!==reader || get(reader)!==bytes/2304 ||
      get(reader+16)!==21 || get(reader+20) || guest[reader+24]!==1) return false;
  for (let i=0;i<voiceRoot.length;i++) if (guest[sp+92+i]!==voiceRoot.charCodeAt(i)) return false;
  const source=get(reader+8),size=get(reader+12);
  if (!valid(source,size) || size>209*512 || (source<base+bytes && base<source+size)) return false;
  const input=guest.subarray(source,source+size),offsets=packets(input,bytes/2304);
  if (!offsets) return false;
  const pcm=cache?.lookup(input) ?? await decode(input,offsets,codecs);
  if (!pcm) return false;
  guest.set(new Uint8Array(pcm.buffer),base);
  mem[reader/4+4]=size;
  guest[reader+24]=0;
  cpu[3]=base+pcm.byteLength;
  // Resume at Unlock, retaining the original receiver, length, decoder
  // destructors, clip timing, position controls and normal playback.
  cpu[8]=0x692294;
  const end=sp+92+guard.length+'00000000_1.mp3'.length;
  if (cache && !guest[end]) {
    const path=String.fromCharCode(...guest.subarray(sp+92,end));
    void cache.warm(path);
  }
  return true;
}
