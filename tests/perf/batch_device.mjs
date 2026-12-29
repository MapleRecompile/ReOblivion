// Exercise the actual Win32 callback and COM tables on a test display.
import assert from 'node:assert/strict';
import {ret,sp} from '../../tools/perf/scalar_batch.mjs';

const p=0x11000,out=0x12000;

function createWindow({rt,put,prepare,regs,call}) {
  const title=p+80;
  rt.guest.set(Buffer.from('Window\0'),title);
  const icon=call('LoadIconA',0x400000,101),brush=call('GetStockObject',4);
  [0,0x405b00,0,0,0x400000,icon,0,brush,0,title].forEach((v,i)=>put(p+4*i,v));
  assert.equal(call('RegisterClassA',p),0xc000);
  // Unlike the synthetic RET chains, the game's callbacks require the TEB stack.
  const top=rt.view.getUint32(rt.locals.teb(1)+4,true);
  prepare([['CreateWindowExA',0,title,title,0x10ca0000,0,0,646,504,0,0,0x400000,0]],top-1024);
  for (let i=0;i<32;i++) {
    const event=rt.step(65536);
    assert.ok(event.handled);
    if (regs[8]===ret) {
      assert.equal(event.symbol,'user32.dll!CreateWindowExA');
      assert.ok(event.eax);
      return event.eax;
    }
  }
  assert.fail('window callbacks did not complete');
}

export function deviceFixture(ctx,{readOnly=true,locked=false}={}) {
  const {rt,put,start,regs,call}=ctx;
  const get=q=>rt.view.getUint32(q,true);
  const hwnd=createWindow(ctx);
  const display={offline:false,presents:0,resize:()=>0,clear:()=>0,close(){},
    lost:()=>display.offline,present(){this.presents++;return 0;}};
  if (locked) Object.defineProperty(display,'lost',{configurable:false,writable:false});
  rt.attachDisplay(display,{constantReadOnly:readOnly});
  rt.guest.set(Buffer.from('d3d9.dll\0Direct3DCreate9\0'),p);
  const create=call('GetProcAddress',call('LoadLibraryA',p),p+9);
  function stack(seq,at=sp) {
    start(at);
    for (const [pc,...args] of seq) {
      assert.ok(pc);
      for (const v of [pc,ret,...args]) {put(at,v);at+=4;}
    }
    return at;
  }
  function invoke(row) {
    const end=stack([row]);
    const ev=rt.step();
    assert.equal(ev.handled,true,ev.reason);
    assert.equal(regs[4],end);
    assert.equal(regs[8],ret);
    return regs[0];
  }
  const owner=invoke([create,32]);
  [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+4*i,v));
  assert.equal(invoke([get(get(owner)+16*4),owner,0,1,hwnd,0x54,p,out]),0);
  const device=get(out),table=get(device);
  const dev=(slot,...args)=>[get(table+4*slot),device,...args];
  const issue=(slot,...args)=>assert.equal(invoke(dev(slot,...args)),0);
  return {display,device,table,get,dev,stack,issue};
}

export function program({rt,put},{display,issue,get}) {
  display.createBuffer=()=>({upload(){},destroy(){}});
  display.shaders={prepare:()=>({result:{reflection:{samplers:[]}}})};
  for (const [slot,token] of [[91,0xfffe0200],[106,0xffff0200]]) {
    put(p,token);put(p+4,0xffff);
    issue(slot,p,out);issue(slot+1,get(out));
  }
  rt.guest.set([0,0,0,0,2,0,0,0, 0,0,12,0,1,0,5,0, 255,0,0,0,17,0,0,0],p);
  issue(86,p,out);issue(87,get(out));
  issue(26,80,520,0,0,out,0);issue(100,0,get(out),0,20);
  issue(27,8,0,101,1,out,0);issue(104,get(out));
  issue(41);
}
