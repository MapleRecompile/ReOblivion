// A private XP desktop in logical pixels. Only the verified main module is
// mounted. GDI and USER handles never leave this guest process.
const moduleBase=0x400000, blackBrush=0x64000004, applicationIcon=0x64000101;
const words=new Map([['LoadIconA',2],['RegisterClassA',1],['AdjustWindowRect',3],
  ['CreateWindowExA',12],['DefWindowProcA',4],['GetClientRect',2],['GetActiveWindow',0],
  ['SwapMouseButton',1],['GetDoubleClickTime',0]]);
const u32=(view,p)=>view.getUint32(p,true);

// Search the mapped PE resource directory by numeric type, ID and language.
// Do not export bitmap data. Hold the selected resource by guest address.
export function iconResource(guest,id) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const root=moduleBase+0x757000, size=5576;
  if (root+size>guest.length) throw Error('missing resource section');
  function check(p,n) {
    if (p<root || p+n>root+size) throw Error('invalid resource bounds');
    return p;
  }
  const get=p=>u32(view,check(p,4));
  const word=p=>view.getUint16(check(p,2),true);
  function lookup(type,number) {
    let dir=root;
    for (const [level,key] of [type,number,1033].entries()) {
      const n=word(dir+14), first=dir+16+8*word(dir+12);
      check(first,n*8);
      let addr;
      for (let i=0;i<n;i++) if (get(first+8*i)===key) addr=get(first+8*i+4);
      if (addr===undefined) return;
      if (Boolean(addr>>>31)!==(level!==2)) throw Error('invalid resource hierarchy');
      dir=check(root+(addr&0x7fffffff),16);
    }
    const bytes=get(dir+4);
    return {ptr:check(moduleBase+get(dir),bytes),bytes};
  }
  const group=lookup(14,id);
  if (!group) return;
  const p=group.ptr;
  if (group.bytes<6 || word(p)!==0 || word(p+2)!==1 || group.bytes!==6+14*word(p+4))
    throw Error('invalid icon group');
  let best;
  for (let i=p+6;i<p+group.bytes;i+=14) {
    if (guest[i]!==32 || guest[i+1]!==32) continue;
    const depth=word(i+6);
    if (best && best.depth>=depth) continue;
    const item=lookup(3,word(i+12));
    if (!item || item.bytes!==get(i+8) || item.bytes<40 || get(item.ptr)!==40 ||
        get(item.ptr+4)!==32 || get(item.ptr+8)!==64 || word(item.ptr+14)!==depth)
      throw Error('invalid icon bitmap');
    best={...item,depth};
  }
  return best;
}

