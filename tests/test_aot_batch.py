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


class PlayerCoverage(unittest.TestCase):
    def test_command_callbacks_are_direct_evidence(self):
        from tools.analyze.aot_batch import candidates
        report = dict(observations=[], direct=[], switches=[], callbacks=[], resourceCallbacks=[],
                      globalCallbacks=[], vtables=[], totals=dict(commands={
                          'console': {'missing': ['0x004F77A0']},
                          'parser': {'missing': ['0x004F3D90']}}))
        rows = candidates(report)
        self.assertEqual([(r['priority'],r['evidence']) for r in rows],
                         [('1-control-flow','command-parser'),('1-control-flow','command-console')])

    def test_verified_supplement_covers_command_entries_and_all_direct_successors(self):
        import json
        from tools.analyze.aot_gaps import player_blocks
        from tools.analyze.pe import ROOT
        base = ROOT/'generated/release/engine'
        extra = player_blocks(base,json.loads((base/'manifest.json').read_bytes()))
        self.assertTrue({0xf77a0,0xf3d90,0xf6590,0xf65b0,0x3dc610} <= extra.keys())
        self.assertNotIn(0xf77a1,extra)
        self.assertEqual(len(extra),16208)
        self.assertTrue({0x216160,0x216179,0x216349,0x216355} <= extra.keys())
        self.assertTrue({0x27ca00,0x27ca80,0x27caa0,0x27cc00} <= extra.keys())
        self.assertTrue({0x38ce90,0x457830,0x2d9e90,0x40a000} <= extra.keys())
        self.assertEqual(extra[0x38cf0b][1],'trap')
        self.assertEqual(sum(kind=='switch' for _,kind,_ in extra.values()),24)
        self.assertEqual(sum(kind=='indirect-jump' for _,kind,_ in extra.values()),15)
        queries=[(e,edges) for e,kind,edges in extra.values() if kind=='cpu-query']
        self.assertEqual(len(queries),53)
        self.assertTrue(all(edges==(e,) and e in extra for e,edges in queries))
        with (base/'source-map.json').open() as stream:
            mapped = {int(line[1:11],16) for line in stream if line.startswith('"')}
        self.assertTrue(mapped.isdisjoint(extra))
        mapped.update(extra)
        self.assertFalse({t for _,_,targets in extra.values() for t in targets} - mapped)

    def test_reviewed_virtual_cohorts_and_rejected_data(self):
        import json
        from collections import Counter
        from tools.analyze import pe
        from tools.analyze.aot_gaps import TABLE_ENDS, player_blocks
        from tools.analyze.evidence import word
        root=pe.ROOT/'generated/release/engine'
        extra=player_blocks(root,json.loads((root/'manifest.json').read_bytes()))
        with (pe.REPORT/'aot-virtual-closure.csv').open() as stream:
            rows=list(csv.DictReader(stream))
        self.assertEqual(Counter((r['round'],r['decision']) for r in rows),
                         {('1','mapped'):523,('1','text'):9,('1','numeric'):1,('2','mapped'):54})
        self.assertEqual(len({r['targetVA'] for r in rows}),len(rows))
        image=pe.load()[0] if pe.EXE.exists() else None
        for row in rows:
            target=int(row['targetVA'],16)
            mapped=row['decision']=='mapped'
            self.assertEqual(target-pe.BASE in extra,mapped,row)
            for ref in row['tableAndSlot'].split():
                table,slot=ref[:-1].split('[')
                addr=int(table,16)-pe.BASE+4*int(slot)
                if not mapped:
                    self.assertTrue(addr in TABLE_ENDS or addr==0x63888c,row)
                if image:
                    self.assertEqual(word(image.data,addr),target,row)
