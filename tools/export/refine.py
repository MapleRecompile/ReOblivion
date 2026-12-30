"""Rebuild only shards reached by reviewed new entry points, starting at a sealed A4 export."""
from bisect import bisect_right
from collections import Counter, defaultdict
import json
import hashlib
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory
import argparse

from tools.analyze import pe
from tools.analyze.pe import BASE, ROOT, PROFILE, require
from tools.analyze.evidence import RDATA, DATA, TEXT, inside, word, vtable, crt_seeds
from tools.analyze.cfg import Graph, TABLE, INTERIOR, throw_helper
from tools.analyze.cells import save_extra_data, save_header, save_file_mode, actor_pair_selector, cell_visitors, cell_filters
from tools.analyze.crt import fmod_handlers
from tools.analyze.scripts import script_events, script_commands, expression_operators, operand_tags, alarm_masks, procedure_results
from tools.analyze.havok import heightfield_tree, heightfield_collection, trap_contacts, compound_support, mesh_sections, force_controller, ray_visitor, simplex_size, contact_directions, box_ray, triangle_support, controller_bounds, probe_origins, simplex_pairs, triangle_ray, world_timer, body_contacts, closest_point, controller_states, controller_state, proxy_contacts, character_proxy, contact_methods, convex_transform_shape, mopp_dispatch, mopp_query, avoid_box_phantom, phantom_listener, simple_phantom, malleable_methods, component_widths, spatial_deactivator, constraint_release, rigid_release, sphere_methods, specialized_agents, agent_switches, narrow_phase, island_methods, constraint_data, restored_constraints, simulation_scratch, agent_heap, agent_methods, agent_records, agent_bridge, contact_factory, transform_bounds, phantom_bounds, pair_listener, game_filter, convex_methods, motion_methods, avoid_box, box_bounds, motion_vectors, controller_shape, sweep_methods, world_filter, world_times, motion_size, sweep_factory
from tools.analyze.allocator import aligned_heap, heap_factories, havok_registries, thread_arena, havok_releases
from tools.analyze.nif import collision_visitor_batch, save_collision_visitor, rendered_texture_release, texture_buffer_release, preview_release, additional_depth, save_depth, pose_counts, pose_values, sequence_poses, geometry_release, transform_range, bool_pose, constraint_factory, array_elements, blend_accum, collision_callbacks, blend_rotation, particle_methods, particle_scene, scene_clones, extra_clones, collision_visit, capsule_methods, list_children, spline_float, spline_transform, fallback_textures, byte_vectors, face_arrays, triangle_indices, stream_indices, stream_writers, memory_io, stream_registration, property_clones, triangle_clones, skin_parts, shape_entries, scene_list_release, strip_submissions, path_sampling, collision_shapes, sequence_states, blend_slots, sequence_bindings, flip_updates, blend_inputs, transform_updates, controller_updates, palette_objects, transform_keys, sequence_arrays, stream_types, color_array, stream_callback, stream_release, texture_map
from tools.analyze.renderer import (exterior_string_entry, exterior_indexed_stream, exterior_stream, exterior_bounds, exterior_entry, scene_delta, visible_nodes, pp_lighting_property, sky_property, texture_resolver, singleton_geometry, render_pass, original_instructions, ni_table, render_states, renderer_maps,
                                    texture_formats, source_formats, shader_factory, shader_tables,
                                    program_factory, pixel_formats, pixel_loops, verify_destructor, vertex_channels, vertex_converters, shader_parameters, alpha_compare,
                                    source_texture_data, image_readers, dds_header, vertex_declaration,
                                    extended_instructions, constant_maps, shader_family, shader_objects,
                                    default_effects, rendered_texture, rendered_cube, cube_pixels, d3d_errors, cube_camera, cube_camera_modes, buffer_release, cube_faces, render_warning, billboard_modes, cube_shader_modes, target_sizes, verify_ni_type, implicit_depth, texture_buffer, shader_accumulator, geometry_manager)
from tools.build_client import page_dispatch, snapshot
from tools.export import bulk, probe
from tools.export.fp import X87Adapter


class Extension(Graph):
    def add(self,target,kind,source):
        if target in self.known:
            return
        super().add(target,kind,source)


def verify_shader_array(image,ins,pc,source,vector):
    if vector:
        require(source==0x2d772b and pc==0x2d74d0 and
                ins(0x2d7701)==('mov','ebx, dword ptr [esp + 8]') and
                ins(0x2d7716)==('mov','eax, ebx') and ins(0x2d7718)==('shl','eax, 4') and
                ins(0x2d771c)==('push','eax') and ins(0x2d771d)==('call','0x401ea0') and
                ins(0x2d7722)==('mov','edi, eax') and ins(source)==('push',hex(BASE+pc)) and
                ins(source+5)==('push','ebx') and ins(source+6)==('push','0x10') and
                ins(source+8)==('push','edi') and ins(source+9)==('call','0x401080'),
                'bad shader vector allocation or stride')
        require([(m,o) for _,_,m,o in image.md.disasm_lite(image.data[pc:pc+16],BASE+pc)]==[
                ('mov','eax, ecx'),('xor','ecx, ecx'),('mov','dword ptr [eax], ecx'),
                ('mov','dword ptr [eax + 4], ecx'),('mov','dword ptr [eax + 8], ecx'),
                ('mov','dword ptr [eax + 0xc], ecx'),('ret','')],'wrong vector initializer')
    else:
        # Each wrapper allocates count * stride + 4. The two smaller
        # strides are folded into LEA/shift pairs by the original compiler.
        if source in (0x2c4cea,0x2d81fd):
            start,stride,target=((0x2c4cc0,100,0x2c4ab0) if source==0x2c4cea else
                                 (0x2d81d0,184,0x2d7d60))
            size=[('mov','eax, esi'),('imul',f'eax, eax, {stride:#x}'),('add','eax, 4'),('push','eax')]
        elif source==0x2d71cb:
            start,stride,target=0x2d71a0,96,0x2d6f00
            size=[('lea','eax, [esi + esi*2]'),('shl','eax, 5'),('add','eax, 4'),('push','eax')]
        elif source==0x2d76dc:
            start,stride,target=0x2d76b0,20,0x2d74e0
            size=[('lea','eax, [esi + esi*4]'),('lea','ecx, [eax*4 + 4]'),('push','ecx')]
        else:
            raise ValueError('unexpected shader array')
        # The compiler uses a five-byte immediate push above 127.
        dest=source+(14 if stride>127 else 11)
        seq=[]
        for va,_,op,arg in image.md.disasm_lite(image.data[start+21:source],BASE+start+21):
            require(ins(va-BASE)==(op,arg),'unverified allocation size')
            seq.append((op,arg))
        require(pc==target and ins(start+2)==('mov','esi, dword ptr [esp + 0xc]') and
                seq==size+[('call','0x401ea0'),('add','esp, 4'),('cmp','eax, ebx'),
                           ('je',hex(BASE+dest+8))] and
                ins(source)==('push',hex(BASE+pc)) and ins(source+5)==('push','esi') and
                ins(source+6)==('lea','ebx, [eax + 4]') and ins(source+9)==('push',hex(stride)) and
                ins(dest)==('push','ebx') and ins(dest+1)==('mov','dword ptr [eax], esi') and
                ins(dest+3)==('call','0x401080'),'bad pass allocation or stride')
    verify_element_loop(ins)


def verify_element_loop(ins):
    require(ins(0x1088)==('mov','ebx, dword ptr [esp + 0x14]') and
            ins(0x108d)==('mov','ebp, dword ptr [esp + 0x10]') and
            ins(0x1092)==('mov','esi, dword ptr [esp + 0x10]') and
            ins(0x10a0)==('mov','ecx, esi') and ins(0x10a2)==('call','ebx') and
            ins(0x10a4)==('add','esi, ebp') and ins(0x10a7)==('jne','0x4010a0'),
            'bad element constructor loop')


def list_comparators(image,row,ins):
    require(int(row['sourceRva'],16)==0xe49d8 and
            [ins(a) for a in (0xe4cf3,0xe4cf6,0xe4cf7,0xe4cf8,0xe4cfb,
                              0xe49d6,0xe49d7,0xe49d8,0xe49dc,0xe49e1)]==[
        ('mov','ecx, dword ptr [ebp + 8]'),('push','ebx'),('push','ecx'),('push','edx'),
        ('call','0x4e4970'),('push','eax'),('push','ecx'),('call','dword ptr [esp + 0x28]'),
        ('add','esp, 8'),('jge','0x4e49fb')],'bad list comparator invocation')
    for site,entry,delta in [(0x1a4a35,0x5a4010,14),(0x10a2ee,0x602a40,5),
            (0x20b333,0x602a40,7),(0x20b39e,0x602a40,5),(0x2645b4,0x65e270,7),
            (0x26476e,0x65e270,7),(0x264a87,0x65e270,7)]:
        require(ins(site)==('push',hex(entry)) and ins(site+delta)==('call','0x4e4c90'),
                'bad comparison callback')
    def ops(a,b):
        return {va-BASE:(m,x) for va,_,m,x in image.md.disasm_lite(image.data[a:b],BASE+a)}
    spell=ops(0x1a4010,0x1a4349)
    require(ins(0x1a4a3a)==('mov','ecx, eax') and
            [spell.get(a) for a in (0x1a401b,0x1a4037,0x1a403f,0x1a4042,0x1a4061,0x1a40bc,
                0x1a40c2,0x1a4219,0x1a4235,0x1a4283,0x1a4292,0x1a42d8,0x1a42ff,0x1a4314,0x1a4348)]==[
        ('mov','cl, byte ptr [0xae2ec8]'),('mov','esi, dword ptr [esp + 0x88]'),
        ('add','esi, 0x18'),('test','cl, 0x7f'),('call','dword ptr [eax + 0x18]'),
        ('push','0xa28fd0'),('call','0x960c56'),('call','0x961aad'),('ret',''),
        ('mov','ebp, dword ptr [esp + 0x98]'),('call','dword ptr [eax + 0x18]'),('cmp','bl, al'),
        ('call','dword ptr [edx]'),('call','dword ptr [edx]'),('ret','')] and
        image.data[0x628fd0:0x628fd8]==b'%c%.50s\0','bad magic list comparator')
    require(list(ops(0x202a40,0x202a60).values())==[
        ('mov','eax, dword ptr [esp + 4]'),('mov','ecx, dword ptr [esp + 8]'),
        ('mov','eax, dword ptr [eax + 4]'),('mov','ecx, dword ptr [ecx + 4]'),
        ('cmp','eax, ecx'),('jle','0x602a56'),('or','eax, 0xffffffff'),('ret',''),
        ('xor','edx, edx'),('cmp','eax, ecx'),('setl','dl'),('mov','eax, edx'),('ret','')],
        'bad descending signed comparator')
    distance=ops(0x25e270,0x25e2c5)
    require([distance.get(a) for a in (0x25e271,0x25e276,0x25e27d,0x25e282,0x25e28e,0x25e292,
            0x25e29a,0x25e2a5,0x25e2ba,0x25e2c1,0x25e2c4)]==[
        ('mov','eax, dword ptr [0xad51d4]'),('mov','ecx, dword ptr [esp + 8]'),
        ('call','0x4d2150'),('fstp','dword ptr [esp]'),('mov','ecx, dword ptr [esp + 0x14]'),
        ('call','0x4d2150'),('fcomp','st(1)'),('mov','eax, 0xffffffff'),('mov','eax, 1'),
        ('xor','eax, eax'),('ret','')],'bad distance comparator')
    return [0x1a4010,0x202a40,0x25e270]


