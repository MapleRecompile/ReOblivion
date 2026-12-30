"""Alternate verified music page delivery in the same isolated 1080p turn."""
import argparse
import json
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (music_shared, music_wake, outdoor_engine, path_resume, pump_clock,
                        sound_capacity, sound_stages, sound_timing, turn_delays)

ORDER = 'ABBABAAB'*5
SPAN = 3000
WORKER = '/web/worker-assets.mjs'


def instrument(routes,prefix):
    pump_clock.mark_frames(routes,prefix,music=True)
    def edit(path,pairs):
        mime,read = routes[path]
        code = read().decode()
        for old,new in pairs:
            require(code.count(old)==1,'missing music crossover hook '+old)
            code = code.replace(old,new)
        routes[path] = mime,lambda:code.encode()

    # Never cancel or redirect a page that has already left the game Worker.
    # Both arms have the same instrumentation and cross-origin isolation.
    edit(WORKER,[
        ('  let issued=0,early=0;', '''  let issued=0,early=0;
  let sharing=false,asked=0,activeMusic=0;'''),
        (r'if (mailboxes && mailboxes.size<2 && /^data[\\/]music[\\/].+\.mp3$/i.test(path)) {',
         r'''if (/^data[\\/]music[\\/].+\.mp3$/i.test(path)) {
          job.musicPage=true;
          asked++;
          activeMusic++;
        }
        if (job.musicPage && sharing && mailboxes && mailboxes.size<2) {'''),
        ('    pending.delete(data.id);','''    if (job.musicPage) activeMusic--;
    pending.delete(data.id);'''),
        ('  if (mailboxes) {','''  source.testMusicIdle=()=>!activeMusic;
  source.testMusicArm=next=>{
    if (!mailboxes) throw Error('shared delivery unavailable');
    const previous=sharing;
    sharing=next;
    return [previous,asked,issued,early,activeMusic,mailboxes.size];
  };
  if (mailboxes) {''')])
    edit(path_resume.SOAK,[
        ('  const start=tag(0),times=[start];',f'''  const pattern='{ORDER}',period={SPAN},arms=[];
  const start=tag(0),times=[start];
  function select(next,elapsed) {{
    arms.push([frame,Math.round(elapsed*1000),...source.testMusicArm(next==='B')]);
  }}
  select(pattern[0],0);'''),
        ('    frame++;','''    frame++;
    if (arms.length<pattern.length && at-start>=period*arms.length && source.testMusicIdle())
      select(pattern[arms.length],at-start);'''),
        ('    return samples;','''    select('A',at-start);
    samples.at(-1).musicPair=arms;
    return samples;''')])


def capture(image,chrome,key,build,packs):
    freeze = outdoor_engine.freeze
    def run(launcher,prefix):
        def install(routes,pinned=None):
            instrument(routes,prefix)
            return freeze(routes,pinned)
        with patch.object(outdoor_engine,'freeze',install):
            return sound_timing.run(image,launcher,key,build,packs,'object-list',pressure=True,shared=True)
    data,trace = pump_clock.trace_run(chrome,run)
    samples = data['reload']['soak']
    data['pumpClock'] = pump_clock.compact(samples,trace['marks'])
    data['engineSpans'] = pump_clock.engine_spans(trace,data['pumpClock'])
    data['musicWake'] = music_wake.summarize(samples)
    return data


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome','build','packs','output'):
        cli.add_argument('--'+name,type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data = capture(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.packs)
    with args.output.open('x') as out:
        json.dump(data,out,separators=(',',':'),allow_nan=False)
