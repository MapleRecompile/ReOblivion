import {inputEvents} from '../../web/host/input_events.mjs';

const events=inputEvents(()=>0), records=[];
events.subscribe(({kind,offset,value})=>records.push([kind,offset,value]));
let point;
self.onmessage=({data})=>{
  if (data.type==='finish') return postMessage({records,point});
  if (data.type==='mousemove') point=[data.x,data.y];
  events.receive(data);
};
