"""Selection uses earlier edge counts only, with the existing region budget."""
from copy import deepcopy
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.build_client import sha

from tools.perf.steady_regions import analyze, expand, plan


class SteadyRegions(unittest.TestCase):
    def test_new_bucket_ranked_by_training_and_existing_free_slots(self):
        # Two smaller edges outweigh a single hotter edge. The first bucket
        # already exists, so adding one more entry there is always feasible.
        rows=[(1,2,40,10),(2,3,20,9),(513,515,27,1),(515,520,28,2),
              (520,513,0,23),(1025,1026,51,30000)]
        result,pcs=plan(rows,{1,2},cap=2)
        self.assertEqual(pcs,[3,513,515,520])
        self.assertEqual(result['buckets'],2)
        self.assertEqual(result['extraTraining'],75)
        self.assertEqual(result['extraHeldOut'],35)
        self.assertEqual(plan(rows,{1,2},cap=1)[1],[3])

    def test_duplicate_destinations_and_equal_weight(self):
        rows=[(1030,1025,30,1000),(515,513,30,1),(513,513,2,8)]
        result,pcs=plan(rows,set(),cap=1)
        self.assertEqual(pcs,[513,515])
        self.assertEqual(result['extraTraining'],32)
        self.assertEqual(result['extraHeldOut'],9)

    def test_reject_cross_bucket(self):
        with self.assertRaisesRegex(ValueError,'bucket-local'):
            plan([(511,512,40,30)],set())

    def test_report_selection_is_ordered_and_disjoint(self):
        from tools.export.regions import EXPANDED_PCS, WALK_PCS
        path=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb/walk-steady.json'
        report=json.loads(path.read_bytes())
        chosen=report['selection']
        pcs=[int(pc,16) for pc in chosen['added']]
        self.assertEqual(pcs,sorted(set(pcs)))
        self.assertEqual(len(pcs),chosen['extraBlocks'])
        self.assertTrue(set(pcs).isdisjoint(EXPANDED_PCS+WALK_PCS))
        self.assertEqual(len({p>>9 for p in pcs+list(EXPANDED_PCS+WALK_PCS)}),chosen['buckets'])
        self.assertLessEqual(chosen['buckets'],255)
        self.assertLessEqual(chosen['extraHeldOut'],report['coverage']['missing'][1])
        self.assertEqual(sum(sum(x) for x in report['coverage'].values()),report['samples'])

    def test_successor_map_requires_identical_region_translation(self):
        with TemporaryDirectory() as tmp:
            source=Path(tmp)/'source'
            source.mkdir()
            output=source.parent/'out'
            (source/'source-map.json').write_text('{}')
            (source/'driver.cpp').write_text('router')
            (source/'regions.cpp').write_text('reviewed')
            manifest=dict(walkPrefix=True,regionIndex='u8-driver',files={'source-map.json':'new'},
                          sceneRegions=['0x00401000'],generator={})
            selection=dict(added=['0x00401001'],verifiedRegionSources={'new':sha(source/'regions.cpp')})
            report=dict(sourceMap='old',selection=selection)
            with patch('tools.perf.steady_regions.snapshot',side_effect=lambda _:deepcopy(manifest)), \
                 patch('tools.perf.steady_regions.region_router',return_value='router'), \
                 patch('tools.perf.steady_regions.region_source',return_value='changed') as render:
                with self.assertRaisesRegex(ValueError,'wrong source'):
                    expand(source,dict(sourceMap='other',selection={}),output)
                with self.assertRaisesRegex(ValueError,'changed region'):
                    expand(source,report,output)
                self.assertFalse(output.exists())
                render.return_value='reviewed'
                expand(source,report,output)
                self.assertEqual((output/'regions.cpp').read_text(),'reviewed')

    def test_original_distinct_count_survives_selection(self):
        with TemporaryDirectory() as tmp:
            path=Path(tmp)
            mapping=path/'source-map.json'
            mapping.write_text('''{
"0x00000000":{"guestVA":"0x00400000","targets":["0x00000004"]},
"0x00000004":{"guestVA":"0x00400004","targets":[]}
}
''')
            manifest=dict(sceneRegions=['0x00400000'],blocks=2,
                          files={mapping.name:sha(mapping)})
            (path/'manifest.json').write_text(json.dumps(manifest))
            sample=dict(intervals=43,frames=[dict(samples=2)]*43,samples=86,
                        distinct=2,draws=80,entries=100,period=128,blocks=[],calls={},
                        targets=[[0x400000,0x400004,41,42],[0x400004,0x400000,2,1]])
            output=analyze(dict(wasm='test',sample=sample),path)
            self.assertEqual(output['distinct'],2)
            self.assertEqual(output['selection']['added'],['0x400004'])
            self.assertEqual(output['selection']['extraHeldOut'],42)
