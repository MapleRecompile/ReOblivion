import {inputEvents} from '../../web/host/input_events.mjs';
import {yieldTask} from '/turn.mjs';

const events=inputEvents(()=>0), records=[];
events.subscribe(({kind,offset,value})=>records.push([kind,offset,value]));
let point,finished=false,expired=false;
self.onmessage=({data})=>{
  if (data.type==='finish') {
    finished=true;
    return postMessage({records,point,duringLoop:!expired});
  }
  if (data.type==='mousemove') point=[data.x,data.y];
  events.receive(data);
};

// Cover the quiet menu case with no I/O to break the chain. Run outside
// module evaluation so the Worker can dispatch the canvas messages.
async function pump() {
  const start=performance.now();
  postMessage('running');
  while (!finished && performance.now()-start<1500) {
    const end=performance.now()+2;
    while (performance.now()<end) {}
    await yieldTask();
  }
  expired=true;
}
pump();
