export const globalPtr=0xae7144;

export function makeInit(put,regs,base,reset) {
  return function init({length=10,changed=-1,offset=0,watch=0,alias='',cycle=false,trap='',other=false}={}) {
    reset(watch);
    const sp=alias==='global'?globalPtr+28:base+1024+offset;
    const obj=alias==='object'?sp-12:base+128+offset;
    const vt=alias==='vtable'?sp-0x68:base+2048+offset;
    const head=alias==='node'?sp-28:base+2304+offset;
    put(globalPtr,obj);put(obj,trap==='vtable'?0x40000000:vt);
    put(vt+0x64,other?0x456789:0x6dfe40);
    for(let i=0;i<length;i++) {
      const node=head+16*i;
      const key=alias==='slot'?(sp-8-obj-0x120)/8:i%13;
      const value=0xabcdef00+key;
      put(obj+0x120+8*key,value);
      put(node,trap==='index'&&i===2?0x8000000:key);
      put(node+4,i===changed?value+1:value);
      put(node+8,trap==='node'&&i===1?0x40000000:i+1<length?node+16:cycle?head:0);
    }
    regs.set([0x44332211,0x100,0x891,0x12345678,sp,0xff00ff00,head,0x76543210,0x6d7510]);
  };
}
