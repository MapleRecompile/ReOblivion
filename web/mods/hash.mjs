import {sha256} from '/vendor/sha2.js';
import {bytesToHex} from '/vendor/utils.js';

// Same incremental implementation used for the streamed engine.
export function createHash() {
  const hash=sha256.create();
  return {update:bytes=>hash.update(bytes),digest:()=>bytesToHex(hash.digest())};
}
