import json
import os
import unittest
from types import SimpleNamespace

import capstone

from tools.analyze import pe
from tools.export.refine import verify_seed, extend, menu_factory, menu_methods, menu_slots, menu_input, race_character, race_editor
from tools.analyze.renderer import (original_instructions, ni_table, render_states, renderer_maps,
                                    texture_formats, source_formats, shader_factory, shader_tables,
                                    program_factory, pixel_formats, pixel_loops, source_texture_data,
                                    READERS, image_readers, dds_header, vertex_declaration)
from tools.analyze.cfg import INTERIOR


class Evidence(unittest.TestCase):
    def test_requires_matching_store_and_call_boundaries(self):
        image = SimpleNamespace(md=capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32),
                                data=bytes.fromhex('c7050001500020004000 ff1500015000'))
        row = dict(kind='stored-callback', rva='20', sourceRva='0', callRva='a', slotVA='500100')
        mapping = {pe.hx(0): dict(endRva='10')}
        self.assertEqual(verify_seed(image, row, [0], mapping), (32, 0))
        for bad in (dict(rva='21'), dict(callRva='b'), dict(slotVA='500101'),
                    dict(sourceRva='-1'), dict(sourceRva='11'), dict(kind='guess')):
            with self.assertRaises(ValueError):
                verify_seed(image, row | bad, [0], mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE') and
                         (pe.ROOT/'analysis'/pe.PROFILE/'cfg.json').exists(), 'requires staged CFG')
    def test_tls_thunk_and_return(self):
        image, _, _ = pe.load()
        mapping = {pe.hx(0x568257): dict(endRva='56827F'),
                   pe.hx(0x56827F): dict(endRva='56828A')}
        seed = json.loads((pe.CONFIG/'observed.json').read_text())[0]
        blocks = extend(image, mapping, [seed])
        self.assertEqual([(r, k) for r, _, k, _ in blocks],
                         [(0x568012, 'iat-call'), (0x568018, 'return')])
        mapping[pe.hx(0x568011)] = dict(endRva='568018')
        with self.assertRaisesRegex(ValueError, 'overlapping-instruction'):
            extend(image, mapping, [seed])

    def test_repartition_moves_only_whole_functions(self):
        from pathlib import Path
        from tempfile import TemporaryDirectory
        from unittest.mock import patch
        from tools.export import probe
        from tools.export.refine import partition
        bodies = {r: f'__attribute__((noinline)) void fn_{pe.BASE+r:08x}(X86*) {{}}\n'
                  for r in (0x1030, 0x10000, 0x1000, 0x1040)}
        mapping = {pe.hx(r): {} for r in bodies}
        with TemporaryDirectory() as tmp, patch.object(probe, 'MAX_BLOCKS', 2):
            dest = Path(tmp)
            (dest/'src').mkdir()
            units = list(partition(dest, bodies, mapping))
            self.assertEqual([key for _, key in units], [0x401000, 0x401040, 0x410000])
            for r, body in bodies.items():
                item = mapping[pe.hx(r)]
                lines = (dest/item['unit']).read_text().splitlines(keepends=True)
                self.assertEqual(lines[item['line']-1], body)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_initialized_callback_includes_null_check_and_stack_cleanup(self):
        image, _, _ = pe.load()
        seed = json.loads((pe.CONFIG/'observed.json').read_text())[1]
        start = 0x5603a7
        mapping = {pe.hx(start): dict(endRva='5603b7')}
        self.assertEqual(verify_seed(image, seed, [start], mapping), (0x5610a4, start))
        for bad in (dict(rva='5610a5'), dict(callRva='5603b5'), dict(slotVA='ad341c')):
            with self.assertRaises(ValueError):
                verify_seed(image, seed | bad, [start], mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_singleton_getter_tail_dispatch(self):
        image, _, _ = pe.load()
        seed = json.loads((pe.CONFIG/'post-window.json').read_text())[0]
        starts = [0x332022, 0x332027, 0x3b4ec0]
        mapping = {pe.hx(r): dict(endRva=end) for r,end in
                   zip(starts,['332027','33202d','3b4ec6'])}
        self.assertEqual(verify_seed(image,seed,starts,mapping),(0x3b4ed0,0x332022))
        for k in ('rva','sourceRva','getterRva','pointerVA','objectVA','tableVA'):
            with self.assertRaises(ValueError):
                verify_seed(image,seed | {k:hex(int(seed[k],16)+1)},starts,mapping)

    def test_new_cpu_queries_preserve_successors_and_reject_missing_resume(self):
        from tools.export.refine import split_new_queries
        image=SimpleNamespace(data=bytes.fromhex('90 0f31 0fa2 c3'))
        run=[(0,1),(1,2),(3,2),(5,1)]
        pieces=list(split_new_queries(image,[(0,run,'return',[])]))
        self.assertEqual([b[0] for b in pieces],[0,3,5])
        self.assertEqual([b[3] for b in pieces],[[3],[5],[]])
        self.assertEqual([ins for _,part,_,_ in pieces for ins in part],run)
        with self.assertRaisesRegex(ValueError,'missing successor'):
            list(split_new_queries(image,[(0,run[:-1],'return',[])]))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_timezone_finally_requires_table_and_valid_dispatch(self):
        image, _, _ = pe.load()
        seed = next(row for row in json.loads((pe.CONFIG/'post-window.json').read_text())
                    if row['kind']=='seh-finally' and row['rva']=='0x00572BEC')
        spans = [(0x560971,0x560976),(0x560986,0x56098a),(0x5729d8,0x5729e2),(0x572be0,0x572be5)]
        starts = [a for a,b in spans]
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,seed,starts,mapping),(0x572bec,0x5729d8))
        for key in ('rva','sourceRva','tableVA','unwindRva'):
            with self.assertRaises(ValueError):
                verify_seed(image,seed | {key:hex(int(seed[key],16)+4)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_window_callback_checks_registration_and_stack_field(self):
        image, _, _ = pe.load()
        row = next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='window-procedure')
        spans = [(0xe34f,0xe369),(0xe383,0xe39c)]
        starts = [a for a,b in spans]
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x5b00,0xe34f))
        for key in ('rva','callRva','sourceRva'):
            with self.assertRaises(ValueError):
                verify_seed(image,row | {key:hex(int(row[key],16)+1)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_factory_registration_requires_null_guard_and_zero_filled_slot(self):
        image, _, _ = pe.load()
        row = next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='guarded-factory')
        spans = [(0xe294,0xe29e),(0x30d396,0x30d39f),(0x30d39f,0x30d3a1)]
        starts = [a for a,b in spans]
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x31220,0xe294))
        for key in ('rva','loadRva','sourceRva','slotVA','fallbackRva'):
            with self.assertRaises(ValueError):
                verify_seed(image,row | {key:hex(int(row[key],16)+4)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_deleting_destructor_requires_both_stores_and_last_release(self):
        image, _, _ = pe.load()
        row = next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='deleting-destructor')
        spans = [(0x338cd3,0x338cd9),(0x338d0d,0x338d13),(0x33913f,0x339143),
                 (0x339143,0x339147),(0x339147,0x33914f)]
        starts = [a for a,b in spans]
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x339170,0x338cd3))
        for key in ('rva','sourceRva','resetRva','tableVA','callRva'):
            with self.assertRaises(ValueError):
                verify_seed(image,row | {key:hex(int(row[key],16)+4)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_owned_destructor_requires_guarded_field_and_table_reset(self):
        image, _, _ = pe.load()
        row = next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='owned-destructor')
        spans = [(0x2f8254,0x2f825a),(0x30f394,0x30f39e),(0x30f39e,0x30f3a4)]
        starts = [a for a,b in spans]
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x2f8470,0x2f8254))
        for key in ('rva','sourceRva','field','tableVA','callRva'):
            with self.assertRaises(ValueError):
                verify_seed(image,row | {key:hex(int(row[key],16)+4)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_renderer_queries_check_slot_call_and_loaded_width(self):
        image, _, _ = pe.load()
        rows = [r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                if r['kind']=='renderer-accessor']
        spans = [(0x2ce906,0x2ce911),(0x2f31a7,0x2f31ad),(0x2d2d11,0x2d2d21),(0x2d2d21,0x2d2d30)]
        starts = sorted(a for a,b in spans)
        mapping = {pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual([verify_seed(image,row,starts,mapping)[0] for row in rows],[0x2c7090,0x2c70a0])
        for row in rows:
            for key in ('rva','sourceRva','field','tableVA','slot','callRva'):
                with self.assertRaises(ValueError):
                    verify_seed(image,row | {key:hex(int(row[key],16)+4)},starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_ni_tables_require_crt_descriptor_destructor_and_both_fences(self):
        image, _, _ = pe.load()
        rows = [r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                if r['kind']=='ni-table']
        for row in rows:
            source,init=[int(row[key],16) for key in ('sourceRva','crtRva')]
            starts=sorted([source,init])
            width=7 if row.get('receiver')=='ebp' else 6
            mapping={pe.hx(source):dict(endRva=pe.hx(source+width)),
                     pe.hx(init):dict(endRva=pe.hx(init+20))}
            if row['class']=='bhkWorld':
                starts=sorted(starts+[0x2f4a5a])
                mapping[pe.hx(0x2f4a5a)]=dict(endRva='2F4A62')
            if row['class']=='NiCamera':
                starts=sorted(starts+[0x2fd3a7])
                mapping[pe.hx(0x2fd3a7)]=dict(endRva='2FD3B5')
            if row.get('typeSlot')==4:
                starts=sorted(starts+[0x90762,0x90770])
                mapping.update({pe.hx(0x90762):dict(endRva='90765'),pe.hx(0x90770):dict(endRva='90775')})
            targets=ni_table(image,row,starts,mapping)
            self.assertEqual(len(targets),row['entries'])
            for bad in ({'class':'unrelated'},{'entries':len(targets)-1},{'entries':len(targets)+1},
                        {'crtRva':hex(init+5)},{'sourceRva':hex(source+1)}):
                with self.assertRaises(ValueError):
                    ni_table(image,row | bad,starts,mapping)
            extra=[0x2f4a61,0x36c34b,0x36c355,0x639f54] if row['class']=='bhkWorld' else []
            for at in [targets[0]+16,targets[row.get('typeSlot',1)]+1,int(row['tableVA'],16)-pe.BASE-4,*extra]:
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    ni_table(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_renderer_map_pairing_rejects_shifted_adjacent_tables(self):
        image, _, _ = pe.load()
        row = next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='renderer-maps')
        starts=[int(m['sourceRva'],16) for m in row['members']]
        mapping={pe.hx(a):dict(endRva=pe.hx(a+10)) for a in starts}
        targets=list(renderer_maps(image,row,starts,mapping))
        self.assertEqual(len(targets),35)
        self.assertEqual(targets[10],(0x2e1510,0x2ce9c4))
        for bad in ({'tableVA':'0xA36B7C'},{'members':row['members'][1:]},
                    {'members':row['members'][::-1]}):
            with self.assertRaises(ValueError):
                list(renderer_maps(image,row | bad,starts,mapping))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_texture_formats_checks_entry_loop_guard_alias_and_payload(self):
        image, _, _ = pe.load()
        targets=set()
        g=SimpleNamespace(sizes=bytearray(0x300000),known={0x2c8371},
                          add=lambda r,k,s:targets.add(r))
        for at in (0x2c8364,0x2c88da,0x2c88ec+22*4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                texture_formats(SimpleNamespace(data=data,md=image.md),g)
        self.assertEqual(targets,set())
        texture_formats(image,g)
        self.assertEqual(len(targets),21)
        self.assertEqual(min(targets),0x2c8378)
        with self.assertRaises(ValueError):
            texture_formats(image,g)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_source_format_guard_must_dominate_and_preserve_the_index(self):
        image, _, _ = pe.load()
        mapping={pe.hx(0x338cd3):dict(endRva='338cd9'),pe.hx(0x339110):dict(endRva='339116')}
        ins=original_instructions(image,[0x338cd3,0x339110],mapping)
        targets=set()
        g=SimpleNamespace(sizes=bytearray(0x300000),switch_sites={0x2d8abc},direct={0x2d8ab8},
                          add=lambda r,k,s:targets.add(r))
        with self.assertRaises(ValueError):
            source_formats(image,g,ins)
        g.direct.clear()
        for at in (0x2d8ab9,0x2d9080,0x338ef9):
            data=bytearray(image.data)
            data[at]^=0x80
            with self.assertRaises(ValueError):
                source_formats(SimpleNamespace(data=data,md=image.md),g,ins)
        self.assertFalse(targets)
        source_formats(image,g,ins)
        self.assertEqual(len(targets),10)
        self.assertIn(0x338ef0,targets)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_render_state_table_stops_before_the_next_destructor(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='render-states')
        spans=[(0x2e088e,0x2e08a8),(0x2e08bc,0x2e08c2),(0x2e533d,0x2e5343),(0x2e5a73,0x2e5a79)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        methods=render_states(image,row,starts,mapping)
        self.assertEqual(len(methods),67)
        self.assertEqual(methods[-1],0x2e0770)
        self.assertNotIn(0x2e0ac0,methods)
        for at in (0x2e08be,0x2e0aca,0x6386d4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                render_states(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shader_factory_spans_new_constructor_and_original_caller(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-factory')
        sizes={0x2e1d4b:6,0x2e1f69:5,0x2e1f72:5,0x2e1f85:5}
        spans=[(0x2ddc7d,0x2ddc8e),(0x2e0ea0,0x2e0ea6)]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        for a,b in spans:
            sizes.update({r:INTERIOR for r in range(a,b)})
        ins=original_instructions(image,[a for a,b in spans],mapping)
        g=SimpleNamespace(sizes=sizes)
        methods=shader_factory(image,g,row,ins)
        self.assertEqual(len(methods),30)
        self.assertEqual(methods[27],0x2e0d20)
        for r in [0x2e1d4b,0x2e1f85,0x2ddc8b]:
            with self.assertRaises(ValueError):
                shader_factory(image,SimpleNamespace(sizes=sizes | {r:0}),row,ins)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shader_class_pair_requires_crt_parent_and_distinct_destructors(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-tables')
        spans=[(0x2d1bdc,0x2d1be2),(0x2d1c83,0x2d1c99),(0x5c7fd0,0x5c7fe4),(0x5c81b0,0x5c81c4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        methods=shader_tables(image,row,starts,mapping)
        self.assertEqual(len(methods),67)
        self.assertEqual((methods[0],methods[34]),(0x2d15f0,0x2d1c60))
        for at in (0x5c7fd1,0x2d15f9,0x2df8d1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                shader_tables(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_single_destructor_rejects_adjacent_vptr_or_wrong_release(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='single-destructor')
        spans=[(0x2fd4bc,0x2fd4ce),(0x37242c,0x372432),(0x3727cf,0x3727d5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x372800,0x3727cf))
        for at in (0x2fd4be,0x2fd4c9,0x3724d4,0x372be1,0x642050):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_io_task_checks_member_boundary_and_call(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='io-task')
        spans=[(0x3246e,0x32474),(0x32474,0x32479),(0x480e50,0x480e56),(0x480e9a,0x480ea1)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x480d10,0x480e50))
        for at in (0x32471,0x32478,0x480e9d,0x65a810,0x480c9f,0x480d12,0x480d15):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_readers_require_registration_suffix_and_matched_file_call(self):
        image, _, _ = pe.load()
        sizes=bytearray(0x3c0000)
        spans=[(0x33d39d,0x33d3a5),(0x33c298,0x33c2b3),(0x33c2d8,0x33c2e1),(0x3baaeb,0x3baaed),(0x3bab38,0x3bab4a)]
        for site,_,store,*_ in READERS:
            spans.extend([(site,site+5),(store,store+7)])
        for start,end in spans:
            for addr,n,_,_ in image.md.disasm_lite(image.data[start:end],pe.BASE+start):
                sizes[addr-pe.BASE]=n
        g=SimpleNamespace(sizes=sizes)
        verify=lambda im:image_readers(im,g,None)
        self.assertEqual([r for r,_ in verify(image)],
                         [0x3b71b0,0x3b7120,0x3b8350,0x3b81e0,0x3bafa0,0x3b9070,
                          0x3bafa0,0x3b99d0,0x3baad0,0x3bafa0,0x3baee0])
        for at in (0x33c2ae,0x33c2b2,0x33c2e0,0x33d52c,0x3b718e,0x64b2dc,
                   0x3b99db,0x6361dc,0x64b330,0x3b9070,0x33d3a4,0x64b2c4,0x3b8354,0x3bafb1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertEqual(dds_header(image,g,None),0x3b9b10)
        for at in (0x3bab47,0x64b334,0x3b9b66):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                dds_header(SimpleNamespace(data=data,md=image.md),g,None)
        sizes[0x3b9ad6]=0
        with self.assertRaisesRegex(ValueError,'missing graph instruction'):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_source_texture_data_requires_verified_call_and_diagnostic(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='source-texture-data')
        sizes=bytearray(0x2d0000)
        for start,end in [(0x2c556f,0x2c5575),(0x2c5c3c,0x2c5c42),(0x2c5aca,0x2c5ad6)]:
            for addr,n,_,_ in image.md.disasm_lite(image.data[start:end],pe.BASE+start):
                sizes[addr-pe.BASE]=n
        g=SimpleNamespace(sizes=sizes)
        verify=lambda im:source_texture_data(im,g,row,None)
        self.assertEqual(verify(image)[9],0x2c52f0)
        for at in (0x2c5571,0x2c55b8,0x2c5ad0,0x2c5ad5,0x636184,0x636190):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        sizes[0x2c5ad3]=0
        with self.assertRaisesRegex(ValueError,'missing graph instruction'):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_inflate_dispatch_checks_tables_flags_and_shared_return(self):
        from tools.export.refine import inflate_states
        image, _, _ = pe.load()
        def verify(im):
            targets=[]
            graph=SimpleNamespace(known={0x30ab14,0x30bc68},sizes=bytearray(0x30c000),
                                  leaders=bytearray(0x30c000),switch_sites={0x30b0e9},direct=set(),
                                  add=lambda t,k,s:targets.append(t),walk=lambda:None)
            graph.sizes[0x30bc68:0x30bc75]=bytes([INTERIOR])*13
            inflate_states(im,graph)
            self.assertFalse(any(graph.sizes[0x30bc68:0x30bc75]))
            return targets
        targets=verify(image)
        self.assertEqual(len(set(targets)),34)
        self.assertIn(0x30ab1b,targets)
        for at in (0x30aaed,0x30aaee,0x30b0df,0x30bd96,0x30bc6e,0x30bdc0,0x30be37):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_texture_search_requires_both_stores_and_bounded_output(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='texture-search')
        spans=[(0x2f8250,0x2f8267),(0x2f8270,0x2f8277),(0x33f08a,0x33f0a2)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x2f8340,0x2f8254))
        for at in (0x2f8256,0x2f8272,0x63a470,0x33f094,0x33f0a1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_inflate_callback_offsets_and_caller_cleanup(self):
        image, _, _ = pe.load()
        rows=[r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
              if r['kind']=='inflate-callback']
        spans=[(0x2c873,0x2c8a0),(0x4affa,0x4b02d),(0x30a8ce,0x30a8df),
               (0x30a92f,0x30a935),(0x30be80,0x30be86)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(len(rows),2)
        for row in rows:
            _,site=verify_seed(image,row,starts,mapping)
            second,cleanup=(0x4b010,0x30a8de) if site==0x2c885 else (0x4b018,0x30be85)
            for at in (site+2,second,cleanup):
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_file_handler_pair_uses_distinct_slots_and_cleanup(self):
        image, _, _ = pe.load()
        rows=[r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
              if r['kind']=='file-handler']
        spans=[(0x31d96,0x31daa),(0x3061a1,0x3061ab),(0x30bfb0,0x30bfb6),(0x30bff0,0x30c008),
               (0x30c010,0x30c016),(0x30c050,0x30c068),(0x4508ce,0x4508d8)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(len(rows),2)
        for row in rows:
            pc,site=verify_seed(image,row,starts,mapping)
            setter,caller=(0x30bff0,0x3061aa) if site==0x31d96 else (0x30c050,0x4508d7)
            for at in (site+1,setter+8,setter+19,setter-0x40+2,caller):
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_first_thread_requires_thunk_and_existing_worker(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='thread-entry')
        spans=[(0x2e259,0x2e285),(0x2e2d0,0x2e2ed),(0x2e310,0x2e330),
               (0x2e330,0x2e33f),(0x75dc9,0x75de2),(0x75de2,0x75de9)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x75d30,0x75dd3))
        for at in (0x75dd2,0x75dd4,0x75dde,0x75d3b,0x75d3d,0x5f2100,0x2e270,0x2e33b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_converter_stops_before_adjacent_table(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='derived-converter')
        starts=[0x33d351,0x33d493,0x33d7dc,0x33d81a]
        mapping={pe.hx(a):dict(endRva=pe.hx(a+(7 if a==0x33d351 else 6))) for a in starts}
        def verify(im):
            graph=SimpleNamespace(sizes={0x2d8b77+i:n for i,n in [(0,2),(2,1),(3,1),(4,2),(6,3)]})
            return pixel_formats(im,graph,row,original_instructions(im,starts,mapping))
        methods=verify(image)
        self.assertEqual(len(methods),18)
        self.assertEqual(methods[3],0x339460)
        self.assertNotIn(0x33da40,methods)
        for at in (0x2d8b7f,0x33d495,0x63effc,0x33d850,0x63f038):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pixel_callback_slot_survives_argument_setup(self):
        image, _, _ = pe.load()
        sizes=bytearray(0x33d068)
        for first,last in [(0x33c976,0x33cfff),(0x33d010,0x33d068)]:
            for addr,size,_,_ in image.md.disasm_lite(image.data[first:last],pe.BASE+first):
                sizes[addr-pe.BASE]=size
        graph=SimpleNamespace(sizes=sizes)
        targets=pixel_loops(image,graph)
        self.assertEqual(len(targets),30)
        self.assertEqual(len(set(t for t,_ in targets)),28)
        for at in (0x33cdc4,0x33cdc9,0x111b1,0x33d027+1,0x33d061,0x33d067):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                pixel_loops(SimpleNamespace(data=data,md=image.md),graph)
        sizes[0x33cdc0]=0
        with self.assertRaisesRegex(ValueError,'unexpected pixel callbacks'):
            pixel_loops(image,graph)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_program_release_is_slot_zero_not_the_preceding_table(self):
        from tools.analyze.renderer import shader_objects
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-objects')
        sizes=bytearray(0x490000)
        for a,b in [(0x2e5bb8,0x2e5bc3),(0x2e5d88,0x2e5da1),(0x48dd0e,0x48dd28)]:
            for va,n,_,_ in image.md.disasm_lite(image.data[a:b],pe.BASE+a):
                sizes[va-pe.BASE]=n
        verify=lambda im:shader_objects(im,SimpleNamespace(sizes=sizes),row,None)
        result=verify(image)
        self.assertEqual(len(result),42)
        self.assertEqual(result[18],(0x2e5db0,0x2e5d9b))
        for at in (0x2e5bbf,0x2e5d9d,0x48dd1b,0x48dd23,0x48dd27,0x2e7fb6,0x638fd8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        sizes[0x48dd26]=0
        with self.assertRaisesRegex(ValueError,'missing graph instruction'):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_default_effects_require_inherited_getter_bounds_and_dispatch(self):
        from tools.analyze.renderer import default_effects
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='default-shader-effects')
        spans=[(0x490dba,0x490dce),(0x5c7fd0,0x5c7fe4)]
        for member in row['members']:
            p=int(member['sourceRva'],16)
            spans.append((p,p+6))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        verify=lambda im,seed:default_effects(im,seed,starts,mapping)
        self.assertEqual(len(verify(image,row)),sum(m['entries'] for m in row['members']))
        blur=next(m for m in row['members'] if int(m['tableVA'],16)==0xa5b360)
        for delta in ({'entries':47},{'after':'0'},{'before':'0'}):
            with self.assertRaises(ValueError):
                verify(image,dict(members=[blur | delta]))
        for at in (0x490dc0,0x490dca,0x4909b4,0x65b364,0x65b410,0x65b41c,0x48f954):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md),dict(members=[blur]))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_io_task_release_checks_owner_receiver_and_clear(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='io-task-release')
        spans=[(0x4522db,0x4522e0),(0x4522e0,0x4522e6),(0x4522eb,0x4522f1),
               (0x4523d6,0x4523e0),(0x4523e0,0x4523e6),(0x4523e6,0x4523f0),(0x480e50,0x480e56)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x480dc0,0x4522eb))
        for at in (0x4522dc,0x4522ed,0x4523d8,0x4523e3,0x4523e5,0x4523ec,0x65a80c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_rendered_texture_dimensions_require_rtti_and_buffer_access(self):
        from tools.analyze.renderer import rendered_texture
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='rendered-texture')
        sizes=bytearray(0x5d0000)
        for a,b in [(0x2c60c9,0x2c60df),(0x2c632a,0x2c633f),
                    (0x34bd5d,0x34bd6d),(0x47ac1a,0x47ac21),(0x5cc3b0,0x5cc3c4)]:
            for va,n,_,_ in image.md.disasm_lite(image.data[a:b],pe.BASE+a):
                sizes[va-pe.BASE]=n
        verify=lambda im:rendered_texture(im,SimpleNamespace(sizes=sizes),row,None)
        self.assertEqual(verify(image)[19:],[0x34bd90,0x34bdb0,0x34bf10])
        self.assertEqual(verify(image)[:2],[0x34bf20,0x34bd80])
        for at in (0x34bd5f,0x34bd9c,0x34bdbc,0x34bf12,0x2c6330,0x34bf61,0x34bf89,
                   0x47ac20,0x64022c,0x640238,0x2c60d1,0x2c60db):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        sizes[0x2c60cf]=0
        with self.assertRaisesRegex(ValueError,'missing graph instruction'):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_target_size_preserves_flags_and_fences_all_97_format_codes(self):
        from tools.analyze.renderer import target_sizes
        image, _, _ = pe.load()
        targets=[]
        g=SimpleNamespace(sizes=bytearray(0x2c6300),switch_sites={0x2c61c9},direct=set(),
                          add=lambda t,k,s:targets.append(t))
        for at in (0x2c61bc,0x2c61bd,0x2c61c1,0x2c61cb,0x2c623c,0x2c6251,0x2c62b0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                target_sizes(SimpleNamespace(data=data,md=image.md),g)
        g.direct.add(0x2c61c0)
        with self.assertRaises(ValueError):
            target_sizes(image,g)
        g.direct.clear()
        self.assertFalse(targets)
        target_sizes(image,g)
        self.assertEqual(targets[1],0x2c61dd)
        self.assertEqual(len(targets),6)
        with self.assertRaises(ValueError):
            target_sizes(image,g)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_movie_thread_checks_suspension_handoff_and_return(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('rva')=='0x00010900')
        spans=[(0x10930,0x1094b),(0x1094b,0x1095e),(0x10982,0x10992)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x10900,0x1093c))
        for at in (0x10934,0x1093a,0x1093d,0x10947,0x10956,0x10984,0x1098e,
                   0x10906,0x10915,0x10918,0x10923):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_tri_shape_uses_only_its_type_query(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('class')=='NiTriShape')
        spans=[(0x154950,0x15497b),(0x181888,0x18189a),(0x32bf6b,0x32bf85),(0x5cb880,0x5cb894)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x32bf90,0x32bf6f))
        for at in (0x154963,0x154976,0x18188a,0x32bf71,0x32bf91,0x5cb88b,0x63e104,0x63e19c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_refcount_release_via_edx_checks_count_and_same_table(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('callRva')=='0x0030119B')
        spans=[(0x30069a,0x3006b7),(0x301183,0x30119d),(0x39ea8b,0x39eaa5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x3006c0,0x3006ac))
        for at in (0x3006ae,0x301185,0x301189,0x30118f,0x301196,0x301198,0x30119c,
                   0x3006d0,0x39e9e5,0x39ea8d,0x63af70):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_directional_light_checks_paired_update_and_vector(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('class')=='NiDirectionalLight' and r['kind']=='ni-light-update')
        spans=[(0x63110,0x63111),(0x2fd3a7,0x2fd3b5),(0x33130b,0x33134a),(0x5cbc90,0x5cbca4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x331360,0x33133d))
        for at in (0x2fd3ad,0x2fd3b4,0x33130d,0x33133f,0x331351,0x331370,0x331388,0x63e804,0x63e808):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_menu_factory_bounds_and_seh_states(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='menu-factory')
        spans=[(0x17b340,0x17b367),(0x17b367,0x17b36e),(0x17bd4b,0x17bd6a)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im,overlap=False):
            found=[]
            g=SimpleNamespace(known={0x17bd55},sizes=bytearray(0x17c000),leaders=bytearray(0x17c000),
                              add=lambda r,*_:found.append(r))
            if overlap:
                g.sizes[0x17be37]=1
            constructors=menu_factory(im,g,row,original_instructions(im,starts,mapping))
            sites={**{r:r+192 for r in constructors.values()},0x184dba:0x184dd3,
                   0x17cbba:0x17cbc6,0x17d29d:0x17d2bc,0x16f060:0x16f068,0x176d10:0x176d30,
                   0x175a98:0x175ac0,0x175b99:0x175bc1,0x17678e:0x1767ba,0x175bf3:0x175c29,
                   0x176972:0x17698b,0x1bd7c9:0x1bd7d9,0x1b4990:0x1b49c5,0x17515e:0x17517d}
            ins=original_instructions(im,sorted(sites),{pe.hx(r):dict(endRva=pe.hx(end))
                                                      for r,end in sites.items()})
            methods=menu_methods(im,constructors,row,ins)
            self.assertEqual(len(menu_slots(im,row,methods,ins)),334)
            self.assertEqual(menu_input(im,row,ins,methods),[0x195c60,0x195e50,0x195e80,0x196170,0x197010,0x1a8050,0x1ade10,0x1adf30,0x1ae470,0x1aefb0,0x1af330,0x1b4060,0x1b4780,0x1bd760])
            self.assertEqual(race_character(im,row,ins,methods),0x1b4990)
            self.assertEqual(race_editor(im,ins),[0x17517d,0x1751b1,0x1751db,0x1751e7,
                                                  0x1751ef,0x175203,0x17520f,0x175215,0x175289])
            getters={getter:source for getter,_,_,_,source in methods.values()}
            self.assertEqual(len({r[1] for r in methods.values()}),45)
            self.assertEqual(len({r[2] for r in methods.values()}),47)
            self.assertEqual(len({r[3] for r in methods.values()}),28)
            self.assertEqual(methods[1004][3],0x1996f0)
            self.assertEqual(methods[1044][3],0x63110)
            self.assertEqual(methods[1007][2],0x19ff80)
            self.assertEqual(methods[1004][1],0x197e00)
            self.assertEqual(len(getters),47)
            self.assertEqual(getters[0x19f440],0x19f1fd)
            return found
        roots=verify(image)
        self.assertEqual(roots.pop(0),0x17bd55)
        self.assertEqual(len(roots),47)
        self.assertIn(0x17b4ea,roots)
        with self.assertRaises(ValueError):
            verify(image,True)
        for at in (0x17b353,0x17b359,0x17b35a,0x17b362,0x17b36a,0x17bd84,
                   0x17b4ed,0x17b4fe,0x17b51d,0x17bd57,0x17bd59,0x17be30,
                   0x184dc3,0x184dcd,0x19f1ff,0x19f441,0x628ad0,
                   0x17cbbc,0x17cbc3,0x17d2a0,0x17d2b0,0x17d2bb,0x6284c9,0x16f063,0x16f067,
                   0x176d1d,0x176d26,0x176d28,0x176d2b,0x6284f0,0x6291d0,
                   0x175aaa,0x175abf,0x175bb3,0x175bc0,0x6291b0,0x6291b4,0x6296a0,0x6282f0,0x628304,0x629538,0x1767b9,0x1a8160,
                   0x175bf6,0x175bfe,0x175c0a,0x175c11,0x175c28,0x629abc,0x629ad4,
                   0x176973,0x17697d,0x176982,0x176984,0x629ac0,0x629ae4,0x1bd7cb,
                   0x1b4995,0x1b49ae,0x17516d,0x175171,0x175179,0x1752a4,0x1752cc,
                   0x628d28,0x629d78,0x629764,0x628a9c,0x19ff84,0x19ff8c,0x19ff91,0x19ff9c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_menu_release_checks_ebp_receiver_and_reference_field(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('callRva')=='0x0017CE3B')
        spans=[(0x17ce21,0x17ce3d),(0x302623,0x302641),(0x302680,0x3026b6)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x302a90,0x302636))
        for at in (0x17ce25,0x17ce29,0x17ce38,0x302638,0x30269b,0x3026a5,0x302a94,0x63af90):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_tri_shape_data_release_is_independent_of_converter(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='ni-data-release')
        spans=[(0x33d7c2,0x33d7eb),(0x33d808,0x33d824),(0x3416b3,0x3416dc),(0x5cbe50,0x5cbe64)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x33da40,0x33d7dc))
        for at in (0x33d7de,0x33d81c,0x33d850,0x3416b5,0x3416bb,0x3416c8,0x3416d7,
                   0x3416db,0x5cbe5b,0x63f038,0x63f03c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_implicit_depth_matches_type_cache_and_device_slot(self):
        from tools.analyze.renderer import implicit_depth
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='implicit-depth')
        spans=[(0x2c94d3,0x2c94f2),(0x2c9500,0x2c950e),(0x2d2dac,0x2d2dbd),(0x5c8050,0x5c8064)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return implicit_depth(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),(0x2d29d0,0x2d20b0))
        for at in (0x2c94d9,0x2c94e1,0x2c950d,0x2d2db7,0x5c8051,0x637728,0x637750,
                   0x2d20cc,0x2d20d2,0x2d20de,0x2d29d1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_geometry_manager_ends_before_adjacent_deleting_destructor(self):
        from tools.analyze.renderer import geometry_manager
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='geometry-manager')
        spans=[(0x2ddaee,0x2ddafb),(0x2e39ba,0x2e39dd),(0x33d7dc,0x33d7eb),(0x5cbe50,0x5cbe64)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return geometry_manager(im,row,original_instructions(im,starts,mapping))
        methods=verify(image)
        self.assertEqual((len(methods),methods[2],methods[-1]),(11,0x2e3270,0x33d7f0))
        self.assertNotIn(0x2e3c20,methods)
        for at in (0x2ddafa,0x2e39bc,0x2e3687,0x2e336d,0x2e32fc,0x638c58,0x638c78,0x63f03c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_render_pass(self):
        from tools.analyze.renderer import render_pass
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='render-pass')
        spans=[(0x2c4ab0,0x2c4ad5),(0x2c4ad5,0x2c4b07),(0x2df030,0x2df05d)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return render_pass(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2c4d10,0x2c4490,0x2c4660,0x2c4260])
        for at in (0x2c4ab8,0x2c4af5,0x636084,0x63608c,0x2c4d59,0x2c4b1c,0x2df054,0x2df05c,0x2c4695,0x2c46e3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_singleton_geometry(self):
        from tools.analyze.renderer import singleton_geometry
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='singleton-geometry')
        spans=[(0x2ddaee,0x2ddafb),(0x2e2ce1,0x2e2cf0)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return singleton_geometry(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image)[2],0x2e2890)
        for at in (0x2e2ce5,0x2e2cea,0x638bbc,0x638bdc,0x2e2c85,0x2e2c92,0x2ddafa,0x2e2911,0x2e2976,0x2e297b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_texture_resolver(self):
        from tools.analyze.renderer import texture_resolver
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='texture-resolver')
        spans=[(0x2d7061,0x2d7082),(0x2dfa6b,0x2dfa87)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return texture_resolver(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image)[2],0x2dfae0)
        for at in (0x2dfa71,0x2dfa86,0x6386c0,0x6386cc,0x2dfab1,0x2d7069,0x2d707c,0x2d7081,0x2dfaf8,0x2dfb06):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_atmosphere_types(self):
        from tools.analyze.nif import stream_types
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][:4])
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),(0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92),(0x38b9fe,0x38ba1c),(0x38bc17,0x38bc35),(0x5ca5a0,0x5ca5b4),(0x5ca5f0,0x5ca604),(0x5cbcb0,0x5cbcc4),(0x5cbcd0,0x5cbce4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        entries=verify(image)
        self.assertTrue({0x3028c0,0x3315b0,0x2fff50,0x331920}<=set(entries))
        self.assertEqual(len(entries),23)
        for at in (0x30da6c,0x30f6df,0x30f6f3,0x30f73e,0x30f9c1,0x30fa29,0x30fa91,
                   0x38ba0e,0x38ba13,0x38bc29,0x3028d7,0x3315e7,0x2ffd6d,0x331966,
                   0x63af94,0x63e84c,0x63ae40,0x63e914,0x5ca5f6,0x331831):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_nif_color_array(self):
        from tools.analyze.nif import color_array
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-colors')
        spans=[(0x1087,0x10a0),(0x10a0,0x10a4),(0x10a4,0x10a9),(0x348d2d,0x348d3c),(0x348d3c,0x348d51),(0x348d51,0x348d5f)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return color_array(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x773f0])
        for at in (0x108b,0x10a3,0x348d30,0x348d35,0x348d52,0x348d58,0x348d5b,0x773fc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_nif_stream_callback(self):
        from tools.analyze.nif import stream_callback
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-callback')
        spans=[(0x2f090a,0x2f0914),(0x30fb55,0x30fb63),(0x30fb63,0x30fb75),(0x30fc00,0x30fc10)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_callback(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3748c0])
        for at in (0x2f090b,0x30fc02,0x30fb5a,0x30fb60,0x30fb62,0x30fb6b,0x30fb74,0x3748cb,0x374902):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_nif_stream_release(self):
        from tools.analyze.nif import stream_release
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-release')
        spans=[(0x31254,0x31263),(0x2f3f97,0x2f3fad),(0x2f3fb0,0x2f3fc2),
               (0x2f8250,0x2f8267),(0x30f394,0x30f3a4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x31280,0x69b30,0x311f0])
        for at in (0x31257,0x3125d,0x30f396,0x30f3a1,0x30f3a3,0x5f237c,0x31284,0x312a1,0x2f8272,
                   0x5f2384,0x2f3f99,0x2f3fac,0x2f3fb4,0x2f3fc1,0x69b33,0x31217):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_object_classifier_store_guard_and_call(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='object-classifier')
        spans=[(0x7033,0x7058),(0x450f30,0x450f42)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0xd5970,0x703b))
        for at in (0x703d,0x7041,0x450f32,0x450f3b,0x450f3c,0x450f3e,0x450f41):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sky_property(self):
        from tools.analyze.renderer import sky_property
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sky-property')
        spans=[(0x455e9e,0x455eaa),(0x463ac4,0x463af9),(0x5dcbe0,0x5dcbf4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sky_property(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image)[22],0x463cd0)
        for at in (0x455ea5,0x463ac8,0x463ace,0x463bb2,0x658c58,0x658c68,0x5dcbe1,0x463d56):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cloud_types(self):
        from tools.analyze.nif import stream_types
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][:11])
        spans=[(0x30613c,0x30614b),
               (0x30da60,0x30da75),
               (0x30f6c6,0x30f6e3),
               (0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),
               (0x30f9ad,0x30f9c2),
               (0x30fa15,0x30fa2a),
               (0x30fa7d,0x30fa92),
               (0x38b88d,0x38b89c),
               (0x38b8db,0x38b8ea),
               (0x38b9fe,0x38ba1c),
               (0x38bb42,0x38bb51),
               (0x38bb8d,0x38bb9c),
               (0x38bbdb,0x38bbea),
               (0x38bc17,0x38bc35),
               (0x38bc56,0x38bc65),
               (0x5ca230,0x5ca244),
               (0x5ca2b0,0x5ca2c4),
               (0x5ca2e0,0x5ca2f4),
               (0x5ca5a0,0x5ca5b4),
               (0x5ca5f0,0x5ca604),
               (0x5caa60,0x5caa74),
               (0x5cb620,0x5cb634),
               (0x5cb8c0,0x5cb8d4),
               (0x5cbcb0,0x5cbcc4),
               (0x5cbcd0,0x5cbce4),
               (0x5cc310,0x5cc324)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x329f70,0x347520,0x2fc220,0x32cf20,0x2fa730,0x2f3b40,0x318a40,0x3188f0}<=set(verify(image)))
        for at in (0x329faa,0x34755c,0x2fc25d,0x32cf5e,0x2fa177,0x2f36d2,0x5cb626,0x38bb43,
                   0x30613e,0x318a58,0x318a74,0x3189b0,0x63cd3c,0x5caa66):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_nif_texture_map(self):
        from tools.analyze.nif import texture_map
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='texture-map')
        spans=[(0x2fa948,0x2fa970),(0x2fa9d7,0x2fa9e3)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return texture_map(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2fafc0,0x2fafe0,0x2fb1b0])
        for at in (0x2fa950,0x2fa96f,0x2fa9e2,0x63a6e8,0x63a6f0,0x2f9fa9):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_directional_light_type_query(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r.get('class')=='NiDirectionalLight' and r['kind']=='ni-type-query')
        spans=[(0x33130b,0x33134a),(0x468659,0x468672),(0x5cbc90,0x5cbca4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x331350,0x33133d))
        for at in (0x33133f,0x331351,0x46865f,0x468665,0x46866d,0x468671,0x5cbc91,0x63e794):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_aligned_heap_installation_pairs_and_cleanup(self):
        from tools.analyze.allocator import aligned_heap
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='aligned-heap')
        spans=[(0x2f5eca,0x2f5ef2),(0x344e30,0x344e63),(0x38d323,0x38d335),(0x38d396,0x38d3a5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return aligned_heap(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2f4590,0x2f45c0,0x2f45f0,0x2f4610])
        for at in (0x2f5ed3,0x2f5eee,0x344e5d,0x38d331,0x38d3a4,0x639eb0,0x2f45a8,0x2f45ea,0x2f45fb,0x2f462a):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_heap_factories_verify_list_outputs_and_sizes(self):
        from tools.analyze.allocator import heap_factories
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='heap-factories')
        spans=[(0x38ccb0,0x38ccf7)]+[(r,r+21) for r in (
            0x5cc390,0x5d2d30,0x5d9da0,0x5dc190,0x5dc270,0x5dc2c0,0x5dc2e0,0x5dc300,0x5dc320)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return heap_factories(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x34bcd0,0x38cdc0,0x40eb30,0x417f40,0x4360b0,0x438a90,0x43ab40,0x43eaa0])
        for at in (0x38cce0,0x38cceb,0x38ccf0,0x5dc326,0x5dc310,0x6d1ed4,0x6d1edc,0x74eaf8,0x43eaab,0x43eab3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_havok_registry_insertions(self):
        from tools.analyze.allocator import havok_registries
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-registries')
        spans=[(0x435f10,0x436006),(0x4360b0,0x4360cc),(0x447590,0x4475c9)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return havok_registries(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x435dc0,0x435e10,0x435e60])
        for at in (0x435f45,0x435f63,0x435f69,0x435fb7,0x435ff1,0x4360c8,0x4475b2,0x4475b8,0x645fbc,0x64aec8,0x64b048,0x654b18):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_havok_thread_arena(self):
        from tools.analyze.allocator import thread_arena
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='thread-arena')
        spans=[(0x2f5f07,0x2f5f4c),(0x344fa0,0x34500f),(0x38d351,0x38d38a)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return thread_arena(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x344f60])
        for at in (0x2f5f08,0x2f5f14,0x2f5f38,0x2f5f42,0x2f5f4b,0x344fd4,0x344fea,0x38d357,0x38d386,0x63f884,0x344f93):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_havok_releases(self):
        from tools.analyze.allocator import havok_releases
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-releases')
        spans=[(0x128fd0,0x12900a),(0x129020,0x12905a),(0x12a0de,0x12a15a),(0x38cdf0,0x38ce07),(0x38d3a5,0x38d3ec)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return havok_releases(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x38d100,0x438a60])
        for at in (0x128fd1,0x129055,0x12a100,0x12a10c,0x12a159,0x38cdfe,0x38d3b4,0x38d121,0x438a82,0x644460):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sweep_factory_arguments_and_heap(self):
        from tools.analyze.havok import sweep_factory
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sweep-factory')
        spans=[(0x34de95,0x34ded8)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sweep_factory(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3cd490])
        for at in (0x34de9b,0x34debc,0x34dec0,0x34dec6,0x34ded7,0x6d1640,0x3cd49b,0x3cd4b7,0x3cd4ba,0x3ccbb7):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_motion_size(self):
        from tools.analyze.havok import motion_size
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='motion-size')
        spans=[(0x4cd90,0x4cd9f),(0x3c62c0,0x3c62d0),(0x3c6850,0x3c685f),
               (0x3d0aa4,0x3d0ab0),(0x5d7ee8,0x5d7eed)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return motion_size(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3d14f0])
        for at in (0x4cd9b,0x3c62c2,0x3c62c9,0x3c62cf,0x3c685b,0x3d0aa6,0x3d0ab5,0x3d14f1,0x5d7ee9,0x64b898,0x64bb9c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_world_times(self):
        from tools.analyze.havok import world_times
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='world-times')
        spans=[(0x34e4cd,0x34e4f4),(0x3c7060,0x3c707d)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return world_times(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c7040])
        for at in (0x34e4e2,0x34e4e5,0x34e4eb,0x34e4f3,0x3c7049,0x3c705b,0x3c706a,0x3c7071,0x64b8cc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_world_filter(self):
        from tools.analyze.havok import world_filter
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='world-filter')
        spans=[(0x34dfe0,0x34e034),(0x350b57,0x350b77)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return world_filter(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x34cb80])
        for at in (0x34cb84,0x34cb9c,0x34cba1,0x34e011,0x34e01f,0x34e033,0x350b59,0x350b64,0x350b71,0x3c345a,0x64035c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sweep_methods(self):
        from tools.analyze.havok import sweep_methods
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sweep-methods')
        spans=[(0x2f7442,0x2f7459),(0x3ccba0,0x3ccbbb)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sweep_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3ce8d0,0x3cbdd0,0x3c9ad0,0x3cd5a0,0x3c9e30,0x3cdaa0,
            0x3cca00,0x3ce650,0x3ca200,0x3ca270,0x3ca290,0x3c9950,0x3cbf00,0x3c9550,0x3ca910,
            0x3c9430,0x3cddc0,0x3cb390])
        for at in (0x2f7444,0x2f7458,0x3ccbb7,0x3cd4d5,0x3ce8d4,0x3ce8ec,0x64baac,0x64bae4,0x64baf8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_square_grid_constructor(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='square-grid')
        spans=[(0x7c9d9,0x7ca34),(0x562f7a,0x562f82)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x003777F0,0x0007CA21))
        for at in (0x7c9fd,0x7ca02,0x7ca05,0x7ca1d,0x7ca22,0x7ca2b,0x7ca2e,0x3777f4,0x562f81):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_three_tables(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='three-tables')
        spans=[(0xb4a84,0xb4ab7),(0x562f7a,0x562f82)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x000B45D0,0x000B4A89))
        for at in (0xb4a85,0xb4a8a,0xb4a8f,0xb4a91,0xb4a94,0xb4aa0,0xb4aa5,0xb4ab2,0xb45d1,0xb45d3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_four_receiver_switch(self):
        from tools.export.refine import four_receivers
        image,_,_=pe.load()
        starts=[0x25e180,0x25e18c,0x25e1a6]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x25e18c,0x25e193,0x25e1b3])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x260000),known={0x25e1a6},leaders=bytearray(0x260000),
                              add=lambda r,*_:targets.append(r))
        def verify(im):
            four_receivers(im,graph,original_instructions(im,starts,mapping))
        for at in (0x25e187,0x25e188,0x25e18b,0x25e18f,0x25e195,0x25e19b,0x25e1a3,0x25e1af,0x25e1e4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        verify(image)
        self.assertEqual(targets,[0x25e1a6,0x25e193,0x25e198,0x25e19c,0x25e1a1])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_vector_comparator(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='vector-comparator')
        spans=[(0x41e4f0,0x41e53f),(0x426366,0x426379)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x0041F860,0x0042636A))
        for at in (0x42636b,0x426375,0x41e4fd,0x41e526,0x41e539,0x41f863,0x41f879,0x41f8b6,0x41f8c4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_record_comparators(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='record-comparator' and r['rva']=='0x0041F900')
        spans=[(0x41fb30,0x41fb46),(0x424f5c,0x424f6d)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x0041F900,0x00424F5C))
        for at in (0x41fb37,0x41fb40,0x41fb45,0x424f5d,0x424f69,0x41f906,0x41f90d,0x41f91a):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_five_word_comparator(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='record-comparator' and r['rva']=='0x0041F930')
        spans=[(0x41f960,0x41f9c5),(0x4259c2,0x4259d0)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x41f930,0x4259c2))
        for at in (0x41f96c,0x41f9af,0x41f9bf,0x4259c3,0x4259cc,0x41f936,0x41f93d,0x41f94a):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_shape(self):
        from tools.analyze.havok import controller_shape
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='controller-shape')
        spans=[(0x32ab80,0x32ab8d),(0x3a6500,0x3a65bc),(0x3a6685,0x3a6690),(0x5d3440,0x5d3454)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return controller_shape(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x399ff0])
        for at in (0x32ab86,0x32ab8c,0x3a6580,0x3a65bb,0x3a6687,0x3a66b1,0x399ffe,0x39a015,0x6485a4,0x6485bc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_motion_switch(self):
        from tools.export.refine import motion_switch
        image,_,_=pe.load()
        starts=[0x350ef0,0x350f0a,0x351086]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x350f0a,0x350f11,0x35108d])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x351100),add=lambda r,*_:targets.append(r))
        def verify(im):
            motion_switch(im,graph,original_instructions(im,starts,mapping))
        for at in (0x350efb,0x350efe,0x350eff,0x350f03,0x350f06,0x350f0d,0x351088,0x3510d4,0x3510e8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        verify(image)
        self.assertEqual(targets,[0x350faa,0x350f11,0x350f4e,0x350f20,0x350f7c,0x351032])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_motion_vectors(self):
        from tools.analyze.havok import motion_vectors
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='motion-vectors')
        spans=[(0x351056,0x35105b),(0x35190f,0x351951),(0x3d0b90,0x3d0bc4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return motion_vectors(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x32b1f0,0x32b210])
        for at in (0x351057,0x35192c,0x351939,0x351950,0x3d0bba,0x64bc54,0x64bc58,0x32b1fa,0x32b21f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_box_bounds(self):
        from tools.analyze.havok import box_bounds
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='box-bounds')
        spans=[(0x351230,0x35124a),(0x39f3c0,0x39f409)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return box_bounds(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x1fcd30,0x39f2f0,0x39f430,0x39f440,0x39f470,0x39f4b0,0x39f510])
        for at in (0x35123e,0x351243,0x351249,0x39f2cb,0x39f3db,0x39f3e4,0x645f74,0x645f8c,0x39f44a,0x39f45a,0x39f398,
                   0x645fa4,0x645fa8,0x645fac,0x645fb0,0x39f437,0x39f493,0x39f4b1,
                   0x431114,0x431172,0x645f9c,0x645fa0,0x39f2f6,0x39f2fd,0x39f560,0x645f6c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_avoid_box(self):
        from tools.analyze.havok import avoid_box
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='avoid-box')
        spans=[(0x31aa72,0x31aab7),(0x31c739,0x31c77d),(0x356580,0x356597),(0x5ca7b0,0x5ca7c5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return avoid_box(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x304e50])
        for at in (0x304e01,0x304e55,0x304e66,0x31aaae,0x31c740,0x31c763,0x31c76b,0x31c772,0x32def5,0x35658a,0x5ca7bb,0x63b33c,0x63b340):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_form_lists(self):
        from tools.export.refine import form_lists
        image,_,_=pe.load()
        starts=[0x48cc3,0x48cd4]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x48cd4,0x48ce2])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x49100),add=lambda r,*_:targets.append(r))
        def verify(im):
            form_lists(im,graph,original_instructions(im,starts,mapping))
        for at in (0x48cc6,0x48cc9,0x48ccc,0x48ccd,0x48cd0,0x48cd7,0x48cde,
                   0x48fd8,0x49038,0x4903c,0x49043,0x4907b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),24)
        self.assertEqual((targets[0],targets[-1]),(0x48ded,0x48e70))
        self.assertNotIn(0x48f67,targets)
        self.assertTrue(all(graph.sizes[0x48fd8:0x4907c]))
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_list_sort_order(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='list-sort-order')
        spans=[(0xe49d0,0xe49e3),(0xe4ce6,0xe4d00),(0xe4e71,0xe4e7d)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x000E4950,0x000E4E71))
        for at in (0xe495a,0xe4960,0xe4964,0xe4967,0xe49db,0xe49de,0xe4cea,0xe4cf5,0xe4cf7,0xe4e72):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_record_factory(self):
        from tools.export.refine import record_factory
        image,_,_=pe.load()
        starts=[0x9d1f0,0x9d217]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x9d217,0x9d21e])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x9d400),add=lambda r,*_:targets.append(r))
        def verify(im):
            record_factory(im,graph,original_instructions(im,starts,mapping))
        for at in (0x9d1f9,0x9d204,0x9d209,0x9d20d,0x9d213,0x9d21a,0x9d21f,
                   0x9d255,0x9d2a5,0x9d2d2,0x9d307,0x9d330,0x9d340):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0x9d21e,0x9d253,0x9d288,0x9d2b9,0x9d2ea])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_region_data_types(self):
        from tools.export.refine import region_data,region_elements
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='region-data')
        spans=[(0x1080,0x10a9),(0x9c380,0x9c3b4),(0x9cbc0,0x9cbf4),(0x9d21e,0x9d31b),
               (0x9d561,0x9d591),(0x9d6f0,0x9d71d),(0x9def5,0x9df39),(0x9e0d0,0x9e0e0),(0x9e130,0x9e163)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            ins=original_instructions(im,starts,mapping)
            element=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                         if r['kind']=='region-elements')
            return region_data(im,row,ins)+region_elements(im,element,ins)
        methods=verify(image)
        self.assertEqual(len(methods),44)
        self.assertIn(0x9db30,methods)
        self.assertIn(0x9c350,methods)
        for at in (0x10a3,0x9db3b,0x9defa,0x9df17,0x9df1d,0x9df35,0x9d274,0x9d581,0x9d70e,0x9d719,0x9c3b0,0x9e0dc,0x5fbeb4,
                   0x5fbf2c,0x6b3710,0x6b37e0,0x4a6781,0x39f2e1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_component_switch(self):
        from tools.export.refine import component_switch
        image,_,_=pe.load()
        spans=[(0x15c0c4,0x15c0e9),(0x15c107,0x15c110),(0x15c110,0x15c11e),(0x15c1e6,0x15c1e9)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x15c220),add=lambda r,*_:targets.append(r))
        def verify(im):
            component_switch(im,graph,original_instructions(im,starts,mapping))
        for at in (0x15c0c6,0x15c0c7,0x15c0d3,0x15c0e8,0x15c109,0x15c10c,0x15c113,
                   0x15c11a,0x15c1e8,0x15c200,0x15c20c,0x15c215,0x15c217):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0x15c183,0x15c11e,0x15c1b7])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_actor_values(self):
        from tools.export.refine import actor_values
        image,_,_=pe.load()
        spans=[(0x10f530,0x10f540),(0x10f540,0x10f54e),(0x10f67f,0x10f683)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x10f700),add=lambda r,*_:targets.append(r))
        def verify(im):
            actor_values(im,graph,original_instructions(im,starts,mapping))
        for at in (0x10f538,0x10f539,0x10f53c,0x10f543,0x10f54a,0x10f5db,0x10f5e3,
                   0x10f681,0x10f68c,0x10f6c4,0x10f6c8,0x10f6d4,0x10f6e9,0x10f6ef):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),16)
        self.assertEqual(targets[2],0x10f5da)
        self.assertNotIn(0x10f67f,targets)
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_script_events(self):
        from tools.analyze.scripts import script_events
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='script-events')
        spans=[(0x10c280,0x10c2f8),(0x10c36d,0x10c38b)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return script_events(im,row,original_instructions(im,starts,mapping))
        handlers=verify(image)
        self.assertEqual(len(handlers),29)
        self.assertIn(0xfdfe0,handlers)
        self.assertNotIn(0xfa710,handlers)  # next table starts at command 0x100
        for at in (0x10c28a,0x10c2b3,0x10c2c0,0x10c2c7,0x10c2d7,0x10c2da,0x10c2e3,
                   0x10c387,0x10c38a,0x60d668,0x6b6a08,0x6b6a10,0x6b6e30,0x6b6e34,0x6b6ed0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_script_commands(self):
        from tools.analyze.scripts import script_commands
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='script-commands')
        spans=[(0xf12b2,0xf12be),(0xf132e,0xf1350),(0xf2af5,0xf2b13),
               (0x15e7df,0x15e817)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return script_commands(im,row,original_instructions(im,starts,mapping))
        handlers=verify(image)
        self.assertIn(0xeb1c0,handlers)
        self.assertEqual(len(handlers),519)
        self.assertIn(0xfed30,handlers)
        self.assertNotIn(0xf3d90,handlers)
        for at in (0xf12b3,0xf1330,0xf1333,0xf134a,0xf134d,0xf2af7,0xf2aff,0xf2b04,
                   0xf2b08,0xf2b0f,0x6b8388,0x6b8380+25*40+24,0x6b9ef1,0x6b9ef4,0x6b8be8,0x15e7e2,
                   0x15e7e8,0x15e7eb,0x15e7f2,0x15e80e,0x15e811,0x15e814):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_expression_operators(self):
        from tools.analyze.scripts import expression_operators
        image,_,_=pe.load()
        spans=[(0xe99bc,0xe99e3),(0xe99e3,0xe99ea),(0xe9ffe,0xea04a)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(known={0xe9ffe},leaders=bytearray(0xea300),sizes=bytearray(0xea300),
                              add=lambda r,*_:targets.append(r))
        def verify(im):
            expression_operators(im,graph,original_instructions(im,starts,mapping))
        for at in (0xe99d1,0xe99d4,0xe99d8,0xe99dc,0xe99df,0xe99e6,0xea000,0xea009,
                   0xea011,0xea046,0xea224,0xea23c,0xea254):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets[0],0xe9ffe)
        self.assertEqual(len(targets),13)
        self.assertIn(0xe9d00,targets)
        self.assertEqual(targets.count(0xe9ec7),1)
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_operand_tags(self):
        from tools.analyze.scripts import operand_tags
        image,_,_=pe.load()
        spans=[(0xf10f7,0xf110e),(0xf110e,0xf111c),(0xf129d,0xf12a6)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0xf1400),add=lambda r,*_:targets.append(r))
        def verify(im):
            operand_tags(im,graph,original_instructions(im,starts,mapping))
        for at in (0xf10fd,0xf1102,0xf1105,0xf1107,0xf110a,0xf1111,0xf111a,0xf1122,
                   0xf125f,0xf1286,0xf129f,0xf13ac,0xf13b8,0xf13bc,0xf13c1,0xf13ef):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0xf111c,0xf1252,0xf1274])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_trap_contacts(self):
        from tools.analyze.havok import trap_contacts
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text()) if r['kind']=='trap-contacts')
        spans=[(0x12c5f0,0x12c5fb),(0x3a2782,0x3a27f7)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return trap_contacts(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x12c570])
        for at in (0x12c5f2,0x12c5f6,0x3a2784,0x3a279f,0x3a27b4,0x3a27b9,0x3a27cb,
                   0x3a27dd,0x3a27e5,0x3a27e8,0x3a27f2,0x12c578,0x12c585,0x12c5c6,0x12c5da):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_compound_support(self):
        from tools.analyze.havok import compound_support
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='compound-support')
        spans=[(0x3f3e1d,0x3f3e25),(0x431d0d,0x431d51),(0x407ace,0x407af4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return compound_support(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3f38f0,0x3f3900,0x3f3ae0,0x3f3b60,0x3f3d20,0x406540,0x406680])
        for at in (0x3f3e21,0x431d1b,0x431d50,0x64dc94,0x3f38f9,0x3f3925,
                   0x3f3b0f,0x3f3b8f,0x3f3d58,0x407aea,0x645524,0x406546,0x406683):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_restored_table_slots(self):
        from tools.analyze.aot_virtuals import restored_table_slots
        from tools.analyze.renderer import deleting_destructor
        from tools.analyze.evidence import word
        image,_,_=pe.load()
        batch=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                   if r['kind']=='restored-table-slots')
        rows=batch['tables']
        def check(items,im=image):
            starts=sorted({int(x,16) for r in items for x in (r[1],r[4]) if x})
            mapping={pe.hx(p):dict(endRva=pe.hx(p+15)) for p in starts}
            return restored_table_slots(im,items,original_instructions(im,starts,mapping))
        entries,digest=check(rows)
        self.assertEqual((len(rows),len(entries),digest),(46,153,batch['sha256']))
        t,p,n,slots,fence=next(r for r in rows if r[4])
        a=int(t,16)
        cleanup=deleting_destructor(image,word(image.data,a)-pe.BASE)
        store=next(pc-pe.BASE for pc,_,op,arg in image.md.disasm_lite(
            image.data[cleanup:cleanup+64],cleanup+pe.BASE)
            if op=='mov' and arg.endswith(', '+hex(a+pe.BASE)))
        for row in ([t,p,n,slots,None],[t,p,n,[0],fence],[t,p,n,slots*2,fence],
                    [t,pe.hx(store),n,slots,fence],[t,p,n,slots,p],[t,p,n,[n],fence]):
            with self.subTest(row=row),self.assertRaises(ValueError):
                check([row])
        for addr in (a,a+4*slots[0],int(p,16),int(fence,16),store):
            data=bytearray(image.data)
            data[addr]^=1
            with self.subTest(at=hex(addr)),self.assertRaises(ValueError):
                check([[t,p,n,slots,fence]],SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_exterior_string_entry(self):
        from tools.analyze.renderer import exterior_string_entry
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='exterior-string-entry')
        def verify(im):
            spans=[(0x460fb4,0x460fbe),(0x460fbe,0x460fc7)]
            mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
            return exterior_string_entry(im,row,original_instructions(im,[a for a,b in spans],mapping))
        self.assertEqual(verify(image),[0x4618a0,0x463620])
        for at in (0x460fba,0x460fc6,0x4618b9,0x46191e,0x46196d,0x463616,0x46362d,0x658ba0,0x658bc8,0x658bd4):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_heightfield_tree(self):
        from tools.analyze.havok import heightfield_tree
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='heightfield-tree')
        def verify(im):
            spans=[(0x3fa920,0x3fa928)]
            mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
            return heightfield_tree(im,row,original_instructions(im,[a for a,b in spans],mapping))
        self.assertEqual(verify(image),[0x3d6f10,0x3d6f40,0x3d6fe0,0x3d7040,0x3d7100])
        for at in (0x3fa927,0x3d6fcb,0x3d7030,0x3d7074,0x3d72e9,0x3d74a3,0x64bf58):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_exterior_indexed_stream(self):
        from tools.analyze.renderer import exterior_indexed_stream
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='exterior-indexed-stream')
        def verify(im):
            mapping={pe.hx(0x47e9cd):dict(endRva=pe.hx(0x47e9d5))}
            return exterior_indexed_stream(im,row,original_instructions(im,[0x47e9cd],mapping))
        self.assertEqual(verify(image),[0x4962a0,0x4962c0,0x4965f0,0x496600,0x496690,0x496710])
        for at in (0x47e9d4,0x4965bf,0x496744,0x49674d,0x496841,0x65bc40,0x65bc80):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_exterior_stream(self):
        from tools.analyze.renderer import exterior_stream
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='exterior-stream')
        def verify(im):
            mapping={pe.hx(0x155f86):dict(endRva=pe.hx(0x155f95))}
            return exterior_stream(im,row,original_instructions(im,[0x155f86],mapping))
        result=verify(image)
        self.assertEqual(len(set(result)),17)
        self.assertIn(0x495be0,result)
        for at in (0x155f94,0x495a7b,0x495bf0,0x495bfd,0x495c09,0x495c71,0x65b9fc):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_exterior_bounds(self):
        from tools.analyze.renderer import exterior_bounds
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='exterior-bounds')
        def verify(im):
            mapping={pe.hx(0x4b7e3a):dict(endRva=pe.hx(0x4b7e58))}
            return exterior_bounds(im,row,original_instructions(im,[0x4b7e3a],mapping))
        self.assertEqual(verify(image),[0x534780,0x5348f0,0x534930,0x534950,
                                        0x534960,0x5349a0,0x5349e0,0x534a10])
        for at in (0x4b7e42,0x4b7e54,0x5348cf,0x53490c,0x534927,0x534955,0x53498e,0x65f5dc):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_exterior_entry(self):
        from tools.analyze.renderer import exterior_entry
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='exterior-entry')
        def verify(im):
            spans=[(0x4560a4,0x4560ae),(0x4560ae,0x4560b7)]
            mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
            return exterior_entry(im,row,original_instructions(im,[a for a,b in spans],mapping))
        self.assertEqual(verify(image),[0x4564a0])
        for at in (0x4560aa,0x4560b6,0x4564ce,0x456502,0x456518,0x456539,0x45655f,0x658484,0x6583d0):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_heightfield_collection(self):
        from tools.analyze.havok import heightfield_collection
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='heightfield-collection')
        def verify(im):
            mapping={pe.hx(0x351230):dict(endRva=pe.hx(0x35124a))}
            return heightfield_collection(im,row,original_instructions(im,[0x351230],mapping))
        self.assertEqual(verify(image),[0x358160,0x3584a0,0x3d4210,0x3d4250,0x3d55d0,0x3d6cb0,0x3d6e00,0x3d7530,0x3d7560,0x3d76a0])
        for at in (0x351249,0x358040,0x35824f,0x3584c4,0x640b00,0x64bf90,0x3d423e,0x3d6cc6,0x3d754f,
                   0x3d7565,0x3d7658,0x3d7705,0x3d7808,0x3d78a7,0x64bebc,0x3d6e0c,0x3d6e2d):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_mesh_sections(self):
        from tools.analyze.havok import mesh_sections
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='mesh-sections')
        spans=[(0x351230,0x35124a),(0x407e8c,0x407ef0)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return mesh_sections(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x407970,0x407a00,0x407c70,0x407c90])
        for at in (0x351243,0x351249,0x407e93,0x64f0e8,0x64f108,0x64f10c,
                   0x4079ca,0x407a3a,0x407c79,0x407d15,0x407d75,0x407de3):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cell_filters(self):
        from tools.analyze.cells import CELL_FILTERS,cell_filters
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='cell-filters')
        spans=[(a,b+5) for a,b,*_ in CELL_FILTERS]+[
            (0x431e0,0x43254),(0xc4040,0xc4057),(0xc4127,0xc4159)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return cell_filters(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x15b0c0,0x2158a0,0x21f990,0x21faf0,0x235630,0x235ab0,0x23f080])
        for at in (0x15c94c,0x215b1b,0x21f9ef,0x223802,0x237041,0x237234,0x243cad,
                   0x23704c,0x431ed,0xc4130,0x235639,0x235aa5,0x235c59):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cell_visitors(self):
        from tools.analyze.cells import cell_visitors
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='cell-visitors')
        spans=[(0x1d4dc8,0x1d4dd0),(0x1d4ddb,0x1d4e14),(0x431e0,0x43254),
               (0xc4040,0xc4057),(0xc4127,0xc4159)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return cell_visitors(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2314c0,0x231580])
        for at in (0x1d4dca,0x1d4dcf,0x1d4ddd,0x1d4e10,0x431ed,0x4323f,0x4324b,
                   0xc412a,0xc4130,0xc4133,0xc4137,0x2314c4,0x231595,0x23163d):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_alarm_masks(self):
        from tools.analyze.scripts import alarm_masks
        image,_,_=pe.load()
        starts=[0xfdc42,0xfdca2]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0xfdc6c,0xfdcaf])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0xfdd00),leaders=bytearray(0xfdd00),
                              direct=set(),add=lambda r,*_:targets.append(r))
        def verify(im):
            alarm_masks(im,graph,original_instructions(im,starts,mapping))
        for at in (0x6b6a08+13*40+24,0xfdc5a,0xfdc5d,0xfdc61,0xfdc64,0xfdc68,
                   0xfdc75,0xfdc80,0xfdc8b,0xfdca6,0xfdcab,0xfdcc4,0xfdcd4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        graph.direct.add(0xfdc63)
        with self.assertRaises(ValueError):
            verify(image)
        graph.direct.clear()
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0xfdc6c,0xfdc73,0xfdc7a,0xfdc81,0xfdc88])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_schedule_days(self):
        from tools.export.refine import schedule_days
        image,_,_=pe.load()
        starts=[0x15b550,0x15b5bd]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x15b57e,0x15b5c2])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x15b600),leaders=bytearray(0x15b600),
                              add=lambda r,*_:targets.append(r))
        def verify(im):
            schedule_days(im,graph,original_instructions(im,starts,mapping))
        for at in (0x15b569,0x15b56e,0x15b573,0x15b574,0x15b575,0x15b57a,0x15b583,
                   0x15b5b8,0x15b5c0,0x15b5c4,0x15b5ec):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),11)
        self.assertEqual(targets[4:7],[0x15b5b7,0x15b5af,0x15b5a3])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_procedure_results(self):
        from tools.analyze.scripts import procedure_results
        image,_,_=pe.load()
        starts=[0xecbde,0xecd8c]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0xecbf9,0xecd94])}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0xed000),leaders=bytearray(0xed000),
                              direct=set(),add=lambda r,*_:targets.append(r))
        def verify(im):
            procedure_results(im,graph,original_instructions(im,starts,mapping))
        for at in (0xecbe7,0xecbea,0xecbeb,0xecbec,0xecbf5,0xecbf9,0xecc00,0xecd93,
                   0xecdb8,0xecdb8+19*4,0xecdb8+44*4,0x5ebfb8,0x604bd8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),41)
        self.assertNotIn(0xecd8c,targets)
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][11:19])
        self.assertEqual(len(row['types']),8)
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        spans.extend((r,r+15) for r in (0x2f06c4,0x2f06d3,0x2f07d8,0x2f0871,
                                        0x2f0880,0x2f08b0,0x2f08bf,0x38b944))
        spans.extend((r,r+20) for r in (0x5ca790,0x5cb600,0x5caa30,0x5ce7f0,
                                        0x5d05f0,0x5cec70,0x5ceaf0,0x5cb480))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x304c70,0x329c90,0x313020,0x376ac0,0x381ca0,0x377e80,0x377870,0x3293c0}<=set(verify(image)))
        for at in (0x2f06c5,0x329cc5,0x311e5b,0x375f7a,0x5d05f6,0x377ec5,0x6425e4,0x3044a7):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_array(self):
        image, _, _=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='controller-array')
        spans=[(0x329a02,0x329a1a),(0x329ad0,0x329ae8),(0x562f7a,0x562f8d)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x00323C80,0x00329A07))
        for at in (0x329a08,0x329a0f,0x329a11,0x329ad6,0x329ae2,0x562f81,0x562f84,0x323c84,0x323c8a):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sequence_arrays(self):
        from tools.analyze.nif import sequence_arrays
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sequence-arrays')
        spans=[(0x314872,0x3148ec),(0x314bb6,0x314bf5),(0x560ac3,0x560acc),(0x562f7a,0x562f85)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sequence_arrays(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x311c10,0x311ca0,0x311dc0,0x2d1500])
        for at in (0x314873,0x314878,0x314881,0x314883,0x31489b,0x3148cb,0x3148eb,
                   0x314bc4,0x314bca,0x314be8,0x560acb,0x562f84,0x311c1e,0x311c28,0x311cc0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_transform_keys(self):
        from tools.analyze.nif import transform_keys, KEY_READERS
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='transform-keys')
        spans=[(0x38226b,0x382288),(0x38230e,0x38232b),(0x3823b1,0x3823ce),(0x562f7a,0x562f85)]
        spans.extend([(0x384860,0x384866),(0x384a00,0x384a1c),(0x388a45,0x388a72)])
        spans.extend((r,r+7) for r in (0x2e8ed7,0x2e97d7,0x2ea8f1,0x2eaa99))
        spans.extend((r-11 if group==1 else r,r+62 if group==1 else r+87)
                     for group,_,r,*_ in KEY_READERS)
        spans.extend((r,r+77) for r in (0x2ed010,0x2ea7c0,0x2edf60,0x2f00c0))
        spans.extend((r,r+7) for r in (0x382295,0x382338,0x3823db))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return transform_keys(im,row,original_instructions(im,starts,mapping))
        handlers=verify(image)
        self.assertEqual(len(handlers),43)
        self.assertTrue({0x2ef400,0x2ef1c0,0x2ec7a0,0x2ef7f0,0x2ef560,0x2ec4e0}<=set(handlers))
        self.assertTrue({0x2ef930,0x2ecc80,0x2ebd20}<=set(handlers))
        self.assertTrue({0x2ec090,0x2e9f80,0x2eec60,0x2ec330,0x2ebca0,0x2ee1f0,0xcd130}<=set(handlers))
        for at in (0x382272,0x382320,0x3823cd,0x562f81,0x2ec425,0x2ec429,0x2ec45b,
                   0x2ec376,0x2ec37f,0x2ea71d,0x2ef0a2,0x382298,0x2ec476,0x2ea82d,
                   0x2ed020,0x2edfa9,0x2ef196,0x2e8eda,0x2ea8f4,0x2efcd2,0x2ed031,0x2ec462,
                   0x384a03,0x388a54,0x388a70,0x2ef4f9,0x2ef445,0x2ef52e,0x2ec8d3,0x2ef836,0x2eba9a,0x2eb63a):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_palette_objects(self):
        from tools.analyze.nif import palette_objects
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='palette-objects')
        spans=[(0x3293ef,0x3293f8),(0x3044a5,0x3044f4),(0x329040,0x32904f),
               (0x329090,0x3290c9),(0x314d36,0x314d57)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return palette_objects(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x304530,0x304560])
        for at in (0x3293f4,0x3044bf,0x3044f0,0x3290a9,0x3290bb,0x3290c2,0x3290c8,0x314d3c,
                   0x314d53,0x63b2bc,0x63b2c0,0x30453c,0x304546,0x304566,0x30457d):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_updates(self):
        from tools.analyze.nif import controller_updates
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='controller-updates')
        spans=[(0x755bd,0x755d3),(0x304636,0x30463c),(0x329cd4,0x329cda)]
        spans.extend((p,p+6) for p in (0x36521b,0x3a7848,0x3aaa78,0x3aa0a8,0x374b98,
                     0x3775ea,0x38839a,0x387ebc,0x38b3f8,0x3ab508,0x3ab8e8,0x3ab7e8,0x3abac8))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return controller_updates(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3030f0,0x3294a0,0x365640,0x3a7890,0x412260,
            0x412000,0x374990,0x377070,0x388230,0x387c20,0x38b620,0x3ab5d0,0x3aa070,
            0x3ab4e0,0x3ab8c0,0x3ab7c0,0x3abaa0])
        for at in (0x755bf,0x755cb,0x755ce,0x304638,0x329cd6,0x63b214,0x63c87c,
                   0x3030fa,0x303145,0x3294aa,0x329600,0x64165c,0x3656c5,0x36581f,
                   0x412063,0x4122c3,0x3770e7,0x6440a8,0x648eb8,0x64919c,0x6494d8,0x3ab7c9,0x3abaa9):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_transform_updates(self):
        from tools.analyze.nif import transform_updates
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='transform-updates')
        spans=[(0x323c88,0x323c92),(0x375f78,0x375f7e),(0x329532,0x329550),
               (0x3295ea,0x3295fa)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return transform_updates(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x324350,0x376430])
        for at in (0x323c8a,0x375f7a,0x63d8fc,0x642444,0x329534,0x329547,0x3295f1,
                   0x32435a,0x32436f,0x32439b,0x323e17,0x324191):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_flip_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][19:26])
        self.assertEqual(len(row['types']),7)
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        spans.extend((r,r+15) for r in (0x2f08a1,0x2f05ad,0x2f070f,0x2f06f1,0x2f06e2,0x2f0580,0x38b956))
        spans.extend((r,r+20) for r in (0x5ca580,0x5cafa0,0x5cc930,0x5d0bf0,0x5cbfd0,0x5cc7b0,0x5cbc90))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x2ffad0,0x323cb0,0x35f230,0x3835c0,0x33e800,0x35e910,0x3313a0}<=set(verify(image)))
        for at in (0x2f08a2,0x323cea,0x35f266,0x5d0bf6,0x33e742,0x640ccc,0x33133f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_blend_inputs(self):
        from tools.analyze.nif import blend_inputs
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='blend-inputs')
        spans=[(0x326d55,0x326d7c),(0x562f7a,0x562f82)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return blend_inputs(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x326400])
        for at in (0x326d56,0x326d5b,0x326d61,0x326d66,0x326d6d,0x326d7b,0x562f81,0x32642f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_flip_updates(self):
        from tools.analyze.nif import flip_updates
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='flip-updates')
        spans=[(0x755c4,0x755cc),(0x2ffb08,0x2ffb0e),(0x33e740,0x33e746),
               (0x35e948,0x35e94e),(0x35f26a,0x35f270)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return flip_updates(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2ff7e0,0x33e090,0x35ebb0,0x35f110])
        for at in (0x755cb,0x2ffb0a,0x63f17c,0x640d0c,0x640dc4,0x2ff88e,0x33e0ef,
                   0x35ebcf,0x35ea33,0x35eb26):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sequence_bindings(self):
        from tools.analyze.nif import sequence_bindings
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sequence-bindings')
        spans=[(0x374b98,0x374b9e),(0x3775ea,0x3775f0),(0x36521b,0x365221),(0x3aaa78,0x3aaa7e),
               (0x2ffb08,0x2ffb0e),(0x33e740,0x33e746),(0x329cd4,0x329cda),
               (0x315070,0x31507a),(0x315107,0x31510f),(0x3151d2,0x3151da),
               (0x3151e5,0x3151f0),(0x315231,0x315250)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sequence_bindings(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0xa7af0,0x197010,0x2ff730,0x3253b0,0x3276c0,0x327720,0x327730,
                                        0x329640,0x3296c0,0x329880,0x33df80,0x33e000,0x364c10,
                                        0x364cb0,0x3650a0,0x3650d0,0x376ea0,0x376f80,0x3b4ab0,
                                        0x3bbb70,0x3ddad0,0x4121a0,0x418730])
        for at in (0x315076,0x31510e,0x3151d9,0x3151ec,0x31523e,0x31524c,0x63f1b4,
                   0x6422c8,0x6425a4,0x641684,0x648ea0,0x63add0,0x63c8a4,0x33e009,0x33e013,0x33e01f,0x5eb469):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_blend_slots(self):
        from tools.analyze.nif import blend_slots
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='blend-slots')
        spans=[(0x38b3f8,0x38b3fe),(0x312368,0x3123a1),(0x3123d2,0x3123f1),(0x35e948,0x35e94e),(0x323ce8,0x323cee)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return blend_slots(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x325be0,0x325d00,0x3265a0])
        for at in (0x312376,0x312391,0x31239a,0x3123a0,0x3123ed,0x6440e0,0x640d48,0x63d954,
                   0x325bf9,0x325c10,0x325c1c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sequence_states(self):
        from tools.analyze.nif import sequence_states
        image,_,_=pe.load()
        spans=[(0x303110,0x303120),(0x316130,0x3161a6),(0x31633a,0x316346),(0x3163d4,0x3163db)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x316400),leaders=bytearray(0x316400),
                              direct=set(),add=lambda r,*_:targets.append(r))
        def verify(im):
            sequence_states(im,graph,original_instructions(im,starts,mapping))
        for at in (0x30311c,0x316138,0x316185,0x316188,0x31618d,0x316195,0x316199,
                   0x3161a2,0x316340,0x3163d9,0x3163dc,0x3163f0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0x316334,0x3161a6,0x316255,0x3162ea,0x3161e5,0x3162a2])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_particle_stream_types(self):
        from tools.analyze.nif import TYPES,stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][26:54])
        self.assertEqual(len(set(row['types'])),28)
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        for name in row['types']:
            site,_,_,_,_,_,init,_=TYPES[name]
            spans.extend([(site,site+15),(init,init+20)])
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        expected={0x2fc960,0x330570,0x365200,0x3a7830,0x388360,0x3886f0,0x3ad440,0x3af450,
                  0x362530,0x370a40,0x3aa6a0,0x3adb20,0x384720,0x36b480,0x3a9180,0x3ae1e0,
                  0x3aa090,0x387e80,0x3ac1d0,0x363700,0x377740,0x330ad0,0x374b60,0x360ee0,
                  0x341300,0x32bff0,0x33d980,0x3a0770}
        self.assertTrue(expected<=set(verify(image)))
        for at in (0x38bc84,0x5ca346,0x330571,0x330584,0x33058a,0x36520a,0x365215,
                   0x3a7832,0x3ad46c,0x36b43f,0x3ac1e1,0x63e5d4,0x649714,
                   0x321a58,0x363711,0x363448,0x64125c,0x377778,0x3775ec,0x642534,
                   0x38bb7f,0x330b0f,0x5f93f8,0x374b9a,0x360ef4,0x640e54,
                   0x341341,0x32c02d,0x33d9cc,0x3a064a,0x6460cc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pp_lighting_property(self):
        from tools.analyze.renderer import pp_lighting_property
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='pp-lighting-property')
        spans=[(0x47d3d1,0x47d3e4),(0x47a8e6,0x47a8f2),(0x5dce10,0x5dce24)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return pp_lighting_property(im,row,original_instructions(im,starts,mapping))
        methods=verify(image)
        self.assertEqual(len(methods),41)
        self.assertEqual(methods[22],0x47e0e0)
        for at in (0x47d3d2,0x47d3da,0x47a8e8,0x47a8ed,0x47a8ef,0x5dce11,
                   0x65a3bc,0x65a418,0x65a464,0x47b681,0x65a460):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_collision_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][54:63])
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        spans.extend((r,r+15) for r in (0x2f5f9f,0x2f61d9,0x2f618b,0x32187a,
                                           0x2f0562,0x2f07f6,0x2f0814,0x32198e,0x321a75))
        spans.extend((r,r+20) for r in (0x5d3030,0x5cc510,0x5cd7a0,0x5ccc50,
                                           0x5d2b70,0x5cf870,0x5cf570,0x5d4d40,0x5ccde0))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        # The intermediate bhk base vptrs must not seed the stream.
        handlers=set(verify(image))
        self.assertTrue({0x3998f0,0x356930,0x366040,0x361ef0,0x399880,0x126e70}<=handlers)
        self.assertTrue({0x38b3c0,0x37c850,0x37a260,0x3aaa60,0x362250}<=handlers)
        self.assertTrue(handlers.isdisjoint({0x126c10,0x126c70}))
        for at in (0x2f5fa0,0x399922,0x399866,0x64585c,0x356919,0x5cc516,
                   0x36607a,0x621aa8,0x361f0a,0x640ffc,0x38b3fa,0x37c430,0x6421fc,0x3aaa7a,0x64106c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_collision_shape_buffers(self):
        from tools.analyze.nif import collision_shapes
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='collision-shapes')
        spans=[(0x32aab0,0x32aaca),(0x32aad0,0x32aaf0),(0x334750,0x334769),
               (0x3333f0,0x333413),(0x336540,0x33655b),(0x5d3030,0x5d3044),(0x5cc510,0x5cc524),
               (0x5cc630,0x5cc644),(0x5cbd80,0x5cbd94),(0x5cbde0,0x5cbdf4),
               (0x5cd7e0,0x5cd7f4),(0x5cda50,0x5cda64),(0x5d2eb0,0x5d2ec4),
               (0x5cc610,0x5cc624),(0x5d2e90,0x5d2ea4),(0x5d2e10,0x5d2e24),
               (0x5cc530,0x5cc544),(0x5d3050,0x5d3064),(0x5cbda0,0x5cbdb4),
               (0x5d2ef0,0x5d2f04),(0x5d2e70,0x5d2e84),(0x5d2fd0,0x5d2fe4),
               (0x5cd7c0,0x5cd7d4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return collision_shapes(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x158570,0x126e80,0x399cd0,0x356b40,0x32aad0,0x338130,0x35e340,
                         0x333ad0,0x337960,0x393f10,0x391ce0,0x397d20,0x366ac0}<=set(verify(image)))
        for at in (0x32aadb,0x32aae0,0x32aaef,0x399866,0x356919,0x64583c,
                   0x6458b4,0x611e20,0x611e38,0x158571,0x126e81,0x5d3036,0x32aac5,0x333412,
                   0x33655a,0x334768,0x31e99f,0x63d0d0,0x621cc8,0x6121c0,0x128331,0x621e60,0x641c30,
                   0x36e895,0x644ea8,0x3931f8,0x393207,0x6127a4,0x35ad88,0x392bd8,0x644a28,0x390ab7,
                   0x611e80,0x645958,0x157bd1,0x402b81,0x621be8,0x621c50,0x5cbda6,
                   0x6450d8,0x3941d8,0x644cb8,0x391db8,0x397619,0x397dc2,0x645730,0x621b80):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_path_sampling(self):
        from tools.analyze.nif import path_sampling
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='path-sampling')
        spans=[(0x37b99b,0x37b9d6),(0x37c2fd,0x37c319),
               *((p-11,p+62) for p in (0x2ed087,0x2ea837,0x2ee1a7,0x2f0137)),
               *((p,p+57) for p in (0x2ed010,0x2ea7c0,0x2edf60,0x2f00c0))]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return path_sampling(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2e9610,0x2e9e60,0x2e9f00,0x2ea0b0,0x2ecd10,
                                        0x2ed660,0x2ed700,0x2edb70,0x2efd60,0x4155c0])
        for at in (0x37b99d,0x37b9c8,0x37c308,0x37c315,0x2ea82d,0x2ea7eb,0x2edf77,0x2f00eb,
                   0x2e9975,0x2e9996,0x2ea7f5,0x2edf95):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_menu_events(self):
        from tools.export.refine import menu_events
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='menu-factory')
        spans=[(0x1af330,0x1af33b),(0x172660,0x172676)]
        starts=[a for a,b in sorted(spans)]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im,direct=()):
            out=[]
            graph=SimpleNamespace(sizes=bytearray(0x172950),leaders=bytearray(0x172950),
                                  direct=direct,add=lambda r,*_:out.append(r))
            menu_events(im,graph,row,original_instructions(im,starts,mapping))
            return out
        targets=verify(image)
        self.assertEqual(len(targets),34)
        self.assertIn(0x1726ba,targets)
        with self.assertRaises(ValueError):
            verify(image,[0x17266e])
        for at in (0x1af331,0x172664,0x172667,0x172669,0x17266e,0x172672,0x1728cc,0x17294f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_gameplay_actions(self):
        from tools.export.refine import gameplay_actions
        image,_,_=pe.load()
        def verify(im,direct=()):
            out=[]
            graph=SimpleNamespace(sizes=bytearray(0x196460),leaders=bytearray(0x196460),
                                  direct=direct,add=lambda r,*_:out.append(r))
            start=0x196170
            ins=original_instructions(im,[start],{pe.hx(start):dict(endRva=pe.hx(0x19618b))})
            gameplay_actions(im,graph,ins)
            return out
        self.assertEqual(verify(image),[0x1961f3,0x196227,0x19625b,0x196290,
                                        0x1962c5,0x1962fa,0x19631c,0x19618b])
        with self.assertRaises(ValueError):
            verify(image,[0x196183])
        for at in (0x196176,0x196179,0x19617a,0x19617d,0x196184,0x196440,0x19645f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_message_replies(self):
        from tools.export.refine import message_replies
        image,_,_=pe.load()
        row,options=[r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                     if r['kind']=='message-replies']
        starts=sorted(int(s,16) for s in row['messageSites'])
        lengths={0x108ff1:18,0x18d683:21}
        mapping={pe.hx(a):dict(endRva=pe.hx(a+lengths.get(a,11))) for a in starts}
        def verify(im,seed=row):
            return message_replies(im,seed,original_instructions(im,starts,mapping))
        replies=verify(image)
        self.assertEqual((len(starts),len(replies)),(37,25))
        self.assertTrue({0x19fff0,0x1a0df0,0x1c3e10,0x1c46d0}<=replies.keys())
        for at in (starts[0]+1,starts[0]+5,starts[0]+7,0x108ff1+8,0x18d683+8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        with self.assertRaises(ValueError):
            verify(image,dict(row,messageSitesSha256='0'*64))
        starts=sorted(int(s,16) for s in options['messageSites'])
        mapping={pe.hx(a):dict(endRva=pe.hx(a+11)) for a in starts}
        self.assertEqual(verify(image,options),{0x18e560:0x18f349,0x1d0260:0x1d11fa})
        with self.assertRaises(ValueError):
            verify(image,dict(options,messageSites=options['messageSites'][1:]))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_new_game_message(self):
        from tools.export.refine import new_game_message, verify_race_reply
        image,_,_=pe.load()
        spans=[(0x1a80be,0x1a80cb),(0x16d0cc,0x16d0d1),(0x1ae0bb,0x1ae0c9),
               (0x1ae1fb,0x1ae206),(0x1adbc4,0x1adbcd),(0x1ae4b6,0x1ae4cc),
               (0x1bd89f,0x1bd8a8),(0x1be080,0x1be090),(0x1be116,0x1be123),(0x1b4730,0x1b4772)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            out=[]
            new_game_message(im,SimpleNamespace(add=lambda r,*_:out.append(r)),
                             original_instructions(im,starts,mapping))
            verify_race_reply(im,original_instructions(im,starts,mapping))
            return out
        self.assertEqual(verify(image),[0x1a7940,0x1b4730])
        for at in (0x1bd8a1,0x1bd8a5,0x1be083,0x1be08b,0x1be117,0x1be119,0x1be11f,
                   0x1b4731,0x1b4736,0x1b4744,0x1b4749,0x1b4758,0x1b4764,0x1b4769,
                   0x1b476b,0x1b476d,0x1b4771,0x6be901,0x6b5a35,0x1a80bf,0x1a80c1,0x16d0cd,0x1ae0c8,0x1ae205,0x1adbc9,0x1ae4bd,0x1ae4c3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_strip_submissions(self):
        from tools.analyze.nif import strip_submissions
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='strip-submissions')
        spans=[(0x3b6bb7,0x3b6bcc),(0x3315eb,0x3315f1),(0x32c02b,0x32c031)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return strip_submissions(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x331680,0x3316c0])
        for at in (0x3b6bc5,0x3315ed,0x63e8b4,0x33168a,0x3316a7,0x3316f4,0x636d5c,0x3316fa):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_loading_forms(self):
        from tools.export.refine import loading_forms
        image,_,_=pe.load()
        spans=[(0xefba1,0xefbb1),(0xefbb1,0xefbba),(0xefc83,0xefc8d),(0x19f526,0x19f52e)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0xefd00),add=lambda r,*_:targets.append(r))
        def verify(im):
            loading_forms(im,graph,original_instructions(im,starts,mapping))
        for at in (0x19f52a,0xefba4,0xefba7,0xefbaa,0xefbad,0xefbb2,0xefbb6,0xefbbd,0xefbc7,
                   0xefbff,0xefc81,0xefc86,*range(0xefc90,0xefca8,4)):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        verify(image)
        self.assertEqual(targets,[0xefbba,0xefbc5,0xefbfc,0xefc81])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_scene_list_release(self):
        from tools.analyze.nif import scene_list_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='scene-list-release')
        spans=[(0x467040,0x46709e),(0x46709e,0x4670a7),(0x46b108,0x46b190)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return scene_list_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x46a430])
        for at in (0x467066,0x46707b,0x46709d,0x4670a6,0x46b12a,0x46b164,0x658da0,0x658db8,0x46a439,0x46a446,0x46a45d,0x46a466):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_effect_comparator(self):
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='effect-comparator')
        spans=[(0x205590,0x2055d2),(0x20563f,0x205647),(0x278790,0x27879b),(0x28b1c5,0x28b1d7)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x28ac80,0x278790))
        for at in (0x205595,0x2055bc,0x2055c5,0x2055ca,0x2055cd,0x2055d0,0x205645,0x278791,
                   0x278797,0x28b1c6,0x28b1d3,0x28ac8e,0x28ad61,0x28ad78,0x28ae48,0x28ae64,0x633400):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_candidate_array(self):
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='candidate-array')
        spans=[(0x1080,0x10b0),(0xdb846,0xdb861)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0xdaca0,0xdb846))
        for at in (0x108b,0x10a3,0x10a5,0xdb847,0xdb84c,0xdb84e,0xdb852,0xdb853,0xdb858,
                   0xdb85d,0xdaca1,0xdaca4,0xdacaa,0xdacae,0xdacaf):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_equipment_types(self):
        from tools.export.refine import equipment_types
        image,_,_=pe.load()
        spans=[(0x88427,0x88430),(0x10f8e0,0x10f91c),(0x10fb05,0x10fb0c)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x10fc00),add=lambda r,*_:targets.append(r))
        def verify(im):
            equipment_types(im,graph,original_instructions(im,starts,mapping))
        for at in (0x88428,0x10f8ff,0x10f902,0x10f905,0x10f908,0x10f90f,0x10f914,0x10f918,
                   0x10f921,0x10f95d,0x10fa32,0x10fa68,0x10faf1,0x10fb04,0x10fb09,
                   0x10fb1c,0x10fb24,0x10fb32,0x5ec940,0x6b23bc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        verify(image)
        self.assertEqual(targets,[0x10fa63,0x10fa2d,0x10faee,0x10f958,0x10f91c,0x10fb03])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_mesh_variants(self):
        from tools.export.refine import mesh_variants
        image,_,_=pe.load()
        spans=[(0x14ac90,0x14ad32),(0x14ae06,0x14ae7d),(0x14b0a1,0x14b0ad)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x14b500),known={0x14b0a1},leaders=bytearray(0x14b500),
                              add=lambda r,*_:targets.append(r))
        def verify(im):
            mesh_variants(im,graph,original_instructions(im,starts,mapping))
        for at in (0x14acab,0x14ae2b,0x14ae34,0x14ae36,0x14ae58,0x14ae68,0x14ae6b,0x14ae6e,
                   0x14ae79,0x14ae87,0x14aeb9,0x14aebe,0x14b0a6,0x14b484,0x14b490,0x14b49c,0x5f40b8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        verify(image)
        self.assertEqual(targets,[0x14b0a1,0x14ae7d,0x14aebd])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_skin_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        row=dict(row,types=row['types'][63:66])
        self.assertEqual(row['types'],['NiSkinInstance','NiSkinData','NiSkinPartition'])
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92),
               (0x38bb03,0x38bb30),(0x5cd820,0x5cd834),(0x5cd840,0x5cd854),(0x5cd860,0x5cd874)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x367ee0,0x36ad80,0x368860,0x367c70,0x36af80,0x369bb0,0x368050}<=set(verify(image)))
        for at in (0x38bb04,0x38bb13,0x38bb22,0x367ef9,0x36adb6,0x36889c,
                   0x6249b8,0x64189c,0x641804,0x5cd826,0x5cd846,0x5cd866):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shape_entries(self):
        from tools.analyze.nif import shape_entries
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shape-entries')
        spans=[(0x33db40,0x33db86),(0x33db92,0x33dba4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return shape_entries(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x33d740])
        for at in (0x33db4b,0x33db4e,0x33db57,0x33db71,0x33db77,0x33db7d,0x33db80,0x33db9e,0x33d742,0x33d749,0x33d74e):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_skin_parts(self):
        from tools.analyze.nif import skin_parts
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='skin-parts')
        spans=[(0x369c18,0x369c43),(0x36a958,0x36a974),(0x562f7a,0x562f8d)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return skin_parts(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3685a0,0x3685d0,0x368800])
        for at in (0x562f81,0x369c19,0x369c1e,0x369c27,0x369c40,0x36a95e,0x36a969,0x3685a6,0x3685bf,0x3685e7,0x368812,0x6417e4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_triangle_clones(self):
        from tools.analyze.nif import triangle_clones
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='triangle-clones')
        spans=[(0x2f13b5,0x2f13d7),(0x32c02b,0x32c031),(0x3315eb,0x3315f1),(0x341e58,0x341e66),(0x3718f0,0x3718f5)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return triangle_clones(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x32c180,0x331700])
        for at in (0x2f13c8,0x2f13d6,0x3718f1,0x341e62,0x63e118,0x63e868,0x32c199,0x32c1c2,0x33173c,0x33175b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_property_clones(self):
        from tools.analyze.nif import property_clones
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='property-clones')
        spans=[(0x2f11c0,0x2f11ef),(0x2ffd6b,0x2ffd71),(0x2fa176,0x2fa17c),(0x2fc25b,0x2fc261),(0x2fc99b,0x2fc9a1),(0x32cf5d,0x32cf63),(0x330b0d,0x330b13)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return property_clones(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2fc000,0x2fc190,0x2fc8d0,0x2ffff0,0x32ce80,0x330a10])
        for at in (0x2f11d8,0x2f11e9,0x2ffd6d,0x63ae38,0x2fc038,0x2fc1d2,0x2fc934,0x30003f,0x32cef8,0x330ac5):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_stream_registration(self):
        from tools.analyze.nif import TYPES,stream_registration
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-registration')
        spans=[(0x30dbf0,0x30dc1d)]+[(v[5],v[5]+6) for v in TYPES.values()]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_registration(im,row,original_instructions(im,starts,mapping))
        result=verify(image)
        self.assertEqual(len(result),45)
        self.assertTrue({0x3864f0,0x32ab40,0x3ad490,0x2f9d50,0x35e980}<=set(result))
        for at in (0x30dbf5,0x30dc08,0x30dc0b,0x30dc0e,0x30dc19,0x63f05c,0x3ad491,
                   0x3b3ca1,0x63a6b4,0x331966):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_memory_io(self):
        from tools.analyze.nif import memory_io
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='memory-io')
        spans=[(0x30eaf0,0x30eb16),(0x30c580,0x30c5bf),(0x411150,0x41117a)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return memory_io(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x411070,0x411090])
        for at in (0x30eafa,0x30eb02,0x30c5a6,0x411157,0x411173,0x41107f,0x41109f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_stream_writers(self):
        from tools.analyze.nif import TYPES,stream_writers
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-writers')
        spans=[(0x30ffd0,0x31003d)]+[(v[5],v[5]+6) for v in TYPES.values()]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_writers(im,row,original_instructions(im,starts,mapping))
        from tools.analyze.evidence import word
        tables=[word(image.data,v[5]+2)-pe.BASE for v in TYPES.values()]
        expected={word(image.data,t+40)-pe.BASE for t in tables}
        self.assertEqual(verify(image),sorted(expected))
        for at in (0x30ffd8,0x30fff7,0x310003,0x31000f,0x31001a,0x63f060,0x63ae48,0x641810,0x601d94):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_stream_indices(self):
        from tools.analyze.nif import stream_indices
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-indices')
        spans=[(0x30fd70,0x30fe12),(0x2e3b90,0x2e3c16),(0x30ff9e,0x30ffaf),(0x30e090,0x30e103),(0x460f15,0x460f1d)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_indices(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x30e050,0x30e140])
        for at in (0x30fd8f,0x30fdc7,0x30fe0e,0x2e3bdc,0x30e0f0,0x460f1c,0x63c5b4,0x63c444,0x30e1b9,0x30e05e):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_triangle_indices(self):
        from tools.analyze.nif import triangle_indices
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='triangle-indices')
        spans=[(0x45017f,0x4501b1),(0x33d9ca,0x33d9d0),(0x331964,0x33196a)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return triangle_indices(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x331860,0x33d910])
        for at in (0x450185,0x45019e,0x4501a1,0x63f098,0x63e938,0x33d91a,0x33d92e,0x33189c,0x3318a5,0x3318aa):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_face_arrays(self):
        from tools.analyze.nif import face_arrays
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='face-arrays')
        spans=[(0x560a9e,0x560ace),(0x14636d,0x1463d8)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return face_arrays(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x146280,0x146310,0x146340])
        for at in (0x560acb,0x14636e,0x146390,0x1463ac,0x1463c9,0x1462a8,0x1462ce,0x14631c,0x146337,0x146346):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_byte_vectors(self):
        from tools.analyze.nif import byte_vectors
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='byte-vectors')
        spans=[(0x14c799,0x14c7ce),(0x558930,0x55898b),(0x5639ca,0x563a18)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return byte_vectors(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x14c2c0])
        for at in (0x14c7b0,0x14c7b5,0x558977,0x5639f1,0x5639fa,0x14c2e1,0x14c316,0x14c33c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_fallback_textures(self):
        from tools.analyze.nif import fallback_textures
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='fallback-textures')
        spans=[(0x2f2e90,0x2f2eba),]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return fallback_textures(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2f2a60])
        for at in (0x2f2e96,0x2f2e9c,0x2f2ea2,0x2f2ea5,0x2f2eaa,0x2f2eb5,0x2f2a67,0x2f2a70,0x2f2a7d,0x2f2a8b,0x2f2a97,0x2f2e1c,0x2f2e2c,0x2f2df3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_fmod_handlers(self):
        from tools.analyze.crt import fmod_handlers
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='fmod-handlers')
        spans=[(0x56133a,0x561344),(0x569a20,0x569a4f),(0x569d07,0x569d93)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return fmod_handlers(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x561344,0x569da4,0x569ddd,0x569ddf,0x569e07,0x569e46])
        for at in (0x56133b,0x569a3c,0x569d30,0x569d35,0x569d53,0x569d6d,0x569d79,0x569d7e,0x569d90,0x6d3431,0x6d3cb4,0x6d3440,0x6d3450,0x6d347c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_inventory_sort(self):
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='inventory-sort')
        spans=[(0xe49d0,0xe49e3),(0xe4ce6,0xe4d00),(0x19cfdb,0x19cfe9)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x19c3e0,0x19cfdb))
        for at in (0xe49db,0xe4cf5,0x19cfdc,0x19cfe3,0x19cfe5,0x19c3f1,0x19c403,0x19c41f,
                   0x19c430,0x19c433,0x19c440,0x19c47f,0x19c4d3):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_list_comparators(self):
        from tools.export.refine import list_comparators
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='list-comparators')
        spans=[(0xe49d0,0xe49e3),(0xe4ce6,0xe4d00),(0x1a4a35,0x1a4a48),(0x10a2ee,0x10a2f8),(0x20b333,0x20b33f),(0x20b39e,0x20b3a8),(0x2645b4,0x2645c0),(0x26476e,0x26477a),(0x264a87,0x264a93)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return list_comparators(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x1a4010,0x202a40,0x25e270])
        for at in (0xe49db,0x1a4a36,0x1a4a44,0x1a4063,0x628fd4,0x1a4294,0x10a2ef,0x20b33b,0x202a50,0x2645b5,0x264776,0x264a88,0x25e27e,0x25e293):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cube_decoder_and_hresult_tables(self):
        from tools.analyze.renderer import cube_pixels, d3d_errors
        image,_,_=pe.load()
        seeds=json.loads((pe.CONFIG/'post-window.json').read_text())
        spans=[(0x2d854f,0x2d8564),(0x2d8588,0x2d85a0),
               (0x3b7bab,0x3b7bd6),(0x3b7ce1,0x3b7d08)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        for kind,check,changes,count in [
                ('cube-pixels',cube_pixels,[0x3b7bad,0x3b7bc3,0x3b7bd2,0x3b7cec,0x3b7cf5,0x3b7cff],4),
                ('d3d-errors',d3d_errors,[0x2d8556,0x2d855e,0x2d8589,0x2d858f,0x2d8595,0x2d859c,
                                         0x2d85e8,0x2d8624,0x2d862c,0x2d8677],16)]:
            row=next(r for r in seeds if r['kind']==kind)
            def verify(im):
                return check(im,row,original_instructions(im,starts,mapping))
            self.assertEqual(len(set(verify(image))),count)
            for at in changes:
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_triangle_ray(self):
        from tools.analyze.havok import triangle_ray
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='triangle-ray')
        spans=[(0x395d97,0x395db2),(0x4064b0,0x4064dc)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return triangle_ray(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x4071c0])
        for at in (0x395dac,0x4064ba,0x4064d6,0x4064d9,0x645518,0x64551c,0x660f94,
                   0x4071cb,0x407243,0x40726e,0x407278,0x407291,0x4072a5):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_geometry_release(self):
        from tools.analyze.nif import geometry_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='geometry-release')
        spans=[(0x3455c0,0x3455e0),(0x345812,0x345835)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return geometry_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3455a0])
        for at in (0x3455c1,0x3455d2,0x3455de,0x345814,0x34582e,0x345831,0x63f8a4,
                   0x3455a7,0x3455aa,0x3455b1,0x3455b4,0x3455ba):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_simplex_pairs(self):
        from tools.analyze.havok import simplex_pairs
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='simplex-pairs')
        spans=[(0x42f5d2,0x42f60d),(0x42f610,0x42f61e),(0x42f9ca,0x42f9d6)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return simplex_pairs(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x42fe80,0x42fc90,0x42f761,0x42f71c,0x42fda1,0x42f66f,0x42f61e,0x42f8c5,0x42f63d,0x42f894])
        for at in (0x42f5ee,0x42f5f3,0x42f5f6,0x42f5fa,0x42f606,0x42f60c,0x42f613,
                   0x42f61a,0x430300,0x430328,0x43032c,0x430344):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sequence_poses(self):
        from tools.analyze.nif import sequence_poses
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='sequence-poses')
        spans=[(0x315853,0x31588a),(0x2ffb08,0x2ffb0e),(0x329cd4,0x329cda),(0x374b98,0x374b9e),
               (0x3775ea,0x3775f0),(0x36521b,0x365221),(0x3aaa78,0x3aaa7e),(0x33e740,0x33e746)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sequence_poses(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2ff110,0x3297b0,0x364c60,0x3bbb00,0x3dda60,0x412170])
        for at in (0x31585a,0x315868,0x315879,0x315886,0x2ffb0a,0x63adc8,0x63c8b8,
                   0x6422c0,0x2ff12b,0x2ff139,0x2ff176,0x2ff1ae):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pose_values(self):
        from tools.analyze.nif import pose_values
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='pose-values')
        spans=[(0x3dda60,0x3ddaa9),(0x3bbb00,0x3bbb49),(0x412170,0x412196)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return pose_values(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x33dfe0,0x374910,0x377270,0x3aaa50])
        for at in (0x3dda80,0x3ddaa5,0x3bbb20,0x3bbb45,0x412179,0x412192,0x6422d8,
                   0x6425c0,0x63f1d0,0x648eb4,0x377338,0x377348):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pose_counts(self):
        from tools.analyze.nif import pose_counts
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='pose-counts')
        spans=[(0x315841,0x315874)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return pose_counts(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x329610,0x37af90,0x387f50])
        for at in (0x315849,0x31584e,0x31586c,0x31586f,0x315873,0x63c89c,0x64167c,
                   0x63adac,0x329613,0x37af93,0x387f52):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_probe_origins(self):
        from tools.analyze.havok import probe_origins
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='probe-origins')
        spans=[(0x270f33,0x270f5c),(0x271144,0x27115a),(0x271277,0x271281)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return probe_origins(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x270f5c,0x270f6d,0x270f84,0x270ff3,0x271062,0x2710ce])
        for at in (0x270f37,0x270f49,0x270f4f,0x270f57,0x271150,0x271159,0x27127a,
                   0x27127d,0x2715f4,0x271608,0x5eb534):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_bounds(self):
        from tools.analyze.havok import controller_bounds
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='controller-bounds')
        spans=[(0x353540,0x35356b),(0x3a657e,0x3a6584)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return controller_bounds(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3a6400])
        for at in (0x353549,0x353552,0x35355f,0x353566,0x3a6581,0x648518,0x5eb534,
                   0x3a640c,0x3a6417,0x3a6436,0x3a6441,0x3a6446):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_triangle_support(self):
        from tools.analyze.havok import triangle_support
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='triangle-support')
        spans=[(0x395daa,0x395db0),(0x42ff21,0x42ff39)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return triangle_support(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x406b00])
        for at in (0x395dac,0x42ff24,0x42ff36,0x645528,0x64552c,0x406b0c,0x406b17,
                   0x406b77,0x406b7f,0x406b8a,0x406b9a,0x406bab,0x406bb6):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_box_ray(self):
        from tools.analyze.havok import box_ray
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='box-ray')
        spans=[(0x39f3d9,0x39f3df),(0x4064d4,0x4064da)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return box_ray(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x39f590])
        for at in (0x39f3db,0x4064d6,0x645f94,0x645f98,0x39f5e0,0x39f5e4,0x39f644,
                   0x39f656,0x39f749,0x39f75a,0x39f795,0x39f79d,0x39f81e,0x39f824):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_contact_directions(self):
        from tools.analyze.havok import contact_directions
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='contact-directions')
        spans=[(0x31e379,0x31e37d),(0x31e4be,0x31e4d8)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return contact_directions(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x31e4d8,0x31e4e2,0x31e4f3])
        for at in (0x31e4c0,0x31e4c3,0x31e4c4,0x31e4cf,0x31e4d3,0x31e890,0x31e894,
                   0x31e898,0x31e89c,0x31e8a2,0x31e8a8,0x31e4db,0x31e4ed,0x31e4f5,
                   0x31e523,0x31e57a):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_actor_pair_selector(self):
        from tools.analyze.cells import actor_pair_selector
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='actor-pair-selector')
        spans=[(0x6f94b,0x6f95e),(0x6f964,0x6f991),(0x6f9a1,0x6f9a7)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return actor_pair_selector(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x6f991,0x6f998])
        for at in (0x6f94c,0x6f95a,0x6f96e,0x6f972,0x6f978,0x6f980,0x6f985,
                   0x6f98d,0x70174,0x70178,0x7017c,0x70180,0x6b4258,0x6b4264,
                   0x6f992,0x6f999,0x6f9a0):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_simplex_size(self):
        from tools.analyze.havok import simplex_size
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='simplex-size')
        spans=[(0x445370,0x445399),(0x4458b6,0x4458cd)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return simplex_size(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x445399,0x445457,0x4454e2,0x44552c,0x44556e])
        for at in (0x44537f,0x445388,0x445389,0x445391,0x445395,0x4458bd,0x4458d0,
                   0x4458d4,0x4458d8,0x4458dc,0x4458e0,0x44539b,0x44543b,0x445444,
                   0x445456):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_save_file_mode(self):
        from tools.analyze.cells import save_file_mode
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='save-file-mode')
        spans=[(0x5bf2b,0x5bf32),(0x5bf5a,0x5bf68),(0x5bfc3,0x5bfc7),(0x5c198,0x5c1b1),(0x5c317,0x5c319)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return save_file_mode(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x5c1b1,0x5c2b4,0x5c30c])
        for at in (0x5bf2e,0x5bf5c,0x5bfc5,0x5c19b,0x5c1ac,0x5c340,0x5c344,
                   0x5c348,0x5c34c,0x5c29e,0x5c2dc,0x5c316,0x5f6b68,0x5f6b74):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_save_header(self):
        from tools.analyze.cells import save_header
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='save-header')
        spans=[(0x5fc00,0x5fc16),(0x2f1ac,0x2f1c0),(0x2eb3f,0x2eb4e)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return save_header(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2eb70])
        for at in (0x5fc01,0x5fc03,0x5fc12,0x5fc15,0x2f1bb,0x2eb40,0x2eb47,
                   0x5f21a8,0x5f4bdd,0x2eb73,0x2eb82,0x2eb83):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_save_depth(self):
        from tools.analyze.nif import save_depth
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='save-depth')
        spans=[(0x302cdb,0x302d3f),(0x2cd209,0x2cd23c),(0x5ca610,0x5ca625)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return save_depth(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x302c70,0x302db0,0x372c60])
        for at in (0x302cde,0x302d06,0x302d32,0x2cd20b,0x2cd211,0x63b050,0x63b054,
                   0x63b0a4,0x636d0c,0x63b0a8,0x372c62,0x372c68,0x372c7d,0x372c8c):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_additional_depth(self):
        from tools.analyze.nif import additional_depth
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='additional-depth')
        spans=[(0x2d2a52,0x2d2a61),(0x2c94d3,0x2c950e),(0x5c8070,0x5c8085)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return additional_depth(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2d21e0,0x2d23f0,0x2d2ae0,0x2d2f00])
        for at in (0x2d2a5a,0x2c94d9,0x2c94e1,0x2c950d,0x5c8071,0x637758,0x637768,
                   0x637788,0x637790,0x637794,0x637798,0x2d2ae1):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_preview_release(self):
        from tools.analyze.nif import preview_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='preview-release')
        spans=[(0x118b9,0x118e7),(0x47aaf9,0x47ab31)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return preview_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x47b000])
        for at in (0x118c2,0x118e6,0x47ab04,0x47ab12,0x65a3b4,0x47b004,0x47ada3,
                   0x47adb3,0x47ade2,0x47ae35):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_texture_buffer_release(self):
        from tools.analyze.nif import texture_buffer_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='texture-buffer-release')
        spans=[(0x372bfa,0x372c10),(0x2d24dd,0x2d250b),(0x5c8010,0x5c8024)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return texture_buffer_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2d2490,0x2d2690])
        for at in (0x372c0f,0x2d24e8,0x2d24ff,0x2d250a,0x637610,0x63764c,0x2d2435,
                   0x2d26c6,0x5c801b):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_rendered_texture_release(self):
        from tools.analyze.nif import rendered_texture_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='rendered-texture-release')
        spans=[(0x2de4e0,0x2de4f9),(0x2c62e6,0x2c62ff),(0x2c6317,0x2c6328),(0x2c61f8,0x2c6237),(0x2cd270,0x2cd28d),(0x2d8740,0x2d875b)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return rendered_texture_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2c63d0])
        for at in (0x2de4e5,0x2de4f8,0x2c62e8,0x2c631c,0x2c6200,0x2c6228,0x636210,
                   0x636d70,0x2cd284,0x2d875a,0x2c63e9,0x2c63fd,0x2c640c,0x2c6413,
                   0x2c641b):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_save_extra_data(self):
        from tools.analyze.cells import save_extra_data
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='save-extra-data')
        spans=[(0x21ce1,0x21cff),(0x2231c,0x2235d)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return save_extra_data(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x21cff,0x21d09,0x21d0e,0x21d11,0x21d1b,0x21d20,0x21d2e,0x21de7,0x21df4,0x21dfc,0x21e07,0x21e12,0x21e46,0x21e57,0x21eb5,0x21ef7,0x21f38,0x21f57,0x21f8d,0x21fa1,0x21fe1,0x22013,0x22024,0x2204c,0x22087,0x22096,0x220af,0x2210e,0x22149,0x22151,0x2235d,0x22393,0x223c0,0x223ed,0x2241a,0x2244d,0x2247a,0x224d4,0x22507,0x2253c,0x22570,0x225b1,0x225ef,0x2261f,0x22639,0x22687,0x226d4,0x227c1,0x22833,0x22889,0x2289a,0x228a6,0x22943,0x229cb,0x22a5a,0x22b25,0x22b9b,0x22bda,0x22c3a,0x22cab,0x22d01,0x22d6e,0x22db4,0x22e23,0x22e6d,0x22f5d,0x23013,0x2305d,0x2309e,0x230cb,0x23105,0x2312a,0x2315c])
        for at in (0x21ce7,0x21cea,0x21ceb,0x21cf4,0x21cfb,0x221b0,0x22225,
                   0x2226f,0x22343,0x22344,0x22349,0x22352,0x22359,0x2325c,
                   0x23305,0x2334f):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_save_collision_visitor(self):
        from tools.analyze.nif import save_collision_visitor
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='save-collision-visitor')
        spans=[(0xd5631,0xd5661),(0x2f568d,0x2f56cb),(0x2f56fe,0x2f5706)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return save_collision_visitor(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0xd0850])
        for at in (0xd5641,0xd5654,0xd565d,0x2f56c7,0x2f56fe,0xd0874,0xd08a0,
                   0x5f931c,0xd08ba,0xd08fe,0xd0926):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_collision_visitor_batch(self):
        from tools.analyze.nif import collision_visitor_batch
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='collision-visitor-batch')
        spans=[(0x2f56bb,0x2f56cb),(0x2f56fe,0x2f5706),(0x799c0,0x799d4),(0x79ade,0x79af2),(0x79c0a,0x79c1e),(0xd56f7,0xd5718),(0xd588a,0xd58af),(0xd815e,0xd816e)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return collision_visitor_batch(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x798e0,0x799e0,0x79b10,0xd0930,0xd0a90,0xd0cb0])
        for at in (0x2f56c7,0x2f56fe,0x799c5,0x79ae3,0x79c0f,0xd56f8,0xd5705,
                   0xd5714,0xd5894,0xd58a8,0xd815f,0xd816a):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_masked_counters(self):
        from tools.export.refine import masked_counters
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='masked-counters')
        def verify(im):
            ins=original_instructions(im,[0x2f6685],{pe.hx(0x2f6685):dict(endRva=pe.hx(0x2f66a5))})
            return masked_counters(im,row,ins)
        self.assertEqual(verify(image),[0x2f66a5,0x2f66e6,0x2f6700,0x2f672b])
        for at in (0x2f6687,0x2f668a,0x2f668d,0x2f6690,0x2f6692,0x2f669a,0x2f66a1,
                   0x2f6950,0x2f6958,0x2f6960,0x2f6964,0x2f696a,0x2f696d):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_actor_transition(self):
        from tools.export.refine import actor_transition
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='actor-transition')
        def verify(im):
            ins=original_instructions(im,[0x1e6643],{pe.hx(0x1e6643):dict(endRva=pe.hx(0x1e6666))})
            return actor_transition(im,row,ins)
        self.assertEqual(verify(image)[6],0x1e6666)
        for at in (0x1e6646,0x1e6649,0x1e664c,0x1e6651,0x1e6653,0x1e665b,0x1e6662,
                   0x1e7050,0x1e7068,0x1e707c,0x1e7080,0x1e708e,0x1e7097):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cube_shader_modes(self):
        from tools.analyze.renderer import cube_shader_modes
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='cube-shader-modes')
        def verify(im):
            ins=original_instructions(im,[0x4a08f0],{pe.hx(0x4a08f0):dict(endRva=pe.hx(0x4a0957))})
            return cube_shader_modes(im,row,ins)
        self.assertEqual(verify(image),[0x4a0957,0x4a0988,0x4a09b6,0x4a09fe,0x4a0af8])
        for at in (0x65c8f4,0x4a092a,0x4a093c,0x4a093f,0x4a0945,0x4a0949,0x4a094b,
                   0x4a0953,0x4a0c60,0x4a0c68,0x4a0c70):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_billboard_modes(self):
        from tools.analyze.renderer import billboard_modes
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='billboard-modes')
        def verify(im):
            ins=original_instructions(im,[0x340b13],{pe.hx(0x340b13):dict(endRva=pe.hx(0x340b4f))})
            return billboard_modes(im,row,ins)
        self.assertEqual(verify(image),[0x340b4f,0x340e32,0x340f27,0x3410a9])
        for at in (0x340b19,0x340b2e,0x340b31,0x340b33,0x340b38,0x340b40,
                   0x340b43,0x340b4b,0x3411c0,0x3411cc,0x3411d4):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cube_faces(self):
        from tools.analyze.renderer import cube_faces,render_warning,buffer_release
        image,_,_=pe.load()
        rows={r['kind']:r for r in json.loads((pe.CONFIG/'post-window.json').read_text())}
        spans=[(0x4bdd69,0x4bdd82),(0x4bddfe,0x4bde05),(0x4bdf8d,0x4bdf9d),
               (0xe4b8,0xe4c2),(0x46c3b7,0x46c3cb),(0x2d1500,0x2d1523),
               (0x372b90,0x372bad),(0x5cdd40,0x5cdd55)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            ins=original_instructions(im,starts,mapping)
            cube_faces(im,rows['cube-faces'],ins)
            return (render_warning(im,rows['render-warning'],ins),
                    buffer_release(im,rows['buffer-release'],ins))
        self.assertEqual(verify(image),([0x4960],[0x372e50,0x372bb0]))
        for at in (0x4bdd74,0x4bdd77,0x4bdd7e,0x4bdf8f,0x4bdf99,0x4be324,0x4be338,0x4be34c,
                   0xe4be,0x46c3b8,0x46c3c2,0x658e24,0x2d1509,0x2d151c,0x372ba2,0x642050,
                   0x642054,0x372be1,0x372e54):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_cube_camera(self):
        from tools.analyze.renderer import cube_camera,cube_camera_modes
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='cube-camera')
        spans=[(0x2ddfd9,0x2de001),(0x2de0f0,0x2de14d),(0x464df7,0x464e0c),
               (0x4bd3ab,0x4bd3ca),(0x4be555,0x4be567),(0x4be57c,0x4be5e0),
               (0x5dd530,0x5dd545)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            ins=original_instructions(im,starts,mapping)
            return cube_camera(im,row,ins),cube_camera_modes(im,ins)
        self.assertEqual(verify(image),([0x2de0f0,0x4bd4e0,0x4be510],[0x4be567,0x4be570]))
        for at in (0x2ddfdb,0x2ddfed,0x2ddffc,0x2de133,0x2de140,0x2de14b,
                   0x464df9,0x464e08,0x4bd3b2,0x4bd3c6,0x4be557,0x4be55d,0x4be563,
                   0x4be5ad,0x4be5d8,0x4be5e0,0x4be5ec,0x65e32c,0x65e2ac,0x6384f0):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_rendered_cube(self):
        from tools.analyze.renderer import rendered_cube
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='rendered-cube')
        spans=[(0x2c60c9,0x2c60df),(0x2ddee9,0x2ddef7),(0x2ddf43,0x2ddf6c),
               (0x371cf2,0x371d1a),(0x5cdc80,0x5cdc95)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return rendered_cube(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x371cb0,0x371cc0,0x371d40,0x371d50])
        for at in (0x2c60db,0x2ddef0,0x2ddef3,0x2ddf58,0x2ddf6b,0x371cfd,0x371d02,
                   0x371d11,0x5cdc81,0x5cdc86,0x641f40,0x641f8c,0x641f90,
                   0x371cb2,0x371cc8,0x371d41,0x371d54,0x371d93,0x371da6):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_transform_range(self):
        from tools.analyze.nif import transform_range
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='transform-range')
        spans=[(0x3283ee,0x32843f),(0x375f78,0x375f7e),(0x385b23,0x385b29),(0x3863df,0x3863e5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return transform_range(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x376190,0x3ded50])
        for at in (0x3283f3,0x3283f8,0x3283fe,0x328415,0x328423,0x328430,0x32843e,0x375f7a,
                   0x642444,0x642478,0x3761ba,0x3761c7,0x376211,0x376225,0x3762d6,0x376311,0x37633c,
                   0x385b25,0x3863e1,0x6437ec,0x643820,0x6439a0,0x63a9dc,0x3ded68,0x3ded8f,0x3ded99):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_spline_transform(self):
        from tools.analyze.nif import spline_transform
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='spline-transform')
        spans=[(0x323e00,0x323e18),(0x32417a,0x324192),(0x385b23,0x385b29),(0x37c42e,0x37c434)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return spline_transform(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x37c4e0,0x385b70])
        for at in (0x37c430,0x642a2c,0x37c4f5,0x37c569,0x37c5bb,0x37c68f,
                   0x323e17,0x324191,0x385b25,0x6437ec,0x385b7c,0x385bf4,0x385bfc,0x385c20,0x385c6c,0x385cc6):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_spline_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        names=['NiBSplineCompTransformInterpolator','NiBSplineData','NiBSplineBasisData',
               'NiBSplineCompFloatInterpolator']
        self.assertEqual(row['types'][66:70],names)
        spans=[(0x2f05fb,0x2f0619),(0x2f063a,0x2f0649),(0x2f0658,0x2f0667),(0x30da60,0x30da75),
               (0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),(0x30f734,0x30f740),(0x30f9ad,0x30f9c2),
               (0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92),(0x5d1670,0x5d1684),(0x5d1970,0x5d1984),
               (0x5d1df0,0x5d1e04),(0x5d1f70,0x5d1f84)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,dict(row,types=names),original_instructions(im,starts,mapping))
        self.assertTrue({0x385de0,0x387280,0x3879c0,0x385e50,0x387690,0x387a90,0x3863a0,0x386410}<=set(verify(image)))
        for at in (0x2f05fc,0x2f060b,0x2f0659,0x385df7,0x3872b5,0x3879fc,0x6437bc,
                   0x643b8c,0x643c14,0x5d1676,0x5d1df6,0x5d1f76,0x2f063b,0x3863e1,0x64393c,0x5d1976):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_spline_float(self):
        from tools.analyze.nif import spline_float
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='spline-float')
        spans=[(0x35ea31,0x35ea34),(0x35eb24,0x35eb27),(0x3863df,0x3863e5)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return spline_float(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x386290])
        for at in (0x35ea33,0x35eb26,0x3863e1,0x64397c,0x386299,0x3862b6,0x3862d9,0x3862e6,0x3862fe):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_rigid_stream_types(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        names=['bhkCapsuleShape','bhkListShape','bhkRigidBody','bhkCollisionObject']
        names+=['bhkBoxShape','bhkRigidBodyT','bhkPrismaticConstraint']
        self.assertEqual(row['types'][70:77],names)
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        spans.extend((r,r+15) for r in (0x2f6056,0x2f6068,0x2f61b8,0x2f616d,0x2f61c7,0x2f60b3))
        spans.append((0x2f5f6d,0x2f5f81))
        spans.extend((r,r+20) for r in (0x5cc630,0x5cbd80,0x5cbde0,0x5cb8f0,0x5cd7e0,0x5cda50,0x5d2eb0))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,dict(row,types=names),original_instructions(im,starts,mapping))
        entries=set(verify(image))
        self.assertTrue({0x35e000,0x333280,0x336280,0x32d440,0x35e240,0x3333f0,0x336540,0x32d3f0,
                         0x366c10,0x36ee60,0x392d10,0x332d40}<=entries)
        self.assertTrue(entries.isdisjoint({0x126c10,0x126c70}))
        for at in (0x2f6057,0x3332b6,0x3362b2,0x32d47a,0x621c70,0x63d04c,0x612170,0x6120e0,0x5cbde6,
                   0x2f5f78,0x2f5f7d,0x366b96,0x36ee7a,0x36ee8b,0x36ee97,0x36eeb1,0x392d5f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        for store,base in [(0x35df14,0xa11bec),(0x3332e0,0xa3cf90),(0x336236,0xa11ef4)]:
            data=bytearray(image.data)
            data[store+2:store+6]=base.to_bytes(4,'little')
            with self.assertRaisesRegex(ValueError,'object methods'):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_list_children(self):
        from tools.analyze.nif import list_children
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='list-children')
        spans=[(0x33355d,0x333581),(0x333581,0x3335c3),(0x3b6090,0x3b60bf),(0x3b5f40,0x3b5f52)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return list_children(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x3b5e30,0x3b5ff0,0x402360,0x3b5e80,0x4076d0,0x4073e0,0x4077e0,0x1300c0,0x418730,0x3b5f00,0x3b5f20,0x3b5f30]))
        for at in (0x33355e,0x33357d,0x3335bd,0x3b60a0,0x64b0d0,0x64b0dc,0x3b5f06,0x3b5f0b,0x3b5f28,0x3b5f3a,0x3b5f4e):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_capsule_methods(self):
        from tools.analyze.nif import capsule_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='capsule-methods')
        spans=[(0x35e1b0,0x35e213),(0x3d9e80,0x3d9ec1)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return capsule_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x4427e0,0x3d9e40,0x402b80,0x3da890,0x406450,0x3da230,0x4064b0,
                                       0x3d9e20,0x3d9f60,0x3d9ed0,0x4065a0,0x3d9f50,0x400fa0]))
        for at in (0x35e1d5,0x35e1fd,0x3d9ea0,0x3d9eba,0x64c078,0x64c094,0x64c0bc,0x402b81,0x400fa1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_motion_methods(self):
        from tools.analyze.havok import motion_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='motion-methods')
        spans=[(0x351086,0x3510cb)]
        spans.extend((a,a+5) for a in (0x35102b,0x350f72,0x351081,0x351056,0x350fa0,0x350f44))
        spans.extend((a,a+6) for a in (0x350ec4,0x350ee4,0x3d0aa4,0x3d0bb8,0x3d11a4,0x3d1789))
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return motion_methods(im,row,original_instructions(im,starts,mapping))
        methods=verify(image)
        self.assertEqual(len(methods),57)
        self.assertTrue({0x3d17c0,0x3cfd80,0x32b130,0x32b0b0,0x3d14d0}<=set(methods))
        for at in (0x351088,0x351094,0x3510a0,0x3510ac,0x350f45,0x3d178b,0x3d11a6,
                   0x6406e0,0x640748,0x64bbc0,0x64bc20,0x64bce0,0x64bd58,0x64bd9c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_convex_methods(self):
        from tools.analyze.havok import convex_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='convex-methods')
        spans=[(0x351230,0x35124a),(0x4093a0,0x4093c2)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return convex_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x409370,0x4092f0,0x402580,0x4092c0,0x406450,0x408be0,0x4064b0,
                                       0x408830,0x409150,0x408880,0x408a50,0x408850,0x1fcd30]))
        for at in (0x351249,0x4093b2,0x4093be,0x64f140,0x64f170,0x4092fe,0x4092ca,0x4092d3,0x4092de,0x40892f,0x408a18,0x408a41):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_bound_and_bone_stream(self):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        names=['BSBound','NiBSBoneLODController']
        self.assertEqual(row['types'][77:79],names)
        spans=[(0x30611e,0x30613c),(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),
               (0x30f6eb,0x30f6f8),(0x30f734,0x30f740),(0x30f9ad,0x30f9c2),
               (0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92),(0x5cc450,0x5cc464),(0x5cda90,0x5cdaa4)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,dict(row,types=names),original_instructions(im,starts,mapping))
        self.assertTrue({0x351d80,0x36f9b0,0x14b810,0x351c60,0x351c70,
            0x3e7370,0x65800,0x370110,0x36f870,0x36fed0,0x36fa10,0x36fa80,0x36f880}<=set(verify(image)))
        for at in (0x30611f,0x30612e,0x351db4,0x36f9e2,0x351c1f,0x36f834,0x6407d4,
                   0x641d14,0x641d18,0x641d34,0x5cc456,0x5cda96):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    def check_stream_types(self,index,names,registrations,initializers,entries,mutations):
        from tools.analyze.nif import stream_types
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='stream-types')
        self.assertEqual(row['types'][index:index+len(names)],names)
        spans=[(0x30da60,0x30da75),(0x30f6c6,0x30f6e3),(0x30f6eb,0x30f6f8),
               (0x30f734,0x30f740),(0x30f9ad,0x30f9c2),(0x30fa15,0x30fa2a),(0x30fa7d,0x30fa92)]
        spans.extend((a,a+(22 if a in (0x2f053d,0x3217ad) else 15)) for a in registrations)
        spans.extend((a,a+20) for a in initializers)
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return stream_types(im,dict(row,types=names),original_instructions(im,starts,mapping))
        self.assertTrue(entries<=set(verify(image)))
        for at in mutations:
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(rva=hex(at)), self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_morph_stream(self):
        self.check_stream_types(79,
            ['NiGeomMorpherController','NiMorphData'],
            (0x2f073f,0x2f07c9,),
            (0x5cbab0,0x5cfb70,),
            {0x32f540,0x37e000,0x32ee10,0x37e330,0x32eb40,0x32e9b0,0x32f940},
            (0x2f0740,0x2f07ca,0x32f57b,0x37e047,0x63e4fc,0x63e514,0x63e528,0x642b58,0x642b5c))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_packed_stream(self):
        self.check_stream_types(81,
            ['hkPackedNiTriStripsData','bhkPackedNiTriStripsShape','bhkMoppBvTreeShape'],
            (0x2f5ffc,0x2f5fed,0x2f6038,),
            (0x5d2f90,0x5d2fb0,0x5d2f30,),
            {0x395b10,0x396330,0x394800,0x396110,0x396980,0x394a50,0x405cf0,0x395f00},
            (0x2f6039,0x396392,0x64557c,0x645584,0x645240,0x645668,0x394c3b,0x395b86,
             0x395c81,0x645248,0x645590,0x417cd7,0x405d1c))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_constraint_stream(self):
        self.check_stream_types(84,
            ['bhkLimitedHingeConstraint','bhkRagdollConstraint','bhkMalleableConstraint'],
            (0x2f60a4,0x2f60c2,0x2f6101,),
            (0x5cc610,0x5d2e90,0x5d2e10,),
            {0x35a3d0,0x391ef0,0x390490},
            (0x35a41f,0x391f3f,0x3904df))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_collision_visit(self):
        from tools.analyze.nif import collision_visit
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='collision-visit')
        spans=[(0x3f75a,0x3f764),(0x2f7959,0x2f798f),(0x2f5680,0x2f569b),
               (0x2f56bb,0x2f56cb),(0x2f56fe,0x2f5706)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return collision_visit(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0xd30d0])
        for at in (0x3f75c,0x3f760,0x2f795a,0x2f7987,0x2f56c1,0x2f56c7,0x2f56fe,0x2f5702):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_game_filter(self):
        from tools.analyze.havok import game_filter
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='game-filter')
        spans=[(0x2f5450,0x2f5497),(0x3c17fa,0x3c1808),(0x3c1810,0x3c1831)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return game_filter(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x34a3c0,0x34a3f0,0x34a440,0x34a470])
        for at in (0x2f547d,0x2f5492,0x3c182d,0x639ef8,0x639ee8,0x34a426,0x34a490):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pair_listener(self):
        from tools.analyze.havok import pair_listener
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='pair-listener')
        spans=[(0x3c8d40,0x3c8d58),(0x3c1810,0x3c184f),(0x3c1873,0x3c188f)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return pair_listener(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c8d90,0x3c8df0])
        for at in (0x3c8d4e,0x3c8d54,0x64b9e0,0x64b9e4,0x64b9e8,0x3c1832,0x3c1842,0x3c184b,0x3c188b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_extra_clones(self):
        from tools.analyze.nif import extra_clones
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='extra-clones')
        spans=[(0x2f24f0,0x2f251a),(0x329faa,0x329fb0),(0x34755a,0x347560),(0x3778aa,0x3778b0)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return extra_clones(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x32a0e0,0x3475e0,0x377af0])
        for at in (0x2f2503,0x2f250f,0x63dd80,0x601e6c,0x6425e0,0x32a0f9,0x34761a,0x377b56,0x329eff):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_material_stream(self):
        self.check_stream_types(87,
            ['NiAlphaController','NiSpecularProperty','NiMaterialColorController','NiPoint3Interpolator','NiBlendPoint3Interpolator'],
            (0x2f053d,0x38bb60,0x2f07ba,0x2f0805,0x2f058f,),
            (0x5cc270,0x5d9190,0x5cfcf0,0x5cf6f0,0x5d2870,),
            {0x343a80,0x3e42c0,0x37ed90,0x37abe0,0x38a860},
            (0x2f054d,0x3e42ff,0x642c60,0x643fa0,0x2ffa41,0x37ae02,0x35e9e1,0x43e1))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sphere_transform_stream(self):
        self.check_stream_types(92,
            ['bhkSphereShape','bhkConvexTransformShape'],
            (0x2f601a,0x2f5f90,),
            (0x5cc530,0x5d3050,),
            {0x356c60,0x39a300},
            (0x356be6,0x39a276,0x611e58,0x645904))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_scene_clones(self):
        from tools.analyze.nif import scene_clones, SCENE_CLONES, TYPES
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='scene-clones')
        spans=[(0x2f2521,0x2f2570),(0x2f13b5,0x2f13d7)]+[(TYPES[n][5],TYPES[n][5]+6) for n in SCENE_CLONES]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return scene_clones(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted({x for c,p,_,_ in SCENE_CLONES.values() for x in (c,p)}))
        for at in (0x2f252f,0x2f256c,0x2f13d6,0x642530,0x642550,0x3776d9,0x37773d,0x37770f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_blend_collision_stream(self):
        self.check_stream_types(94,
            ['bhkBlendController','bhkBlendCollisionObject'],
            (0x2f61a9,0x2f619a,),
            (0x5cc470,0x5ca8b0,),
            {0x352400,0x3108b0,0x3527b0,0x3113d0},
            (0x3522f6,0x3108eb,0x640884,0x6408a4,0x63c6fc,0x63c700))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_furniture_stream(self):
        self.check_stream_types(96,
            ['BSFurnitureMarker'],
            (0x306169,),
            (0x5cc290,),
            {0x343ff0,0x344100,0x344190},
            (0x30616a,0x343f86,0x63f800,0x63f804))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_particle_scene(self):
        from tools.analyze.nif import particle_scene
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='particle-scene')
        spans=[(0x3008f2,0x300918),(0x33047a,0x330480)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return particle_scene(im,row,original_instructions(im,starts,mapping))
        self.assertTrue(set([0x32f810,0x32f860,0x32fab0,0x32ff10])<=set(verify(image)))
        for at in (0x3008fa,0x30090b,0x33047c,0x63e618,0x63e658,0x33043a,0x32f817,0x32f864,0x32fab7):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_particle_methods(self):
        from tools.analyze.nif import particle_methods, PARTICLE_TABLES, TYPES
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='particle-methods')
        spans=[(0x347ec3,0x347edf)]+[(TYPES[n][5],TYPES[n][5]+6) for n in PARTICLE_TABLES]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return particle_methods(im,row,original_instructions(im,starts,mapping))
        self.assertTrue(set([0x3acfd0,0x3ad020,0x3ad070,0x3a9100,0x3a0820,0x361a10])<=set(verify(image)))
        for at in (0x347ed3,0x347ed8,0x3acfd3,0x649850,0x649860,0x648958,0x640e38,0x3ad46c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_transform_shape_stream(self):
        self.check_stream_types(97,
            ['bhkTransformShape'],
            (0x2f6047,),
            (0x5cbda0,),
            {0x333e50,0x334050,0x334090},
            (0x2f6048,0x333ea6,0x621bd0,0x621bd4,))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_phantom_bounds(self):
        from tools.analyze.havok import phantom_bounds
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-phantom-bounds')
        spans=[(0x3d3820,0x3d385f),(0x39d8b8,0x39d8cb)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return phantom_bounds(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x353540])
        for at in (0x3d383a,0x64bdec,0x39d8ca,0x5eb536,0x35355f,0x353566):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_emitter_parameters(self):
        self.check_stream_types(98,
            ['NiPSysEmitterSpeedCtlr','NiPSysEmitterInitialRadiusCtlr','NiPSysEmitterLifeSpanCtlr','NiPSysEmitterDeclinationCtlr'],
            (0x321934,0x3218f5,0x321904,0x3218d7,),
            (0x5d5510,0x5d5b50,0x5d59c0,0x5d5e70,),
            {0x3ab4f0,0x3ab8d0,0x3ab7d0,0x3abab0},
            (0x649164,0x649444,0x64938c,0x6495b4,))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_transform_bounds(self):
        from tools.analyze.havok import transform_bounds
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-transform-bounds')
        spans=[(0x3b6200,0x3b624b),(0x353540,0x35356b)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return transform_bounds(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3b6260,0x3b6190])
        for at in (0x3b620d,0x3b621d,0x64b130,0x64b144,0x353566,0x3b6279,0x3b6291,
                   0x64b138,0x33ff86,0x33ffa9,0x3b6195,0x3b61a6,0x3b61b3,0x3b61d3,0x3b61d8):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_hinge_and_spring(self):
        self.check_stream_types(102,
            ['bhkHingeConstraint','bhkStiffSpringConstraint'],
            (0x2f6086,0x2f60d1,),
            (0x5d2ef0,0x5d2e70,),
            {0x393ad0,0x391b10},
            (0x64504c,0x644c3c,))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_strip_and_sphere_shapes(self):
        self.check_stream_types(104,
            ['bhkNiTriStripsShape','bhkMultiSphereShape'],
            (0x2f5fdb,0x2f5fbd,),
            (0x5d2fd0,0x5cd7c0,),
            {0x397390,0x3662d0},
            (0x6456ac,0x621b30,))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_contact_factory(self):
        from tools.analyze.havok import contact_factory
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-contact-factory')
        spans=[(0x3c4df0,0x3c4e08),(0x3cfc78,0x3cfc95)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return contact_factory(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c50e0])
        for at in (0x3c4dfe,0x64b7cc,0x3cfc86,0x3cfc8c,0x3cfc94,0x3c50e8,0x3c5102,0x3c5118):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_agent_bridge(self):
        from tools.analyze.havok import agent_bridge
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-agent-bridge')
        spans=[(0x3cee94,0x3ceea8),(0x3c3500,0x3c360d),
               (0x41d320,0x41d390),(0x3c4130,0x3c4177),(0x3c420d,0x3c424a)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return agent_bridge(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c34e0,0x3c8d00,0x41d1a0,0x41d1d0,0x41d1e0,
                0x41d200,0x41d220,0x41d240,0x41d260,0x41d280,0x41d2a0])
        for at in (0x3cee99,0x3ceea4,0x3c3584,0x3c35ba,0x41d35a,0x3c421d,0x3c4220,
                   0x41d2e4,0x41d2ed,0x41d301,0x41d31c,0x3c8d01,0x3c34e6):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_agent_records(self):
        from tools.analyze.havok import agent_records, AGENT_REGISTRATIONS
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-agent-records')
        spans=[(0x41d2a0,0x41d320),(0x3c4050,0x3c4129),*AGENT_REGISTRATIONS]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return agent_records(im,row,original_instructions(im,starts,mapping))
        entries=verify(image)
        self.assertEqual(len(entries),115)
        self.assertTrue({0x3f5c00,0x3f8720,0x3e8570,0x3f8180,0x3fc780}<=set(entries))
        for at in (0x41d300,0x41d308,0x3c4069,0x3c40c3,0x3c4109,0x3e8f87,0x3ec73b,
                   0x3f5d03,0x3f7dbb,0x3fd788):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)), self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_agent_methods(self):
        from tools.analyze.havok import agent_methods, AGENT_TABLES
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-agent-methods')
        spans=[(0x41d1a0,0x41d2a0)]+[(p,p+(7 if reg=='ebp' else 6)) for p,reg,_ in AGENT_TABLES]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return agent_methods(im,row,original_instructions(im,starts,mapping))
        entries=verify(image)
        self.assertEqual(len(entries),195)
        self.assertTrue({0x3f5d20,0x3f82b0,0x3f5f10,0x3f8010}<=set(entries))
        for at in (0x41d1da,0x41d290,0x3f348c,0x3f8775,0x64de48,0x64dfc0,0x654120):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)), self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_agent_heap(self):
        from tools.analyze.havok import agent_heap
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-agent-heap')
        spans=[(0x427172,0x427181),(0x2f5eca,0x2f5ef2),(0x344e30,0x344e63)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return agent_heap(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x344e70,0x344eb0])
        for at in (0x42717d,0x427180,0x344e5d,0x639eb8,0x639ebc,0x344e81,0x344e8a,
                   0x344e95,0x344ea4,0x344ec8,0x344edd,0x344ee9):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_lighting_flags_and_extras(self):
        self.check_stream_types(106,
            ['NiAmbientLight','NiWireframeProperty','NiBooleanExtraData','NiIntegerExtraData','NiDitherProperty'],
            (0x38b89c,0x38bc74,0x38b8ea,0x38b9b0,0x38b965,),
            (0x5d9320,0x5ca310,0x5d9300,0x5d3400,0x5d92b0,),
            {0x3e7580,0x2fc670,0x3e7300,0x3a2300,0x3e6ae0},
            (0x64d404,0x5eb800,0x64d3a4,0x63cce4,0x64d294,))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_constraint_data(self):
        from tools.analyze.havok import constraint_data
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-constraint-data')
        spans=[(0x410c49,0x410c5a),(0x359b7b,0x359b81),(0x402bbb,0x402bc1),
               (0x402dbe,0x402dc4),(0x40356b,0x403571),(0x40569b,0x4056a1)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return constraint_data(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800, 0x23a1d0, 0x359b20, 0x359e00, 0x35a000, 0x39f2e0, 0x3d78b0,
                0x400fa0, 0x402b30, 0x402b60, 0x402b80, 0x402be0, 0x402d20, 0x402d50,
                0x403030, 0x403200, 0x403500, 0x403510, 0x4035d0, 0x403600, 0x403720,
                0x405630, 0x405660, 0x4056c0, 0x4057e0, 0x414ee0, 0x414fd0, 0x415030,
                0x446440])
        for at in (0x410c59,0x402dc0,0x640bd4,0x64ed70,0x64edb8,0x64edf8,0x64ee98,
                   0x359b2d,0x402b44,0x402d34,0x4035df,0x40564b):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_force_controller(self):
        from tools.analyze.havok import force_controller
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-force-controller')
        spans=[(0x755c4,0x755d3),(0x36c4a8,0x36c4b3),(0x36c601,0x36c60c),(0x5cda10,0x5cda25)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return force_controller(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x36c370,0x36c360,0x36c770])
        for at in (0x755cb,0x36c4af,0x36c608,0x641a58,0x641aac,0x641ad1,0x36c361,0x36c392,0x36c7c5):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_ray_visitor(self):
        from tools.analyze.havok import ray_visitor
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-ray-visitor')
        spans=[(0x34c6f4,0x34c705),(0x3caea4,0x3caeb4),(0x3b6196,0x3b619c),(0x3f3e1d,0x3f3e25)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return ray_visitor(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c2b00,0x3b63a0,0x3f3ad0])
        for at in (0x34c6fc,0x3caeb0,0x6402bc,0x3c2c46,0x3c2cb5,0x64b14c,0x64dc8c,0x3b64e6,0x3f3ad6):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_simulation_scratch(self):
        from tools.analyze.havok import simulation_scratch
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-simulation-scratch')
        spans=[(0x3bf3a8,0x3bf3b5),(0x418740,0x418755)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return simulation_scratch(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x418760,0x4187d0])
        for at in (0x3bf3b1,0x41874b,0x418753,0x653d50,0x653d5c,0x41878a,0x4187f2):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_restored_constraints(self):
        from tools.analyze.havok import restored_constraints
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-restored-constraints')
        stores=[0x390bb6,0x40259d,0x404f48,0x405a0b,0x4125fa,0x415112,0x41da38]
        starts=sorted(stores+[0x410c49])
        mapping={pe.hx(p):dict(endRva=pe.hx(0x410c5a if p==0x410c49 else p+6)) for p in starts}
        def verify(im):
            return restored_constraints(im,row,original_instructions(im,starts,mapping))
        self.assertTrue({0x41d3c0,0x41d420,0x41d3a0,0x41da90}<=set(verify(image)))
        for p in [0x410c59,0x41d3f3,0x653f9c,0x402337,0x403da8]+[p+2 for p in stores]:
            data=bytearray(image.data)
            data[p]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_island_methods(self):
        from tools.analyze.havok import island_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-island-methods')
        spans=[(0x410c57,0x410c68),(0x3c6850,0x3c6876)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return island_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x4cd90,0x3c5fc0,0x3c5fe0,0x3c6010,0x3c6020,0x3c62e0,0x3c6900])
        for at in (0x410c59,0x410c61,0x410c67,0x3c685b,0x3c686c,0x64b890,0x64b894,0x3c6039,0x3c5ffe):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_narrow_phase(self):
        from tools.analyze.havok import narrow_phase
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-narrow-phase')
        spans=[(0x35162e,0x35163e),(0x3bc7b0,0x3bc7e8)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return narrow_phase(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x63110,0x65800,0x3bc290,0x3bd6b0,0x3bd6e0,0x3bd950,
            0x3bedf0,0x3bf330,0x3bfb70,0x3bffb0,0x3c0200,0x3c02a0,0x3c1330])
        for at in (0x351635,0x35163d,0x3bc7c0,0x64b438,0x64b44d,0x3bd6f5,0x3bd6fe,
                   0x3c086c,0x3c081a,0x3c02ab,0x3bef32,0x3c13af):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_remaining_mesh_types(self):
        self.check_stream_types(111,
            ['NiPSysColliderManager','NiPSysPlanarCollider','NiMeshPSysData','NiPSysMeshUpdateModifier','NiPSysResetOnLoopCtlr','BSPSysArrayEmitter','NiPSysBombModifier','NiCamera','NiMeshParticleSystem'],
            (0x32185c,0x321a1b,0x3217c3,0x3219fa,0x321a48,0x30617b,0x32182f,0x38b908,0x3217ad,),
            (0x5d67d0,0x5d4250,0x5d7450,0x5cd120,0x5d3da0,0x5d3340,0x5d6af0,0x5ca7d0,0x5cd440,),
            {0x3ade80,0x3a9d60,0x3b0d90,0x363160,0x3a8980,0x3a0190,0x3aea00,0x308060,0x364130},
            (0x64992c,0x64898c,0x649e34,0x6411fc,0x648844,0x646024,0x6499f4,0x63b544,0x6413f4,
             0x3217bd,0x3a9d9c,0x3a9bc1,0x3a9c24,0x364147))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_agent_sector_switches(self):
        from tools.analyze.cfg import TABLE
        from tools.analyze.havok import agent_switches, AGENT_SWITCHES
        image,_,_=pe.load()
        sites=(0x426cfa,0x426dca,0x426fda,0x427978,0x428050)
        starts=[row[0] for row in AGENT_SWITCHES]
        mapping={pe.hx(a):dict(endRva=pe.hx(b+7)) for a,b in zip(starts,sites)}
        def verify(im,bypass=None,overlap=None):
            graph=SimpleNamespace(sizes=bytearray(0x428b00),leaders=bytearray(0x428b00),
                direct=set(),switch_sites=set(sites),indirect=dict.fromkeys(sites),
                switches={},edges={},add=lambda *_:None,walk=lambda:None)
            if bypass:
                graph.direct.add(bypass)
            if overlap:
                graph.leaders[overlap]=1
            agent_switches(im,graph,original_instructions(im,starts,mapping))
            return graph
        graph=verify(image)
        self.assertFalse(graph.indirect)
        for site,(_,_,_,_,_,table,targets) in zip(sites,AGENT_SWITCHES):
            self.assertEqual(graph.edges[site],('switch',tuple(sorted(set(targets)))))
            self.assertEqual(graph.sizes[table:table+28],bytes([TABLE])*28)
            with self.assertRaises(ValueError):
                verify(image,overlap=table+27)
        for pc in (0x426cf6,0x426dc8,0x426fda,0x42796d,0x42804e):
            with self.assertRaises(ValueError):
                verify(image,bypass=pc)
        for at in (0x426cf5,0x426cf7,0x426cf8,0x426cfd,0x426d74,0x426e54,0x427100,
                   0x427971,0x427c30,0x428a5c):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)), self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_specialized_agents(self):
        from tools.analyze.havok import specialized_agents
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-specialized-agents')
        spans=[(0x3cee94,0x3ceea8),(0x3c420d,0x3c424a),(0x3eb030,0x3eb09b),
               (0x3ef7a0,0x3ef807),(0x3f0db0,0x3f0e30),(0x3f1910,0x3f1982)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return specialized_agents(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([
            0x63110,0x3eab50,0x3ead30,0x3eabe0,0x3eab90,0x3eab00,0x3eab30,0x3eabd0,
            0x3ef520,0x3ef5b0,0x3ef540,0x3ef4b0,0x3ef4f0,0x3ef5a0,
            0x3f0060,0x3f00b0,0x3f0fa0,0x3f0f60,0x3f0e40,0x3f0e80,0x3f0eb0,
            0x3f0ee0,0x3f0f00,0x3f10a0]))
        for at in (0x3ceea4,0x3c4220,0x3eb05a,0x3ef7ce,0x3f0e2c,0x3f193b,0x3f193c,0x3f197c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_sphere_methods(self):
        from tools.analyze.havok import sphere_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-sphere-methods')
        spans=[(0x351230,0x35124a),(0x3d3c70,0x3d3c8f)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return sphere_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x4427e0,0x3d3c30,0x4a6780,0x3d3d00,0x406450,
            0x3d3d40,0x4064b0,0x3d3c10,0x3d4010,0x3d3c90,0x3d3cb0,0x3d3ce0,0x23a1d0]))
        for at in (0x351249,0x3d3c85,0x3d3c88,0x64be48,0x64be60,0x64be88,0x3d3d11,0x3d3d15,0x3d3d28,0x3d3d37):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_blend_rotation(self):
        from tools.analyze.nif import blend_rotation
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='blend-rotation')
        spans=[(0x2fdbfe,0x2fdc0a),(0x310370,0x310395),(0x5ca890,0x5ca8a4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return blend_rotation(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x310410,0x3103a0,0x418730,0x3104e0,0x3103c0,
            0x3103d0,0x3103e0,0x3103f0,0x310400,0x30d290,0x311590,0x2f11f0,0x65800,
            0x30d200,0x310580,0x63110,0x197010,0x32d770,0x310f20,0x32d5c0,0x32d8a0,
            0x3113d0,0x32d490,0x319380,0x3196d0]))
        for at in (0x2fdc09,0x31037f,0x310384,0x5ca891,0x63c5e8,0x63c650,0x3104fb,0x310549,0x310554,0x31056f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_collision_callbacks(self):
        from tools.analyze.nif import collision_callbacks, COLLISION_VISITORS
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='collision-callbacks')
        spans=[(0x2f56bb,0x2f56cb),*((start,call+5) for start,call,_ in COLLISION_VISITORS)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return collision_callbacks(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2f4c00,0x2f4c10,0x2f4c30,0x2f4c50,0x2f5810,0x2f5830,
            0x2f5850,0x2f5890,0x2f5900,0x2f5920,0x2f59f0,0x2f5a40])
        for at in (0x2f56c7,0x2f7d75,0x2f7d8f,0x2f7d95,0x2f7d97,0x6cf7b4,0x6cf7dc):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_constraint_release(self):
        from tools.analyze.havok import constraint_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-constraint-release')
        spans=[(0x32acff,0x32ad06),(0x32ad20,0x32ad5b),
               (0x3b52c0,0x3b5300),(0x3b5380,0x3b53a4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return constraint_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3b5310,0x3b5410])
        for at in (0x3bbfd2,0x3bbfd7,0x3bbfda,0x3bbfe1,0x64ac14,0x3b5412,0x3b5416,
                   0x3b541c,0x3b5420,0x3b5424,0x3b5429,0x3b542b,0x32ad02,0x32ad05,0x32ad47,0x32ad55,0x32ad5a,0x3b52ca,0x3b52d1,
                   0x3b53a0,0x64ac08,0x64ac21,0x3b531a,0x3b5321,0x3b532d,0x3b5342,
                   0x3b5354,0x3b5357,0x3b536a,0x3b536f,0x3b5374):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_rigid_release(self):
        from tools.analyze.havok import rigid_release
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-rigid-release')
        spans=[(0x32ad20,0x32ad5b),(0x35182a,0x35185e)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return rigid_release(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3511d0])
        for at in (0x32ad22,0x32ad47,0x32ad4e,0x32ad55,0x32ad5a,0x35182c,0x6407a0,0x351104,0x351161,0x351179,0x3511ec):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_spatial_deactivator(self):
        from tools.analyze.havok import spatial_deactivator
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-spatial-deactivator')
        spans=[(0x3401f1,0x340213),(0x3b6750,0x3b67c6),(0x5d7ae0,0x5d7b31)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return spatial_deactivator(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800,0x3b67d0,0x3b68a0,0x3d0a40,0x400fa0])
        for at in (0x3401f3,0x340205,0x340210,0x3b6763,0x5d7af9,0x64b17c,0x64b190,0x3d0a5d,0x3d0a62):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_component_widths(self):
        from tools.analyze.cfg import TABLE
        from tools.analyze.havok import component_widths
        image,_,_=pe.load()
        starts=[0x345460,0x34546f]
        mapping={'0x00345460':dict(endRva='0x0034546F',targets=['0x0034551F','0x0034546F']),
                 '0x0034546F':dict(endRva='0x00345485',exit='indirect-jump',targets=[])}
        def verify(im,bypass=None,overlap=None):
            targets=[]
            graph=SimpleNamespace(sizes=bytearray(0x345580),leaders=bytearray(0x345580),
                direct=set(),add=lambda target,*_:targets.append(target))
            if bypass:
                graph.direct.add(bypass)
            if overlap:
                graph.leaders[overlap]=1
            component_widths(im,graph,original_instructions(im,starts,mapping),mapping)
            self.assertEqual(graph.sizes[0x345524:0x345574],bytes([TABLE])*80)
            return targets
        self.assertEqual(len(set(verify(image))),12)
        for at in (0x345468,0x345471,0x345477,0x34547b,0x345481,0x345524,0x345554,0x345573):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        with self.assertRaises(ValueError):
            verify(image,bypass=0x345476)
        with self.assertRaises(ValueError):
            verify(image,overlap=0x34556f)
        mapping['0x0034546F']['targets'].append('0x0034546F')
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_additional_geometry_data(self):
        self.check_stream_types(120,['NiAdditionalGeometryData'],(0x38b86f,),(0x5cc2d0,),
            {0x3459b0,0xb7670,0xb7660,0x3461f0,0x28f0d0,0x65800,0x1327c0,0x3455c0},
            (0x38b870,0x38b875,0x3459c7,0x3459e2,0x345612,0x601d88,0x5cc2d6,0x34627e,0x346284,0x601dbc))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_blend_accum(self):
        from tools.analyze.nif import blend_accum
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='blend-accum')
        spans=[(0x2ff3c0,0x2ff4ae),(0x1080,0x10b0),(0x5cb460,0x5cb474)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return blend_accum(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),sorted([0x2ff310,0x2ff4c0,0x2ff4b0,0x418730,0x328d00,0x328a60,
            0x35e970,0x35e980,0x327c70,0x327cd0,0x328d70,0x65800,0x3261d0,0x328c20,
            0x2e7da0,0x2e2710,0x375f20,0x326120,0x39e8e0,0x326170,0x39e900,0x505580,
            0x327ad0,0x327d00,0x323ca0,0x3282e0,0x327b90]))
        for at in (0x2ff469,0x2ff484,0x2ff48a,0x2ff497,0x10a5,0x5cb466,0x63ac88,0x63ad34,0x2ff3b2):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_array_elements(self):
        from tools.analyze.nif import array_elements
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='array-elements')
        spans=[(0x1080,0x10b0),(0x270f1b,0x270f33),(0x352b85,0x352b98),(0x352d5a,0x352d6c),
               (0x352f56,0x352f68),(0x3b464c,0x3b465f),(0x5424d7,0x5424e5)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return array_elements(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0xea260,0x351f60,0x3b4450,0x53f7a0])
        for at in (0x10a3,0x10a5,0x270f1c,0x352b8d,0x352d66,0x352f5e,0x3b4659,0x5424e1,
                   0xea266,0x351f64,0x3b445f,0x53f7ce):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_constraint_factory(self):
        from tools.analyze.nif import constraint_factory
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='constraint-factory')
        spans=[(0x3b5570,0x3b5584),(0x3b577a,0x3b57c1)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return constraint_factory(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(len(verify(image)),63)
        self.assertIn(0x35a650,verify(image))
        for at in (0x3b5576,0x3b5580,0x3b55b7,0x3b56a4,0x3b56b0,0x3b5794,0x12eac6,0x6127a4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_malleable_methods(self):
        from tools.analyze.havok import malleable_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-malleable')
        spans=[(0x390322,0x390339),(0x3903b9,0x3903d5),(0x410c38,0x410c5a)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return malleable_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800,0x390280,0x390610,0x3d78b0,0x402220,0x402250,0x402260,0x4022b0,0x4022d0,0x446440])
        for at in (0x390333,0x3903ce,0x410c59,0x390614,0x402308,0x644938,0x64497c,0x402236,0x402239,0x402257):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_simple_phantom(self):
        from tools.analyze.havok import simple_phantom
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-simple-phantom')
        spans=[(0x3d3834,0x3d385f),(0x31a643,0x31a64b)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return simple_phantom(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x63110,0x23a1d0,0x353440,0x353540,0x353570,0x3d34c0,0x3d3630,0x3d36c0,0x3d3750,0x3d3790,0x3d38c0,0x3d3a60,0x3d3ab0,0x3d3b10,0x3d3b90])
        for at in (0x3d383a,0x31a64a,0x64bde0,0x64be10,0x64be14,0x64be30,0x3535e7,0x3535f2,0x353608,0x353651):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_phantom_listener(self):
        from tools.analyze.havok import phantom_listener
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-phantom-listener')
        spans=[(0x34df11,0x34df35),(0x3c1833,0x3c184c),(0x3c1873,0x3c188c)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return phantom_listener(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c2930,0x3c2990])
        for at in (0x34df1f,0x34df25,0x3c184b,0x3c188b,0x640290,0x640294,0x3c293a,0x3c2957,0x3c29df):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_avoid_box_phantom(self):
        from tools.analyze.havok import avoid_box_phantom
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-avoid-box')
        spans=[(0x305d10,0x305d3f),(0x305d3f,0x305d86),(0x39f09e,0x39f0fb),(0x39d8aa,0x39d8cb)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return avoid_box_phantom(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x63110,0x305350,0x3053f0,0x305420,0x305710,0x3058f0,0x3059d0,0x305da0,0x358ec0,0x39ed90,0x39edd0,0x39ee10,0x39eee0,0x39ef30,0x39ef90,0x39f010,0x39f100,0x418730])
        for at in (0x305d3b,0x305d43,0x39f0c5,0x39d8ca,0x645e28,0x645e44,0x645e54,0x63b3bc,0x63b3c0,0x39eda1,0x39eda5):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_mopp_query(self):
        from tools.analyze.havok import mopp_query,mopp_dispatch
        from tools.analyze.cfg import TABLE
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-mopp-query')
        starts=[0x432a12,0x4367d4,0x436f30,0x437990]
        sites=[0x432a2d,0x4367e7,0x436f43,0x4379ab]
        mapping={pe.hx(a):dict(endRva=pe.hx(b+7)) for a,b in zip(starts,sites)}
        site=sites[0]
        def verify(im,bypass=0,overlap=0):
            ins=original_instructions(im,starts,mapping)
            graph=SimpleNamespace(sizes=bytearray(0x438800),leaders=bytearray(0x438800),
                direct={bypass},switch_sites=set(sites),indirect=dict.fromkeys(sites),switches={},edges={},
                add=lambda *_:None,walk=lambda:None)
            graph.leaders[overlap]=1
            mopp_query(im,row,ins)
            mopp_dispatch(im,graph,ins)
            return graph
        graph=verify(image)
        self.assertFalse(graph.indirect)
        for pc,table in zip(sites,[0x4337ac,0x436d18,0x437528,0x438624]):
            self.assertEqual(graph.sizes[table:table+236],bytes([TABLE])*236)
            self.assertEqual(len(graph.edges[pc][1]),32)
        self.assertEqual(graph.switches[site]['targets'][image.data[0x43382c+40]],0x4331dc)
        for at in (0x432a18,0x432a20,0x432a26,*sites):
            with self.assertRaises(ValueError):
                verify(image,bypass=at)
        for at in (0x4337ac,0x43382c,0x433897,0x436d18,0x437528,0x4386a4):
            with self.assertRaises(ValueError):
                verify(image,overlap=at)
        for at in (0x432a17,0x432a18,0x432a21,0x432a29,0x432a30,0x433800,0x43382c,0x433897,
                   0x4367da,0x436d98,0x436f32,0x43757c,0x437996,0x4386a4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_convex_transform_shape(self):
        from tools.analyze.havok import convex_transform_shape
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-convex-transform')
        spans=[(0x3b5e80,0x3b5ea4),(0x409620,0x40966f)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return convex_transform_shape(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x1fcd30,0x4064b0,0x409560,0x409570,0x4095b0,0x409680,0x4096c0,0x4097c0,0x4099a0,0x409a80,0x409b10,0x409b80,0x4171a0])
        for at in (0x3b5ea3,0x40962b,0x409642,0x409664,0x64f1bc,0x64f1e0,0x64f1e4,0x64f1f4,0x409699,0x4096b1):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_contact_methods(self):
        from tools.analyze.havok import contact_methods
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-contact-methods')
        spans=[(0x3c4ff0,0x3c5010),(0x3cfd1b,0x3cfd2f),(0x3cfd2f,0x3cfd3c)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return contact_methods(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3c47e0,0x3c4820,0x3c4930,0x3c4b70,0x3c4c70,0x3c4c90,0x3c4cb0,0x3c4e90,0x3c4ea0,0x3c5070,0x3c5130,0x418730])
        for at in (0x3c5007,0x3cfd23,0x3cfd2b,0x3cfd3b,0x64b808,0x64b820,0x3c5077,0x3c5134,0x3c514c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_character_proxy(self):
        from tools.analyze.havok import character_proxy
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-character-proxy')
        spans=[(0x36f385,0x36f3d5),(0x354a97,0x354ad4)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return character_proxy(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800,0xc05c0,0x3537e0,0x354780,0x354860,0x354940,0x354b30,0x36f3e0,0x36f3f0,0x36f400])
        for at in (0x354ad3,0x36f3ac,0x36f3b3,0x36f3ba,0x641cd0,0x641ce0,0x36f3e2,0x36f3f2,0x354b47,0x354b7e,0x3551ac):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_proxy_contacts(self):
        from tools.analyze.havok import proxy_contacts
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-proxy-contacts')
        spans=[(0x31cfc0,0x31d017),(0x3210f9,0x32113e),(0x354e67,0x354e70),(0x354e70,0x354e7f)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return proxy_contacts(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x319f50,0x319f90,0x31c490,0x31c790,0x31d150,0x31da40])
        for at in (0x31cffa,0x32110f,0x354e7e,0x63d110,0x31d152,0x319f5e,0x319f9c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_state(self):
        from tools.analyze.havok import controller_state
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-controller-state')
        spans=[(0x320825,0x320837),(0x320837,0x32083f),(0x3a4000,0x3a4015)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return controller_state(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800,0x31ab30,0x3a4030,0x3c8d10,0x3c8d20,0x418730])
        for at in (0x32082d,0x32083e,0x372187,0x3a400d,0x6484d4,0x6484dc,0x6484e0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_controller_states(self):
        from tools.analyze.havok import controller_states
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-controller-states')
        spans=[(0x320837,0x32083f),(0x31acec,0x31ad00),(0x31ad00,0x31ad14),
               (0x31ad3a,0x31ad4e),(0x31ad4e,0x31ad62),(0x31ad89,0x31ad9f),
               (0x31ad9f,0x31adb3),(0x31add9,0x31adf9),(0x31ae1f,0x31ae33),
               (0x31ae33,0x31ae47),(0x3a36e0,0x3a36f6),(0x3a3400,0x3a340f),
               (0x3a3a50,0x3a3a5f),(0x3a3c20,0x3a3c2f)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return controller_states(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[
            0x65800,0x23a1d0,0x31ab30,0x3a3220,0x3a3410,0x3a3700,0x3a3a60,
            0x3a3c10,0x3a3c30,0x3c8d10,0x3c8d20,0x400fa0,0x403500,0x4a6780])
        for at in (0x31acfc,0x31ada8,0x31adf5,0x31ade9,0x3a340a,0x23a1d1,0x648460):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_closest_point(self):
        from tools.analyze.havok import closest_point
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-closest-point')
        spans=[(0x3eb86a,0x3eb87c),(0x3fca07,0x3fca5d),(0x428b70,0x428bd1)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return closest_point(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x126d50,0x4329b0])
        for at in (0x3eb87b,0x3fca3e,0x428bb7,0x428bbf,0x64dc74,0x4329e0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_body_contacts(self):
        from tools.analyze.havok import body_contacts
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-body-contacts')
        spans=[(0x428c49,0x428c50),(0x428c50,0x428c5a),(0x3a28d0,0x3a294e),(0x3a2950,0x3a298c)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return body_contacts(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x3a25c0,0x3a2ba0,0x3a2f70])
        for at in (0x428c4f,0x428c59,0x3a28fa,0x3a2972,0x3a2f74,0x3a25da,0x6483c8,0x6483d0):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_timed_offsets(self):
        from tools.export.refine import timed_offsets
        image,_,_=pe.load()
        spans=[(0x13f034,0x13f042),(0x13f042,0x13f051),(0x13f1ce,0x13f1ee)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x13f210),add=lambda r,*_:targets.append(r))
        def verify(im):
            timed_offsets(im,graph,original_instructions(im,starts,mapping))
        for at in (0x13f038,0x13f03b,0x13f03c,0x13f045,0x13f049,0x13f04d,
                   0x13f1cd,0x13f1f8,0x13f200,0x13f20d):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(targets,[0x13f051,0x13f17f,0x13f0ce,0x13f12c])
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_world_timer(self):
        from tools.analyze.havok import world_timer
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='havok-world-timer')
        spans=[(0x3bfd06,0x3bfd14),(0x3c7060,0x3c707d)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return world_timer(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x65800,0x3c7040,0x3c71e0,0x3c8cd0])
        for at in (0x3bfd08,0x3bfd13,0x3c706a,0x3c7074,0x3c707b,0x3c7247,0x64b8d0,0x64b8d4):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_bool_pose(self):
        from tools.analyze.nif import bool_pose
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='bool-pose')
        spans=[(0x365865,0x365871),(0x365871,0x365879),(0x365879,0x36588b),
               (0x387ebc,0x387edf),(0x38839a,0x3883c8)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return bool_pose(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x387ff0])
        for at in (0x365868,0x36586d,0x36588a,0x387ebe,0x643db0,0x643cf8,0x387ffe,0x645d4c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_target_parameters(self):
        from tools.export.refine import target_parameters
        image,_,_=pe.load()
        spans=[(0x46bad0,0x46bae7),(0x46bae7,0x46baef),(0x46c024,0x46c027)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x46c08c),add=lambda r,*_:targets.append(r))
        def verify(im):
            target_parameters(im,graph,original_instructions(im,starts,mapping))
        for at in (0x46bad3,0x46badd,0x46bae0,0x46bae1,0x46bae7,0x46baeb,
                   0x46c025,0x46c038,0x46c068,0x46c088):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),23)
        self.assertIn(0x46bc35,targets)
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_texture_buffer(self):
        from tools.analyze.renderer import texture_buffer
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='texture-buffer')
        spans=[(0x2c9473,0x2c947a),(0x2c9480,0x2c948b),(0x2c948b,0x2c9492),
               (0x2c949c,0x2c94ab),(0x2d2029,0x2d2038),(0x2d203c,0x2d2046),
               (0x2d24dd,0x2d24f1),(0x2d25cc,0x2d25e0),(0x5c7ff0,0x5c8001),(0x5c8010,0x5c8024)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return texture_buffer(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x2d2480])
        for at in (0x2c9479,0x2c9481,0x2c94aa,0x2d2034,0x2d24e8,0x2d25d7,0x5c8011,0x6377d4,0x637620,0x637644):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shader_accumulator(self):
        from tools.analyze.renderer import shader_accumulator
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-accumulator')
        spans=[(0x308a60,0x308a68),(0x308a68,0x308a72),(0x308a72,0x308a76),
               (0x308a76,0x308a7d),(0x45afd7,0x45b0b7),(0x5dcb10,0x5dcb24)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return shader_accumulator(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[
            0x65800,0x2f11f0,0x2f1410,0x3387f0,0x338800,0x338840,0x3389c0,0x338a50,
            0x35e970,0x35f5c0,0x418730,0x4580f0,0x459af0,0x45b430,0x45bdf0,0x45cb00,0x45cb20])
        for at in (0x308a67,0x308a6e,0x308a7c,0x45afdb,0x5dcb11,0x65862c,0x658640,0x4580f2,0x45be0d):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_visible_nodes(self):
        from tools.analyze.renderer import visible_nodes
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='visible-nodes')
        spans=[(0x302623,0x302641),(0x30895f,0x308964),(0x308964,0x30896c),
               (0x32c02b,0x32c033),(0x3315eb,0x3315f3),(0x338748,0x33875a),
               (0x465c9a,0x465cfe),(0x5ca5f0,0x5ca604),(0x5cbe20,0x5cbe34),(0x5dcc00,0x5dcc14)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return visible_nodes(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[
            0x268b30,0x301340,0x338760,0x338840,0x338b50,0x3415d0,0x3b6b90,0x465e70,0x466700])
        for at in (0x308961,0x30896b,0x465c9c,0x658d3c,0x63e8ac,0x5dcc01,0x63ef9c,0x4668de,0x4668ea):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_scene_delta(self):
        from tools.analyze.renderer import scene_delta
        image,_,_=pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='scene-delta')
        spans=[(0xe482,0xe4d1),(0x46b756,0x46b75f),(0x46b75f,0x46b767),
               (0x46b767,0x46b76c),(0x46b76c,0x46b772),(0x46b772,0x46b793)]
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return scene_delta(im,row,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),[0x4a90])
        for at in (0xe4c4,0xe4c8,0x46b760,0x46b763,0x46b769,0x46b774,0x4a99,0x4aa3,0x4abb):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_screen_data_type(self):
        from tools.export.refine import screen_data_type
        image,_,_=pe.load()
        spans=[(0x2e2902,0x2e291e),(0x2f8fd6,0x2f8fea),(0x5ca290,0x5ca2a4),(0x5cbe50,0x5cbe64)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im):
            return screen_data_type(im,original_instructions(im,starts,mapping))
        self.assertEqual(verify(image),0x2f87a0)
        for at in (0x2e2908,0x2e2911,0x2e2916,0x2e2919,0x2e291d,0x2f8fe4,0x2f87a1,
                   0x5ca291,0x5ca29b,0x5cbe5b,0x63a494,0x63a584,0x63f03c):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_secondary_pass(self):
        from tools.export.refine import secondary_pass
        image,_,_=pe.load()
        starts=[0x4a6b3f,0x4a6cda]
        mapping={pe.hx(r):dict(endRva=pe.hx(end)) for r,end in zip(starts,[0x4a6b6e,0x4a6cf8])}
        def verify(im,direct=()):
            found=[]
            graph=SimpleNamespace(sizes=bytearray(0x4a7205),leaders=bytearray(0x4a7205),
                add=lambda r,*_:found.append(r),walk=lambda:None,direct=direct)
            secondary_pass(im,graph,original_instructions(im,starts,mapping))
            return found
        for at in (0x4a6b42,0x4a6b45,0x4a6b49,0x4a6b4f,0x4a6b56,0x4a6b59,0x4a6b5b,
                   0x4a6b63,0x4a6b6a,0x4a6cdb,0x4a6ce0,0x4a6ce5,0x4a6ced,0x4a6cf4,
                   0x4a706c,0x4a70a0,0x4a70df,0x4a70e0,0x4a7110,0x4a7204):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        for target in (0x4a6b60,0x4a6cea):
            with self.assertRaisesRegex(ValueError,'unguarded'):
                verify(image,[target])
        found=verify(image)
        self.assertEqual(len(set(found)),24)
        self.assertEqual(found[4],0x4a6ba6)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_scene_pass(self):
        from tools.export.refine import scene_pass
        image,_,_=pe.load()
        starts=[0x4a3a25,0x4a3a37]
        mapping={pe.hx(r):dict(endRva=pe.hx(end)) for r,end in zip(starts,[0x4a3a37,0x4a3a45])}
        def verify(im,direct=()):
            found=[]
            graph=SimpleNamespace(sizes=bytearray(0x4a4451),leaders=bytearray(0x4a4451),
                add=lambda r,*_:found.append(r),walk=lambda:None,direct=direct)
            scene_pass(im,graph,original_instructions(im,starts,mapping))
            return found
        for at in (0x4a3a28,0x4a3a2b,0x4a3a2d,0x4a3a32,0x4a3a3a,0x4a3a41,
                   0x4a4280,0x4a42a0,0x4a4373,0x4a4374,0x4a438a,0x4a4450):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        with self.assertRaisesRegex(ValueError,'unguarded'):
            verify(image,[0x4a3a37])
        found=verify(image)
        self.assertEqual(len(set(found)),61)
        self.assertEqual(found[8],0x4a3b0a)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_alpha_compare(self):
        from tools.analyze.renderer import alpha_compare
        image,_,_=pe.load()
        spans=[(0x4737d4,0x4737f6),(0x473893,0x4738b1)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im,direct=()):
            found=[]
            graph=SimpleNamespace(sizes=bytearray(0x474188),leaders=bytearray(0x474188),
                add=lambda r,*_:found.append(r),walk=lambda:None,direct=direct)
            alpha_compare(im,graph,original_instructions(im,starts,mapping))
            return found
        for at in (0x4737df,0x4737e2,0x4737e5,0x4737e8,0x4737e9,0x4737f2,
                   0x47389e,0x4738a1,0x4738a4,0x4738a7,0x4738a8,0x4738ad,
                   0x474150,0x47416b,0x47416c,0x474187):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        for r in (0x4737ef,0x4738aa):
            with self.assertRaisesRegex(ValueError,'guard bypass'):
                verify(image,[r])
        found=verify(image)
        self.assertEqual(found,[0x4737f6,0x4738b1,0x473800,0x47380a,0x473814,0x47381e,0x473828]*2)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shader_parameters(self):
        from tools.analyze.renderer import shader_parameters
        image,_,_=pe.load()
        spans=[(0x4b2bc0,0x4b2beb),(0x4b2beb,0x4b2bf9),(0x4b36d8,0x4b36e5)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        def verify(im,direct=()):
            found=[]
            graph=SimpleNamespace(sizes=bytearray(0x4b37a8),leaders=bytearray(0x4b37a8),
                add=lambda r,*_:found.append(r),walk=lambda:None,direct=direct)
            shader_parameters(im,graph,original_instructions(im,starts,mapping))
            return found
        for at in (0x4b2bd2,0x4b2bd8,0x4b2bda,0x4b2be6,0x4b2bee,0x4b2bf5,
                   0x4b36e3,0x4b36fc,0x4b374c,0x4b3766,0x4b37a7):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        with self.assertRaisesRegex(ValueError,'guard bypass'):
            verify(image,[0x4b2beb])
        found=verify(image)
        self.assertEqual(len(set(found)),26)
        self.assertEqual(found[5],0x4b2e7e)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_vertex_converter_registration(self):
        from tools.analyze.renderer import vertex_converters,extended_instructions
        image,_,_=pe.load()
        starts=[(0x2d4240,0x2d42b7),(0x2d44e3,0x2d4549),(0x2d6090,0x2d626e),
                (0x30d8e0,0x30d90d)]
        found={}
        graph=SimpleNamespace(sizes=bytearray(0x30d910),add=lambda r,kind,pc:found.update({r:pc}))
        for a,b in starts:
            for va,n,_,_ in image.md.disasm_lite(image.data[a:b],pe.BASE+a):
                graph.sizes[va-pe.BASE]=n
        def verify(im):
            vertex_converters(graph,extended_instructions(im,graph,None))
        for at in (0x2d6091,0x2d60eb,0x2d6106,0x2d6170,0x2d6223,
                   0x2d625a,0x2d6264,0x30d908,0x2d4285,0x2d44ec,0x2d4532,0x2d4535):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(found)
        verify(image)
        self.assertEqual(len(found),29)
        self.assertEqual(found[0x2d3300],0x2d60ea)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_vertex_channels(self):
        from tools.analyze.cfg import Graph,TABLE
        from tools.analyze.renderer import vertex_channels,extended_instructions
        image,_,_=pe.load()
        def verify(at=None,bypass=None):
            data=bytearray(image.data)
            if at is not None:
                data[at]^=1
            im=SimpleNamespace(data=data,md=image.md)
            g=Graph(im,{})
            for stop in (0x2d4cf8,0x345910,0x347870):
                g.sizes[stop]=1
            g.add(0x2d4c50,'entry',None)
            g.walk()
            g.discover_switches([0x2d4c6e])
            g.walk()
            if bypass is not None:
                g.direct.add(bypass)
            vertex_channels(im,g,extended_instructions(im,g,None))
            self.assertFalse(g.gaps or g.rejected)
            self.assertEqual(g.sizes[0x2d454c:0x2d45ac],bytes([TABLE])*96)
            self.assertTrue(g.leaders[0x2d44db])
        verify()
        for at in (0x2d4da6,0x2d42a4,0x2d4550,0x2d42ff,0x2d43a6,0x2d458c,0x2d45a8):
            with self.subTest(at=hex(at)),self.assertRaises(ValueError):
                verify(at)
        for pc in (0x2d4c67,0x2d42aa,0x2d4303,0x2d43ae):
            with self.subTest(pc=hex(pc)),self.assertRaises(ValueError):
                verify(bypass=pc)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_scene_dispatch(self):
        from tools.export.refine import scene_dispatch
        image,_,_=pe.load()
        spans=[(0x47260b,0x47261a),(0x47261a,0x472628),(0x473c5d,0x473c74)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x474150),add=lambda r,*_:targets.append(r))
        def verify(im):
            scene_dispatch(im,graph,original_instructions(im,starts,mapping))
        for at in (0x47260e,0x472610,0x472615,0x47261d,0x472624,0x473c72,
                   0x473c74,0x473d90,0x473fac,0x473fb0+96,0x473fb0+414):
            data=bytearray(image.data)
            data[at]^=1
            with self.subTest(at=hex(at)), self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        self.assertFalse(targets)
        verify(image)
        self.assertEqual(len(set(targets)),207)
        self.assertEqual((targets[71],targets[-1]),(0x47302e,0x473c5d))
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_distance_scale(self):
        from tools.export.refine import distance_scale
        image,_,_=pe.load()
        spans=[(0x990b4,0x990fd),(0x990fd,0x99104),(0x99155,0x9919e)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        targets=[]
        graph=SimpleNamespace(sizes=bytearray(0x99410),leaders=bytearray(0x99410),
                              known={0x99155},add=lambda r,*_:targets.append(r))
        def verify(im):
            distance_scale(im,graph,original_instructions(im,starts,mapping))
        for at in (0x990ed,0x990f3,0x990f6,0x990f7,0x990fb,0x99100,0x99127,
                   0x99135,0x99154,0x99164,0x99168,0x993fc,0x9940c):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        graph.leaders[0x99164]=1
        with self.assertRaises(ValueError):
            verify(image)
        self.assertFalse(targets)
        graph.leaders[0x99164]=0
        verify(image)
        self.assertEqual(targets,[0x99104,0x99120,0x99128,0x99136,0x99155])
        self.assertFalse(graph.known)
        with self.assertRaises(ValueError):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_shader_family_rejects_wrong_parent_fence_and_grass_dispatch(self):
        from tools.analyze.renderer import shader_family
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-family')
        spans=[(0x48f809,0x48f81d),(0x5c7fd0,0x5c7fe4),(0x5dcdc0,0x5dcdd4)]
        for member in row['members']:
            site,init=[int(member[k],16) for k in ('sourceRva','crtRva')]
            spans.extend([(site,site+6),(init,init+20)])
        starts=sorted(a for a,b in spans)
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        verify=lambda im,seed:shader_family(im,seed,starts,mapping)
        self.assertEqual(len(verify(image,row)),sum(m['entries'] for m in row['members']))
        grass=next(m for m in row['members'] if m['name']=='TallGrassShader')
        for delta in ({'parent':'shadow'},{'entries':43},{'after':'0'},{'before':'0'}):
            with self.assertRaises(ValueError):
                verify(image,dict(members=[grass | delta]))
        for at in (0x48f80f,0x48f819,0x65b1e0,0x48ea91,0x48ec64):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md),dict(members=[grass]))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_both_constant_maps_require_shared_slots_rtti_and_registration(self):
        from tools.analyze.renderer import constant_maps
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='constant-maps')
        sizes=bytearray(0x5dd600)
        for a,b in [(0x474638,0x47463d),(0x47467b,0x474693),(0x4746cf,0x4746d2),
                    (0x4b5ec8,0x4b5ed3),(0x4b7b38,0x4b7b43),(0x5dd4f0,0x5dd504),(0x5dd510,0x5dd524)]:
            for va,n,_,_ in image.md.disasm_lite(image.data[a:b],pe.BASE+a):
                sizes[va-pe.BASE]=n
        verify=lambda im:constant_maps(im,SimpleNamespace(sizes=sizes),row,None)
        methods=verify(image)
        self.assertEqual(len(methods),56)
        self.assertEqual(methods[7],(0x533450,0x4b5ecd))
        self.assertEqual(methods[34],(0x5332c0,0x4b7b3d))
        for at in (0x658168,0x474692,0x4746d1,0x4b2b95,0x4b7b3f,0x65d770,0x65e17d,0x5dd511):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_declaration_checks_receiver_destructor_and_device_call(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='vertex-declaration')
        spans=[(0x2d5e41,0x2d5e67),(0x474258,0x47426f),(0x47426f,0x474281)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        verify=lambda im,seed:vertex_declaration(im,seed,starts,mapping)
        self.assertEqual(verify(image,row)[20],0x2d47e0)
        for bad in ({'entries':31},{'tableVA':'0x00A37974'},{'sourceRva':'0x002D5E4B'}):
            with self.assertRaises(ValueError):
                verify(image,row | bad)
        for at in (0x2d5e4c,0x2d5e89,0x47426e,0x474280,0x6379c0,0x6379e8,0x2d6068):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md),row)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_program_factory_requires_the_two_renderer_requests(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='program-factory')
        spans=[(0x2cf4af,0x2cf4b4),(0x2cf4c2,0x2cf4c7),(0x2dd9eb,0x2dd9f1),
               (0x2ddcb7,0x2ddcbc),(0x2ddcc7,0x2ddccc)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(program_factory(image,row,starts,mapping)[1],0x2ddb80)
        for at in (0x2cf4c3,0x2ddcb8,0x638410):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                program_factory(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_pass_array_requires_matching_stride_header_and_loop(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-pass-array')
        starts=[0x1087,0x10a0,0x2c4cc0,0x2c4cd5,0x2c4cea]
        ends=[0x10a0,0x10a9,0x2c4cd5,0x2c4cea,0x2c4cfd]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,ends)}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x2c4ab0,0x2c4cea))
        for at in (0x108b,0x10a3,0x10a5,0x2c4cd9,0x2c4ceb,0x2c4cf2,0x2c4cf4,0x2c4cf9):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_headerless_shader_vector_requires_four_dword_clear(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-vector')
        spans=[(0x1087,0x10a0),(0x10a0,0x10a9),(0x2d7700,0x2d7739)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x2d74d0,0x2d772b))
        for at in (0x2d771a,0x2d772c,0x2d7732,0x2d7733,0x2d74de):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_wide_shader_stride_requires_new_graph_instructions(self):
        from tools.analyze.renderer import extended_instructions
        from tools.export.refine import verify_shader_array
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='shader-stage-array')
        sizes=bytearray(0x2d9000)
        for a,b in [(0x1087,0x10a0),(0x10a0,0x10a9),(0x2d81d0,0x2d8213)]:
            for va,n,_,_ in image.md.disasm_lite(image.data[a:b],pe.BASE+a):
                sizes[va-pe.BASE]=n
        def verify(im):
            ins=extended_instructions(im,SimpleNamespace(sizes=sizes),None)
            verify_shader_array(im,ins,int(row['rva'],16),int(row['sourceRva'],16),False)
        verify(image)
        for at in (0x2d81e9,0x2d81fc,0x2d81fe,0x2d820a,0x2d820f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify(SimpleNamespace(data=data,md=image.md))
        sizes[0x2d8206]=0
        with self.assertRaisesRegex(ValueError,'missing graph instruction'):
            verify(image)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_folded_shader_strides_match_the_actual_constructor(self):
        image, _, _ = pe.load()
        rows=[r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
              if r['kind']=='shader-pass-array']
        spans=[(0x1087,0x10a0),(0x10a0,0x10a9),(0x2d71a0,0x2d71de),(0x2d76b0,0x2d76ef)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        for pc,source,factor in [(0x2d6f00,0x2d71cb,0x2d71ba),(0x2d74e0,0x2d76dc,0x2d76cb)]:
            row=next(r for r in rows if int(r['rva'],16)==pc)
            self.assertEqual(verify_seed(image,row,starts,mapping),(pc,source))
            for at in (source+1,source+10,factor):
                data=bytearray(image.data)
                data[at]^=1
                with self.assertRaises(ValueError):
                    verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_embedded_array_requires_correct_count_stride_and_receiver(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='embedded-array')
        starts=[0x147107,0x562f7f]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in zip(starts,[0x147120,0x562f82])}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x72300,0x14710c))
        for at in (0x147112,0x147116,0x147119,0x562f81):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_large_array_requires_the_next_field_and_constructor_layout(self):
        image, _, _ = pe.load()
        row=next(r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
                 if r['kind']=='large-member-array')
        spans=[(0x45b075,0x45b0b7),(0x45b0c9,0x45b0cf),(0x562f7f,0x562f82)]
        starts=[a for a,b in spans]
        mapping={pe.hx(a):dict(endRva=pe.hx(b)) for a,b in spans}
        self.assertEqual(verify_seed(image,row,starts,mapping),(0x459a10,0x45b08c))
        for at in (0x45b076,0x45b092,0x45b0a6,0x45b0ab,0x45b0cb,0x459a1f):
            data=bytearray(image.data)
            data[at]^=1
            with self.assertRaises(ValueError):
                verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged image')
    def test_interleaved_member_array_argument_validation(self):
        image, _, _ = pe.load()
        rows=[r for r in json.loads((pe.CONFIG/'post-window.json').read_text())
              if r['kind']=='member-array']
        self.assertEqual(len(rows),5)
        for row in rows:
            start=int(row['sourceRva'],16)-5
            end=int(row['callRva'],16)+5
            starts=[start,0x562f7f]
            mapping={pe.hx(start):dict(endRva=pe.hx(end)),pe.hx(0x562f7f):dict(endRva='562f82')}
            self.assertEqual(verify_seed(image,row,starts,mapping),(int(row['rva'],16),start+5))
            if start==0x131fdd:
                data=bytearray(image.data)
                data[0x131ff3]=5
                with self.assertRaises(ValueError):
                    verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)
            if start==0x62d0c:
                data=bytearray(image.data)
                data[0x62d1d]=0x50  # push eax instead of the address in ebx
                with self.assertRaises(ValueError):
                    verify_seed(SimpleNamespace(data=data,md=image.md),row,starts,mapping)
            for bad in ({'count':row['count']-1},{'stride':4},{'offset':'0x1'},{'rva':'0x2000'}):
                with self.assertRaises(ValueError):
                    verify_seed(image,row | bad,starts,mapping)
