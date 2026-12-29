"""Count the actor change-mask paths in a private seven-path build."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import compose_cold, lock_soak, outdoor_engine, outdoor_io, stack_trial

DRIVER = '3a652de14a4d09425632a26017bd524f8e44c4705d8f3eddc97ca4d2132476b9'
FIELDS = ('zero', 'nonzero', 'direct', 'conditional', 'hit', 'miss', 'write',
          'other', 'otherHit', 'otherMiss', 'otherWrite', 'badStack')


def transform(code):
    # c->r[4] is ESP. At 452f29 the lookup callee has already popped
    # both parameters. The three saved registers remain until 452f79.
    defs = '''
static unsigned __attribute__((address_space(1))) actor_zero, actor_nonzero,
    actor_direct, actor_conditional, actor_hit, actor_miss, actor_write,
    actor_other, actor_otherHit, actor_otherMiss, actor_otherWrite, actor_badStack;
extern "C" unsigned actor_count(unsigned i) {
    switch (i) {
''' + ''.join(f'    case {i}: return actor_{name};\n' for i, name in enumerate(FIELDS)) + '''
    default: return 0;
    }
}
static inline unsigned actor_caller(X86* c, unsigned offset) {
    unsigned sp=c->r[4],pc;
    if (sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-offset-4u) {
        ++actor_badStack;
        return 0;
    }
    __builtin_memcpy(&pc,g_mem+sp+offset,4);
    return pc;
}
static inline bool actor_path(X86* c) {
    unsigned pc=actor_caller(c,12);
    return pc==0x453c2cu || pc==0x453c1au;
}
'''
    marker = 'static __attribute__((always_inline)) bool calls_region('
    pair = '''    case 74u: return stack_zone_00452e00(c,va,left,prev);
    case 75u: return zone_00453a00(c,va,left,prev);'''
    edits = [
        (marker, defs+marker),
        (pair, pair.splitlines()[0]+'''
    case 75u: {
        bool ran=zone_00453a00(c,va,left,prev);
        if (ran && prev==0x453bf9u && !reob_fault) {
            actor_nonzero+=(c->r[0]&255u)!=0;
            actor_zero+=(c->r[0]&255u)==0;
        }
        return ran;
    }'''),
        ('        hot_00452f10(c);', '''        {
            unsigned pc=actor_caller(c,0);
            actor_direct+=pc==0x453c2cu;
            actor_conditional+=pc==0x453c1au;
            actor_other+=pc!=0x453c2cu && pc!=0x453c1au;
        }
        hot_00452f10(c);'''),
        ('        hot_00452f29(c);', '''        {
            bool actor=actor_path(c), hit=(c->r[0]&255u)!=0;
            actor_hit+=actor & hit;
            actor_miss+=actor & !hit;
            actor_otherHit+=!actor & hit;
            actor_otherMiss+=!actor & !hit;
        }
        hot_00452f29(c);'''),
        ('        hot_00452f6f(c);', '''        hot_00452f6f(c);
        if (!reob_fault) {
            bool actor=actor_path(c);
            actor_write+=actor;
            actor_otherWrite+=!actor;
        }''')]
    for marker, text in edits:
        require(code.count(marker) == 1, 'missing actor site '+marker)
        code = code.replace(marker, text)
    return code


def rewrite(source, paired):
    compose_cold.rewrite(source, paired, combined_transform=True)
    m = snapshot(source)
    driver = source/'driver.cpp'
    require(sha(driver) == DRIVER, 'changed seven-path driver')
    driver.write_text(transform(driver.read_text()))
    m['exports'].append('actor_count')
    m['files']['driver.cpp'] = sha(driver)
    m['generator']['tools/perf/actor_lookup.py'] = sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


ENGINE = 'actor-lookup'
DIGEST = '14b7c4995f6ad24ed5ed3f1e2b0c94ee9f17b87b5fae013e91b3f72a5dc4e008'


def instrument(routes):
    reads = ','.join(f'w.actor_count({i})>>>0' for i in range(len(FIELDS)))
    for name, edits in (
        (lock_soak.RUNTIME, [('sidecarActive:!!candidate,', f'actorCounts:()=>[{reads}],')]),
        (lock_soak.SOAK, [
            ('  const locks=[];', '\n  const actorRows=[];\n  let actorCounts=rt.actorCounts();'),
            ('        lastLocks=totalLocks;', '''
        const current=rt.actorCounts();
        actorRows.push(current.map((n,i)=>n-actorCounts[i]));
        actorCounts=current;'''),
            ('lockHits:rt.lockCount(),', 'actorCounts,actorRows:actorRows.splice(0),')])):
        mime, read = routes[name]
        code = read().decode()
        for marker, extra in edits:
            require(code.count(marker) == 1, 'unexpected actor hook '+marker)
            code = code.replace(marker, marker+extra)
        routes[name] = mime, lambda code=code: code.encode()


def run(image, chrome, key, build):
    freeze = outdoor_engine.freeze

    def capture(routes, pinned=None):
        instrument(routes)
        return freeze(routes, pinned)

    require(sha(build/'oblivion.wasm') == DIGEST, 'unexpected actor engine')
    with patch.dict(outdoor_engine.ENGINES, {ENGINE: DIGEST}), patch.object(outdoor_engine, 'freeze', capture):
        return outdoor_io.run(image, chrome, key, build, engine=ENGINE, timer=True)


def row(values):
    require(len(values) == len(FIELDS) and all(type(n) is int and 0 <= n < 2**32 for n in values)
            and values[-1] == 0, 'invalid actor counters')
    return dict(zip(FIELDS, values))


def summarize(samples):
    require(samples[0]['frame'] == 0 and not samples[0]['actorRows'], 'unexpected actor preroll')
    row(samples[0]['actorCounts'])
    windows, frames = [], []
    for prev, cur in zip(samples, samples[1:]):
        rows = cur['actorRows']
        require(len(rows) == len(cur['frameRows']) == len(cur['locks']) == cur['frame']-prev['frame'] > 0,
                'misaligned actor observations')
        for i, values in enumerate(rows):
            us, _, wait, park = cur['frameRows'][i]
            frames.append(dict(frame=len(frames)+1, us=us, wait=wait, park=park,
                               locks=cur['locks'][i], **row(values)))
        counts = list(map(sum, zip(*rows)))
        row(cur['actorCounts'])
        require([a+b for a, b in zip(prev['actorCounts'], counts)] == cur['actorCounts'],
                'inconsistent actor totals')
        windows.append(dict(first=prev['frame']+1, last=cur['frame'], **row(counts)))
    totals = row([sum(w[k] for w in windows) for k in FIELDS])
    return dict(windows=windows, totals=totals, mostLocks=max(frames, key=lambda f: f['locks']),
                mostCalls=max(frames, key=lambda f: f['direct']+f['conditional']),
                active=sum(bool(f['direct']+f['conditional']) for f in frames))


def evidence(data):
    with patch.dict(outdoor_engine.ENGINES, {ENGINE: DIGEST}):
        outdoor_io.evidence(data, ENGINE)
    return summarize(data['reload']['soak'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    cli.add_argument('--chrome', type=Path)
    cli.add_argument('--from-wasm')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    if not args.chrome:
        require(not args.output and not args.from_wasm, 'capture needs Chrome')
        print(stack_trial.build_trial(args.build, True, rewrite, late_prefix=True))
    else:
        require(args.from_wasm and args.output and not args.output.exists() and args.output.parent.is_dir(),
                'provide save key and fresh output')
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
        with args.output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
        print(evidence(data))
