// Synthetic, deterministic compression blocks only. Test the original decoder
// on the same view and layout as the candidate without loading game files.
import {fileURLToPath} from 'node:url';
import {expandBC as original} from './bc_reference.mjs';
import {expandBC} from '../../web/host/d3dx.mjs';

export const formats={BC1:0x31545844,BC2:0x33545844,BC3:0x35545844};

export function fixture(format,w,h,count,padded=false) {
  const stride=format===formats.BC1?8:16;
  const levels=[],dest=[];
  let offset=128,out=0;
  for (let i=0;i<count;i++) {
    const pitch=Math.ceil(w/4)*stride+(padded?3:0),row=w*4+(padded?5:0);
    levels.push({w,h,offset,pitch});
    dest.push({offset:out,pitch:row});
    offset+=pitch*Math.ceil(h/4);
    out+=row*h;
    w=Math.max(1,w>>1);
    h=Math.max(1,h>>1);
  }
  const pad=padded?7:0;
  const data=new Uint8Array(offset+pad*2).subarray(pad,offset+pad);
  const make=()=>new Uint8Array(out+pad*2).fill(0xa5).subarray(pad,out+pad);
  let seed=167;
  for (let i=0;i<data.length;i++) {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    data[i]=seed>>>24;
  }
  return {data,info:{format,levels},layout:{levels:dest},a:make(),b:make()};
}

export function verify({data,info,layout,a,b}) {
  const source=data.slice();
  original(data,info,a,layout);
  expandBC(data,info,b,layout);
  if (!Buffer.from(source).equals(data)) throw Error('compressed bytes mutated');
  const old=Buffer.from(a.buffer),next=Buffer.from(b.buffer);
  if (!old.equals(next)) {
    const index=old.findIndex((x,i)=>x!==next[i]);
    throw Error('BC output mismatch at '+index+' expected '+old[index]+' got '+next[index]);
  }
}

function measure(item,repeats) {
  const {data,info,layout,a,b}=item;
  function time(fn,target) {
    const start=performance.now();
    for (let i=0;i<repeats;i++) fn(data,info,target,layout);
    return Math.round((performance.now()-start)*1000);
  }
  verify(item);
  for (let i=0;i<2;i++) {
    time(original,a);
    time(expandBC,b);
  }
  const pairs=[];
  for (let i=0;i<10;i++) {
    const row=[];
    if (i%2) {
      row[1]=time(expandBC,b);
      row[0]=time(original,a);
    } else {
      row[0]=time(original,a);
      row[1]=time(expandBC,b);
    }
    pairs.push(row);
  }
  verify(item);
  const ratios=pairs.map(([old,next])=>old/next).sort((x,y)=>x-y);
  return {repeats,pairs,wins:ratios.filter(n=>n>1).length,
    medianSpeedup:Math.round((ratios[4]+ratios[5])*500)/1000};
}

if (process.argv[1]===fileURLToPath(import.meta.url)) {
  const rows=[];
  for (const [width,mips,repeats] of [[32,4,512],[256,1,12],[512,7,3]]) {
    for (const [name,format] of Object.entries(formats))
      rows.push({name,width,mips,...measure(fixture(format,width,width,mips),repeats)});
  }
  console.log(JSON.stringify({node:process.version,arch:process.arch,
    mode:'Synthetic CPU decode only. Pair columns are original and candidate microseconds, alternating execution order.',
    rows},null,2));
}
