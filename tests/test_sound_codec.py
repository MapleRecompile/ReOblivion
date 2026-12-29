import json
import os
from pathlib import Path
import unittest

try:
    from tools.perf import sound_codec as codec
except ModuleNotFoundError as error:
    if error.name != 'compression':
        raise
    raise unittest.SkipTest('Sound page measurement needs compression.zstd')


class SoundCodec(unittest.TestCase):
    def test_first_touch_excludes_prior_pages_and_tracks_ambiguous_hits(self):
        requests, pages, _ = codec.demands(json.loads(codec.DEFAULT.read_bytes()))
        self.assertEqual((len(requests), len(pages)), (93, 201))
        self.assertEqual(sum(len(new) for _, new, _ in requests), 201)
        self.assertEqual(sum(count for _, _, count in requests), 195)
        self.assertEqual(sum(count != len(new) for _, new, count in requests), 6)
        raw = codec.bounds(requests, dict.fromkeys(pages, 65536))
        self.assertEqual(raw['payloadBytes'], [12779520]*2)
        self.assertEqual(raw['peakFrameBytes'], [917504]*2)
        self.assertEqual(raw['framesAbove256KiB'], [20]*2)

    def test_reader_cannot_claim_more_receipts_than_new_pages(self):
        data = json.loads(codec.DEFAULT.read_bytes())
        rows = data['reload']['soak'][1]['demand']['soundReads']
        rows[1][2] = rows[0][2]
        with self.assertRaisesRegex(ValueError, 'eviction'):
            codec.demands(data)
        data = json.loads(codec.DEFAULT.read_bytes())
        data['reload']['soak'][1]['demand']['soundReads'][0][5] -= 1
        with self.assertRaisesRegex(ValueError, 'receipts'):
            codec.demands(data)

    def test_charge_each_page_separately_and_skip_zero_receipts(self):
        requests = [(1, [0, 1, 2], 1), (1, [3, 4, 5, 6], 4), (2, [7], 0)]
        sizes = {0: 1, 1: 4096, 2: 4097, 3: 65536, 4: 65536, 5: 65536, 6: 60000, 7: 65536}
        measured = codec.bounds(requests, sizes)
        self.assertEqual(measured['payloadBytes'], [256609, 260705])
        self.assertEqual(measured['framesAbove256KiB'], [0, 1])

    @unittest.skipUnless(os.getenv('REOBLIVION_IMAGE'), 'needs a local image')
    def test_independent_pages_from_image(self):
        result = codec.measure(Path(os.environ['REOBLIVION_IMAGE']), json.loads(codec.DEFAULT.read_bytes()))
        self.assertEqual(sum(result['codecs'].values()), 201)
        self.assertEqual(result['zeroPages'], 0)
        self.assertEqual(sum(result['memberFormats'].values()), 39)
        totals = result['totals']
        self.assertLess(totals['candidate']['payloadBytes'][1], totals['legacy']['payloadBytes'][0])
        self.assertLess(totals['legacy']['payloadBytes'][1], totals['raw']['payloadBytes'][0])
