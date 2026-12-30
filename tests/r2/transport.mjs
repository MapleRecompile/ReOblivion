import test from 'node:test';
import assert from 'node:assert/strict';
import { createTransport } from '../../web/r2/transport.mjs';

function ok() {
  return new Response(Uint8Array.of(2,3), {
    status:206, headers:{'Content-Range':'bytes 2-3/5'}
  });
}

test('split at profile cap, single closed ranges and no request for empty reads', async () => {
  const spans = [];
  const t = createTransport({ pacing:{profile:'economy'}, fetchImpl: async (_, init) => {
    const span = init.headers.Range.slice(6);
    spans.push(span);
    const [first,last] = span.split('-').map(Number);
    return new Response(new Uint8Array(last-first+1).fill(spans.length), {
      status:206, headers:{'Content-Range':'bytes '+span+'/70000'}
    });
  }});
  await assert.rejects(t.readRange('p', 0, 2, 1), /range/);
  assert.equal((await t.readRange('p', 0, 0, 0)).length, 0);
  const bytes = await t.readRange('p', 9, 65546, 70000);
  assert.deepEqual(spans, ['9-65544','65545-65545']);
  assert.equal(bytes.at(-1), 2);
  assert.equal(bytes.at(-2), 1);
});

test('reject and cancel invalid responses without fallback or retry', async () => {
  for (const [status, range, headers, match] of [
    [200, null, {}, /HTTP 200/], [416, null, {}, /416/],
    [206, 'bytes 2-3/6', {}, /Content-Range/],
    [206, 'bytes 2-4/5', {}, /Content-Range/],
    [206, 'bytes 1-3/5', {}, /Content-Range/],
    [206, 'bytes 2-3/5', {'Content-Encoding':'gzip'}, /Encoding/],
    [206, 'bytes 2-3/5', {'Content-Length':'5'}, /Length/],
    [206, 'bytes 2-3/5', {}, /oversized/]
  ]) {
    let calls = 0, cancelled = 0;
    const t = createTransport({fetchImpl: async () => {
      calls++;
      if (range) headers['Content-Range'] = range;
      return new Response(new ReadableStream({
        start(c) { c.enqueue(new Uint8Array(3)); },
        cancel() { cancelled++; }
      }), {status, headers});
    }});
    await assert.rejects(t.readRange('p',2,4,5), match);
    assert.equal(calls, 1);
    assert.equal(cancelled, 1);
    assert.equal(t.stats().flight, 0);
  }
});

test('whole-file manifest must be allowlisted with known size and exact length', async () => {
  let calls = 0;
  const t = createTransport({ manifests:new Map([['a',2],['b',65537],['c',3]]),
    fetchImpl: async (_, init) => {
      calls++;
      assert.equal(init.headers.Range, undefined);
      return new Response('ok');
    }});
  await assert.rejects(t.readManifest('unknown'), /manifest/);
  await assert.rejects(t.readManifest('b'), /manifest/);
  assert.deepEqual(await t.readManifest('a'), Uint8Array.of(111,107));
  await assert.rejects(t.readManifest('c'), /truncated/);
  assert.equal(calls, 2);
});

test('shared waiters cancel independently, final cancellation aborts fetch', async () => {
  let calls = 0, aborted = 0, done;
  const t = createTransport({fetchImpl: (_, {signal}) => new Promise((resolve,reject) => {
    calls++;
    done = resolve;
    signal.addEventListener('abort', () => { aborted++; reject(signal.reason); });
  })});
  const a = new AbortController(), b = new AbortController();
  const first = t.readRange('p',2,4,5, {signal:a.signal});
  const second = t.readRange('p',2,4,5, {priority:'blocking'});
  a.abort();
  await assert.rejects(first, {name:'AbortError'});
  assert.equal(aborted, 0);
  done(ok());
  assert.deepEqual(await second, Uint8Array.of(2,3));
  assert.equal(calls, 1);
  const third = t.readRange('p',2,4,5, {signal:b.signal});
  b.abort();
  await assert.rejects(third, {name:'AbortError'});
  assert.equal(aborted, 1);
  assert.equal(t.stats().flight, 0);
});