def verify_seed(image,row,starts,mapping):
    """Accept evidence only at decoded instruction boundaries in original blocks."""
    pc=int(row['rva'],16)
    source=int(row['sourceRva'],16)
    ins=original_instructions(image,starts,mapping)
    if row['kind']=='stored-callback':
        slot=int(row['slotVA'],16)
        mem=f'dword ptr [{slot:#x}]'
        require(ins(source)==('mov',f'{mem}, {BASE+pc:#x}') and
                ins(int(row['callRva'],16))==('call',mem),'callback evidence mismatch')
    elif row['kind']=='object-classifier':
        slot=int(row['slotVA'],16)
        call=int(row['callRva'],16)
        require(ins(source)==('mov',f'dword ptr [{slot:#x}], {BASE+pc:#x}') and
                ins(call-13)==('mov',f'ecx, dword ptr [{slot:#x}]') and
                ins(call-7)==('xor','eax, eax') and ins(call-5)==('test','ecx, ecx') and
                ins(call-3)==('je',hex(BASE+call+5)) and ins(call-1)==('push','esi') and
                ins(call)==('call','ecx') and ins(call+2)==('add','esp, 4'),
                'invalid object classification callback')
    elif row['kind']=='renderer-accessor':
        table=int(row['tableVA'],16)
        field=int(row['field'],16)
        slot=int(row['slot'],16)
        call=int(row['callRva'],16)
        # The constructor publishes this receiver in the base constructor,
        # then installs the derived table. Both queries keep ESI across calls.
        require(slot in (0x9c,0xa0) and inside(RDATA,table-BASE,slot+4) and table%4==0 and
                word(image.data,table-BASE+slot)==BASE+pc and
                ins(source-5)==('call','0x6f3140') and
                ins(0x2f31a7)==('mov','dword ptr [0xae8000], esi') and
                ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(0x2d2d11)==('mov','esi, dword ptr [0xae8000]') and
                ins(0x2d2d21)==('mov','dword ptr [0xae6f94], eax'),'bad renderer table')
        reg,dest,size=('edx','eax','dword') if slot==0x9c else ('eax','al','byte')
        require(call==(0x2d2d1b if slot==0x9c else 0x2d2d2a) and
                ins(call-4)==('mov',f'{reg}, dword ptr [esi]') and
                ins(call-2)==('mov','ecx, esi') and
                ins(call)==('call',f'dword ptr [{reg} + {slot:#x}]') and
                list(image.md.disasm_lite(image.data[pc:pc+7],BASE+pc))==[
                    (BASE+pc,6,'mov',f'{dest}, {size} ptr [ecx + {field:#x}]'),
                    (BASE+pc+6,1,'ret','')],'bad renderer getter')
    elif row['kind']=='guarded-factory':
        slot=int(row['slotVA'],16)
        load=int(row['loadRva'],16)
        # This slot is in the zero-filled tail of the pinned .data section,
        # outside the file-backed bytes used for initialized pointers.
        require(inside((DATA[1],0x755d28),slot-BASE,4) and slot%4==0 and
                word(image.data,slot-BASE)==0 and
                ins(source)==('mov',f'dword ptr [{slot:#x}], {BASE+pc:#x}') and
                ins(load)==('mov',f'eax, dword ptr [{slot:#x}]') and
                ins(load+5)==('test','eax, eax') and
                ins(load+7)==('je',hex(BASE+int(row['fallbackRva'],16))) and
                ins(load+9)==('call','eax'),'unverified guarded factory')
    elif row['kind']=='member-callback':
        require(ins(source)==('mov',f'dword ptr [esi + 4], {BASE+pc:#x}') and
                ins(int(row['callRva'],16))==('call','dword ptr [esi + 4]') and
                ins(int(row['tableStoreRva'],16))==('mov','dword ptr [esi], 0x9f1b34') and
                word(image.data,0x5f1b34+0x38)==0x42edc0,'unverified stream callback')
    elif row['kind']=='stored-register':
        slot=int(row['slotVA'],16)
        mem=f'dword ptr [{slot:#x}]'
        require(ins(source)==('mov',f'eax, {BASE+pc:#x}') and
                ins(source+5)==('mov',f'{mem}, eax') and
                ins(int(row['callRva'],16))==('call',mem),'registered callback mismatch')
    elif row['kind']=='initial-callback':
        slot=int(row['slotVA'],16)
        call=int(row['callRva'],16)
        require(inside(DATA,slot-BASE,4) and slot%4==0 and word(image.data,slot-BASE)==BASE+pc and
                ins(source)==('mov',f'eax, dword ptr [{slot:#x}]') and
                ins(source+5)==('test','eax, eax') and ins(source+7)==('je',hex(BASE+call+3)) and
                ins(source+9)==('push','dword ptr [esp + 4]') and call==source+13 and
                ins(call)==('call','eax') and ins(call+2)==('pop','ecx'),'initial callback mismatch')
    elif row['kind']=='single-destructor':
        table=int(row['tableVA'],16)
        call=int(row['callRva'],16)
        require(inside(RDATA,table-BASE,8) and table%4==0 and word(image.data,table-BASE)==BASE+pc and
                ins(source)==ins(0x37242c)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(call-16)==('lea','ecx, [esi + 4]') and ins(call-13)==('push','ecx') and
                ins(call-12)==('call','ebp') and ins(call-10)==('test','eax, eax') and
                ins(call-8)==('jne',hex(BASE+call+2)) and ins(call-6)==('mov','edx, dword ptr [esi]') and
                ins(call-4)==('push','1') and ins(call-2)==('mov','ecx, esi') and
                ins(call)==('call','dword ptr [edx]'),'bad final release')
        verify_destructor(image,pc,table)
        verify_destructor(image,word(image.data,table-BASE+4)-BASE,table+4)
    elif row['kind']=='deleting-destructor':
        table=int(row['tableVA'],16)
        call=int(row['callRva'],16)
        # This table has no validated MSVC RTTI. Admit its first slot alone,
        # with two object stores and a release path passing delete flag 1.
        store=('mov',f'dword ptr [esi], {table:#x}')
        reg='edx' if call==0x30119b else 'eax'
        reset=int(row['resetRva'],16)
        receiver='ebp' if call==0x17ce3b else 'esi'
        if receiver=='ebp':
            require(ins(call-26)==('mov','esi, eax') and ins(call-24)==('add','eax, 4') and
                    ins(call-21)==('push','eax') and
                    ins(reset-8)==('mov','ebp, ecx') and reset==0x3026a2 and
                    int.from_bytes(image.data[pc+4:pc+8],'little',signed=True)+pc+8==0x302680,
                    'bad loading screen reference release')
        elif reg=='edx':
            require(ins(call-24)==('lea','ecx, [esi + 4]') and ins(call-21)==('push','ecx'),
                    'bad reference count field')
        if call in (0x17ce3b,0x30119b):
            require(ins(call-20)==('call','dword ptr [0x9eb07c]') and
                    any(int(i['iatRva'],16)==0x5eb07c and i['dll']=='kernel32.dll' and
                        i['name']=='InterlockedDecrement' and i['stackWords']==1
                        for i in json.loads((pe.CONFIG/'imports.json').read_bytes())),
                    'unverified reference decrement')
            verify_destructor(image,pc,table)
        require(inside(RDATA,table-BASE,4) and table%4==0 and
                word(image.data,table-BASE)==BASE+pc and ins(source)==store and
                ins(reset)==('mov',f'dword ptr [{receiver}], {table:#x}') and
                ins(call-14)==('test','eax, eax') and
                ins(call-12)==('jne',hex(BASE+call+2)) and
                ins(call-10)==('test','esi, esi') and
                ins(call-8)==('je',hex(BASE+call+2)) and
                ins(call-6)==('mov',f'{reg}, dword ptr [esi]') and
                ins(call-4)==('push','1') and ins(call-2)==('mov','ecx, esi') and
                ins(call)==('call',f'dword ptr [{reg}]'),'unverified deleting destructor')
    elif row['kind']=='owned-destructor':
        table=int(row['tableVA'],16)
        call=int(row['callRva'],16)
        field=int(row['field'],16)
        # Verify the guarded member access and the target's own scalar
        # deleting-destructor prologue, including its vptr reset.
        require(inside(RDATA,table-BASE,4) and table%4==0 and
                word(image.data,table-BASE)==BASE+pc and
                ins(source)==('mov',f'dword ptr [eax], {table:#x}') and
                ins(call-14)==('mov',f'ecx, dword ptr [esi + {field:#x}]') and
                ins(call-8)==('test','ecx, ecx') and
                ins(call-6)==('je',hex(BASE+call+2)) and
                ins(call-4)==('mov','eax, dword ptr [ecx]') and
                ins(call-2)==('push','1') and ins(call)==('call','dword ptr [eax]') and
                list(image.md.disasm_lite(image.data[pc:pc+14],BASE+pc))==[
                    (BASE+pc,5,'test','byte ptr [esp + 4], 1'),
                    (BASE+pc+5,1,'push','esi'),(BASE+pc+6,2,'mov','esi, ecx'),
                    (BASE+pc+8,6,'mov',f'dword ptr [esi], {table:#x}')],
                'unverified owned destructor')
    elif row['kind']=='singleton-vtable':
        getter=int(row['getterRva'],16)
        ptr=int(row['pointerVA'],16)
        obj=int(row['objectVA'],16)
        table=int(row['tableVA'],16)
        require(ins(source)==('call',hex(BASE+getter)) and
                ins(getter)==('mov',f'eax, dword ptr [{ptr:#x}]') and ins(getter+5)==('ret','') and
                ins(source+5)==('mov','edx, dword ptr [eax]') and
                ins(source+7)==('mov','ecx, eax') and ins(source+9)==('jmp','dword ptr [edx]') and
                all(inside(DATA,r-BASE,4) and r%4==0 for r in (ptr,obj)) and
                inside(RDATA,table-BASE,4) and table%4==0 and
                word(image.data,ptr-BASE)==obj and word(image.data,obj-BASE)==table and
                word(image.data,table-BASE)==BASE+pc,'unverified singleton receiver')
    elif row['kind']=='seh-finally':
        # MSVC SEH3 root scope: enclosing level -1, no filter, handler.
        table=int(row['tableVA'],16)
        unwind=int(row['unwindRva'],16)
        require(table%4==0 and inside(RDATA,table-BASE,12) and
                [word(image.data,table-BASE+i) for i in (0,4,8)]==[0xffffffff,0,BASE+pc] and
                ins(source)==('push',hex(table)) and ins(source+5)==('call','0x966478') and
                ins(unwind)==('call','0x960932') and
                ins(0x560971)==('cmp','dword ptr [ebx + esi*4 + 4], 0') and
                ins(0x560986)==('call','dword ptr [ebx + esi*4 + 8]'),'invalid SEH finally scope')
    elif row['kind']=='window-procedure':
        # At the store, LoadIconA arguments occupy two words. By the LEA
        # those have been popped, so the stored VA is WNDCLASSA.lpfnWndProc.
        call=int(row['callRva'],16)
        require(ins(source)==('mov',f'dword ptr [esp + 0x6c], {BASE+pc:#x}') and
                ins(source+0x14)==('call','dword ptr [0x9eb298]') and
                ins(call-0x13)==('lea','eax, [esp + 0x60]') and
                ins(call-0xf)==('push','eax') and
                ins(call)==('call','dword ptr [0x9eb29c]'),'unverified WNDCLASS procedure')
    elif row['kind']=='large-member-array':
        # The compiler interleaves clearing the previous member and pushing
        # arguments. The next field at +1B18 bounds the entire new array.
        run=[]
        for va,_,op,arg in image.md.disasm_lite(image.data[0x45b075:0x45b0b7],0x85b075):
            require(ins(va-BASE)==(op,arg),'bad array instruction')
            if op=='mov' and re.fullmatch(r'(byte|dword) ptr \[eax( [+-] (0x[0-9a-f]+|[48]))?\], (ebx|bl)',arg):
                continue
            run.append((op,arg))
        require(ins(source)==('push',hex(BASE+pc)) and ins(0x562f7f)==('call','dword ptr [ebp + 0x14]') and
                run==[('push','0x858700'),('add','eax, 0x14'),('push',hex(BASE+pc)),('push','0x1a2'),
                      ('lea','eax, [esi + 0xf8]'),('push','0x10'),('push','eax'),
                      ('mov','byte ptr [esp + 0x3c], 6'),('call','0x962f5b')] and
                ins(0x45b0c9)==('mov',f'dword ptr [esi + {0xf8+418*16:#x}], edi'),'bad large array')
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+20],BASE+pc)]==[
                ('mov','eax, ecx'),('xor','ecx, ecx'),('mov','dword ptr [eax + 0xc], ecx'),
                ('mov','dword ptr [eax + 4], ecx'),('mov','dword ptr [eax + 8], ecx'),
                ('mov','dword ptr [eax], 0xa58594'),('ret','')],'bad array element initialization')
    elif row['kind']=='member-array':
        # Only five stack arguments. The compiler may interleave stores to
        # locals and exception state, but must not clobber the LEA register.
        call=int(row['callRva'],16)
        count,stride,offset=row['count'],row['stride'],int(row['offset'],16)
        require(0<count<=256 and 0<stride<=256 and 0<=offset<offset+count*stride<=0x1000
                and 0<call-source<=40 and ins(call)==('call','0x962f5b') and
                ins(0x562f7f)==('call','dword ptr [ebp + 0x14]'),'invalid member array helper')
        def immediate(v):
            return str(v) if v<10 else hex(v)
        run=[]
        end=source-5
        for va,n,op,arg in image.md.disasm_lite(image.data[source-5:call],BASE+source-5):
            end=va-BASE+n
            require(ins(va-BASE)==(op,arg),'unverified array instruction')
            if op=='mov' and (arg in ('esi, ecx','byte ptr [esp + 0x30], 4') or re.fullmatch(
                    r'(byte|dword) ptr \[(esp \+ 0x[0-9a-f]+|esi)\], (esi|[012])',arg)):
                continue
            run.append((op,arg))
        require(end==call and len(run)==6 and run[:4]==[('push',hex(int(row['destructorVA'],16))),
                ('push',hex(BASE+pc)),('push',immediate(count)),('push',immediate(stride))] and
                run[5][0]=='push' and run[5][1] in ('eax','edx','ebp','ecx','ebx') and
                run[4]==('lea',f'{run[5][1]}, [esi + {immediate(offset)}]'),
                'wrong constructor arguments')
    elif row['kind'] in ('shader-pass-array','shader-vector'):
        verify_shader_array(image,ins,pc,source,row['kind']=='shader-vector')
    elif row['kind']=='square-grid':
        require(ins(source-38)==('imul','edi, edi') and ins(source-35)==('mov','eax, edi') and
                ins(source-33)==('shl','eax, 4') and ins(source-30)==('add','eax, 4') and
                ins(source-27)==('push','eax') and ins(source-26)==('call','0x401ea0') and
                ins(source-5)==('push','0x47c6a0') and ins(source)==('push',hex(BASE+pc)) and
                ins(source+5)==('push','edi') and ins(source+6)==('lea','ebp, [eax + 4]') and
                ins(source+9)==('push','0x10') and ins(source+11)==('push','ebp') and
                ins(source+12)==('mov','dword ptr [eax], edi') and ins(source+14)==('call','0x962f5b') and
                ins(0x562f7f)==('call','dword ptr [ebp + 0x14]'),'bad grid array layout')
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+10],BASE+pc)]==[
                ('mov','eax, ecx'),('mov','dword ptr [eax + 4], 0'),('ret','')],
                'bad grid reference initialization')
    elif row['kind']=='three-tables':
        require(ins(source-5)==('push','0x4b3f80') and ins(source)==('push',hex(BASE+pc)) and
                ins(source+5)==('push','3') and ins(source+7)==('push','0x10') and
                ins(source+9)==('lea','eax, [esi + 8]') and ins(source+12)==('push','eax') and
                ins(source+13)==('mov','dword ptr [esp + 0x24], 0') and
                ins(source+21)==('mov','dword ptr [esi], 0xa01a5c') and
                ins(source+27)==('call','0x962f5b') and
                ins(source+39)==('mov','dword ptr [esi + 0x38], 0') and
                ins(0x562f7f)==('call','dword ptr [ebp + 0x14]') and
                [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+8],BASE+pc)]==[
                    ('push','0x25'),('call','0x4b4310'),('ret','')],'bad table array initialization')
    elif row['kind']=='candidate-array':
        verify_element_loop(ins)
        require(pc==0xdaca0 and source==0xdb846 and
                [ins(source+i) for i in (0,5,7,9,13,14,22)]==[
                    ('push','0x4daca0'),('push','5'),('push','8'),('lea','ecx, [esp + 0x54]'),
                    ('push','ecx'),('mov','dword ptr [esp + 0x2c], 0x7f7fffff'),('call','0x401080')],
                'bad stack candidate array')
        require([i[2:] for i in image.md.disasm_lite(image.data[pc:pc+16],BASE+pc)]==[
                    ('mov','eax, ecx'),('mov','dword ptr [eax], 0'),
                    ('mov','dword ptr [eax + 4], 0x7f7fffff'),('ret','')],
                'bad candidate initializer')
    elif row['kind']=='effect-comparator':
        require(pc==0x28ac80 and source==0x278790 and
                ins(source)==ins(0x28b1c5)==('push',hex(BASE+pc)) and
                ins(source+5)==ins(0x28b1ca)==('push','esi') and
                ins(source+6)==ins(0x28b1d2)==('call','0x605590') and
                ins(0x28b1cd)==('call','dword ptr [eax + 8]') and
                ins(0x28b1d0)==('mov','ecx, eax') and
                [ins(r) for r in (0x205592,0x2055bb,0x2055c5,0x2055c6,0x2055c7,0x2055cb,
                                  0x2055ce,0x2055d0,0x205644)]==[
                    ('mov','ebp, dword ptr [esp + 0xc]'),('mov','eax, dword ptr [esi]'),
                    ('push','eax'),('push','ebp'),('call','dword ptr [esp + 0x24]'),
                    ('add','esp, 8'),('test','eax, eax'),('jg','0x60560b'),('ret','8')],
                'bad sorted effect insertion')
        ops={va-BASE:(op,arg) for va,_,op,arg in image.md.disasm_lite(image.data[pc:pc+512],BASE+pc)}
        require(ops.get(pc)==('sub','esp, 0x214') and
                ops.get(0x28ac8b)==('mov','ecx, dword ptr [esp + 0x218]') and
                ops.get(0x28ad75)==('mov','ecx, dword ptr [esp + 0x248]') and
                ops.get(0x28ac94)==ops.get(0x28ad7c)==('mov','esi, dword ptr [ecx + 0xc]') and
                ops.get(0x28ad3b)==ops.get(0x28ae1f)==('call','0x413250') and
                ops.get(0x28ad60)==ops.get(0x28ae41)==('push','0xa333fc') and
                image.data[0x6333fc:0x63340c]==b'%c%.30s%.1f%.1f\0' and
                ops.get(0x28ad66)==ops.get(0x28ae47)==('call','0x960c56') and
                ops.get(0x28ae63)==('call','0x961aad') and ops.get(0x28ae7f)==('ret',''),
                'bad effect comparison keys')
    elif row['kind']=='vector-comparator':
        require(ins(source)==('push',hex(BASE+pc)) and ins(source+5)==('dec','eax') and
                ins(source+6)==('push','eax') and ins(source+7)==('push','0') and
                ins(source+9)==('push','edx') and ins(source+10)==('call','0x81e4f0') and
                ins(0x41e4fb)==('mov','esi, dword ptr [ebp + 0x14]') and
                ins(0x41e524)==('shl','eax, 4') and ins(0x41e52d)==('push','ecx') and
                ins(0x41e52e)==('push','eax') and ins(0x41e533)==('push','edx') and
                ins(0x41e538)==('call','esi') and ins(0x41e53a)==('mov','cl, byte ptr [eax]') and
                ins(0x41e53c)==('add','esp, 0xc'),'bad vector comparison call')
        ops={va-BASE:(op,arg) for va,_,op,arg in image.md.disasm_lite(image.data[pc:pc+102],BASE+pc)}
        require(ops.get(pc)==('mov','ecx, dword ptr [esp + 8]') and
                ops.get(pc+6)==('mov','edx, dword ptr [esp + 0xc]') and
                [arg for op,arg in ops.values() if op=='fcomp']==[
                    'dword ptr [edx]','dword ptr [edx + 4]','dword ptr [edx + 8]'] and
                all([ops.get(a+i) for i in (0,4,7)]==[('mov','eax, dword ptr [esp + 4]'),
                    ('mov',f'byte ptr [eax], {v}'),('ret','')] for a,v in ((pc+19,1),(pc+94,0))),
                'bad vector comparison result')
    elif row['kind']=='record-comparator':
        if pc==0x41f900:
            require(ins(source+7)==('mov','eax, dword ptr [esi]') and
                    ins(source+9)==('push','0') and ins(source+11)==('push','eax') and
                    ins(source+12)==('call','0x81fb00') and
                    ins(0x41fb35)==('lea','eax, [edi + ebx*8]') and
                    ins(0x41fb3e)==('call','dword ptr [ebp + 0x14]'),'bad pair sort')
            field,after='4',0x41fb41
        else:
            require(pc==0x41f930 and ins(source+7)==('push','ecx') and ins(source+8)==('push','edx') and
                    ins(source+9)==('call','0x81f960') and
                    ins(0x41f96a)==('mov','ebx, dword ptr [ebp + 0x14]') and
                    ins(0x41f9ad)==('lea','eax, [edi + edi*4]') and
                    ins(0x41f9b0)==('lea','eax, [ecx + eax*4]') and ins(0x41f9be)==('call','ebx'),
                    'bad five-word sort')
            field,after='0x10',0x41f9c0
        require(ins(source)==('push',hex(BASE+pc)) and ins(source+5)==('dec','eax') and
                ins(source+6)==('push','eax') and ins(after)==('mov','cl, byte ptr [eax]') and
                ins(after+2)==('add','esp, 0xc') and
                [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+35],BASE+pc)]==[
                ('mov','eax, dword ptr [esp + 8]'),('fld',f'dword ptr [eax + {field}]'),
                ('mov','ecx, dword ptr [esp + 0xc]'),('fcomp',f'dword ptr [ecx + {field}]'),
                ('fnstsw','ax'),('test','ah, 5'),('mov','eax, dword ptr [esp + 4]'),
                ('jp',hex(BASE+pc+30)),('mov','cl, 1'),('mov','byte ptr [eax], cl'),('ret',''),
                ('xor','cl, cl'),('mov','byte ptr [eax], cl'),('ret','')],'bad float comparator')
    elif row['kind'] in ('list-sort-order','inventory-sort'):
        inventory=row['kind']=='inventory-sort'
        receiver=('lea','ecx, [esp + 0x44]') if inventory else ('mov','ecx, edi')
        require(ins(source)==('push',hex(BASE+pc)) and ins(source+5)==receiver and
                ins(source+(9 if inventory else 7))==('call','0x4e4c90') and
                ins(0xe4ce8)==('mov','dword ptr [edx + eax*4], edi') and
                ins(0xe4cf3)==('mov','ecx, dword ptr [ebp + 8]') and
                [ins(r) for r in (0xe4cf6,0xe4cf7,0xe4cf8,0xe4cf9,0xe4cfb)]==[
                    ('push','ebx'),('push','ecx'),('push','edx'),('mov','ecx, esi'),('call','0x4e4970')] and
                ins(0xe49d6)==('push','eax') and ins(0xe49d7)==('push','ecx') and
                ins(0xe49d8)==('call','dword ptr [esp + 0x28]') and
                ins(0xe49dc)==('add','esp, 8') and ins(0xe49e1)==('jge','0x4e49fb'),'bad list sort')
        if inventory:
            ops={a-BASE:(op,arg) for a,_,op,arg in image.md.disasm_lite(image.data[pc:pc+251],BASE+pc)}
            require((pc,source)==(0x19c3e0,0x19cfdb) and [ops.get(a) for a in (
                0x19c3e0,0x19c3e4,0x19c3e9,0x19c3ec,0x19c3f0,0x19c402,0x19c40c,0x19c41e,
                0x19c42e,0x19c430,0x19c432,0x19c43f,0x19c47e,0x19c484,0x19c4d1,0x19c4d5,
                0x19c4d7,0x19c4da)]==[
                ('mov','eax, dword ptr [esp + 4]'),('mov','ecx, dword ptr [esp + 8]'),
                ('mov','esi, dword ptr [eax]'),('mov','edi, dword ptr [ecx]'),
                ('call','0x47d3a0'),('call','0x58b480'),('call','0x47d3a0'),('call','0x58b480'),
                ('cmp','eax, ecx'),('jg','0x59c47d'),('jl','0x59c4d0'),('call','0x577890'),
                ('mov','eax, 1'),('ret',''),('or','eax, 0xffffffff'),('ret',''),
                ('xor','eax, eax'),('ret','')],'bad inventory comparison')
            return pc,source
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+27],BASE+pc)]==[
            ('mov','eax, dword ptr [esp + 4]'),('mov','ecx, dword ptr [esp + 8]'),
            ('mov','eax, dword ptr [eax + 4]'),('mov','ecx, dword ptr [ecx + 4]'),
            ('cmp','eax, ecx'),('jbe',hex(BASE+pc+22)),('or','eax, 0xffffffff'),('ret',''),
            ('sbb','eax, eax'),('neg','eax'),('ret','')],'bad descending unsigned predicate')
    elif row['kind']=='controller-array':
        require(source==0x329a07 and ins(0x562f7a)==('mov','esi, dword ptr [ebp + 8]') and
                ins(0x562f7d)==('mov','ecx, esi') and ins(0x562f7f)==('call','dword ptr [ebp + 0x14]') and
                ins(0x562f82)==('add','esi, dword ptr [ebp + 0xc]'),'bad controller array loop')
        for at,count,first in [(source,'edi','ebx'),(0x329ad5,'esi','edi')]:
            require(ins(at-5)==('push','0x75e9e0') and ins(at)==('push',hex(BASE+pc)) and
                    ins(at+5)==('push',count) and ins(at+6)==('lea',first+', [eax + 4]') and
                    ins(at+9)==('push','0x30') and ins(at+11)==('push',first) and
                    ins(at+12)==('mov','dword ptr [eax], '+count) and
                    ins(at+14)==('call','0x962f5b'),'bad controller array layout')
        require([i[2:] for i in image.md.disasm_lite(image.data[pc:pc+18],BASE+pc)]==[
            ('push','esi'),('mov','esi, ecx'),('call','0x725b10'),('mov','dword ptr [esi], 0xa3d8b0'),
            ('mov','eax, esi'),('pop','esi'),('ret','')],'bad controller element')
    elif row['kind']=='embedded-array':
        require(ins(source-5)==('push','0x546310') and ins(source)==('push',hex(BASE+pc)) and
                ins(source+5)==('push','4') and ins(source+7)==('mov','esi, ecx') and
                ins(source+9)==('push','0x18') and ins(source+11)==('lea','eax, [esi + 8]') and
                ins(source+14)==('push','eax') and ins(source+15)==('call','0x962f5b') and
                ins(0x562f7f)==('call','dword ptr [ebp + 0x14]'),'bad embedded array constructor')
    elif row['kind']=='io-task-release':
        table=int(row['tableVA'],16)
        require(ins(0x4522db)==('call','0x880e00') and ins(0x4522e0)==('mov','esi, eax') and
                ins(source)==('mov','dword ptr [0xb4f3a8], esi') and
                ins(0x480e50)==('mov',f'dword ptr [esi], {table:#x}') and
                table==0xa5a80c and word(image.data,table-BASE)==BASE+pc,'invalid IO task owner')
        require(ins(0x4523d6)==('mov','ecx, dword ptr [0xb4f3a8]') and
                ins(0x4523de)==('je','0x8523f0') and ins(0x4523e0)==('mov','edx, dword ptr [ecx]') and
                ins(0x4523e2)==('push','1') and ins(0x4523e4)==('call','dword ptr [edx]') and
                ins(0x4523e6)==('mov','dword ptr [0xb4f3a8], 0'),'invalid IO task release')
        verify_destructor(image,pc,table)
    elif row['kind']=='io-task':
        table=int(row['tableVA'],16)
        require(table==0xa5a80c and ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(0x480e9a)==('mov',f'dword ptr [esi + 0x1c], {table+16:#x}') and
                word(image.data,table+4-BASE)==BASE+pc and
                ins(0x3246e)==('cmp','dword ptr [ecx + 4], 2') and ins(0x32472)==('je','0x432479') and
                ins(0x32474)==('mov','eax, dword ptr [ecx]') and
                ins(0x32476)==('call','dword ptr [eax + 4]'),'bad IOManager task dispatch')
        verify_destructor(image,word(image.data,table-BASE)-BASE,table)
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+10],BASE+pc)]==[
                ('mov','eax, dword ptr [ecx + 0x14]'),('push','eax'),('call','0x8809d0'),('ret','')],
                'bad IOManager task entry')
    elif row['kind']=='texture-search':
        require(ins(source)==('mov','dword ptr [eax], 0xa3a468') and
                ins(0x2f8270)==('mov','dword ptr [ecx], 0xa3a468') and
                word(image.data,0x63a470)==BASE+pc and
                ins(0x33f08e)==('call','dword ptr [edx + 4]') and
                ins(0x33f091)==('mov','eax, dword ptr [edi]') and ins(0x33f093)==('push','0x104') and
                ins(0x33f098)==('lea','ecx, [esp + 0x54]') and ins(0x33f09c)==('push','ecx') and
                ins(0x33f09d)==('mov','ecx, edi') and ins(0x33f09f)==('call','dword ptr [eax + 8]'),
                'invalid path iterator dispatch')
    elif row['kind']=='inflate-callback':
        allocate=source==0x2c885
        field=0x20 if allocate else 0x24
        require((allocate or source==0x2c88c) and
                ins(0x2c87b)==('push','0x38') and ins(0x2c87f)==ins(0x4affa)==('push','0x9f1d44') and
                ins(source)==('mov',f'dword ptr [edi + {field:#x}], {BASE+pc:#x}') and
                ins(0x4b00c if allocate else 0x4b014)==('mov',f'dword ptr [esp + {field+32:#x}], {BASE+pc:#x}') and
                ins(0x2c89b)==ins(0x4b028)==('call','0x70a950'),'bad inflate callback pair')
        if allocate:
            require(ins(0x30a8ce)==('mov','eax, dword ptr [esi + 0x28]') and
                    ins(0x30a8d1)==('push','0x1ba8') and ins(0x30a8d6)==('push','1') and
                    ins(0x30a8d8)==('push','eax') and ins(0x30a8d9)==('call','dword ptr [esi + 0x20]') and
                    ins(0x30a8dc)==('add','esp, 0xc'),'bad inflate allocation')
        else:
            require(all(ins(r)==('call','dword ptr [esi + 0x24]') and ins(r+3)==('add','esp, 8')
                        for r in (0x30a92f,0x30be80)),'bad inflate release')
    elif row['kind']=='file-handler':
        handlers={0x31d96:(0x30bff0,0xad09e8,0x3061a1,12),0x31da0:(0x30c050,0xad09ec,0x4508d0,8)}
        require(source in handlers,'unknown file handler')
        setter,slot,caller,cleanup=handlers[source]
        dispatch=setter-0x40
        mem=f'dword ptr [{slot:#x}]'
        require(ins(source)==('push',hex(BASE+pc)) and ins(source+5)==('call',hex(BASE+setter)) and
                ins(setter)==('mov','eax, dword ptr [esp + 4]') and ins(setter+4)==('test','eax, eax') and
                ins(setter+6)==('mov',f'{mem}, {BASE+dispatch+16:#x}') and
                ins(setter+16)==('je',hex(BASE+setter+23)) and ins(setter+18)==('mov',f'{mem}, eax') and
                ins(setter+23)==('ret','') and ins(dispatch)==('jmp',mem) and
                ins(caller)==('call',hex(BASE+dispatch)) and
                ins(caller+(7 if cleanup==12 else 5))==('add','esp, 0xc' if cleanup==12 else 'esp, 8'),
                'bad file handler registration')
    elif row['kind']=='ni-light-update':
        table=int(row['tableVA'],16)
        init=int(row['crtRva'],16)
        t=table-BASE
        require(table%4==0 and inside(RDATA,t-4,144) and word(image.data,t-4)==0 and
                ins(init+5)==('push',hex(table+34*4)) and
                ins(source-0x32)==('lea','eax, [esi + 0x300]') and
                ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(source+6)==('mov','eax, esi'),'bad light receiver')
        verify_ni_type(image,row['class'],ins,init,word(image.data,t+4)-BASE)
        require(ins(0x2fd3a7)==('mov','edx, dword ptr [esi]') and
                ins(0x2fd3a9)==ins(0x2fd3b0)==('mov','ecx, esi') and
                ins(0x2fd3ab)==('call','dword ptr [edx + 0x74]') and
                ins(0x2fd3ae)==('mov','eax, dword ptr [esi]') and
                ins(0x2fd3b2)==('call','dword ptr [eax + 0x78]') and
                word(image.data,t+0x74)==BASE+pc and word(image.data,t+0x78)==0x463110 and
                ins(0x63110)==('ret',''),'bad light update slots')
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+52],BASE+pc)]==[
                ('push','esi'),('mov','esi, ecx'),('call','0x706ab0'),
                ('mov','eax, dword ptr [esi + 0x14c]'),('mov','dword ptr [esi + 0x300], eax'),
                ('mov','ecx, dword ptr [esi + 0x158]'),('mov','dword ptr [esi + 0x304], ecx'),
                ('mov','edx, dword ptr [esi + 0x164]'),('mov','dword ptr [esi + 0x308], edx'),
                ('inc','dword ptr [esi + 0x20c]'),('pop','esi'),('ret','')],'bad light direction')
    elif row['kind']=='ni-data-release':
        table=int(row['tableVA'],16)
        init=int(row['crtRva'],16)
        call=int(row['callRva'],16)
        require(table==0xa3f038 and ins(source)==ins(0x33d81a)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(init+5)==('push',hex(table+35*4)) and word(image.data,table-BASE)==BASE+pc,
                'bad geometry data table')
        verify_ni_type(image,'NiTriShapeData',ins,init,word(image.data,table-BASE+4)-BASE)
        verify_destructor(image,pc,table)
        require(ins(call-39)==('mov','edi, dword ptr [esi + 0x208]') and
                ins(call-33)==('mov','ebp, dword ptr [0x9eb07c]') and
                ins(call-24)==('test','edi, edi') and ins(call-22)==('je',hex(BASE+call+12)) and
                ins(call-20)==('lea','eax, [edi + 4]') and ins(call-17)==('push','eax') and
                ins(call-16)==('call','ebp') and ins(call-14)==('test','eax, eax') and
                ins(call-12)==('jne',hex(BASE+call+2)) and ins(call-10)==('test','edi, edi') and
                ins(call-8)==('je',hex(BASE+call+2)) and ins(call-6)==('mov','edx, dword ptr [edi]') and
                ins(call-4)==('push','1') and ins(call-2)==('mov','ecx, edi') and
                ins(call)==('call','dword ptr [edx]'),'bad geometry data release')
    elif row['kind']=='ni-type-query':
        # A shared base destructor cannot bound the entire derived table.
        # Verify just the slot whose result is compared to the CRT descriptor.
        table=int(row['tableVA'],16)
        init=int(row['crtRva'],16)
        require(table%4==0 and inside(RDATA,table-BASE,8) and
                ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(source+6)==('mov','eax, esi') and word(image.data,table-BASE+4)==BASE+pc,
                'bad type query receiver')
        desc=verify_ni_type(image,row['class'],ins,init,pc)
        if row['class']=='NiDirectionalLight':
            require(desc==0xb48ec0 and ins(init)==('push','0xb49304') and
                    ins(0x468659)==('mov','edx, dword ptr [edi]') and
                    ins(0x46865b)==('mov','ecx, edi') and
                    ins(0x46865d)==('call','dword ptr [edx + 4]') and
                    ins(0x468664)==('cmp','eax, 0xb49458') and
                    ins(0x46866b)==('mov','eax, dword ptr [eax + 4]') and
                    ins(0x468670)==('jne','0x868664'),'unverified light type lookup')
            return pc,source
        require(ins(0x181888)==('push','eax') and ins(0x181889)==('push',hex(desc)) and
                ins(0x18188e)==('call','0x554950') and ins(0x181893)==('add','esp, 8') and
                ins(0x154951)==('mov','esi, dword ptr [esp + 0xc]') and
                ins(0x15495d)==('mov','eax, dword ptr [esi]') and ins(0x15495f)==('mov','ecx, esi') and
                ins(0x154961)==('call','dword ptr [eax + 4]') and
                ins(0x154968)==('mov','ecx, dword ptr [esp + 8]') and
                ins(0x154970)==('cmp','eax, ecx') and ins(0x154972)==('je','0x554985') and
                ins(0x154974)==('mov','eax, dword ptr [eax + 4]') and ins(0x154979)==('jne','0x554970'),
                'unverified type query')
    elif row['kind']=='thread-entry':
        imports={int(i['iatRva'],16)+BASE:(i['dll'],i['name'],i['stackWords'])
                 for i in json.loads((pe.CONFIG/'imports.json').read_bytes())}
        require(imports.get(0x9eb0f8)==('kernel32.dll','CreateThread',6) and
                ins(source)==('push',hex(BASE+pc)) and ins(source+5)==ins(source+7)==('push','0') and
                ins(source+9)==('call','dword ptr [0x9eb0f8]'),'bad thread creation')
        if pc==0x10900:
            require(source==0x1093c and ins(source-12)==('push','ecx') and
                    ins(source-11)==('mov','ecx, dword ptr [esp + 8]') and
                    ins(source-7)==('lea','eax, [esp]') and ins(source-4)==('push','eax') and
                    ins(source-3)==('push','4') and ins(source-1)==('push','ecx') and
                    ins(0x10954)==('mov','dword ptr [0xad5448], eax') and
                    imports.get(0x9eb0e8,())[:2]==('kernel32.dll','ResumeThread') and
                    ins(0x10982)==('mov','edx, dword ptr [0xad5448]') and
                    ins(0x10988)==('add','esp, 4') and ins(0x1098b)==('push','edx') and
                    ins(0x1098c)==('call','dword ptr [0x9eb0e8]'),'bad movie thread handoff')
            require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+0x25],BASE+pc)]==[
                    ('mov','eax, dword ptr [esp + 4]'),('push','eax'),('call','0x410800'),
                    ('mov','al, byte ptr [0xad5444]'),('add','esp, 4'),('test','al, al'),
                    ('jne','0x410920'),('mov','dword ptr [0xad5448], 0'),('xor','eax, eax'),('ret','4')],
                    'bad movie thread thunk')
            return pc,source
        require(imports.get(0x9eb0b8)==('kernel32.dll','WaitForSingleObject',2) and
                ins(source-7)==('lea','eax, [esi + 0x10]') and ins(source-4)==('push','eax') and
                ins(source-3)==('push','0') and ins(source-1)==('push','esi') and
                ins(source+17)==('mov','dword ptr [esi + 8], eax'),'bad thread creation')
        require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[pc:pc+15],BASE+pc)]==[
                ('mov','eax, dword ptr [esp + 4]'),('mov','ecx, dword ptr [eax]'),('push','0'),
                ('push','eax'),('call','dword ptr [ecx + 4]'),('ret','4')],'bad thread thunk')
        require(ins(0x2e26e)==ins(0x2e2de)==('mov','dword ptr [esi], 0x9f20fc') and
                word(image.data,0x5f2100)==0x42e310 and pe.hx(0x2e310) in mapping and
                ins(0x2e336)==('push','-1') and ins(0x2e338)==('push','eax') and
                ins(0x2e339)==('call','dword ptr [0x9eb0b8]'),'bad initial worker method')
    elif row['kind']=='argument':
        require(ins(source)==('push',hex(BASE+pc)),'argument evidence mismatch')
    else:
        raise ValueError('unsupported entry evidence')
    return pc,source


