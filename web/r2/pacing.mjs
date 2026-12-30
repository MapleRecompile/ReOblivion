const KiB = 1024, MiB = 1024 * KiB;
const profiles = new Map([
  // bytes/s, burst bytes, outstanding bytes, speculative rate fraction
  ['unlimited', [null, 256 * KiB, 512 * KiB, 1]],
  ['economy', [MiB / 2, 64 * KiB, 128 * KiB, .1]],
  ['balanced', [2 * MiB, 256 * KiB, 512 * KiB, .2]],
  ['fast', [4 * MiB, 256 * KiB, 512 * KiB, .2]]
]);
const priorities = ['blocking', 'needed', 'prefetch'];

// Opt-in for streams of at most 64 KiB per page at 2 MiB/s. Count short
// final pages as whole slots. Ten intervals at 25 ms borrow 62.5 ms after
// an idle gap. Twenty intervals at 34.375 ms repay that lead without a
// single large stall. The rolling limits also apply after repeated gaps,
// failed transfers, and interruptions by higher-priority audio.
function recoveryWindow() {
  const issued = new Float64Array(32).fill(-Infinity);
  let index = 0, phase = 30;
  const ago = n => issued[(index - n) & 31];
  return {
    due(job) {
      const step = phase < 10 && job.waiters ? 25 :
        phase >= 10 && phase < 30 ? 34.375 : 31.25;
      return Math.max(ago(1) + step, ago(4) + 100, ago(32) + 1000);
    },
    issue(now, job) {
      // A single background packet does not end an otherwise quiet stretch.
      const gap = now - ago(1);
      const idle = gap >= 93.75 || (gap >= 62.5 && now - ago(4) >= 250);
      if (idle && job.waiters) phase = 0;
      else phase = Math.min(30, phase + 1);
      issued[index] = now;
      index = (index + 1) & 31;
    },
    dispatched(now) { issued[(index-1)&31]=now; }
  };
}

// The balanced audio variant lets urgent pages draw from already earned
// credit. Charge all requests (including retries and cancelled transfers)
// against both rolling windows. The packed player uses 1 KiB charges to
// avoid losing most of a small compressed page to rounding. The same
// 256 KiB / 100 ms and 2 MiB / s limits apply at either resolution.
function audioWindow(quantum) {
  const short=256*KiB/quantum, length=2*MiB/quantum, mask=length-1;
  const issued=new Float64Array(length).fill(-Infinity);
  const slots=job=>Math.ceil(job.bytes/quantum);
  let index=0;
  return {
    due(job, ahead) {
      // Both audio pages together occupy at most half the short
      // window slots, so neither projection depends on a future timestamp.
      const end=index+slots(job)+(ahead?slots(ahead):0)-1;
      // One microsecond of slack prevents a rounded subtraction in a
      // rolling-window observer from retaining the expired request.
      return Math.max(issued[(end-short)&mask]+100.001,issued[end&mask]+1000.001);
    },
    issue(now,job) {
      for (let n=slots(job);n>0;n--) issued[index++&mask]=now;
    },
    dispatched(now,job) {
      // Transport setup can be interrupted between the permit and fetch.
      // Slide every charged slot forward together, without charging twice.
      for (let n=slots(job);n>0;n--) issued[(index-n)&mask]=now;
    }
  };
}

