import assert from 'node:assert/strict';
import {dest,get,put,invoke} from './stream_fixture.mjs';

const descriptor=dest,output=dest+64,cursor=dest+128;
for (const tag of [0,...Array.from({length:32},(_,i)=>i+1),33,0xffffffff]) {
  const valid=tag>=1 && tag<=32;
  const count=valid?(tag-1)%4+1:0;
  const width=tag<=12?4:tag<=20?2:1;
  put(descriptor+4,tag);
  put(cursor,2);
  for (let i=0;i<7;i++) put(output+4*i,0xcdcdcdcd);
  invoke(descriptor,0x745460,output,cursor,32);
  assert.equal(get(cursor),2+count);
  for (let i=0;i<7;i++) assert.equal(get(output+4*i),
    i>=2 && i<2+count?width:0xcdcdcdcd,'tag '+tag+' at '+i);
}
console.log('32 component types, 12 dispatch tails and three invalid tags passed');
