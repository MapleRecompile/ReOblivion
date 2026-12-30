import test from 'node:test';
import assert from 'node:assert/strict';
import {setImmediate as flush} from 'node:timers/promises';
import {createSession} from '../../web/r2/transport.mjs';
import {createPacer} from '../../web/r2/pacing.mjs';

const page=65536,profile='balanced-audio',priority='blocking',pageGroup={};
const audio={priority,pageGroup};

// Same demand as tests/test_audio_exact.py, frame 3197 re-encoded as
// individual delta pages. The guest waits after each group, never before it.
const groups=[[28694,41872,46106],[46868],[35960,50779,42024],
  [35787,26765],[31111,38186,28017]];

test('compressed sound ranges use spare rolling credit without extra requests',async t=>{
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  async function trial(options,delay) {
    const calls=[],events=[];
    const {transport}=createSession({pacing:{profile,clock:Date.now},
      onTransfer:(kind,n)=>{if (kind==='request') events.push([Date.now(),n]);},
      async fetchImpl(url,{headers}) {
        const span=headers.Range.slice(6);
        const [a,b]=span.split('-').map(Number);
        calls.push(a);
        await new Promise(resolve=>setTimeout(resolve,delay));
        return new Response(new Uint8Array(b-a+1).fill(a%251),{
          status:206,headers:{'Content-Range':'bytes '+span+'/1000000'}});
      }
    });
    t.mock.timers.tick(500);
    const start=Date.now(),offsets=[];
    let pos=0;
    for (const group of groups) {
      let done=false;
      const reads=group.map(n=>{
        const at=pos;
        offsets.push(at);
        pos+=n;
        return transport.readRange('sound',at,pos,1000000,options).then(bytes=>{
          assert.equal(bytes.length,n);
          assert.ok(bytes.every(v=>v===at%251));
        });
      });
      const wait=Promise.all(reads).then(()=>{done=true;});
      await flush();
      for (let i=0;!done && i<500;i++) {
        t.mock.timers.tick(1);
        await flush();
      }
      assert.ok(done);
      await wait;
    }
    assert.deepEqual([...calls].sort((a,b)=>a-b),offsets);
    assert.equal(events.reduce((sum,[,n])=>sum+n,0),pos);
    for (const [at] of events) for (const [width,limit] of [[100,4*page],[1000,32*page]]) {
      const charge=events.reduce((s,[t,n])=>s+(t<=at&&at-t<width?Math.ceil(n/4096)*4096:0),0);
      assert.ok(charge<=limit);
    }
    return Date.now()-start;
  }
  for (const [delay,fifo,fit] of [[5,207,116],[20,222,161],[40,242,221],[80,400,400]]) {
    const before=await trial({priority},delay),after=await trial(audio,delay);
    assert.deepEqual([before,after],[fifo,fit]);
  }
});

function setup() {
  let now=0;
  const p=createPacer({profile,clock:()=>now});
  now=500;
  function spend(n) {
    p.enqueue('seed',n,audio);
    assert.equal(p.poll().id,'seed');
    p.finish('seed');
  }
  return {p,spend,at:t=>{now=t;}};
}

test('even three stalled siblings leave a slot and credit for the original head',()=>{
  const {p,spend,at}=setup();
  for (const n of [page,page,page,16384]) spend(n);
  p.enqueue('head',page,audio);
  const due=p.poll().wakeAt;
  assert.equal(due,600.001);
  for (const id of ['a','b','c','d']) p.enqueue(id,8192,audio);
  for (const id of ['a','b','c']) assert.equal(p.poll().id,id);
  assert.equal(p.poll().wakeAt,due);
  // Abort does not release an active connection before finish.
  p.cancel('a');
  assert.equal(p.poll().wakeAt,due);
  at(due);
  assert.equal(p.poll().id,'head');
  assert.equal(p.stats().flight,page+3*8192);
  at(60000);
  assert.equal(p.poll().wakeAt,null);
  p.finish('a');
  assert.equal(p.poll().id,'d');
});

test('a later credit expiry, a different file or deadline, and nonblocking traffic stay queued',()=>{
  for (const options of [audio,{priority,pageGroup:{}},{...audio,deadline:30},{pageGroup}]) {
    const {p,spend,at}=setup();
    if (options===audio) {
      // Only 4 KiB expires at 600.001. Another 8 KiB now would
      // force the head to wait for the later batch at 610.001.
      spend(4096);
      at(510);
    } else spend(16384);
    for (let i=0;i<3;i++) spend(page);
    p.enqueue('head',page,{...audio,deadline:20});
    p.enqueue('later',8192,{deadline:20,...options});
    assert.equal(p.poll().wakeAt,600.001);
    at(600.001);
    assert.equal(p.poll().id,'head');
  }
});

test('a 429 for the smaller page retries behind the head and charges both attempts',async t=>{
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const starts=[],cancel=[];
  let fetches=0;
  const {transport}=createSession({pacing:{profile,clock:Date.now},retries:1,
    onTransfer(kind,n) {
      if (kind==='request') starts.push([Date.now(),n]);
      if (kind==='cancel') cancel.push(n);
    },
    async fetchImpl(url,{headers}) {
      if (++fetches===5) {
        assert.equal(headers.Range,'bytes=131072-139263');
        return new Response(null,{status:429});
      }
      const span=headers.Range.slice(6);
      const [a,b]=span.split('-').map(Number);
      return new Response(new Uint8Array(b-a+1),{
        status:206,headers:{'Content-Range':'bytes '+span+'/1000000'}});
    }
  });
  t.mock.timers.tick(500);
  const read=(a,n)=>transport.readRange('sound',a,a+n,1000000,audio);
  for (const n of [page,page,page,16384]) await read(0,n);
  const head=read(page,page),small=read(2*page,8192);
  await flush();
  assert.deepEqual(cancel,[8192]);
  assert.deepEqual(starts.slice(4),[[500,8192]]);
  t.mock.timers.tick(101);
  await flush();
  await Promise.all([head,small]);
  assert.deepEqual(starts.slice(4),[[500,8192],[601,page],[601,8192]]);
  assert.equal(transport.stats().flight,0);
});

test('the 1 s limit also reserves the original head expiry across many short windows',()=>{
  const {p,spend,at}=setup();
  spend(4096);
  at(510);
  for (let j=0;j<3;j++) spend(page);
  for (let i=1;i<=7;i++) {
    at(510+i*125);
    for (let j=0;j<4;j++) spend(page);
  }

  at(1490);
  p.enqueue('head',page,audio);
  p.enqueue('small',8192,audio);
  assert.equal(p.poll().wakeAt,1500.001);
  at(1500.001);
  assert.equal(p.poll().id,'head');
  assert.equal(p.poll().wakeAt,1510.001);
});
