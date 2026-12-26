import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestLogs} from '../../web/vfs/logs.mjs';

test('diagnostic cleanup is local to one process and cannot touch any other path',()=>{
  const bytes=new Uint8Array(0x11000);
  const seed=[['Warnings.txt',Uint8Array.of(9)]];
  const a=guestLogs(bytes,seed), b=guestLogs(bytes,seed);
  function remove(path,host=a) {
    bytes.set(new TextEncoder().encode(path+'\0'),65536);
    return host.call('DeleteFileA',[65536]);
  }
  for (const path of ['../Warnings.txt','C:\\Warnings.txt','Data\\Oblivion.esm','save.ess','a.txt'])
    assert.ok(remove(path).pending);
  assert.equal(remove('warnings.TXT').eax,1);
  assert.deepEqual(remove('Warnings.txt'),{eax:0,error:2});
  assert.equal(remove('Warnings.txt',b).eax,1);
  assert.equal(seed[0][1][0],9);
  assert.equal(remove('ProgramFlow.txt').error,2);
  assert.equal(remove('ProgrammerOutput.txt').error,2);
  assert.equal(remove('x'.repeat(260)).error,123);
  assert.throws(()=>guestLogs(bytes,[['../Warnings.txt',new Uint8Array()]]));
});
