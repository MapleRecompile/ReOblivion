from copy import deepcopy
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
from tools.perf import plane_soak as plane,reference_tail
from tools.perf.scalar_soak import SAVE,SOAK
from tests.test_tier_soak import samples


MODES=[(timing,mode=='route',mode=='chain',mode=='store')
       for timing in (False,True) for mode in ('plane','route','chain','store')]


def windows(timing=False,route=False,chain=False,stores=False):
    data=samples()
    count=2**32-1
    mode='store' if stores else 'chain' if chain else 'route' if route else 'plane'
    per_frame=17 if chain else 7
    for n,row in enumerate(data):
        if n:
            pattern=row['paired']['pattern']
            if timing:
                del row['paired']
            else:
                for field in ('scanned','states','inlined'):
                    row[field]=[1]*41
            row[mode+'s']=[per_frame if timing or pattern[i%8]=='B' else 0 for i in range(41)]
            count=(count+sum(row[mode+'s']))%2**32
        row.update(pairs=41*n,stateHits=41*n,inlineHits=41*n)
        row[mode+'Hits']=count
    return data


class PlaneSoak(unittest.TestCase):
    def test_chain_allows_multiple_hits_per_run_but_requires_every_b_frame(self):
        data=windows(chain=True)
        result=plane.verify(data,chain=True)
        for order in ('ABBABAAB','BAABABBA'):
            self.assertEqual(result['chains'][order],dict(enabledFrames=4,hitFrames=4,calls=68,callsPerFrame=17))
        for n,i,j in [(1,0,1),(1,32,33),(2,40,39)]:
            bad=deepcopy(data)
            hits=bad[n]['chains']
            hits[i],hits[j]=hits[j],hits[i]
            with self.assertRaisesRegex(ValueError,'chain mode'):
                plane.verify(bad,chain=True)
        data[2]['chains'][0]=10*65536+1
        data[2]['chainHits']+=10*65536+1-17
        with self.assertRaisesRegex(ValueError,'chain mode'):
            plane.verify(data,chain=True)
        data=windows(timing=True,chain=True)
        summary=plane.verify(data,timing=True,chain=True)
        self.assertEqual(summary['chains']['window2']['calls'],41*17)
        data[1]['chains'][:2]=[34,0]
        with self.assertRaisesRegex(ValueError,'standalone chain'):
            plane.verify(data,timing=True,chain=True)

    def test_modes_are_mutually_exclusive(self):
        with self.assertRaisesRegex(ValueError,'route or chain'):
            plane.verify(windows(),route=True,chain=True)
        argv=['soak','--build','engine','--sha256','hash','--from-wasm','key','--chrome','chrome',
              '--output','unused']
        for pair in (['--chain','--route'],['--stores','--route'],['--chain','--stores']):
            with patch('sys.argv',argv+pair),patch('sys.stderr'),patch.object(plane,'run') as run:
                with self.assertRaises(SystemExit) as failure:
                    plane.main()
                self.assertEqual(failure.exception.code,2)
                run.assert_not_called()

    def test_store_counts_follow_run_budget_and_report_tails(self):
        data=windows(stores=True)
        for n,row in enumerate(data):
            row.update(frame=41*n,elapsedMs=1230*n,switches=0)
            if n:
                row['timing'].update(longestMs=30,overMs={'50':0,'100':0})
                row['demand']=dict(received=0,rows=[])
        record=dict(reload=dict(soak=data),mathBatch=True,scanModes='on',stateModes='on',
                    inlineModes='on',mergeModes='on',storeModes=dict(A='off',B='on'))
        result=reference_tail.report(record)
        self.assertEqual(result['toggle'],'stores')
        for order in result['orders'].values():
            self.assertEqual(order['A']['workload']['storeHits']['p95'],0)
            self.assertEqual(order['B']['workload']['storeHits']['median'],7)
        for change in (dict(mergeModes='off'),dict(lockModes='on'),dict(chainModes='on')):
            with self.assertRaisesRegex(ValueError,'wrong store modes'):
                reference_tail.report({**record,**change})
        for pair in ([0,14],[11,3]):
            data[1]['stores'][1:3]=pair
            with self.assertRaisesRegex(ValueError,'store mode'):
                plane.verify(data,stores=True)
        data=windows(timing=True,stores=True)
        data[2]['stores'][0]+=150
        data[2]['storeHits']+=150
        with self.assertRaisesRegex(ValueError,'standalone store'):
            plane.verify(data,timing=True,stores=True)

    def test_route_counts_cannot_exceed_logical_turns(self):
        data=windows(route=True)
        result=plane.verify(data,route=True)
        self.assertNotIn('planes',result)
        self.assertEqual(result['routes']['ABBABAAB']['callsPerFrame'],7)
        for i,j in [(0,14),(11,3)]:
            data[1]['routes'][1:3]=[i,j]
            with self.assertRaisesRegex(ValueError,'route mode'):
                plane.verify(data,route=True)
        data=windows(timing=True,route=True)
        self.assertEqual(plane.verify(data,timing=True,route=True)['routes']['window1']['calls'],287)
        data[2]['routes'][0]+=150
        data[2]['routeHits']+=150
        with self.assertRaisesRegex(ValueError,'standalone route'):
            plane.verify(data,timing=True,route=True)

    def test_counts_include_wrap_warmup_and_incomplete_tail(self):
        data=windows()
        summary=plane.verify(data)
        for order in ('ABBABAAB','BAABABBA'):
            self.assertEqual(summary['orders'][order]['groups'],1)
            self.assertEqual(summary['planes'][order],
                             dict(enabledFrames=4,hitFrames=4,calls=28,callsPerFrame=7))
        for n,i,j in [(1,0,1),(1,32,33),(2,39,38),(2,40,39)]:
            changed=deepcopy(data)
            hits=changed[n]['planes']
            hits[i],hits[j]=hits[j],hits[i]
            with self.assertRaisesRegex(ValueError,'plane mode'):
                plane.verify(changed)
        data[2]['planeHits']+=1
        with self.assertRaisesRegex(ValueError,'plane counts'):
            plane.verify(data)

    def test_prior_layers_are_active_in_both_arms(self):
        for field in ('scanned','states','inlined'):
            data=windows()
            values=data[1][field]
            for i in range(32,40):
                values[i]=2*int(data[1]['paired']['pattern'][i%8]=='B')
            with self.assertRaisesRegex(ValueError,field):
                plane.verify(data)

    def test_standalone(self):
        data=windows(True)
        result=plane.verify(data,timing=True)
        self.assertNotIn('orders',result)
        self.assertEqual(result['planes']['window1']['calls'],287)
        data[1]['planes'][:2]=[14,0]
        with self.assertRaisesRegex(ValueError,'standalone'):
            plane.verify(data,timing=True)

    def test_generated_scripts(self):
        for timing,route,chain,stores in MODES:
            paths=[SAVE,SOAK,'/tests/host/exterior_worker.mjs',
                   *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
            routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
            routes['/profile']=('application/json',lambda:b'{"path":null}')
            with TemporaryDirectory() as folder:
                host=Path(folder)
                (host/'web/host').mkdir(parents=True)
                (host/'web/host/runtime.mjs').write_text(
                    'memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,\n    mathBatch(true);')
                for name in ('startup','locals'):
                    path=Path('web/host')/(name+'.mjs')
                    (host/path).write_bytes((ROOT/path).read_bytes())
                plane.install(routes,host,timing=timing,route=route,chain=chain,stores=stores)
                code=routes[SOAK][1]().decode()
                runtime=routes['/web/host/runtime.mjs'][1]().decode()
            subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
            worker=routes['/tests/host/exterior_worker.mjs'][1]()
            self.assertEqual(worker.count(b'display(device,canvas,{batch:true,mergePasses:true})'),int(chain or stores))
            self.assertNotIn(b'asyncMusicStart=true',routes[SAVE][1]())
            self.assertNotIn('lockBatch(',runtime+code)
            if route or chain or stores:
                mode='store' if stores else 'route' if route else 'chain'
                self.assertNotIn('w.plane_',runtime)
                self.assertNotIn('rt.plane',code)
                self.assertIn(f'{mode}Count:()=>w.{mode}_count()>>>0,{mode}Select:w.{mode}_select',runtime)
                self.assertIn(f'{mode}Hits:rt.{mode}Count()',code)
                self.assertIn(f'{mode}s.push(({mode}Total-last{mode.title()})>>>0);',code)
                self.assertIn(f'{mode}s:{mode}s.splice(0)',code)
                self.assertIn('inlineMathBatch(true);',runtime if timing else code)
                if timing:
                    self.assertIn(f'w.{mode}_select(1);',runtime)
                    bound='(pollTurns-lastTurns)*65536' if chain else 'pollTurns-lastTurns'
                    self.assertIn(f'{mode}s.at(-1)>{bound}',code)
                else:
                    self.assertEqual(code.count(f'rt.{mode}Select(+trial.enabled());'),2)
                    self.assertLess(code.index(f'{mode}s.splice(0)'),code.index(f'if (swapped) rt.{mode}Select'))
                continue
            self.assertIn('planeCount:()=>w.plane_count()>>>0',runtime)
            self.assertIn('planes.push((planeTotal-lastPlane)>>>0);',code)
            self.assertIn('planes:planes.splice(0)',code)
            for mode in ('scan','state','inlineMath'):
                self.assertIn(mode+'Batch(true);',runtime if timing else code)
            if timing:
                self.assertIn('w.plane_select(1);',runtime)
                self.assertNotIn('trial.enabled()',code)
            else:
                self.assertEqual(code.count('rt.planeSelect(+trial.enabled());'),2)
                self.assertLess(code.index('planes.splice(0)'),code.index('if (swapped) rt.planeSelect'))
                self.assertNotIn('rt.inlineMathBatch(trial.enabled())',code)
                controller=code[code.index('export function pairedFrames'):].split('\n}',1)[0]+'\n}'
                read=code[code.index('const planeTotal='):code.index('if (at>=nextTurn)')]
                switch=code[code.index('if (swapped) rt.planeSelect'):].split('\n',1)[0]
                program=controller+"""
let counter=-1,enabled;
const trial=pairedFrames({},{run(){}}),swapped=true;
const rt={planeSelect(v){enabled=v;},planeCount(){return counter>>>0;}};
let lastPlane=rt.planeCount();
const planes=[],windows=[];
rt.planeSelect(+trial.enabled());
for(let n=0;n<2;n++) for(let i=0;i<41;i++){
  if(enabled) counter+=7;
  trial.record(30,2,0,0,10);
  """+read+"""
  if(i===40){trial.take();windows.push(planes.splice(0));}
  """+switch+"""
}
console.log(JSON.stringify(windows));
"""
                actual=json.loads(subprocess.check_output(['node','--input-type=module'],input=program,text=True))
                self.assertEqual(actual,[row['planes'] for row in windows()[1:]])

    def test_loader_keeps_single_run_and_checks_extra_object(self):
        for timing,route,chain,stores in MODES:
            with TemporaryDirectory() as tmp:
                build=Path(tmp)
                (build/'objects.json').write_text(json.dumps(dict(latePrefix=True)))
                (build/'oblivion.wasm').write_bytes(b'fixture')
                digest=plane.quick_soak.digest(build/'oblivion.wasm')
                def fake(*args):
                    self.assertEqual(args[-3:],('1920x1080',60,True))
                    plane.quick_soak.checked_wasm(build,False)
                    return dict(summary={},reload=dict(wasmSha256=digest,soak=windows(timing,route,chain,stores)))
                with patch.object(plane.inline_math,'prepare'),patch.object(plane.quick_soak,'checked_wasm') as verify, \
                     patch.object(plane.quick_soak,'check',side_effect=fake):
                    report=plane.run(None,None,None,build,digest,timing=timing,route=route,chain=chain,stores=stores)
                    verify.assert_called_once_with(build,True)
                for mode in ('scan','state','inline'):
                    self.assertEqual(report[mode+'Modes'],'on')
                selected='store' if stores else 'chain' if chain else 'route' if route else 'plane'
                self.assertEqual(report[selected+'Modes'],'on' if timing else dict(A='off',B='on'))
                self.assertEqual(report.get('mergeModes'),'on' if chain or stores else None)
                for mode in {'chain','route','plane','store'}-{selected}:
                    self.assertNotIn(mode+'Modes',report)
