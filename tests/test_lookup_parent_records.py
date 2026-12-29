import json
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT,ROOT
from tools.perf import camera_match,lookup_parents as probe


class LookupParentRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.runs=[json.loads((REPORT/f'{name}-distance-120s-1920x1080-{probe.LEAN_COLD[:12]}-local.json').read_bytes())
                  for name in ('lookup-parents','task-turn')]

    def test_camera_music_and_queue(self):
        pair=camera_match.compare(*self.runs)
        self.assertTrue(pair['comparable'],pair['reasons'])
        self.assertEqual(pair['presets'],['distance','distance'])
        for i,data in enumerate(self.runs):
            game=data['reload']
            self.assertEqual(game['wasmSha256'],probe.LEAN_COLD)
            self.assertEqual(data['sidecarSha256'],probe.DIGEST)
            exterior.check_audio(game,restart=True)
            rows=game['soak']
            exterior.check_batches(rows)
            exterior.frame_io_summary(rows)
            self.assertEqual(game['music']['underruns'],0)
            q=probe.queue_probe.summarize(rows)
            self.assertEqual((q['valid'],q['busy'],q['failed']),[(50,58,0),(95,0,0)][i])
            self.assertEqual(q['callbackDelayMs']['median'],[2107.45,39.7][i])
            self.assertEqual(rows[-1].get('taskCounts'),[None,dict(extraTurns=1599,musicTurns=89)][i])
            sites=probe.lock_sites.summarize(rows)
            for sample,info in zip(rows[1:],sites['windows'],strict=True):
                m=sample['peakParents']
                self.assertEqual((m['frame'],m['hits']),(info['busiest']['frame'],info['busiest']['counts'][1]))
                self.assertEqual((m['bad'],m['overflow'],m['unknown']),(0,0,[0,0,0]))
                self.assertEqual(m['hits'],sum(n for _,n in m['rows'])+m['other'])
            peak=rows[-1]['peakParents']
            self.assertEqual(peak['frame'],[5202,4647][i])
            self.assertEqual(max(peak['rows'],key=lambda r:r[1]),[0x4ae41b,[24291,23523][i]])
            at=[r for r in rows[-1]['demand']['rows'] if r[0]==peak['frame']]
            self.assertEqual(len(at),1)
            self.assertEqual((at[0][2],sum(at[0][4:])),(0,0))

    @unittest.skipUnless((ROOT/'generated/post/source-map.json').is_file(),'local generated source map required')
    def test_ranked_parents_against_source_map(self):
        for i,data in enumerate(self.runs):
            peaks=probe.analyze(data)['parents']
            self.assertEqual(peaks[-1]['hits'],[69625,65975][i])
            self.assertEqual(peaks[-1]['ranked'][0],dict(returnPC='0x4ae41b',block='0x4ae414',entry='0x4cde00',
                wrapper='0x41d1b7',key='0x32',hits=[24291,23523][i]))
