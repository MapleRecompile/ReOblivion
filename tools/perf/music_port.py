"""Measure ordinary Worker message tasks for a bounded, buffered music refill."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import music_wake, outdoor_io, sound_reads


def instrument(routes):
    music_wake.instrument(routes)
    mime, read = routes[music_wake.MEDIA]
    code = Path(__file__).with_suffix('.mjs').read_text() + '\n' + read().decode()
    hook = "    const task=new Controller({priority:'background'});"
    require(code.count(hook) == 1, 'unknown park dispatch')
    code = code.replace(hook, """    if (timers && consecutive<4) {
      wake.armed=false;
      wake.port=true;
      consecutive++;
      return musicPortTurn(globalThis.MessageChannel,noop);
    }
""" + hook)
    for hook, value in (
        ('  return {park,ready,begin,finish,', '  return {park,ready,begin,finish,port:()=>!!wake.port,'),
        ('  service.finishWake=resume.finish;', '  service.isPort=resume.port;\n  service.finishWake=resume.finish;')):
        require(code.count(hook) == 1, 'unknown music helper')
        code = code.replace(hook, value)
    routes[music_wake.MEDIA] = mime, lambda: code.encode()
    soak = music_wake.path_resume.SOAK
    mime, read = routes[soak]
    script = read().decode()
    for hook, value in (
        ('  let wakeCount=0;', '  const musicPort=[];\n  let wakeCount=0;'),
        ('musicWakes:musicWakes.splice(0),', 'musicWakes:musicWakes.splice(0),musicPort:musicPort.splice(0),'),
        ('          musicWakes.push(', '          musicPort.push(rt.serviceMusic.isPort());\n          musicWakes.push(')):
        require(script.count(hook) == 1, 'unknown music window')
        script = script.replace(hook, value)
    routes[soak] = mime, lambda: script.encode()


def summarize(samples):
    wakes = music_wake.summarize(samples)
    port, background = [], []
    for sample in samples[1:]:
        flags = sample.get('musicPort')
        require(isinstance(flags, list) and len(flags) == len(sample['musicWakes']), 'missing message policy')
        for flag, row in zip(flags, sample['musicWakes']):
            _, _, lead, streak, armed, cause, _, _, _, elapsed = row
            require(type(flag) is bool and not armed and cause != 'timer', 'unexpected timer')
            if flag:
                require(lead is not None and lead >= 3000 and streak < 4 and cause == 'none',
                        'ineligible message task')
                port.append(elapsed)
            else:
                require(streak == 4 or lead is None or lead <= 3000, 'missing message task')
                background.append(elapsed)
    require(port, 'no message turns')
    def stats(rows):
        return dict(count=len(rows), totalUs=sum(rows), over20ms=sum(n > 20000 for n in rows),
                    longestUs=max(rows, default=0))
    return dict(wakes=wakes, port=stats(port), background=stats(background))


def run(image, chrome, key, build, packs, engine):
    with patch.object(outdoor_io, 'instrument_timer', instrument):
        return sound_reads.run(image, chrome, key, build, engine, True, packs)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'packs', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--engine', default='list-miss')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
               args.build, args.packs, args.engine)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(summarize(data['reload']['soak']))
    print(sound_reads.summarize(data))
    outdoor_io.evidence(data, args.engine)
