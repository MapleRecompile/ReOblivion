import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.trace_restart import record_tables


class LiveTables(unittest.TestCase):
    def test_retain_failed_trace_without_player_data(self):
        with TemporaryDirectory() as folder:
            root=Path(folder)
            path=root/'live-tables.json'
            trace=dict(build=dict(wasmSha256='a',liveTables=dict(seenTargets=1,headTargets=0)),
                       stop=dict(reason='scene swap limit',path='private'))
            first=record_tables(trace,folder=root)
            self.assertEqual(json.loads(path.read_bytes()),first)
            trace.update(stop=dict(reason='unmapped',pc='0x401000',path='private',
                                   candidates=[dict(base='0xa01000',ptr='private')]),
                         stack=['0x402000','private'])
            result=record_tables(trace,first,root)
            self.assertEqual(json.loads(path.read_bytes()),result)
            self.assertNotIn('private',path.read_text())
            self.assertEqual(result['stack'],['0x402000'])
            self.assertEqual(result['stop']['candidates'],[dict(base='0xa01000')])
            trace['build']['wasmSha256']='b'
            with self.assertRaisesRegex(ValueError,'mixed'):
                record_tables(trace,first,root)

    def test_join_only_current_tables_and_prioritize_allocation_heads(self):
        from tools.analyze.aot_gaps import observed_tables
        audit=dict(imports=dict(wasmSha256='a'),vtables=[
            dict(table=t,stores=[1],missing=[{'target':2},{'target':3}]) for t in ['a','b','c']])
        def hit(table,head):
            return dict(table=table,hits=[dict(head=head)],targets=[2])
        current=dict(wasmSha256='a',newGame=dict(rows=[hit('a',0),hit('removed',1)]),
                     resume=dict(rows=[hit('a',0),hit('b',1)]))
        trace=dict(build=dict(wasmSha256='a',liveTables=dict(rows=[hit('b',0)])))
        old=dict(wasmSha256='old',resume=dict(rows=[hit('c',1)]))
        rows=observed_tables(audit,[current,trace,old])
        self.assertEqual([(r['table'],r['samples'],r['headSamples']) for r in rows],
                         [('b',2,1),('a',2,0)])
        self.assertNotIn('headSamples',audit['vtables'][0])
        self.assertEqual(rows[0]['missing'],[{'target':2}])
