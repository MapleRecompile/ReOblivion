import {attachInput} from '../../web/input.mjs';

const report=data=>fetch('/result',{method:'POST',body:JSON.stringify(data)});
try {
  const canvas=document.querySelector('canvas'), outside=document.querySelector('button');
  const worker=new Worker('/tests/host/input-worker.mjs',{type:'module'});
  worker.onerror=e=>report({error:e.message});
  await new Promise((resolve,reject)=>{
    worker.onmessage=({data})=>data==='running'?resolve():reject(Error('missing player loop'));
  });
  worker.onmessage=({data})=>report(data);
  const bridge=attachInput(canvas,e=>worker.postMessage(e));
  const key=target=>target.dispatchEvent(new KeyboardEvent('keydown',
    {code:'KeyW',key:'w',bubbles:true,cancelable:true}));
  outside.focus();
  key(outside);
  canvas.focus();
  if (key(canvas)) throw Error('game key not handled');
  const box=canvas.getBoundingClientRect();
  canvas.dispatchEvent(new MouseEvent('mousemove',{movementX:5,movementY:-3,
    clientX:box.left+40,clientY:box.top+20}));
  canvas.dispatchEvent(new MouseEvent('mousedown',{button:2}));
  window.dispatchEvent(new MouseEvent('mouseup',{button:2}));
  canvas.dispatchEvent(new WheelEvent('wheel',{deltaMode:1,deltaY:3,cancelable:true}));
  outside.focus();
  key(canvas);
  bridge.detach();
  if (canvas.hasAttribute('tabindex')) throw Error('canvas tab order not restored');
  canvas.tabIndex=0;
  canvas.focus();
  key(canvas);
  worker.postMessage({type:'finish'});
} catch (e) { report({error:String(e)}); }
