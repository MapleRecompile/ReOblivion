import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import test from 'node:test';
import {runInNewContext} from 'node:vm';

const probe=readFileSync(new URL('engine_launch.mjs',import.meta.url),'utf8');
function browser(hash) {
  let worker,now=0,closed=0;
  const results=[];
  runInNewContext(probe,{
    Worker:class {
      constructor(){worker=this;}
      postMessage(){}
      terminate(){closed++;}
    },
    performance:{now:()=>now},location:{hash},
    document:{querySelector:()=>({transferControlToOffscreen:()=>({})})},
    fetch:async(url,{body})=>results.push(JSON.parse(body))
  });
  return {results,closed:()=>closed,send(ms,data){now=ms;worker.onmessage({data});}};
}

test('first Present time precedes durable page writes and worker termination',()=>{
  const b=browser('#balanced-io3');
  b.send(40,{frames:1,pace:{arrived:42,disk:{queued:42}}});
  assert.equal(b.closed(),0);
  b.send(53,{pagesFlushed:true,pace:{arrived:42,disk:{queued:0}}});
  assert.equal(b.closed(),1);
  assert.deepEqual(b.results,[{frames:1,ms:40,flushMs:13,pace:{arrived:42,disk:{queued:0}}}]);
});

test('reject network traffic during the drain and do not wait without a page worker',()=>{
  const b=browser('#balanced-io3-packed');
  b.send(5,{frames:1,pace:{arrived:12}});
  b.send(9,{pagesFlushed:true,pace:{arrived:13}});
  assert.match(b.results[0].error,/after Present/);
  const direct=browser('#balanced');
  direct.send(5,{frames:1});
  assert.deepEqual(direct.results,[{frames:1,ms:5}]);
  assert.equal(direct.closed(),1);
});
