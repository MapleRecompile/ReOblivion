import json
import unittest

from tools.accept_winmain import check_new_game, check_race_name, check_race_done, check_loading_samples, check_pending_reads
from tools.analyze.pe import REPORT


def recorded(stage):
    return json.loads((REPORT / f'{stage}-streamed.json').read_bytes())


class LoadingTraceTests(unittest.TestCase):
    def test_loading_sample_limits(self):
        first=dict(atUs=500,bytes=12,readbackUs=300)
        second=dict(atUs=800,bytes=20,readbackUs=700)
        loading=dict(io={'arrived':{'bytes':24},'elapsedMs':1},frames=[first,second])
        check_loading_samples(loading)
        for bad in [dict(atUs=799),dict(bytes=11),dict(bytes=25),dict(readbackUs=-1),
                    dict(readbackUs=701),dict(bytes=None),dict(atUs=1.5)]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                check_loading_samples(dict(loading,frames=[first,{**second,**bad}]))

    def test_worker_timing(self):
        first=dict(atUs=1000,runUs=500,waitUs=400,readbackUs=200,bytes=0)
        last=dict(atUs=2000,runUs=700,waitUs=1200,readbackUs=100,bytes=8)
        loading=dict(io={'arrived':{'bytes':8},'elapsedMs':3},frames=[first,last])
        check_loading_samples(loading,runtime=True)
        for bad in [dict(runUs=499),dict(waitUs=399),dict(waitUs=1260),dict(runUs=None)]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                check_loading_samples(dict(loading,frames=[first,{**last,**bad}]),runtime=True)

    def test_loading_capture_points(self):
        for name, strips, assets in [('new-game', False, False), ('loading-strips', True, False),
                                     ('loading-assets', True, True), ('sphere', True, True),
                                     ('release', True, True), ('widths', True, True), ('streams', True, True),
                                     ('malleable', True, True), ('phantom', True, True),
                                     ('overlap', True, True), ('mopp', True, True), ('queries', True, True),
                                     ('bc3', True, True), ('texture-reserve', True, True),
                                     ('character-proxy', True, True), ('proxy-contacts', True, True),
                                     ('closest-point', True, True), ('matrix-pair', True, True),
                                     ('world-timer', True, True), ('bool-pose', True, True),
                                     ('target-parameters', True, True), ('scene-delta', True, True),
                                     ('distance-scale', True, True), ('offscreen-draw', True, True),
                                     ('scene-directions', True, True), ('vertex-converters', True, True),
                                     ('shader-parameters', True, True), ('program-strip', True, True)]:
            with self.subTest(stage=name):
                report = recorded(name)
                self.assertEqual(check_new_game(report, strips, assets), report['menuFrame']['frames'])

    def test_sphere_build_and_local_stop(self):
        report = recorded('sphere')
        local = json.loads((REPORT/'sphere-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'], local['wasmSha256'])
        self.assertEqual(local['stop']['pc'], '0x7104e0')
        self.assertEqual(local['stop']['returnPC'], '0x6fdc0a')
        self.assertEqual(local['frames']['strips'], local['presentCalls']-local['startPresent'])
        previous = json.loads((REPORT/'support-local-trace.json').read_bytes())
        self.assertEqual(local['pageReuse']['firstUse']['peak']['ranges'],
                         previous['pageReuse']['firstUse']['peak']['ranges'])

    def test_rigid_release_capture(self):
        report = recorded('release')
        local = json.loads((REPORT/'release-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'], local['wasmSha256'])
        self.assertEqual(local['stop']['pc'], '0x7d0a40')
        self.assertEqual(local['stop']['returnPC'], '0x740213')
        self.assertEqual(local['frames']['strips'], local['presentCalls']-local['startPresent'])
        self.assertGreater(local['frames']['nullStageDraws'], 0)

    def test_geometry_stream_capture(self):
        local = json.loads((REPORT/'widths-local-trace.json').read_bytes())
        self.assertEqual(recorded('widths')['engine']['wasmSha256'], local['wasmSha256'])
        self.assertEqual(local['stop']['factories'], ['0x731920', '0x7459b0'])
        self.assertEqual(local['stop']['returnPC'], '0x70f740')
        self.assertEqual(local['frames']['strips'], 97)
        self.assertEqual(local['presentCalls']-local['startPresent'], 97)

    def test_engine_restart_cache(self):
        sessions = recorded('engine-cache')
        cold, warm = sessions['first'], sessions['reopened']
        self.assertEqual(cold['engine'], recorded('release')['engine'])
        self.assertEqual(cold['engine'], warm['engine'])
        self.assertEqual(cold['engineNetworkBytes'], cold['engine']['encodedBytes'])
        self.assertEqual(warm['engineNetworkBytes'], 0)
        for session in (cold, warm):
            self.assertEqual(session['io']['arrived']['bytes'],
                             session['manifestBytes'] + session['assetEncodedBytes'] + session['engineNetworkBytes'])
        self.assertEqual([cold['menuFrame']['revisions'],warm['menuFrame']['revisions']], [[0,2],[2,3]])

    def test_phantom_dispatch_capture(self):
        for stage,pc,caller,table in [('malleable','0x753570','0x71a64b','0xa4bdd8'),
                                      ('phantom','0x7c2930','0x7c184c','0xa40288')]:
            local=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            self.assertEqual(recorded(stage)['engine']['wasmSha256'],local['wasmSha256'])
            self.assertEqual(local['stop']['pc'],pc)
            self.assertEqual(local['stop']['returnPC'],caller)
            candidate=local['stop']['candidates'][0]
            self.assertEqual((candidate['base'],candidate['offset']),(table,8))
            self.assertEqual(local['frames']['strips'],local['presentCalls']-local['startPresent'])

    def test_loading_call_counts_and_mopp_dispatch(self):
        for stage,pc in [('overlap','0x79ed90'),('avoid','0x8331dc'),('mopp','0x8371ec')]:
            local=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            self.assertEqual(local['stop']['pc'],pc)
            if stage!='avoid':
                self.assertEqual(recorded(stage)['engine']['wasmSha256'],local['wasmSha256'])
            if stage!='overlap':
                self.assertEqual(local['stop']['opcode'],40)
                self.assertNotIn('returnPC',local['stop'])
            calls=local['loadingCalls']
            top=calls['top']
            self.assertEqual(len(top),12)
            self.assertEqual(calls['total'],sum(row['count'] for row in top)+calls['other'])
            self.assertEqual({r['name'] for r in top[:3]},
                             {'kernel32.dll!'+s for s in ('GetLastError','SetLastError','TlsGetValue')})

    def test_character_listener_loading(self):
        for stage, pc, ret, base, offset in [
            ('contact-release', '0x754b30', '0x754ad4', '0xa41cc8', 8),
            ('character-proxy', '0x719f50', '0x754e7f', '0xa3d0fc', 8),
            ('proxy-contacts', '0x7a4030', '0x72083f', '0xa484c4', 24),
            ('controller-entry', '0x8329b0', '0x7eb87c', '0xa4dc70', 4),
            ('closest-point', '0x7a2ba0', '0x828c5a', '0xa483c4', 4),
        ]:
            with self.subTest(stage=stage):
                report = json.loads((REPORT / f'{stage}-local-trace.json').read_bytes())
                if stage in ('character-proxy', 'proxy-contacts', 'closest-point'):
                    self.assertEqual(report['wasmSha256'], recorded(stage)['engine']['wasmSha256'])
                stop = report['stop']
                self.assertEqual((stop['thread'], stop['pc'], stop['returnPC']), (1, pc, ret))
                slot = stop['candidates'][0]
                self.assertEqual((slot['base'], slot['offset']), (base, offset))
                self.assertEqual((stop['copies'], len(stop['reads'])), (7, 7))
                self.assertTrue(all(r['source'] and r['destination'] and not r['result']
                                    for r in stop['reads']))

    def test_timed_offsets_and_matrix_path(self):
        def checkpoint(stage):
            report=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            self.assertEqual(report['stop']['copies'],7)
            self.assertTrue(all(not x['result'] for x in report['stop']['reads']))
            return report
        jump=checkpoint('body-contacts')['stop']
        self.assertEqual((jump['jumpSite'],jump['pc']),('0x53f04a','0x53f051'))
        self.assertNotIn('returnPC',jump)
        browser=recorded('matrix-pair')
        check_loading_samples(browser['menuFrame']['loading'])
        for stage,method,site,ret in [
            ('timed-offsets','RotationYawPitchRoll','0x974c68','0x8958cb'),
            ('rotation-only','Transpose','0x974c44','0x8958d8'),
        ]:
            report=checkpoint(stage)
            self.assertEqual(report['wasmSha256'],browser['engine']['wasmSha256'])
            stop=report['stop']
            self.assertEqual((stop['reason'],stop['symbol'],stop['site'],stop['returnPC']),
                             ('unimplemented','d3dx9_27.dll!D3DXMatrix'+method,site,ret))
        final=checkpoint('matrix-pair')
        self.assertEqual(final['wasmSha256'],browser['engine']['wasmSha256'])
        stop=final['stop']
        self.assertEqual((stop['pc'],stop['returnPC']),('0x7c71e0','0x7bfd14'))
        slot=stop['candidates'][0]
        self.assertEqual((slot['base'],slot['offset']),('0xa4b8c4',12))

    def test_world_timer_capture(self):
        browser=recorded('world-timer')
        check_loading_samples(browser['menuFrame']['loading'])
        report=json.loads((REPORT/'world-timer-local-trace.json').read_bytes())
        self.assertEqual(report['wasmSha256'],browser['engine']['wasmSha256'])
        stop=report['stop']
        self.assertEqual((stop['pc'],stop['returnPC']),('0x787ff0','0x765871'))
        slot=stop['candidates'][0]
        self.assertEqual((slot['base'],slot['offset']),('0xa43d00',176))

    def test_emitter_capture(self):
        browser=recorded('bool-pose')
        check_loading_samples(browser['menuFrame']['loading'],runtime=True)
        report=json.loads((REPORT/'bool-pose-local-trace.json').read_bytes())
        self.assertEqual(report['wasmSha256'],browser['engine']['wasmSha256'])
        stop=report['stop']
        self.assertEqual((stop['jumpSite'],stop['pc']),('0x86bae8','0x86bc35'))
        self.assertNotIn('returnPC',stop)
        self.assertEqual(len(report['newGame']['worldFXUnavailable']),25)

    def test_target_parameter_capture(self):
        browser=recorded('target-parameters')
        check_loading_samples(browser['menuFrame']['loading'],runtime=True)
        report=json.loads((REPORT/'target-parameters-local-trace.json').read_bytes())
        self.assertEqual(report['wasmSha256'],browser['engine']['wasmSha256'])
        self.assertLessEqual(browser['maxRange'],128*1024)
        stop=report['stop']
        self.assertEqual((stop['pc'],stop['returnPC']),('0x6d2480','0x6c947a'))
        slot=stop['candidates'][0]
        self.assertEqual((slot['base'],slot['offset']),('0xa37610',16))
        self.assertEqual((stop['textures']['targets'],stop['textures']['targetBytes']),(4,4915200))
        self.assertEqual((stop['copies'],len(stop['reads'])),(7,7))
        self.assertTrue(all(x['source'] and x['destination'] and not x['result'] for x in stop['reads']))

    def test_offscreen_clear(self):
        report=json.loads((REPORT/'rtbuffer-local-trace.json').read_bytes())
        stop=report['stop']
        self.assertEqual((stop['pc'],stop['returnPC']),('0x8580f0','0x708a68'))
        self.assertEqual(report['frames']['offscreenClears'],1)
        clear=report['frames']['firstOffscreen']
        self.assertEqual(clear,dict(site='0x6c99fd',flags=7,color='0x121b1b',z=1,stencil=0,
                                    width=640,height=480,mip=0,opaque=False,format=21,
                                    count=1,rect=[0,0,640,480]))
        gpu=json.loads((REPORT/'graphics-readback.json').read_bytes())
        expected=int(clear['color'],16)
        self.assertIn([clear['format'],expected,expected,0xff123456],gpu['offscreen'])

    def test_shadow_scene_capture(self):
        local=json.loads((REPORT/'accumulator-local-trace.json').read_bytes())
        stop=local['stop']
        self.assertEqual((stop['pc'],stop['returnPC']),('0x866700','0x70896c'))
        slot=stop['candidates'][0]
        self.assertEqual((slot['base'],slot['offset']),('0xa58cc0',124))
        self.assertEqual(local['frames']['offscreenClears'],1)

    def test_scene_callback_and_pending_reads(self):
        before=json.loads((REPORT/'visible-nodes-local-trace.json').read_bytes())
        self.assertEqual((before['stop']['pc'],before['stop']['returnPC']),('0x404a90','0x86b767'))
        local=json.loads((REPORT/'scene-delta-local-trace.json').read_bytes())
        self.assertEqual((local['stop']['pc'],local['stop']['jumpSite']),('0x499136','0x4990fd'))
        self.assertNotIn('returnPC',local['stop'])
        report=recorded('scene-delta')
        self.assertEqual(local['wasmSha256'],report['engine']['wasmSha256'])
        loading=report['menuFrame']['loading']
        check_loading_samples(loading,runtime=True)
        check_pending_reads(loading)
        for buckets in [None,{},dict(none=-1),dict(none=0.1),dict(multiple=10**7)]:
            with self.subTest(buckets=buckets), self.assertRaises(ValueError):
                check_pending_reads(dict(loading,pendingAtWaitUs=buckets))

    def test_offscreen_indexed_draw(self):
        for stage in ('distance-scale','offscreen-draw'):
            local=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            report=recorded(stage)
            self.assertEqual(local['wasmSha256'],report['engine']['wasmSha256'])
            loading=report['menuFrame']['loading']
            check_loading_samples(loading,runtime=True)
            check_pending_reads(loading)
            stop=local['stop']
            if stage=='distance-scale':
                self.assertEqual(stop['reason'],'D3D9 indexed draw: attachments')
                self.assertEqual(stop['returnPC'],'0x6cbf2a')
                continue
            self.assertEqual((stop['jumpSite'],stop['pc']),('0x872621','0x87302e'))
            self.assertNotIn('returnPC',stop)
            frames=local['frames']
            self.assertEqual(frames['offscreenDraws'],1)
            self.assertEqual(frames['firstOffscreenDraw'],dict(width=640,height=480,mip=0,
                opaque=False,primitives=38,indexSize=2,strip=True,viewport=[0,0,640,480,0,1]))

    def test_scene_dispatch_and_vector_imports(self):
        report=recorded('scene-directions')
        loading=report['menuFrame']['loading']
        check_loading_samples(loading,runtime=True)
        check_pending_reads(loading)
        for stage,method,caller in [('scene-dispatch','TransformNormal','0x871a9b'),
                                    ('scene-directions','TransformCoord','0x871405')]:
            local=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            self.assertEqual(local['wasmSha256'],report['engine']['wasmSha256'])
            stop=local['stop']
            self.assertEqual(stop['reason'],'unimplemented')
            self.assertEqual(stop['symbol'],'d3dx9_27.dll!D3DXVec3'+method)
            self.assertEqual(stop['returnPC'],caller)
            self.assertEqual(stop['copies'],7)
            self.assertGreaterEqual(local['frames']['offscreenDraws'],1)

        after=json.loads((REPORT/'scene-coordinates-local-trace.json').read_bytes())
        self.assertEqual(after['wasmSha256'],report['engine']['wasmSha256'])
        self.assertEqual(after['stop']['symbol'],'@com!IDirect3DDevice9#86.reserved86')
        self.assertEqual(after['stop']['returnPC'],'0x6d606c')
        self.assertEqual(after['stop']['reason'],'unimplemented COM method')

    def test_vertex_pipeline_checkpoints(self):
        def trace(stage):
            return json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
        decl=trace('vertex-declaration')
        self.assertEqual(decl['wasmSha256'],trace('scene-coordinates')['wasmSha256'])
        self.assertEqual((decl['stop']['jumpSite'],decl['stop']['pc']),('0x6d4c6e','0x6d4c75'))
        self.assertNotIn('returnPC',decl['stop'])
        channels=trace('vertex-channels')
        self.assertEqual((channels['stop']['returnPC'],channels['stop']['pc']),('0x6d4533','0x6d3300'))
        converters=trace('vertex-converters')
        self.assertEqual(converters['stop']['symbol'],'@com!IDirect3DDevice9#107.reserved107')
        self.assertEqual(converters['stop']['returnPC'],'0x6c44bd')
        self.assertEqual(len({t['wasmSha256'] for t in [decl,channels,converters]}),3)
        report=recorded('vertex-converters')
        self.assertEqual(converters['wasmSha256'],report['engine']['wasmSha256'])
        check_loading_samples(report['menuFrame']['loading'],runtime=True)
        check_pending_reads(report['menuFrame']['loading'])
        bound=trace('shader-bindings')
        self.assertEqual(bound['wasmSha256'],converters['wasmSha256'])
        self.assertEqual((bound['stop']['jumpSite'],bound['stop']['pc']),('0x8b2bf2','0x8b2e7e'))
        self.assertNotIn('returnPC',bound['stop'])

    def test_first_programmable_draw(self):
        local=json.loads((REPORT/'shader-parameters-local-trace.json').read_bytes())
        report=recorded('shader-parameters')
        self.assertEqual(local['wasmSha256'],report['engine']['wasmSha256'])
        check_loading_samples(report['menuFrame']['loading'],runtime=True)
        check_pending_reads(report['menuFrame']['loading'])
        stop=local['stop']
        self.assertEqual(stop['reason'],'D3D9 indexed draw: programmable pipeline')
        self.assertEqual(stop['returnPC'],'0x6cbf2a')
        draw=stop['draw']
        self.assertEqual([(s['slot'],s['stride']) for s in draw['streams']],[(0,72),(-1,0)])
        self.assertEqual([row[1] for row in draw['elements']],[0,12,24,40,48,60])
        vs,ps=draw['shaders']['vs'],draw['shaders']['ps']
        self.assertEqual([i['usage'] for i in vs['inputs']],[0,6,7,3,5])
        self.assertEqual([s['index'] for s in ps['samplers']],[0,1,4])
        self.assertEqual([vs['uniformBytes'],ps['uniformBytes']],[352,112])

    def test_program_strip_replay(self):
        local=json.loads((REPORT/'program-strip-local-trace.json').read_bytes())
        report=recorded('program-strip')
        self.assertEqual(local['wasmSha256'],report['engine']['wasmSha256'])
        check_loading_samples(report['menuFrame']['loading'],runtime=True)
        check_pending_reads(report['menuFrame']['loading'])
        self.assertEqual(local['stop']['reason'],'programmable strip needs WebGPU')
        self.assertEqual(local['stop']['returnPC'],'0x6cbf2a')
        self.assertEqual(local['frames']['programStrip']['primitives'],109)

    def test_scene_strip_simulation(self):
        local=json.loads((REPORT/'scene-strip-local-trace.json').read_bytes())
        replay=json.loads((REPORT/'program-strip-local-trace.json').read_bytes())
        self.assertEqual(local['wasmSha256'],replay['wasmSha256'])
        self.assertEqual(local['frames']['programStrip'],replay['frames']['programStrip'])
        self.assertEqual(local['frames']['simulated'],dict(draws=1,primitives=109))
        self.assertEqual((local['stop']['jumpSite'],local['stop']['pc']),('0x8737ef','0x873814'))
        self.assertNotIn('returnPC',local['stop'])

    def test_scene_strip_streamed(self):
        report=recorded('scene-strip')
        frame=report['menuFrame']
        scene=frame['scene']
        self.assertEqual(report['engine']['wasmSha256'],recorded('program-strip')['engine']['wasmSha256'])
        self.assertEqual(check_new_game(report,True,True,scene=True),frame['frames'])
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        disk=report['assetDisk']
        self.assertEqual(disk['used']+disk['droppedBytes'],report['assetEncodedBytes']+report['assetIndexBytes'])
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertGreater(report['warmDiskBytes'],0)

    def test_scene_list_streamed(self):
        report=recorded('scene-list')
        frame=report['menuFrame']
        scene=frame['scene']
        loading=frame['loading']
        local=json.loads((REPORT/'scene-alpha-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        self.assertEqual(check_new_game(report,True,True,scene=True,lists=True),frame['frames'])
        calls=[scene,*scene['following']]
        simulated=local['frames']['simulated']
        self.assertEqual(sum(row['primitives'] for row in calls[:-1]),simulated['primitives'])
        self.assertEqual(sum(bool(row['alphaTest']) for row in calls),simulated['alphaDraws'])
        self.assertEqual(calls[-1]['primitives'],local['stop']['draw']['arguments'][-1])
        self.assertGreater(calls[-1]['changed'],0)
        self.assertGreater(sum(row['changed'] for row in calls if row['alphaTest']),0)
        for i,bad in [(0,dict(alphaTest=None)),(1,dict(alphaChanges=2)),(2,dict(prior=0)),
                      (3,dict(strip=True)),(3,dict(changed=0))]:
            rows=scene['following'].copy()
            rows[i]={**rows[i],**bad}
            broken=dict(frame,scene=dict(scene,following=rows))
            with self.subTest(i=i,bad=bad),self.assertRaises(ValueError):
                check_new_game(dict(report,menuFrame=broken),True,True,scene=True,lists=True)
        check_loading_samples(loading,runtime=True)
        check_pending_reads(loading,scene)
        self.assertEqual(report['assetStoredBytes']+report['assetDecodedBytes'],report['assetCacheBytes'])
        self.assertLessEqual(report['assetCacheBytes'],64*1024*1024)
        self.assertEqual(report['assetDisk']['used']+report['assetDisk']['droppedBytes'],
                         report['assetEncodedBytes']+report['assetIndexBytes'])
        self.assertLessEqual(report['assetDisk']['used'],160*1024*1024)
        self.assertGreater(report['warmDiskBytes'],0)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        for bad in [dict(changed=0),dict(prior=0),dict(alphaChanges=1),dict(returnPC=0),
                    dict(retries=0),dict(runUs=0),dict(waitUs=0),dict(textures=[])]:
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                check_new_game(dict(report,menuFrame=dict(frame,scene={**scene,**bad})),True,True,scene=True)

    def test_scene_pass_dispatch(self):
        local=json.loads((REPORT/'scene-list-local-trace.json').read_bytes())
        self.assertEqual(local['wasmSha256'],recorded('scene-list')['engine']['wasmSha256'])
        self.assertEqual((local['stop']['jumpSite'],local['stop']['pc']),('0x8a3a3e','0x8a3b0a'))
        self.assertNotIn('returnPC',local['stop'])
        stats=local['frames']['simulated']
        self.assertEqual([stats[k] for k in ('draws','lists','alphaDraws','primitives')],[43,2,5,22513])

    def test_scene_pass_streamed(self):
        report=recorded('scene-pass')
        frame=report['menuFrame']
        scene=frame['scene']
        local=json.loads((REPORT/'scene-pass-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        def validate(rows):
            return check_new_game(dict(report,menuFrame=dict(frame,scene=rows)),True,True,
                                  scene=True,lists=True,through_pass=True)
        self.assertEqual(validate(scene),frame['frames'])
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        tail=scene['tail']
        self.assertEqual(tail['draws']+5,local['frames']['simulated']['draws'])
        self.assertEqual(tail['primitives']+scene['primitives']+sum(r['primitives'] for r in scene['following']),
                         local['frames']['simulated']['primitives'])
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        for bad in [dict(changed=0),dict(draws=37),dict(alphaChanges=1),dict(prior=0),dict(lists=2)]:
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                validate(dict(scene,tail={**tail,**bad}))

    def test_second_pass_trace(self):
        second=json.loads((REPORT/'second-pass-local-trace.json').read_bytes())
        browser=recorded('scene-pass')
        self.assertEqual(second['wasmSha256'],browser['engine']['wasmSha256'])
        stats=second['frames']['simulated']
        self.assertEqual(stats['pairs'],{'70/193':43,'428/460':20})
        self.assertEqual(sum(stats['pairs'].values()),stats['draws'])
        self.assertEqual(stats['primitives'],30051)
        stop=second['stop']
        self.assertEqual((stop['reason'],stop['jumpSite'],stop['pc']),('unmapped','0x8a6b67','0x8a6ba6'))
        self.assertNotIn('returnPC',stop)

    def test_secondary_streamed(self):
        report=recorded('scene-63')
        frame=report['menuFrame']
        local=json.loads((REPORT/'secondary-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        def validate(extra):
            row=dict(frame,scene=dict(frame['scene'],extra=extra))
            return check_new_game(dict(report,menuFrame=row),True,True,scene=True,lists=True,
                                  through_pass=True,draw_count=63)
        extra=frame['scene']['extra']
        self.assertEqual(validate(extra),frame['frames'])
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],frame['scene'])
        self.assertEqual(extra['draws'],local['frames']['simulated']['pairs']['428/460'])
        self.assertEqual(extra['primitives'],local['frames']['simulated']['primitives']-22513)
        self.assertEqual(len(extra['programs']),1)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        for bad in [dict(draws=19),dict(primitives=0),dict(alphaChanges=1),
                    dict(programs=[dict(extra['programs'][0],ps='')])]:
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                validate(dict(extra,**bad))

    def test_skin_input_streamed(self):
        report=recorded('scene-66')
        local=json.loads((REPORT/'skin-input-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        scene=report['menuFrame']['scene']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=66)
        check_loading_samples(report['menuFrame']['loading'],runtime=True)
        check_pending_reads(report['menuFrame']['loading'],scene)
        programs=scene['extra']['programs']
        self.assertEqual([row['first'] for row in programs],[44,64,66])
        self.assertEqual([row['stride'] for row in programs],[72,72,88])
        self.assertEqual([row['primitives'] for row in programs],[7538,4596,1410])
        link=local['frames']['simulated']['cpuLinks'][0]
        self.assertEqual({k:programs[1][k] for k in link},link)
        self.assertEqual([programs[2][k] for k in ('vs','ps')],local['frames']['simulated']['nextHashes'])
        self.assertEqual(local['stop']['returnPC'],'0x6cc1f8')

    def test_blended_materials(self):
        report=recorded('scene-118')
        frame=report['menuFrame']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=118)
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],frame['scene'])
        programs=frame['scene']['extra']['programs']
        local=json.loads((REPORT/'depth-equal-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        stats=local['frames']['simulated']
        self.assertEqual(programs[-1]['firstBlend'],stats['firstBlend'])
        self.assertEqual(programs[-1]['depthTests'],{'3':1})
        self.assertEqual(programs[-1]['blended'],2)
        self.assertEqual(programs[-1]['primitives'],109+24)
        for link in stats['cpuLinks']:
            if link['first']>116: continue
            row=next(p for p in programs if p['first']==link['first'])
            self.assertEqual({k:row[k] for k in link},link)

    def test_scene_527_streamed(self):
        report=recorded('scene-527')
        frame=report['menuFrame']
        scene=frame['scene']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=527)
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        local=json.loads((REPORT/'scene-type-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        stats=local['frames']['simulated']
        extra=scene['extra']
        programs={p['first']:p for p in extra['programs']}
        self.assertEqual(len(programs),len(stats['cpuLinks'])+1)
        for link in stats['cpuLinks']:
            self.assertEqual({k:programs[link['first']][k] for k in link},link)
        self.assertEqual(programs[451]['unbound'],{'cube/1':2})
        self.assertEqual(extra['primitives']+22513,stats['primitives'])
        self.assertEqual(extra['lists']+2,stats['lists'])
        self.assertEqual(sum(p.get('blended',0) for p in programs.values()),stats['blended'])
        self.assertTrue(0<extra['alphaChanges']<=extra['changed'])
        counters=scene['programStats']
        self.assertEqual(counters['draws'],stats['draws'])
        self.assertLess(counters['writes'],2*stats['draws'])
        self.assertLess(counters['groups'],stats['draws'])
        self.assertGreater(counters['avoidedBytes'],0)
        self.assertEqual(counters['bytes']+counters['avoidedBytes'],546304)
        self.assertLessEqual(report['maxRange'],128*1024)
        self.assertEqual(report['io']['warmReadBytes'],0)

    def test_screen_passes(self):
        before=json.loads((REPORT/'screen-draw-local-trace.json').read_bytes())
        after=json.loads((REPORT/'screen-passes-local-trace.json').read_bytes())
        self.assertEqual(before['wasmSha256'],after['wasmSha256'])
        stop=before['stop']
        self.assertEqual(stop['reason'],'D3D9 indexed draw: attachments')
        self.assertEqual([stop['draw']['render'][k] for k in ('7','14','52')],[0,0,0])
        self.assertEqual(before['frames']['lastOffscreen']['rect'],[0,0,256,256])
        stats=after['frames']['simulated']
        self.assertEqual((stats['noDepth'],stats['draws'],stats['lists']),(3,530,12))
        self.assertEqual(stats['firstNoDepth']['draw'],528)
        self.assertEqual(stats['firstNoDepth']['viewport'],[0,0,256,256,0,1])
        self.assertEqual(stats['primitives']-before['frames']['simulated']['primitives'],6)
        first,second=stats['cpuLinks'][-2:]
        self.assertEqual(first['vs'],second['vs'])
        self.assertNotEqual(first['ps'],second['ps'])
        for stage in ('vs','ps'):
            self.assertEqual(first[stage],stop['draw']['shaders'][stage]['sha256'])
        self.assertEqual(after['stop']['returnPC'],'0x6c99fd')

    def test_screen_passes_streamed(self):
        report=recorded('scene-530')
        frame=report['menuFrame']
        local=json.loads((REPORT/'screen-passes-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=530)
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],frame['scene'])
        screen=frame['scene']['screen']
        self.assertEqual(screen['passes'][0]['changed'],256*256)
        self.assertEqual([p['retries'] for p in screen['passes']],[1,1,0])
        for link in local['frames']['simulated']['cpuLinks'][-2:]:
            for i in range(link['draws']):
                row=screen['passes'][link['first']-528+i]
                self.assertEqual((row['vs'],row['ps']),(link['vs'],link['ps']))
        self.assertEqual(report['io']['warmReadBytes'],0)

    def test_screen_repeat_local(self):
        first=json.loads((REPORT/'screen-compose-local-trace.json').read_bytes())
        repeated=json.loads((REPORT/'scene-repeat-local-trace.json').read_bytes())
        self.assertEqual(first['wasmSha256'],repeated['wasmSha256'])
        once=first['frames']['simulated']
        total=repeated['frames']['simulated']
        self.assertEqual((once['draws'],once['backBuffer'],once['noDepth']),(531,1,4))
        self.assertEqual(total['firstBackBuffer'],once['firstBackBuffer'])
        for key in ('draws','backBuffer','noDepth','lists','primitives','alphaDraws','blended'):
            self.assertEqual(total[key],29*once[key])
        self.assertEqual(repeated['stop']['reason'],'COM activation limit')
        self.assertEqual(len(repeated['graphUnavailable']),32)
        self.assertEqual(repeated['stop']['returnPC'],'0x6932e7')

    def test_screen_composite_streamed(self):
        report=recorded('scene-531')
        frame=report['menuFrame']
        local=json.loads((REPORT/'screen-compose-local-trace.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        scene=frame['scene']
        def verify(back):
            row=dict(frame,scene=dict(scene,back=back))
            check_new_game(dict(report,menuFrame=row),True,True,scene=True,lists=True,
                           through_pass=True,draw_count=531)
        back=scene['back']
        verify(back)
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        link=local['frames']['simulated']['cpuLinks'][-1]
        self.assertEqual((back['vs'],back['ps']),(link['vs'],link['ps']))
        self.assertEqual(back['changed'],640*480)
        self.assertEqual(scene['programStats']['draws'],531)
        for bad in (dict(inputs=back['inputs'][::-1]),dict(depth=True),dict(changed=0),dict(alphaChanges=1)):
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                verify(dict(back,**bad))

    def test_scene_present_streamed(self):
        report=recorded('scene-present')
        frame=report['menuFrame']
        scene=frame['scene']
        self.assertEqual(report['result']['stop'],'Scene.Present')
        self.assertEqual(report['engine']['wasmSha256'],recorded('scene-531')['engine']['wasmSha256'])
        def verify(swap):
            row=dict(frame,scene=dict(scene,present=swap))
            return check_new_game(dict(report,menuFrame=row),True,True,scene=True,lists=True,
                                  through_pass=True,draw_count=531,present_scene=True)
        swap=scene['present']
        self.assertEqual(verify(swap),frame['frames'])
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        self.assertEqual(swap['presents'],frame['loading']['start']+frame['loading']['swaps']+1)
        self.assertEqual(swap['checked'],640*480)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        for bad in (dict(returnPC=0),dict(checked=0),dict(presents=0),dict(visible=0),dict(colorBins=1)):
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                verify(dict(swap,**bad))

    def test_scene_sequence_streamed(self):
        report=recorded('scene-frames-12')
        frame=report['menuFrame']
        scene=frame['scene']
        seq=scene['sequence']
        def verify(rows):
            edited=dict(scene,sequence=dict(seq,rows=rows))
            return check_new_game(dict(report,menuFrame=dict(frame,scene=edited)),True,True,scene=True,
                                  lists=True,through_pass=True,draw_count=531,present_scene=True,scene_frames=12)
        rows=seq['rows']
        self.assertEqual(verify(rows),frame['frames'])
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        self.assertEqual(report['engine']['wasmSha256'],recorded('scene-present')['engine']['wasmSha256'])
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        for bad in (dict(atUs=rows[-2]['atUs']),dict(bytes=-1),dict(returnPC=0),dict(visible=0),
                    dict(changed=640*480+1),dict(programs=rows[-2]['programs'])):
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                verify(rows[:-1]+[dict(rows[-1],**bad)])

    def test_batched_scene_streamed(self):
        report=recorded('scene-batched-12')
        reference=recorded('scene-frames-12')
        frame=report['menuFrame']
        self.assertEqual(report['engine'],reference['engine'])
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=12)
        scene=frame['scene']
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        baseline=reference['menuFrame']['scene']
        self.assertEqual(scene['extra']['programs'],baseline['extra']['programs'])
        self.assertEqual(scene['back']['inputs'],baseline['back']['inputs'])
        rows=scene['sequence']['rows']
        for row,ref in zip(rows,baseline['sequence']['rows']):
            self.assertEqual(row['programs']['draws'],ref['programs']['draws'])
            self.assertEqual(row['checked'],ref['checked'])
        self.assertTrue(all(row['changed'] for row in rows[1:]))
        stats=rows[-1]['programs']
        self.assertLess(stats['submissions'],stats['draws']//5)
        self.assertLess(stats['uploads'],stats['writes']//5)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)

    def test_scene_24_frames(self):
        report=recorded('scene-batched-24')
        frame=report['menuFrame']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=24)
        scene=frame['scene']
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        rows=scene['sequence']['rows']
        self.assertTrue(all(r['changed'] for r in rows[1:]))
        self.assertEqual(rows[-1]['programs']['draws'],531*24)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)

    def test_race_name(self):
        report=recorded('race-name')
        trace=json.loads((REPORT/'race-name-local.json').read_bytes())
        self.assertEqual(trace['wasmSha256'],report['engine']['wasmSha256'])
        self.assertEqual((trace['reason'],trace['swaps']),('race input collected',24))
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=24)
        frame=report['menuFrame']
        scene=frame['scene']
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        check_race_name(scene)
        race=scene['race']
        local=trace['race']
        for event in local['callbacks']:
            for key in ('pc','caller'):
                event[key]=int(event[key],16)
        self.assertEqual(local,race)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        events,states=race['callbacks'],race['states']
        for change in [dict(playerMatchesKey=False),dict(callbacks=events[1:]),
                       dict(callbacks=[*events[:-1],dict(events[-1],arg=115)]),
                       dict(callbacks=[dict(events[0],nameTile=False),*events[1:]]),
                       dict(states=[*states[:-1],dict(states[-1],matchesKey=False)]),
                       dict(states=[dict(s,focused=0) if s['n']==17 else s for s in states])]:
            with self.assertRaises(ValueError):
                check_race_name(dict(race={**race,**change}))

    def test_race_done(self):
        report=recorded('race-done')
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=len(report['menuFrame']['scene']['sequence']['rows']))
        frame=report['menuFrame']
        scene=frame['scene']
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        check_race_done(scene)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertLessEqual(report['maxRange'],128*1024)
        race=scene['race']
        events,samples=race['callbacks'],race['done']
        for change in [dict(confirmed=False),dict(closing=False),dict(reply=1),dict(confirmedAt=71),
                       dict(message=dict(race['message'],bound=False)),
                       dict(callbacks=[*events[:-1],dict(events[-1],doneTile=False)]),
                       dict(done=[*samples[:-1],dict(samples[-1],closeFlag=0)]),
                       dict(done=[dict(s,registered=[1004,1036]) if s['n']==42 else s for s in samples]),
                       dict(done=[*samples[:-1],dict(samples[-1],menus=[1001,1004,1036])])]:
            with self.assertRaises(ValueError):
                check_race_done(dict(scene,race={**race,**change}))

    def test_browser_hud_follow(self):
        report=recorded('race-hud')
        frame=report['menuFrame']
        scene=frame['scene']
        rows=scene['sequence']['rows']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=len(rows))
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        check_race_done(scene,closed=True,hud_frames=4)
        self.assertEqual(report['gpu']['verifiedCubeFaces'],18)
        self.assertLessEqual(report['maxRange'],128*1024)
        self.assertEqual(report['io']['warmReadBytes'],0)
        local=json.loads((REPORT/'simplex-size-local.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        self.assertTrue(all(row['changed']>0 for row in rows[-4:]))
        samples={s['n']:s for s in local['race']['done']}
        for n in [65,80]:
            self.assertEqual(samples[n]['registered'],[1004])
            self.assertNotIn(1036,samples[n]['menus'])
        self.assertEqual(local['symbol'],'kernel32.dll!GetFileAttributesA')

    def test_hud_follow_guards(self):
        # Exercise failure cases independently of the actual browser capture.
        scene=recorded('race-closed')['menuFrame']['scene']
        race=scene['race']
        rows=scene['sequence']['rows']
        last=race['done'][-1]
        for i in range(1,5):
            race['done'].append(dict(last,n=race['closedAt']+i))
            rows.append(dict(rows[-1],changed=int(i==3)))
        check_race_done(scene,closed=True,hud_frames=4)
        with self.assertRaises(ValueError):
            check_race_done(scene,closed=True)
        for updates in [dict(registered=[1004,1036]),dict(menus=[1001,1004]),
                        dict(menus=[]),dict(closeFlag=0),dict(n=0)]:
            step=race['done'][-2]
            race['done'][-2]={**step,**updates}
            with self.assertRaises(ValueError):
                check_race_done(scene,closed=True,hud_frames=4)
            race['done'][-2]=step
        rows[-2]['changed']=0
        with self.assertRaises(ValueError):
            check_race_done(scene,closed=True,hud_frames=4)

    def test_streamed_race_closed(self):
        report=recorded('race-closed')
        frame=report['menuFrame']
        scene=frame['scene']
        rows=scene['sequence']['rows']
        check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                       present_scene=True,scene_frames=len(rows))
        check_pending_reads(frame['loading'],scene)
        check_loading_samples(frame['loading'],runtime=True)
        check_race_done(scene,closed=True)
        race=scene['race']
        self.assertEqual(report['gpu']['verifiedCubeFaces'],18)
        self.assertEqual((report['result']['created'],report['result']['uploads']),(32,134))
        self.assertLessEqual(report['maxRange'],128*1024)
        self.assertEqual(report['io']['warmReadBytes'],0)
        self.assertGreater(rows[-1]['changed'],0)
        local=json.loads((REPORT/'geometry-release-local.json').read_bytes())
        self.assertEqual(report['engine']['wasmSha256'],local['wasmSha256'])
        local_end=next(s for s in local['race']['done'] if s['n']==local['race']['closedAt'])
        self.assertEqual(local_end['registered'],race['done'][-1]['registered'])
        samples=race['done']
        for change in [dict(closedAt=0),dict(closedAt=race['confirmedAt']),
                       dict(done=[*samples[:-1],dict(samples[-1],registered=[1004,1036])]),
                       dict(done=[*samples[:-1],dict(samples[-1],menus=[1004,1036])]),
                       dict(done=[*samples[:-1],dict(samples[-1],closeFlag=0)])]:
            with self.assertRaises(ValueError):
                check_race_done(dict(scene,race={**race,**change}),closed=True)

    def test_save_preview_depth_dispatch(self):
        depth=json.loads((REPORT/'save-depth-local.json').read_bytes())
        bound=json.loads((REPORT/'save-surface-local.json').read_bytes())
        self.assertEqual(depth['wasmSha256'],bound['wasmSha256'])
        self.assertEqual(depth['symbol'],'@com!IDirect3DDevice9#29.CreateDepthStencilSurface')
        self.assertEqual(depth['stack'][0],'0x6d2bbf')
        self.assertEqual(depth['stack'][2:],[256,256,75,0,0,1])
        self.assertEqual((bound['pc'],bound['stack'][0]),('0x6d2ae0','0x6c94da'))
        self.assertEqual(bound['indirect'][0],dict(ptr=bound['regs'][1],base='0xa37758',offset=16))
        self.assertEqual(bound['saveStats'],dict(files=0,writers=1,used=0))
        gpu=json.loads((REPORT/'graphics-readback.json').read_bytes())
        self.assertEqual(gpu['depthSamples'],[4,4])

    def test_preview_readback(self):
        before=json.loads((REPORT/'save-additional-depth-local.json').read_bytes())
        after=json.loads((REPORT/'save-readback-local.json').read_bytes())
        self.assertEqual(before['wasmSha256'],after['wasmSha256'])
        self.assertEqual(before['stack'][0],'0x4117c3')
        self.assertEqual(before['stack'][2:6],[256,256,22,2])
        self.assertEqual(after['simulatedReadbacks'],[dict(width=256,height=256,format=22,mip=0)])
        self.assertEqual((after['pc'],after['stack'][:2]),('0x87b000',['0x4118e7',1]))
        self.assertEqual(after['saveStats'],dict(files=0,writers=1,used=0))
        gpu=json.loads((REPORT/'graphics-readback.json').read_bytes())
        self.assertEqual(gpu['readbacks'],[[256,256,0,262144],[73,3,1,876]])

    def test_preview_cleanup_dispatch(self):
        for name,pc,caller,table in [('owner','0x6d2490','0x772c10','0xa37610'),
                                     ('texture-buffer','0x6c63d0','0x6de4f9','0xa36210')]:
            trace=json.loads((REPORT/f'save-{name}-local.json').read_bytes())
            self.assertEqual((trace['pc'],trace['stack'][:2]),(pc,[caller,1]))
            self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base=table,offset=0))
            self.assertEqual(trace['simulatedReadbacks'],[dict(width=256,height=256,format=22,mip=0)])
            self.assertEqual(trace['saveStats'],dict(files=0,writers=1,used=0))

    def test_autosave_write_checkpoints(self):
        capacity=json.loads((REPORT/'save-rendered-local.json').read_bytes())
        self.assertEqual(capacity['pc'],'0x421e12')
        self.assertEqual(capacity['saveStats'],dict(files=0,writers=1,used='0x20000'))
        trace=json.loads((REPORT/'save-extra-data-local.json').read_bytes())
        self.assertEqual((trace['pc'],trace['stack'][0]),('0x4d0850','0x6f56c8'))
        self.assertEqual(trace['saveStats'],dict(files=0,writers=1,used='0x40000'))
        io=trace['saveIO']
        self.assertEqual((io['writes'],int(io['accepted'],0)),(2,262144))
        empty,first,second=io['events']
        self.assertEqual(empty['op'],'CloseHandle')
        self.assertEqual(empty['handle'],trace['saveOpens'][1]['result'])
        self.assertNotEqual(empty['handle'],first['handle'])
        self.assertTrue(first['tes4Signature'])
        for event,offset in [(first,0),(second,'0x20000')]:
            self.assertEqual(event['handle'],trace['saveOpens'][2]['result'])
            self.assertEqual((event['op'],event['result'],event['at']),('WriteFile',1,offset))
            self.assertEqual(event['bytes'],event['requested'])
            self.assertEqual(int(event['bytes'],0),131072)

    def test_autosave_close_after_backpatch(self):
        trace=json.loads((REPORT/'autosave-closed-local.json').read_bytes())
        self.assertEqual((trace['reason'],trace['swaps']),('race done collected',120))
        self.assertEqual(trace['saveStats'],dict(files=1,writers=0,used='0x9ca26'))
        io=trace['saveIO']
        empty,*chunks,seek,patch,close=io['events']
        self.assertEqual(empty['op'],'CloseHandle')
        self.assertEqual(len(chunks),6)
        self.assertTrue(chunks[0]['tes4Signature'])
        size=0
        for e in chunks:
            self.assertEqual(e['op'],'WriteFile')
            self.assertEqual(e['handle'],trace['saveOpens'][2]['result'])
            self.assertEqual(int(str(e['at']),0),size)
            self.assertEqual(e['result'],1)
            self.assertEqual(e['requested'],e['bytes'])
            size+=int(str(e['bytes']),0)
        self.assertEqual(size,int(trace['saveStats']['used'],0))
        self.assertEqual((seek['op'],seek['at'],seek['result']),('SetFilePointer',hex(size),'0x2407c'))
        self.assertEqual((patch['op'],patch['at'],patch['bytes'],patch['result']),('WriteFile',seek['result'],8,1))
        self.assertEqual((io['writes'],int(io['accepted'],0)),(7,size+8))
        self.assertEqual((close['op'],close['at'],close['result']),('CloseHandle','0x24084',1))
        for e in (seek,patch,close):
            self.assertEqual(e['handle'],chunks[0]['handle'])

    def test_continue_reopens_first_generation_and_reads_through_constraint_setup(self):
        first=json.loads((REPORT/'save-generation-local.json').read_bytes())
        second=json.loads((REPORT/'save-continue-local.json').read_bytes())
        self.assertEqual(first['wasmSha256'],second['wasmSha256'])
        self.assertEqual(first['saveProbe'],dict(before=[],after=[1],recovered=0))
        self.assertEqual(second['saveProbe'],dict(before=[1],after=[1],recovered=0))
        self.assertEqual(first['saveStats'],second['saveStats'])
        self.assertEqual(second['newGame'],dict(buttons=[4],replies=[1],clicks=1,
                         entry='0x45ea00',caller='0x5a800d',resume=True))
        opened,=second['saveOpens']
        self.assertEqual((opened['access'],opened['creation']),('0x80000000',3))
        self.assertEqual(second['saveIO']['writes'],0)
        end=0
        for start,n in sorted((int(str(e['at']),0),int(str(e['bytes']),0))
                                for e in second['saveIO']['events'] if e['op']=='ReadFile' and
                                e['handle']==opened['result'] and e['result']==1):
            self.assertLessEqual(start,end)
            end=max(end,start+n)
        self.assertEqual(end,int(first['saveStats']['used'],0))
        self.assertEqual((second['pc'],second['stack'][0]),('0x81d3c0','0x810c5a'))
        slot,=second['indirect']
        self.assertEqual((slot['base'],slot['offset']),('0xa53f7c',32))

    def test_continue_closes_before_resumed_hud_and_uses_source_alpha_add(self):
        trace=json.loads((REPORT/'save-resumed-local.json').read_bytes())
        previous=json.loads((REPORT/'save-release-local.json').read_bytes())
        self.assertEqual(previous['reason'],'D3D9 indexed draw: blend mode')
        self.assertEqual(previous['wasmSha256'],trace['wasmSha256'])
        self.assertEqual(trace['saveStats'],previous['saveStats'])
        self.assertEqual(trace['saveProbe'],dict(before=[1],after=[1],recovered=0))
        self.assertTrue(trace['newGame']['resume'])
        self.assertEqual(trace['saveIO']['writes'],0)
        close=trace['saveIO']['events'][-1]
        self.assertEqual((close['op'],close['result'],close['handle']),
                         ('CloseHandle',1,trace['saveOpens'][0]['result']))
        self.assertEqual((trace['reason'],trace['swaps']),('scene swap limit',120))
        self.assertEqual(trace['steps'][-1]['index'],120)
        self.assertIn(1004,trace['steps'][-1]['menus'])
        self.assertGreater(trace['steps'][-1]['draws'],0)
        self.assertGreater(trace['fixedBlendCounts']['5/2'],0)
        gpu=json.loads((REPORT/'graphics-readback.json').read_bytes())
        self.assertIn(gpu['blendPixels'][-1],(0xff7f00ff,0xff8000ff))

    def test_autosave_path_and_header(self):
        def trace(name):
            return json.loads((REPORT/f'{name}-local.json').read_bytes())
        probe=trace('autosave-probe')
        opened=trace('save-file-mode')
        self.assertEqual(probe['path'],r'C:\Documents and Settings\Player\My Documents\My Games\Oblivion\Saves\autosave.ess')
        self.assertEqual(probe['symbol'],'kernel32.dll!GetFileAttributesA')
        self.assertEqual(probe['path'],opened['path'])
        self.assertEqual(opened['symbol'],'kernel32.dll!CreateFileA')
        self.assertEqual([opened['open'][k] for k in ('access','share','creation','flags','template')],
                         ['0xc0000000',3,3,128,0])
        selector=trace('save-attributes')
        self.assertEqual((selector['pc'],selector['regs'][5]),('0x45c1b1',0))
        callback=trace('save-open')
        self.assertEqual(callback['wasmSha256'],opened['wasmSha256'])
        self.assertEqual(callback['pc'],'0x42eb70')
        self.assertEqual(callback['stack'][:4],['0x45fc13',callback['regs'][7],'0x9f4bdc',12])
        self.assertEqual(callback['saveStats']['files'],0)
        failed=trace('save-header')
        retry=trace('save-reopen')
        self.assertEqual(failed['wasmSha256'],retry['wasmSha256'])
        self.assertEqual(failed['saveOpens'][-1]['result'],'0xffffffff')
        self.assertEqual(failed['symbol'],'kernel32.dll!GetSystemTime')
        self.assertEqual(retry['symbol'],'kernel32.dll!GetLocalTime')
        self.assertEqual(retry['stack'][0],'0x45fdc8')
        opens=retry['saveOpens']
        self.assertEqual([(o['extension'],o['access'],o['creation']) for o in opens],[
            ('ess','0xc0000000',3),('ess','0x40000000',2),('ess','0xc0000000',3)])
        self.assertEqual(opens[0]['result'],'0xffffffff')
        self.assertTrue(all(0x62000000<=int(o['result'],16)<0x63000000 for o in opens[1:]))
        self.assertNotEqual(opens[1]['result'],opens[2]['result'])
        self.assertEqual(retry['saveStats'],dict(files=0,writers=1,used=0))
        after=trace('save-calendar')
        self.assertEqual(after['wasmSha256'],retry['wasmSha256'])
        self.assertEqual((after['pc'],after['stack'][0]),('0x772c60','0x702d33'))
        self.assertEqual(after['indirect'][0],dict(ptr=after['regs'][1],base='0xa3b050',offset=84))
        self.assertEqual(after['saveStats'],retry['saveStats'])

    def test_post_creation_collision_route(self):
        for name,pc,table,slot,ret in [
                ('triangle-support','0x79f590','0xa45f80',5,'0x8064d7'),
                ('box-ray','0x71e4f3',None,None,None),
                ('contact-directions','0x46f998',None,None,None)]:
            trace=json.loads((REPORT/f'{name}-local.json').read_bytes())
            self.assertEqual((trace['reason'],trace['pc']),('unmapped',pc))
            self.assertEqual(trace['race']['done'][-1]['registered'],[1004])
            self.assertGreaterEqual(trace['swaps'],trace['race']['closedAt'])
            if table:
                self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base=table,offset=slot*4))
                self.assertEqual(trace['stack'][0],ret)
            elif name=='box-ray':
                self.assertEqual(trace['regs'][:2],[8,2])
            else:
                self.assertEqual(trace['regs'][:2],[2,2])
                last=trace['steps'][-1]
                self.assertEqual(last['index'],60)
                self.assertIn(1004,last['menus'])
                self.assertFalse({1001,1036}.intersection(last['menus']))

    def test_continuous_scene_timing(self):
        report=recorded('scene-timing-119')
        frame=report['menuFrame']
        count=check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                             present_scene=True,scene_frames=119,scene_timing=True)
        self.assertEqual(frame['checkedTotal'],(count-117)*640*480)
        check_pending_reads(frame['loading'],frame['scene'])
        check_loading_samples(frame['loading'],runtime=True)

    def test_endpoint_timing(self):
        report=recorded('scene-timing-120')
        frame=report['menuFrame']
        scene=frame['scene']
        rows=scene['sequence']['rows']
        def check(timing=True):
            return check_new_game(report,True,True,scene=True,lists=True,through_pass=True,draw_count=531,
                                  present_scene=True,scene_frames=120,scene_timing=timing)
        count=check()
        self.assertEqual(frame['checkedTotal'],(count-118)*640*480)
        check_loading_samples(frame['loading'],runtime=True)
        check_pending_reads(frame['loading'],scene)
        with self.assertRaises(ValueError):
            check(False)
        for i,key,value in [(50,'checked',640*480),(77,'returnPC',0),(45,'draws',0),
                            (-1,'changed',0),(-1,'checked',0)]:
            old=rows[i]
            rows[i]={**old,key:value}
            with self.subTest(i=i,key=key),self.assertRaises(ValueError):
                check()
            rows[i]=old

    def test_post_creation_poses_and_bounds(self):
        rows=[
            ('simplex-pairs',54,'0x6ff110','0xa3ad38',36,'0x71587d'),
            ('sequence-poses',54,'0x729610','0xa3c828',29,'0x71584a'),
            ('pose-counts',55,'0x670f5c',None,None,None),
            ('probe-origins',55,'0x7a6400','0xa4850c',3,'0x753567'),
            ('controller-bounds',55,'0x806b00','0xa45504',9,'0x82ff37'),
        ]
        for name,swaps,pc,base,slot,ret in rows:
            with self.subTest(name=name):
                trace=json.loads((REPORT/f'{name}-local.json').read_bytes())
                self.assertEqual((trace['reason'],trace['swaps'],trace['pc']),('unmapped',swaps,pc))
                race=trace['race']
                self.assertEqual((race['reply'],race['closedAt']),(2,54))
                self.assertEqual(race['done'][-1]['registered'],[1004])
                self.assertFalse({1001,1036}.intersection(race['done'][-1]['menus']))
                if base:
                    self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base=base,offset=slot*4))
                    self.assertEqual(trace['stack'][0],ret)
                else:
                    self.assertEqual(trace['regs'][7],0)
                    self.assertEqual(trace['wasmSha256'],recorded('scene-batched-60')['engine']['wasmSha256'])

    def test_race_closed_capture(self):
        trace=json.loads((REPORT/'race-closed-local.json').read_bytes())
        race=trace['race']
        rows={r['n']:r for r in race['done']}
        self.assertEqual((trace['reason'],trace['swaps'],trace['pc']),('unmapped',54,'0x5e6666'))
        self.assertEqual((race['reply'],race['confirmedAt']),(2,53))
        self.assertTrue(race['closing'] and race['confirmed'])
        self.assertEqual(rows[53]['registered'],[1004,1036])
        self.assertEqual(rows[54]['registered'],[1004])
        self.assertFalse({1001,1036}.intersection(rows[54]['menus']))
        self.assertIn(1004,rows[54]['menus'])
        self.assertEqual(rows[54]['closeFlag'],1)
        self.assertEqual((trace['regs'][0],trace['regs'][2]),(14,6))

    def test_after_counters_capture(self):
        trace=json.loads((REPORT/'after-counters-local.json').read_bytes())
        self.assertEqual((trace['reason'],trace['pc'],trace['stack'][0]),
                         ('unmapped','0x8071c0','0x8064d7'))
        self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base='0xa45504',offset=20))
        last=trace['race']['done'][-1]
        self.assertEqual((last['n'],last['registered'],last['closeFlag']),(54,[1004],1))
        self.assertFalse({1001,1036}.intersection(last['menus']))

    def test_filtered_and_stepped_cube_draw(self):
        fast,stepped=[json.loads((REPORT/f'cube-material-{mode}local.json').read_bytes())
                      for mode in ('','stepped-')]
        self.assertEqual(fast['wasmSha256'],stepped['wasmSha256'])
        self.assertTrue(120<fast['run']['count']<240)
        for trace in (fast,stepped):
            game=trace['newGame']
            self.assertEqual((game['buttons'],game['replies']),([5,4],[2,1]))
            self.assertEqual(trace['race']['reply'],2)
            self.assertTrue(trace['race']['closing'] and trace['race']['confirmed'])
            self.assertEqual(trace['unbound'],{'2d/1':2})
            self.assertEqual((trace['pc'],trace['regs'][0]),('0x8a09b6',2))
            self.assertEqual(trace['renderCube'],dict(edge=256,levels=1,usage=1,format=21,
                                                      pool=0,site='0x6ddf43',result=0))
            self.assertFalse({1001,1036}.intersection(m['menuId'] for m in trace['menus']))

    def test_constraint_release_capture(self):
        trace=json.loads((REPORT/'race-constraint-local.json').read_bytes())
        self.assertEqual((trace['reason'],trace['swaps'],trace['pc'],trace['stack'][:2]),
                         ('unmapped',54,'0x7b5310',['0x72ad06',1]))
        self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base='0xa4ac08',offset=0))
        self.assertEqual(trace['depth'],dict(site='0x6c99fd',count=1,flags=2,color='0x121b1b',
                                              z=1,stencil=0,offscreen=True,rect=[0,0,640,480]))
        self.assertEqual(trace['race']['reply'],2)
        self.assertTrue(trace['race']['confirmed'] and trace['race']['closing'])
        self.assertFalse({1036,1001}.intersection(m['menuId'] for m in trace['menus']))

    def test_transform_range_capture(self):
        trace=json.loads((REPORT/'scene-transform-range.json').read_bytes())
        self.assertEqual(trace['wasmSha256'],recorded('scene-batched-24')['engine']['wasmSha256'])
        self.assertEqual((trace['swaps'],trace['frames']),(50,50*531))
        self.assertEqual((trace['reason'],trace['pc'],trace['stack'][0]),('unmapped','0x776190','0x728402'))
        self.assertEqual(trace['indirect'][0],dict(ptr=trace['regs'][1],base='0xa423f8',offset=128))
        for row in trace['steps']:
            self.assertIn(dict(table='0xa29ab4',menuId=1036),row['candidates'])
            self.assertIn(dict(table='0xa2a174',menuId=1003),row['candidates'])
            self.assertEqual(row['programs'],row['index']*531)

    def test_scene_120_local(self):
        trace=json.loads((REPORT/'scene-120-local.json').read_bytes())
        self.assertEqual((trace['reason'],trace['symbol'],trace['stack'][0]),
                         ('scene swap limit','@com!IDirect3DDevice9#17.Present','0x6d22f1'))
        self.assertEqual((trace['swaps'],trace['frames']),(120,120*531))
        self.assertEqual([step['index'] for step in trace['steps']],[1,*range(10,121,10)])
        for step in trace['steps']:
            self.assertEqual(step['programs'],step['index']*531)
            self.assertIn(1004,step['menus'])
            self.assertIn(dict(table='0xa29ab4',menuId=1036),step['candidates'])

    def test_texture_reservations(self):
        before=json.loads((REPORT/'texture-pressure-local-trace.json').read_bytes())
        failed,readback=before['stop']['reads'][-2:]
        self.assertEqual((failed['pool'],failed['width'],failed['height'],failed['result']),
                         (1,32,32,'0x8876017c'))
        self.assertEqual((readback['pool'],readback['source'],readback['result']),(2,0,0))
        for stage in ('texture-reserve','texture-repeat'):
            report=json.loads((REPORT/f'{stage}-local-trace.json').read_bytes())
            self.assertEqual(report['wasmSha256'],before['wasmSha256'])
            self.assertEqual(report['wasmSha256'],recorded('texture-reserve')['engine']['wasmSha256'])
            stop=report['stop']
            self.assertEqual((stop['pc'],stop['returnPC']),('0x7c5070','0x7c8e19'))
            self.assertEqual(stop['copies'],3)
            self.assertEqual(len(stop['reads']),3)
            self.assertTrue(all(r['source'] and r['destination'] and not r['result'] for r in stop['reads']))
            last=stop['reads'][-1]
            self.assertEqual((last['width'],last['height'],last['getter']),(32,32,'0x69d5c0'))
            self.assertGreater(stop['textures']['cpuBytes'],112*1024*1024)
            self.assertLess(stop['heap']['peak'],112*1024*1024)
            vm=stop['virtual']
            self.assertEqual(vm['reserved']+vm['free'],vm['capacity'])
            self.assertLessEqual(vm['committed'],vm['reserved'])

    def test_reader_cleanup_capture(self):
        local=json.loads((REPORT/'readers-local-trace.json').read_bytes())
        stop=local['stop']
        self.assertEqual((stop['thread'],stop['pc'],stop['returnPC']),(3,'0x809680','0x7b5ea4'))
        self.assertEqual(stop['copies'],3)
        candidate=stop['candidates'][0]
        self.assertEqual((candidate['base'],candidate['offset']),('0xa4f1b0',12))
        self.assertEqual(local['frames']['strips'],98)
        self.assertEqual(local['presentCalls']-local['startPresent'],97)
        self.assertEqual(len(local['pageReuse']['firstUse']['intervals']),97)

    def test_two_surface_paths(self):
        successful=json.loads((REPORT/'bc3-local-trace.json').read_bytes())
        missing=json.loads((REPORT/'surface-null-local-trace.json').read_bytes())
        self.assertEqual(successful['wasmSha256'],recorded('bc3')['engine']['wasmSha256'])
        self.assertEqual(missing['wasmSha256'],successful['wasmSha256'])
        self.assertEqual(successful['stop']['copies'],1)
        self.assertEqual(successful['stop']['pc'],'0x7b71b0')
        self.assertEqual(missing['stop']['returnPC'],'0x478e30')
        surface=missing['stop']['surface']
        self.assertEqual(surface['caller'],'0x541c1f')
        self.assertEqual(surface['source'],0)
        self.assertEqual(surface['copies'],0)
        self.assertEqual((surface['width'],surface['height']),(32,32))

    def test_surface_import_capture(self):
        local=json.loads((REPORT/'queries-local-trace.json').read_bytes())
        self.assertEqual(recorded('queries')['engine']['wasmSha256'],local['wasmSha256'])
        self.assertEqual(local['stop']['symbol'],'d3dx9_27.dll!D3DXLoadSurfaceFromSurface')
        self.assertEqual(local['stop']['returnPC'],'0x478e5b')
        self.assertEqual(local['stop']['reason'],'unimplemented')
        self.assertEqual(local['frames']['strips'],local['presentCalls']-local['startPresent'])

    def test_index_restart_cache(self):
        sessions=recorded('index-cache')
        cold,warm=sessions['first'],sessions['reopened']
        self.assertEqual(cold['engine'],warm['engine'])
        self.assertEqual(cold['engine'],recorded('malleable')['engine'])
        self.assertEqual(warm['engineNetworkBytes'],0)
        self.assertEqual(cold['assetDisk']['used'],cold['assetEncodedBytes']+cold['assetIndexBytes'])
        self.assertEqual(warm['assetDisk']['used']-cold['assetDisk']['used'],warm['assetEncodedBytes'])
        self.assertEqual(warm['assetDisk']['restoredIndexes'],49)
        self.assertEqual(warm['assetDisk']['restoredIndexBytes'],warm['assetIndexBytes'])
        self.assertEqual(warm['manifestBytes'],cold['manifestBytes']-cold['assetIndexBytes'])
        self.assertEqual(warm['assetDisk']['restoredPages'],1108)
        self.assertEqual(warm['assetEncodedBytes'],65536)
        self.assertEqual(warm['assetRanges'],1)
        for session in (cold,warm):
            self.assertEqual(session['io']['arrived']['bytes'],
                             session['manifestBytes']+session['assetEncodedBytes']+session['engineNetworkBytes'])
            self.assertEqual(session['assetDisk']['queued'],0)
            self.assertEqual(session['assetDisk']['dropped'],0)

    def test_page_restart_cache(self):
        capture=recorded('page-cache')
        cold,warm=capture['first'],capture['reopened']
        local=json.loads((REPORT/'wrappers-local-trace.json').read_bytes())
        self.assertEqual(cold['engine']['wasmSha256'],local['wasmSha256'])
        self.assertEqual(local['stop']['pc'],'0x802220')
        self.assertEqual(local['stop']['candidates'][0]['base'],'0xa4495c')
        self.assertEqual(cold['engine'],warm['engine'])
        self.assertEqual(cold['engineNetworkBytes'],cold['engine']['encodedBytes'])
        self.assertEqual(warm['engineNetworkBytes'],0)
        self.assertEqual([cold['menuFrame']['revisions'],warm['menuFrame']['revisions']],[[0,2],[2,3]])
        self.assertEqual(cold['assetDisk']['used'],cold['assetEncodedBytes'])
        self.assertEqual(cold['assetDisk']['restoredPages'],0)
        self.assertEqual(warm['assetDisk']['used']-cold['assetDisk']['used'],warm['assetEncodedBytes'])
        self.assertEqual(warm['assetEncodedBytes'],2*65536)
        self.assertEqual(warm['assetRanges'],1)
        self.assertEqual(warm['assetDisk']['restoredPages'],1108)
        self.assertEqual(warm['assetDisk']['restoredBytes'],37940100)
        for result in (cold,warm):
            self.assertEqual(result['assetDisk']['queued'],0)
            self.assertEqual(result['assetDisk']['dropped'],0)
            self.assertEqual(result['io']['arrived']['bytes'],
                             result['manifestBytes']+result['assetEncodedBytes']+result['engineNetworkBytes'])

    def test_incomplete_swap_or_unaccounted_bytes(self):
        for change in ('strip', 'blank', 'start', 'missing', 'overflow', 'empty'):
            report = recorded('loading-assets')
            loading = report['menuFrame']['loading']
            if change == 'strip':
                loading['frames'][11]['strips'] -= 1
            elif change == 'blank':
                loading['frames'][-1]['visible'] = 0
            elif change == 'start':
                loading['start'] += 1
            elif change == 'missing':
                loading['frames'].pop()
            elif change == 'overflow':
                loading['io']['arrived']['bytes'] = report['io']['arrived']['bytes'] + 1
            else:
                loading['io']['arrived']['bytes'] = 0
            with self.subTest(change=change), self.assertRaises(ValueError):
                check_new_game(report, True, True)
