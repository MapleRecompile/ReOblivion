import {test} from 'node:test';
import {strict as assert} from 'node:assert';
import {join} from 'node:path';
import {mkdtemp,readFile,readdir,rm,stat} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {hash,probeBase} from '../../tools/mod_probe_inputs.mjs';
import {masterPack,masterSession,verifyMaster} from '../../tools/mod_master_fixture.mjs';
import {vesselDemo} from '../../tools/mod_master_demo.mjs';

const image=process.env.REOBLIVION_IMAGE;
test('reject a mismatched record before emitting any master',async()=>{
  const rows=[];
  await assert.rejects(masterPack({async readAt(name,pos,n) {
    rows.push([name,pos,n]);
    return new Uint8Array(n);
  }}),{name:'AssertionError'});
  assert.deepEqual(rows,[['Data/Oblivion.esm',5986957,208]]);
});

test('Vessel has two masters and a single local reference, remapping is left to TES4',{skip:!image},async()=>{
  const reads=[];
  const {base}=await probeBase(image,{onRead:r=>reads.push(r)});
  const pack=await masterPack(base);
  assert.deepEqual(reads.sort((a,b)=>a.offset-b.offset),[
    [5986957,208],[25913542,122],[25947564,60]
  ].map(([offset,size])=>({name:'Data/Oblivion.esm',offset,size})));
  const vessel=pack.get('Vessel.esp');
  const cell=vessel.indexOf('CELL',vessel.indexOf('CELL')+4);
  assert.equal(vessel.readUInt32LE(cell+12),0x1fbb9);
  const ref=vessel.indexOf('REFR',cell);
  assert.equal(vessel.readUInt32LE(ref+12),0x1fc19);
  assert.equal(vessel.toString('ascii',ref+20,ref+24),'NAME');
  assert.equal(vessel.readUInt32LE(ref+26),0x1000800);
  for (const name of ['Copper.esm','Lapis.esm']) {
    const record=pack.get(name);
    assert.equal(record.readUInt32LE(8),1);
    assert.equal(record.readUInt32LE(91+12),0x01000800);
  }
  const before=hash(vessel);
  await assert.rejects(masterSession(base,pack,'missing'),/missing or disabled vessel.esp -> lapis.esm/);
  const a=await masterSession(base,pack,'linked');
  const b=await masterSession(base,pack,'shifted');
  const c=await masterSession(base,pack,'detached');
  const order=resolved=>resolved.lock.ordered.map(p=>p.name);
  assert.deepEqual(order(a),['Oblivion.esm','Lapis.esm','Vessel.esp']);
  assert.deepEqual(order(b),['Oblivion.esm','Copper.esm','Lapis.esm','Vessel.esp']);
  assert.deepEqual(order(c),['Oblivion.esm','Copper.esm','Lapis.esm']);
  assert.equal(b.lock.config.pluginsEarlyToLate[1],'Vessel.esp');
  assert.deepEqual(b.lock.ordered.at(-1).masters,['Oblivion.esm','Lapis.esm']);
  assert.equal(new Set([a,b,c].map(x=>x.saveKey)).size,3);
  assert.equal(a.lock.ordered.at(-1).sha256,before);
  assert.equal(b.lock.ordered.at(-1).sha256,before);
  assert.equal(hash(vessel),before);
});

test('explicit export builds an isolated selectable folder and refuses to overwrite it',{skip:!image},async()=>{
  const folder=await mkdtemp(join(tmpdir(),'vessel-test-'));
  try {
    const output=join(folder,'Vessel');
    const dry=await vesselDemo({image});
    assert.equal(dry.written,false);
    assert.deepEqual(await readdir(folder),[]);
    const result=await vesselDemo({image,output});
    assert.equal(result.written,true);
    assert.deepEqual(result.files,dry.files);
    await assert.rejects(vesselDemo({image,output}),{code:'EEXIST'});
    assert.deepEqual((await readdir(join(output,'Data'))).sort(),['Copper.esm','Lapis.esm','Vessel.esp']);
    for (const row of result.files) {
      const path=join(output,'Data',row.name);
      const data=await readFile(path);
      assert.equal(data.length,row.bytes);
      assert.equal(hash(data),row.sha256);
      assert.equal((await stat(path)).mtimeMs,Date.UTC(2020,0,1));
    }
  } finally {
    await rm(folder,{recursive:true,force:true});
  }
});

test('reordering masters keeps the same Lapis reference and disabling the patch restores Tan Cup',async()=>{
  const report=new URL('../../reports/tes4-1.0.228-cb6aa2fb/mod-masters.json',import.meta.url);
  const {game,wasmSha256,results}=JSON.parse(await readFile(report));
  assert.equal(game,'tes4-1.0.228-cb6aa2fb');
  assert.match(wasmSha256,/^[a-f0-9]{64}$/);
  assert.deepEqual(results.map(r=>r.mode),['linked','shifted','detached']);
  assert.deepEqual(results.map(verifyMaster),['Lapis Cup','Lapis Cup','Tan Cup']);
  const [linked,shifted,detached]=results;
  assert.deepEqual(shifted.requested,['Oblivion.esm','Vessel.esp','Copper.esm','Lapis.esm']);
  assert.equal(shifted.plugins.at(-1).sha256,linked.plugins.at(-1).sha256);
  assert.equal(shifted.plugins[2].sha256,linked.plugins[1].sha256);
  assert.deepEqual(shifted.plugins.slice(0,-1),detached.plugins);
  assert.equal(new Set(results.map(r=>r.fingerprint)).size,3);
  for (const change of [
    r=>r.pickup.form=0x01000800,
    r=>r.hud[0].text='Copper Cup',
    r=>r.inventory[0].text='Copper Cup',
    r=>r.localReference=0x02000800,
    r=>r.plugins.splice(1,1)
  ]) {
    const row=structuredClone(shifted);
    change(row);
    assert.throws(()=>verifyMaster(row));
  }
});