export function windowClasses(guest,windows=new Map()) {
  let next=0x65000000,active=0,swapped=false;
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const classes=new Map();
  let icon;
  function check(p,n,frame) {
    if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
      throw RangeError('window buffer');
  }
  function text(p) {
    check(p,1);
    const data=guest.subarray(p,p+256), n=data.indexOf(0);
    if (n<0 || data.subarray(0,n).some(c=>c>127)) throw Error('unsupported window text');
    return String.fromCharCode(...data.subarray(0,n));
  }
  const gdi={dll:'gdi32.dll',words:n=>n==='GetStockObject'?1:undefined,
    call:(name,[index])=>index===4?{eax:blackBrush}:{pending:'unsupported stock object'}};
  function struct(...values) {
    const data=new Uint8Array(values.length*4), v=new DataView(data.buffer);
    values.forEach((x,i)=>v.setUint32(4*i,x,true));
    return data;
  }
  function message(win,msg,wp=0,lp=0,data) {
    return {target:win.proc,args:[win.hwnd,msg,wp,data?null:lp],data};
  }
  function* create(win,args) {
    const [exStyle,klass,title,style,x,y,width,height,parent,menu,instance,param]=args;
    const {hwnd}=win;
    windows.set(hwnd,win);
    const limits=struct(0,0,1024,768,0,0,112,24,1030,792);
    yield message(win,0x24,0,0,limits); // WM_GETMINMAXINFO
    const createStruct=struct(param,instance,menu,parent,height,width,y,x,style,title,klass,exStyle);
    const nc=yield message(win,0x81,0,0,createStruct);
    if (!nc.eax) { windows.delete(hwnd); return 0; }
    const rect=struct(x,y,x+width,y+height);
    const calc=yield message(win,0x83,0,0,rect);
    const v=new DataView(calc.data.buffer,calc.data.byteOffset,16);
    win.clientWidth=v.getInt32(8,true)-v.getInt32(0,true);
    win.clientHeight=v.getInt32(12,true)-v.getInt32(4,true);
    const created=yield message(win,1,0,0,nc.data);
    if (created.eax===0xffffffff) { windows.delete(hwnd); return 0; }
    if (style&0x10000000) {
      win.visible=true;
      active=hwnd;
      yield message(win,0x18,1);
      yield message(win,5,0,(win.clientHeight*65536+win.clientWidth)>>>0);
      yield message(win,3,0,((y+21)*65536+((x+3)&65535))>>>0);
    }
    return hwnd;
  }
  function call(name,args,thread,frame) {
    const [p,b,c,d]=args;
    if (name==='CreateWindowExA') {
      const [exStyle,klass,title,style,x,y,width,height,parent,menu,instance,param]=args;
      if (exStyle || parent || menu || param || style!==0x10ca0000 ||
          width<6 || height<24 || width>16384 || height>16384 || x || y)
        return {pending:'unsupported top-level window'};
      const record=classes.get(text(klass).toLowerCase());
      if (!record || record.instance!==instance) return {eax:0,error:1407};
      if (next>=0x66000000) return {eax:0,error:8};
      const hwnd=next;
      next+=4;
      const win={...record,hwnd,thread,title:text(title),style,x,y,width,height,visible:false,
        clientWidth:0,clientHeight:0};
      return {sequence:create(win,args)};
    }
    if (name==='GetDoubleClickTime') return {eax:500};
    if (name==='SwapMouseButton') {
      const previous=swapped;
      swapped=Boolean(p);
      return {eax:Number(previous)};
    }
    if (name==='GetActiveWindow') return {eax:active};
    if (name==='GetClientRect') {
      const win=windows.get(p);
      if (!win) return {eax:0,error:1400};
      check(b,16,frame);
      guest.set(struct(0,0,win.clientWidth,win.clientHeight),b);
      return {eax:1};
    }
    if (name==='DefWindowProcA') {
      if (!windows.has(p)) return {eax:0,error:1400};
      if (b===0x81) return {eax:1};
      if (b===0x83 && !c) {
        check(d,16,frame);
        [3,21,-3,-3].forEach((delta,i)=>{
          const q=d+i*4;
          view.setInt32(q,view.getInt32(q,true)+delta,true);
        });
        return {eax:0};
      }
      if ([1,3,5,0x18,0x24].includes(b)) return {eax:0};
      return {pending:'unsupported default window message'};
    }
    if (name==='LoadIconA') {
      if (p!==moduleBase || b!==101) return {pending:'unmounted icon'};
      icon??=iconResource(guest,b);
      return icon?{eax:applicationIcon}:{eax:0,error:1814};
    }
    if (name==='RegisterClassA') {
      check(p,40,frame);
      const [style,proc,clsExtra,wndExtra,instance,hIcon,cursor,background,menu,title]=
        Array.from({length:10},(_,i)=>u32(view,p+4*i));
      if (proc!==0x405b00 || instance!==moduleBase || !icon || hIcon!==applicationIcon ||
          cursor || clsExtra || wndExtra || menu || background!==blackBrush)
        return {pending:'unsupported window class'};
      const className=text(title), key=className.toLowerCase();
      if (!key) return {eax:0,error:87};
      if (classes.has(key)) return {eax:0,error:1410};
      const atom=0xc000+classes.size;
      if (atom>0xffff) return {eax:0,error:8};
      classes.set(key,{style,proc,instance,hIcon,cursor,background,className,atom});
      return {eax:atom};
    }
    if (name==='AdjustWindowRect') {
      if (b!==0xca0000 || c) return {pending:'unsupported window frame'};
      check(p,16,frame);
      // 96 dpi classic fixture, 3 px dialog border, 18 px caption.
      [-3,-21,3,3].forEach((delta,i)=>{
        const q=p+4*i;
        view.setInt32(q,view.getInt32(q,true)+delta,true);
      });
      return {eax:1};
    }
    throw Error('unknown window call');
  }
  const user={dll:'user32.dll',words:n=>words.get(n),call};
  return {user,gdi,classes,windows,swapped:()=>swapped};
}
