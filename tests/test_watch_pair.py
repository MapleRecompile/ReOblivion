import argparse
from contextlib import redirect_stderr
from io import StringIO
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import cold_spike,play_compact as player


class WatchPair(unittest.TestCase):
    def test_pinned_launch_modes(self):
        cli=argparse.ArgumentParser()
        player.add_modes(cli,allow_scan=True)
        self.assertFalse(cli.parse_args([]).watch_pair)
        self.assertTrue(cli.parse_args(['--watch-pair']).watch_pair)
        for option in ('--zero-stos','--frontier'):
            with self.assertRaises(SystemExit),redirect_stderr(StringIO()):
                cli.parse_args(['--watch-pair',option])
        def choose(**options):
            return player.engine_hash(False,False,watch_pair=True,**options)
        for flags in ({},{'scan':True,'frontier':True},{'scan':True,'zero_stos':True},{'planes':True}):
            with self.assertRaises(ValueError):
                choose(**flags)
        self.assertEqual(choose(scan=True),'efd842b8df80b46d48d4c710383620fca9d4e2e85332bb7f848f69acfa4b8200')
        self.assertEqual(choose(scan=True,lean_engine=True,cold_spike=True),
                         '94a192e9c511c2139fdfeaf47571a40af97da519c71db7e13f61183268a04a80')

    def test_rewrite_metadata_and_cold_objects_are_both_required(self):
        driver=dict(source='driver.cpp',sha256=cold_spike.COLD_DRIVER)
        prefix=dict(source='prefix.cpp',sha256=cold_spike.COLD_PREFIX)
        info=dict(baseline=cold_spike.COLD,sites=606063,functions=240460,savedBytes=6099604)
        trial=dict(latePrefix=True,objects=[driver,prefix],watchPair=info)
        self.assertEqual(player.scan_objects(trial,watch_pair=True)['objects'],[driver])
        with self.assertRaises(ValueError):
            player.scan_objects(trial,cold_spike=True)
        for override in [dict(objects=[prefix]),dict(objects=[driver,dict(prefix,sha256=player.SCAN_PREFIX)]),
                         dict(watchPair=None),*(dict(watchPair=dict(info,**{k:0})) for k in info)]:
            with self.assertRaises(ValueError):
                player.scan_objects(dict(trial,**override),watch_pair=True)

    def test_verified_entries_and_transport(self):
        record=json.loads((REPORT/'watch-pair-checks-local.json').read_bytes())
        for k in ('hot','cold','spike','traps','bitmap'):
            self.assertEqual(record[k]['candidate'],player.LEAN_WATCH_PAIR)
        hot,cold=record['hot'],record['cold']
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(hot['layout']['guest']+hot['layout']['capacity'],1080994624)
        self.assertEqual(sum(row['checks'] for row in hot['results']),100360)
        self.assertTrue(all(not row['mismatches'] for row in hot['results']))
        self.assertEqual((cold['checks'],cold['mismatches']),(18681,[]))
        for arm in [hot,cold]:
            self.assertEqual(arm['finalGuestFirstDiffPerPage'],[])
        self.assertEqual(record['spike']['two']['totalCovered'],214)
        self.assertEqual(record['spike']['two']['missing'],[])
        self.assertEqual(record['traps']['checks'],128)
        self.assertEqual(record['bitmap']['checks'],1840)
        stream=record['stream']
        load=stream['load']
        self.assertEqual(stream['anchored']['sha'],player.LEAN_WATCH_PAIR)
        self.assertEqual(stream['anchored']['reusable'],0)
        self.assertEqual(load['cold']['requested'],16126483)
        self.assertEqual(load['cold']['engine']['raw'],113324190)
        self.assertEqual(load['warm']['requested'],stream['anchored']['metadata'])
        self.assertLessEqual(load['cold']['largest'],131072)
