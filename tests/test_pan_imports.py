import json
import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf import pan_imports, quick_soak


class PanImports(unittest.TestCase):
    def test_trial_uses_only_temporary_routes(self):
        names=['tests/host/exterior_worker','tests/host/exterior_soak','web/host/startup','web/host/runtime']
        routes={'/'+n+'.mjs':('text/javascript',(ROOT/(n+'.mjs')).read_bytes) for n in names}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        quick_soak.seed(routes,30,True)
        pan_imports.instrument(routes)
        for name in ('/tests/host/exterior_soak.mjs','/web/host/runtime.mjs','/web/host/startup.mjs'):
            code=routes[name][1]()
            self.assertIn(b'panSites',code)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
        startup=routes['/web/host/startup.mjs'][1]().decode()
        source=(ROOT/'tests/host/import_frames.test.mjs').read_text()
        fixture=source[source.index('function fixture('):source.index('for (const mutableBindings')]
        script=startup+fixture+"""
          import assert from 'node:assert/strict';
          let blocked=true;
          const service={words:()=>0,scalar:()=>()=>blocked?{waitFor:7}:0};
          const {arm,host,ret}=fixture(service,[{name:'A'},{name:'B'}]);
          host.panSites(new Map());
          arm(0,[]);
          assert.equal(host.handle().owner,7);
          blocked=false;
          assert.equal(host.advance(1,0x20000),true);
          arm(1,[]);
          assert.equal(host.handle().handled,true);
          const sites=host.panSites(undefined);
          arm(1,[]);
          host.handle();
          assert.deepEqual([...sites.values()],[[ret,2,'mixed']]);
          assert.deepEqual([...host.completed().values()],[1,2]);
        """
        subprocess.run(['node','--input-type=module'],input=script.encode(),check=True)
        code=routes['/tests/host/exterior_soak.mjs'][1]().decode()
        for token in ('previous=at;', 'panSample(at>=nextTurn);', 'rt.receiveInput(', 'polls.next(i)'):
            self.assertEqual(code.count(token),1)
        self.assertLess(code.index('previous=at;'),code.index('panSample(at>=nextTurn);'))
        self.assertLess(code.index('panSample(at>=nextTurn);'),code.index('rt.receiveInput('))
        with self.assertRaisesRegex(ValueError,'probe marker'):
            pan_imports.instrument(routes)

    def test_missing_return_pcs_are_bounded(self):
        hot=[[1,500,'A'],*[ [n,100,'B'] for n in range(2,65) ]]
        cold=[[n,80,'B'] for n in range(2,66)]
        pairs=[dict(first={'sites':hot},control={'sites':cold})]
        result=pan_imports.return_deltas(pairs)
        self.assertEqual(result[0], dict(returnPC='0x1',symbols=['A'],minimum=420,maximum=500))
        self.assertEqual(len(result),64)
        self.assertEqual(result[1]['minimum'],20)
        self.assertEqual(result[1]['maximum'],20)
        hot.reverse()
        with self.assertRaisesRegex(ValueError,'unordered'):
            pan_imports.return_deltas(pairs)

    def test_snapshots_and_resets(self):
        script=pan_imports.SAMPLER+"""
          let frame,previous,pollTurns=0,count=0,before=0;
          const rt={panSites:()=>new Map([[0x40100,[0x40100,101+(frame===68 || frame===110?50:0),'mixed']]]),panImports:()=>new Map([['@com!IDirect3DDevice9#17.Present',frame],
                       ['other',count],['early',before]])};
          for (frame=1;frame<=140;frame++) {
            const moved=[30,65,102,107,136].includes(frame);
            const extra=frame===68 || frame===110;
            count+=100;
            if (extra) before+=50;
            pollTurns+=101+(extra?50:0);
            panDraws+=5;
            previous=frame*40;
            panSample(moved);
          }
          console.log(JSON.stringify(panPairs));
        """
        pairs=json.loads(subprocess.check_output(['node','--input-type=module'],input=script.encode()))
        self.assertEqual([item['trigger'] for item in pairs],[65,107])
        samples=[{},dict(frame=140,panPairs=pairs)]
        result=pan_imports.summarize(samples)
        self.assertEqual(result['calls'],{'early':50})
        self.assertEqual(result['medianDelta']['turns'],50)
        self.assertEqual(result['medianDelta']['committed'],50)
        self.assertEqual(result['medianDelta']['draws'],0)
        first=pairs[0]['first']
        self.assertEqual(first['elapsedUs'],40000)
        for key in ('frame','turns','draws','calls'):
            with self.subTest(key=key):
                old=first[key]
                first[key]=0 if key!='calls' else {}
                with self.assertRaisesRegex(ValueError,'sample'):
                    pan_imports.summarize(samples)
                first[key]=old
