import {musicFrames} from '../../web/host/media_graph.mjs';
import {musicOutput} from '../../web/music.mjs';

// Compare one continuous decode with the worker's 64 KiB page boundaries.
// Keep both renders private in memory. Only aggregate measurements leave it.
async function render(input,page) {
  const samples=musicFrames(input,false).count*1152;
  const context=new OfflineAudioContext(2,samples+3528,44100);
  const mixer=musicOutput(context),send=(type,args)=>mixer.receive({id:1,type,...args});
  send('open',{volume:0});
  send('run');
  let pos=0,start=0,tail=new Uint8Array();
  while (pos<input.length) {
    const part=input.subarray(pos,pos+page);
    const all=new Uint8Array(tail.length+part.length);
    all.set(tail);all.set(part,tail.length);pos+=part.length;
    const {offset,count}=musicFrames(all,false);
    send('data',{start,last:pos===input.length,bytes:all.subarray(0,offset)});
    start+=count*1152;tail=all.slice(offset);
  }
  const stats=await mixer.finish();
  const audio=await context.startRendering();
  mixer.close();
  if (stats.decoded!==samples || stats.underruns || !stats.nonzero) throw Error('decoder or scheduling gap');
  return {audio,stats};
}

async function check() {
  const input=new Uint8Array(await (await fetch('/input')).arrayBuffer());
  const one=await render(input,input.length),split=await render(input,65536);
  const channels=[0,1].map(i=>{
    const a=one.audio.getChannelData(i),b=split.audio.getChannelData(i);
    let active=0,peak=0;
    for (let j=0;j<a.length;j++) {
      if (!Number.isFinite(a[j]) || a[j]!==b[j]) throw Error('audio mismatch at '+j);
      if (a[j]!==0) active++;
      peak=Math.max(peak,Math.abs(a[j]));
    }
    if (!active) throw Error('silent channel');
    return {active,peak};
  });
  return {bytes:input.length,frames:split.stats.decoded,packets:split.stats.packets,channels};
}

let result;
try {result=await check();} catch (e) {result={error:String(e)};}
await fetch('/result',{method:'POST',body:JSON.stringify(result)});
