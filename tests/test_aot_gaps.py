import json
import unittest
from types import SimpleNamespace

import capstone

from tools.analyze import pe
from tools.analyze.aot_gaps import audit, guarded_switch


class GapScan(unittest.TestCase):
    def test_flag_preservation_and_range(self):
        raw=bytearray(0x3000)
        raw[0x2000:0x2008]=bytes.fromhex('00114000 20114000')
        image=SimpleNamespace(data=raw)
        ops=[(0x1000,'cmp','eax, 1'),(0x1003,'mov','edi, 7'),(0x1008,'ja','0x401040'),
             (0x100a,'jmp','dword ptr [eax*4 + 0x402000]')]
        self.assertEqual(guarded_switch(image,ops)['targets'],[0x1100,0x1120])
        for op in [('mov','eax, 7'),('add','edi, 7'),('mov','al, 7')]:
            self.assertIsNone(guarded_switch(image,ops[:1]+[(0x1003,*op)]+ops[2:]))
        raw[0x2007]=255
        self.assertIsNone(guarded_switch(image,ops))

    def test_mapped_targets_interiors_and_unobserved_arguments(self):
        raw=bytearray(0x3000)
        raw[0x1000:0x1014]=bytes.fromhex('6800124000 6810124000 6820124000 e8ec000000')
        raw[0x1100:0x1106]=bytes.fromhex('8b442404 ffd0')
        image=SimpleNamespace(data=raw,md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x1014,'call',(0x1100,0x1014)),0x1100:(0x1106,'indirect-call',()),
              0x1200:(0x1218,'return',())}
        report=audit(image,rows,{},dict(unbound=[]),[dict(stack=['0x401106'])])
        self.assertEqual(report['totals']['directEdgeGaps'],1)
        group,=report['callbacks']
        self.assertTrue(group['nearTrace'])
        self.assertEqual(group['dispatch'],['0x00401104'])
        self.assertEqual([e['status'] for e in group['entries']],['inside-block','missing'])
        self.assertEqual(report['observations'],[])

    def test_held_out_collision_stop(self):
        def report(name):
            return json.loads((pe.REPORT/(name+'.json')).read_bytes())
        before=report('save-extra-data-local')
        scan=report('aot-gaps-collision')
        after=report('save-collision-local')
        self.assertEqual(scan['traces'],[before['wasmSha256']])
        self.assertNotIn(after['wasmSha256'],scan['traces'])
        self.assertEqual(after['wasmSha256'],scan['wasmSha256'])
        group,=scan['callbackGroups']
        self.assertEqual(group['callee'],'0x006F5680')
        self.assertEqual(group['dispatch'],['0x006F56C6'])
        self.assertEqual(after['stack'][0],before['stack'][0])
        self.assertIn(pe.hx(int(after['pc'],0)),[e['target'] for e in group['entries']])
        self.assertEqual(len(group['entries']),6)
        self.assertEqual(scan['totals']['directEdgeGaps'],0)

    @unittest.skipUnless(pe.EXE.exists() and (pe.ROOT/'generated/post/source-map.json').exists(),
                         'requires staged post-window map')
    def test_batch_targets_are_mapped_and_authenticated(self):
        from tools.analyze.aot_switches import verify, fingerprint
        from tools.analyze.renderer import original_instructions
        image,_,_=pe.load()
        mapping=json.loads((pe.ROOT/'generated/post/source-map.json').read_bytes())
        starts=sorted(int(k,16) for k in mapping)
        ins=original_instructions(image,starts,mapping)
        batch=[]
        for seed in json.loads((pe.CONFIG/'post-window.json').read_bytes()):
            if seed['kind']=='reviewed-switch-batch':
                group=[verify(image,int(a,16),int(b,16),ins) for a,b in seed['guardsAndSites']]
                self.assertEqual(fingerprint(image,group),seed['sha256'])
                batch.extend(group)
        targets={t for row,_ in batch for t in row['targets']}
        self.assertEqual(len(targets),956)
        from tools.analyze.aot_switches import fixed_index_edge
        fixed_index_edge(ins,mapping)
        for changed in (0x2ac8,0x2acd,0x2ab5,0x2aba):
            with self.assertRaises(ValueError):
                fixed_index_edge(lambda r: ('mov','eax, 12') if r==changed else ins(r),mapping)
        self.assertFalse(targets-set(starts))
        for addr in [batch[0][0]['guard'],batch[0][0]['table'],batch[-1][0]['site'],
                     next(row['byteMap'] for row,_ in batch if row['byteMap'])]:
            data=bytearray(image.data)
            data[addr]^=1
            self.assertNotEqual(fingerprint(SimpleNamespace(data=data),batch),fingerprint(image,batch))

    def test_preflight_does_not_promote_splits_or_bypassed_guards(self):
        from tools.analyze.aot_gaps import preflight
        from unittest.mock import patch
        image=SimpleNamespace(iat_names={})
        def item():
            return dict(guard='0x401000',site='0x401007',missing=['0x401030'],split=[])
        report=dict(totals={},switches=[item(),dict(item(),split=['0x401030'])])
        with patch('tools.analyze.evidence.throw_helper',return_value=(None,None)):
            preflight(image,{0x1050:(0x1055,'jump',(0x1007,))},report)
        self.assertEqual(report['totals']['switchPreflight'],{'guard-bypass':1,'split-required':1})