// One instance per shared I/O scheduler. Caller supplies cache misses already
// split into physical ranges. A key names identical content across consumers.
export function createPacer({
  clock = () => performance.now(), profile = 'balanced', concurrency = 4,
  maxRate, prefetchLimit = 2 * MiB, maxHints = 64, audioQuantum = 4096
} = {}) {
  const recovery = profile === 'balanced-recovery' ? recoveryWindow() : null;
  if (audioQuantum!==4096 && audioQuantum!==1024) throw new RangeError('audioQuantum');
  const audio = profile === 'balanced-audio' ? audioWindow(audioQuantum) : null;
  const window = audio ?? recovery;
  if (window) profile = 'balanced';
  if (!profiles.has(profile)) throw new RangeError('profile');
  const [defaultRate, burst, flightLimit, share] = profiles.get(profile);
  const ceiling = maxRate ?? defaultRate;
  if (ceiling!==null && (!Number.isFinite(ceiling) || ceiling <= 0)) throw new RangeError('maxRate');
  if (window && ceiling !== defaultRate)
    throw new RangeError('page pacing requires balanced 2 MiB/s');
  const requestLimit = recovery ? 64 * KiB : burst;
  if (!Number.isInteger(concurrency) || concurrency < 2 || concurrency > 4)
    throw new RangeError('concurrency');
  if (!Number.isSafeInteger(prefetchLimit) || prefetchLimit < 0 || prefetchLimit > 4 * MiB)
    throw new RangeError('prefetchLimit');
  if (!Number.isSafeInteger(maxHints) || maxHints < 0) throw new RangeError('maxHints');

  const pending = new Map(), active = new Map(), unused = new Map();
  let rate = ceiling, tokens = 64 * KiB, speculative = tokens, debt = 0;
  let flight = 0, unusedBytes = 0, paused = false;
  let latest;
  let last = clock();
  if (!Number.isFinite(last)) throw new RangeError('clock');

  function update() {
    const now = clock();
    if (!Number.isFinite(now) || now < last) throw new RangeError('monotonic clock');
    if (rate===null) return last=now;
    const earned = (now - last) * rate / 1000;
    tokens = Math.min(burst, tokens + earned);
    speculative = Math.min(burst, speculative + earned * share);
    debt = Math.max(0, debt - earned);
    last = now;
    return now;
  }

  function expire(now) {
    for (const job of pending.values())
      if (!job.waiters && now >= job.expires) pending.delete(job.id);
    for (const job of active.values())
      if (!job.waiters && now >= job.expires) job.controller.abort();
  }

  function stats() {
    let hints = 0, hintBytes = 0, prefetchBytes = 0;
    for (const job of pending.values()) {
      if (!job.waiters) { hints++; hintBytes += job.bytes; }
    }
    for (const job of active.values())
      if (!job.waiters) prefetchBytes += job.bytes;
    return { rate, flight, hints, hintBytes, prefetchBytes, unusedBytes };
  }

  function enqueue(id, bytes, { priority = 'needed', deadline = Infinity, expires, pageGroup } = {}) {
    const now = update();
    expire(now);
    const rank = priorities.indexOf(priority);
    if (typeof id !== 'string' || !id || rank < 0) throw new TypeError('id or priority');
    if (!Number.isSafeInteger(bytes) || bytes < 1 || bytes > requestLimit) throw new RangeError('bytes');
    if (!Number.isFinite(deadline) && deadline !== Infinity) throw new RangeError('deadline');
    const hint = priority === 'prefetch';
    if (hint && (!Number.isFinite(expires) || expires <= now || expires > now + 4000))
      return false;
    if (unused.has(id)) return false;
    const existing = active.get(id) ?? pending.get(id);
    if (existing) {
      if (existing.bytes !== bytes) throw new RangeError('conflicting lengths');
      if (existing.controller?.signal.aborted) return false;
      if (!hint) {
        if (existing.pageGroup !== pageGroup) existing.pageGroup = undefined;
        existing.waiters++;
        existing.rank = Math.min(existing.rank, rank);
        existing.deadline = Math.min(existing.deadline, deadline);
      }
      return true;
    }
    if (hint) {
      const s = stats();
      if (paused || s.hints >= maxHints ||
          s.hintBytes + s.prefetchBytes + unusedBytes + bytes > prefetchLimit) return false;
    }
    pending.set(id, { id, bytes, rank, deadline, expires, pageGroup, waiters: hint ? 0 : 1 });
    return true;
  }

  // If the first packed page is waiting on a rolling limit, the next
  // sibling may already fit. Reserve the head's original start time even
  // if the sibling never completes. Recheck after every permit.
  function fitSibling(head, now) {
    const due = audio.due(head);
    if (due <= now || active.size + 2 > concurrency) return head;
    for (const job of pending.values()) {
      if (job === head || job.rank !== head.rank || job.deadline !== head.deadline) continue;
      if (job.pageGroup !== head.pageGroup || job.bytes >= head.bytes ||
          job.bytes > tokens || flight + job.bytes + head.bytes > flightLimit ||
          audio.due(job) > now || audio.due(head, job) > due ||
          tokens - job.bytes + (due - now) * rate / 1000 < head.bytes) break;
      return job;
    }
    return head;
  }

  // Return at most one permit. wakeAt is an absolute time, null means wait
  // for enqueue/finish or an external policy change. Re-poll after dispatch.
  function poll() {
    const now = update();
    expire(now);
    let best, wake = Infinity, busy = false;
    for (const job of active.values()) {
      if (!job.waiters) {
        busy = true;
        if (!job.controller.signal.aborted) wake = Math.min(wake, job.expires);
      }
    }
    for (const job of pending.values()) {
      if (!job.waiters) {
        wake = Math.min(wake, job.expires);
        if (paused || busy || active.size >= concurrency - 1) continue;
      }
      if (!best || job.rank < best.rank ||
          (job.rank === best.rank && job.deadline < best.deadline)) best = job;
    }
    if (best && active.size < concurrency && flight + best.bytes <= flightLimit) {
      const urgent = audio && best.rank === 0 && best.waiters && best.bytes <= 64 * KiB;
      if (urgent && best.pageGroup && rate === defaultRate && pending.size > 1)
        best = fitSibling(best, now);
      const due = window ? window.due(best) : -Infinity;
      const shortage = rate===null ? 0 : Math.max((recovery || urgent) && rate === defaultRate ? 0 : debt, best.bytes - tokens,
        best.waiters ? 0 : (best.bytes - speculative) / share);
      if (shortage > 0 || due > now) {
        wake = Math.min(wake, Math.max(due, now + shortage * 1000 / rate));
        // Round up when the computed delay is smaller than one clock ULP.
        if (wake === now) wake += Math.max(1, Math.abs(now)) * Number.EPSILON;
      } else {
        pending.delete(best.id);
        window?.issue(now, best);
        latest=best;
        best.controller = new AbortController();
        active.set(best.id, best);
        flight += best.bytes;
        if (rate!==null) {
          tokens -= best.bytes;
          if (!best.waiters) speculative -= best.bytes;
          debt = best.bytes;
        }
        return { id: best.id, bytes: best.bytes, signal: best.controller.signal };
      }
    }
    return { wakeAt: wake === Infinity ? null : wake };
  }

  return {
    enqueue, poll, stats, burst: requestLimit,
    // A transport dispatches each permit synchronously, before polling
    // for another. Standalone callers still charge immediately at poll.
    dispatch(id) {
      if (!latest || latest.id!==id || active.get(id)!==latest)
        throw Error(audio?'stale audio permit':'stale dispatch permit');
      const now=update();
      window?.dispatched(now,latest);
      if (rate!==null && !audio) {
        // Account setup time before spending the permit. Otherwise a
        // delayed first fetch could be followed by a second immediately.
        debt=latest.bytes;
        tokens=Math.min(tokens,burst-latest.bytes);
        if (!latest.waiters) speculative=Math.min(speculative,burst-latest.bytes);
      }
      latest=undefined;
      return now;
    },
    setRate(value) {
      if (!Number.isFinite(value) || value <= 0 || value > ceiling) throw new RangeError('rate');
      update(); // Account for elapsed time at the old rate, including pacing debt.
      rate = value;
    },
    pausePrefetch(value) { paused = Boolean(value); },
    clearHints() {
      for (const job of pending.values()) if (!job.waiters) pending.delete(job.id);
      for (const job of active.values()) if (!job.waiters) job.controller.abort();
    },
    cancel(id) {
      const job = pending.get(id) ?? active.get(id);
      if (!job || (job.waiters && --job.waiters)) return;
      pending.delete(id);
      job.controller?.abort();
    },
    // Settle even after abort. Never refund launch tokens or release capacity
    // before the transport has stopped. Only verified unused bytes count.
    finish(id, verified = false) {
      const job = active.get(id);
      if (!job) throw new Error('unknown active request');
      if (latest===job) latest=undefined;
      active.delete(id);
      flight -= job.bytes;
      if (verified && !job.waiters && !job.controller.signal.aborted) {
        unused.set(id, job.bytes);
        unusedBytes += job.bytes;
      }
    },
    consume(id) {
      unusedBytes -= unused.get(id) ?? 0;
      unused.delete(id);
    }
  };
}
