// The game keeps its normal 64 KiB decoded page LRU. Only the I/O worker
// knows the release paths, content-addressed indexes and wire encoding.
import {openAssets} from './r2/assets.mjs';
import {openPageCache} from './r2/page_cache.mjs';
import {browserDecoder} from './r2/zstd.mjs';
import {audio} from './play-pacing.mjs';

export function packedPages(reader,version,{files,release},{
    decoder=()=>browserDecoder(async()=> (await import('/vendor/zstd.mjs')).default()),
    openCache=()=>openPageCache(undefined,{outdoor:true})}={}) {
  if (!/^[0-9a-f]{64}$/.test(version) || !Array.isArray(files) || !files.length ||
      !release || !/^[0-9a-f]{64}$/.test(release.catalog)) throw Error('invalid packed profile');
  const prefix='/asset/'+version+'/';
  let cache,opening,source;
  // The engine may fail or the worker may close before the first page.
  // Start only local work and handle optional storage failure immediately.
  function preparePageCache() {
    return cache??=Promise.resolve().then(openCache).catch(()=>null);
  }
  async function open() {
    const [pageCache,decodeZstd]=await Promise.all([preparePageCache(),decoder()]);
    const data=await openAssets({base:'/packs',catalog:release.catalog,catalogBytes:release.catalogBytes,
      session:reader.session,cacheBytes:8<<20,pageCache,cacheCatalog:true,decodeZstd});
    // The profile order is the page protocol's ID space. Catalog order
    // need not match. Validate the entire mount before serving the first ID.
    const entries=new Map(data.files.map(file=>[file.path,file]));
    if (entries.size!==files.length) throw Error('packed file count mismatch');
    for (const file of files) {
      const entry=entries.get(file.path);
      if (!entry || entry.bytes!==file.bytes || entry.sha256!==file.sha256 ||
          entry.fatTime!==file.fatTime) throw Error('packed file identity mismatch');
      entries.delete(file.path);
    }
    return source=data;
  }
  return {
    preparePageCache,
    session:reader.session,
    stats:()=>({...reader.stats(),packed:source?.stats()??{}}),
    flushPages:async()=>{if (opening) await (await opening).flush();},
    async readPage(url,bytes,path) {
      const parts=url.startsWith(prefix) && /^(0|[1-9]\d*)\/(0|[1-9]\d*)$/.exec(url.slice(prefix.length));
      const file=parts && files[parts[1]],offset=parts && Number(parts[2])*65536;
      if (!file || file.path!==path || !Number.isSafeInteger(offset) ||
          bytes!==Math.min(65536,file.bytes-offset) || bytes<1)
        throw Error('invalid packed page');
      opening??=open();
      return (await opening).readAt(path,offset,bytes,{priority:audio.test(path)?'blocking':'needed'});
    }
  };
}
