import assert from 'node:assert/strict';

export function storageFixture(expected='reoblivion-engine-v1') {
  const files=new Map();
  let failures=0;
  const directory={
    async *entries() { for (const name of files.keys()) yield [name,{kind:'file'}]; },
    async removeEntry(name) { files.delete(name); },
    async getFileHandle(name) {
      return {
        async getFile() { return new Blob([files.get(name)]); },
        async createWritable() {
          let pending;
          return {
            async write(data) { pending=data.slice(); },
            async close() {
              if (failures) { failures--; throw Error('quota'); }
              files.set(name,pending);
            },
            async abort() { pending=null; }
          };
        }
      };
    }
  };
  const storage={
    async estimate(){ return {usage:0,quota:2**30}; },
    async getDirectory(){ return {async getDirectoryHandle(name) {
      assert.equal(name,expected);
      return directory;
    }}; }
  };
  return {storage,files,fail(n){failures=n;}};
}
