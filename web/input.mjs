// Attach to the player canvas only. Send plain records to a Worker or directly
// to runtime.receiveInput. Do not forward page events from unrelated controls.
export function attachInput(canvas,send) {
  const doc=canvas.ownerDocument, win=doc.defaultView;
  const controller=new AbortController();
  const on=(target,type,handler)=>target.addEventListener(type,handler,{signal:controller.signal});
  const original=canvas.getAttribute('tabindex');
  if (canvas.tabIndex<0) canvas.tabIndex=0;
  let active=false, fractionX=0,fractionY=0,fractionWheel=0;
  const down=new Set();
  function focus(value) {
    if (active===value) return;
    active=value;
    down.clear();
    fractionX=fractionY=fractionWheel=0;
    send({type:active?'focus':'blur'});
  }
  const sync=()=>focus(!doc.hidden && doc.hasFocus() && doc.activeElement===canvas);
  on(canvas,'focus',sync);
  on(canvas,'blur',()=>focus(false));
  on(win,'blur',()=>focus(false));
  on(win,'focus',sync);
  on(doc,'visibilitychange',sync);
  for (const type of ['keydown','keyup']) on(canvas,type,e=>{
    if (!active || e.isComposing || !e.code || e.metaKey) return;
    send({type,code:e.code,key:e.key?.length===1?e.key:'',repeat:e.repeat});
    if (!e.ctrlKey && !e.altKey && e.code!=='Tab' && e.code!=='Escape') e.preventDefault();
  });
  function position(e) {
    const rect=canvas.getBoundingClientRect();
    const coord=(v,scale,size)=>Math.max(0,Math.min(size-1,Math.floor(v*size/Math.max(1,scale))));
    return {x:coord(e.clientX-rect.left,rect.width,canvas.width),
            y:coord(e.clientY-rect.top,rect.height,canvas.height)};
  }
  on(canvas,'mousedown',e=>{
    canvas.focus({preventScroll:true});
    if (active) {
      down.add(e.button);
      send({type:e.type,button:e.button,...position(e)});
    }
  });
  // Only deliver a release outside the element if its press began on canvas.
  on(win,'mouseup',e=>{
    if (down.delete(e.button) && active) send({type:e.type,button:e.button,...position(e)});
  });
  on(canvas,'mousemove',e=>{
    if (!active) return;
    fractionX+=e.movementX;
    fractionY+=e.movementY;
    const dx=Math.trunc(fractionX), dy=Math.trunc(fractionY);
    fractionX-=dx;
    fractionY-=dy;
    send({type:e.type,dx,dy,...position(e)});
  });
  on(canvas,'wheel',e=>{
    if (!active) return;
    const units=[1.2,40,120][e.deltaMode];
    if (!units || !Number.isFinite(e.deltaY)) return;
    fractionWheel-=e.deltaY*units;
    const wheel=Math.trunc(fractionWheel);
    fractionWheel-=wheel;
    if (wheel) send({type:e.type,wheel,...position(e)});
    e.preventDefault();
  });
  on(canvas,'contextmenu',e=>{ if (active) e.preventDefault(); });
  if (doc.activeElement===canvas && doc.hasFocus() && !doc.hidden) sync();
  else send({type:'blur'});
  return {
    requestPointerLock() {
      if (!active || controller.signal.aborted) throw Error('inactive game canvas');
      return canvas.requestPointerLock();
    },
    releasePointerLock() { if (doc.pointerLockElement===canvas) doc.exitPointerLock(); },
    detach() {
      if (controller.signal.aborted) return;
      controller.abort();
      focus(false);
      if (doc.pointerLockElement===canvas) doc.exitPointerLock();
      if (original===null) canvas.removeAttribute('tabindex');
      else canvas.setAttribute('tabindex',original);
    }
  };
}
