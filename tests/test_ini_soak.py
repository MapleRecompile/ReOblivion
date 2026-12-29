import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
from tools.perf import hd_exterior,ini_soak as trial

# Execute the actual, instrumented VFS module with a fresh guest and a
# synthetic template. No player storage, engine or browser is involved.
PROBE=r"""
import assert from 'node:assert/strict';
const guest=new Uint8Array(0x20000);
const put=(i,s)=>{
  const at=65536+512*i;
  guest.set(new TextEncoder().encode(s+'\0'),at);
  return at;
};
const template='[Display]\r\nbDoTallGrassEffect=1\r\n[Water]\r\nbUseWaterReflections=1\r\n'+
  '[LOD]\r\nfLODFadeOutMultObjects=5.0000\r\nbDisplayLODBuildings=1\r\nbDisplayLODTrees=1\r\n';
const bytes=new TextEncoder().encode(template);
const mount={open:()=>1,info:()=>({bytes:bytes.length}),readAt:async()=>bytes,close(){}};
assert.throws(()=>profileServices(guest,{saveIni:()=>{}}),/disposable/);
assert.throws(()=>profileServices(guest,{existingIni:bytes}),/disposable/);
const services=profileServices(guest,{mount,gameIni:'[Display]\nbDoTallGrassEffect=7'});
const call=(name,args)=>services[0].call(name,args);
for(const folder of ['\\My Games','\\My Games\\Oblivion'])
  assert.equal(call('CreateDirectoryA',[put(0,documents+folder),0]).eax,1);
const copy=()=>call('CopyFileA',[put(0,'Oblivion_default.ini'),put(1,userIni),1]);
const pending=copy();
assert.equal(pending.pending,'io');
await pending.ready;
assert.equal(copy().eax,1);
const int=(section,key,path=userIni)=>call('GetPrivateProfileIntA',
  [put(0,section),put(1,key),9,put(2,path)]).eax;
const grass=()=>int('DISPLAY','bdotallgrasseffect');
assert.equal(int('Display','bDoTallGrassEffect','Oblivion.ini'),7);
assert.equal(int('Display','iSize W'),1920);
assert.equal(int('Water','bDoTallGrassEffect'),9);
grass();
int('Water','bUseWaterReflections');
int('LOD','bDisplayLODTrees');
int('LOD','bDisplayLODBuildings');
const read=n=>{
  const result=call('GetPrivateProfileStringA',[put(0,'lod'),put(1,'fLODFadeOutMultObjects'),
    0,0x18000,n,put(2,userIni)]);
  return new TextDecoder().decode(guest.slice(0x18000,0x18000+result.eax));
};
const lod=read(64),short=read(3);
assert.equal(new TextDecoder().decode(services.snapshot()),template);
const saved=call('WritePrivateProfileStringA',
  [put(0,'Display'),put(1,'bDoTallGrassEffect'),put(2,'2'),put(3,userIni)]);
assert.equal(saved.eax,1);
assert.equal(new TextDecoder().decode(services.snapshot()),template.replace('Effect=1','Effect=2'));
assert.equal(new TextDecoder().decode(bytes),template);
const after=grass();
console.log(JSON.stringify({iniSettings,lod,short,after}));
"""


