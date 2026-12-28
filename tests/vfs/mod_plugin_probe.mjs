import {strict as assert} from 'node:assert';
import {test} from 'node:test';
import {pluginFixture,expectedGlobals} from '../../tools/mod_plugin_fixture.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {readHeader} from '../../web/vfs/plugins.mjs';

const value=row=>new Float32Array(Uint32Array.of(row.valueBits).buffer)[0];
test('two generated ESPs declare the same master and distinct values and EDIDs',async()=>{
  const a=pluginFixture('Alpha'),b=pluginFixture('Bravo');
  for (const [p,grace,probe] of [[a,7,123],[b,13,456]]) {
    const source={files:[{path:'Data/'+p.name,bytes:p.bytes.length}],
      async readAt(path,start,size){return p.bytes.slice(start,start+size);}};
    const {masters,master}=await readHeader(mountReadOnly([{id:'fixture',source}],1),p.name);
    assert.equal(master,false);
    assert.deepEqual(masters,['Oblivion.esm']);
    assert.equal(value(p.records.get(0x14d24)),grace);
    assert.equal(value(p.records.get(0x1000800)),probe);
    assert.equal(p.records.get(0x1000800).name.toString(),'ReOblivion'+p.name.slice(0,-4));
  }
});

test('expected list remaps duplicate local slots in plugin order and does not mutate fixtures',()=>{
  const master=new Map(Array.from({length:65},(_,i)=>[100+i,{valueBits:0}]));
  master.set(0x14d24,{valueBits:0});
  const a=pluginFixture('Alpha'),b=pluginFixture('Bravo');
  const forward=expectedGlobals(master,[a,b]),reverse=expectedGlobals(master,[b,a]);
  assert.deepEqual([0x14d24,0x1000800,0x2000800].map(id=>value(forward.get(id))),[13,123,456]);
  assert.deepEqual([0x14d24,0x1000800,0x2000800].map(id=>value(reverse.get(id))),[7,456,123]);
  assert.equal(expectedGlobals(master,[a]).size,67);
  assert.equal(expectedGlobals(master,[]).size,66);
  assert.equal(value(master.get(0x14d24)),0);
  assert.equal(a.records.has(0x2000800),false);
  assert.equal(b.records.has(0x2000800),false);
});

test('guest menu evidence distinguishes discovery from activation and checks remapped records',async()=>{
  const {readFile}=await import('node:fs/promises');
  const {hash}=await import('../../tools/mod_probe_inputs.mjs');
  const path=new URL('../../reports/tes4-1.0.228-cb6aa2fb/mod-plugins.json',import.meta.url);
  const {game,wasmSha256,results}=JSON.parse(await readFile(path));
  assert.equal(game,'tes4-1.0.228-cb6aa2fb');
  assert.match(wasmSha256,/^[0-9a-f]{64}$/);
  const a=pluginFixture('Alpha'),b=pluginFixture('Bravo');
  const expected={base:[],single:[a],forward:[a,b],reverse:[b,a],rollback:[a],disabled:[]};
  assert.deepEqual(results.map(r=>r.mode),Object.keys(expected));
  for (const row of results) {
    const enabled=expected[row.mode];
    assert.deepEqual(row.controls,[2,3,4,5,6,7,8]);
    assert.ok(row.presents>0 && row.polls>row.presents);
    assert.equal(row.masterGlobals,66);
    assert.equal(row.loadedGlobals,66+enabled.length);
    assert.equal(row.plugins[0].name,'Oblivion.esm');
    assert.deepEqual(row.plugins.slice(1).map(p=>[p.name,p.sha256]),enabled.map(p=>[p.name,hash(p.bytes)]));
    assert.deepEqual(row.packagesLowToHigh,row.mode==='base'?[]:['alpha','bravo']);
    assert.deepEqual(row.pluginReads,row.mode==='base'?[]:[a,b].map(p=>['Data/'+p.name,0,p.bytes.length]));
    const find=id=>row.chosen.find(f=>f.id===id);
    assert.equal(row.chosen.length,enabled.length+1);
    assert.equal(find('0x00014d24').value,enabled.length?value(enabled.at(-1).records.get(0x14d24)):0);
    for (const [index,p] of enabled.entries()) {
      const local=p.records.get(0x1000800),id='0x0'+(index+1)+'000800';
      assert.deepEqual(find(id),{id,name:local.name.toString(),value:value(local)});
    }
  }
  const [base,single,forward,reverse,rollback,disabled]=results;
  assert.equal(single.fingerprint,rollback.fingerprint);
  assert.notEqual(forward.fingerprint,reverse.fingerprint);
  assert.notEqual(base.fingerprint,disabled.fingerprint);
});