def copy_tables(image,graph,delta=0):
    """Review only the six bounded table families of the pinned CRT memmove."""
    # The misaligned path excludes zero. The backwards word path negates
    # ECX before indexing. These bases can overlap the jump instruction.
    for site,reg,base,lo,hi,low_target,high_target in (
        (0x9652a5,'edx',0x9653bc, 0,3,0x9653cc,0x96540c),
        (0x9652bd,'eax',0x9652d0, 1,3,0x9652e0,0x965350),
        (0x9652cc,'ecx',0x965350, 0,7,0x965370,0x9653bc),
        (0x96542b,'edx',0x965558, 0,3,0x965568,0x9655b0),
        (0x965436,'ecx',0x965508,-7,0,0x96550c,0x965558),
        (0x965451,'eax',0x96545c, 1,3,0x96546c,0x9654ec),
    ):
        site,base,low_target,high_target=(x+delta for x in (site,base,low_target,high_target))
        r=site-BASE
        require(r+7<=len(graph.sizes) and graph.sizes[r]==INTERIOR and
                list(image.md.disasm_lite(image.data[r:r+7],site))==
                [(site,7,'jmp',f'dword ptr [{reg}*4 + {base:#x}]')],'copy table dispatch changed')
        targets=[]
        for index in range(lo,hi+1):
            slot=base-BASE+4*index
            target=word(image.data,slot)
            require(not any(graph.sizes[slot:slot+4]) and low_target<=target<high_target,
                    'invalid copy table slot')
            graph.sizes[slot:slot+4]=bytes([TABLE])*4
            targets.append(target-BASE)
        require(len(set(targets))==len(targets),'aliased copy table target')
        for target in targets:
            graph.add(target,'copy-table',r)


def inflate_states(image,graph):
    """Check both dispatches and reserve their contiguous payload before walking."""
    def code(a,b):
        return [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[a:b],BASE+a)]
    site,inner,table=0x30ab14,0x30b0e9,0x30bdc0
    # The initial CFG only knew the error return. A success branch joins
    # its epilogue after the five-byte error code assignment. Re-decode this
    # single old block so the graph splits it at a real instruction boundary.
    old=0x30bc68
    require(old in graph.known and code(old,old+13)==[
            ('mov','eax, 0xfffffffe'),('pop','edi'),('pop','esi'),('pop','ebp'),
            ('pop','ebx'),('add','esp, 0x38'),('ret','')] and
            code(0x30bd94,0x30bd9a)==[('jne','0x70bc6d')],'invalid shared inflate return')
    graph.known.remove(old)
    graph.sizes[old:old+13]=bytes(13)
    graph.leaders[old]=0
    graph.add(old,'inflate-error',0x30ab0e)
    run=code(0x30aae9,site+7)
    require(site in graph.known and len(run)==11 and
            run[:2]==[('mov','eax, dword ptr [ebx]'),('cmp','eax, 0x1c')] and
            all(op=='mov' and re.fullmatch(r'dword ptr \[esp \+ 0x[0-9a-f]+\], (ecx|esi|edi|edx|0)',arg)
                for op,arg in run[2:-2]) and
            run[-2:]==[('ja','0x70bc68'),('jmp','dword ptr [eax*4 + 0x70bdc0]')],
            'bad inflate state guard')
    require(code(0x30b0db,inner+7)==[
            ('mov','eax, edx'),('and','eax, 3'),('dec','ebp'),('cmp','eax, 3'),
            ('mov','dword ptr [ebx + 4], ecx'),('ja','0x70b15c'),
            ('jmp','dword ptr [eax*4 + 0x70be34]')],'bad inflate block guard')
    entries=[word(image.data,table+4*i)-BASE for i in range(33)]
    require(entries[0]==site+7 and len(set(entries))==33 and
            all(site+7<=t<table and not 0x30b0db<t<inner+7 for t in entries[:29]) and
            all(inner+7<=t<0x30b15c for t in entries[29:]) and
            not any(graph.sizes[table:table+132]),'bad inflate jump tables')
    graph.sizes[table:table+132]=bytes([TABLE])*132
    for t in entries[:29]:
        graph.add(t,'inflate-state',site)
    graph.walk()
    require(inner in graph.switch_sites and not any(0x30b0db<t<=inner for t in graph.direct),
            'unreachable or unguarded block selector')
    for t in entries[29:]:
        graph.add(t,'inflate-block',inner)


def menu_factory(image,graph,row,ins):
    # Installing the SEH frame between CMP and JA preserves the flags, but
    # prevents the generic adjacent-instruction matcher from seeing the bound.
    site=int(row['sourceRva'],16)
    table=int(row['tableVA'],16)-BASE
    require(site==0x17b367 and table==0x17bd6c and
            ins(site-25)==('mov','eax, dword ptr [esp + 0x10]') and
            ins(site-21)==('add','eax, 0xfffffc17') and ins(site-16)==('cmp','eax, 0x32') and
            ins(site-13)==('mov','dword ptr fs:[0], esp') and ins(site-6)==('ja','0x57bd4b') and
            ins(site)==('jmp','dword ptr [eax*4 + 0x57bd6c]') and
            ins(0x17bd4b)==('push','0xa265c0') and ins(0x17bd50)==('call','0x4046e0') and
            ins(0x17bd5b)==('xor','eax, eax') and ins(0x17bd67)==('ret','4'),
            'bad menu class guard')
    end=table+51*4
    slots=[word(image.data,r)-BASE for r in range(table,end,4)]
    targets=sorted(set(slots))
    require(not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]) and
            len(targets)==48 and targets[0]==site+7 and targets[-1]==0x17bd4b and
            [i for i,r in enumerate(slots) if r==targets[-1]]==[28,30,32,49] and
            slots[6]==0x17b4ea,'bad menu table')
    constructors={}
    for state,(r,limit) in enumerate(zip(targets,targets[1:])):
        ops=[(m,a) for _,_,m,a in image.md.disasm_lite(image.data[r:limit],BASE+r)]
        require(len(ops)==13 and ops[0][0]=='push' and ops[0][1].startswith('0x') and
                0<int(ops[0][1],16)<=65536 and ops[1:5]==[
                  ('call','0x401ea0'),('add','esp, 4'),('mov','dword ptr [esp + 0x10], eax'),('test','eax, eax')] and
                ops[5]==('mov',f'dword ptr [esp + 8], {state if state<10 else hex(state)}') and
                ops[6:8]==[('je','0x57bd58'),('mov','ecx, eax')] and
                ops[8][0]=='call' and ops[8][1].startswith('0x') and
                0x401000<=int(ops[8][1],16)<0x9eb000 and int(ops[8][1],16)%16==0 and
                ops[9:]==[('mov','ecx, dword ptr [esp]'),('mov','dword ptr fs:[0], ecx'),
                          ('add','esp, 0xc'),('ret','4')],'bad menu constructor or unwind state')
        constructors[1001+slots.index(r)]=int(ops[8][1],16)-BASE
    # Failed allocations share the default epilogue, after the latter's
    # stack adjustment for the diagnostic call. Re-split the one old block.
    old=0x17bd55
    require(old in graph.known and not any(graph.leaders[old+1:old+21]) and
            ins(old)==('add','esp, 4') and ins(old+3)==('mov','ecx, dword ptr [esp]') and
            ins(old+8)==('mov','dword ptr fs:[0], ecx') and ins(old+15)==('add','esp, 0xc'),
            'invalid menu epilogue')
    graph.known.remove(old)
    graph.sizes[old:old+21]=bytes(21)
    graph.leaders[old]=0
    graph.add(old,'menu-default',0x17bd50)
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets[:-1]:
        graph.add(r,'menu-factory',site)
    return constructors


def new_game_message(image,graph,ins):
    # MainMenu ID 3 supplies the callback to the varargs MessageMenu builder.
    # Builder stores the callback and the first button index separately.
    require(ins(0x1a80be)==('push','1') and ins(0x1a80c0)==('push','0x5a7940') and
            ins(0x1a80c5)==('push','edx') and ins(0x1a80c6)==('call','0x56d020') and
            ins(0x16d0cc)==('call','0x5adf70') and
            ins(0x1ae0bb)==('mov','edx, dword ptr [esp + 0x3c]') and
            ins(0x1ae0c6)==('mov','dword ptr [ebp + 0x5c], edx') and
            ins(0x1ae1fb)==('mov','cl, byte ptr [esp + 0x40]') and
            ins(0x1ae203)==('mov','byte ptr [ebp + 0x60], cl') and
            ins(0x1adbc4)==('mov','ecx, dword ptr [esi + 0x5c]') and
            ins(0x1adbc7)==('mov','dword ptr [eax + 0xb4], ecx'),'bad new game callback')
    require(ins(0x1ae4b6)==('mov','cl, byte ptr [edi + 0x60]') and
            ins(0x1ae4b9)==('add','cl, bl') and ins(0x1ae4bb)==('sub','cl, 4') and
            ins(0x1ae4c1)==('mov','byte ptr [eax + 0xb0], cl') and
            ins(0x1ae4c7)==('call','0x5adbf0'),'bad message button result')
    graph.add(0x1a7940,'new-game-message',0x1a80c0)
    require(ins(0x1bd89f)==('cmp','ebp, 0x5a') and ins(0x1bd8a2)==('jne','0x5bd7e2') and
            ins(0x1be080)==('test','eax, eax') and ins(0x1be082)==('je','0x5be13b') and
            ins(0x1be088)==('test','bl, bl') and ins(0x1be08a)==('jne','0x5be13b') and
            ins(0x1be116)==('push','1') and ins(0x1be118)==('push','0x5b4730') and
            ins(0x1be11d)==('push','esi') and ins(0x1be11e)==('call','0x56d020'),
            'bad race confirmation dialog')
    graph.add(0x1b4730,'race-message',0x1be118)


def verify_race_reply(image,ins):
    require(ins(0x1b4730)==('push','0x40c') and ins(0x1b4735)==('call','0x57cf10') and
            ins(0x1b473f)==('je','0x5b4771') and ins(0x1b4743)==('push','0xabe8f8') and
            ins(0x1b4748)==('push','0xab5a2c') and ins(0x1b4751)==('call','0x57cb90') and
            ins(0x1b4757)==('call','0x96183e') and ins(0x1b4761)==('je','0x5b4771') and
            ins(0x1b4763)==('call','0x56d100') and ins(0x1b4768)==('cmp','al, 2') and
            ins(0x1b476a)==('jne','0x5b4771') and ins(0x1b476c)==('jmp','0x5b4140') and
            ins(0x1b4771)==('ret','') and image.data[0x6be900:0x6be912]==b'.?AVRaceSexMenu@@\0' and
            image.data[0x6b5a34:0x6b5a3f]==b'.?AVMenu@@\0','bad race confirmation callback')


def gameplay_actions(image,graph,ins):
    # PUSH ESI / MOV ESI, ECX preserve the CMP flags and PUSH EBX preserves EAX.
    site=0x196184
    require(ins(0x196170)==('mov','eax, dword ptr [esp + 4]') and
            ins(0x196174)==('add','eax, -3') and ins(0x196177)==('cmp','eax, 7') and
            ins(0x19617a)==('push','esi') and ins(0x19617b)==('mov','esi, ecx') and
            ins(0x19617d)==('ja','0x59643b') and ins(0x196183)==('push','ebx') and
            ins(site)==('jmp','dword ptr [eax*4 + 0x596440]') and
            not any(0x196174<r<=site for r in graph.direct),'bad gameplay dispatch')
    table,end=0x196440,0x196460
    targets=[0x1961f3,0x196227,0x19625b,0x196290,0x1962c5,0x1962fa,0x19631c,0x19618b]
    require(not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]) and
            [word(image.data,i)-BASE for i in range(table,end,4)]==targets,'bad gameplay actions')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for target in targets:
        graph.add(target,'gameplay-action',site)


def menu_events(image,graph,row,ins):
    # PUSH ESI separates the unsigned bounds check from the indexed jump.
    # The main menu sends 4 on hover. Keep both shared destinations.
    site=int(row['eventCallRva'],16)
    require(site==0x17266f and ins(0x1af330)==('push','4') and
            ins(0x1af332)==('call','0x572650') and
            ins(0x172660)==('mov','eax, dword ptr [esp + 4]') and
            ins(0x172664)==('dec','eax') and ins(0x172665)==('cmp','eax, 0x23') and
            ins(0x172668)==('ja','0x5728bd') and ins(0x17266e)==('push','esi') and
            ins(site)==('jmp','dword ptr [eax*4 + 0x5728c0]') and
            not any(0x172665<r<=site for r in graph.direct),'bad menu event dispatch')
    table,end=0x1728c0,0x172950
    targets=[word(image.data,i)-BASE for i in range(table,end,4)]
    require(not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]) and
            hashlib.sha256(image.data[table:end]).hexdigest()==row['eventTableSha256'] and
            len(set(targets))==34 and targets[3]==0x1726ba and
            all(0x172676<=r<0x172898 for r in targets),'bad menu event table')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for target in sorted(set(targets)):
        graph.add(target,'menu-event',site)


def race_character(image,row,ins,methods):
    site=int(row['characterCallRva'],16)
    require(site==0x176980 and ins(site-14)==('call','0x57cb90') and
            ins(site-9)==('test','eax, eax') and ins(site-7)==('je','0x57698b') and
            ins(site-5)==('mov','edx, dword ptr [eax]') and ins(site-3)==('push','edi') and
            ins(site-2)==('mov','ecx, eax') and ins(site)==('call','dword ptr [edx + 0x30]') and
            ins(site+3)==('test','al, al') and ins(site+5)==('jne','0x576a1b'),
            'bad menu character dispatch')
    require(ins(methods[1036][-1])==('mov','dword ptr [esi], 0xa29ab4') and
            word(image.data,0x629ae4)==0x5b4990,'bad RaceSexMenu character slot')
    return 0x1b4990


def race_editor(image,ins):
    require(ins(0x1bd7c9)==('cmp','ebp, 0xa') and ins(0x1bd7cc)==('jne','0x5bd89d') and
            ins(0x1bd7d4)==('call','0x5b3fb0') and
            ins(0x1b4993)==('mov','ecx, dword ptr [esi + 0x8ec]') and
            ins(0x1b4999)==('call','0x570f90') and ins(0x1b49a0)==('je','0x5b49bf') and
            ins(0x1b49ac)==('push','eax') and ins(0x1b49ad)==('call','0x5750e0') and
            ins(0x1b49b4)==('call','0x5b4940'),'bad name focus or character route')
    targets=(0x17517d,0x1751db,0x1751ef,0x175215,0x175215,0x175203,
             0x1751e7,0x1751b1,0x17520f,0x175289,0x175289)
    require(ins(0x175165)==('lea','ecx, [edx - 0x80000000]') and
            ins(0x17516b)==('cmp','ecx, 0xa') and ins(0x17516e)==('push','esi') and
            ins(0x17516f)==('push','edi') and ins(0x175170)==('ja','0x575215') and
            ins(0x175176)==('jmp','dword ptr [ecx*4 + 0x5752a4]') and
            all(word(image.data,0x1752a4+4*i)==BASE+r for i,r in enumerate(targets)),
            'bad editor key switch')
    return sorted(set(targets))


