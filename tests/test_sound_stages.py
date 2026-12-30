import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT, REPORT
from tools.perf import sound_timing as trial, sound_stages, sound_reads


class SoundStages(unittest.TestCase):
    def test_recorded_read_stages(self):
        from tools.perf import outdoor_io, turn_delays, sound_capacity
        sample = 'outdoor-object-list-compact-{}-io3-120s-1920x1080-f7d07887f563-local.json'
        data,*history = [json.loads((REPORT/sample.format(tag)).read_bytes())
                         for tag in ('clock','sound','isolated','shared')]
        directory = os.environ.get('REOBLIVION_COMPACT_PACKS')
        root = Path(directory) if directory else None
        summary = sound_stages.analyze(data)
        self.assertEqual((summary['reads'],summary['frames'],summary['withPages']), (87,36,87))
        self.assertEqual((summary['pages'],summary['network'],summary['bytes']), (181,181,6452764))
        self.assertEqual(summary['totalUs'],sum(summary['stagesUs'].values()))
        self.assertEqual(summary['stagesUs']['queue'],961300)
        self.assertEqual(summary['longestStageOver20ms'],dict(queue=10,toGame=1))
        self.assertEqual(summary['slowest'][0]['page'],516)
        result = sound_capacity.analyze(data,history,root)
        stalls = turn_delays.stalls(data['reload']['soak'])
        self.assertEqual([b['frame'] for b in result['bursts']],stalls['wait'])
        self.assertEqual((result['overRaw'],result['earlyBytes'],result['earlyPages']),(9,715766,18))
        self.assertEqual(result['history'],dict(common=70,unused=12,usefulBytes=2197482,
            unusedBytes=432112 if root else None,stillOver=6,stillEarlyBytes=367450))
        self.assertEqual(stalls['music'],[2932,4115])
        self.assertEqual(stalls['residual'],[6270])
        ev = outdoor_io.evidence(data,'object-list')
        self.assertEqual(ev['timing']['status'],
                         dict(fps='pass',worst10sFps='fail',p99Ms='fail',low1Fps='fail'))
        self.assertEqual(ev['io']['peaks']['requestPeak100ms'],262144)
        self.assertEqual(data['reload']['music']['underruns'],0)
        with self.assertRaisesRegex(ValueError,'train itself'):
            sound_capacity.analyze(data,[data])

    def test_first_blocked_poll(self):
        block = [20,60,0,48,16]
        d = dict(soundTiming=[[2,1,20000,13,14,15,16,63,64,65,66,67,68,69]],
                 soundReceipts=[[1,1,65536]],soundBlocks=[block])
        samples = [{},dict(demand=d)]
        row, = sound_stages.pressure(samples)
        self.assertTrue(row['musicMatters'])
        self.assertEqual((row['predictedUs'],row['afterWakeUs']),(40,3))
        for bad in ([15,60,0,48,16],[20,19,0,48,16],[20,60,1,48,16],[20,60,0]):
            d['soundBlocks'] = [bad]
            with self.assertRaises(ValueError):
                sound_stages.pressure(samples)

    def test_charges_hold_frame_demand_fixed(self):
        from tools.perf.sound_capacity import compare_charges
        sizes = [31259,46385,18809,39398,44226,31591,23712,18774]
        # A fitting frame, a newly fitting frame, and one too big even before rounding.
        frames = {1:{2:(65536,50)},2:{n:(s,1000-n) for n,s in enumerate(sizes)},
                  3:{n:(65536,200000+n) for n in range(5)}}
        self.assertEqual(compare_charges(frames),dict(
            charge4096=6*65536+266240,charge1024=6*65536+259072,
            newlyFit=[dict(frame=2,bytes=sum(sizes),old=266240,new=259072,spanUs=7)]))

    def test_whole_page_minimum(self):
        from tools.perf.sound_capacity import capacity
        from itertools import combinations
        for sizes in ([],[65536]*4,[65536]*4+[1],[65535]*3+[32000,30000,2000,1800],
                      [65536]*3+[4000,28000,34000,4100,7168]):
            payload,count = max((sum(group),len(group)) for n in range(len(sizes)+1)
                for group in combinations(sizes,n) if sum((s+4095)//4096 for s in group)<=64)
            result = capacity(sizes)
            self.assertEqual(result['earlyBytes'],sum(sizes)-payload)
            self.assertEqual(result['earlyPages'],len(sizes)-count)
        self.assertEqual(capacity([31259,46385,18809,39398,44226,31591,23712,18774],1024),
                         dict(bytes=254154,charged=259072,earlyBytes=0,earlyPages=0))
        with self.assertRaises(ValueError):
            capacity([0])

    def test_instrumented_range_and_local_hit(self):
        names = [trial.path_resume.SOAK, sound_reads.ASSETS,
                 *['/web/'+n+'.mjs' for n in trial.ROUTES],
                 *['/web/'+n+'.mjs' for n in ('play-pacing','r2/pacing','r2/page_cache','r2/zstd')]]
        routes = {name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in names}
        sound_reads.instrument(routes)
        trial.instrument(routes,pressure=True)
        with TemporaryDirectory() as tmp:
            for name,(_,read) in routes.items():
                path = Path(tmp)/name[1:]
                path.parent.mkdir(exist_ok=True, parents=True)
                path.write_bytes(read())
            soak = routes[trial.path_resume.SOAK][1]().decode()
            code = soak[soak.index('export function framePages'):] + """
import {workerAssets} from './web/worker-assets.mjs';
import {pageMessages} from './web/page-worker.mjs';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {createPacer} from './web/r2/pacing.mjs';
let clock=500;
const pacer=createPacer({profile:'balanced-audio',clock:()=>clock});
const stamp=t=>Math.round(t*1000);
clock=1000;
for(const [id,options] of [['a',{music:true}],['b',{}],['c',{trace:{stamp}}],['d',{trace:{stamp}}]]) {
  pacer.enqueue(id,65536,{priority:'blocking',...options});
  assert.equal(pacer.poll().id,id);
  pacer.dispatch(id);
  pacer.finish(id);
}
clock=1010;
const trace={stamp};
pacer.enqueue('e',65536,{priority:'blocking',trace});
assert.equal(pacer.poll().wakeAt,1100.001);
assert.deepEqual(trace.block,[1010000,1100001,16,32,16,4096]);
clock=1101;
assert.equal(pacer.poll().id,'e');
const path='Data/Oblivion - Sounds.bsa',version='a'.repeat(64);
const hash=data=>createHash('sha256').update(data).digest('hex');
const raw=Buffer.alloc(65536,31),row=Buffer.alloc(82);
row.write(hash(raw),0,'hex');
for(const pos of [64,72,76]) row.writeUInt32LE(raw.length,pos);
row[80]=5;
const index=Buffer.concat([row,row]),files=[{path,bytes:2*raw.length,indexes:[hash(index)]}];
const catalog=Buffer.from(JSON.stringify({schema:2,pageBytes:65536,indexPages:256,files,
  groups:['shared','menu','esm','meshes','textures','sounds','voices','video','misc']}));
let fetched=0;
async function request(url){
  if(url.includes('/catalog/')) return new Response(catalog);
  if(url.includes('/index/')) return new Response(index);
  fetched++;
  return new Response(raw,{status:206,headers:{'Content-Range':'bytes 0-65535/65536'}});
}
const port={postMessage(data){queueMicrotask(()=>receive({data:structuredClone(data)}));},terminate(){}};
const receive=pageMessages((row,transfer)=>{
  const data=structuredClone(row,{transfer});
  queueMicrotask(()=>port.onmessage({data}));
},request,{packs:{openCache:()=>null,decoder:()=>null}});
const source=workerAssets(files,version,'balanced-audio',8,()=>port,3,true,
  {catalog:hash(catalog),catalogBytes:catalog.length});
const pages=framePages(source);
for (let i=0;i<2;i++) {
  const result=await source.readAt(path,i*65536,1);
  assert.equal(result[0],31);
  pages.record(i+1,60,0,0);
}
assert.equal(fetched,1);
const info=pages.take();
pages.close();
await source.flushPages();
source.close();
console.log(JSON.stringify(info));
"""
            raw = subprocess.check_output(['node','--input-type=module'], cwd=tmp,input=code.encode())
        self.assertNotIn(b'.bsa', raw)
        data = dict(reload=dict(soak=[dict(frame=0),dict(frame=2,demand=json.loads(raw))]))
        self.assertEqual(data['reload']['soak'][1]['demand']['soundBlocks'],[None,None])
        self.assertEqual(data['reload']['soak'][1]['demand']['audioQuantum'],1024)
        result = sound_stages.analyze(data)
        self.assertEqual((result['pages'],result['network'],result['bytes']), (2,1,65536))
        self.assertEqual(result['totalUs'],sum(result['stagesUs'].values()))
        self.assertIn('local',result['stagesUs'])
        self.assertIn('verify',result['stagesUs'])

    def test_three_parallel_replies_only_charge_the_last(self):
        t = [[2,1,5,13,14,15,16,17,18,19,20,21,22,23],
             [1,0,3,12,13,14,15,16,17,18,19,20,21,25],
             [3,2,4,14,15,16,17,18,19,20,21,22,23,44]]
        d = dict(soundSpans=[[10,50]],soundReads=[[1,1,1,131072,40,3]],soundTiming=t,
                 soundReceipts=[[1,n,65536] for n in [1,0,2]])
        samples = [{},dict(demand=d)]
        row, = sound_stages.read_rows(samples)
        self.assertEqual((row['page'],row['bytes'],row['us']), (2,12,40))
        self.assertEqual(row['stages']['toGame'],21)
        self.assertEqual(sum(row['stages'].values()),40)
        for key,value in [(0,1),(1,9),(4,19),(8,None),(8,15),(13,51),(13,20)]:
            old=t[2][key]
            t[2][key]=value
            with self.assertRaises(ValueError):
                list(sound_stages.read_rows(samples))
            t[2][key]=old
        t[0][4]=12
        self.assertEqual(sound_stages.unpack(t[0])[1]['toWorker'],-1)
        t[0][3]=800
        with self.assertRaises(ValueError):
            sound_stages.unpack(t[0])
