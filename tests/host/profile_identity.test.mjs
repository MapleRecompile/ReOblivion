import assert from 'node:assert/strict';
import test from 'node:test';
import {mkdtemp,open,rm} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {setTimeout as wait} from 'node:timers/promises';
import {checkImageIdentity} from '../../tools/profile_source.mjs';

test('a same-inode rewrite and restored mtime invalidate a mounted page namespace',async t=>{
  const dir=await mkdtemp(join(tmpdir(),'reob-image-identity-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const file=await open(join(dir,'sample'),'wx+');
  try {
    const identity=async()=>{
      const {dev,ino,size,mtimeNs,ctimeNs}=await file.stat({bigint:true});
      return [dev,ino,size,mtimeNs,ctimeNs].map(String);
    };
    const stamp=new Date(1600000000000);
    await file.write(Buffer.from('abcd'));
    await file.utimes(stamp,stamp);
    const original=await identity();
    await checkImageIdentity(file,original);
    await wait(20);
    await file.write(Buffer.from('dcba'),0,4,0);
    await file.utimes(stamp,stamp);
    const changed=await identity();
    assert.deepEqual(changed.slice(0,4),original.slice(0,4));
    assert.notEqual(changed[4],original[4]);
    await assert.rejects(checkImageIdentity(file,original),/changed since mount/);
    await checkImageIdentity(file,changed);
  } finally {await file.close();}
});