def routes():
    paths=(trial.PROFILE,trial.WORKER,trial.SOAK,trial.SAVE,'/web/host/d3d9.mjs')
    modules={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
    modules['/profile']=('application/json',lambda:b'{}')
    hd_exterior.instrument(modules,'1920x1080')
    return modules


class IniSoak(unittest.TestCase):
    def test_personal_reads_only_and_unchanged_template_and_write_path(self):
        for preset in trial.PRESETS:
            with self.subTest(preset=preset):
                modules=routes()
                trial.install(modules,preset)
                worker=modules[trial.WORKER][1]()
                self.assertIn(b'return {...result,iniSettings,assets:',worker)
                subprocess.run(['node','--input-type=module','--check'],input=worker,check=True)
                code=modules[trial.PROFILE][1]().decode()+PROBE
                output=json.loads(subprocess.check_output(['node','--input-type=module'],
                    cwd=ROOT/'web/vfs',input=code,text=True))
                rows=output['iniSettings']
                result=trial.report(preset,rows)
                self.assertEqual(result['unobserved'],[])
                grass=preset in ('grass','combined','distance')
                water=preset in ('water','combined','distance')
                objects=preset in ('objects','combined','distance')
                self.assertEqual(result['incomplete'],['objects'] if objects else [])
                if preset=='distance':
                    self.assertEqual(output['lod'],'1.0000')
                    for tag in ('buildings','trees'):
                        self.assertEqual((rows[tag]['reads'],rows[tag]['effective']),(1,0))
                else:
                    self.assertEqual(output['lod'],'3.0000' if objects else '5.0000')
                    self.assertEqual(set(rows),{'grass','objects','water'})
                self.assertEqual(output['short'],output['lod'][:2])
                self.assertEqual(rows['objects']['effective'],output['short'])
                self.assertEqual(rows['objects']['applied'],int(objects))
                self.assertEqual(rows['water']['effective'],0 if water else 1)
                self.assertEqual(rows['water']['reads'],1)
                row=rows['grass']
                self.assertEqual((row['reads'],row['writes'],row['applied']),(2,1,2 if grass else 0))
                self.assertEqual(row['effective'],output['after'])
                self.assertEqual(output['after'],0 if grass else 2)
                self.assertEqual([e.get('stored') for e in row['events']],['1',None,'2'])
                self.assertEqual(row['events'][1],dict(name='WritePrivateProfileStringA',value='2',eax=1))

    def test_missing_instrumentation_is_distinct_from_unobserved_keys(self):
        with self.assertRaisesRegex(ValueError,'missing graphics'):
            trial.report('grass',None)
        with self.assertRaisesRegex(ValueError,'preset'):
            trial.settings('other')
        with self.assertRaisesRegex(ValueError,'hook'):
            trial.install({trial.PROFILE:('text/javascript',lambda:b'')},'water')
        for preset in trial.PRESETS:
            report=trial.report(preset,trial.settings(preset))
            self.assertEqual(report['unobserved'],[k for k,r in report['settings'].items() if r['override'] is not None])

    @staticmethod
    def samples(windows=2):
        return [dict(frame=i*50,timing=dict(intervals=50),
                     programTotals=dict(draws=150+i*300,submissions=100+i*100,
                                        uploads=50+i*60,uploadBytes=512+i*4096)) for i in range(windows+1)]

    def test_graphics_windows_must_match_the_requested_duration(self):
        for count,seconds in ((2,120),(4,60),(3,90)):
            with self.assertRaisesRegex(ValueError,'graphics windows'):
                trial.workload(self.samples(count),seconds=seconds)
        rows=self.samples(4)
        self.assertEqual(len(trial.workload(rows,seconds=120)),4)
        rows[-1]['programTotals']['uploads']=0
        with self.assertRaisesRegex(ValueError,'workload'):
            trial.workload(rows,seconds=120)

    def test_continuous_encoder_setting_is_independent_of_ini(self):
        for merge in (True,False):
            modules=routes()
            trial.install(modules,'control',merge_passes=merge)
            worker=modules[trial.WORKER][1]()
            self.assertEqual(worker.count(b'mergePasses:true'),int(merge))
            self.assertNotIn(b'setMergePasses(',worker)
            self.assertTrue(all(s['override'] is None for s in trial.settings('control').values()))

    def test_async_first_read_does_not_change_display_options(self):
        for enabled in (False,True):
            modules=routes()
            trial.install(modules,'control',async_music=enabled)
            code=modules[trial.SAVE][1]()
            self.assertEqual(code.count(b'action.soundProfile.asyncMusicStart=true'),int(enabled))
            self.assertNotIn(b'mergePasses:true',modules[trial.WORKER][1]())
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

    def test_excludes_programs_drawn_before_warmup(self):
        rows=self.samples()
        self.assertEqual(trial.workload(rows),[dict(frames=50,draws=300,submissions=100,
                                                    uploads=60,uploadBytes=4096)]*2)
        rows[1]['programTotals']['draws']=151
        with self.assertRaisesRegex(ValueError,'workload'):
            trial.workload(rows)

    def test_cli_reuses_reference_timing_and_restores_the_hook(self):
        module=trial.reference_soak
        def run(*args,**kwargs):
            self.assertEqual(args,(Path('img'),Path('chrome'),'gate',Path('build'),'hash'))
            self.assertEqual(kwargs,dict(inline=True,timing=True))
            modules=routes()
            module.standalone(modules,'host',inline=True,states=True)
            self.assertIn(b'iniSettings',modules[trial.WORKER][1]())
            self.assertIn(b'programTotals:target.programStats()',modules[trial.SOAK][1]())
            return dict(reload=dict(soak=self.samples(),iniSettings=trial.settings('water')),summary={'frames':1})
        with TemporaryDirectory() as folder,patch.object(module,'run',side_effect=run) as reference, \
                patch.object(module,'standalone') as original,patch('builtins.print'), \
                patch.dict('os.environ',REOBLIVION_IMAGE='img'):
            output=Path(folder)/'run.json'
            with patch('sys.argv',['ini','--build','build','--chrome','chrome','--from-wasm','gate',
                                   '--sha256','hash','--output',str(output),'--preset','water']):
                trial.main()
                self.assertIs(module.standalone,original)
                self.assertEqual(json.loads(output.read_bytes())['ini']['unobserved'],['water'])
                with self.assertRaisesRegex(ValueError,'fresh output'):
                    trial.main()
            original.assert_called_once()
            reference.assert_called_once()
