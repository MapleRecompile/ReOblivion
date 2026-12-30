import json
import subprocess
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
from tools.perf import outdoor_engine, outdoor_io, path_resume, quick_soak, sound_reads


def routes():
    return {name: ('text/javascript', (ROOT/name[1:]).read_bytes) for name in
            (sound_reads.ASSETS, path_resume.SOAK, '/web/host/media_graph.mjs')}


class SoundReads(unittest.TestCase):
    def test_read_at_scope_and_page_receipts(self):
        modules = routes()
        with patch.object(sound_reads, 'LIMIT', 3):
            sound_reads.instrument(modules)
        source = modules[sound_reads.ASSETS][1]().decode()
        soak = modules[path_resume.SOAK][1]().decode()
        js = source + soak[soak.index('export function framePages'):] + r"""
import assert from 'node:assert/strict';
const name='Data/Oblivion - Sounds.bsa', other='Data/Oblivion - Voices1.bsa';
let requests=0;
const src=assets([name,other].map(path=>({path,bytes:262144})),null,8,undefined,
  {windowPages:3,stats(){},async readPage(url,n){requests++;return new Uint8Array(n);}});
const read=src.readAt.bind(src);
await read(name,0,1);
const pages=framePages({...src});
await Promise.all([read(name,65535,65538),read(other,0,1)]);
assert.equal(src.readCachedAt(name,0,1).length,1);
const pending=read(name,196608,10);
pages.record(1,20,0,0);
const first=pages.take();
assert.equal(first.inFlight,1);
await pending;
await read(name,42,100);
pages.record(2,20,0,0);
const second=pages.take();
await read(name,0,2);
pages.record(3,20,0,0);
const overflow=pages.take();
assert.equal(overflow.dropped,1);
assert.equal(overflow.soundReads.length,0);
pages.close();
await read(name,10,2);
assert.equal(requests,5);
console.log(JSON.stringify([first,second]));
"""
        raw = subprocess.check_output(['node', '--input-type=module'], input=js.encode())
        self.assertNotIn(b'.bsa', raw)
        first, second = json.loads(raw)
        self.assertEqual(first['rows'][0][4:6], [131072, 65536])
        self.assertEqual(first['soundReceipts'], [[1, 1, 65536], [1, 2, 65536]])
        self.assertEqual(second['soundReceipts'], [[2, 3, 65536]])
        rows = first['soundReads']+second['soundReads']
        self.assertEqual([r[:4]+r[5:] for r in rows],
                         [[1, 1, 65535, 65538, 2], [1, 2, 196608, 10, 1], [2, 2, 42, 100, 0]])
        self.assertTrue(all(r[4] >= 0 for r in rows))
        data = dict(reload=dict(soak=[dict(frame=0), dict(frame=1, demand=first),
                                      dict(frame=2, demand=second)]))
        self.assertEqual(sound_reads.summarize(data)['reads'], 3)
        receipt = second.pop('soundReceipts')
        with self.assertRaisesRegex(ValueError, 'missing sound receipts'):
            sound_reads.summarize(data)
        second['soundReceipts'] = [[2, 3, 65535]]
        with self.assertRaisesRegex(ValueError, 'receipt mismatch'):
            sound_reads.summarize(data)
        second['soundReceipts'] = [[2, 1, 65536]]
        with self.assertRaisesRegex(ValueError, 'outside requested ranges'):
            sound_reads.summarize(data)
        second['soundReceipts'] = receipt
        for key in ('dropped', 'inFlight'):
            second[key] = 1
            with self.assertRaises(ValueError):
                sound_reads.summarize(data)
            second[key] = 0
        first['soundReads'][0][1] = 2
        with self.assertRaises(ValueError):
            sound_reads.summarize(data)

    def test_large_sound_windows_stop_at_the_third_page(self):
        for offset in (0, 1, 65535, 65536):
            row = [1, 1, offset, 3*65536-offset%65536, 123, 3]
            demand = dict(dropped=0, inFlight=0, soundReads=[row])
            data = dict(reload=dict(soak=[dict(frame=0), dict(frame=1, demand=demand)]))
            self.assertEqual(sound_reads.summarize(data)['reads'], 1)
            row[3] += 1
            with self.assertRaisesRegex(ValueError, 'invalid sound range'):
                sound_reads.summarize(data)

    def test_timer_and_frozen_scripts(self):
        modules = routes()
        name = path_resume.SOAK
        code = modules[name][1]().decode().replace('  const samples=[];', '  const samples=[];\n  const locks=[];')
        code = code.replace('yieldMs:parked', 'yieldMs:parked,frameRows,locks:locks.splice(0)')
        modules[name] = 'text/javascript', lambda: code.encode()
        modules['/profile'] = 'application/json', lambda: b'{"files":[{"bytes":32}],"frameIO":true}'
        modules['/asset/0/0'] = 'binary', lambda: self.fail('read before demand')
        outdoor_io.instrument_timer(modules)
        quick_soak.audio_routes(modules)
        freeze = outdoor_engine.freeze

        def run(*args, packs):
            self.assertEqual(packs, ROOT/'build'/'packs')
            self.assertEqual(args[-2:], ('cold', True))
            return outdoor_engine.freeze(modules)

        with patch.object(outdoor_io, 'run', run):
            digest = sound_reads.run(None, None, None, None, 'cold', True, ROOT/'build'/'packs')
        self.assertEqual(freeze(modules), digest)
        source = modules[name][1]()
        for marker in (b'soundReads:', b'timedPromotions:', b'pageIO:'):
            self.assertIn(marker, source)
        subprocess.run(['node', '--input-type=module', '--check'], input=source, check=True)
        with self.assertRaises(ValueError):
            sound_reads.instrument(modules)
