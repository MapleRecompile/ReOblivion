// Installed only in a disposable Worker. Keep the original pending promise
// and observe its resolution without changing the scheduler's retry chain.
export function drawWaits(clock=()=>performance.now()) {
  let active=false,frame=0,live=0,rows=[],dropped=0;
  const seen=new WeakSet();
  const variants=new Set();
  return {
    start(){active=true;},
    present(n){frame=n;},
    observe(kind,ready,fields) {
      if(!active || seen.has(ready)) return ready;
      seen.add(ready);
      if(rows.length>=1024) {dropped++;return ready;}
      const row={kind,frame:frame+1};
      if(fields) {
        const key=JSON.stringify(fields);
        row.repeat=variants.has(key);
        variants.add(key);
        row.vertex=fields.vertex;
        row.pixel=fields.pixel;
        row.decl=fields.decl;
      }
      rows.push(row);
      live++;
      const begin=clock();
      const finish=()=>{row.us=Math.round((clock()-begin)*1000);live--;};
      ready.then(finish,finish);
      return ready;
    },
    take(){
      const data={rows,dropped,live};
      rows=[];
      dropped=0;
      return data;
    }
  };
}
export const waits=drawWaits();