test('transient retries charge every attempt and record actual arrivals', async () => {
  let calls = 0;
  const events = [];
  const t = createTransport({onTransfer:(kind,n) => events.push([kind,n]),
    fetchImpl: async () => ++calls === 1 ? new Response(null,{status:503}) : ok()});
  await t.readRange('p',2,4,5);
  assert.deepEqual(events, [['request',2],['cancel',2],['request',2],['arrival',2]]);
});

test('timeouts stop after the retry budget', async () => {
  let calls = 0;
  const t = createTransport({timeoutMs:5, retries:1,
    fetchImpl: (_, {signal}) => new Promise((_,reject) => {
      calls++;
      signal.addEventListener('abort', () => reject(signal.reason));
    })});
  await assert.rejects(t.readRange('p',2,4,5), {name:'TimeoutError'});
  assert.equal(calls, 2);
  assert.equal(t.stats().flight, 0);
});

test('queued cancellation never launches a request or consumes tokens', async () => {
  let calls = 0;
  const t = createTransport({pacing:{maxRate:1}, fetchImpl: async () => { calls++; return ok(); }});
  await t.readRange('p',2,4,5);
  const controller = new AbortController();
  const pending = t.readRange('p',2,4,5,{signal:controller.signal});
  controller.abort();
  await assert.rejects(pending, {name:'AbortError'});
  assert.equal(calls, 1);
  assert.equal(t.stats().flight, 0);
});

test('synchronous request observers cannot bunch five audio fetches into one short window',async()=>{
  const size=65536,starts=[],permits=[];
  let now=0;
  const manifests=new Map(Array.from({length:5},(_,i)=>[String(i),size]));
  const transport=createTransport({manifests,pacing:{clock:()=>now,profile:'balanced-audio'},
    onTransfer(kind,bytes,id,at){
      if (kind==='request') {
        permits.push(at);
        if (permits.length===1) now=200;
      }
    },
    fetchImpl(){
      starts.push(now);
      return Promise.resolve(new Response(new Uint8Array(size)));
    }});
  for (const url of manifests.keys()) await transport.readManifest(url,{priority:'blocking'});
  assert.deepEqual(permits,[0,200,200,200,200]);
  assert.deepEqual(starts,permits);
});

test('synchronous fetch exceptions still charge one attempt and notify cancellation',async()=>{
  const events=[];
  const transport=createTransport({pacing:{profile:'balanced-audio'},retries:0,
    fetchImpl(){throw Error('synchronous failure');},
    onTransfer(kind,n){events.push([kind,n]);}});
  await assert.rejects(transport.readRange('x',2,4,5),/synchronous failure/);
  assert.deepEqual(events,[['request',2],['cancel',2]]);
  assert.equal(transport.stats().flight,0);
});

test('ordinary request timestamps precede a stalled synchronous fetch adapter',async()=>{
  let now=0;
  const starts=[],reported=[];
  const t=createTransport({pacing:{clock:()=>now,profile:'economy'},
    manifests:new Map([['a',65536],['b',65536]]),
    fetchImpl(){
      starts.push(now);
      now=200;
      return Promise.resolve(new Response(new Uint8Array(65536)));
    },
    onTransfer(kind,n,id,at){if (kind==='request') reported.push(at??now);}
  });
  await t.readManifest('a');
  await t.readManifest('b');
  assert.deepEqual(starts,[0,200]);
  assert.deepEqual(reported,starts);
});

test('default downloads proceed without a bandwidth clock or a byte budget', async () => {
  const size = 3 * 1024 * 1024;
  const transport = createTransport({pacing:{clock:()=>0},fetchImpl:async (_, init)=>{
    const span = init.headers.Range.slice(6);
    const [first,last] = span.split('-').map(Number);
    return new Response(new Uint8Array(last-first+1), {
      status:206, headers:{'Content-Range':'bytes '+span+'/'+size}
    });
  }});
  assert.equal(transport.stats().rate,null);
  assert.equal((await transport.readRange('p',0,size,size,{signal:AbortSignal.timeout(3000)})).length,size);
});
