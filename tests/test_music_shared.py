import json
import os
from pathlib import Path
import subprocess
import unittest

from tests.test_music_wake import modules
from tools.analyze.pe import REPORT, ROOT
from tools.perf import music_shared as trial


class SharedMusic(unittest.TestCase):
    def test_shared_trial_uses_the_player_frame_limit_and_keeps_wake_hooks(self):
        routes = modules()
        routes[trial.WORKER] = 'text/javascript', (ROOT/trial.WORKER[1:]).read_bytes
        trial.instrument(routes)
        for mime, read in routes.values():
            subprocess.run(['node','--check','--input-type=module'], input=read(), check=True)
        graph = routes[trial.music_wake.MEDIA][1]().decode()
        graph = graph.replace('  const playing=new Set();', '''  const playing=new Set();
  playing.add({buffered(){wakeLead=lead;return lead>=3;}});''')
        js = graph + """
import assert from 'node:assert/strict';
let now=0,lead=6,turns=0,tasks=0;
Object.defineProperty(globalThis,'performance',{value:{now:()=>now}});
globalThis.TaskController=class {constructor({priority}){this.signal={priority};}};
globalThis.scheduler={yield:async()=>{turns++;},postTask:async fn=>{tasks++;fn();}};
const source={pollMusicPage:()=>true};
const {service}=mediaGraph({define(){}},null,()=>now,()=>{});
for (let i=1;i<=9;i++) {
  if (i===8) {service.onRead();lead=2.99;}
  if (i===9) lead=3;
  await service.park(now,source);
  const shared=i<=6 || i===9;
  assert.equal(service.shared(),shared);
  const row=service.finishWake(i,now);
  assert.equal(row[4],i===7);
  assert.equal(row[5],'none');
  assert.equal(row[8],0);
  now+=16;
}
assert.equal(turns,7);
assert.equal(tasks,2);
"""
        subprocess.run(['node','--input-type=module'],input=js,text=True,check=True)

    def test_rejects_ineligible_and_undrained_polling(self):
        mailbox = dict(issued=1,early=1,pending=0)
        wake = [1,123,3000,0,False,'none',None,15,16,17]
        row = dict(musicWakes=[wake],sharedTurns=[True],parks=[[1,17,0]],
                   timedPromotions=0,mailbox=mailbox)
        game = dict(isolated=True,musicMailbox=mailbox,soak=[{},row])
        result = trial.summarize(game)
        self.assertEqual(result['shared'],dict(turns=1,totalUs=17,over20ms=0,longestUs=17))
        for bad in (dict(isolated=False),dict(musicMailbox=None),
                    dict(musicMailbox=dict(mailbox,pending=1)),
                    dict(musicMailbox=dict(mailbox,early=2))):
            with self.assertRaises(ValueError):
                trial.summarize(dict(game,**bad))
        wake[2] = 2999
        with self.assertRaisesRegex(ValueError,'ineligible'):
            trial.summarize(game)

    def test_shared_outdoor_run_and_longest_wait(self):
        from tools.pack import assets
        from tools.perf import audio_exact, sound_reads, turn_delays
        from tools.perf.sound_demand import SOUNDS

        data = json.loads((REPORT/'outdoor-object-list-compact-shared-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
        game = data['reload']
        result = trial.summarize(game)
        self.assertEqual((result['issued'],result['early']), (99,38))
        self.assertEqual(result['shared'],dict(turns=116,totalUs=32105,over20ms=0,longestUs=16795))
        self.assertEqual((game['music']['underruns'],game['music']['minLeadMs']), (0,2684))
        self.assertEqual(sound_reads.summarize(data),dict(reads=90,frames=36,longestUs=381340))
        delay = turn_delays.summarize(data,'object-list')['elapsedTop'][0]
        self.assertEqual((delay['frame'],delay['us'],delay['wait']), (6199,505606,483335))
        self.assertEqual(turn_delays.stalls(game['soak'])['music'],[])
        demand = game['soak'][-1]['demand']
        reads = [r for r in demand['soundReads'] if r[0]==r[1]==6199]
        pages = [r[1] for r in demand['soundReceipts'] if r[0]==6199]
        self.assertEqual([r[5] for r in reads],[3,2,2,1])
        self.assertEqual(sorted(pages),list(range(8,16)))
        groups = []
        for _,_,offset,size,_,count in reads:
            first = offset//assets.PAGE
            requested = range(first,(offset+size-1)//assets.PAGE+1)
            group = sorted(pages[:count])
            self.assertEqual(group,[p for p in requested if p in pages])
            groups.append(group)
            pages = pages[count:]
        self.assertFalse(pages)
        if directory := os.environ.get('REOBLIVION_COMPACT_PACKS'):
            release = json.loads((REPORT/'packs-sound-compact.json').read_bytes())
            reader = assets.Reader(Path(directory),release['catalog'])
            def size_of(number):
                reader.page(reader.files[SOUNDS.casefold()],number)
                return assets.RECORD.unpack_from(reader.index,(number%assets.PAGES)*assets.RECORD.size)[4]
            sizes = [[size_of(n) for n in group] for group in groups]
            self.assertEqual(sum(sizes[0]),122375)
            self.assertEqual(sum(map(sum,sizes)),314469)
            # Isolated payloads, full idle credit and zero response time.
            self.assertEqual(audio_exact.replay(sizes,0,4096),(100.001,[0]*5+[100.001]*3))

    def test_same_host_control_and_trial(self):
        control, shared = [json.loads((REPORT/name).read_bytes()) for name in (
            'outdoor-object-list-compact-isolated-io3-120s-1920x1080-f7d07887f563-local.json',
            'outdoor-object-list-compact-shared-io3-120s-1920x1080-f7d07887f563-local.json')]
        result = trial.compare(control,shared)
        self.assertTrue(result['camera']['comparable'])
        self.assertLess(result['camera']['maxXY'],0.8)
        self.assertEqual(result['control']['timing']['status'],
                         dict(fps='pass',worst10sFps='fail',p99Ms='fail',low1Fps='fail'))
        self.assertEqual(set(result['shared']['timing']['status'].values()),{'fail'})
        self.assertEqual(result['control']['music']['normal']['totalUs'],984860)
        self.assertEqual(result['control']['over100']['music'],3)
        self.assertEqual((result['control']['turn'],result['shared']['turn']),(8482240,9514451))
        with self.assertRaisesRegex(ValueError,'different scripts'):
            trial.compare(control,dict(shared,hostDigest='0'*64))
        with self.assertRaisesRegex(ValueError,'control then shared'):
            trial.compare(shared,control)
