from hashlib import sha256
import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory
import unittest

import pefile

from tools.analyze.pe import CONFIG, EXE, REPORT, ROOT
from tools.perf import path_clock


class PathClock(unittest.TestCase):
    def test_rtti_and_gates(self):
        digest = json.loads((CONFIG/'inputs.lock.json').read_bytes())['files']['oblivion.exe']['sha256']
        self.assertEqual(sha256(EXE.read_bytes()).hexdigest(), digest)
        data = pefile.PE(str(EXE), fast_load=True).get_memory_mapped_image()

        def word(va):
            return struct.unpack_from('<I', data, va-0x400000)[0]

        def classname(table):
            name = word(word(table-4)+12)+8-0x400000
            return data[name:data.index(0, name)]

        self.assertEqual(classname(0xa2e98c), b'.?AVLowProcess@@')
        self.assertEqual([word(0xa2e98c+i) for i in (8, 16, 32, 40)],
                         [0x632e30, 0x633d80, 0x6301a0, 0x61bb10])
        for va, name in [(0xa2aaac, b'Actor'), (0xa2c51c, b'Character'), (0xa2d9ac, b'Creature'),
                         (0xa302ac, b'PlayerCharacter')]:
            self.assertEqual(classname(va), b'.?AV'+name+b'@@')
            self.assertEqual(word(va+0x1c0), 0x5f5e20)
        for pc, va in [(0x65e446, 0x9eb4e0), (0x65e758, 0x9ff030), (0x65ea02, 0xa30e8c)]:
            self.assertEqual(struct.unpack_from('<f', data, va-0x400000)[0], path_clock.GATES[pc][1])
        self.assertEqual(data[0x5f3a48:0x5f3a51], b'GameHour\x00')

    def test_reasons(self):
        rows = [[i+1, 0x65e446, 0x66367a, old, 10, extra]
                for i, (old, extra) in enumerate([(9, 0), (8, 0), (23, 0), (9.9, 1), (9.9, 0)])]
        rows.append([0, 0x63474d, 0x5f5ffe, 0, 0, 0])
        detail = path_clock.summarize(dict(previousHour=9.999, values=rows), [2, 7, 1])
        self.assertEqual(detail['low'], dict(elapsed=2, rollback=1, forced=1, below=1, newlyDue=1, extraNonzero=1))
        self.assertEqual(detail['lowSubmitted'], 2)
        self.assertEqual(detail['checkParents'], {'0x5f5ffe': 1})
        rows[0][4] = float('nan')
        with self.assertRaises(ValueError):
            path_clock.summarize(dict(previousHour=9, values=rows), [])

    def test_recorded_hour_crossing(self):
        report = REPORT/'path-clock-io3-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads(report.read_bytes())
        result = path_clock.evidence(data)
        self.assertEqual(result['frame'], 5677)
        self.assertEqual(data['pathPhases']['firstSearch']['us'], 203801)
        self.assertEqual(result['actors'], 1312)
        self.assertEqual(result['parents'], {'0x65e446': 1310, '0x66313c': 2})
        self.assertEqual(result['roots'], {'0x66367a': 1310})
        self.assertEqual(result['checkParents'], {'0x5f5ffe': 1239})
        self.assertEqual(result['low'], dict(elapsed=1310, newlyDue=1310, extraNonzero=0))
        self.assertEqual(result['distinctLow'], 1310)
        self.assertEqual(result['lowSubmitted'], 170)
        self.assertEqual(result['identities']['submit']['calls'], 170)
        self.assertEqual(result['pairs'], 1)
        old, current, count = result['common'][0]
        self.assertEqual((old, result['previous'], current, count),
                         (16.009824752807617, 17.009716033935547, 17.0098819732666, 1310))
        self.assertLess(result['previous']-old, 1)
        self.assertGreaterEqual(current-old, 1)

        # Compare both sampling windows *inside this run*. Ordinals have
        # no meaning across frames or between different browser launches.
        trace = next(s['callTrace'] for s in data['reload']['soak'] if s['callTrace'])
        full = [(actor, parent) for actor, parent, *_ in trace['hours']['values'] if parent != 0x63474d]
        limited = [actor for actor, (_, tag, pc) in zip(trace['activityIds'], trace['rows'], strict=True)
                   if tag == 1 and pc == 0x5f614e]
        selected = set(limited)
        self.assertEqual(len(selected), 1277)
        self.assertEqual([actor for actor, _ in full if actor in selected], limited)
        self.assertEqual(sum(parent == 0x65e446 and actor in selected for actor, parent in full), 1275)
        self.assertEqual(sum(parent == 0x66313c and actor in selected for actor, parent in full), 2)
        self.assertEqual([j for j, (actor, _) in enumerate(full) if actor not in selected],
                         [*range(33), 789, 790])

    def test_wasm(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_clock.prepare(host)
            runtime = host/'web/host/runtime.mjs'
            subprocess.run(['node', '--check', str(runtime)], check=True)
            js = runtime.read_text()
            source = js[js.index('  const hourBuffer='):js.index('  function advance(thread,pc)')]
            harness = (ROOT/'tests/perf/path_callers.mjs').read_text()
            for old, new in [('pathMark,activity}', 'pathMark,activity,clockVisit}'),
                             ('guest+stack,16', 'guest+stack,112'),
                             ('12:0x5f614e}', '12:0x5f614e,96:0x65e446,124:0x41100000,128:0x41200000,132:0x66367a}'),
                             ('32:0x27c000}', '32:0x27c000,416:0x5f5ffe}'),
                             ('watchStart();', '''watchStart();
new Uint32Array(memory.buffer,guest+0xad5070,1)[0]=0x110000;
new Float32Array(memory.buffer,guest+0x110024,1)[0]=9.5;
watchPresent(0,0);''')]:
                self.assertEqual(harness.count(old), 1)
                harness = harness.replace(old, new)
            harness += """
assert.deepEqual(trace.hours,{previousHour:9.5,values:[
  [1,0x65e446,0x66367a,9,10,0],[0,0x63474d,0x5f5ffe,0,0,0]]});
"""
            subprocess.run(['node', '--input-type=module', '-', str(host/'lock.wasm')],
                           input=source+harness, text=True, check=True)
