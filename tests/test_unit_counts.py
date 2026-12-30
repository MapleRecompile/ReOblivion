from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes, prepare
from tools.analyze.pe import ROOT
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
