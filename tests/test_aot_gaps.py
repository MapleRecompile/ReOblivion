import json
import unittest
from types import SimpleNamespace

import capstone

from tools.analyze import pe
from tools.analyze.aot_gaps import audit, guarded_switch


class GapScan(unittest.TestCase):
    def test_history_deduplicates_paths_and_checks_exact_entry_boundaries(self):
        from hashlib import sha256
        from pathlib import Path
        from tempfile import TemporaryDirectory
        from tools.analyze.aot_gaps import read_traces, history_check
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            def save(name,data):
                path=root/(name+'.json')
                path.write_text(json.dumps(data))
                return path
            trace=dict(reason='unmapped',pc='0x401000',wasmSha256='a'*64)
            first=save('a',trace)
            save('b',dict(build=dict(wasmSha256='b'*64),stop=dict(reason='unmapped',pc=0x401000)))
            save('c',trace|dict(pc='0x401001'))
            save('wrong',trace|dict(executable='different'))
            save('wrong-profile',trace|dict(profile='different'))
            save('summary',dict(observations=[trace]))
            save('host',trace|dict(reason='host'))
            save('no-build',trace|dict(wasmSha256=None))
            traces,sources=read_traces([first],root,'exe')
            self.assertEqual(len(traces),3)
            self.assertEqual(sources,{'0x00401000':['a.json','b.json'],'0x00401001':['c.json']})
            path=save('source-map',{'0x00001000':dict(endRva='0x00001008')})
            manifest=dict(blocks=1,files={path.name:sha256(path.read_bytes()).hexdigest()})
            self.assertEqual(history_check(root,manifest,sources),{'0x00401001':['c.json']})
            path.write_text('{}')
            with self.assertRaisesRegex(ValueError,'stale'):
                history_check(root,manifest,sources)

    def test_local_stop_directories_and_explicit_samples(self):
        from pathlib import Path
        from tempfile import TemporaryDirectory
        from tools.analyze.aot_gaps import read_traces
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            old=root/'old'
            old.mkdir()
            stop=dict(stop=dict(reason='unmapped',pc='0x401010'),build=dict(wasmSha256='a'*64))
            first=root/'stop.json'
            first.write_text(json.dumps(stop))
            (old/first.name).write_text(json.dumps(stop))
            wrong=old/'wrong.json'
            wrong.write_text(json.dumps(stop|dict(build=stop['build']|dict(profile='other'))))
            (old/'digestless.json').write_text(json.dumps(stop['stop']))
            sample=old/'sample.json'
            sample.write_text(json.dumps(dict(liveTables={},wasmSha256='b'*64)))
            traces,sources=read_traces([old,first,old,sample],root,'exe')
            self.assertEqual(sources,{'0x00401010':['stop.json','trace1/stop.json']})
            self.assertEqual(len(traces),3)
            self.assertEqual(sum('liveTables' in t for t in traces),1)
            with self.assertRaisesRegex(ValueError,'wrong trace profile'):
                read_traces([wrong],None,'exe')

    @unittest.skipUnless(pe.EXE.exists(),'requires staged 1.0.228 executable')
    def test_indexed_key_registration_finds_an_unobserved_curvature_stop(self):
        from tools.analyze.aot_batch import candidates
        image,_,_=pe.load()
        rows={0x2ea82c:(0x2ea875,'call',(0x2ea7c0,)),0x2ea7c0:(0x2ea818,'return',())}
        def scan(mapping,data):
            im=SimpleNamespace(data=data,md=image.md)
            report=audit(im,mapping,{},dict(unbound=[]))
            report['virtualPreflight']=[]
            return {r['targetVA']:r for r in candidates(report)}
        pc='0x006E9F00'
        found=scan(rows,image.data)
        self.assertEqual(found[pc]['sitesOrSlots'],'0x006EA7EF@0x00B4A578')
        self.assertEqual(found[pc]['priority'],'2-structural')
        self.assertNotIn(pc,scan(rows|{0x2e9f00:(0x2e9f79,'return',())},image.data))
        for addr in [0x2ea82d,0x2ea82f,0x2ea86b,0x2ea7d0,0x2ea7f1]:
            data=bytearray(image.data)
            data[addr]^=1
            with self.subTest(offset=hex(addr)):
                self.assertNotIn(pc,scan(rows,data))

    def test_delayed_callbacks_with_resource_path_and_register_setup(self):
        from tools.analyze.aot_gaps import resource_callbacks
        data=bytearray(0x5ec000)
        data[0x5eb020:0x5eb029]=b'file.DDS\0'
        args=[(1,'push','0x401010'),(6,'push','0x9eb020'),(11,'push','edx')]
        call=(18,'call','0x402000')
        def scan(mid):
            return list(resource_callbacks(data,args+[mid,call]))
        self.assertEqual(scan((12,'add','ecx, 0xf8')),[((0x402000,3,'dds'),(1,0x1010,0x5eb020))])
        for change in [(12,'add','esp, 4'),(12,'pop','eax'),(12,'call','eax'),(12,'mov','esp, ebp')]:
            self.assertFalse(scan(change))
        data[0x5eb028]=ord('x')
        self.assertFalse(scan((12,'add','ecx, 0xf8')))

    @unittest.skipUnless(pe.EXE.exists(),'requires staged 1.0.228 executable')
    def test_ambush_byte_store_recovers_both_missing_arms_without_trace(self):
        image,_,_=pe.load()
        rows={0x26f10:(0x26f25,'branch',(0x26ff9,0x26f25)),
              0x26f25:(0x26f33,'indirect-jump',()),
              0x26ff9:(0x26ffd,'branch',(0x27010,0x26ffd))}
        group,=audit(image,rows,{},dict(unbound=[]))['switches']
        self.assertEqual((group['site'],group['count']),('0x00426F2C',55))
        self.assertEqual(group['missing'],['0x00426F33','0x00426F5E'])

    def test_flag_preservation_and_range(self):
        raw=bytearray(0x3000)
        raw[0x2000:0x2008]=bytes.fromhex('00114000 20114000')
        image=SimpleNamespace(data=raw)
        ops=[(0x1000,'cmp','eax, 1'),(0x1003,'mov','edi, 7'),(0x1008,'ja','0x401040'),
             (0x100a,'jmp','dword ptr [eax*4 + 0x402000]')]
        self.assertEqual(guarded_switch(image,ops)['targets'],[0x1100,0x1120])
        for op in [('mov','eax, 7'),('add','edi, 7'),('mov','al, 7'),('mov','ax, 7'),('inc','byte ptr [esp + 0x24]'),
                   ('fld','dword ptr [eax]'),('fld','dword ptr [0x402000]'),
                   ('fcomip','st(1)'),('fstp','dword ptr [eax]'),('fnstsw','ax')]:
            self.assertIsNone(guarded_switch(image,ops[:1]+[(0x1003,*op)]+ops[2:]))
        for ops2 in [
            [('fld','dword ptr [0x9fb1fc]')],[('fstp','st(0)')],[('push','ebx'),('mov','bl, 1')],[('mov','cl, 1')],[('mov','dx, 7')],
            [('mov','byte ptr [esp + 0x24], 1')],[('mov','word ptr [ebx + 4], ax')],
            [('push','esi'),('push','edi')],[('pop','edi')],[('push','eax'),('mov','edi, eax')],
            [('mov','dword ptr [esp + 4], edi')]*4
        ]:
            padded=[(0x1003+i,m,arg) for i,(m,arg) in enumerate(ops2)]
            self.assertEqual(guarded_switch(image,ops[:1]+padded+ops[2:])['targets'],[0x1100,0x1120])
        for op in [('pop','eax'),('mov','edi, eax'),('mov','ah, 1'),('popfd',''),('add','ebx, 1')]:
            pad=[(0x1003,'push','esi'),(0x1004,*op)]
            if op[1]=='edi, eax':
                pad.append((0x1006,'mov','eax, edi'))
            self.assertIsNone(guarded_switch(image,ops[:1]+pad+ops[2:]))
        saved=ops[:3]+[(0x100a,'push','ebx'),(0x100b,'push','ebp'),(0x100c,*ops[-1][1:])]
        self.assertEqual(guarded_switch(image,saved)['targets'],[0x1100,0x1120])
        for op in [('pop','eax'),('push','esp'),('mov','al, 1'),('inc','eax')]:
            self.assertIsNone(guarded_switch(image,saved[:4]+[(0x100b,*op)]+saved[5:]))
        raw[0x2100:0x2102]=bytes([1,0])
        mapped=ops[:3]+[(0x100a,'movzx','eax, byte ptr [eax + 0x402100]'),
                        (0x1011,'push','ebx'),(0x1012,*ops[-1][1:])]
        self.assertEqual(guarded_switch(image,mapped)['targets'],[0x1100,0x1120])
        for op in [('pop','eax'),('inc','eax'),('mov','al, 1')]:
            self.assertIsNone(guarded_switch(image,mapped[:-2]+[(0x1011,*op),mapped[-1]]))
        raw[0x2007]=255
        self.assertIsNone(guarded_switch(image,ops))

    def test_global_callback_crosses_conditional_branches_only_with_intact_register(self):
        raw=bytearray(0x3000)
        raw[0x1000:0x100b]=bytes.fromhex('c705 00205000 00124000 c3')
        raw[0x1100:0x1109]=bytes.fromhex('a1 00205000 85c0 7406')
        raw[0x1109:0x110d]=bytes.fromhex('84d2 7402')
        raw[0x110d:0x110f]=bytes.fromhex('ffd0')
        image=SimpleNamespace(data=raw,md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x100b,'return',()),0x1100:(0x1109,'branch',(0x110f,0x1109)),
              0x1109:(0x110d,'branch',(0x110f,0x110d)),0x110d:(0x110f,'indirect-call',(0x110f,)),
              0x110f:(0x1110,'return',())}
        def groups():
            return audit(image,rows,{},dict(unbound=[]))['globalCallbacks']
        group,=groups()
        self.assertEqual(group['slot'],'0x00502000')
        self.assertEqual(group['entries'][0]['target'],'0x00401200')
        self.assertEqual(group['calls'],[dict(load='0x00401100',site='0x0040110D')])
        for op in ('b001','b401','31c0','ffd3'):
            raw[0x1109:0x110b]=bytes.fromhex(op)
            self.assertEqual(groups(),[])

    def test_global_slot_survives_contact_dispatch_diamond_and_loop_reload(self):
        # Reproduce the pre-fix graph without the handler in the map.
        image,_,_=pe.load()
        rows={0x12c5f0:(0x12c5fb,'return',())}
        for start,end,kind,edges in [
            (0x2770,0x278d,'branch',(0x27f7,0x278d)),(0x278d,0x2799,'branch',(0x27f7,0x2799)),
            (0x2799,0x279d,'jump',(0x27a3,)),(0x279d,0x27a3,'fallthrough',(0x27a3,)),
            (0x27a3,0x27b7,'branch',(0x27bc,0x27b7)),(0x27b7,0x27bc,'branch',(0x27e9,0x27bc)),
            (0x27bc,0x27c9,'branch',(0x27d5,0x27c9)),(0x27c9,0x27d5,'jump',(0x27e4,)),
            (0x27d5,0x27da,'branch',(0x27e9,0x27da)),(0x27da,0x27e4,'fallthrough',(0x27e4,)),
            (0x27e4,0x27e6,'indirect-call',(0x27e6,))]:
            rows[0x3a0000+start]=(0x3a0000+end,kind,tuple(0x3a0000+e for e in edges))
        def scan(im):
            return audit(im,rows,{},dict(unbound=[]))['globalCallbacks']
        group,=scan(image)
        self.assertEqual(group['slot'],'0x00B4889C')
        self.assertEqual(group['entries'][0]['target'],'0x0052C570')
        self.assertEqual(group['calls'],[dict(load='0x007A279D',site='0x007A27E4')])
        data=bytearray(image.data)
        data[0x3a279f]^=4  # the two loads disagree
        self.assertEqual(scan(SimpleNamespace(data=data,md=image.md)),[])
        data[0x3a279f]^=4
        data[0x3a27ac:0x3a27af]=bytes.fromhex('31c990')  # ECX clobbered on both paths
        self.assertEqual(scan(SimpleNamespace(data=data,md=image.md)),[])
        rows[0x12c570]=(0x12c583,'call',(0x12b280,0x12c583))
        self.assertEqual(scan(image),[])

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

    def test_global_callback_setter_pairs_arguments_with_called_slots(self):
        raw=bytearray(0x3000)
        raw[0x1000:0x100f]=bytes.fromhex('6800124000 6810124000 e8f1000000')
        raw[0x1100:0x1114]=bytes.fromhex('8b442404 8b4c2408 a300205000 890d04205000 c3')
        raw[0x1120:0x112a]=bytes.fromhex('a104205000 85c0 5e 7402')
        raw[0x112a:0x112c]=bytes.fromhex('ffd0')
        raw[0x1130:0x1136]=bytes.fromhex('ff1500205000')
        image=SimpleNamespace(data=raw,md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x100f,'call',(0x1100,0x100f)),0x1100:(0x1114,'return',()),
              0x1120:(0x112a,'branch',(0x112c,0x112a)),0x112a:(0x112c,'indirect-call',()),
              0x1130:(0x1136,'indirect-call',())}
        def pairs():
            return [(g['slot'],e['argument'],e['target']) for g in
                    audit(image,rows,{},dict(unbound=[]))['globalCallbacks'] for e in g['entries']]
        self.assertEqual(pairs(),[('0x00502000',1,'0x00401210'),('0x00502004',2,'0x00401200')])
        raw[0x1127]=0x58 # pop eax destroys the loaded value
        self.assertEqual(pairs(),[('0x00502000',1,'0x00401210')])
        raw[0x1107]=6 # unaligned argument
        self.assertFalse(pairs())
        raw[0x1107]=8
        raw[0x1005]=0xb8 # mov eax, imm32 instead of push
        self.assertFalse(pairs())

    def test_indirect_edges_are_distinct_from_return_and_table_hints(self):
        from tools.analyze.aot_batch import candidates
        raw=bytearray(0x600000)
        raw[0x1000:0x1008]=bytes.fromhex('c701 00b09e00 ffd0')
        raw[0x1100:0x1102]=bytes.fromhex('ff20')
        raw[0x5eb000:0x5eb008]=bytes.fromhex('00114000 00124000')
        image=SimpleNamespace(data=raw,md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x1008,'indirect-call',()),0x1100:(0x1102,'indirect-jump',())}
        host=dict(unbound=[],wasmSha256='a',supplementSha256='b')
        edge=dict(block='0x401000',site='0x401006',target='0x401100',hits='0x10000')
        jump=dict(block=0x401100,site=0x401100,target=0x401210,hits=1)
        build=dict(wasmSha256='a',indirectEdges=dict(edges=[edge,jump,jump,edge|dict(site=0x401005)]))
        event=dict(reason='unmapped',pc=0x401200,returnPC=0x401008,
                   candidates=[dict(base=0x9eb000,offset=4),dict(base=0x9eb004,offset=0),
                               dict(base=0x9eb000,offset=0)])
        traces=[dict(build=build,stop=event),build|dict(wasmSha256='c'),
                build|dict(supplementSha256='c'),build|dict(synthetic=True),
                dict(wasmSha256='a',stop=event|dict(returnPC=0x401102))]
        report=audit(image,rows,{},host,traces)
        cov=report['indirectCoverage']
        self.assertEqual([(e['op'],e['hits'],e['status']) for e in cov['edges']],
                         [('call',65536,'mapped'),('jmp',2,'missing')])
        self.assertEqual([h['source'] for h in cov['hints']],['0x00401006','0x009EB000[1]'])
        self.assertEqual(report['totals']['syntheticCoverage']['hits'],65538)
        self.assertEqual(report['totals']['indirectCoverage']['missingTargets'],1)
        self.assertEqual(len(report['vtables']),1)
        self.assertEqual(report['vtables'][0]['slots'],2)
        self.assertIn(('0x00401210','0-observed','observed-indirect'),
                      [(r['targetVA'],r['priority'],r['evidence']) for r in candidates(report)])

    def test_table_end_checks_location_and_content(self):
        from tools.analyze.aot_gaps import TABLE_ENDS, table_runs
        raw=bytearray(0x650000)
        img=SimpleNamespace(data=raw)
        for slot,tag in TABLE_ENDS.items():
            raw[slot-4:slot]=(0x401010).to_bytes(4,'little')
            raw[slot:slot+len(tag)]=tag
            self.assertEqual(list(table_runs(img,{slot-4})),[(slot-4,[0x1010])])
            raw[slot:slot+4]=(0x401020).to_bytes(4,'little')
            self.assertEqual(next(table_runs(img,{slot-4}))[1][:2],[0x1010,0x1020])

    def test_character_proxy_names_are_not_slots(self):
        from tools.analyze.aot_gaps import table_runs
        raw=bytearray(0x641d00)
        raw[0x641cc8:0x641cd8]=bytes.fromhex('00f47600 40497500 304b7500 e0377500')
        label=b'Vel\0Pos\0bhkCharacterProxy\0'
        raw[0x641cd8:0x641cd8+len(label)]=label
        img=SimpleNamespace(data=raw)
        def slots():
            return list(table_runs(img,{0x641cc8}))[0][1]
        self.assertEqual(slots(),[0x36f400,0x354940,0x354b30,0x3537e0])
        raw[0x641ce0]=0
        self.assertEqual(len(slots()),6)

    def test_dispatch_through_stack_slot(self):
        raw=bytearray(0x3000)
        raw[0x1000:0x100b]=bytes.fromhex('6800124000 56 e8f5000000')
        image=SimpleNamespace(data=raw,md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x100b,'call',(0x1100,0x100b)),0x1100:(0x1106,'indirect-call',())}
        for sib,expected in [(0x24,['0x00401102']),(0x84,[]),(0x21,[])]:
            raw[0x1100:0x1106]=bytes([0x50,0x55,0xff,0x54,sib,0x24])
            report=audit(image,rows,{},dict(unbound=[]),[dict(stack=['0x401106'])])
            self.assertEqual(report['callbacks'][0]['dispatch'],expected)
            self.assertEqual(report['totals']['missingCallbackCandidates'],len(expected))

        for offset,expected in [(20,['0x00401103']),(4,[]),(9,[]),(0xfc,[])]:
            raw[0x1100:0x1106]=bytes([0x55,0x8b,0xec,0xff,0x55,offset])
            report=audit(image,rows,{},dict(unbound=[]))
            self.assertEqual(report['callbacks'][0]['dispatch'],expected)

    def test_closure_discovers_nested_table_and_blocks_late_bypass(self):
        from tools.analyze.aot_gaps import switch_closure
        from unittest.mock import patch
        raw=bytearray(0x3000)
        raw[0x1000:0x100d]=bytes.fromhex('83f801 7707 ff248500204000 c3')
        raw[0x1100:0x110d]=bytes.fromhex('83f801 7707 ff248508204000 c3')
        raw[0x1200]=0xc3
        raw[0x2000:0x2010]=bytes.fromhex('00114000 0c104000 00124000 0c114000')
        image=SimpleNamespace(data=raw,iat_names={},md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x1005,'branch',(0x100c,0x1005)),0x1005:(0x100c,'indirect-jump',()),
              0x100c:(0x100d,'return',())}
        report=audit(image,rows,{},dict(unbound=[]))
        report['switches'][0]['preflight']='review-batch'
        with patch('tools.analyze.cfg.throw_helper',return_value=(None,None)):
            result=switch_closure(image,rows,report)
            self.assertEqual([r['addedBlocks'] for r in result['rounds']],[3,1])
            self.assertEqual(result['addedBlocks'],4)
            self.assertNotIn('blocked',result)
            # The next group cannot jump directly into the first selector.
            raw[0x1200:0x1205]=bytes.fromhex('e9 00feffff')
            blocked=switch_closure(image,rows,report)
            self.assertEqual(blocked['addedBlocks'],3)
            self.assertEqual(blocked['blocked']['reason'],'cross-group guard bypass')
        self.assertEqual(len(rows),3)

    def test_virtual_preflight_deduplicates_and_checks_instruction_boundaries(self):
        from tools.analyze.aot_gaps import virtual_preflight
        from unittest.mock import patch
        raw=bytearray(0x3000)
        raw[0x1000:0x1006]=bytes.fromhex('b801000000 c3')
        raw[0x1100]=0xc3
        raw[0x1110]=0xcc
        raw[0x1120:0x1125]=bytes.fromhex('e9 dcfeffff') # Branch into immediate
        raw[0x1130]=0xc3
        raw[0x1140]=0xc3
        image=SimpleNamespace(data=raw,iat_names={},md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x1006,'return',())}
        def table(addr,targets,rtti):
            return dict(table=addr,msvcRTTI=rtti,stores=['0x401200'],
                        missing=[dict(slot=i,target=hex(t+0x400000)) for i,t in enumerate(targets)])
        report=dict(totals={},vtables=[table('0x402000',[0x1001,0x1005,0x1100,0x1110,0x1120,0x1130],False),
                                      table('0x402100',[0x1100],True)])
        report['keyCallbacks']=[dict(entries=[
            dict(target=hex(0x400000+t),slot=hex(slot),status='mapped' if t==0x1000 else 'missing')
            for slot,t in enumerate([0x1000,0x1001,0x1100,0x1120,0x1140,0x1140])])]
        with patch('tools.analyze.evidence.throw_helper',return_value=(None,None)):
            virtual_preflight(image,rows,report)
        trials=report['virtualPreflight']
        self.assertEqual([t['result'] for t in trials],['inside-instruction','split-required','review-rtti',
                                                      'review-code','conflict','review-table'])
        self.assertEqual(trials[2]['references'],3)
        self.assertEqual(trials[4]['conflicts'],['0x00401001'])
        keys=report['keyPreflight']
        self.assertEqual([t['result'] for t in keys],['inside-instruction','review-rtti','conflict','review-key'])
        self.assertIs(keys[1],trials[2])
        self.assertEqual(keys[-1]['keySlots'],['0x4','0x5'])

    def test_lookahead_includes_switch_witness_and_rejects_combined_overlap(self):
        from tools.analyze.aot_gaps import virtual_lookahead
        from unittest.mock import patch
        raw=bytearray(0x3000)
        raw[0x1000]=0xc3
        raw[0x1100:0x110d]=bytes.fromhex('83f801 7707 ff248500204000 c3')
        raw[0x1200]=0xc3
        raw[0x2000:0x2008]=bytes.fromhex('00124000 0c114000')
        image=SimpleNamespace(data=raw,iat_names={},md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32))
        rows={0x1000:(0x1001,'return',())}
        report=audit(image,rows,{},dict(unbound=[]))
        report['virtualPreflight']=[dict(target='0x00401100',result='review-table'),
                                    dict(target='0x00401200',result='review-code')]
        with patch('tools.analyze.evidence.throw_helper',return_value=(None,None)):
            result=virtual_lookahead(image,rows,report)
            self.assertEqual((result['inputs'],result['addedBlocks']),(1,3))
            entry,=result['candidates']
            self.assertEqual((entry['targetVA'],entry['viaVA'],entry['viaSite'],entry['preflight']),
                             ('0x00401200','0x00401100','0x00401105','review-batch'))
            self.assertEqual(list(rows),[0x1000])
            self.assertEqual(report['switches'],[])
            report['keyPreflight']=[dict(target='0x00401100',result='review-key'),
                                    dict(target='0x00401200',result='conflict')]
            original=report.pop('virtualPreflight')
            report['virtualPreflight']=[]
            self.assertEqual(virtual_lookahead(image,rows,report),result)
            report['virtualPreflight']=original
            del report['keyPreflight']
            # The second seed is now inside an immediate of the first.
            raw[0x1100:0x1114]=bytes([0x90]*14)+bytes.fromhex('b8 00c30000 c3')
            report['virtualPreflight'][1]=dict(target='0x00401110',result='review-table')
            result=virtual_lookahead(image,rows,report)
            self.assertIn('blocked',result)
            self.assertEqual(result['candidates'],[])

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
        # The compact player can pin the previous post build while the
        # updated post-window graph is staged alongside it.
        from hashlib import sha256
        folder=pe.ROOT/'generated/post'
        expected=sha256((pe.CONFIG/'post-window.json').read_bytes()).hexdigest()
        if json.loads((folder/'manifest.json').read_bytes())['postWindowSha256']!=expected:
            folder=pe.ROOT/'generated/menu'
            self.assertEqual(json.loads((folder/'manifest.json').read_bytes())['postWindowSha256'],expected)
        mapping=json.loads((folder/'source-map.json').read_bytes())
        starts=sorted(int(k,16) for k in mapping)
        ins=original_instructions(image,starts,mapping)
        batch=[]
        for seed in json.loads((pe.CONFIG/'post-window.json').read_bytes()):
            if seed['kind']=='reviewed-switch-batch':
                group=[verify(image,int(a,16),int(b,16),ins) for a,b in seed['guardsAndSites']]
                self.assertEqual(fingerprint(image,group),seed['sha256'])
                batch.extend(group)
        from tools.analyze.aot_virtuals import restored_table_slots
        restored=next(s for s in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                      if s['kind']=='restored-table-slots')
        methods,digest=restored_table_slots(image,restored['tables'],ins)
        self.assertEqual(digest,restored['sha256'])
        self.assertFalse(set(methods)-set(starts))
        targets={t for row,_ in batch for t in row['targets']}
        self.assertEqual(len(targets),1330)
        self.assertIn(0x26f5e,targets)
        self.assertIn(0x1d0d6f,targets)
        self.assertIn(0x1d0260,starts)
        self.assertIn(0x18e560,starts)
        self.assertEqual(sum(row['count'] for row,_ in batch),3766)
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

    @unittest.skipUnless(pe.EXE.exists() and (pe.ROOT/'generated/post/source-map.json').exists(),
                         'requires staged post-window map')
    def test_virtual_batches_are_mapped_and_authenticated(self):
        from tools.analyze.aot_virtuals import verified_slots, extend_virtuals
        from tools.analyze.renderer import original_instructions
        image,_,_=pe.load()
        mapping=json.loads((pe.ROOT/'generated/post/source-map.json').read_bytes())
        starts=sorted(int(k,16) for k in mapping)
        ins=original_instructions(image,starts,mapping)
        methods=set()
        for seed in json.loads((pe.CONFIG/'post-window.json').read_bytes()):
            if seed['kind']!='reviewed-virtual-batch':
                continue
            rows=seed['tables']
            targets,digest=verified_slots(image,rows,ins)
            methods.update(targets)
            self.assertEqual(digest,seed['sha256'])
            table,store,slots=rows[0]
            with self.assertRaises(ValueError):
                verified_slots(image,[[table,store,[512]]],ins)
            with self.assertRaises(ValueError):
                verified_slots(image,rows,lambda p:('mov','dword ptr [eax], 0x123456'))
            for at in (int(table,16)+4*slots[0],next(iter(targets))):
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    extend_virtuals(SimpleNamespace(data=data,md=image.md),None,seed,ins)
        from tools.analyze.aot_virtuals import havok_deleting, havok_releases_batch
        batch=next(b for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                   if b['kind']=='havok-deleting-batch')
        releases=havok_releases_batch(image,batch,ins)
        self.assertEqual(len(releases),38)
        self.assertFalse(set(releases)-set(starts))
        with self.assertRaises(ValueError):
            havok_releases_batch(image,batch,lambda p:('nop',''))
        with self.assertRaises(ValueError):
            havok_releases_batch(image,{**batch,'sha256':'0'*64},ins)
        for table,kind in [(0x64b138,'child'),(0x64850c,'cleanup'),(0x640288,'leaf')]:
            info=havok_deleting(image,table)
            self.assertEqual(info['kind'],kind)
            entry=int.from_bytes(image.data[table:table+4],'little')-pe.BASE
            for at in (table,entry,entry+info['length']-2,entry+info['length']-7):
                data=bytearray(image.data)
                data[at]^=1
                with self.subTest(at=at):
                    self.assertIsNone(havok_deleting(SimpleNamespace(data=data,md=image.md),table))
        from tools.analyze.aot_virtuals import scene_slots
        scene,mesh=(b for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                    if b['kind']=='reviewed-scene-slots')
        entries,digest=scene_slots(image,mesh['tables'],ins)
        self.assertEqual((len(entries),digest),(10,mesh['sha256']))
        self.assertFalse(set(entries)-set(starts))
        self.assertEqual(entries[0x362830],0x3627d6)
        self.assertEqual(ins(0x45d86e),('call','dword ptr [edx + 0x5c]'))
        with self.assertRaises(ValueError):
            scene_slots(image,mesh['tables'],lambda r:('nop','') if r==0x3627d6 else ins(r))
        tables=scene['tables']
        entries,digest=scene_slots(image,tables,ins)
        self.assertEqual(len(entries),47)
        self.assertEqual(digest,scene['sha256'])
        self.assertFalse(set(entries)-set(starts))
        for at in (*entries.values(),0x34c6f8):
            with self.subTest(site=at),self.assertRaises(ValueError):
                scene_slots(image,tables,lambda r:('nop','') if r==at else ins(r))
        for t,p,n,indices in tables:
            with self.subTest(table=t),self.assertRaises(ValueError):
                scene_slots(image,[[t,p,n,[n]]],ins)
            with self.assertRaises(ValueError):
                scene_slots(image,[[t,p,n-1,[0]]],ins)
        for at in (0x643d00+4*39,0x640288+4*11,0x77b1d0-pe.BASE):
            data=bytearray(image.data)
            data[at]^=16
            self.assertNotEqual(scene_slots(SimpleNamespace(data=data),tables,ins)[1],digest)
        from tools.analyze.aot_virtuals import shader_property_slots
        prop=next(b for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                  if b['kind']=='shader-property-slots')
        entries,digest=shader_property_slots(image,prop['tables'],ins)
        self.assertEqual(len(entries),29)
        self.assertEqual(digest,prop['sha256'])
        self.assertFalse(set(entries)-set(starts))
        for at in (0x45d1f2,0x50b7b8,0x5dd595):
            with self.subTest(site=at),self.assertRaises(ValueError):
                shader_property_slots(image,prop['tables'],lambda r:('nop','') if r==at else ins(r))
        from tools.analyze.aot_virtuals import map_releases
        maps=next(b['tables'] for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                  if b['kind']=='map-releases')
        releases=map_releases(image,maps,ins)
        self.assertEqual(len(releases),29)
        self.assertFalse(set(releases)-set(starts))
        for at in (0x460f12,0x460f1a,0x3034cd):
            with self.subTest(site=at),self.assertRaises(ValueError):
                map_releases(image,maps,lambda r:('nop','') if r==at else ins(r))
        for at in (0x63b114,0x63b12c,0x303b35,0x303b3a,0x303b42,0x303b51,0x303b5f):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                map_releases(SimpleNamespace(md=image.md,data=data),maps,ins)
        from tools.analyze.aot_virtuals import ni_type_slots
        types=next(b['tables'] for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                   if b['kind']=='ni-type-slots')
        methods_by_type=ni_type_slots(image,types,ins)
        self.assertEqual(len(methods_by_type),126)
        self.assertTrue({0x380260,0x32c3a0,0x3a66c0,0x3e2330}<=set(methods_by_type))
        inherited=[r for r in types if isinstance(r[-1],list)]
        self.assertEqual(len(inherited),5)
        for row in inherited:
            entry,thunk,base,site,parent=(int(v,16) for v in row[-1])
            table=int(row[1],16)
            for at in (table,entry+4,entry+12,entry+29,thunk,thunk+4):
                data=bytearray(image.data)
                data[at]^=1
                with self.subTest(offset=at),self.assertRaises(ValueError):
                    ni_type_slots(SimpleNamespace(md=image.md,data=data),[row],ins)
            for at in [base,site]+([0x32de80,0x32de84] if row[0]=='bhkCharControllerShape' else []):
                with self.subTest(site=at),self.assertRaises(ValueError):
                    ni_type_slots(image,[row],lambda r:('nop','') if r==at else ins(r))
        self.assertFalse(set(methods_by_type)-set(starts))
        light=next(row for row in types if row[0]=='NiLight')
        for at in (0x2cc2c0,0x2cc2c7,0x33830a,0x5cbe05):
            with self.subTest(site=at),self.assertRaises(ValueError):
                ni_type_slots(image,[light],lambda r:('nop','') if r==at else ins(r))
        for at in (0x63ee98,0x63ee9c,0x3383a1,0x3383cf,0x3384a4):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                ni_type_slots(SimpleNamespace(md=image.md,data=data),[light],ins)
        from tools.analyze.aot_virtuals import scene_releases
        cleanup=next(b['tables'] for b in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                     if b['kind']=='scene-releases')
        entries=scene_releases(image,cleanup,ins)
        self.assertEqual(len(entries),64)
        self.assertEqual(entries[0x462ee0],0x4615ea)
        self.assertEqual(entries[0x301c70],0x301755)
        self.assertFalse(set(entries)-set(starts))
        for at in (0x4615db,0x4615ea,0x31d0dc,0x31aaac,0x5ca7b5,0x301755,0x301764,0x30176d):
            with self.subTest(site=at),self.assertRaises(ValueError):
                scene_releases(image,cleanup,lambda r:('nop','') if r==at else ins(r))
        for at in (0x658b58,0x658b5c,0x4615f3,0x462ee3,0x462fb0,0x462fd7,0x462ff0,
                   0x63af8c,0x301c7a,0x301c88,0x301c9f,0x301cb4,0x63b2e0,0x304df2,0x3050d4,0x3050e6,0x3050ed,0x3050f2,0x3050fa):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                scene_releases(SimpleNamespace(md=image.md,data=data),cleanup,ins)
        self.assertEqual(len(methods),36)
        self.assertFalse(methods-set(starts))

        from tools.analyze.aot_virtuals import reversed_collectors, key_array_releases
        from tools.analyze.aot_virtuals import array_destructors
        elements=array_destructors(image,ins)
        self.assertEqual(len(elements),9)
        self.assertFalse(set(elements)-set(starts))
        for at in (0x560ac9,0x377ac2,*elements.values()):
            with self.subTest(site=at),self.assertRaises(ValueError):
                array_destructors(image,lambda r:('nop','') if r==at else ins(r))
        cleanups=key_array_releases(image,ins)
        self.assertEqual(len(cleanups),8)
        self.assertFalse(set(cleanups)-set(starts))
        for at in (0x381edd,0x381ef4,0x381f0b,*cleanups.values()):
            with self.subTest(site=at),self.assertRaises(ValueError):
                key_array_releases(image,lambda r:('nop','') if r==at else ins(r))
        for target in cleanups:
            data=bytearray(image.data)
            data[target+22]^=1
            with self.subTest(stride=target),self.assertRaises(ValueError):
                key_array_releases(SimpleNamespace(data=data),ins)

        from tools.analyze.aot_virtuals import member_releases, vector_members, record_iterator
        self.assertEqual(record_iterator(image,ins),{0x426f40:0x427c58})
        self.assertIn(0x426f40,starts)
        for at in (0x427c58,0x427c5f,0x427841,0x4279b7,0x4279fc,0x4279ff):
            with self.subTest(site=at),self.assertRaises(ValueError):
                record_iterator(image,lambda r:('nop','') if r==at else ins(r))
        for at in (0x426f68,0x426f71,0x426f95,0x426fa4):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                record_iterator(SimpleNamespace(data=data),ins)

        seed=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_bytes())
                  if r['kind']=='vector-members')
        callbacks=vector_members(image,seed,ins)
        self.assertEqual(len(callbacks),9)
        self.assertEqual(callbacks[0x368db0],0x369d56)
        self.assertFalse(set(callbacks)-set(starts))
        for at in (0x562f7f,0x369d64,*callbacks.values()):
            with self.subTest(site=at),self.assertRaises(ValueError):
                vector_members(image,seed,lambda r:('nop','') if r==at else ins(r))
        for at in (0x369d60,*callbacks):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                vector_members(SimpleNamespace(data=data),seed,ins)

        members=member_releases(image,ins)
        self.assertEqual(members,{0x360eb0:0x35fd2b,0x411bc0:0x4118c1})
        self.assertFalse(set(members)-set(starts))
        for at in (0x35f615,*members.values()):
            with self.subTest(site=at),self.assertRaises(ValueError):
                member_releases(image,lambda r:('nop','') if r==at else ins(r))
        for at in (0x640e2c,0x64fed8,0x360eb5,0x360ebe,0x411bd8,0x411be6):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                member_releases(SimpleNamespace(md=image.md,data=data),ins)

        targets=reversed_collectors(image,ins)
        self.assertEqual(set(targets),{0x428a60,0x428ad0,0x428b40})
        self.assertFalse(set(targets)-set(starts))
        for at in (0x432425,0x3e8e61,*targets.values()):
            with self.subTest(site=at),self.assertRaises(ValueError):
                reversed_collectors(image,lambda r:('nop','') if r==at else ins(r))
        for at in (0x64d5c4,0x64d5cc,0x64d5d4,0x64d650,0x428ab7,0x428b2b,0x428b52):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(offset=at),self.assertRaises(ValueError):
                reversed_collectors(SimpleNamespace(data=data),ins)

    @unittest.skipUnless(pe.EXE.exists(),'requires staged PE')
    def test_single_slot_release_needs_thunk_and_matching_cleanup(self):
        from tools.analyze.aot_virtuals import deleting_destructor
        image,_,_=pe.load()
        self.assertEqual(deleting_destructor(image,0x65a3b8),0x47b7d0)
        self.assertEqual(deleting_destructor(image,0x658de8),0x46b3b0)
        for p in (0x658de8,0x46b3b4,0x46b3c1,0x46a590,0x46a5b4):
            data=bytearray(image.data)
            data[p]^=1
            with self.subTest(at=p):
                self.assertIsNone(deleting_destructor(SimpleNamespace(md=image.md,data=data),0x658de8))
        for p in (0x65a3b8,0x47b7d4,0x47b7dc,0x47b7e1,0x47b7ec,0x47b2da):
            data=bytearray(image.data)
            data[p]^=1
            self.assertIsNone(deleting_destructor(SimpleNamespace(md=image.md,data=data),0x65a3b8))

    @unittest.skipUnless(pe.EXE.exists(),'requires staged PE')
    def test_shader_neighbor_resets_split_contiguous_slots_without_mapped_stores(self):
        from tools.analyze.aot_gaps import table_runs
        image,_,_=pe.load()
        def spans(im):
            return [(t,len(slots),slots[0]) for t,slots in table_runs(im,{0x638f78})]
        self.assertEqual(spans(image),[(0x638f78,24,0x2e5db0),(0x638fd8,24,0x2e5e10),
                                       (0x639038,30,0x2e5f20)])
        # A valid deleting wrapper for a different table does not qualify.
        for at in (0x2e8159,0x2e5e18,0x2e5e21):
            data=bytearray(image.data)
            data[at]^=1
            self.assertEqual(spans(SimpleNamespace(md=image.md,data=data)),
                             [(0x638f78,48,0x2e5db0),(0x639038,30,0x2e5f20)])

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