def menu_input(image,row,ins,methods):
    # The receiver and the tile live in consecutive InterfaceManager fields.
    # Both sites convert trait 0xfa8 and pass (id, tile) to the same owner.
    for base,reg,slot in ((0x175a98,'ebx',12),(0x175b99,'edi',16)):
        require(ins(base)==('mov','ecx, dword ptr [esi + 0x98]') and
                ins(base+6)==('mov','eax, dword ptr [esi + 0x9c]') and
                ins(base+12)==('mov',f'{reg}, dword ptr [eax]') and
                ins(base+14)==('push','ecx') and ins(base+15)==('push','0xfa8') and
                ins(base+20)==('call','0x57c6b0') and ins(base+25)==('call','0x9610c4') and
                ins(base+30)==('mov','ecx, dword ptr [esi + 0x9c]') and
                ins(base+36)==('push','eax') and
                ins(base+37)==('call',f'dword ptr [{reg} + {slot:#x}]'),'bad menu mouse dispatch')
    site=int(row['pressCallRva'],16)
    require(site==0x175c26 and ins(0x175bf3)==('mov','ecx, dword ptr [esi + 0x98]') and
            ins(0x175bf9)==('test','ecx, ecx') and ins(0x175bfb)==('je','0x575c2e') and
            ins(0x175bfd)==('mov','eax, dword ptr [esi + 0x9c]') and
            ins(0x175c03)==('test','eax, eax') and ins(0x175c05)==('je','0x575c2e') and
            ins(0x175c07)==('cmp','dword ptr [eax + 0x24], 1') and ins(0x175c0b)==('jne','0x575c2e') and
            ins(0x175c0d)==('mov','edi, dword ptr [eax]') and ins(0x175c0f)==('push','ecx') and
            ins(0x175c10)==('push','0xfa8') and ins(0x175c15)==('call','0x57c6b0') and
            ins(0x175c1a)==('call','0x9610c4') and ins(0x175c1f)==('mov','ecx, dword ptr [esi + 0x9c]') and
            ins(0x175c25)==('push','eax') and ins(site)==('call','dword ptr [edi + 8]') and
            word(image.data,0x629abc)==0x5b4060 and word(image.data,0x629ad4)==0x5b4780,
            'bad RaceSexMenu press or hold dispatch')
    entries={0x1b4060,0x1b4780}
    for menu,table,reg,slots in ((1036,0xa29ab4,'esi',(0x5bd760,0x597010,0x597010)),
                                 (1044,0xa291a4,'esi',(0x5a8050,0x5af330,0x597010)),
                                 (1015,0xa29694,'esi',(0x5aefb0,0x597010,0x597010)),
                                 (1001,0xa2952c,'esi',(0x5ae470,0x5ade10,0x5adf30)),
                                 (1020,0xa282e4,'esi',(0x596170,0x595e50,0x595e80))):
        require(ins(methods[menu][-1])==('mov',f'dword ptr [{reg}], {table:#x}') and
                tuple(word(image.data,table-BASE+i) for i in (12,16,20))==slots,
                'bad menu mouse slots')
        entries.update(r-BASE for r in slots)
    require(ins(0x17678e)==('mov','eax, dword ptr [esi + 0x9c]') and
            ins(0x176798)==('mov','ecx, dword ptr [esi + 0x98]') and
            ins(0x17679e)==('mov','edi, dword ptr [eax]') and
            ins(0x1767a0)==('push','ecx') and ins(0x1767a1)==('push','0xfa8') and
            ins(0x1767a6)==('call','0x57c6b0') and ins(0x1767ab)==('call','0x9610c4') and
            ins(0x1767b0)==('mov','ecx, dword ptr [esi + 0x9c]') and
            ins(0x1767b6)==('push','eax') and ins(0x1767b7)==('call','dword ptr [edi + 0x20]') and
            word(image.data,0x628304)==0x595c60,'bad gameplay held mouse event')
    entries.add(0x195c60)
    require(int(row['mouseCallRva'],16)==0x175abd and
            [word(image.data,0x1a8154+4*i) for i in range(6)]==
            [0x5a8075,0x5a80a2,0x5a80d2,0x5a80ed,0x5a8103,0x5a8119],
            'bad MainMenu action targets')
    return sorted(entries)


def menu_methods(image,constructors,row,ins):
    call=int(row['idCallRva'],16)
    # Each derived class must independently identify the same menu as the
    # factory. Check the ID, tile binding and deleting slots on that table.
    require(len(constructors)==47 and ins(call-7)==('mov','edi, dword ptr [esi + 0x44]') and
            ins(call-4)==('mov','eax, dword ptr [edi]') and ins(call-2)==('mov','ecx, edi') and
            ins(call)==('call','dword ptr [eax + 0x34]') and
            ins(call+10)==('mov','dword ptr [edi + 0x20], eax'),'bad menu ID call')
    require(ins(0x17cbba)==('cmp','eax, 0x389') and ins(0x17cbbf)==('jne','0x57cbab') and
            ins(0x17cbc1)==('mov','eax, dword ptr [esi + 0x44]') and
            ins(0x17d29d)==('mov','ecx, edi') and ins(0x17d29f)==('call','0x57cb90') and
            ins(0x17d2a4)==('mov','esi, eax') and ins(0x17d2a6)==('test','esi, esi') and
            ins(0x17d2a8)==('je','0x57d2bc') and ins(0x17d2ae)==('mov','ebx, dword ptr [esi]') and
            ins(0x17d2b0)==('push','edi') and ins(0x17d2b1)==('call','0x9610c4') and
            ins(0x17d2b6)==('push','eax') and ins(0x17d2b7)==('mov','ecx, esi') and
            ins(0x17d2b9)==('call','dword ptr [ebx + 4]'),'bad tile owner or binding call')
    require(ins(0x16f060)==('mov','eax, dword ptr [esi]') and ins(0x16f062)==('push','1') and
            ins(0x16f064)==('mov','ecx, esi') and ins(0x16f066)==('call','dword ptr [eax]'),
            'bad menu deletion call')
    require(ins(0x176d10)==('mov','ecx, dword ptr [edi + 8]') and
            ins(0x176d18)==('mov','edi, dword ptr [edi]') and
            ins(0x176d1c)==('call','0x57cb90') and ins(0x176d21)==('test','eax, eax') and
            ins(0x176d23)==('je','0x576d2c') and ins(0x176d25)==('mov','edx, dword ptr [eax]') and
            ins(0x176d27)==('mov','ecx, eax') and ins(0x176d29)==('call','dword ptr [edx + 0x2c]') and
            ins(0x176d2e)==('jne','0x576d10'),'bad menu update call')
    d=image.data
    methods={}
    for menu,ctor in sorted(constructors.items()):
        for va,_,op,arg in image.md.disasm_lite(d[ctor:ctor+192],BASE+ctor):
            if op!='mov' or not re.fullmatch(r'dword ptr \[e\w\w\], 0x[a-f0-9]+',arg):
                continue
            t=vtable(d,int(arg.split(', ')[1],16)-BASE)
            if t:
                break
        else:
            raise ValueError('missing menu table')
        require(ins(va-BASE)==(op,arg) and len(t['targets']) in (15,16),'bad menu constructor')
        hierarchy=word(d,t['locator']+16)-BASE
        bases=word(d,hierarchy+12)-BASE
        require(word(d,hierarchy+8)==2 and inside(RDATA,bases,8),'bad menu hierarchy')
        parent=word(d,bases+4)-BASE
        require(inside(RDATA,parent,4),'bad menu base')
        name=word(d,parent)-BASE+8
        require(inside(DATA,name,11) and d[name:name+11]==b'.?AVMenu@@\0','not a Menu subclass')
        getter=t['targets'][13]
        require(d[getter:getter+6]==b'\xb8'+menu.to_bytes(4,'little')+b'\xc3','wrong menu ID')
        delete=t['targets'][0]
        verify_destructor(image,delete,int(arg.split(', ')[1],16))
        methods[menu]=(getter,t['targets'][1],delete,t['targets'][11],va-BASE)
    require(methods[1007][2]==0x19ff80,'bad loading menu deletion')
    updates=[r[3] for r in methods.values()]
    require(methods[1004][3]==0x1996f0 and len(set(updates))==28 and
            all(r%16==0 for r in updates) and
            hashlib.sha256(b''.join(r.to_bytes(4,'little') for r in updates)).hexdigest()
            ==row['updatesSha256'],'bad menu updates')
    binders=[r[1] for r in methods.values()]
    require(methods[1004][1]==0x197e00 and len(set(binders))==45 and
            all(r%16==0 for r in binders) and
            hashlib.sha256(b''.join(r.to_bytes(4,'little') for r in binders)).hexdigest()
            ==row['tileBindersSha256'],'bad menu tile binders')
    return methods


def message_replies(image,row,ins):
    # The second argument of the verified varargs message builder is a
    # callback. Two callers set a global after pushing the text pointer.
    stores={0x108ff1:('byte ptr [0xab5904], 0xff',7),
            0x18d683:('dword ptr [0xae2710], 0x33',10)}
    digest=hashlib.sha256()
    entries={}
    for addr in row['messageSites']:
        site=int(addr,16)
        target=word(image.data,site+1)-BASE
        call=site+6
        if site in stores:
            operand,size=stores[site]
            require(ins(call)==('mov',operand),'changed menu message store')
            call+=size
        require(inside(TEXT,target) and target%16==0 and
                ins(site)==('push',hex(BASE+target)) and
                ins(site+5) in [('push',r) for r in ('eax','ecx','edx','esi')] and
                ins(call)==('call','0x56d020'),'bad message reply binding')
        digest.update(image.data[site:call+5])
        entries.setdefault(target,site)
    require(len(entries)==row.get('replyCount',25) and digest.hexdigest()==row['messageSitesSha256'],
            'bad message reply table')
    return entries


def menu_slots(image,row,methods,ins):
    # menu_methods authenticates each factory, constructor, class hierarchy
    # and constant ID. Only the base Menu's 15 slots belong to this ABI.
    base=vtable(image.data,0x625bdc)
    require(base and len(base['targets'])==15 and len(methods)==47,'bad Menu slot count')
    digest=hashlib.sha256()
    entries={}
    for menu in sorted(methods):
        source=methods[menu][-1]
        address=int(ins(source)[1].split(', ')[1],16)-BASE
        payload=image.data[address:address+60]
        digest.update(payload)
        for offset in range(0,60,4):
            target=word(payload,offset)-BASE
            require(inside(TEXT,target) and target%16==0,'bad menu handler')
            entries.setdefault(target,source)
    require(len(entries)==334 and digest.hexdigest()==row['slotsSha256'],'changed menu handler tables')
    return entries


def region_data(image,row,ins):
    require(ins(int(row['sourceRva'],16))==('call','dword ptr [edx + 8]') and
            ins(0x9d56a)==('call','dword ptr [edx + 4]') and
            ins(0x9d56f)==('mov','dword ptr [0xad9c54], eax') and
            ins(0x9d576)==('mov','edx, dword ptr [eax]') and ins(0x9d57d)==('mov','ecx, eax') and
            ins(0x9d58c)==('call','0x452c20'),'bad region data dispatch')
    methods=set()
    # Each table has MSVC RTTI and an independent, constant type getter.
    # Match that type to the factory case before admitting the table.
    cases=[('Weather',0x9d23e,0x49e130,0x9e14d,0x9e15d,0x9fbf94,9),
           ('Map',0x9d273,0x49d6f0,0x9d70d,0x9d717,0x9fbf30,12),
           ('Landscape',0x9d2a4,0x49cbc0,0x9cbdf,0x9cbee,0x9fbeac,11),
           ('Grass',0x9d2d5,0x49c380,0x9c39f,0x9c3ae,0x9fbe40,10),
           ('Sound',0x9d306,0x49e0d0,0x9e0d3,0x9e0da,0x9fbf64,11)]
    for type_id,(name,call,ctor,parent,store,va,count) in enumerate(cases,3):
        table=vtable(image.data,va-BASE)
        require(ins(call)==('call',hex(ctor)) and ins(parent)==('call','0x49c270') and
                ins(store)==('mov',f'dword ptr [esi], {va:#x}') and table and
                len(table['targets'])==count,'bad region constructor')
        label=('.?AVTESRegionData'+name+'@@').encode('ascii')+b'\0'
        start=table['descriptor']+8
        targets=table['targets']
        getter=targets[3]
        require(image.data[start:start+len(label)]==label and targets[2]==0x9c350 and
                image.data[getter:getter+6]==bytes([0xb8,type_id,0,0,0,0xc3]),'bad region type')
        methods.update(targets)
    return sorted(methods)


def region_elements(image,row,ins):
    require(int(row['sourceRva'],16)==0x9df16 and ins(0x9def5)==('lea','edi, [esi + esi*2]') and ins(0x9def8)==('shl','edi, 2') and
            ins(0x9defb)==('push','edi') and ins(0x9defc)==('call','0x401ea0') and
            ins(0x9df01)==('mov','ebx, eax') and ins(0x9df16)==('push','0x49db30') and
            ins(0x9df1b)==('push','esi') and ins(0x9df1c)==('push','0xc') and
            ins(0x9df1e)==('push','ebx') and ins(0x9df1f)==('call','0x401080') and
            ins(0x9df28)==('push','edi') and ins(0x9df29)==('push','ebx') and
            ins(0x9df34)==('call','0x44b6d0'),'bad region array')
    verify_element_loop(ins)
    require([(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[0x9db30:0x9db47],0x49db30)]==[
        ('mov','eax, ecx'),('mov','dword ptr [eax], 0'),('mov','dword ptr [eax + 4], 0xf'),
        ('mov','dword ptr [eax + 8], 0'),('ret','')],'bad region element')
    return [0x9db30]


def schedule_days(image,graph,ins):
    require(ins(0x15b558)==('call','0x402a20') and ins(0x15b565)==('dec','al') and
            ins(0x15b567)==('jns','0x55b56b') and ins(0x15b569)==('mov','al, 6') and
            ins(0x15b56b)==('movsx','edx, byte ptr [esi + 0x2d]') and
            ins(0x15b56f)==('xor','cl, cl') and ins(0x15b571)==('cmp','edx, 0xa') and
            ins(0x15b574)==('pop','esi') and ins(0x15b575)==('ja','0x55b5bd') and
            ins(0x15b577)==('jmp','dword ptr [edx*4 + 0x55b5c4]') and
            ins(0x15b5bd)==('mov','al, cl') and ins(0x15b5bf)==('ret','4'),
            'bad schedule day guard')
    table,end=0x15b5c4,0x15b5f0
    offsets=[0x7e,0x82,0x86,0x8a,0xb7,0xaf,0xa3,0x8e,0x9f,0xa7,0xb3]
    targets=[0x15b500+i for i in offsets]
    require(not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]) and
            [word(image.data,i)-BASE for i in range(table,end,4)]==targets,'bad schedule day table')
    for day,r in enumerate(targets[:7]):
        pred=('cmp',f'al, {day}') if day else ('test','al, al')
        require(next(image.md.disasm_lite(image.data[r:r+2],BASE+r),())[2:]==pred,
                'bad individual day')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets:
        graph.add(r,'schedule-days',0x15b577)


def actor_values(image,graph,ins):
    # Saving ESI preserves the unsigned compare flags. The byte map has a
    # separate zero-result arm for in-range values with no base attribute.
    require(ins(0x10f530)==('mov','edx, dword ptr [esp + 4]') and
            ins(0x10f534)==('xor','eax, eax') and ins(0x10f536)==('cmp','edx, 0x27') and
            ins(0x10f539)==('push','esi') and ins(0x10f53a)==('ja','0x50f66e') and
            ins(0x10f540)==('movzx','esi, byte ptr [edx + 0x50f6c8]') and
            ins(0x10f547)==('jmp','dword ptr [esi*4 + 0x50f684]') and
            ins(0x10f67f)==('pop','esi') and ins(0x10f680)==('ret','4'),'bad actor value guard')
    table,index,end=0x10f684,0x10f6c8,0x10f6f0
    targets=[0x10f5c6,0x10f576,0x10f5da,0x10f54e,0x10f5b2,0x10f562,0x10f59e,0x10f58a,
             0x10f5ee,0x10f611,0x10f601,0x10f621,0x10f67f,0x10f632,0x10f641,0x10f650,0x10f65f]
    require(not any(graph.sizes[table:end]) and
            image.data[index:end]==bytes(range(12))+bytes([12])*21+bytes([13,14,15,16,12,12,12]) and
            [word(image.data,i)-BASE for i in range(table,index,4)]==targets,'bad actor value table')
    for key,r in enumerate(targets[:8]):
        ops=image.md.disasm_lite(image.data[r:r+20],BASE+r)
        require([(op,arg) for _,_,op,arg in ops]==[
            ('push',str(key)),('add','ecx, 0x88'),('call','0x4627b0'),
            ('movzx','eax, al'),('pop','esi'),('ret','4')],'bad base attribute accessor')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets:
        if r!=0x10f67f:
            graph.add(r,'actor-values',0x10f547)


def secondary_pass(image,g,ins):
    # Signed split at 148, then independent unsigned guards. Both sparse
    # ranges share the same fallback to the main renderer.
    require([ins(r) for r in (0x4a6b3f,0x4a6b43,0x4a6b48,0x4a6b4e,0x4a6b54,0x4a6b57,
             0x4a6b5a,0x4a6b60,0x4a6b67,0x4a6cda,0x4a6cdf,0x4a6ce4,0x4a6cea,0x4a6cf1)]==[
        ('mov','eax, dword ptr [esp + 0x18]'),('cmp','eax, 0x94'),('jg','0x8a6cda'),
        ('je','0x8a6cbe'),('add','eax, -0x4e'),('cmp','eax, 0x3f'),('ja','0x8a6fdf'),
        ('movzx','eax, byte ptr [eax + 0x8a70a0]'),('jmp','dword ptr [eax*4 + 0x8a706c]'),
        ('add','eax, 0xffffff66'),('cmp','eax, 0xf4'),('ja','0x8a6fdf'),
        ('movzx','edx, byte ptr [eax + 0x8a7110]'),('jmp','dword ptr [edx*4 + 0x8a70e0]')],
        'bad secondary pass guard')
    for site,limit,table,remap,end,digest in (
            (0x4a6b67,0x4a6cbe,0x4a706c,0x4a70a0,0x4a70e0,
             '6a2cccba7807b9323a00e4166ec399be5e39025f0076428bd520426199dc769f'),
            (0x4a6cf1,0x4a6df5,0x4a70e0,0x4a7110,0x4a7205,
             '18a13c52f6810d87fa2a17679ab657fcea18ac2ecd85498d210b696f49b28ce1')):
        targets=[word(image.data,r)-BASE for r in range(table,remap,4)]
        require(not any(g.sizes[table:end]) and not any(g.leaders[table:end]) and
                set(image.data[remap:end])==set(range(len(targets))) and
                len(set(targets))==len(targets) and targets[-1]==0x4a6fdf and
                all(site+7<=r<limit for r in targets[:-1]) and
                hashlib.sha256(image.data[table:end]).hexdigest()==digest,'bad secondary pass tables')
        g.sizes[table:end]=bytes([TABLE])*(end-table)
        for r in targets:
            g.add(r,'secondary-pass',site)
    g.walk()
    require(not any(0x4a6b57<r<=0x4a6b67 or 0x4a6cdf<r<=0x4a6cf1 for r in g.direct),
            'unguarded secondary pass')


def screen_data_type(image,ins):
    # Geometry packing queries the concrete data type and walks its parents.
    getter=word(image.data,0x63a494)-BASE
    require(ins(0x2f8fe2)==('mov','dword ptr [esi], 0xa3a490') and
            ins(0x5ca290)==('push','0xb49324') and
            verify_ni_type(image,'NiScreenElementsData',ins,0x5ca290,getter)==0xb4828c and
            verify_ni_type(image,'NiTriShapeData',ins,0x5cbe50,word(image.data,0x63f03c)-BASE)==0xb49324,
            'bad screen data inheritance')
    require(ins(0x2e2902)==('mov','edx, dword ptr [edi]') and ins(0x2e2904)==('mov','ecx, edi') and
            ins(0x2e2906)==('call','dword ptr [edx + 4]') and ins(0x2e2909)==('test','eax, eax') and
            ins(0x2e290b)==('je','0x6e291e') and ins(0x2e2910)==('cmp','eax, 0xb49324') and
            ins(0x2e2915)==('je','0x6e2978') and ins(0x2e2917)==('mov','eax, dword ptr [eax + 4]') and
            ins(0x2e291a)==('test','eax, eax') and ins(0x2e291c)==('jne','0x6e2910'),
            'bad screen geometry query')
    return getter


def scene_pass(image,g,ins):
    # Rebase the pass ID by 76. JA rejects underflow as well as IDs above 296.
    require([ins(r) for r in (0x4a3a25,0x4a3a29,0x4a3a2c,0x4a3a31,0x4a3a37,0x4a3a3e)]==[
        ('mov','eax, dword ptr [esp + 0x14]'),('add','eax, -0x4c'),('cmp','eax, 0xdc'),
        ('ja','0x8a4247'),('movzx','eax, byte ptr [eax + 0x8a4374]'),
        ('jmp','dword ptr [eax*4 + 0x8a4280]')],'bad scene pass guard')
    table,remap,end=0x4a4280,0x4a4374,0x4a4451
    targets=[word(image.data,r)-BASE for r in range(table,remap,4)]
    require(not any(g.sizes[table:end]) and not any(g.leaders[table:end]) and
            set(image.data[remap:end])==set(range(len(targets))) and
            len(set(targets))==61 and targets[-1]==0x4a4247 and
            all(0x4a3a45<=r<0x4a400a for r in targets[:-1]) and
            hashlib.sha256(image.data[table:end]).hexdigest()==
            '504e4c01f9302737ab4bd981530acf76df3265455bc3fd768abef91e7e0fdbbd',
            'bad scene pass tables')
    g.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets:
        g.add(r,'scene-pass',0x4a3a3e)
    g.walk()
    require(not any(0x4a3a2c<r<=0x4a3a3e for r in g.direct),'unguarded scene pass')


