import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, outdoor_io, path_allocator as trial, quick_soak


class AllocatorSources(unittest.TestCase):
    def test_private_sidecar(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            trial.prepare(host)
            files = routes()
            files['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', '/web/host/media_graph.mjs'):
                files[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            outdoor_io.instrument_timer(files)
            trial.instrument(files)
            files['/profile'] = 'application/json', lambda: b'{"files":[{"bytes":68192}],"frameIO":true}'
            quick_soak.audio_routes(files)
            soak = trial.sources.mix.SOAK
            code = files[soak][1]()
            for marker in (b'heapRows.push(', b'sourceRows.push(', b'timedPromotions:', b'pageIO:'):
                self.assertEqual(code.count(marker), 1)
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, soak):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[key][1](), check=True)
            build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-locks/cold'))
            if not (build/'oblivion.wasm').is_file():
                self.skipTest('requires local cold engine')
            self.assertEqual(quick_soak.digest(build/'oblivion.wasm'), outdoor_io.outdoor_engine.ENGINES['cold'])
            subprocess.run(['node', 'tests/perf/path_allocator.mjs', host, build.resolve()], cwd=ROOT, check=True)

    def test_coverage_and_overflow(self):
        source = [[1,0,0,0,0],0,3,0,[[0x401a67,510,1]]]
        key = (3<<10)|8
        row = [510,1,3,0,[[key,510,1],[1<<14,3,0]]]
        self.assertEqual(trial.decode(row, source)['ranked'][0],
                         dict(operation='allocate', source='temporaryList', size=8, cached=510, js=1))
        for bad in ([511,0,3,0,[]], row[:4], [510,1,4,0,row[4]], row[:4]+[[[key,509,1]]],
                    row[:4]+[[[key,255,1],[key,255,0]]], row[:4]+[[[0x5db967,510,1]]]):
            with self.assertRaises(ValueError):
                trial.decode(bad, source)
        many = [510,1,0,0]
        self.assertEqual(trial.decode(many, source)['entries'], 511)
        full = [510,1,1,0,[[1024+i,1,0] for i in range(8,40)]]
        self.assertEqual(trial.decode(full, source)['omitted']['allocCached'], 478)

    def test_historical_totals_with_synthetic_unattributed_slots(self):
        data = json.loads((REPORT/'path-lock-sources-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        samples = data['reload']['soak']
        for sample in samples:
            sample['heapRows'] = []
            for source in sample['sourceRows']:
                sites = {pc:[cached,js] for pc,cached,js in source[4]}
                values = [sites.get(pc,[0,0]) for pc in (0x401a67,0x401d11)]
                row = values[0] + values[1]
                if sum(row) >= trial.LIMIT:
                    row.append([[i<<14,*pair] for i,pair in enumerate(values) if sum(pair)])
                sample['heapRows'].append(row)
        data.update(sidecarSha256=trial.DIGEST, allocator=trial.summarize(samples, data['lockSources']['peaks']))
        result = trial.evidence(data)
        peak = result['peaks']['near102s']
        self.assertEqual((peak['frame'], peak['entries']), (4376,15915))
        self.assertEqual(peak['ranked'][0]['source'], 'invalid')
        data['allocator']['peaks']['near102s']['entries'] += 1
        with self.assertRaisesRegex(ValueError, 'changed allocator evidence'):
            trial.evidence(data)

    def test_real_allocator_peak(self):
        from collections import Counter
        data = json.loads((REPORT/'path-allocator-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = trial.evidence(data)
        peak = result['peaks']['mostAllocator']
        self.assertEqual(result['detailedFrames'], 22)
        self.assertEqual((peak['frame'], peak['entries']), (4362, 15964))
        self.assertEqual(peak, result['peaks']['near102s'])
        self.assertFalse(any(peak['omitted'].values()))
        sizes, sources = Counter(), Counter()
        for item in peak['ranked']:
            n = item['cached']+item['js']
            sizes[item['size']] += n
            sources[item['source']] += n
        self.assertEqual([sizes[i] for i in [8, 12, 16, 20]], [8276, 3264, 2001, 1260])
        self.assertEqual((sources['temporaryList'], sources['dropTemporaryList']), (1313, 1313))
        self.assertEqual(sources['otherWrapper'], 10190)
        self.assertEqual(sum(sizes.values()), peak['entries'])
