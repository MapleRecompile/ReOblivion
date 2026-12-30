import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import test from 'node:test';
import {setImmediate as flush} from 'node:timers/promises';
import {createSession} from '../../web/r2/transport.mjs';

const report = new URL('../../reports/tes4-1.0.228-cb6aa2fb/outdoor-list-miss-compact-sound-io3-120s-1920x1080-7059923b76d0-local.json', import.meta.url);
const page = 65536;
const slots = bytes => Math.ceil(bytes / 4096);

// Per-page encode_sound(compact=True) lengths, in logical order. Receipts
// can arrive out of order. Only the guest ranges give the enqueue order.
const sizes = new Map([
  [533,36784], [534,47634], [535,60290], [536,55339], [537,53718],
  [538,51668], [539,48390], [540,40730], [541,44624],
  [464,18380], [465,40683], [466,38378], [467,40635], [468,29153]
]);

function workload() {
  const {assets,soak} = JSON.parse(readFileSync(report)).reload;
  assert.equal(assets.readWindow.width,3);
  assert.equal(assets.pace.profile,'balanced-audio');
  assert.equal(assets.pace.rate,2097152);
  const rows = key => soak.slice(1).flatMap(s => s.demand[key]).filter(r => r[0]===2070);
  const seen = new Set();
  const groups = rows('soundReads').map(([,end,start,length,,count]) => {
    assert.equal(end,2070);
    const group = [];
    for (let p=Math.floor(start/page); p*page<start+length; p++) {
      if (!seen.has(p)) group.push(p);
      seen.add(p);
    }
    assert.equal(group.length,count);
    return group;
  });
  assert.deepEqual(groups.map(g=>g.length),[3,2,2,2,3,2]);
  assert.deepEqual(groups.flat(),[...sizes.keys()]);
  assert.deepEqual(rows('soundReceipts').map(r=>r.slice(1)).sort(),
    groups.flat().map(p=>[p,page]).sort());
  return groups;
}

test('frame 2070 reaches the rolling-window lower bound with six serial sound reads',async t=>{
  const groups = workload();
  const charges = groups.map(g=>g.reduce((n,p)=>n+slots(sizes.get(p)),0));
  assert.deepEqual(charges,[36,28,25,21,25,18]);
  t.mock.timers.enable({apis:['Date','setTimeout'],now:0});

  for (const delay of [1,5,20,40,80]) {
    const starts = [];
    let arrived = 0;
    const {transport} = createSession({
      pacing:{profile:'balanced-audio',clock:Date.now,concurrency:3}, retries:0,
      onTransfer(kind,n) {
        if (kind==='arrival') arrived+=n;
      },
      async fetchImpl(url,{headers}) {
        // Synthetic nonoverlapping offsets keep the hole between clips.
        const p = Number(headers.Range.slice(6).split('-')[0])/page;
        const n = sizes.get(p);
        assert.equal(headers.Range,`bytes=${p*page}-${p*page+n-1}`);
        starts.push({at:Date.now(),p,n});
        await new Promise(resolve=>setTimeout(resolve,delay));
        return new Response(new Uint8Array(n),{status:206,
          headers:{'Content-Range':`bytes ${headers.Range.slice(6)}/${542*page}`}});
      }
    });
    t.mock.timers.tick(500); // full credit, no preceding traffic
    const start = Date.now();
    for (const group of groups) {
      let done = false;
      const before = starts.length;
      const options = {priority:'blocking',pageGroup:{}};
      const wait = Promise.all(group.map(p=>transport.readRange('sound',
        p*page,p*page+sizes.get(p),542*page,options))).finally(()=>{done=true;});
      await flush();
      while (!done && Date.now()-start<1000) {
        t.mock.timers.tick(1);
        await flush();
      }
      assert.ok(done);
      await wait;
      assert.deepEqual(starts.slice(before).map(s=>s.p).sort(),[...group].sort());
    }
    assert.equal(arrived,606406);
    assert.equal(transport.stats().flight,0);
    for (const {at} of starts) for (const [width,limit] of [[100,64],[1000,512]]) {
      const used = starts.reduce((sum,s)=>sum+(s.at<=at && at-s.at<width ? slots(s.n) : 0),0);
      assert.ok(used<=limit);
    }
    // The first five reads consume 135 slots. Read 5 must reach a third
    // window before read 6, with 101 ms per expiry on the integer clock.
    const lower = Math.max(6*delay,202+2*delay);
    assert.equal(Date.now()-start,lower,`delay=${delay}`);
  }
});
