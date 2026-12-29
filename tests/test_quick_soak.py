import base64
import hashlib
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.quick_soak import CONTEXT, ROOT, cache_dir, checked_wasm, load, order_summaries, seed, switch_order, validate_slots


KEY='1'*64


def fixture():
    rows=[]
    hashes={}
    for key,revision,modified in [('autosave',5,100),('quicksave',13,50)]:
        row=dict(key=key+'.ess',revision=revision)
        for kind,ext in [('latest','.ess'),('previous','.bak')]:
            blob=b'TES4SAVEGAME\x00\x7d'+(key+ext).encode()
            hashes[key+ext]=hashlib.sha256(blob).hexdigest()
            row[kind]=dict(leaf=row['key'],revision=revision-(ext=='.bak'),context=CONTEXT,
                           bytes=base64.b64encode(blob).decode(),size=len(blob),
                           modifiedMs=modified,sha256=hashes[key+ext])
        row['latest']['backupLeaf']=key+'.bak'
        rows.append(row)
    return rows,hashes


class QuickSoak(unittest.TestCase):
    def test_requires_autosave_and_both_generations(self):
        rows,hashes=fixture()
        self.assertEqual(validate_slots(json.dumps(rows),hashes).keys(),hashes.keys())
        for key,value in [('modifiedMs',49),('context','other'),('leaf','old.ess'),('backupLeaf','other.bak'),
                          ('revision',4),('bytes','dGVzdA=='),('size',200),('sha256','0'*64)]:
            rows,hashes=fixture()
            rows[0]['latest'][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                validate_slots(json.dumps(rows),hashes)
        rows,hashes=fixture()
        rows[1]['previous']['sha256']='0'*64
        with self.assertRaises(ValueError):
            validate_slots(json.dumps(rows),hashes)
        with self.assertRaises(ValueError):
            validate_slots(json.dumps(rows[:1]),hashes)

    def test_internally_consistent_but_wrong_save_context_and_version(self):
        rows,hashes=fixture()
        for row in rows:
            for record in (row['latest'],row['previous']):
                record['context']='another plugin plan'
        with self.assertRaises(ValueError):
            validate_slots(json.dumps(rows),hashes)
        rows,hashes=fixture()
        record=rows[0]['latest']
        raw=base64.b64decode(record['bytes']).replace(b'\x00\x7d',b'\x00\x7c')
        record['sha256']=hashes['autosave.ess']=hashlib.sha256(raw).hexdigest()
        record['bytes']=base64.b64encode(raw).decode()
        with self.assertRaises(ValueError):
            validate_slots(json.dumps(rows),hashes)

    def test_read_only_cache_rejects_changes_and_redirection(self):
        with TemporaryDirectory() as tmp:
            root=Path(tmp).resolve()
            with self.assertRaises(ValueError):
                cache_dir('../other',root)
            with self.assertRaises(ValueError):
                load(KEY,root)
            path=cache_dir(KEY,root)
            path.mkdir(parents=True)
            rows,hashes=fixture()
            data=json.dumps(rows).encode()
            info=dict(gate=KEY,sha256=hashlib.sha256(data).hexdigest(),after=[5,13],
                      sizes=validate_slots(data,hashes),digests=hashes,
                      movement=dict(positions=[[47073.25,82958.09,294.2]]))
            (path/'metadata.json').write_text(json.dumps(info))
            slots=path/'slots.json'
            slots.write_bytes(data)
            self.assertEqual(load(KEY,root),(info,data))
            self.assertEqual(load(KEY,root),(info,data))
            slots.write_bytes(data+b' ')
            with self.assertRaises(ValueError):
                load(KEY,root)
            cache_dir('2'*64,root).symlink_to(path)
            with self.assertRaises(ValueError):
                load('2'*64,root)

    def test_route_keeps_fresh_only_import_and_original_continue(self):
        for batch,paired,reverse in [(False,False,False),(True,False,False),(False,True,False),
                                     (True,True,False),(True,True,True),(False,False,True)]:
            name='/tests/host/exterior_worker.mjs'
            routes={k:('text/javascript',(ROOT/k[1:]).read_bytes)
                    for k in (name,'/tests/host/exterior_soak.mjs','/web/host/startup.mjs')}
            routes['/profile']=('application/json',lambda:b'{"path":null}')
            seed(routes,30,batch,paired,reverse)
            profile=json.loads(routes['/profile'][1]())
            self.assertTrue(profile['restart'] and profile['frameIO'])
            self.assertEqual(profile.get('pairedSoak',False),paired or reverse)
            self.assertEqual(profile.get('reversePair',False),reverse)
            self.assertNotIn('path',profile)
            code=routes[name][1]()
            self.assertNotIn(b'if (restart) return openSaveStore',code)
            for term in [b'if (!restart || warm)',b"fetch('/checkpoint')",b'if (fresh) resolve();else reject(',
                         b'options:restart?{detour}',b'return openSaveStore(store,context)']:
                self.assertIn(term,code)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
            loop=routes['/tests/host/exterior_soak.mjs'][1]()
            self.assertIn(b'polls.next(i)' if batch else b'rt.poll(65536)',loop)
            self.assertIn(b'pair && pairedFrames(pair.driver,pair.w,pair.reverse)',loop)
            subprocess.run(['node','--input-type=module','--check'],input=loop,check=True)

    def test_paired_requires_exactly_one_prefix_and_compatible_dispatch(self):
        with TemporaryDirectory() as temp:
            root=Path(temp)
            base=root/'base'
            trial=root/'trial'
            def build(folder,extra):
                folder.mkdir(exist_ok=True)
                code=folder/'oblivion.wasm'
                code.write_bytes(b'test')
                manifest=dict(profile='tes4-1.0.228-cb6aa2fb',schema=1,
                    wasm=dict(sha256=hashlib.sha256(code.read_bytes()).hexdigest()),
                    objects=[dict(source=name,sha256=folder.name) for name in ['regions.cpp','driver.cpp',*extra]])
                (folder/'objects.json').write_text(json.dumps(manifest))
                return code
            build(base,[])
            with self.assertRaises(ValueError):
                checked_wasm(base,True,base)
            for extra in [[],['prefix.cpp','prefix.cpp'],['prefix.cpp','changed.cpp']]:
                build(trial,extra)
                with self.assertRaises(ValueError):
                    checked_wasm(trial,True,base)
            code=build(trial,['prefix.cpp'])
            self.assertEqual(checked_wasm(trial,True,base)[0],code)
            with self.assertRaises(ValueError):
                checked_wasm(trial,False,base)
            code.write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError,'stale Wasm'):
                checked_wasm(trial,True,base)

    def test_two_orders_follow_the_actual_kernel_on_window_boundaries(self):
        name='/tests/host/exterior_soak.mjs'
        routes={name:('text/javascript',(ROOT/name[1:]).read_bytes)}
        switch_order(routes)
        code=routes[name][1]().decode()
        code=code[code.index('export function pairedFrames'):].split('\n}',1)[0]+'\n}'
        script=code+"""
const w={run_prefix:()=>1,run:()=>2};
for (const reverse of [false,true]) {
  const driver={run:w.run};
  const test=pairedFrames(driver,w,reverse);
  for (let i=0;i<4;i++) {
    const sequence=[];
    for(let j=0;j<43;j++) {
      sequence.push(driver.run());
      test.record(sequence.at(-1),1,0,0);
    }
    console.log(JSON.stringify({paired:test.take(),waitMs:0,yieldMs:0,
      timing:{ms:sequence.reduce((a,b)=>a+b),intervals:sequence.length}}));
  }
  test.restore();
  if (driver.run!==w.run) throw Error('driver not restored');
}
"""
        lines=subprocess.check_output(['node','--input-type=module'],input=script,text=True).splitlines()
        for offset,reverse in [(0,False),(4,True)]:
            samples=[{},*map(json.loads,lines[offset:offset+4])]
            for summary in order_summaries(samples,reverse).values():
                self.assertEqual((summary['groups'],summary['medianSavedMs']),(2,-1))
            with self.assertRaises(ValueError):
                order_summaries(samples,not reverse)
            with self.assertRaises(ValueError):
                order_summaries(samples[:-1],reverse)


