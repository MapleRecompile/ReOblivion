import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf import sound_timing as trial, sound_stages, sound_reads


class SoundStages(unittest.TestCase):
    def test_instrumented_range_and_local_hit(self):
        names = [trial.path_resume.SOAK, sound_reads.ASSETS,
                 *['/web/'+n+'.mjs' for n in trial.ROUTES],
                 *['/web/'+n+'.mjs' for n in ('play-pacing','r2/pacing','r2/page_cache','r2/zstd')]]
        routes = {name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in names}
        sound_reads.instrument(routes)
        trial.instrument(routes)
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
