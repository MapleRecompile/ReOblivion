// Profile-specific x86 fixture. Guest register order is EAX ECX EDX EBX.
// TSC runs at a nominal 1 GHz on the same timeline as QPC.
const vendor=new DataView(new TextEncoder().encode('ReOblivion86').buffer);
const features=(1<<0)|(1<<4)|(1<<15)|(1<<23)|(1<<24)|(1<<25)|(1<<26);
export function timestamp(time) {
  const ticks=BigInt(time.microseconds())*1000n;
  return [Number(ticks&0xffffffffn),Number((ticks>>32n)&0xffffffffn)];
}
export function resumeQuery(w,registers,time,pc,reason) {
  if (!w.resume_cpu) return false;
  let result;
  if (reason===7) {
    switch (registers[0]) {
      case 0: result=[1,vendor.getUint32(8,true),vendor.getUint32(4,true),vendor.getUint32(0,true)]; break;
      case 1: result=[0x000006a0,0,features,0]; break;
      case 0x80000000: result=[0,0,0,0]; break; // No extended feature leaves in this fixture.
      default: return false;
    }
  } else if (reason===6) {
    const [lo,hi]=timestamp(time);
    result=[lo,registers[1],hi,registers[3]];
  } else return false;
  if (!w.resume_cpu(pc,reason)) throw Error('CPU continuation mismatch');
  registers.set(result);
  return true;
}