def scene_dispatch(image,graph,ins):
    # 415 unsigned selectors feed a compact byte remap. The final pointer
    # is also the JA destination, an already decoded failure epilogue.
    require([ins(r) for r in (0x47260b,0x47260f,0x472614,0x47261a,0x472621,0x473c71)]==[
        ('mov','eax, dword ptr [esp + 0x14]'),('cmp','eax, 0x19e'),('ja','0x873c5d'),
        ('movzx','eax, byte ptr [eax + 0x873fb0]'),('jmp','dword ptr [eax*4 + 0x873c74]'),
        ('ret','0x1c')],'bad scene dispatch guard')
    table,remap,end=0x473c74,0x473fb0,0x473fb0+415
    targets=[word(image.data,r)-BASE for r in range(table,remap,4)]
    require(not any(graph.sizes[table:end]) and
            set(image.data[remap:end])==set(range(len(targets))) and
            len(set(targets))==207 and targets[-1]==0x473c5d and
            all(0x472628<=r<0x473c5d for r in targets[:-1]) and
            hashlib.sha256(image.data[table:end]).hexdigest()==
            '8fb5dc070461a80bc8420f22c27cd9bedbc2fbf55aec6abe5a9b71c579bb015f',
            'bad scene dispatch tables')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets:
        graph.add(r,'scene-dispatch',0x472621)


def distance_scale(image,graph,ins):
    # The x87 store between CMP and JA preserves the integer flags. The
    # table indexes the unsigned difference of the node byte and two.
    require([ins(r) for r in (0x990ea,0x990f1,0x990f4,0x990f7,0x990fb,0x990fd)]==[
        ('movzx','eax, byte ptr [esi + 0x290]'),('add','eax, -2'),('cmp','eax, 5'),
        ('fstp','dword ptr [esp + 0x14]'),('ja','0x499155'),
        ('jmp','dword ptr [eax*4 + 0x4993f8]')],'bad distance scale guard')
    table=0x993f8
    targets=[0x99128,0x99136,0x99155,0x99155,0x99120,0x99104]
    require(not any(graph.sizes[table:table+24]) and
            [word(image.data,table+i)-BASE for i in range(0,24,4)]==targets,
            'bad distance scale table')
    # Cases 2 and 3 join at FDIVR. Case 6 already has a zero on the
    # floating-point stack and joins after it, at the distance calculation.
    old,end=0x99155,0x9919e
    branches=[(m,arg) for _,_,m,arg in image.md.disasm_lite(
        image.data[0x99120:old],0x499120) if m=='jmp']
    require(old in graph.known and not any(graph.leaders[old+1:end]) and
            branches==[('jmp','0x499165'),('jmp','0x499161'),('jmp','0x499161')] and
            [ins(r) for r in (old,0x9915b,0x99161,0x99165,0x9919c)]==[
        ('fld','dword ptr [0xad9bcc]'),('fmul','dword ptr [0xab3688]'),
        ('fdivr','dword ptr [esp + 0x30]'),('fld','dword ptr [esp + 0x14]'),
        ('jp','0x4991a6')],'bad distance scale joins')
    graph.known.remove(old)
    graph.sizes[old:end]=bytes(end-old)
    graph.leaders[old]=0
    graph.sizes[table:table+24]=bytes([TABLE])*24
    for r in sorted(set(targets)):
        graph.add(r,'distance-scale',0x990fd)


def target_parameters(image,graph,ins):
    # A nonvolatile save after JA leaves the guarded index intact. Unlike
    # timed_offsets there is no byte remap. Two pairs share an entry.
    require([ins(r) for r in (0x46bad0,0x46bad4,0x46bada,0x46bade,
                              0x46bae1,0x46bae7,0x46bae8,0x46c024)]==[
        ('mov','eax, dword ptr [esp + 0x18]'),('mov','dword ptr [eax], 0'),
        ('mov','eax, dword ptr [esp + 8]'),('cmp','eax, 0x18'),('ja','0x86c024'),
        ('push','esi'),('jmp','dword ptr [eax*4 + 0x86c028]'),('ret','0x1c')],
        'bad target parameter guard')
    targets=[0x46baef,0x46bb1b,0x46bbc1,0x46bbed,0x46bc35,0x46bc9a,0x46bd1f,0x46be34,
             0x46be60,0x46bd4f,0x46bd7c,0x46bdaa,0x46be04,0x46bdd8,0x46be8c,0x46beb8,
             0x46beb8,0x46bee8,0x46bee8,0x46befe,0x46bf2e,0x46bf76,0x46bfa2,0x46bfce,0x46bffb]
    table=0x46c028
    require(not any(graph.sizes[table:table+100]) and
            [word(image.data,table+i)-BASE for i in range(0,100,4)]==targets,
            'bad target parameter table')
    graph.sizes[table:table+100]=bytes([TABLE])*100
    for r in sorted(set(targets)):
        graph.add(r,'target-parameters',0x46bae8)


def timed_offsets(image,graph,ins):
    # PUSH EDI preserves the remapped EAX. Only in-range inputs execute
    # this save, and all four cases share the corresponding POP EDI.
    require([ins(r) for r in (0x13f034,0x13f038,0x13f039,0x13f03c,0x13f042,
                              0x13f049,0x13f04a,0x13f1ce)]==[
        ('mov','eax, dword ptr [esp + 8]'),('inc','eax'),('cmp','eax, 0xd'),
        ('ja','0x53f1ce'),('movzx','eax, byte ptr [eax + 0x53f200]'),
        ('push','edi'),('jmp','dword ptr [eax*4 + 0x53f1f0]'),
        ('fld','dword ptr [esi + 0x1cc]')],'bad timed offset guard')
    targets=[0x13f051,0x13f17f,0x13f0ce,0x13f12c]
    table=0x13f1f0
    require(not any(graph.sizes[table:table+30]) and image.data[0x13f1cd]==0x5f and
            image.data[table+16:table+30]==bytes([0,0,1,2,3,2,0,0,0,0,2,2,2,2]) and
            [word(image.data,table+i)-BASE for i in range(0,16,4)]==targets,
            'bad timed offset table')
    graph.sizes[table:table+30]=bytes([TABLE])*30
    for r in targets:
        graph.add(r,'timed-offsets',0x13f04a)


def component_switch(image,graph,ins):
    # The extra entry after the unsigned range check is only reachable
    # when EBX == 7. Both cleanup calls preserve the nonvolatile EBX.
    trace=[(r-BASE,op,arg) for r,_,op,arg in
           image.md.disasm_lite(image.data[0x15c0c4:0x15c0e9],0x55c0c4)]
    require(all(ins(r)==(op,arg) for r,op,arg in trace) and [(op,arg) for _,op,arg in trace]==[
        ('cmp','ebx, 7'),('jne','0x55c107'),('mov','edi, dword ptr [esi + 0x24]'),
        ('test','edi, edi'),('je','0x55c0e0'),('mov','ecx, edi'),('call','0x55d4c0'),
        ('push','edi'),('call','0x401ec0'),('add','esp, 4'),('mov','dword ptr [esi + 0x24], 0'),
        ('jmp','0x55c110')],'bad component cleanup')
    require(ins(0x15c107)==('cmp','ebx, 9') and ins(0x15c10a)==('ja','0x55c1e6') and
            ins(0x15c110)==('movzx','ecx, byte ptr [ebx + 0x55c210]') and
            ins(0x15c117)==('jmp','dword ptr [ecx*4 + 0x55c200]') and
            ins(0x15c1e6)==('mov','byte ptr [esi + 0x20], bl'),'bad component guard')
    table=0x15c200
    targets=[0x15c183,0x15c11e,0x15c1b7,0x15c1e6]
    require(not any(graph.sizes[table:table+26]) and
            image.data[table+16:table+26]==bytes([0,0,1,3,3,2,2,0,0,0]) and
            [word(image.data,table+i)-BASE for i in range(0,16,4)]==targets,'bad component table')
    graph.sizes[table:table+26]=bytes([TABLE])*26
    for r in targets[:-1]:
        graph.add(r,'component-switch',0x15c117)


def record_factory(image,graph,ins):
    # The SEH registration store does not modify the index or CMP flags.
    require(ins(0x9d1f6)==('mov','ecx, dword ptr [esp + 4]') and
            ins(0x9d202)==('add','ecx, -3') and ins(0x9d205)==('xor','eax, eax') and
            ins(0x9d207)==('cmp','ecx, 4') and ins(0x9d20a)==('mov','dword ptr fs:[0], esp') and
            ins(0x9d211)==('ja','0x49d31d') and
            ins(0x9d217)==('jmp','dword ptr [ecx*4 + 0x49d330]'),'bad record factory guard')
    table=0x9d330
    require(not any(graph.sizes[table:table+20]),'record factory overlap')
    cases=[(0x9d21e,16,0x49e130),(0x9d253,16,0x49d6f0),(0x9d288,12,0x49cbc0),
           (0x9d2b9,12,0x49c380),(0x9d2ea,20,0x49e0d0)]
    for i,(start,size,ctor) in enumerate(cases):
        end=cases[i+1][0] if i+1<len(cases) else 0x9d31b
        ops=[(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[start:end],BASE+start)]
        require(word(image.data,table+4*i)==BASE+start and
                ops[:2]==[('push',hex(size)),('call','0x401ea0')] and
                [arg for op,arg in ops if op=='call']==['0x401ea0',hex(ctor)] and
                ('je','0x49d31b') in ops,'bad record allocation or constructor')
    graph.sizes[table:table+20]=bytes([TABLE])*20
    for start,_,_ in cases:
        graph.add(start,'record-factory',0x9d217)


def form_lists(image,graph,ins):
    # The unsigned range is form types 4..67. A compact byte map routes
    # unlisted types to the same fallback as the outer guard.
    require(ins(0x48cc3)==('movzx','eax, byte ptr [esi + 4]') and
            ins(0x48cc7)==('add','eax, -4') and ins(0x48cca)==('cmp','eax, 0x3f') and
            ins(0x48ccd)==('push','ebx') and ins(0x48cce)==('ja','0x448f67') and
            ins(0x48cd4)==('movzx','eax, byte ptr [eax + 0x44903c]') and
            ins(0x48cdb)==('jmp','dword ptr [eax*4 + 0x448fd8]'),'bad form list dispatch')
    table,index,end=0x48fd8,0x4903c,0x4907c
    require(not any(graph.sizes[table:end]),'form list table overlap')
    types=[4,5,6,7,8,9,10,13,14,15,16,17,45,46,47,49,53,59,61,62,63,65,66,67]
    expected=bytearray([len(types)])*64
    for i,key in enumerate(types):
        expected[key-4]=i
    targets=[0x48ded,0x48d0a,0x48cf9,0x48d1b,0x48d2c,0x48d3d,0x48d62,0x48d84,
             0x48d73,0x48e0f,0x48dfe,0x48d95,0x48dba,0x48da9,0x48ce2,0x48e84,
             0x48dcb,0x48d4e,0x48ddc,0x48e20,0x48e34,0x48e5c,0x48e48,0x48e70]
    require(image.data[index:end]==expected and
            [word(image.data,i)-BASE for i in range(table,index,4)]==targets+[0x48f67],
            'bad form type or list target')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for target in targets:
        graph.add(target,'form-lists',0x48cdb)


def motion_switch(image,graph,ins):
    # PUSH and MOV preserve both EAX and the unsigned flags from CMP.
    require(ins(0x350ef9)==('lea','eax, [ebx - 1]') and
            ins(0x350efc)==('cmp','eax, 5') and ins(0x350eff)==('push','edi') and
            ins(0x350f00)==('mov','edi, dword ptr [esp + 0x2c]') and
            ins(0x350f04)==('ja','0x75105d') and
            ins(0x350f0a)==('jmp','dword ptr [eax*4 + 0x7510d4]') and
            ins(0x351086)==('cmp','ebx, 6'),'bad motion switch')
    table=0x3510d4
    targets=[0x350faa,0x350f11,0x350f4e,0x350f20,0x350f7c,0x351032]
    size=4*len(targets)
    require(not any(graph.sizes[table:table+size]),'motion table overlap')
    require([word(image.data,table+i) for i in range(0,size,4)]==
            [BASE+t for t in targets],'bad motion arms')
    graph.sizes[table:table+size]=bytes([TABLE])*size
    for target in targets:
        graph.add(target,'motion-switch',0x350f0a)


def mesh_variants(image,graph,ins):
    # The early paths bypass CMP EDI,6 only after EDI == EBX == 0.
    # The two string helpers and file lookup preserve EDI.
    require([ins(r) for r in (0x14acaa,0x14ae10,0x14ae16,0x14ae28,0x14ae2f,0x14ae31,
            0x14ae33,0x14ae35,0x14ae37,0x14ae41,0x14ae4d,0x14ae57,0x14ae5f,0x14ae67,
            0x14ae69,0x14ae6c,0x14ae72,0x14ae76)]==[
            ('xor','ebx, ebx'),('push','0x9f40b8'),('call','0x402cd0'),
            ('mov','edi, dword ptr [esp + 0x20]'),('cmp','eax, ebx'),('jne','0x54ae69'),
            ('cmp','edi, ebx'),('jne','0x54ae69'),('mov','ebp, dword ptr [esp + 0x38]'),
            ('call','0x545620'),('call','0x42a4f0'),('je','0x54ae76'),('call','0x545620'),
            ('jmp','0x54ae72'),('cmp','edi, 6'),('ja','0x54b0a1'),
            ('mov','ebp, dword ptr [esp + 0x38]'),('jmp','dword ptr [edi*4 + 0x54b484]')],
            'bad mesh selection')
    table=0x14b484
    targets=[0x14ae7d]*3+[0x14aebd]*4
    d=image.data
    require(not any(graph.sizes[table:table+28]) and d[0x5f40b8:0x5f40c2]==b'Meshes\\%s\0' and
            [word(d,table+i*4)-BASE for i in range(7)]==targets,'bad mesh path table')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(d[0x14ae7d:0x14aed9],0x54ae7d)}
    require([ops.get(r) for r in (0x14ae7d,0x14ae86,0x14ae95,0x14aea5,0x14aeae,0x14aeb8,
                                  0x14aebd,0x14aec7,0x14aed4)]==[
            ('push','ebx'),('call','0x545030'),('call','0x544f90'),('call','0x544e50'),
            ('call','0x547820'),('jmp','0x54b0a5'),('mov','esi, dword ptr [esp + 0x38]'),
            ('call','0x544f90'),('call','0x544e50')],'bad mesh paths')
    # The first path joins after the default reload of EBP.
    old=0x14b0a1
    require(old in graph.known and not any(graph.leaders[old+1:old+12]) and
            ins(old)==('mov','ebp, dword ptr [esp + 0x38]') and
            ins(old+4)==('cmp','esi, ebx') and ins(old+6)==('je','0x54b345'),'bad mesh join')
    graph.known.remove(old)
    graph.sizes[old:old+12]=bytes(12)
    graph.leaders[old]=0
    graph.add(old,'mesh-default',0x14ae6c)
    graph.sizes[table:table+28]=bytes([TABLE])*28
    for target in sorted(set(targets)):
        graph.add(target,'mesh-variants',0x14ae76)


def equipment_types(image,graph,ins):
    # Two callee saves split the byte selector from the indirect jump.
    # Unhandled in-range types need the two pops at 50FB03, out-of-range
    # values instead reach the original epilogue at 50FB05 directly.
    require(ins(0x88427)==('call','0x50f8e0') and ins(0x8842c)==('fcom','dword ptr [esp + 0x18]') and
            [ins(r) for r in (0x10f8e7,0x10f8f6,0x10f8fc,0x10f900,0x10f903,0x10f906,
                              0x10f90c,0x10f913,0x10f914,0x10f915,0x10fb05,0x10fb09)]==[
                ('fld','dword ptr [0xa60f94]'),('je','0x50fb05'),('movzx','ecx, byte ptr [eax + 4]'),
                ('add','ecx, -0x14'),('cmp','ecx, 0xe'),('ja','0x50fb05'),
                ('movzx','ecx, byte ptr [ecx + 0x50fb24]'),('push','ebx'),('push','edi'),
                ('jmp','dword ptr [ecx*4 + 0x50fb0c]'),('pop','esi'),('ret','4')],
            'bad equipment type guard')
    table,index,end=0x10fb0c,0x10fb24,0x10fb33
    targets=[0x10fa63,0x10fa2d,0x10faee,0x10f958,0x10f91c,0x10fb03]
    d=image.data
    require(not any(graph.sizes[table:end]) and d[index:end]==bytes([0,5,1,5,5,5,2,5,5,5,5,5,5,3,4]) and
            [word(d,r)-BASE for r in range(table,index,4)]==targets,'bad equipment type table')
    def ops(start,n):
        return [i[2:] for i in image.md.disasm_lite(d[start:start+n],BASE+start)]
    for slot,desc,name in [(0,0xaafd90,'TESObjectARMO'),(1,0xab23cc,'TESObjectCLOT'),
                           (3,0xaafcf8,'TESObjectWEAP'),(4,0xab23b4,'TESAmmo')]:
        require(d[desc-BASE+8:desc-BASE+40].startswith(f'.?AV{name}@@\0'.encode()) and
                ops(targets[slot],22)==[('push','0'),('fstp','st(0)'),('push',hex(desc)),
                    ('push','0xaaf688'),('push','0'),('push','eax'),('call','0x96183e')],
                'bad equipment type cast')
    require(ops(targets[2],9)==[('pop','edi'),('fstp','st(0)'),('fld','dword ptr [0x9ec940]')] and
            ops(targets[5],2)==[('pop','edi'),('pop','ebx')] and
            word(d,0x5ec940)==0x42c80000 and word(d,0x660f94)==0,'bad equipment constants or cleanup')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for target in targets:
        graph.add(target,'equipment-types',0x10f915)


def loading_forms(image,graph,ins):
    # The two register saves are after the bounds check. Types 31..33
    # share a target and 35 enters the middle of the 30 arm.
    require(ins(0x19f529)==('call','0x4efb70') and
            [ins(r) for r in (0xefba1,0xefba5,0xefba8,0xefbab,0xefbb1,0xefbb2,0xefbb3,0xefc83)]==
            [('movzx','eax, byte ptr [esi + 4]'),('add','eax, -0x30'),('cmp','eax, 5'),
             ('ja','0x4efc83'),('push','ebp'),('push','edi'),('jmp','dword ptr [eax*4 + 0x4efc90]'),
             ('mov','al, byte ptr [esp + 0xb]')],'bad loading form guard')
    table=0xefc90
    targets=[0xefbba,0xefbfc,0xefbfc,0xefbfc,0xefc81,0xefbc5]
    require(not any(graph.sizes[table:table+24]) and
            [word(image.data,table+4*i)-BASE for i in range(6)]==targets,'bad loading form table')
    for start,end,expected in [
            (0xefbba,0xefbc5,[('mov','ecx, esi'),('call','0x4c0680'),('test','al, al'),('je','0x4efbce')]),
            (0xefbc5,0xefbce,[('mov','edi, dword ptr [esi + 0xc]'),('xor','ebp, ebp'),
                               ('xor','eax, eax'),('jmp','0x4efc40')]),
            (0xefbfc,0xefc03,[('mov','ecx, esi'),('call','0x4a7af0')]),
            (0xefc81,0xefc83,[('pop','edi'),('pop','ebp')])]:
        require([i[2:] for i in image.md.disasm_lite(image.data[start:end],BASE+start)]==expected,
                'bad loading form arm')
    graph.sizes[table:table+24]=bytes([TABLE])*24
    for target in sorted(set(targets)):
        graph.add(target,'loading-forms',0xefbb3)


def four_receivers(image,graph,ins):
    # The two register saves preserve the flags from CMP. The old graph
    # already contains the indirect jump, but none of its in-range arms.
    require(ins(0x25e185)==('cmp','ebx, 3') and ins(0x25e188)==('push','esi') and
            ins(0x25e189)==('push','edi') and ins(0x25e18a)==('ja','0x65e1a6') and
            ins(0x25e18c)==('jmp','dword ptr [ebx*4 + 0x65e1d8]') and
            ins(0x25e1a6)==('xor','esi, esi'),'bad receiver switch')
    table=0x25e1d8
    require(not any(graph.sizes[table:table+16]),'receiver table overlap')
    targets=[0x25e193,0x25e198,0x25e19c,0x25e1a1]
    for i,(start,end) in enumerate(zip(targets,targets[1:]+[0x25e1a6])):
        head=[('lea','esi, [ecx + 0x68]'),('mov','esi, ecx'),
              ('lea','esi, [ecx + 0xc]'),('lea','esi, [ecx + 0x18]')][i]
        require(word(image.data,table+4*i)==BASE+start and
                [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[start:end],BASE+start)]==
                [head,('jmp','0x65e1a8')],'bad receiver arm')
    # Only the default sets ESI to null. Re-enter the shared call after
    # that instruction so a valid receiver survives the join.
    old=0x25e1a6
    require(old in graph.known and not any(graph.leaders[old+1:old+13]) and
            ins(old+2)==('mov','edi, dword ptr [esp + 0x10]') and
            ins(old+6)==('mov','ecx, edi') and ins(old+8)==('call','0x6454b0'),
            'bad receiver join')
    graph.known.remove(old)
    graph.sizes[old:old+13]=bytes(13)
    graph.leaders[old]=0
    graph.add(old,'receiver-default',0x25e18a)
    graph.sizes[table:table+16]=bytes([TABLE])*16
    for target in targets:
        graph.add(target,'four-receivers',0x25e18c)


