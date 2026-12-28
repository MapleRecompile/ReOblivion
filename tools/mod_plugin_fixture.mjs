import {strict as assert} from 'node:assert';
import {testPlugin} from '../tests/host/test_plugin.mjs';
import {globalsFromGroup} from '../tests/host/form_records.mjs';

// Both ESPs reference master #0 and assign their new record the same local
// id. The game must resolve the owning slot without changing the input.
export function pluginFixture(label) {
  const values={Alpha:[7,123],Bravo:[13,456]}[label];
  assert.ok(Array.isArray(values));
  const bytes=Buffer.from(testPlugin({records:true}).bytes);
  const edid=bytes.indexOf('ReOblivionProbe');
  assert.ok(edid>0);
  bytes.write('ReOblivion'+label,edid,'ascii');
  let pos=0;
  for (const value of values) {
    pos=bytes.indexOf('FLTV',pos);
    assert.ok(pos>0);
    bytes.writeFloatLE(value,pos+6);
    pos+=10;
  }
  const records=globalsFromGroup(bytes.subarray(71));
  assert.deepEqual([...records.keys()],[0x14d24,0x1000800]);
  return {name:label+'.esp',id:label.toLowerCase(),bytes,records};
}

export function expectedGlobals(master,plugins) {
  assert.equal(master.size,66);
  assert.equal(master.get(0x14d24).valueBits,0);
  const result=new Map(master);
  for (const [index,{records}] of plugins.entries()) {
    result.set(0x14d24,records.get(0x14d24));
    const id=(index+1)*0x1000000+0x800;
    assert.ok(!result.has(id));
    result.set(id,records.get(0x1000800));
  }
  return result;
}
