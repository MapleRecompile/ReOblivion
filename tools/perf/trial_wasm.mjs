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

// Reviewed 64-entry builds with the same three bounded REP blocks.
export const fixedTrials=Object.freeze({
  global:'0c988509ed96bc0b537af3b123815f9243ef94a8cf5effc79fb9364c78dba5ae',
  scoped:'ffbaf5faa4f75d93a08b80705de4a3c04e6b7e3122d3d984acd638b5c24df88b',
});
