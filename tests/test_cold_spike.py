import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.cold_spike import CALL,DECL,HEADER,ZONE,dispatch,extension,route_engine
from tools.perf.play_compact import SCAN


class ColdSpike(unittest.TestCase):
    def test_fall_through_only_after_a_miss(self):
        original='extern "C" {\n'+route_engine.KERNEL+'\n    return ((true && '+CALL+');\n}\n}'
        new=dispatch(original)
        self.assertEqual(new,DECL+original.replace(' || dispatch(',
            ' || cold_spike(&cpu,target,budget,previous) || dispatch('))
        for bad in (new,original.replace(CALL,'false'),original.replace(CALL,CALL+CALL)):
            with self.assertRaises(ValueError):
                dispatch(bad)

    def test_cold_only_and_prepayment_before_direct_jump(self):
        code=(HEADER+'00401000() {}\n'+HEADER+'00401005() {}\n'+ZONE+'''00401000() {
    L_00401000:
        if (left) { --left; goto L_00401005; }
    L_00401005:
        return true;
}
''')
        good=(0x401000,0x401005)
        out=extension(code,good)
        self.assertIn('static '+ZONE.replace('zone_','spike_zone_'),out)
        self.assertIn('g_watch_len|g_dirty_count|recomp_frame_watch',out)
        self.assertIn('--left; prev=0x401005u; goto L_00401005;',out)
        for bad in (code.replace('--left; ',''),code.replace('goto L_00401005','goto L_00401006'),
                    code.replace('L_00401005:',''),code+code):
            with self.assertRaises(ValueError):
                extension(bad,good)
        for wrong in [good[::-1],good[:1],good*2,()]:
            with self.assertRaises(ValueError):
                extension(code,wrong)

    def test_independent_builds_and_receipts(self):
        records=json.loads((REPORT/'cold-spike-checks-local.json').read_bytes())
        stream=records.pop('stream')
        for check in records.values():
            self.assertEqual(check['baseline'],SCAN)
            self.assertEqual(check['candidate'],stream['anchored']['sha'])
        self.assertEqual(stream['load']['upgrade']['previous'],SCAN)
        for load,field in ((stream['load']['cold'],'cold'),(stream['load']['warm'],'metadata'),
                           (stream['load']['upgrade']['changed'],'upgrade')):
            self.assertEqual(load['arrived'],stream['anchored'][field])
            self.assertEqual(load['arrived']+load['engine']['cached'],stream['anchored']['cold'])
        focused=records['focused']
        self.assertEqual(focused['added']['covered'],559)
        self.assertEqual(focused['existing']['covered'],182)
        self.assertEqual(focused['two']['totalCovered'],focused['two']['edges'])
        self.assertEqual(focused['two']['missing'],[])
        self.assertEqual(records['traps']['traps'],64)
        entries=records['entries']
        self.assertEqual(entries['layout'],entries['candidateLayout'])
        self.assertEqual(sum(r['checks'] for r in entries['results']),100360)
        self.assertFalse(any(r['mismatches'] for r in entries['results']))
        self.assertEqual(records['cross']['checks'],18681)
        self.assertFalse(records['cross']['mismatches'])
        for row in (entries,records['cross']):
            self.assertEqual(row['finalGuestFirstDiffPerPage'],[])
