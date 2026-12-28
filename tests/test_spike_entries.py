import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.spike_entries import inventory, sha


class SpikeEntries(unittest.TestCase):
    def test_source_inventory(self):
        old=0x401010
        safe=0x401020
        repeats=(0x401030,0x401040,0x401050,0x401060)
        with TemporaryDirectory() as tmp:
            src=Path(tmp)
            shard=src/'unit.cpp'
            rows=[]
            lines=[]
            bodies=['return;','recomp_return(c);','rep_movsb(c);','repe_cmpsb(c);',
                    '/* CMPSD.REPNE */','/* REPZ */']
            for pc,body in zip((old,safe,*repeats),bodies):
                row=dict(guestVA=hex(pc),unit=shard.name,entry=f'fn_{pc:08x}',line=len(lines)+1)
                rows.append(f'"0x{pc-0x400000:08X}": '+json.dumps(row))
                lines.extend(['__attribute__((noinline)) void '+row['entry']+'(X86* c) {',body,'}'])
            shard.write_text('\n'.join(lines)+'\n')
            (src/'source-map.json').write_text('{\n'+',\n'.join(rows)+'\n}\n')
            (src/'manifest.json').write_text(json.dumps(dict(files={shard.name:sha(shard)})))
            self.assertEqual(inventory(src,(old,0x402000),(safe,*repeats)),
                             dict(existing=[old],added=[safe],excluded=list(repeats)))
            with self.assertRaisesRegex(ValueError,'non-REP'):
                inventory(src,(old,),repeats)
            shard.write_text('changed')
            with self.assertRaisesRegex(ValueError,'stale'):
                inventory(src,(old,),(safe,))