def format_table(image,graph):
    # This CRT parser uses PUSH/POP to load the bound and stores the state
    # between CMP and JA. The generic switch matcher requires adjacent CMP/JA.
    start=0x5685dc
    sequence=[(op,args) for _,_,op,args in
              image.md.disasm_lite(image.data[start:0x5685f4],BASE+start)]
    require(sequence==[('push','7'),('sar','eax, 4'),('pop','ecx'),('cmp','eax, ecx'),
                       ('mov','dword ptr [ebp - 0x70], eax'),('ja','0x968d19'),
                       ('jmp','dword ptr [eax*4 + 0x968d42]')],'unexpected format switch')
    table=0x568d42
    require(0x5685ed in graph.known and not any(graph.sizes[table:table+32]),
            'unexpected format table overlap')
    graph.sizes[table:table+32]=bytes([TABLE])*32
    for slot in range(table,table+32,4):
        target=word(image.data,slot)-BASE
        require(0x5685f4<=target<0x568d19,'bad format table target')
        graph.add(target,'format-state',0x5685ed)


def array_constructors(image,mapping):
    """Only accept five immediate arguments from a verified C++ initializer."""
    require(list(image.md.disasm_lite(image.data[0x562f7f:0x562f82],0x962f7f))==
            [(0x962f7f,3,'call','dword ptr [ebp + 0x14]')],'changed array constructor call')
    for r,kind,slot in crt_seeds(image):
        entry=mapping[pe.hx(r)]
        if kind!='crt-cpp' or pe.hx(0x562f5b) not in entry['targets']:
            continue
        end=int(entry['endRva'],16)
        code=list(image.md.disasm_lite(image.data[r:end],r+BASE))
        require([op for _,_,op,_ in code]==['push']*5+['call'] and
                code[-1][3]=='0x962f5b','unverified array initializer')
        _,constructor,count,stride,dest=(int(op,0) for _,_,_,op in code[:-1])
        require(0<count<=65536 and 0<stride<=65536 and
                0xaa2000<=dest<dest+count*stride<=0xb59000,'invalid static array bounds')
        yield constructor-BASE,code[1][0]-BASE


# Switch site -> sealed start, verified interior entries, old end.
SWITCH_JOINS={0x96b90:(0x96bff,0x96c03,0x96c1f),
              0xc6ccc:(0xc6ea4,0xc6ea6,0xc6eaf),
              0xf5c6a:(0xf61ec,0xf61ed,0xf61f2),
              0x19ea60:(0x19eb2a,0x19eb31,0x19eb32,0x19eb3b),
              0x1fbeff:(0x1fbf53,0x1fbf5a,0x1fbf5f)}


