from copy import deepcopy
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tests.test_lock_soak import prepare,routes
from tools.analyze.pe import ROOT
from tools.perf import ini_soak,opt_soak as opt


def fixture():
    samples=[dict(frame=0,programTotals=dict(draws=0))]
    for i,ms in enumerate((20,40),1):
        rows=[[ms*1000,20,0,100] for _ in range(40)]
        rows[0]=[110000,10,10000,100]
        timing=dict(intervals=40,ms=110+39*ms,fps=40000/(110+39*ms),p95Ms=ms,p99Ms=110,
                    longestMs=110,low1Fps=1000/110,
                    overMs={'16.67':40,'25':1 if i==1 else 40,'33.3':1 if i==1 else 40,'50':1,'100':1})
        samples.append(dict(frame=40*i,frameRows=rows,timing=timing,waitMs=10,yieldMs=4,
                            programTotals=dict(draws=790*i),
                            demand=dict(rows=[[40*i-39,110000,10000,100,0,0,0,0]])))
    summary=dict(intervals=80,ms=2560,meanMs=32,fps=31.25,longestMs=110,waitMs=20,yieldMs=8,
                 overMs={'16.67':80,'25':41,'33.3':41,'50':2,'100':2})
    return dict(summary=summary,reload=dict(soak=samples,resolution='1920x1080'),ini=dict(preset='control'),
                asyncMusicStart=True,scanModes='on',stateModes='on',inlineModes='on',mergeModes='on',lockModes='on')


