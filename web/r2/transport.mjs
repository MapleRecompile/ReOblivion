import { createPacer } from './pacing.mjs';

class ProtocolError extends Error {}
const transient = new Set([408, 429, 500, 502, 503, 504]);

async function receive(response, job, signal, arrival) {
  const { status, headers, body } = response;
  const reader = body?.getReader();
  try {
    if (transient.has(status)) throw new Error('temporary HTTP ' + status);
    if (status !== (job.range ? 206 : 200)) throw new ProtocolError('HTTP ' + status);
    const encoding = headers.get('content-encoding');
    if (encoding !== null && encoding.toLowerCase() !== 'identity')
      throw new ProtocolError('Content-Encoding');
    const length = headers.get('content-length');
    if (length !== null && length !== String(job.bytes)) throw new ProtocolError('Content-Length');
    if (headers.get('content-range') !== job.range) throw new ProtocolError('Content-Range');
    if (!reader) throw new ProtocolError('missing body');
    const data = new Uint8Array(job.bytes);
    let offset = 0;
    for (;;) {
      const { value, done } = await reader.read();
      signal.throwIfAborted();
      if (done) break;
      arrival(value.byteLength);
      if (offset + value.byteLength > data.length) throw new ProtocolError('oversized body');
      data.set(value, offset);
      offset += value.byteLength;
    }
    if (offset !== data.length) throw new ProtocolError('truncated body');
    return data;
  } catch (error) {
    await reader?.cancel().catch(() => {});
    throw error;
  } finally {
    reader?.releaseLock();
  }
}

// Demand reads only. One transport owns the scheduler for all URLs and retries.
// manifests maps explicitly permitted whole-file URLs to trusted encoded sizes.
export function createTransport({
  pacing = {}, manifests = new Map(), fetchImpl = globalThis.fetch,
  timeoutMs = 15000, retries = 2, onTransfer = () => {}
} = {}) {
  if (!Number.isInteger(retries) || retries < 0 || retries > 5) throw new RangeError('retries');
  if (!Number.isInteger(timeoutMs) || timeoutMs < 1 || timeoutMs > 2147483647)
    throw new RangeError('timeoutMs');
  const clock = pacing.clock ?? (() => performance.now());
  // Production transfers are unrestricted. The benchmark harness can still
  // request a specific simulated connection or supply an explicit maxRate.
  const profile=pacing.profile ?? (pacing.maxRate===undefined?'unlimited':'balanced');
  const pacer = createPacer({ ...pacing, profile, clock });
  const byKey = new Map(), byId = new Map();
  let timer, serial = 0;

  // Observers must never influence retries or strand a pending read.
  function notify(kind, bytes, id, at) {
    try { onTransfer(kind, bytes, id, at); }
    catch (error) { console.error('transfer observer failed', error); }
  }

  function pump() {
    clearTimeout(timer);
    const permit = pacer.poll();
    if (permit.id) {
      void run(byId.get(permit.id), permit.signal);
      queueMicrotask(pump);
    } else if (permit.wakeAt !== null) {
      timer = setTimeout(pump, Math.min(2147483647, Math.ceil(permit.wakeAt - clock())));
    }
  }

  function forget(job) {
    if (byKey.get(job.key) === job) byKey.delete(job.key);
    byId.delete(job.id);
  }

  async function run(job, signal) {
    const controller = new AbortController();
    const abort = () => controller.abort(signal.reason);
    signal.addEventListener('abort', abort, { once: true });
    const timeout = setTimeout(() => controller.abort(new DOMException('timeout', 'TimeoutError')), timeoutMs);
    let data, error, received = 0;
    try {
      const init = { headers: job.headers, signal: controller.signal, redirect: 'error', cache: 'no-store' };
      // Start the request before a synchronous observer can stall this
      // Worker. Report the attempt even when the fetch adapter throws.
      const at = pacer.dispatch(job.id);
      let request;
      try { request = fetchImpl(job.url, init); }
      finally { notify('request', job.bytes, job.id, at); }
      const response = await request;
      data = await receive(response, job, controller.signal, bytes => {
        received += bytes;
        notify('arrival', bytes, job.id);
      });
    } catch (cause) {
      error = controller.signal.reason ?? cause;
    } finally {
      clearTimeout(timeout);
      signal.removeEventListener('abort', abort);
      pacer.finish(job.id);
    }
    if (received < job.bytes) notify('cancel', job.bytes - received, job.id);
    if (job.waiters.size && !data && !(error instanceof ProtocolError) && job.attempt < retries) {
      job.attempt++;
      for (const waiter of job.waiters) pacer.enqueue(job.id, job.bytes, waiter);
    } else {
      forget(job);
      for (const waiter of job.waiters) {
        waiter.signal?.removeEventListener('abort', waiter.abort);
        if (data) waiter.resolve(data);
        else waiter.reject(error);
      }
      job.waiters.clear();
    }
    pump();
  }

  function request(url, bytes, range, headers, { signal, priority = 'needed', deadline, pageGroup }) {
    signal?.throwIfAborted();
    if (typeof url !== 'string' || !url) throw new TypeError('url');
    if (priority !== 'needed' && priority !== 'blocking') throw new RangeError('priority');
    const key = JSON.stringify([url, range, bytes]);
    const job = byKey.get(key) ?? {
      key, id: String(++serial), url, bytes, range, headers, waiters: new Set(), attempt: 0
    };
    pacer.enqueue(job.id, bytes, { priority, deadline, pageGroup });
    byKey.set(key, job);
    byId.set(job.id, job);
    return new Promise((resolve, reject) => {
      const waiter = { signal, priority, deadline, resolve, reject };
      waiter.abort = () => {
        job.waiters.delete(waiter);
        if (!job.waiters.size) forget(job);
        pacer.cancel(job.id);
        reject(signal.reason);
        pump();
      };
      job.waiters.add(waiter);
      signal?.addEventListener('abort', waiter.abort, { once: true });
      pump();
    });
  }

  return {
    async readRange(url, start, end, total, options = {}) {
      if (![start,end,total].every(Number.isSafeInteger) || start < 0 || start > end || end > total)
        throw new RangeError('range');
      options.signal?.throwIfAborted();
      const result = new Uint8Array(end - start);
      for (let pos = start; pos < end;) {
        const next = pos + Math.min(128 * 1024, pacer.burst, end - pos);
        const span = pos + '-' + (next - 1);
        const part = await request(url, next - pos, 'bytes ' + span + '/' + total,
          { Range: 'bytes=' + span }, options);
        result.set(part, pos - start);
        pos = next;
      }
      return result;
    },
    async readManifest(url, options = {}) {
      const size = manifests.get(url);
      if (!Number.isSafeInteger(size) || size < 1 || size > 65536) throw new RangeError('manifest');
      return (await request(url, size, null, {}, options)).slice();
    },
    stats: pacer.stats
  };
}

// Pass a single session to engine and assets so their requests share one pacer.
export function createSession(options) {
  const manifests = new Map();
  return { manifests, transport:createTransport({...options,manifests}) };
}
