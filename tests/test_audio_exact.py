import json
import os
from pathlib import Path
import subprocess
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
try:
    from tools.perf import audio_exact as trial
except ModuleNotFoundError as error:
    if error.name != 'compression':
        raise
    raise unittest.SkipTest('Sound replay needs compression.zstd')


class AudioExact(unittest.TestCase):
    def test_matches_player_on_three_page_reads_and_sustained_stream(self):
        groups = [[28694, 41872, 46106], [46868], [35960, 50779, 42024],
                  [35787, 26765], [31111, 38186, 28017]]
        self.assertAlmostEqual(trial.replay(groups, 5, 4096)[0], 205.002)
        self.assertAlmostEqual(trial.replay(groups, 5, 1)[0], 115.001)
        groups += [[65536, 45344, 137], [36259, 62555]]*20
        js = """
import {createPacer} from './web/r2/pacing.mjs';
let now=0, serial=0;
const pacer=createPacer({profile:'balanced-audio',clock:()=>now}), starts=[];
now=500;
for(const group of GROUPS){
  const ids=group.map(size=>{
    const id=String(++serial);
    pacer.enqueue(id,size,{priority:'blocking'});
    return id;
  });
  for(const id of ids){
    let permit=pacer.poll();
    while(!permit.id) {
      if(!(permit.wakeAt>now)) throw Error('stalled');
      now=permit.wakeAt;
      permit=pacer.poll();
    }
    if(permit.id!==id) throw Error('reordered request');
    starts.push(now-500);
  }
  now+=5;
  for(const id of ids) pacer.finish(id);
}
console.log(JSON.stringify(starts));
"""
        starts = json.loads(subprocess.check_output(['node', '--input-type=module'],
            input=js.replace('GROUPS', json.dumps(groups)).encode(), cwd=ROOT))
        _, simulated = trial.replay(groups, 5, 4096)
        self.assertEqual(len(starts), len(simulated))
        for a, b in zip(starts, simulated):
            self.assertAlmostEqual(a, b)

    def test_exact_stays_bounded_on_tiny_and_mixed_requests(self):
        for groups in ([[1]]*514, [[65536, 54493, 42383], [7589, 62404]]*24):
            _, issued = trial.replay(groups, 0, 1)
            sizes = [size for group in groups for size in group]
            for i, now in enumerate(issued):
                for ms, limit in [(100, trial.BURST), (1000, trial.RATE)]:
                    active = [sizes[j] for j in range(i+1) if now-issued[j] < ms]
                    self.assertLessEqual(len(active), 512)
                    self.assertLessEqual(sum(active), limit)

    def test_revisit_does_not_double_count_resident_pages(self):
        sizes = {1: 10, 2: 20, 3: 40, 4: 80}
        rows = [(10, [1, 2, 3], 2), (10, [4], 1)]
        with patch.object(trial.codec, 'demands', return_value=(rows, set(sizes), set())):
            result = trial.revisit({}, {1, 4, 5}, sizes)
            self.assertEqual(result, dict(shared=2, onlyPrior=1, networkPages=[1, 2],
                    payloadBytes=[20, 60], peakFrameBytes=[20, 60], framesAbove256KiB=[0, 0]))
            self.assertEqual(trial.revisit({}, set(sizes), sizes)['payloadBytes'], [0, 0])
            self.assertEqual(trial.revisit({}, set(), sizes)['payloadBytes'], [110, 140])

    def test_bad_demands(self):
        for group in ([0], [65537], [1]*4):
            with self.assertRaises(ValueError):
                trial.replay([group], 5, 1)

    @unittest.skipUnless(os.getenv('REOBLIVION_IMAGE'), 'needs local game image')
    def test_measured_reports(self):
        data = trial.measure(Path(os.environ['REOBLIVION_IMAGE']))
        packed, other = data[trial.DELTA.name], data[trial.codec.DEFAULT.name]
        for run, count, choices, over in [(packed, 88, 216, 8), (other, 93, 486, 12)]:
            self.assertEqual((run['reads'], run['choices']), (count, choices))
            self.assertEqual(run['overWindow4096'], [over, over])
            self.assertEqual(run['overWindow1'], [over, over])
            for row in run['replays'].values():
                self.assertEqual(row['roundedMaxMs'], row['exactMaxMs'])
        for run, only, pages, payload, over in [
            (packed, 75, [58, 59], [2515888, 2541100], 3),
            (other, 60, [73, 73], [2968057, 3004161], 5),
        ]:
            warm = run['revisit']
            self.assertEqual((warm['shared'], warm['onlyPrior']), (126, only))
            self.assertEqual((warm['networkPages'], warm['payloadBytes']), (pages, payload))
            self.assertEqual(warm['framesAbove256KiB'], [over, over])
        for row in packed['replays'].values():
            self.assertEqual(row['changedFrames'], [])
        self.assertEqual(other['replays'][5]['changedFrames'], [1654, 3197])
        self.assertEqual(other['replays'][5]['savedMs'], [95.001, 95.001])