class OptSoak(unittest.TestCase):
    def test_presets_need_matching_reads_and_evidence_for_every_override(self):
        data=fixture()
        expected=opt.verify(data)
        for preset in ini_soak.PRESETS:
            settings=ini_soak.settings(preset)
            for row in settings.values():
                value=row['override']
                if value is not None:
                    value=0 if value=='0' else value
                    row.update(reads=1,applied=1,effective=value,events=[dict(effective=value)])
            data.update(preset=preset,ini=ini_soak.report(preset,settings))
            self.assertEqual(opt.verify(data,preset),expected)
            self.assertEqual(opt.verify(data),expected)
        with self.assertRaisesRegex(ValueError,'configuration'):
            opt.verify(data,'control')
        with self.assertRaisesRegex(ValueError,'graphics preset'):
            opt.verify(dict(data,ini=dict(data['ini'],preset='control')))
        del data['preset']
        with self.assertRaisesRegex(ValueError,'graphics preset'):
            opt.verify(data)
        data['preset']='combined'
        for corrupt in (dict(applied=0),dict(reads=0,applied=0,events=[]),
                        dict(effective=1),dict(override='1'),dict(events=[dict(effective=1)]),dict(events=[{}])):
            changed=deepcopy(data)
            changed['ini']['settings']['grass'].update(corrupt)
            with self.subTest(corrupt=corrupt),self.assertRaises(ValueError):
                opt.verify(changed)
        data['ini']['incomplete']=['objects']
        with self.assertRaisesRegex(ValueError,'incomplete'):
            opt.verify(data)

    def test_preset_cli_keeps_music_and_records_the_requested_setting(self):
        data=fixture()
        settings=ini_soak.settings('grass')
        settings['grass'].update(reads=1,applied=1,effective=0,events=[dict(effective=0)])
        data.update(preset='grass',ini=ini_soak.report('grass',settings))

        def launch(*args,**kw):
            self.assertEqual(kw,dict(timing=True,async_music=True,seconds=60,preset='grass'))
            opt.quick_soak.exterior.check_browser(max_result_bytes=opt.LIMIT)
            return deepcopy(data)

        with TemporaryDirectory() as tmp,patch.object(opt.lock_soak,'run',side_effect=launch), \
                patch.object(opt.quick_soak.exterior,'check_browser',return_value=('ok',{})):
            output=Path(tmp)/'grass.json'
            argv=['opt','--chrome','chrome','--build','build','--from-wasm','gate','--sha256','sha',
                  '--preset','grass','--output',str(output)]
            with patch('sys.argv',argv),patch.dict(opt.os.environ,REOBLIVION_IMAGE='image'),patch('builtins.print'):
                opt.main()
            saved=json.loads(output.read_bytes())
            self.assertEqual(saved['preset'],'grass')
            self.assertEqual(saved['ini'],data['ini'])
            self.assertTrue(saved['asyncMusicStart'])

    def test_pooled_intervals_keep_slow_frames_and_drop_two_warmups(self):
        result=opt.verify(fixture())
        self.assertEqual(result['all']['intervals'],80)
        self.assertEqual(result['all']['meanMs'],32)
        self.assertEqual(result['all']['draws'],1580)
        self.assertEqual(result['all']['low1Fps'],1000/110)
        self.assertEqual(result['all']['overMs']['100'],2)
        self.assertEqual(result['steady']['intervals'],16)
        self.assertEqual(result['steady']['meanMs'],30)
        self.assertEqual(result['steady']['low1Fps'],25)
        self.assertEqual(result['steady']['waitMs'],0)
        self.assertEqual([s['steady']['p99Ms'] for s in result['windows']],[20,40])
        rows=[[v,1,0,0] for v in (16670,25000,33300,50000,100000)]
        self.assertEqual(opt.metrics(rows)['overMs'],{'16.67':4,'25':3,'33.3':2,'50':1,'100':0})
        rows=[[1000,1,0,0]]*99+[[2000,1,0,0],[6000,1,0,0]]
        self.assertEqual(opt.metrics(rows)['low1Fps'],250)

    def test_reject_missing_or_inconsistent_frames_and_totals(self):
        for field,value in [('p95Ms',19),('p99Ms',102),('low1Fps',8),('intervals',39),('ms',895)]:
            data=fixture()
            data['reload']['soak'][1]['timing'][field]=value
            with self.assertRaises(ValueError):
                opt.verify(data)
        for i,v in enumerate([50000,21,2,300]):
            data=fixture()
            data['reload']['soak'][2]['frameRows'][38][i]=v
            with self.assertRaises(ValueError):
                opt.verify(data)
        for mutate in (lambda r:r['frameRows'].pop(),lambda r:r['demand']['rows'].clear(),
                       lambda r:r['timing']['overMs'].update({'50':0})):
            data=fixture()
            mutate(data['reload']['soak'][1])
            with self.assertRaises(ValueError):
                opt.verify(data)

    def test_runtime_hooks_compose_and_reset_after_checkpoint(self):
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            prepare(host)
            files=routes()
            files[ini_soak.PROFILE]=('text/javascript',(ROOT/ini_soak.PROFILE[1:]).read_bytes)
            opt.lock_soak.install(files,host,timing=True)
            opt.instrument(files)
            ini_soak.install(files,'control',async_music=True)
            code=files[opt.SOAK][1]().decode()
            self.assertIn('programTotals:target.programStats()',code)
            self.assertIn('frameRows,locks:locks.splice(0)',code)
            self.assertIn(b'mergePasses:true',files[opt.lock_soak.WORKER][1]())
            self.assertIn(b'asyncMusicStart=true',files[ini_soak.SAVE][1]())
            subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
            with self.assertRaisesRegex(ValueError,'probe site'):
                opt.instrument(files)
        # Exercise the actual injected code with JS floating point boundaries.
        part=code[code.index('    const waitUs='):code.index('    programs=0;')]
        reset=code[code.index('          frameRows=[];'):code.index('          audio.length=initialAudio;')]
        script='''let frameRows=[],priorWait=0,priorPark=0;
        function frame(at,programs,waitMs,parked,previous=0) {
        '''+part+'''
        }
        frame(16.67,3,1.1,0.7);
        frame(33.30001,4,1.8,1.6);
        const first=frameRows;
        '''+reset+'''
        frame(25,5,0,0.1);
        console.log(JSON.stringify([first,frameRows]));'''
        out=subprocess.check_output(['node','--input-type=module'],input=script,text=True)
        self.assertEqual(json.loads(out),[[[16670,3,1100,700],[33301,4,700,900]],[[25000,5,0,100]]])

    def test_four_windows_require_explicit_duration_and_all_frames(self):
        data=fixture()
        samples=data['reload']['soak']
        for window in deepcopy(samples[1:]):
            window['frame']+=80
            window['programTotals']['draws']+=1580
            window['demand']['rows'][0][0]+=80
            samples.append(window)
        data['summary']=opt.metrics([row for w in samples[1:] for row in w['frameRows']])
        with self.assertRaisesRegex(ValueError,'configuration'):
            opt.verify(data)
        data['soakSeconds']=120
        result=opt.verify(data)
        self.assertEqual(result['steady']['intervals'],32)
        self.assertEqual(result['all']['intervals'],160)
        self.assertEqual(result['all']['meanMs'],32)
        self.assertEqual(len(result['windows']),4)
        def launch(*args,**kwargs):
            self.assertEqual(kwargs['seconds'],120)
            opt.quick_soak.exterior.check_browser(max_result_bytes=opt.LIMIT)
            return deepcopy(data)
        with patch.object(opt.lock_soak,'run',side_effect=launch), \
                patch.object(opt.quick_soak.exterior,'check_browser',return_value=('ok',{})):
            self.assertEqual(opt.run(None,None,None,None,None,seconds=120)['summary']['frames'],result)
            with self.assertRaisesRegex(ValueError,'60 or 120'):
                opt.run(None,None,None,None,None,seconds=90)
        samples[-1]['frameRows'].pop()
        with self.assertRaisesRegex(ValueError,'invalid frame rows'):
            opt.verify(data)
        samples.pop()
        with self.assertRaisesRegex(ValueError,'configuration'):
            opt.verify(data)

    def test_single_browser_payload_and_cli(self):
        data=fixture()
        def launch(*args,**kw):
            self.assertEqual(kw,dict(timing=True,async_music=True,seconds=60))
            opt.quick_soak.exterior.check_browser(max_result_bytes=opt.LIMIT)
            return deepcopy(data)
        with TemporaryDirectory() as tmp,patch.object(opt.lock_soak,'run',side_effect=launch) as run, \
                patch.object(opt.quick_soak.exterior,'check_browser',return_value=('é',{})) as browser:
            output=Path(tmp)/'timing.json'
            args=['opt','--chrome','chrome','--from-wasm','prior','--build','build',
                  '--sha256','new','--output',str(output)]
            with patch('sys.argv',args),patch.dict(opt.os.environ,REOBLIVION_IMAGE='image'),patch('builtins.print'):
                opt.main()
                with self.assertRaisesRegex(ValueError,'fresh output'):
                    opt.main()
            run.assert_called_once_with(Path('image'),Path('chrome'),'prior',Path('build'),'new',
                                        timing=True,async_music=True,seconds=60)
            saved=json.loads(output.read_bytes())
            self.assertEqual(saved['browserResultBytes'],2)
            self.assertEqual(saved['summary']['frames']['fields'],list(opt.FIELDS))
            self.assertEqual(saved['reload'],data['reload'])
            browser.return_value=('x'*(opt.LIMIT+1),{})
            with self.assertRaisesRegex(ValueError,'browser result size'):
                opt.run(None,None,None,None,None)
