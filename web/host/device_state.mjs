// Device state is in native DirectInput offsets. Keyboard keys and mouse
// buttons are level-triggered, while relative axes drain after a good read.
const invalid=0x80070057, notAcquired=0x8007000c, inputLost=0x8007001e;
export function deviceState(com,info,state,focused) {
  const {guest,span,put,get}=com;
  const keyboard=info.kind==='keyboard';
  const values=new Uint8Array(keyboard?256:20);
  const axes=new DataView(values.buffer);
  let ring=[],head=0,count=0,overflow=false,lost=false,drops=0;
  function clear() {
    values.fill(0);
    head=count=0;
    ring=[];
    overflow=false;
    state.active=false;
  }
  function receive(event) {
    if (event.type==='blur' && (state.flags&4)) {
      lost=lost || state.active;
      clear();
    }
    if (!state.active || event.kind!==state.kind) return;
    const {offset,value,time,seq}=event;
    if (!Number.isInteger(offset) || offset<0 || offset>=state.format) return;
    if (keyboard || offset>=12) {
      if (values[offset]===value) return;
      values[offset]=value;
    } else {
      if (!value || offset%4) return;
      axes.setInt32(offset,axes.getInt32(offset,true)+value,true);
    }
    const capacity=state.capacity;
    if (!capacity) return;
    if (count===capacity) {
      overflow=true;
      head=(head+1)%capacity;
      count--;
      drops++;
    }
    ring[(head+count)%capacity]={offset,value,time,seq};
    count++;
  }
  function call(name,[a,b,c,d],frame) {
    if (name==='Acquire') {
      if (!state.format || !state.flags) return invalid;
      if (state.active) return 1;
      if ((state.flags&4) && !focused()) return 0x80070005;
      lost=false;
      state.active=true;
      return 0;
    }
    if (name==='Unacquire') {
      const wasActive=state.active;
      clear();
      lost=false;
      return wasActive?0:1;
    }
    if (!state.active) return lost?inputLost:notAcquired;
    if (name==='Poll') return 1;
    if (name==='GetDeviceState') {
      if (a!==state.format || !span(b,a,frame)) return invalid;
      guest.set(values.subarray(0,a),b);
      if (!keyboard) values.fill(0,0,12);
      return 0;
    }
    if (name==='GetDeviceData') {
      if (!state.capacity) return 0x80040207;
      if (![16,20].includes(a) || !span(c,4,frame) || (d&~1)) return invalid;
      const n=Math.min(get(c),count);
      if (b && n && (!span(b,n*a,frame) || (b<c+4 && c<b+n*a))) return invalid;
      for (let i=0;b && i<n;i++) {
        const event=ring[(head+i)%state.capacity], p=b+a*i;
        put(p,event.offset);
        put(p+4,event.value);
        put(p+8,event.time);
        put(p+12,event.seq);
        if (a===20) put(p+16,0xffffffff);
      }
      put(c,n);
      const result=Number(overflow);
      if (!(d&1)) {
        head=(head+n)%state.capacity;
        count-=n;
        overflow=false;
      }
      return result;
    }
  }
  return {receive,call,stats:()=>({...state,lost,queued:count,drops})};
}
