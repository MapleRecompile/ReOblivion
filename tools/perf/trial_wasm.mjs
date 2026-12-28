import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

export async function load(dir) {
  const binary=await readFile(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(binary).digest('hex');
  assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  return {hash,w};
}
