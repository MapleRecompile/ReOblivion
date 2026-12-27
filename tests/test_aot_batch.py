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
        report=dict(observations=[entry('A'),entry('Z','mapped')],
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
            self.assertEqual(rows[3]['sitesOrSlots'],'T[0] U[0]')
            self.assertEqual(rows[-1]['status'],'inside-block')
            with (Path(tmp)/'aot-unbound-imports.csv').open() as f:
                self.assertEqual(list(csv.DictReader(f)),
                                 [dict(symbol='used',iatRVA='0x4100',sites='0x401030')])
