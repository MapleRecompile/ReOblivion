import { FRAME_BUDGET_MS } from '../../web/telemetry.mjs';

const percentile = (sorted, fraction) => sorted[Math.ceil(sorted.length * fraction) - 1] ?? null;

// For (t-10s, t], the count can decrease only when a frame expires.
// Tolerate floating-point roundoff in synthetic fractional refresh periods.
function worst10s(times, start, end) {
  if (end - start < 10000) return null;
  let left = 0, right = 0, worst = Infinity;
  function measure(t) {
    while (right < times.length && times[right] <= t + 1e-7) right++;
    while (left < right && times[left] <= t - 10000 + 1e-7) left++;
    worst = Math.min(worst, right - left);
  }
  measure(start + 10000);
  for (const at of times) {
    if (at + 10000 > end) break;
    measure(at + 10000);
  }
  return worst / 10;
}

export function frameMetrics({ frames, start, end }) {
  if (frames.dropped) throw new Error('incomplete frame history');
  const times = [];
  let newest = -1;
  for (const { present, visibleFrame } of frames.events) {
    if (visibleFrame === null || visibleFrame <= newest) continue;
    newest = visibleFrame;
    times.push(present);
  }
  const intervals = times.slice(1).map((at, i) => at - times[i]);
  const sorted = intervals.slice().sort((a, b) => a - b);
  const slow = sorted.slice(-Math.ceil(sorted.length / 100));
  const slowMs = slow.reduce((sum, value) => sum + value, 0);
  const duration = end - start;
  // A frame at start is a baseline, not an additional elapsed refresh.
  const count = times.length - times.filter(t => t === start).length;
  const longestMs = sorted.at(-1) ?? null;
  return {
    newFrames: times.length, fps: duration ? count * 1000 / duration : null,
    worst10sFps: worst10s(times, start, end),
    low1Fps: slowMs ? 1000 * slow.length / slowMs : null,
    p99Ms: percentile(sorted, .99), p95Ms: percentile(sorted, .95),
    longestMs, maxConsecutiveMissedRefreshes: longestMs === null ? null :
      Math.max(0, Math.round(longestMs / FRAME_BUDGET_MS) - 1),
    overMs: Object.fromEntries([16.67, 25, 33.3, 50, 100].map(limit =>
      [limit, intervals.filter(ms => ms > limit).length])),
    frame_ms: intervals
  };
}

// Sample [t-width, t) every 100 ms. Compute exact peaks separately because
// bursts spanning a sample boundary can be invisible on the fixed grid.
function windowStats(events, start, end, width) {
  let sum = 0, left = 0, peakBytes = 0;
  for (const row of events) {
    sum += row.bytes;
    while (events[left].at <= row.at - width) sum -= events[left++].bytes;
    peakBytes = Math.max(peakBytes, sum);
  }
  const samples = [];
  let right = 0;
  left = sum = 0;
  for (let tick = width; tick <= end - start; tick += 100) {
    const t = start + tick;
    while (right < events.length && events[right].at < t) sum += events[right++].bytes;
    while (left < right && events[left].at < t - width) sum -= events[left++].bytes;
    samples.push(sum);
  }
  return { peakBytes, p95Bytes: percentile(samples.sort((a,b) => a-b), .95),
    samples: samples.length };
}

export function ioMetrics({ io, start, end }) {
  if (io.dropped) throw new Error('incomplete I/O history');
  let inFlightBytes = 0, peakInFlightBytes = 0;
  const requested = [], arrived = [];
  for (const row of io.events) {
    if (row.kind === 'read') continue;
    if (row.kind === 'request') {
      requested.push(row);
      inFlightBytes += row.bytes;
    } else {
      if (row.kind === 'arrival') arrived.push(row);
      inFlightBytes -= row.bytes;
      if (inFlightBytes < 0) throw new Error('missing request bytes');
    }
    peakInFlightBytes = Math.max(peakInFlightBytes, inFlightBytes);
  }
  return { requested: summarizeTransfers(requested,start,end), arrived: summarizeTransfers(arrived,start,end),
    inFlightBytes, peakInFlightBytes };
}

function summarizeTransfers(events,start,end) {
  return {
    bytes: events.reduce((sum, row) => sum + row.bytes, 0),
    windowsMs: Object.fromEntries([100, 1000, 5000, 30000].map(width =>
      [width, windowStats(events, start, end, width)]))
  };
}

// Measure GPU submission cadence. These timestamps cannot establish scanout.
// A download that started before the interval still contributes at arrival.
export function presentWindow(times,transfers,first,last) {
  if (!Number.isInteger(first) || !Number.isInteger(last) || first<1 || last>times.length || last<=first)
    throw RangeError('presentation bounds');
  const start=times[first-1],end=times[last-1];
  const events=times.slice(first-1,last).map((present,i)=>{
    if (!Number.isFinite(present) || (i && present<times[first+i-2]))
      throw Error('presentation clock');
    return {present,visibleFrame:first+i};
  });
  if (!(end>start)) throw Error('presentation duration');
  const {frame_ms,...cadence}=frameMetrics({frames:{events},start,end});
  const arrivals=transfers.filter(e=>e.kind==='arrival' && e.at>=start && e.at<end);
  return {first,last,durationMs:end-start,cadence,arrived:summarizeTransfers(arrivals,start,end)};
}

// Keep one counter per time bucket, even when the guest issues many tiny reads.
// Each bucket includes its left edge. Preserve outstanding bytes over idle gaps.
export function transferTimeline(start) {
  const bins = [];
  let last = start, pending = 0;
  function bucket(at) {
    if (!Number.isFinite(at) || at < last) throw RangeError('timeline clock');
    last = at;
    const index = Math.floor((at - start) / 100);
    while (bins.length <= index) bins.push([0, 0, pending, 0, 0]);
    return bins[index];
  }
  return {
    read(at) { bucket(at)[3]++; },
    transfer({at, kind, bytes}) {
      const bin = bucket(at);
      if (kind === 'request') {
        bin[0] += bytes;
        pending += bytes;
        bin[2] = Math.max(bin[2], pending);
      } else {
        if (kind === 'arrival') bin[1] += bytes;
        else if (kind === 'cancel') bin[4] += bytes;
        else throw Error('unknown transfer');
        pending -= bytes;
        if (pending < 0) throw Error('missing request bytes');
      }
    },
    finish(loading, end) {
      if (pending || !(loading >= start && loading <= end)) throw Error('incomplete timeline');
      bucket(end);
      return {stepMs:100, loadingUs:Math.round((loading-start)*1000),
        elapsedUs:Math.round((end-start)*1000),
        columns:['requestedBytes','arrivedBytes','peakInFlightBytes','reads','cancelledBytes'], bins};
    }
  };
}