def extend(image,mapping,seeds):
    imports=json.loads((pe.CONFIG/'imports.json').read_text())
    g=Extension(image,{int(i['iatRva'],16):i['name'] for i in imports})
    g.throw=throw_helper(image)
    g.known=set()
    for r,row in mapping.items():
        p,end=int(r,16),int(row['endRva'],16)
        require(g.text[0]<=p<end<=g.text[1],'bad original range')
        g.known.add(p)
        g.leaders[p]=1
        g.sizes[p:end]=bytes([INTERIOR])*(end-p)
    # Known switch payloads are never valid code candidates.
    with (ROOT/'analysis'/PROFILE/'cfg.json').open() as f:
        for line in f:
            if line.startswith('"iat"'):
                switches=json.loads('{'+line)['switches']
                break
        else:
            raise ValueError('missing switch evidence')
    for row in switches.values():
        for r,n in ((row['table'],4*len(row['targets'])),(row['byteMap'],row['count'])):
            if r is not None and r<g.text[1]:
                g.sizes[r:r+n]=bytes([TABLE])*n
    starts=sorted(g.known)
    # Keep dependency order independent of the order in the profile.
    dispatch_checks={'geometry-manager':geometry_manager,'render-pass':render_pass,
                     'singleton-geometry':singleton_geometry,'implicit-depth':implicit_depth,
                     'texture-resolver':texture_resolver,'stream-types':stream_types,
                     'havok-phantom-bounds':phantom_bounds,
                     'havok-transform-bounds':transform_bounds,
                     'collision-shapes':collision_shapes,
                     'collision-visit':collision_visit,
                     'collision-callbacks':collision_callbacks,
                     'list-children':list_children,
                     'capsule-methods':capsule_methods,
                     'path-sampling':path_sampling,
                     'strip-submissions':strip_submissions,
                     'scene-list-release':scene_list_release,
                     'shape-entries':shape_entries,
                     'skin-parts':skin_parts,
                     'triangle-clones':triangle_clones,
                     'property-clones':property_clones,
                     'extra-clones':extra_clones,
                     'scene-clones':scene_clones,
                     'blend-rotation':blend_rotation,
                     'particle-scene':particle_scene,
                     'particle-methods':particle_methods,
                     'stream-registration':stream_registration,
                     'memory-io':memory_io,
                     'stream-writers':stream_writers,
                     'stream-indices':stream_indices,
                     'palette-objects':palette_objects,
                     'controller-updates':controller_updates,
                     'transform-updates':transform_updates,
                     'spline-transform':spline_transform,
                     'spline-float':spline_float,
                     'blend-inputs':blend_inputs,
                     'flip-updates':flip_updates,
                     'sequence-bindings':sequence_bindings,
                     'blend-slots':blend_slots,
                     'sequence-arrays':sequence_arrays,
                     'transform-keys':transform_keys,
                     'stream-colors':color_array,'stream-callback':stream_callback,
                     'stream-release':stream_release,'sky-property':sky_property,
                     'pp-lighting-property':pp_lighting_property,
                     'texture-map':texture_map,'aligned-heap':aligned_heap,
                     'heap-factories':heap_factories,'havok-registries':havok_registries,
                     'thread-arena':thread_arena,'havok-releases':havok_releases,
                     'sweep-factory':sweep_factory,
                     'motion-size':motion_size,
                     'world-times':world_times,
                     'world-filter':world_filter,
                     'game-filter':game_filter,
                     'pair-listener':pair_listener,
                     'havok-contact-factory':contact_factory,
                     'havok-agent-bridge':agent_bridge,
                     'havok-agent-records':agent_records,
                     'havok-agent-methods':agent_methods,
                     'havok-agent-heap':agent_heap,
                     'havok-constraint-data':constraint_data,
                     'havok-island-methods':island_methods,
                     'havok-narrow-phase':narrow_phase,
                     'havok-specialized-agents':specialized_agents,
                     'havok-sphere-methods':sphere_methods,
                     'havok-rigid-release':rigid_release,
                     'havok-spatial-deactivator':spatial_deactivator,
                     'sweep-methods':sweep_methods,
                     'controller-shape':controller_shape,
                     'motion-vectors':motion_vectors,
                     'motion-methods':motion_methods,
                     'box-bounds':box_bounds,
                     'exterior-string-entry':exterior_string_entry,
                     'exterior-indexed-stream':exterior_indexed_stream,
                     'exterior-stream':exterior_stream,
                     'exterior-bounds':exterior_bounds,
                     'exterior-entry':exterior_entry,
                     'heightfield-tree':heightfield_tree,
                     'heightfield-collection':heightfield_collection,
                     'mesh-sections':mesh_sections,
                     'trap-contacts':trap_contacts,
                     'compound-support':compound_support,
                     'convex-methods':convex_methods,
                     'avoid-box':avoid_box,
                     'region-data':region_data,
                     'region-elements':region_elements,
                     'script-events':script_events,
                     'script-commands':script_commands,
                     'triangle-indices':triangle_indices,
                     'face-arrays':face_arrays,
                     'byte-vectors':byte_vectors,
                     'fallback-textures':fallback_textures,
                     'fmod-handlers':fmod_handlers,
                     'list-comparators':list_comparators,
                     'cell-visitors':cell_visitors,
                     'cell-filters':cell_filters,
                     'blend-accum':blend_accum,
                     'array-elements':array_elements,
                     'constraint-factory':constraint_factory,
                     'havok-malleable':malleable_methods,
                     'havok-simple-phantom':simple_phantom,
                     'havok-phantom-listener':phantom_listener,
                     'havok-avoid-box':avoid_box_phantom,
                     'havok-mopp-query':mopp_query,
                     'havok-convex-transform':convex_transform_shape,
                     'havok-contact-methods':contact_methods,
                     'havok-character-proxy':character_proxy,
                     'havok-proxy-contacts':proxy_contacts,
                     'havok-controller-state':controller_state,
                     'havok-controller-states':controller_states,
                     'havok-closest-point':closest_point,
                     'havok-body-contacts':body_contacts,
                     'havok-world-timer':world_timer,
                     'bool-pose':bool_pose,
                     'texture-buffer':texture_buffer,
                     'shader-accumulator':shader_accumulator,
                     'visible-nodes':visible_nodes,
                     'scene-delta':scene_delta,
                     'transform-range':transform_range,
                     'havok-constraint-release':constraint_release,
                     'rendered-cube':rendered_cube,
                     'cube-pixels':cube_pixels,
                     'd3d-errors':d3d_errors,
                     'cube-camera':cube_camera,
                     'buffer-release':buffer_release,
                     'cube-faces':cube_faces,
                     'render-warning':render_warning,
                     'billboard-modes':billboard_modes,
                     'cube-shader-modes':cube_shader_modes,
                     'actor-transition':actor_transition,
                     'masked-counters':masked_counters,
                     'collision-visitor-batch':collision_visitor_batch,
                     'save-collision-visitor':save_collision_visitor,
                     'save-extra-data':save_extra_data,
                     'rendered-texture-release':rendered_texture_release,
                     'texture-buffer-release':texture_buffer_release,
                     'preview-release':preview_release,
                     'additional-depth':additional_depth,
                     'save-depth':save_depth,
                     'save-file-mode':save_file_mode,
                     'save-header':save_header,
                     'simplex-size':simplex_size,
                     'actor-pair-selector':actor_pair_selector,
                     'contact-directions':contact_directions,
                     'box-ray':box_ray,
                     'triangle-support':triangle_support,
                     'controller-bounds':controller_bounds,
                     'probe-origins':probe_origins,
                     'pose-counts':pose_counts,
                     'sequence-poses':sequence_poses,
                     'pose-values':pose_values,
                     'simplex-pairs':simplex_pairs,
                     'geometry-release':geometry_release,
                     'triangle-ray':triangle_ray,
                     }
    dispatch_rows={}
    render_buffer=None
    programs=None
    constants=None
    stage_array=None
    readers=False
    texture_data=None
    factory=None
    loops=False
    converter=None
    match_formats=False
    menus=None
    approved_switches=set()
    batches=[]
    for seed in seeds:
        if seed['kind']=='menu-factory':
            require(menus is None,'duplicate menu factory')
            menus=menu_factory(image,g,seed,original_instructions(image,starts,mapping))
            menu_row=seed
            continue
        if seed['kind']=='operand-tags':
            require(seed['sourceRva']=='0x000F1115','unexpected operand tag switch')
            operand_tags(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='script-operators':
            require(seed['sourceRva']=='0x000E99E3','unexpected script operator switch')
            expression_operators(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='schedule-days':
            require(seed['sourceRva']=='0x0015B577','unexpected schedule-days switch')
            schedule_days(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='actor-values':
            require(seed['sourceRva']=='0x0010F547','unexpected actor value switch')
            actor_values(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='alpha-compare':
            require(seed['sourceRva']=='0x004737EF','unexpected alpha compare switch')
            continue
        if seed['kind']=='shader-parameters':
            require(seed['sourceRva']=='0x004B2BF2','unexpected shader parameter switch')
            continue
        if seed['kind']=='vertex-converters':
            require(seed['sourceRva']=='0x002D4531','unexpected vertex conversion call')
            continue
        if seed['kind']=='vertex-channels':
            require(seed['sourceRva']=='0x002D4C6E','unexpected vertex channel switch')
            approved_switches.add(0x2d4c6e)
            continue
        if seed['kind']=='screen-data-type':
            require(seed['sourceRva']=='0x002E2906','unexpected screen geometry type call')
            continue
        if seed['kind']=='secondary-pass':
            require(seed['sourceRva']=='0x004A6B67','unexpected secondary pass switch')
            continue
        if seed['kind']=='scene-pass':
            require(seed['sourceRva']=='0x004A3A3E','unexpected scene pass switch')
            continue
        if seed['kind']=='scene-dispatch':
            require(seed['sourceRva']=='0x00472621','unexpected scene dispatch switch')
            continue
        if seed['kind']=='distance-scale':
            require(seed['sourceRva']=='0x000990FD','unexpected distance scale switch')
            distance_scale(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='target-parameters':
            require(seed['sourceRva']=='0x0046BAE8','unexpected target parameter switch')
            target_parameters(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='timed-offsets':
            require(seed['sourceRva']=='0x0013F04A','unexpected timed offset switch')
            timed_offsets(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='component-switch':
            require(seed['sourceRva']=='0x0015C117','unexpected component switch')
            component_switch(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='record-factory':
            require(seed['sourceRva']=='0x0009D217','unexpected record factory')
            record_factory(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='form-lists':
            require(seed['sourceRva']=='0x00048CDB','unexpected form list switch')
            form_lists(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='component-widths':
            require(seed['sourceRva']=='0x0034547E','unexpected component widths site')
            component_widths(image,g,original_instructions(image,starts,mapping),mapping)
            continue
        if seed['kind']=='motion-switch':
            require(seed['sourceRva']=='0x00350F0A','unexpected motion switch')
            motion_switch(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='mesh-variants':
            require(seed['sourceRva']=='0x0014AE76','unexpected mesh switch')
            mesh_variants(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='equipment-types':
            require(seed['sourceRva']=='0x0010F915','unexpected equipment type switch')
            equipment_types(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='loading-forms':
            require(seed['sourceRva']=='0x000EFBB3','unexpected loading form switch')
            loading_forms(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind']=='four-receivers':
            require(seed['sourceRva']=='0x0025E18C','unexpected receiver switch')
            four_receivers(image,g,original_instructions(image,starts,mapping))
            continue
        if seed['kind'] in ('reviewed-switch-batch','restored-table-slots','message-replies','reviewed-virtual-batch','havok-deleting-batch','array-destructors','wave-io','key-array-releases','reversed-collectors','havok-restored-constraints','havok-simulation-scratch','havok-ray-visitor','havok-force-controller','global-callbacks','single-slot-releases','member-releases','vector-members','record-iterator','reviewed-scene-slots','shader-property-slots','map-releases','ni-type-slots','scene-releases','quest-replies','sky-texture-replies','sort-comparators'):
            batches.append(seed)
            continue
        if seed['kind']=='guarded-switches':
            approved_switches.update(int(k,16) for k in seed['sites'])
            continue
        if seed['kind'] in dispatch_checks:
            kind=seed['kind']
            require(kind not in dispatch_rows,'duplicate '+kind)
            dispatch_rows[kind]=seed
            continue
        if seed['kind']=='rendered-texture':
            require(render_buffer is None,'duplicate rendered texture')
            render_buffer=seed
            continue
        if seed['kind']=='shader-objects':
            require(programs is None,'duplicate shader object tables')
            programs=seed
            continue
        if seed['kind']=='constant-maps':
            require(constants is None,'duplicate constant tables')
            constants=seed
            continue
        if seed['kind']=='shader-stage-array':
            require(stage_array is None and seed['sourceRva']=='0x002D81FD','different shader array')
            stage_array=seed
            continue
        if seed['kind']=='image-readers':
            require(not readers and seed['sourceRva']=='0x0033C2AC','different reader dispatch')
            readers=True
            continue
        if seed['kind']=='source-texture-data':
            require(texture_data is None,'duplicate texture data evidence')
            texture_data=seed
            continue
        if seed['kind']=='source-formats':
            require(seed['rva']=='0x002D8ABC' and not match_formats,'different source format dispatch')
            match_formats=True
            continue
        if seed['kind']=='texture-formats':
            require(seed['rva']=='0x002C8371','different texture format dispatch')
            texture_formats(image,g)
            continue
        if seed['kind']=='inflate-states':
            require(seed['rva']=='0x0030AB14','different inflate dispatch')
            old=mapping.get(pe.hx(0x30bc68),{})
            require(old.get('endRva')==pe.hx(0x30bc75) and old.get('exit')=='return' and
                    not any(0x30bc68<k<0x30bc75 for k in g.known),'unexpected original inflate block')
            inflate_states(image,g)
            continue
        if seed['kind']=='format-states':
            require(seed['rva']=='0x005685ED','different format dispatch')
            format_table(image,g)
            continue
        if seed['kind']=='crt-array-constructors':
            rows=list(array_constructors(image,mapping))
            require(len(rows)==seed['arrays'],'changed static array count')
            for r,source in rows:
                g.add(r,'array-constructor',source)
            continue
        if seed['kind']=='pixel-loops':
            require(not loops and seed['callRva']=='0x0033D05E','unexpected callback site')
            loops=True
            continue
        if seed['kind']=='derived-converter':
            require(converter is None,'duplicate derived converter')
            converter=seed
            continue
        if seed['kind']=='pixel-converter':
            table=int(seed['tableVA'],16)
            source=int(seed['sourceRva'],16)
            ins=original_instructions(image,starts,mapping)
            require(table==0xa3efc4 and
                    ins(source)==ins(0x338d0d)==('mov',f'dword ptr [esi], {table:#x}') and
                    ins(0x33d3d0)==('mov',f'dword ptr [esi], {table+20:#x}') and
                    word(image.data,table-BASE+20)==0x73bfe0 and
                    [word(image.data,table-BASE+i*4) for i in range(5)]==
                    [0x739170,0x738d70,0x738e40,0x738ef0,0x739190],
                    'invalid pixel converter table')
            for i in range(5):
                g.add(word(image.data,table-BASE+i*4)-BASE,'pixel-converter',source)
            continue
        if seed['kind']=='vertex-declaration':
            for r in vertex_declaration(image,seed,starts,mapping):
                g.add(r,'vertex-declaration',int(seed['sourceRva'],16))
            continue
        if seed['kind']=='program-factory':
            for r in program_factory(image,seed,starts,mapping):
                g.add(r,'program-factory',int(seed['sourceRva'],16))
            continue
        if seed['kind']=='default-shader-effects':
            for r,source in default_effects(image,seed,starts,mapping):
                g.add(r,'default-shader-effect',source)
            continue
        if seed['kind']=='shader-family':
            for r,source in shader_family(image,seed,starts,mapping):
                g.add(r,'shader-family',source)
            continue
        if seed['kind']=='shader-tables':
            for i,r in enumerate(shader_tables(image,seed,starts,mapping)):
                g.add(r,'shader-table',0x2d1c93 if i<34 else 0x2d1bdc)
            continue
        if seed['kind']=='shader-factory':
            require(factory is None,'duplicate factory evidence')
            factory=seed
            continue
        if seed['kind']=='render-states':
            for r in render_states(image,seed,starts,mapping):
                g.add(r,'render-state',int(seed['sourceRva'],16))
            continue
        if seed['kind']=='renderer-maps':
            for r,source in renderer_maps(image,seed,starts,mapping):
                g.add(r,'renderer-map',source)
            continue
        if seed['kind']=='ni-table':
            for r in ni_table(image,seed,starts,mapping):
                g.add(r,'ni-table',int(seed['sourceRva'],16))
            continue
        if seed['kind']=='static-vtable':
            source=int(seed['sourceRva'],16)
            obj=int(seed['objectVA'],16)
            slot=int(seed['tableVA'],16)-BASE
            table=vtable(image.data,slot)
            require(g.sizes[source]==INTERIOR and inside(DATA,obj-BASE,4) and
                    word(image.data,obj-BASE)==BASE+slot and table and
                    len(table['targets'])==seed['entries'],'invalid static object table')
            start=int(seed['loadRva'],16)
            code=list(image.md.disasm_lite(image.data[start:source+5],BASE+start))
            require(code==[(BASE+start,5,'mov',f'ecx, {obj:#x}'),
                           (BASE+source,5,'call',hex(int(seed['initVA'],16)))],
                    'unexpected static object receiver')
            for r in table['targets']:
                g.add(r,'static-vtable',source)
            continue
        if seed['kind']=='crt-copy-tables':
            r=int(seed['rva'],16)
            require(r in (0x565270,0x562120) and r in g.known,'missing CRT copy routine')
            copy_tables(image,g,r-0x565270)
            continue
        pc,source=verify_seed(image,seed,starts,mapping)
        require(pc not in g.known,'redundant seed')
        g.add(pc,seed['kind'],source)
    # Traverse direct edges only. New switch and callback roots require their
    # own evidence instead of guessing additional table spans.
    g.walk()
    if menus:
        ins=extended_instructions(image,g,original_instructions(image,starts,mapping))
        methods=menu_methods(image,menus,menu_row,ins)
        for r in menu_input(image,menu_row,ins,methods):
            source={0x1b4060:0x175c26,0x1b4780:0x1767b7,0x195c60:0x1767b7}.get(r,int(menu_row['mouseCallRva'],16))
            g.add(r,'menu-mouse',source)
        g.add(race_character(image,menu_row,ins,methods),'menu-character',int(menu_row['characterCallRva'],16))
        for getter,binder,delete,update,source in methods.values():
            g.add(getter,'menu-id',source)
            g.add(binder,'menu-tile',source)
            g.add(delete,'menu-delete',source)
            g.add(update,'menu-update',source)
        g.walk()
        ins=extended_instructions(image,g,ins)
        menu_events(image,g,menu_row,ins)
        gameplay_actions(image,g,ins)
        require(not any(0x175165<r<=0x175176 for r in g.direct) and
                not any(g.sizes[0x1752a4:0x1752d0]) and not any(g.leaders[0x1752a4:0x1752d0]),
                'overlapping editor switch or interior entry')
        g.sizes[0x1752a4:0x1752d0]=bytes([TABLE])*44
        for target in race_editor(image,ins):
            g.add(target,'editor-key',0x175176)
        g.walk()
    if render_buffer:
        require(render_buffer['sizeDispatchRva']=='0x002C61C9','different target size dispatch')
        target_sizes(image,g)
        for r in rendered_texture(image,g,render_buffer,original_instructions(image,starts,mapping)):
            g.add(r,'rendered-texture',int(render_buffer['sourceRva'],16))
        g.walk()
    if programs:
        for r,source in shader_objects(image,g,programs,original_instructions(image,starts,mapping)):
            g.add(r,'shader-object',source)
        g.walk()
    if constants:
        for r,source in constant_maps(image,g,constants,original_instructions(image,starts,mapping)):
            g.add(r,'constant-map',source)
        g.walk()
    if stage_array:
        ins=extended_instructions(image,g,original_instructions(image,starts,mapping))
        pc,source=int(stage_array['rva'],16),int(stage_array['sourceRva'],16)
        verify_shader_array(image,ins,pc,source,False)
        g.add(pc,'shader-stage-array',source)
        g.walk()
    if factory:
        for target in shader_factory(image,g,factory,original_instructions(image,starts,mapping)):
            g.add(target,'shader-factory',int(factory['sourceRva'],16))
        g.walk()
    if match_formats:
        source_formats(image,g,original_instructions(image,starts,mapping))
        g.walk()
    if converter:
        for r in pixel_formats(image,g,converter,original_instructions(image,starts,mapping)):
            g.add(r,'derived-converter',int(converter['sourceRva'],16))
        g.walk()
    if loops:
        for r,source in pixel_loops(image,g):
            g.add(r,'pixel-loop',source)
        g.walk()
    if approved_switches:
        require(approved_switches<=g.switch_sites.keys(),'unseen switch site')
        g.switch_sites={i:g.switch_sites[i] for i in approved_switches}
        g.stores.clear()  # This pass authorizes switches only, never new vtables.
        g.discover_tables()
        require(g.switches.keys()==approved_switches,'unguarded switch or overlapping table')
        g.walk()
    if menus:
        new_game_message(image,g,extended_instructions(image,g,ins))
        g.walk()
        verify_race_reply(image,extended_instructions(image,g,ins))
    for kind,check in dispatch_checks.items():
        if kind not in dispatch_rows:
            continue
        row=dispatch_rows[kind]
        ins=extended_instructions(image,g,original_instructions(image,starts,mapping))
        if kind=='shape-entries':
            verify_element_loop(ins)
        if kind=='save-file-mode':
            # Newly constructed streams already have their return value
            # in EAX. Only the existing-stream path copies EBX into it.
            old=0x5c317
            require(old in g.known and [ins(p) for p in (old,0x5c319,0x5c332)]==[
                ('mov','eax, ebx'),('mov','ecx, dword ptr [esp + 0x634]'),
                ('call','0x960cdf')],'bad save stream join')
            g.known.remove(old)
            g.sizes[old:old+32]=bytes(32)
            g.leaders[old]=0
            g.add(old,'save-existing',0x5bf5d)
        if kind=='actor-transition':
            # Three cases skip just the default assignment before the comparison.
            old=0x1e6d2d
            require(old in g.known and [ins(r) for r in (old,0x1e6d32,0x1e6d38)]==[
                ('mov','byte ptr [esp + 0x13], 1'),('cmp','edi, dword ptr [0xadb4a0]'),
                ('jne','0x5e6da1')],'bad actor transition join')
            g.known.remove(old)
            g.sizes[old:old+13]=bytes(13)
            g.leaders[old]=0
            g.add(old,'actor-default',0x1e6652)
        for r in check(image,row,ins):
            g.add(r,kind,int(row['sourceRva'],16))
        g.walk()
        if kind=='stream-types' and 'NiMaterialColorController' in row['types']:
            sites=[int(v,16) for v in row['materialSwitches']]
            require(sites==[0x37e93a,0x37e9ad,0x37eb3f],'wrong material switch sites')
            g.discover_switches(sites)
            require(all(pc in g.switches and g.switches[pc]['count']==4 for pc in sites),
                    'missing material color selector')
            g.walk()
            require(not any(g.switches[pc]['guard']<r<=pc for pc in sites for r in g.direct),
                    'material color guard bypass')
        # Explicitly checked tables, including non-contiguous guards and
        # sites discovered before the final dispatch pass.
        tables={'billboard-modes':(0x340b2f,0x3411c0,24),
                'cube-shader-modes':(0x4a0943,0x4a0c60,20),
                'actor-transition':(0x1e664a,0x1e7050,72),
                'masked-counters':(0x2f668e,0x2f6950,30)}
        if kind in tables:
            guard,table,n=tables[kind]
            require(not any(guard<r<=int(row['sourceRva'],16) for r in g.direct) and
                    not any(g.sizes[table:table+n]) and not any(g.leaders[table:table+n]),
                    kind+' guard bypass or overlapping table')
            g.sizes[table:table+n]=bytes([TABLE])*n
        if kind=='save-extra-data':
            for guard,site,table,end in [(0x21ce8,0x21cf8,0x221ac,0x22270),
                                         (0x22341,0x22356,0x23258,0x23350)]:
                require(not any(guard<r<=site for r in g.direct) and
                        not any(g.sizes[table:end]) and not any(g.leaders[table:end]),
                        'extra data guard bypass or overlapping table')
                g.sizes[table:end]=bytes([TABLE])*(end-table)
        if kind=='save-file-mode':
            table=0x5c340
            require(not any(g.sizes[table:table+16]) and not any(g.leaders[table:table+16]),
                    'overlapping save mode table')
            g.sizes[table:table+16]=bytes([TABLE])*16
        if kind=='cube-faces':
            for start,site,n in [(0x4bdd72,0x4bdd7b,6),(0x4bdf8d,0x4bdf96,5)]:
                g.discover_switches([site])
                require(site in g.switches and g.switches[site]['count']==n,'missing cube face switch')
                g.walk()
                require(not any(start<r<=site for r in g.direct),'cube face guard bypass')
        if kind=='cube-camera':
            require(not any(0x4be555<r<=0x4be560 for r in g.direct) and
                    not any(g.sizes[0x4be5e0:0x4be5f0]) and not any(g.leaders[0x4be5e0:0x4be5f0]),
                    'overlapping cube switch')
            g.sizes[0x4be5e0:0x4be5f0]=bytes([TABLE])*16
            for target in cube_camera_modes(image,ins):
                g.add(target,'cube-camera-mode',0x4be560)
            g.walk()
        if kind=='simplex-pairs':
            require(not any(0x42f5e3<r<=0x42f617 and r!=0x42f610 for r in g.direct) and
                    not any(g.sizes[0x430300:0x430345]) and not any(g.leaders[0x430300:0x430345]),
                    'simplex guard bypass or table overlap')
            g.sizes[0x430300:0x430345]=bytes([TABLE])*69
        if kind=='pose-values':
            site=0x3772a6
            g.discover_switches([site])
            require(site in g.switches and g.switches[site]['count']==5,'missing texture pose selector')
            g.walk()
            require(not any(0x37729d<r<=site for r in g.direct),'texture pose guard bypass')
        if kind=='constraint-factory':
            site=0x3b557d
            g.discover_switches([site])
            require(site in g.switches and g.switches[site]['count']==14,
                    'missing constraint switch')
            g.walk()
            require(not any(0x3b5574<r<=site for r in g.direct),'constraint guard bypass')
        if kind=='fallback-textures':
            site=0x2f2a9e
            g.discover_switches([site])
            require(site in g.switches and g.switches[site]['count']==9,'missing texture color switch')
            g.walk()
            require(not any(0x2f2a95<r<=site for r in g.direct),'texture color guard bypass')
        if kind=='havok-mopp-query':
            mopp_dispatch(image,g,ins)
        if kind=='havok-narrow-phase':
            agent_switches(image,g,ins)
        if kind=='controller-updates':
            sequence_states(image,g,ins)
            g.walk()
        if kind=='script-commands':
            # Condition handlers are discovered only during this pass. Their
            # result tables are not part of the original control-flow graph.
            sites={int(k,16):n for k,n in row['conditionSwitches'].items()}
            procedure_results(image,g,ins)
            g.discover_switches(sites)
            require(len(sites)==6 and all(pc in g.switches and g.switches[pc]['count']==n
                    for pc,n in sites.items()),'bad condition result switches')
            g.walk()
            require(not any(g.switches[pc]['guard']<r<=pc for pc in sites for r in g.direct),
                    'new predecessor bypasses condition guard')
        if kind=='script-events':
            alarm_masks(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
            g.walk()
    if texture_data:
        for r in source_texture_data(image,g,texture_data,original_instructions(image,starts,mapping)):
            g.add(r,'source-texture-data',int(texture_data['sourceRva'],16))
        g.walk()
    if readers:
        for r,source in image_readers(image,g,original_instructions(image,starts,mapping)):
            g.add(r,'image-reader',source)
        g.walk()
        g.add(dds_header(image,g,original_instructions(image,starts,mapping)),'dds-header',0x3bab45)
        g.walk()
    if any(s['kind']=='scene-dispatch' for s in seeds):
        scene_dispatch(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
        g.walk()
        require(not any(0x47260f<r<=0x472621 for r in g.direct),'unguarded scene dispatch')
    if any(s['kind']=='vertex-channels' for s in seeds):
        vertex_channels(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
    if any(s['kind']=='vertex-converters' for s in seeds):
        vertex_converters(g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
        g.walk()
    if any(s['kind']=='alpha-compare' for s in seeds):
        alpha_compare(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
    if any(s['kind']=='scene-pass' for s in seeds):
        scene_pass(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
    if any(s['kind']=='secondary-pass' for s in seeds):
        secondary_pass(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
    if any(s['kind']=='screen-data-type' for s in seeds):
        getter=screen_data_type(image,extended_instructions(image,g,original_instructions(image,starts,mapping)))
        g.add(getter,'screen-data-type',0x2e2906)
        g.walk()
    if any(s['kind']=='shader-parameters' for s in seeds):
        shader_parameters(image,g,extended_instructions(image,g,original_instructions(image,starts,mapping)))
    if menus and 'slotsSha256' in menu_row:
        # TES4 selects the active texture stage count from the shader tier.
        # The bound lives in ECX, so the immediate-CMP switch scan misses it.
        require([ins(pc) for pc in (0x44ce86,0x44ce8b,0x44ce8d,0x44ce8f)]==[
            ('mov','ecx, 6'),('cmp','eax, ecx'),('ja','0x84cea8'),
            ('jmp','dword ptr [eax*4 + 0x84ceb4]')],'bad shader tier dispatch')
        stages=[word(image.data,0x44ceb4+4*i)-BASE for i in range(7)]
        require(stages==[0x44cea8]*2+[0x44ce96]*2+[0x44ce9d]*3,'bad shader tier table')
        for target in sorted(set(stages)):
            g.add(target,'shader-tier',0x44ce8f)
        for target,source in menu_slots(image,menu_row,methods,ins).items():
            g.add(target,'menu-slot',source)
        g.walk()
    if batches:
        from tools.analyze.aot_switches import extend_switches
        ins=extended_instructions(image,g,original_instructions(image,starts,mapping))
        forbidden=set()
        for batch in batches:
            havok_checks={'havok-restored-constraints':restored_constraints,
                          'havok-simulation-scratch':simulation_scratch,'havok-ray-visitor':ray_visitor,
                          'havok-force-controller':force_controller}
            if batch['kind'] in havok_checks:
                verify=havok_checks[batch['kind']]
                for target in verify(image,batch,ins):
                    g.add(target,batch['kind'],int(batch['sourceRva'],16))
                g.walk()
                require(not forbidden.intersection(g.direct),'Havok path bypasses switch guard')
                continue
            if batch['kind']=='restored-table-slots':
                from tools.analyze.aot_virtuals import restored_table_slots
                entries,digest=restored_table_slots(image,batch['tables'],ins)
                require(entries and digest==batch['sha256'],'changed restored table evidence')
                for target,source in entries.items():
                    g.add(target,batch['kind'],source)
                g.walk()
                require(not forbidden.intersection(g.direct),'restored table bypasses switch guard')
                continue
            if batch['kind']=='reviewed-virtual-batch':
                from tools.analyze.aot_virtuals import extend_virtuals
                extend_virtuals(image,g,batch,ins)
                require(not forbidden.intersection(g.direct),'virtual path bypasses switch guard')
                continue
            if batch['kind'] in ('message-replies','havok-deleting-batch','array-destructors','wave-io','key-array-releases','reversed-collectors','global-callbacks','single-slot-releases','member-releases','vector-members','record-iterator','reviewed-scene-slots','shader-property-slots','map-releases','ni-type-slots','scene-releases','quest-replies','sky-texture-replies','sort-comparators'):
                if batch['kind']=='message-replies':
                    require(menus and 'slotsSha256' in menu_row,'missing menu slot evidence')
                    entries=message_replies(image,batch,ins)
                elif batch['kind']=='havok-deleting-batch':
                    from tools.analyze.aot_virtuals import havok_releases_batch
                    entries=havok_releases_batch(image,batch,ins)
                elif batch['kind']=='array-destructors':
                    from tools.analyze.aot_virtuals import array_destructors
                    entries=array_destructors(image,ins)
                elif batch['kind']=='wave-io':
                    require(ins(0x291ad3)==('mov','dword ptr [esp + 0x9c], 0x564157') and
                            ins(0x291ade)==('mov','dword ptr [esp + 0xa0], 0x691950') and
                            ins(0x291b9f)==('call','dword ptr [0x9eb2d0]') and
                            hashlib.sha256(image.data[0x291950:0x291a7c]).hexdigest()==
                            'd4998387e545784517af7a08c756765521f1edf107187525aeb5feb4d0d64047',
                            'changed wave IOProc registration or selector')
                    entries={0x291950:0x291ade}
                    entries.update({word(image.data,0x291a68+4*i)-BASE:0x29195e for i in range(5)})
                elif batch['kind']=='key-array-releases':
                    from tools.analyze.aot_virtuals import key_array_releases
                    entries=key_array_releases(image,ins)
                elif batch['kind']=='reversed-collectors':
                    from tools.analyze.aot_virtuals import reversed_collectors
                    entries=reversed_collectors(image,ins)
                elif batch['kind']=='sort-comparators':
                    from tools.analyze.aot_virtuals import sort_comparators
                    entries=sort_comparators(image,ins)
                elif batch['kind']=='sky-texture-replies':
                    from tools.analyze.aot_virtuals import sky_texture_replies
                    entries=sky_texture_replies(image,ins)
                elif batch['kind']=='quest-replies':
                    from tools.analyze.aot_virtuals import quest_replies
                    entries=quest_replies(image,ins)
                elif batch['kind'] in ('reviewed-scene-slots','shader-property-slots'):
                    from tools.analyze.aot_virtuals import scene_slots, shader_property_slots
                    verify=scene_slots if batch['kind']=='reviewed-scene-slots' else shader_property_slots
                    entries,digest=verify(image,batch['tables'],ins)
                    require(entries and digest==batch['sha256'],'changed scene table evidence')
                elif batch['kind']=='scene-releases':
                    from tools.analyze.aot_virtuals import scene_releases
                    entries=scene_releases(image,batch['tables'],ins)
                elif batch['kind']=='ni-type-slots':
                    from tools.analyze.aot_virtuals import ni_type_slots
                    entries=ni_type_slots(image,batch['tables'],ins)
                elif batch['kind']=='map-releases':
                    from tools.analyze.aot_virtuals import map_releases
                    entries=map_releases(image,batch['tables'],ins)
                elif batch['kind']=='record-iterator':
                    from tools.analyze.aot_virtuals import record_iterator
                    entries=record_iterator(image,ins)
                elif batch['kind']=='vector-members':
                    from tools.analyze.aot_virtuals import vector_members
                    entries=vector_members(image,batch,ins)
                elif batch['kind']=='member-releases':
                    from tools.analyze.aot_virtuals import member_releases
                    entries=member_releases(image,ins)
                elif batch['kind']=='single-slot-releases':
                    from tools.analyze.aot_virtuals import single_slot_releases
                    entries=single_slot_releases(image,ins)
                else:
                    from tools.analyze.aot_virtuals import global_callbacks
                    entries=global_callbacks(ins)
                for target,source in entries.items():
                    g.add(target,batch['kind'],source)
                g.walk()
                require(not forbidden.intersection(g.direct),'callback path bypasses switch guard')
                continue
            for start,entries in SWITCH_JOINS.items():
                if not any(int(site,16)==start for _,site in batch['guardsAndSites']):
                    continue
                old,*cuts,end=entries
                require(old in g.known and int(mapping[pe.hx(old)]['endRva'],16)==end and
                        set(cuts)<={p-BASE for p,_,_,_ in image.md.disasm_lite(image.data[old:end],BASE+old)},
                        'invalid switch join boundary')
                g.known.remove(old)
                g.sizes[old:end]=bytes(end-old)
                g.leaders[old]=0
                g.add(old,'shared-switch-tail',start)
            new=extend_switches(image,g,batch,ins,mapping)
            require(not forbidden.intersection(new|g.direct),'overlapping or bypassed switch guard')
            forbidden.update(new)
        if any(b=='0x00005790' for batch in batches for _,b in batch.get('guardsAndSites',())):
            from tools.analyze.aot_switches import verify_allocation_edges
            verify_allocation_edges(g)
        if any(b=='0x001B19A8' for batch in batches for _,b in batch.get('guardsAndSites',())):
            incoming={p for p,(_,targets) in g.edges.items() if 0x1b19a1 in targets}
            require(incoming=={0x1b1990,0x1b199f},'unexpected menu switch predecessor')
    require(not g.gaps and not g.rejected,f'conflicts: {g.gaps[:3]} {g.rejected[:3]}')
    blocks=list(g.blocks())
    targets=g.known | {r for r,*_ in blocks}
    for r,run,kind,edges in blocks:
        require(kind!='gap' and all(t in targets for t in edges),f'incomplete extension {r:#x}')
    return blocks



def partition(dest,bodies,mapping):
    """Repack a touched unit by sorted RVA without moving any external boundary."""
    entries=[]
    for r in sorted(bodies):
        body=bodies[r]
        cost=len(body.encode())+80
        if entries and (len(entries)>=probe.MAX_BLOCKS or size+cost>probe.MAX_BYTES or page!=r>>16):
            yield name,bulk.finish_unit(dest,name,parts,entries)
            entries=[]
        if not entries:
            name=f'src/blocks_{r:08x}.cpp'
            parts=[bulk.HEADER]
            size,line,page=len(bulk.HEADER.encode())+256,bulk.HEADER.count('\n')+1,r>>16
        require(body.startswith(f'__attribute__((noinline)) void fn_{BASE+r:08x}('),'wrong function boundary')
        mapping[pe.hx(r)].update(unit=name,line=line)
        entries.append(BASE+r)
        parts.append(body)
        size+=cost
        line+=body.count('\n')
    if entries:
        yield name,bulk.finish_unit(dest,name,parts,entries)


def lower_frames(image,mapping,dest,stops):
    # Resumable translated frames use the guest exception chain. Host setjmp
    # frames would be invalid once the caller returns to the block dispatcher.
    changed=set()
    for pc,op,arg,operation in [
        (0x960948,'mov','dword ptr fs:[0], esp','wr32(c->fs_base, c->r[4]);'),
        (0x96098c,'pop','dword ptr fs:[0]','wr32(c->fs_base, rd32(c->r[4])); c->r[4] += 4;')
    ]:
        r=pc-BASE
        require(list(image.md.disasm_lite(image.data[r:r+7],pc))==[(pc,7,op,arg)],
                'changed SEH opcode')
        require(stops.pop(pe.hx(r))==8,'unexpected SEH stop')
        row=next(x for key,x in mapping.items() if int(key,16)<=r<int(x['endRva'],16))
        path=dest/row['unit']
        code=path.read_text()
        stop=f'reob_stop(c,8u,{pc:#x}u); return;'
        require(code.count(stop)==1,'expected one SEH site')
        path.write_text(code.replace(stop,operation))
        changed.add(row['unit'])
    return changed


def split_new_queries(image,blocks):
    # Freshly found code was not in the baseline stops.json. Cut it before
    # codegen using known instruction boundaries and the two exact encodings.
    for start,run,kind,targets in blocks:
        first=0
        for i,(r,size) in enumerate(run):
            if size!=2 or image.data[r:r+2] not in (b'\x0f\x31',b'\x0f\xa2'):
                continue
            resume=r+size
            require((i+1<len(run) and run[i+1][0]==resume) or
                    (i+1==len(run) and kind=='fallthrough' and list(targets)==[resume]),
                    'missing successor after CPU query')
            yield run[first][0],run[first:i+1],'cpu-query',[resume]
            first=i+1
        if first<len(run):
            yield run[first][0],run[first:],kind,targets


def cpu_continuations(image,mapping,stops):
    """Split pre-existing runs after CPU queries so resume never replays a prefix."""
    starts=sorted(int(k,16) for k in mapping)
    cuts=defaultdict(dict)
    for key,reason in stops.items():
        if reason not in (6,7):
            continue
        pc=int(key,16)
        i=bisect_right(starts,pc)-1
        require(i>=0,'missing CPU block')
        cuts[starts[i]][pc]='rdtsc' if reason==6 else 'cpuid'
    for start,sites in cuts.items():
        entry=mapping[pe.hx(start)]
        end=int(entry['endRva'],16)
        run=[]
        for va,size,op,arg in image.md.disasm_lite(image.data[start:end],BASE+start):
            r=va-BASE
            run.append((r,size))
            if r in sites:
                require(op==sites.pop(r) and size==2 and r+size<end,'invalid CPU query')
                yield run[0][0],run,'cpu-query',[r+size]
                run=[]
        require(not sites and run and sum(run[-1])==end,'incomplete CPU block')
        yield run[0][0],run,entry['exit'],[int(v,16) for v in entry['targets']]


def dynamic_driver(driver,layout):
    # Leave the import table unchanged. Use a separate region before the opaque
    # HMODULE tokens, with the same alignment as the static entry points.
    region=layout['regions']['imports']
    base=int(region['endVA'],16)-0x20000
    require(base>=int(region['startVA'],16),'missing dynamic stub space')
    marker='uint32_t probe_version()'
    guard='target >= stub_base && target < stub_end'
    require(driver.count(marker)==1 and driver.count(guard)==1,'unexpected driver template')
    code=(f'static_assert(stub_end<={base:#x}u);\n'
          f'uint32_t dynamic_base() {{ return {base:#x}u; }}\n')
    code+='''uint32_t resume_cpu(uint32_t pc, uint32_t kind) {
    if ((kind != 6 && kind != 7) || reob_fault != kind || cpu.eip != pc) return 0;
    cpu.eip = pc + 2;
    reob_fault = 0;
    reason = Budget;
    return 1;
}
'''
    return driver.replace(marker,code+marker).replace(guard,
        f'(({guard}) || (target >= dynamic_base() && target < dynamic_base()+65536u))')


def masked_counters(image,row,ins):
    require(int(row['sourceRva'],16)==0x2f669e and
            [ins(r) for r in (0x2f6685,0x2f6688,0x2f668b,0x2f668e,0x2f6691,0x2f6697,0x2f669e)]==[
        ('mov','eax, dword ptr [esi + 0x24]'),('and','eax, 0x3f'),('add','eax, -0x14'),
        ('cmp','eax, 9'),('ja','0x6f671a'),('movzx','eax, byte ptr [eax + 0x6f6964]'),
        ('jmp','dword ptr [eax*4 + 0x6f6950]')] and
        [word(image.data,0x2f6950+4*i) for i in range(5)]==[
            0x6f672b,0x6f66a5,0x6f66e6,0x6f6700,0x6f671a] and
        image.data[0x2f6964:0x2f696e]==bytes([0,1,4,4,4,4,2,1,4,3]),
        'bad masked counter table')
    return [0x2f66a5,0x2f66e6,0x2f6700,0x2f672b]


def actor_transition(image,row,ins):
    require(int(row['sourceRva'],16)==0x1e665f and
            [ins(r) for r in (0x1e6643,0x1e6647,0x1e664a,0x1e664d,0x1e6652,0x1e6658,0x1e665f)]==[
        ('movzx','eax, byte ptr [edi + 4]'),('add','eax, -0x13'),('cmp','eax, 0x17'),
        ('mov','byte ptr [esp + 0x14], 0'),('ja','0x5e6d2d'),
        ('movzx','edx, byte ptr [eax + 0x5e7080]'),('jmp','dword ptr [edx*4 + 0x5e7050]')],
        'bad actor transition guard')
    entries=[word(image.data,0x1e7050+4*i)-BASE for i in range(12)]
    require(entries==[0x1e69f3,0x1e6735,0x1e6b19,0x1e6804,0x1e68e3,0x1e67a4,0x1e6666,
                      0x1e68ab,0x1e6c2f,0x1e696b,0x1e6b80,0x1e6d2d] and
            image.data[0x1e7080:0x1e7098]==bytes([0,1,2,3,11,11,4,5,11,11,11,11,11,11,
                                                 6,7,11,11,11,8,11,9,11,10]),
            'bad actor transition tables')
    return entries[:-1]


def fast_image_dispatch(code):
    """Only out-of-image PCs can be imports or the return sentinel."""
    marker='uint32_t run(uint32_t budget) {'
    guards="""        if (target == return_sentinel) return reason = Returned;
        if (((target >= stub_base && target < stub_end) || (target >= dynamic_base() && target < dynamic_base()+65536u)) && !(target & 15))
            return reason = NeedsHost;
"""
    original=guards+"""        if (target < image_base || target - image_base >= image_size)
            return reason = InvalidPC;
"""
    require(code.count(marker)==1 and code.count(original)==1,'unexpected dispatch guards')
    # dynamic_driver already asserts stub_end <= dynamic_base().
    bounds='static_assert(return_sentinel < image_base && image_base <= stub_base && image_size <= stub_base - image_base);'
    fast=('        if (target - image_base >= image_size) {\n'
          +''.join('    '+line for line in guards.splitlines(keepends=True))
          +'            return reason = InvalidPC;\n        }\n')
    return code.replace(marker,bounds+'\n'+marker).replace(original,fast)


def add_bulk_movs(code,hook):
    stub='int recomp_rep_bulk(X86 *, uint32_t, int) { return 0; }'
    require(code.count(stub)==1,'unexpected REP bulk hook')
    return code.replace(stub,hook)


def add_threads(dest,manifest,seeds,mapping,*,inline=False,bulk_movs=False):
    starts={int(s['rva'],16) for s in seeds if s['kind']=='thread-entry'}
    require(starts and all(pe.hx(r) in mapping for r in starts),'untranslated thread entry')
    layout=json.loads((dest/'initializers/initializers.json').read_bytes())['layout']
    driver=dest/'driver.cpp'
    code=driver.read_text()
    start=code.index('void enter(uint32_t target) {')
    end=code.index('uint32_t run(uint32_t budget)',start)
    # Derive main and child initialization from the same sealed CPU template.
    body=code[code.index('    cpu = {};',start,end):code.index('    reason = Budget;',start,end)]
    require(body.count('init_tls(0)')==1 and 'wr32(cpu.r[4], return_sentinel);' in body,
            'unexpected CPU initialization')
    init=('static void start_cpu(X86& cpu, uint32_t slot, uint32_t target) {\n'
          +body.replace('init_tls(0)','init_tls(slot)')+'}\n')
    entries=' || '.join(f'target == {BASE+r:#x}u' for r in sorted(starts))
    init+=f"static constexpr unsigned thread_slots = {layout['threadSlots']};\n"
    init+='uint32_t thread_entry(uint32_t target) { return '+entries+'; }\n'
    template=ROOT/'runtime/threads.inc'
    driver_code=code[:start]+init+template.read_text()+'\n'+code[end:]
    if bulk_movs:
        hook=ROOT/'runtime/rep_movs.inc'
        driver_code=add_bulk_movs(driver_code,hook.read_text())
        manifest['generator']['runtime/rep_movs.inc']=probe.sha(hook)
    driver.write_text(fast_image_dispatch(driver_code) if inline else driver_code)
    manifest['generator']['runtime/threads.inc']=probe.sha(template)
    manifest['exports'].extend(['thread_entry','thread_prepare','thread_switch','thread_retire',
                                'watch_filter','watch_left','run_watched','last_address','stop_address'])


# Short, measured cycles in the 1.0.228 scene profile. Only use the translated
# functions themselves. Every side exit must return to the normal PC checks.
SCENE_LOOPS=((0x714c37,0x714c3b),(0x6d34b8,),(0x6d3390,0x6d3385),
             (0x6d4103,),(0x6d7620,0x6d7624),(0x6d34f0,),(0x6d3480,))


def link_scene_loops(dest,mapping,cycles=SCENE_LOOPS):
    driver=dest/'driver.cpp'
    code=driver.read_text()
    touched=set()
    for cycle in cycles:
        first=cycle[0]
        name=f'cycle_{first:08x}'
        unit=mapping[pe.hx(first-BASE)]['unit']
        path=dest/unit
        lines=path.read_text().splitlines(keepends=True)
        declaration=f'uint32_t {name}(X86* c, uint32_t left, uint32_t* last)'
        body=[declaration+' {','    for (;;) {']
        for pc,nxt in zip(cycle,cycle[1:]+cycle[:1]):
            row=mapping[pe.hx(pc-BASE)]
            successor=pe.hx(nxt-BASE)
            branch=row['exit']=='branch' and len(row['targets'])==2 and successor in row['targets']
            fallthrough=(row['exit']=='fallthrough' and row['targets']==[successor] and
                         row.get('endRva')==successor)
            require(row['unit']==unit and row['entry']==f'fn_{pc:08x}' and
                    row['guestVA']==pe.hx(pc) and (branch or fallthrough),
                    'unverified scene loop edge')
            i=row['line']-1
            require(lines[i].startswith(f'__attribute__((noinline)) void fn_{pc:08x}('),
                    'wrong scene loop function')
            lines[i]=lines[i].replace('noinline','always_inline')
            # The outer run loop already charged the first block. Debit
            # another only when we actually take an in-cycle edge.
            body.extend([f'        fn_{pc:08x}(c);',f'        *last = {pc:#x}u;',
                         f'        if (!left || c->eip != {nxt:#x}u || reob_fault) return left;',
                         '        --left;'])
        body+=['    }','}']
        path.write_text(''.join(lines)+'\n'.join(body)+'\n')
        touched.add(unit)
    check='dispatch(&cpu, target)'
    require(code.count(check)==1,'unknown loop dispatcher')
    driver.write_text(code.replace(check,'dispatch(&cpu, target, budget, previous)'))
    return touched


def refine(src,dest,post=False,*,baseline=False,scene_loops=False,inline_dispatch=False,scene_regions=None,
           expanded_regions=None,bulk_movs=None,container_regions=False,driver_regions=None,walk_regions=False,walk_prefix=False):
    if bulk_movs is None:
        bulk_movs=post and not baseline
    require(not bulk_movs or post,'bulk MOVS requires post-window export')
    if scene_regions is None:
        scene_regions=post and not (baseline or inline_dispatch or scene_loops)
    if expanded_regions is None:
        expanded_regions=scene_regions
    if driver_regions is None:
        driver_regions=expanded_regions
    require(not driver_regions or expanded_regions,'driver lookup requires expanded regions')
    require(not container_regions or expanded_regions,'container regions require expanded regions')
    require(not walk_prefix or walk_regions,'walk prefix requires walk regions')
    require(not walk_regions or expanded_regions,'walk regions require expanded regions')
    require(not expanded_regions or scene_regions,'expanded regions require scene regions')
    require(not scene_regions or post and not baseline and not scene_loops,
            'scene regions require post-window pages without scene loops')
    require(not inline_dispatch or post and not baseline,'inline dispatch requires post-window page dispatch')
    require(not scene_loops or post and not baseline,'scene loops require post-window page dispatch')
    manifest=snapshot(src)
    require(manifest['scope']=='discovered-cfg' and bool(manifest.get('observedSha256'))==post
            and not manifest.get('postWindowSha256'),'unexpected source stage')
    require(probe.sha(ROOT/'analysis'/PROFILE/'cfg.json')==manifest['cfgSha256'],'changed CFG')
    image,kit,path=pe.load()
    from recompcore.translate import translate_block
    require(image.core_module.digest==manifest['executable'],'different executable')
    source=pe.CONFIG/('post-window.json' if post else 'observed.json')
    seeds=json.loads(source.read_text())
    mapping=json.loads((src/'source-map.json').read_bytes())
    blocks=list(split_new_queries(image,extend(image,mapping,seeds)))
    require(blocks,'no new entries')
    units=defaultdict(list)
    for k,row in mapping.items():
        units[row['unit']].append(int(k,16))
    keys=sorted(min(group) for group in units.values())
    stops=json.loads((src/'stops.json').read_bytes())
    queries=[] if post else list(cpu_continuations(image,mapping,stops))
    replaced={r for r,*_ in queries if pe.hx(r) in mapping}
    if any(s['kind']=='inflate-states' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x30bc68<=r<0x30bc75]
        require(shared==[(0x30bc68,'fallthrough'),(0x30bc6d,'return')],'bad inflate epilogue split')
        replaced.add(0x30bc68)
    if any(s['kind']=='menu-factory' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x17bd55<=r<0x17bd6a]
        require(shared==[(0x17bd55,'fallthrough'),(0x17bd58,'return')],'bad menu epilogue split')
        replaced.add(0x17bd55)
    if any(s['kind']=='distance-scale' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x99155<=r<0x9919e]
        require(shared==[(0x99155,'fallthrough'),(0x99161,'fallthrough'),(0x99165,'branch')],
                'bad distance scale split')
        replaced.add(0x99155)
    if any(s['kind']=='save-file-mode' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x5c317<=r<0x5c337]
        require(shared==[(0x5c317,'fallthrough'),(0x5c319,'call')],'bad save stream split')
        replaced.add(0x5c317)
    if any(s['kind']=='actor-transition' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x1e6d2d<=r<0x1e6d3a]
        require(shared==[(0x1e6d2d,'fallthrough'),(0x1e6d32,'branch')],'bad actor join split')
        replaced.add(0x1e6d2d)
    if any(s['kind']=='mesh-variants' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x14b0a1<=r<0x14b0ad]
        require(shared==[(0x14b0a1,'fallthrough'),(0x14b0a5,'branch')],'bad mesh join split')
        replaced.add(0x14b0a1)
    if any(s['kind']=='four-receivers' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0x25e1a6<=r<0x25e1b3]
        require(shared==[(0x25e1a6,'fallthrough'),(0x25e1a8,'call')],'bad receiver join split')
        replaced.add(0x25e1a6)
    if any(s['kind']=='script-operators' for s in seeds):
        shared=[(r,kind) for r,_,kind,_ in blocks if 0xe9ffe<=r<0xea04a]
        require(shared==[(0xe9ffe,'fallthrough'),(0xea006,'fallthrough'),(0xea00e,'jump')],
                'bad script operator split')
        replaced.add(0xe9ffe)
    for batch in (s for s in seeds if s['kind']=='reviewed-switch-batch'):
        for _,site in batch['guardsAndSites']:
            if int(site,16) not in SWITCH_JOINS:
                continue
            old,*cuts,end=SWITCH_JOINS[int(site,16)]
            original=mapping[pe.hx(old)]
            shared=[(r,sum(run[-1]),kind,list(edges)) for r,run,kind,edges in blocks if old<=r<end]
            expected=[(p,q,'fallthrough',[q]) for p,q in zip([old]+cuts,cuts)]
            expected.append((cuts[-1],end,original['exit'],[int(t,16) for t in original['targets']]))
            require(shared==expected,f'changed switch tail {old:#x}')
            replaced.add(old)
    additions=defaultdict(list)
    for row in blocks+queries:
        i=bisect_right(keys,row[0])-1
        require(i>=0,'address before first shard')
        additions[f'src/blocks_{keys[i]:08x}.cpp'].append(row)
    engine=bulk.controlled(kit,image,stops)
    adapter=X87Adapter(path)
    touched=[]
    dispatch_keys={BASE+r for r in keys}
    for name,group in additions.items():
        old=units[name]
        prefix=(src/name).read_text().split(f'bool unit_{BASE+old[0]:08x}(')
        require(len(prefix)==2,'invalid shard')
        require(prefix[0].startswith(bulk.HEADER),'unrecognized C++ preamble')
        lines=prefix[0].splitlines(keepends=True)
        offsets=[mapping[pe.hx(r)]['line']-1 for r in old]+[len(lines)]
        bodies={r:''.join(lines[offsets[i]:offsets[i+1]]) for i,r in enumerate(old)}
        for r,run,kind,targets in group:
            code='\n'.join(adapter.adapt(translate_block(kit,engine,run)))+'\n'
            code=re.sub(r'RECOMP_BACKEDGE\(c\); goto L_([0-9a-f]{8});',
                        lambda m:'recomp_jump(c, 0x'+m[1]+'u);',code)
            require(not engine.unmodelled and not any(t in code for t in
                    ('recomp_unmodelled','__builtin_trap','recomp_unknown','TAIL_FN','setjmp(','RECOMP_BACKEDGE')),
                    f'unsupported code at {r:#x}')
            require(r not in bodies or r in replaced,'duplicate extension')
            bodies[r]='__attribute__((noinline)) '+code
            mapping[pe.hx(r)]=dict(guestVA=pe.hx(BASE+r),entry=f'fn_{BASE+r:08x}',
                endRva=pe.hx(sum(run[-1])),exit=kind,targets=list(map(pe.hx,targets)))
        for unit,key in partition(dest,bodies,mapping):
            require(unit==name or key not in dispatch_keys,'overlapping unit')
            dispatch_keys.add(key)
            touched.append(unit)
    if not post:
        touched=sorted(set(touched)|lower_frames(image,mapping,dest,stops))
        manifest['cpuContinuations']=len(queries)-len(replaced)
    manifest['cpuContinuations']+=sum(kind=='cpu-query' for _,_,kind,_ in blocks)
    require(sum(reason in (6,7) for reason in stops.values())==manifest['cpuContinuations'],
            'missing CPU continuation')
    if post and not baseline:
        code=page_dispatch(sorted(dispatch_keys),max(BASE+int(k,16) for k in mapping),
                           [cycle[0] for cycle in SCENE_LOOPS] if scene_loops else (),inline=inline_dispatch)
        manifest['generator']['tools/build_client.py']=probe.sha(ROOT/'tools/build_client.py')
        manifest['dispatch']='pages-4k-inline' if inline_dispatch else 'pages-4k'
    else:
        code=bulk.dispatch(sorted(dispatch_keys))
    (dest/'dispatch.inc').write_text(code)
    with (dest/'source-map.json').open('w') as stream:
        stream.write('{\n')
        for n,k in enumerate(sorted(mapping)):
            if n: stream.write(',\n')
            stream.write(json.dumps(k)+':'+json.dumps(mapping[k],separators=(',',':')))
        stream.write('\n}\n')
    if post:
        add_threads(dest,manifest,seeds,mapping,inline=inline_dispatch,bulk_movs=bulk_movs)
        if scene_loops:
            touched=sorted(set(touched)|link_scene_loops(dest,mapping))
            manifest['sceneLoops']=[list(map(pe.hx,cycle)) for cycle in SCENE_LOOPS]
        if scene_regions:
            from tools.export import regions
            if walk_prefix:
                hook=ROOT/'runtime/walk_prefix.inc'
                shutil.copyfile(hook,dest/hook.name)
                manifest['generator']['runtime/walk_prefix.inc']=probe.sha(hook)
                manifest['walkPrefix']=True
            pcs=regions.link_regions(dest,mapping,expanded=expanded_regions,container=container_regions,
                                     walk=walk_regions,front=driver_regions,walk_prefix=walk_prefix)
            manifest['sceneRegions']=[pe.hx(pc) for pc in pcs]
            if expanded_regions:
                manifest['regionIndex']='u8-driver' if driver_regions else 'u8'
            manifest['generator']['tools/export/regions.py']=probe.sha(ROOT/'tools/export/regions.py')
        manifest.update(postWindowSha256=probe.sha(source),preWindowManifestSha256=probe.sha(src/'manifest.json'))
    else:
        layout=json.loads((pe.CONFIG/'layout.json').read_text())
        (dest/'driver.cpp').write_text(dynamic_driver((src/'driver.cpp').read_text(),layout))
        manifest['exports'].extend(['dynamic_base','resume_cpu'])
        manifest.update(observedSha256=probe.sha(source),baseManifestSha256=probe.sha(src/'manifest.json'))
        manifest['baseBodiesSha256']=manifest.pop('bodiesSha256')
    probe.save(dest/'stops.json',stops)
    manifest.update(blocks=len(mapping),stopsByReason=Counter(stops.values()),changedUnits=sorted(touched))
    manifest['fp']=dict(Counter(manifest['fp'])+Counter(adapter.counts))
    for name in ('tools/export/extended.py','tools/analyze/crt.py','tools/analyze/havok.py','tools/analyze/nif.py'):
        manifest['generator'][name]=probe.sha(ROOT/name)
    manifest['generator']['tools/export/refine.py']=probe.sha(Path(__file__))
    manifest['generator']['tools/analyze/renderer.py']=probe.sha(ROOT/'tools/analyze/renderer.py')
    manifest['generator']['tools/analyze/scripts.py']=probe.sha(ROOT/'tools/analyze/scripts.py')
    manifest['shards']=len(dispatch_keys)
    (dest/'manifest.json').unlink()
    manifest['files']=probe.file_map(dest)
    manifest['sources']=sorted(p for p in manifest['files'] if p.endswith('.cpp'))
    probe.save(dest/'manifest.json',manifest)
    print('added',len(blocks)+len(queries)-len(replaced),'blocks across',len(touched),'units')


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',type=Path,default=ROOT/'generated/client')
    cli.add_argument('--output',type=Path,default=ROOT/'generated/refined')
    cli.add_argument('--post-window',action='store_true')
    cli.add_argument('--bulk-movs',action=argparse.BooleanOptionalAction,help='Use bulk copies for disjoint forward guest REP MOVS')
    cli.add_argument('--walk-prefix',action='store_true',help='Batch proven search and copy iterations with --walk-regions')
    cli.add_argument('--walk-regions',action='store_true',help='Link two loops sampled on the outdoor walk')
    cli.add_argument('--container-regions',action='store_true',help='Add sampled container-menu paths to expanded regions')
    cli.add_argument('--driver-regions',action=argparse.BooleanOptionalAction,help='Inline the region index in the driver')
    cli.add_argument('--expanded-regions',action=argparse.BooleanOptionalAction,help='Index the wider sample with one byte per address range')
    cli.add_argument('--scene-regions',action=argparse.BooleanOptionalAction,help='Link sampled branch paths within the block budget')
    cli.add_argument('--scene-loops',action='store_true',help='Link measured short scene cycles within the block budget')
    cli.add_argument('--inline-dispatch',action='store_true',help='Inline the page router and check special PCs outside the image')
    cli.add_argument('--baseline',action='store_true',help='retain the binary-search shard dispatcher')
    args=cli.parse_args()
    src,dest=args.source,args.output.absolute()
    require(not dest.is_symlink() and not dest.resolve().is_relative_to(src.resolve()),'invalid output')
    snapshot(src)
    dest.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=dest.parent) as work:
        new=Path(work)/'client'
        shutil.copytree(src,new)
        refine(src,new,args.post_window,baseline=args.baseline,scene_loops=args.scene_loops,
               inline_dispatch=args.inline_dispatch,scene_regions=args.scene_regions,
               expanded_regions=args.expanded_regions,bulk_movs=args.bulk_movs,
               container_regions=args.container_regions,driver_regions=args.driver_regions,walk_regions=args.walk_regions,
               walk_prefix=args.walk_prefix)
        if dest.exists():
            require(snapshot(dest)==snapshot(new),'different output present')
        else:
            new.rename(dest)


if __name__=='__main__':
    main()
