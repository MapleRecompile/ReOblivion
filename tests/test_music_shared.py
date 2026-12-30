import subprocess
import unittest

from tests.test_music_wake import modules
from tools.analyze.pe import ROOT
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
