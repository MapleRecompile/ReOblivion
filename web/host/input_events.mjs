// Physical US keyboard positions, independent of text composition.
const scans=new Map();
function keys(first,names) {
  names.split(' ').forEach((code,i)=>scans.set(code,first+i));
}
keys(1,'Escape Digit1 Digit2 Digit3 Digit4 Digit5 Digit6 Digit7 Digit8 Digit9 Digit0 Minus Equal Backspace Tab');
keys(16,'KeyQ KeyW KeyE KeyR KeyT KeyY KeyU KeyI KeyO KeyP BracketLeft BracketRight Enter ControlLeft');
keys(30,'KeyA KeyS KeyD KeyF KeyG KeyH KeyJ KeyK KeyL Semicolon Quote Backquote ShiftLeft Backslash');
keys(44,'KeyZ KeyX KeyC KeyV KeyB KeyN KeyM Comma Period Slash ShiftRight NumpadMultiply AltLeft Space CapsLock');
keys(59,'F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 NumLock ScrollLock');
keys(71,'Numpad7 Numpad8 Numpad9 NumpadSubtract Numpad4 Numpad5 Numpad6 NumpadAdd Numpad1 Numpad2 Numpad3 Numpad0 NumpadDecimal');
keys(86,'IntlBackslash F11 F12');
keys(156,'NumpadEnter ControlRight');
keys(181,'NumpadDivide PrintScreen');
keys(184,'AltRight');
keys(197,'Pause');
keys(199,'Home ArrowUp PageUp');
keys(203,'ArrowLeft Clear ArrowRight');
keys(207,'End ArrowDown PageDown Insert Delete');
keys(219,'MetaLeft MetaRight ContextMenu');

export function inputEvents(now) {
  const listeners=new Set();
  let focused=true,seq=0;
  function receive(event) {
    const {type}=event;
    const time=Math.floor(now())>>>0;
    const send=(kind,offset,value)=>{
      seq=(seq+1)>>>0;
      const item={type,kind,offset,value,time,seq};
      for (const listener of listeners) listener(item);
    };
    if (type==='focus' || type==='blur') {
      if (focused===(type==='focus')) return;
      focused=type==='focus';
      send('focus',0,Number(focused));
      return;
    }
    if (!focused) return;
    if (type==='keydown' || type==='keyup') {
      const key=scans.get(event.code);
      if (key && !(event.repeat && type==='keydown')) send('keyboard',key,type==='keydown'?128:0);
    } else if (type==='mousedown' || type==='mouseup') {
      if (!Number.isInteger(event.button) || event.button<0 || event.button>7) return;
      const button=[0,2,1][event.button]??event.button;
      send('mouse',12+button,type==='mousedown'?128:0);
    } else if (type==='mousemove' || type==='wheel') {
      const delta=(offset,n)=>{
        if (Number.isFinite(n) && Math.abs(n)<=0x7fffffff && Math.trunc(n))
          send('mouse',offset,Math.trunc(n));
      };
      if (type==='wheel') delta(8,event.wheel);
      else { delta(0,event.dx); delta(4,event.dy); }
    }
  }
  return {receive,focused:()=>focused,subscribe(fn) {
    listeners.add(fn);
    return ()=>listeners.delete(fn);
  }};
}
