import json
import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf import path_lock_sources, sound_windows as trial


class SoundWindows(unittest.TestCase):
    def test_read_retry_slices_and_resident_hits(self):
        soak = (ROOT/trial.SOAK[1:]).read_text().replace('  const samples=[];',
            '  const samples=[];\n  const locks=[];\n  let lastLocks=0;').replace(
                '    frame++;', '    frame++;\n        lastLocks=totalLocks;').replace(
                'return {frame,cell,stage,', 'return {frame,cell,stage,lockHits:rt.lockCount(),')
        routes = {trial.FILES: ('js', (ROOT/trial.FILES[1:]).read_bytes),
                  trial.SOAK: ('js', lambda: soak.encode())}
        path_lock_sources.instrument(routes)
        trial.instrument(routes)
        subprocess.run(['node','--input-type=module','--check'],check=True,
                       input=routes[trial.SOAK][1]())
        code = routes[trial.FILES][1]().decode()+r"""
import assert from 'node:assert/strict';
import {mountReadOnly} from './readonly.mjs';
const page=65536, guest=new Uint8Array(10*page), path='Data/Oblivion - Sounds.bsa';
const samples=[{frame:0,soundWindows:takeSoundWindows(()=>1)}];
for (const soundWindow of [true,false]) {
  const log=[];
  const source={files:[{path,bytes:9*page}],
    readCachedAt(name,pos,n){if(n===4)return new Uint8Array(n);},
    async readAt(name,pos,n){log.push([pos,n]);return new Uint8Array(n);}};
  const mount=mountReadOnly([{id:'base',source}],1);
  const {call}=readFiles(guest,{mount,cachedReads:true,soundWindow});
  guest.set(Buffer.from('DATA\\OBLIVION - SOUNDS.BSA\0'),page);
  const h=call('CreateFileA',[page,0x80000000,3,0,3,128,0]).eax;
  assert.equal(call('SetFilePointer',[h,1,0,0]).eax,1);
  for (const n of [5*page,4,2*page,2*page]) {
    const read=()=>call('ReadFile',[h,70000,n,66000,0],1);
    const result=read();
    if (result.ready) {
      assert.equal(read().ready,result.ready);
      await result.ready;
      assert.equal(read().eax,1);
    } else assert.equal(result.eax,1);
  }
  const soundWindows=takeSoundWindows(()=>2);
  assert.deepEqual(soundWindows.flatMap(row=>row[5]),log);
  samples.push({frame:samples.length,soundWindows});
}
console.log(JSON.stringify(samples));
"""
        samples = json.loads(subprocess.check_output(['node','--input-type=module'],
                            cwd=ROOT/'web/vfs',input=code.encode()))
        summary = trial.summarize(samples)['soak']
        self.assertEqual(summary, dict(calls=8,enabled=4,requestedBytes=18*65536+8,
            bytes=18*65536-2,aligned=0,exact128KiB=2,large=2,slices=9,resident=2,empty=0,
            asynchronous=6,oldWindows=10,newWindows=8,fewer=2))
        samples[1]['soundWindows'][0][-1][1][0] += 1
        with self.assertRaisesRegex(ValueError,'invalid sound slice'):
            trial.summarize(samples)
