"""Trace packed sound demand across both Workers without changing request order."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import music_wake, outdoor_engine, outdoor_io, path_resume, sound_reads

# Worker clocks are translated to the game Worker's origin, in microseconds.
# The clock origin itself is never logged. Absent stages are null, not zero.
FIELDS = ('id', 'page', 'wire', 'post', 'enter', 'index', 'queue', 'dispatch',
          'headers', 'body', 'decode', 'verified', 'reply', 'receive')
ROUTES = ('worker-assets','page-worker','play-packed','r2/assets','r2/transport')


def instrument(routes, *, pressure=False):
    def replace(name, pairs):
        mime, read = routes[name]
        code = read().decode()
        for marker, value in pairs:
            require(code.count(marker)==1, 'unexpected timing hook '+name+' '+marker)
            code = code.replace(marker, value)
        routes[name] = mime, lambda:code.encode()

    replace('/web/worker-assets.mjs', [
        ('  const reader={', '''  let timing;
  const reader={'''),
        ('        try {worker.postMessage({id,url,bytes,path});}', r'''        try {
          if (timing && /[\\/]oblivion - sounds\.bsa$/i.test(path)) {
            job.stamp=Math.round(performance.now()*1000);
            job.number=Number(url.slice(url.lastIndexOf('/')+1));
            worker.postMessage({id,url,bytes,path,origin:performance.timeOrigin});
          } else worker.postMessage({id,url,bytes,path});
        }'''),
        ('  const worker=spawn();', '''  source.timePages=fn=>{timing=fn;};
  const worker=spawn();'''),
        ('    pending.delete(data.id);', '''    if (job.stamp!==undefined && timing)
      timing([data.id,job.number,data.clock[0],job.stamp,...data.clock.slice(1),Math.round(performance.now()*1000)]);
    pending.delete(data.id);''')])
    replace('/web/page-worker.mjs', [
        ('    const {id,url,bytes,path}=data;', '''    const {id,url,bytes,path}=data;
    let trace;
    if (data.origin!==undefined) {
      const offset=performance.timeOrigin-data.origin;
      const row=Array(10).fill(null);
      trace={row,mark(i,at=performance.now()){row[i]=Math.round((offset+at)*1000);}};
      trace.mark(1);
    }'''),
        ('reader.readPage(url,bytes,path);','reader.readPage(url,bytes,path,trace);'),
        ('      send({id,page,pace:reader.stats?.()},[page.buffer]);', '''      const response={id,page,pace:reader.stats?.()};
      if (trace) {trace.mark(9);response.clock=trace.row;}
      send(response,[page.buffer]);''')])
    replace('/web/play-packed.mjs', [
        ('async readPage(url,bytes,path)', 'async readPage(url,bytes,path,trace)'),
        ('readAt(path,offset,bytes,{priority:', 'readAt(path,offset,bytes,{trace,priority:')])
    replace('/web/r2/transport.mjs', [
        ('deadline, pageGroup }) {','deadline, pageGroup, trace }) {'),
        ('key, id: String(++serial),','key, trace, id: String(++serial),'),
        ('    pacer.enqueue(job.id, bytes,', '''    if (trace) {
      trace.row[0]=bytes;
      trace.mark(3);
      if (job.trace!==trace) throw Error('joined sound transport');
    }
    pacer.enqueue(job.id, bytes,'''),
        ('      let request;', '''      job.trace?.mark(4,at);
      let request;'''),
        ('      const response = await request;', '''      const response = await request;
      job.trace?.mark(5);'''),
        ('    } catch (cause) {','''      job.trace?.mark(6);
    } catch (cause) {''')])
    packed_hooks(replace)
    replace(path_resume.SOAK, [
        ('  const soundReads=[],soundReceipts=[];', '''  const soundReads=[],soundReceipts=[],soundTiming=[],soundSpans=[];
  let timed=0;
  source.timePages(row=>{
    if (++timed<=3072) soundTiming.push(row);
    else dropped++;
  });'''),
        ('      soundReads.push(', '''      soundSpans.push([Math.round(begin*1000),Math.round(performance.now()*1000)]);
      soundReads.push('''),
        ('soundReads:soundReads.splice(0),', '''soundReads:soundReads.splice(0),
        soundTiming:soundTiming.splice(0),soundSpans:soundSpans.splice(0),audioQuantum:source.stats().pace?.audioQuantum??4096,'''),
        ('close(){source.setSoundProbe(undefined);','close(){source.timePages(undefined);source.setSoundProbe(undefined);')])

    if pressure:
        pressure_hooks(replace)


def pressure_hooks(replace):
    # On the first blocked poll, snapshot the charges still in the
    # short window. No timeline of URLs, absolute clock or page data leaves
    # the page Worker. The deadline is a projection, not a measured sleep.
    replace('/web/r2/assets.mjs', [
        ('        if (trace) payload.trace=trace;', r'''        if (trace) payload.trace=trace;
        if (/^data[\\/]music[\\/]/i.test(name)) payload.music=true;''')])
    replace('/web/r2/transport.mjs', [
        ('deadline, pageGroup, trace }) {','deadline, pageGroup, trace, music }) {'),
        ('{ priority, deadline, pageGroup });','{ priority, deadline, pageGroup, trace, music });')])
    replace('/web/r2/pacing.mjs', [
        ('  const slots=job=>', '  const kinds=new Uint8Array(length);\n  const slots=job=>'),
        ('    due(job, ahead) {', '''    occupied(now) {
      const totals=[0,0,0];
      for(let n=1;n<=short;n++) {
        const i=(index-n)&mask;
        if (issued[i]+100.001<=now) break;
        totals[kinds[i]]++;
      }
      return [...totals,quantum];
    },
    due(job, ahead) {'''),
        ('n>0;n--) issued[index++&mask]=now;', '''n>0;n--) {
        kinds[index&mask]=job.trace?1:job.music?2:0;
        issued[index++&mask]=now;
      }'''),
        ('expires, pageGroup } = {})', 'expires, pageGroup, trace, music } = {})'),
        ('pending.set(id, { id, bytes,', 'pending.set(id, { id, bytes, trace, music,'),
        ('        if (wake === now)', '''        if (audio && best.trace && !best.trace.block) {
          const t=best.trace;
          t.block=[t.stamp(now),t.stamp(wake),...audio.occupied(now)];
        }
        if (wake === now)''')])
    replace('/web/page-worker.mjs', [
        ('trace={row,mark(', 'trace={row,stamp:at=>Math.round((offset+at)*1000),mark('),
        ('response.clock=trace.row;', 'response.clock=trace.row;response.block=trace.block??null;')])
    replace('/web/worker-assets.mjs', [
        ('Math.round(performance.now()*1000)]);','Math.round(performance.now()*1000)],data.block);')])
    replace(path_resume.SOAK, [
        ('  source.timePages(row=>{','  const soundBlocks=[];\n  source.timePages((row,block)=>{'),
        ('soundTiming.push(row);','{soundTiming.push(row);soundBlocks.push(block);}'),
        ('soundTiming:soundTiming.splice(0),','soundTiming:soundTiming.splice(0),soundBlocks:soundBlocks.splice(0),')])


def run(image, chrome, key, build, packs, engine, pressure=False, shared=False):
    freeze = outdoor_engine.freeze

    def capture(routes,pinned=None):
        instrument(routes,pressure=pressure)
        return freeze(routes,pinned)

    if shared:
        from tools.perf import music_shared
        # music_shared owns isolation, music wake hooks and the read probe.
        with patch.object(outdoor_engine,'freeze',capture):
            return music_shared.run(image,chrome,key,build,packs,engine,True)

    timer = music_wake.instrument if pressure else outdoor_io.instrument_timer
    with patch.object(outdoor_engine,'freeze',capture), patch.object(outdoor_io,'instrument_timer',timer):
        return sound_reads.run(image,chrome,key,build,engine,True,packs)


def packed_hooks(replace):
    replace('/web/r2/assets.mjs', [
        ('length, {priority}={})', 'length, {priority,trace}={})'),
        ('        const page = descriptor(row,', '''        trace?.mark(2);
        const page = descriptor(row,'''),
        ('        const hit = resolveOne(page,payload);', '''        if (trace) payload.trace=trace;
        const hit = resolveOne(page,payload);'''),
        ('return track(page.key,range.then(data => accept(page,data)));',
         'return track(page.key,range.then(data => accept(page,data,false,options.trace)));'),
        ('    return accept(page,data);', '    return accept(page,data,false,options.trace);'),
        ('async function unpack(page, data)', 'async function unpack(page, data, trace)'),
        ("    return check(data, page.raw, page.hash, 'page');",
         "    trace?.mark(7);\n    return check(data, page.raw, page.hash, 'page');"),
        ('async function accept(page,bytes,local=false) {\n    const raw=await unpack(page,bytes);',
         '''async function accept(page,bytes,local=false,trace) {
    const raw=await unpack(page,bytes,trace);
    trace?.mark(8);''')])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome','build','packs','output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--pressure',action='store_true',help='include blocked poll snapshots and music wakes')
    cli.add_argument('--shared-music',action='store_true',help='enable isolated shared music page delivery')
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES, default='object-list')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
               args.build, args.packs, args.engine, args.pressure, args.shared_music)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(sound_reads.summarize(data))
    print(outdoor_io.evidence(data, args.engine)['timing'])
