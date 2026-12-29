import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import spike_entries
from tools.perf.spike_entries import COPY, inventory, select, sha


class SpikeEntries(unittest.TestCase):
    def test_stack_and_scan_keep_original_training_pin(self):
        pins=json.loads(Path(spike_entries.__file__).with_name('dispatch_builds.json').read_bytes())
        with TemporaryDirectory() as tmp:
            report=Path(tmp)/'input.json'
            report.write_text('{}')
            with patch.object(spike_entries,'plan',return_value=((),(COPY,),{})) as plan, \
                    patch.object(spike_entries,'inventory',return_value={'added':[COPY]}):
                self.assertEqual(select(report,8,True)['baseline'],pins['stack-single'])
                self.assertEqual(plan.call_args.args[2],pins['pair-store-single'])
                self.assertEqual(select(report,8)['baseline'],pins['pair-store-single'])
                scan=select(report,8,scan=True)
                self.assertEqual(scan['baseline'],'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d')
                self.assertEqual(plan.call_args.args[2],pins['pair-store-single'])
                self.assertEqual(scan['added'],[COPY])
                with self.assertRaisesRegex(ValueError,'choose one spike baseline'):
                    select(report,8,stack=True,scan=True)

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
            for pc,body in zip((old,safe,*repeats,COPY),[*bodies,'rep_movsd(c);']):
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
            with self.assertRaisesRegex(ValueError,'changed REP copy body'):
                inventory(src,(old,),(COPY,))
            shard.write_text('changed')
            with self.assertRaisesRegex(ValueError,'stale'):
                inventory(src,(old,),(safe,))

    def test_direct_edges_require_all_possible_destinations(self):
        a,b,c,d,e,f,g,h,i=range(0x401010,0x4010a0,16)
        def row(kind,*targets):
            return dict(exit=kind,targets=[hex(pc-0x400000) for pc in targets])
        rows={a:row('branch',b,c),b:row('jump',a),c:row('jump',b),
              d:row('branch',a,0x401180),e:row('indirect-call',a),
              f:row('switch',b,c),g:row('jump',0x402010),h:row('fallthrough',a),
              i:row('return'),0x402010:row('jump',g),COPY-2:row('jump',COPY)}
        self.assertEqual(spike_entries.direct_edges(rows,[a,d,e,f,g,h,i,COPY-2],[b,c,0x402010,COPY]),
                         [[a,b,c],[b,a],[h,a]])
