// Use full 1 MiB blocks in the preceding snapshot as anchors. The client still receives
// a standalone module and needs neither the old release nor a patch decoder.
import {createHash} from 'node:crypto';

const block=1<<20,radius=1<<18,maxRows=400;

function split(lengths,size) {
  for (;size>0;size-=block) lengths.push(Math.min(size,block));
  return lengths;
}

async function fill(file,bytes,position,start=0) {
  while (start<bytes.length) {
    const {bytesRead}=await file.read(bytes,start,bytes.length-start,position+start);
    if (!bytesRead) throw Error('truncated engine during anchor search');
    start+=bytesRead;
  }
}

// When two generations of compression boundaries are available, recover
// the parent's actual offsets before searching for its unchanged blocks.
// Acquired snapshots are local files with explicit-position reads.
export function anchoredSource(parent,earlier) {
  return async()=>{
    const base=await parent();
    try {
      const old=await earlier();
      try {
        return {...base,lengths:await engineLengths(base,old)};
      } finally {await old.file.close();}
    } catch (e) {
      await base.file.close();
      throw e;
    }
  };
}

export async function engineLengths(current,previous) {
  for (const {size} of previous?[current,previous]:[current])
    if (!Number.isSafeInteger(size) || size<8 || size>maxRows*block) throw RangeError('engine size');
  if (!previous) return split([],current.size);

  const prior=previous.lengths??split([],previous.size);
  if (!Array.isArray(prior) || prior.length>maxRows ||
      prior.some(n=>!Number.isSafeInteger(n) || n<1 || n>block) ||
      prior.reduce((sum,n)=>sum+n,0)!==previous.size) throw Error('invalid previous engine lengths');
  const lengths=[],hash=createHash('sha256');
  // A large code insertion can shift the entire data and names sections.
  // Extend only toward the observed size change. Keep the opposite margin
  // and the small-update layout unchanged. Always verify whole blocks.
  const delta=current.size-previous.size;
  const before=delta < -radius ? 2*radius : radius;
  const after=delta > radius ? 2*radius : radius;
  const anchor=Buffer.allocUnsafe(block),window=Buffer.allocUnsafe(block+before+after);
  let cursor=0,shift=0,shifted=false,windowStart=0,windowEnd=0;
  let next=0;
  for (const length of prior) {
    const pos=next;
    next+=length;
    const bytes=anchor.subarray(0,length);
    await fill(previous.file,bytes,pos);
    hash.update(bytes);
    // Even if the row budget is exhausted, verify the entire previous file.
    if (bytes.length<block || lengths.length>=maxRows) continue;
    const start=Math.max(cursor,pos-before),end=Math.min(current.size,pos+block+after);
    if (end-start<block) continue;

    // The search advances monotonically. Carry the overlap to avoid reading
    // the same bytes twice on consecutive misses.
    const overlap=Math.max(0,windowEnd-start);
    if (overlap) window.copy(window,0,start-windowStart,windowEnd-windowStart);
    const range=window.subarray(0,end-start);
    await fill(current.file,range,start,overlap);
    windowStart=start;
    windowEnd=end;

    // Prefer fixed boundaries in repeated data, then the last displacement.
    const aligned=pos-start;
    const matches=i=>i>=0 && i+block<=range.length && range.subarray(i,i+block).equals(anchor);
    const index=matches(aligned)?aligned:
      shift && matches(aligned+shift)?aligned+shift:range.indexOf(anchor);
    if (index<0) continue;
    shift=index-aligned;
    shifted ||= shift!==0 || pos%block!==0;
    split(lengths,start+index-cursor);
    lengths.push(block);
    cursor=start+index+block;
  }
  const extra=await previous.file.read(anchor,0,1,previous.size);
  if (extra.bytesRead || hash.digest('hex')!==previous.sha) throw Error('previous engine changed');
  split(lengths,current.size-cursor);
  return shifted && lengths.length<=maxRows?lengths:split([],current.size);
}
