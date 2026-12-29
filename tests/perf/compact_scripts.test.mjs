import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdir,mkdtemp,realpath,rm,writeFile} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {compactScripts} from '../../tools/perf/compact_scripts.mjs';
import {leanEngine,scanEngine,coldEngine,coldLeanEngine,zeroEngine,zeroLeanEngine,planeEngine}
  from '../../tools/perf/reference_build.mjs';

test('full and lean cold and zero STOS builds share verified batch and optional critical routes',async t=>{
  const root=await mkdtemp(join(await realpath(tmpdir()),'lean-scripts-'));
  t.after(()=>rm(root,{recursive:true,force:true}));
  const session='.compact-play-0123abcd',folder=join(root,'build',session);
  await mkdir(folder,{recursive:true});
  for (const lock of [false,true]) {
    const bundle={runtime:'rt',locals:'locals',startup:'start'};
    if (lock) bundle.critical='cached';
    const bytes=JSON.stringify(bundle);
    await writeFile(join(folder,'scalar-scripts.json'),bytes);
    const key=session+':'+createHash('sha256').update(bytes).digest('hex');
    const scripts=(sha,batch='1',cache=lock)=>compactScripts(root,key,sha,batch,cache);
    const routes=await scripts(scanEngine);
    assert.equal(routes.size,lock?4:3);
    assert.equal(routes.get('/web/host/critical.mjs')?.toString(),bundle.critical);
    for (const engine of [leanEngine,coldEngine,coldLeanEngine,zeroEngine,zeroLeanEngine]) {
      assert.deepEqual(await scripts(engine),routes);
      await assert.rejects(scripts(engine,'0'),/compact dispatch/);
      await assert.rejects(scripts(engine,'1',!lock),/lock cache bundle mismatch/);
      await assert.rejects(scripts(engine,'1','1'),/scan engine/);
      await assert.rejects(scripts(engine.toUpperCase()),/scan engine|compact dispatch/);
    }
    if (lock) await assert.rejects(scripts(planeEngine),/scan engine/);
  }
});
