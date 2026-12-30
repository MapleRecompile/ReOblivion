import unittest
from tools.perf import sound_receipts


class SoundReceipts(unittest.TestCase):
    def test_repeats_and_page_rounding(self):
        sizes = {1:(65536, 65000, 60000), 2:(65536, 10000, 10000)}
        frames = {4:[1]*4, 8:[1]*4+[2], 10:[1]}
        result = sound_receipts.summarize(frames, sizes)
        self.assertEqual((result['unique'], result['deliveries'], result['smaller']), (2, 10, 1))
        self.assertEqual(result['delta'], dict(bytes=595000, peak=270000, frame=8, over256KiB=1))
        self.assertEqual(result['compact'], dict(bytes=550000, peak=250000, frame=8, over256KiB=0))
        # Five individual charges cross the threshold despite fitting by total size.
        sizes[1] = 65536, 62000, 62000
        self.assertEqual(sound_receipts.summarize(frames, sizes)['compact']['over256KiB'], 1)

    def test_compact_turn(self):
        import json
        import os
        from pathlib import Path
        from tools.analyze.pe import REPORT
        from tools.perf import turn_delays, sound_reads

        data = json.loads((REPORT/'outdoor-list-miss-compact-sound-io3-120s-1920x1080-7059923b76d0-local.json').read_bytes())
        self.assertEqual(sound_reads.summarize(data), dict(reads=90, frames=32, longestUs=177300))
        rows = [row for sample in data['reload']['soak'][1:] for row in sample['demand']['soundReceipts']]
        self.assertEqual(len(rows), 179)
        self.assertEqual(len({r[1] for r in rows}), 179)
        result = turn_delays.summarize(data, 'list-miss')
        self.assertEqual(result['intervals'], 6672)
        self.assertEqual(result['elapsedTop'][0]['frame'], 2070)
        self.assertEqual(result['residualTop'][0]['frame'], 5801)
        self.assertEqual(result['receiptAndWait50'], 11)
        self.assertEqual(data['reload']['music']['underruns'], 0)
        self.assertEqual(set(result['gates'].values()), {'fail'})
        if directory := os.environ.get('REOBLIVION_COMPACT_PACKS'):
            proof = sound_receipts.compare(data, Path(directory))
            self.assertEqual(proof['delta']['bytes'], 7256103)
            self.assertEqual(proof['compact'], dict(bytes=6542751, peak=606406, frame=2070, over256KiB=9))
            self.assertEqual(proof['smaller'], 178)