class SoakMemoryTests(unittest.TestCase):
    def test_async_sample_and_final_barrier(self):
        from concurrent.futures import ThreadPoolExecutor
        from threading import Event
        from unittest.mock import patch
        from tools.perf.quick_soak import SoakMemory
        entered, release = Event(), Event()

        def listing(*args, **kwargs):
            entered.set()
            if not release.wait(3):
                raise AssertionError('sample blocked the progress response')
            return '1 0 100\n9 1 50\n15 9 12\n16 1 10\n'

        with patch('tools.perf.quick_soak.subprocess.check_output', side_effect=listing), \
                ThreadPoolExecutor(max_workers=1) as pool:
            monitor = SoakMemory(pool, 1)
            monitor.request(0, 9)
            try:
                self.assertTrue(entered.wait(1))
                self.assertFalse(monitor.pending[0].done())
                for invalid in (0, -1, 2):
                    with self.assertRaisesRegex(ValueError, 'invalid RSS'):
                        monitor.request(invalid, 9)
            finally:
                release.set()
            monitor.request(1, 9)
            self.assertTrue(all(f.done() for f in monitor.pending.values()))
            rows = monitor.results()
        self.assertEqual(set(rows), {0, 1})
        for row in rows.values():
            self.assertEqual((row['processes'], row['rssKiB']), (2, 62))
            self.assertGreaterEqual(min(row['rssQueueMs'], row['rssSampleMs']), 0)

    def test_sample_error_cannot_be_counted_as_success(self):
        from concurrent.futures import ThreadPoolExecutor
        from unittest.mock import patch
        from tools.perf.quick_soak import SoakMemory
        with patch('tools.perf.quick_soak.subprocess.check_output', return_value='1 0 5\n'), \
                ThreadPoolExecutor(max_workers=1) as pool:
            monitor = SoakMemory(pool, 1)
            monitor.request(0, 9)
            with self.assertRaisesRegex(ValueError, 'Chrome process unavailable'):
                monitor.results()
            with self.assertRaisesRegex(ValueError, 'Chrome process unavailable'):
                monitor.request(1, 9)
