import subprocess
import unittest

from tests.test_music_wake import modules
from tools.analyze.pe import ROOT
from tools.perf import music_pair as trial, music_shared, sound_reads, sound_timing


class MusicPair(unittest.TestCase):
    def test_switch_affects_only_new_music_and_not_the_message_drain(self):
        routes = modules()
        for path in (sound_reads.ASSETS,music_shared.WORKER,
                     *['/web/'+n+'.mjs' for n in sound_timing.ROUTES+('r2/pacing',)]):
            routes[path] = 'text/javascript',(ROOT/path[1:]).read_bytes
        music_shared.instrument(routes)
        sound_reads.instrument(routes)
        sound_timing.instrument(routes,pressure=True)
        trial.instrument(routes,'test-crossover-')
        soak = routes[trial.path_resume.SOAK][1]()
        subprocess.run(['node','--check','--input-type=module'],input=soak,check=True)
        self.assertEqual(soak.count(b'&& source.testMusicIdle()'),1)
        code = routes[trial.WORKER][1]().decode().replace("import {assets} from './play-assets.mjs';",
            'function assets(files,f,c,v,reader) {return {read:reader.readPage};}')
        code += r"""
import assert from 'node:assert/strict';
globalThis.crossOriginIsolated=true;
const sent=[];
const port={postMessage:msg=>{if (!msg.init) sent.push(msg);}};
const s=workerAssets([],undefined,'balanced-audio',8,()=>port,3,true,null,true);
const request=(id,path='Data/Music/test.mp3')=>s.read('/'+id,2,path);
const ack=id=>port.onmessage({data:{id,page:Uint8Array.of(id,1)}});
assert.deepEqual(s.testMusicArm(false),[false,0,0,0,0,0]);
const a=request(1);
assert.equal(sent[0].music,undefined);
assert.equal(s.testMusicIdle(),false);
ack(1);
assert.equal((await a)[0],1);
assert.equal(s.testMusicIdle(),true);
assert.deepEqual(s.testMusicArm(true),[false,1,0,0,0,0]);
const b=request(2,'Data\\Music\\a.MP3'),effect=request(3,'Data/Oblivion - Sounds.bsa');
assert.equal(sent[2].music,undefined);
const shared=sent[1].music;
new Uint8Array(shared,4).set([2,1]);
Atomics.store(new Int32Array(shared,0,1),0,2);
assert.equal(s.pollMusicPage(),true);
assert.equal((await b)[0],2);
// Early delivery alone is not a safe boundary.
assert.equal(s.testMusicIdle(),false);
ack(2);
assert.equal(s.testMusicIdle(),true);
assert.deepEqual(s.testMusicArm(false),[true,2,1,1,0,0]);
ack(3);
await effect;
const last=request(4);
assert.equal(sent[3].music,undefined);
ack(4);
await last;
assert.deepEqual(s.testMusicArm(false),[false,3,1,1,0,0]);
"""
        subprocess.run(['node','--input-type=module'],input=code,text=True,check=True)

    def test_crossing_rejected_except_start_and_end(self):
        frames = [dict(us=20000) for i in range(300)]
        rows = [[0,0,False,7,0,0,1,0],[150,3000000,False,9,0,0,0,0],
                [300,6000000,True,12,3,1,1,1]]
        a,b = trial.slots(rows,frames,'AB')
        self.assertEqual((a['requests'],a['shared'],b['requests'],b['early']),(2,0,3,1))
        for index,value in [(0,149),(1,3000020),(2,True),(3,6),(4,1),(5,1),(6,1)]:
            bad = [r.copy() for r in rows]
            bad[1][index]=value
            with self.assertRaises(ValueError):
                list(trial.slots(bad,frames,'AB'))

    def test_sign_and_balanced_order_without_dropping_empty_slots(self):
        groups=[]
        for i,arm in enumerate(trial.ORDER):
            cost=18000 if arm=='A' else 19000
            rows = [dict(cpu=cost,us=cost+500,draws=300,ordinary=True,music=0,wait=0,park=0),
                    dict(cpu=4000,us=120000,draws=200,ordinary=False,music=0,wait=116000,park=0)]
            groups.append(dict(arm=arm,frames=rows,us=sum(r['us'] for r in rows),
                               requests=int(i!=0),shared=int(arm=='B'),early=0))
        value = trial.paired(groups)
        self.assertEqual(value['byOrder']['AB']['count'],10)
        self.assertEqual(value['byOrder']['BA']['count'],10)
        self.assertEqual(value['bothRead']['count'],19)
        self.assertEqual([c['ordinaryCpuMs'] for c in value['cycles']],[[18,19]]*5)
        self.assertEqual([c['requests'] for c in value['cycles']],[[3,4]]+[[4,4]]*4)
        self.assertEqual(value['allPairs']['ordinaryCpuMs'],dict(median=1,mean=1,lower=0))
        self.assertEqual(value['arms']['B']['longFrames'],20)
        self.assertEqual(value['arms']['A']['ordinary'],20)
        self.assertEqual(value['allPairs']['meanMs']['median'],.5)
        with self.assertRaisesRegex(ValueError,'sequence'):
            trial.paired(groups[::-1])
