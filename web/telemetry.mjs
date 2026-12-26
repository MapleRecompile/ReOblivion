// All timestamps are milliseconds on the same monotonic clock.
export const FRAME_BUDGET_MS = 1000 / 60;

function counter(value, name) {
  if (!Number.isSafeInteger(value) || value < 0) throw new RangeError(name);
}

function ring(capacity) {
  counter(capacity, 'capacity');
  if (!capacity) throw new RangeError('capacity');
  const rows = new Array(capacity);
  let count = 0;
  return {
    next() {
      const index = count++ % capacity;
      return rows[index] ??= {};
    },
    copy() {
      const dropped = Math.max(0, count - capacity);
      const events = Array.from({ length: count - dropped }, (_, i) =>
        ({ ...rows[(i + dropped) % capacity] }));
      return { events, dropped };
    }
  };
}

export function createTelemetry({
  clock = () => performance.now(), frameCapacity = 16384, ioCapacity = 32768,
  trace = false, build, profile, environment
} = {}) {
  const frames = ring(frameCapacity);
  const reads = ring(ioCapacity);
  let last = -Infinity;
  let previousId = -1;
  function time() {
    const now = clock();
    if (!Number.isFinite(now) || now < last) throw new RangeError('monotonic clock');
    return last = now;
  }
  const start = time();
  return {
    // frameId identifies a presentation observation. visibleFrame identifies
    // actual game content and must be null for empty or interpolated frames.
    frame(frameId, visibleFrame, details) {
      counter(frameId, 'frameId');
      if (frameId <= previousId) throw new RangeError('frameId order');
      if (visibleFrame !== null) counter(visibleFrame, 'visibleFrame');
      const present = time();
      const row = frames.next();
      previousId = frameId;
      row.frameId = frameId;
      row.visibleFrame = visibleFrame;
      row.present = present;
      row.scene = details?.scene;
      row.cell = details?.cell;
      if (trace) {
        row.inputTime = details?.inputTime;
        row.guestBegin = details?.guestBegin;
        row.submit = details?.submit;
        row.ioWait = details?.ioWait;
        row.uploadBytes = details?.uploadBytes;
        row.queueDepth = details?.queueDepth;
      }
    },
    // Pass the originating frameId even for asynchronous completions.
    io(frameId, kind, bytes, details) {
      counter(frameId, 'frameId');
      counter(bytes, 'bytes');
      if (kind !== 'read' && kind !== 'request' && kind !== 'arrival' && kind !== 'cancel')
        throw new RangeError('I/O kind');
      const at = time();
      const row = reads.next();
      row.at = at;
      row.frameId = frameId;
      row.kind = kind;
      row.bytes = bytes;
      row.cache = details?.cache;
      row.requestId = details?.requestId;
      if (trace) {
        row.asset = details?.asset;
        row.offset = details?.offset;
      }
    },
    snapshot() {
      return { start, end: time(), build, profile, environment, trace,
        frames: frames.copy(), io: reads.copy() };
    }
  };
}
