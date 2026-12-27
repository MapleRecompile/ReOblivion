import csv
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.aot_batch import write_batch


class Batch(unittest.TestCase):
    def test_deduplication_and_priorities(self):
        def entry(target,status='missing'):
            return dict(target=target,site='0x401000',slot=0,status=status)
        report=dict(observations=[entry('A')|dict(reports=['a.json','trace1/a.json']),entry('Z','mapped')],
                    direct=[dict(block='0x401002',**entry('A'))],
                    switches=[dict(site='0x401010',missing=['B','C'],split=['C'])],
                    vtables=[dict(table='T',traceCandidate=True,missing=[entry('A'),entry('D')]),
                             dict(table='U',traceCandidate=False,missing=[entry('D'),entry('E')])],
                    virtualPreflight=[dict(target='E',result='review-destructor')],
                    globalCallbacks=[],resourceCallbacks=[dict(entries=[entry('Z','mapped')])],
                    callbacks=[dict(dispatch=[],entries=[entry('F')])],
                    imports=dict(unbound=[dict(symbol='unused',sites=[]),
                                          dict(symbol='used',sites=['0x401030'],iatRva='0x4100')]))
        with TemporaryDirectory() as tmp, patch('builtins.print'):
            write_batch(report,Path(tmp))
            with (Path(tmp)/'aot-unmapped.csv').open() as f:
                rows=list(csv.DictReader(f))
            self.assertEqual([r['targetVA'] for r in rows],['A','B','E','D','C'])
            self.assertEqual(rows[0]['priority'],'0-observed')
            self.assertEqual(rows[0]['reports'],'a.json trace1/a.json')
            self.assertEqual(rows[1]['reports'],'')
            self.assertEqual(rows[3]['sitesOrSlots'],'T[0] U[0]')
            self.assertEqual(rows[-1]['status'],'inside-block')
            trial=Path(tmp)/'aot-lookahead.csv'
            report['virtualLookahead']=dict(candidates=[dict(targetVA='H',viaVA='D',viaSite='S')])
            write_batch(report,Path(tmp))
            with trial.open() as f:
                row,=list(csv.DictReader(f))
                self.assertEqual((row['targetVA'],row['viaVA'],row['viaSite']),('H','D','S'))
            report['virtualLookahead']=dict(candidates=[],blocked=['D'])
            write_batch(report,Path(tmp))
            with trial.open() as f:
                self.assertEqual(list(csv.DictReader(f)),[])
            with (Path(tmp)/'aot-unbound-imports.csv').open() as f:
                self.assertEqual(list(csv.DictReader(f)),
                                 [dict(symbol='used',iatRVA='0x4100',sites='0x401030')])

    def test_live_table_sort_and_stale_digest(self):
        from tools.analyze.aot_gaps import observed_tables
        from tools.analyze.aot_batch import candidates
        from tools.trace_passage import write_tables
        import json
        table=dict(table='T',traceCandidate=False,stores=['S'],
                   missing=[dict(target=t,status='missing',slot=i) for i,t in enumerate('ABBC')])
        report=dict(vtables=[table],imports=dict(wasmSha256='a'),observations=[],direct=[],
                    switches=[],virtualPreflight=[],callbacks=[],resourceCallbacks=[],globalCallbacks=[])
        def trace(digest,target,head):
            return dict(wasmSha256=digest,privateData=1,liveTables=dict(rows=[
                dict(table='T',hits=[dict(head=head)],targets=[target])]))
        with TemporaryDirectory() as tmp:
            path=write_tables(trace('a','B',1),True,Path(tmp))
            actual=json.loads(path.read_text())
            self.assertNotIn('privateData',actual)
            report['observedTables']=observed_tables(report,[actual,trace('old','A',1)])
            rows=candidates(report)
            self.assertEqual([r['targetVA'] for r in rows],['B','A','C'])
            self.assertEqual([r['headSamples'] for r in rows],[1,0,0])
            self.assertEqual(rows[0]['priority'],'3-trace-table')
            report['observedTables']=observed_tables(report,[trace('a','C',0)])
            row=candidates(report)[0]
            self.assertEqual((row['targetVA'],row['tableSamples'],row['priority']),('C',1,'4-table'))
            fresh=trace('a','C',0)
            fresh['liveTables']['stages']=[dict(stage=s) for s in ('menu','passage-19','passage-23','stop')]
            hit=fresh['liveTables']['rows'][0]['hits'][0]
            for stage,new in [('menu',False),('passage-19',False),('passage-23',True),('stop',True)]:
                hit['stage']=stage
                report['observedTables']=observed_tables(report,[fresh])
                row=candidates(report)[0]
                self.assertEqual(row['afterCheckpoint'],stage if new else '')
                self.assertEqual(row['priority'],'3-trace-table' if new else '4-table')
