import assert from 'node:assert/strict';
import {mkdtemp,readdir,rm} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import test from 'node:test';
import {openProbe} from '../../tools/save_probe.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';

test('readback cannot create a missing probe or commit a new generation',async t=>{
  const dir=await mkdtemp(join(tmpdir(),'reoblivion-readback-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const plan={ordered:[{key:'oblivion.esm',provider:'base'}]};
  await assert.rejects(openProbe(dir,plan,{readOnly:true}));
  assert.deepEqual(await readdir(dir),[]);
  const path=saveDir+'\\autosave.ess';
  const bytes=new TextEncoder().encode('TES4SAVEGAME1');
  const initial=await openProbe(dir,plan);
  try {
    const h=initial.saves.create(path);
    h.write(0,bytes);
    await h.prepare();
    h.close();
  } finally {initial.close();}
  const restored=await openProbe(dir,plan,{readOnly:true});
  try {
    assert.deepEqual(restored.saves.read(path),bytes);
    const h=restored.saves.create(path);
    h.write(0,new TextEncoder().encode('TES4SAVEGAME2'));
    await assert.rejects(h.prepare(),/readonly/i);
    h.abort();
    assert.deepEqual(restored.summary(),{before:[1],after:[1],recovered:0});
    assert.deepEqual(restored.saves.read(path),bytes);
  } finally {restored.close();}
});
