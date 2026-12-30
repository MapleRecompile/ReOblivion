import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes, prepare
from tools.analyze.pe import ROOT, REPORT
from tools.perf import approach, ini_soak, lock_soak, opt_soak, outdoor_io, quick_soak
from tools.perf import unit_counts as binary, unit_soak as trial


class UnitCounts(unittest.TestCase):
    def test_guarded_counters(self):
        self.assertLessEqual(4096 + binary.RING*4, binary.PAGES << 16)
        self.assertEqual(len({binary.counter(i) for i in range(382)}), 382)
        for bad in (-1, 382):
            with self.assertRaisesRegex(ValueError, 'counter slot'):
                binary.counter(bad)
        with self.assertRaisesRegex(ValueError, 'seven-path'):
            binary.rewrite(b'bad build')
        with self.assertRaisesRegex(ValueError, 'list-miss engine pair'):
            binary.rewrite(b'bad', b'bad')
        with self.assertRaisesRegex(ValueError, 'unit inventory'):
            binary.names(b'\x00', 0, 1)

    def test_replay_hooks(self):
        files = routes()
        for name in ('/web/host/media_graph.mjs', ini_soak.PROFILE):
            files[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files, 'distance', async_music=True)
            outdoor_io.instrument_timer(files)
            trial.instrument(files)
            code = quick_soak.receipt_snapshots(files[lock_soak.SOAK][1]().decode())
            self.assertEqual(files[lock_soak.RUNTIME][1]().count(b'w.unit_counts.buffer'), 1)
            for marker in ('const unitData=', 'unitCalls.push(', 'unitPeak=peakUnits',
                           'const demand=pages?.take(),pageIO=source.stats()'):
                self.assertEqual(code.count(marker), 1)
            subprocess.run(['node', '--input-type=module', '--check'], input=code, text=True, check=True)

    def test_wraparound_and_sparse_peak(self):
        js = """
        import assert from 'node:assert/strict';
        const rt={unitData:new Uint32Array(257*16384)};
        rt.unitData[381]=0xfffffffe;
        rt.unitData[164]=0xffffffff;
        const frame=300,locks=Array(256).fill(19);
        """+trial.SETUP+"""
        unitData[381]=2;
        unitData[164]=1;
        unitData[200]=2;
        unitData.set([0x630000,0x65eded],1024+mask-1);
        unitData.set([0x630000,0x66000a],1024);
        """+trial.RECORD+"""
        assert.deepEqual(unitCalls,[4]);
        assert.equal(peakUnits.counts[164],2);
        assert.equal(peakUnits.counts[381],4);
        assert.equal(prevUnits[381],2);
        const samples=[{},{unitSample:ordinaryUnits}];
        """+trial.FINISH+"""
        assert.deepEqual(samples[1].unitSample.trace,[0x65eded,0x66000a]);
        assert.deepEqual(samples[1].unitPeak.trace,[0x630000,0x630000]);
        assert.deepEqual(samples[1].unitPeak.top,[[0x630000,2],[0x65eded,1],[0x66000a,1]]);
        """
        subprocess.run(['node', '--input-type=module'], input=js, text=True, check=True)

    def test_ordered_frame_keeps_all_units_and_checks_counts(self):
        data = json.loads((REPORT/'unit-counts-io3-120s-1920x1080-bb40c83f8016-local.json').read_bytes())
        bases = data['unitBases']
        before, sample = data['reload']['soak'][:2]
        fixed = sample['unitSample']
        with self.assertRaisesRegex(ValueError, 'missing PC'):
            trial.check_sample(bases, before, sample, fixed, False, True)
        pcs = [pc for pc, count in zip(bases, fixed['counts']) for _ in range(count)]
        fixed['trace'] = pcs
        result = trial.check_sample(bases, before, sample, fixed, False, True)
        self.assertEqual(result['sampled'], 33623)
        pcs[-1] = pcs[0]
        with self.assertRaisesRegex(ValueError, 'excess PC'):
            trial.check_sample(bases, before, sample, fixed, False, True)
        js = """
        import assert from 'node:assert/strict';
        const trace=[0x401000,0x8b7fc0,0x857db7,0x720008,0x8b7fc0];
        const samples=[{},{unitSample:{trace}}],peakUnits={trace};
        """+trial.finish(True)+"""
        assert.deepEqual(samples[1].unitSample.trace,trace);
        assert.deepEqual(samples[1].unitPeak.trace,[]);
        """
        subprocess.run(['node', '--input-type=module'], input=js, text=True, check=True)

    def test_recorded_1080p_turn(self):
        data = json.loads((REPORT/'unit-counts-io3-120s-1920x1080-bb40c83f8016-local.json').read_bytes())
        result = trial.evidence(data)
        self.assertEqual(result['calls'], 235197319)
        self.assertEqual(result['ordinary'], 7031)
        self.assertAlmostEqual(result['meanOrdinary'], 32345.59195, places=5)
        self.assertEqual(result['peak']['calls'], 1753422)
        self.assertEqual(result['peak']['frame'], data['pathTrial']['mostLocks']['frame'])
        self.assertEqual(result['peak']['top'][3], ['00630000', 123854])
        self.assertEqual(result['peak']['sampled'], 65536)
        self.assertTrue(all(w['top'][0][0] == '00720008' for w in result['windows']))
        self.assertEqual([w['sample']['sampled'] for w in result['windows']], [283,283,278,275])
        samples = data['reload']['soak']
        bases = data['unitBases']
        self.assertEqual(samples[-1]['unitPeak']['top'][:2], [[0x467c50,71666],[0x467c54,71666]])
        self.assertEqual(data['reload']['music']['underruns'], 0)
        for array, index, bad, msg in (
                (bases, 0, 0, 'unit order'),
                (samples[1]['unitTotals'], 0, True, 'unit vector'),
                (samples[2]['unitCalls'], 0, 0, 'unit totals'),
                (samples[3]['unitSample']['trace'], 0, 0, 'trace PC'),
                (samples[4]['unitPeak']['counts'], 0, 1 << 31, 'frame counters'),
                (samples[4]['unitPeak']['top'][0], 1, 1, 'peak ranking')):
            original = array[index]
            array[index] = bad
            with self.assertRaisesRegex(ValueError, msg):
                trial.summarize(bases, samples)
            array[index] = original

    def test_real_order_results(self):
        path = REPORT/'unit-counts-io3-120s-1920x1080-bb40c83f8016-local.json'
        report = json.loads((REPORT/'unit-replay-f4c42011dcec-local.json').read_bytes())
        self.assertEqual(report['source'], trial.sha(path))
        self.assertEqual(report['processes'], 6)
        for key, count in [('0065eded',107), ('0066000a',1012), ('00630000',65536)]:
            run = report['runs'][key]
            self.assertEqual(len(run['rows']), 6)
            self.assertTrue(all(r['held'] == count for r in run['rows']))
            if key != '00630000':
                self.assertTrue(all(r['windowHits'] == 0 for r in run['rows']))
            self.assertEqual(run['wins']['faster'], sum(r['faster'] for r in run['rows']))
