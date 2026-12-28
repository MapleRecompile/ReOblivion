// Disposable trial. Keep resource identities local to one program renderer.
// No shader text, guest pointers or GPU handles are returned in the report.
const draw='@com!IDirect3DDevice9#82.DrawIndexedPrimitive';
const tags=new WeakMap(),pending=new Map();
let starts={},wakes=[];

export function tag(ready,kind) {
  tags.set(ready,kind);
  starts[kind]=(starts[kind]??0)+1;
}

// The scheduler returns the actual preparation promise on the blocked turn.
// A later Promise.race exposes only the winning thread and import.
export function blocked(stop) {
  if (stop.symbol===draw) pending.set(stop.thread,{site:stop.site,kind:tags.get(stop.ready)});
}

export function wake(frame,ms,source) {
  if (source.symbol!==draw) return;
  const {site,thread}=source,row=pending.get(thread);
  pending.delete(thread);
  const kind=row?.site===site?row.kind:undefined;
  wakes.push([frame,thread,site,kind??'unknown',Math.round(ms*1000)]);
}

export function take() {
  const out={starts,wakes};
  starts={};
  wakes=[];
  return out;
}

function remember(cache,key,value,limit) {
  cache.set(key,value);
  if (cache.size>limit) cache.delete(cache.keys().next().value);
}

// Production declarations are private snapshots of six unsigned fields.
// Do not alias malformed test input by JSON coercion (null, NaN, holes).
function signature(elements) {
  if (!Array.isArray(elements) || !elements.length || elements.length>64) return;
  for (const element of elements) {
    if (!Array.isArray(element) || element.length!==6) return;
    for (const v of element) if (!Number.isInteger(v) || v<0 || v>65535) return;
  }
  return JSON.stringify(elements);
}

export function keys() {
  const history=new Map(),canonical=new Map(),known=new WeakMap();
  return {
    declaration(elements) {
      const found=known.get(elements);
      if (found) return found;
      const key=signature(elements);
      if (!key) return elements;
      const row=canonical.get(key)??elements;
      remember(canonical,key,row,256);
      known.set(elements,row);
      return row;
    },
    link(ready,fields,elements) {
      // Diagnostic history can outlive the real FIFO. A repeat is not
      // necessarily a hit in a 256-entry cache. Store only small scalars.
      const key=JSON.stringify({...fields,decl:signature(elements)??fields.decl,
        indexSize:fields.strip?fields.indexSize:0});
      const prev=history.get(key);
      let kind='new';
      if (prev) {
        const decl=prev.decl!==fields.decl,index=prev.indexSize!==fields.indexSize;
        kind=decl?(index?'both':'declaration'):(index?'index':'repeat');
      }
      remember(history,key,{decl:fields.decl,indexSize:fields.indexSize},512);
      tag(ready,'program-'+kind);
    }
  };
}
