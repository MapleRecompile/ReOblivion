// Local N0 wire endpoint. Only the checked-in release and profile are trusted.
// Never interpret an HTTP request as a filesystem path.
import {createHash} from 'node:crypto';
import {constants} from 'node:fs';
import {open,realpath} from 'node:fs/promises';
import {join} from 'node:path';
import {isDeepStrictEqual} from 'node:util';

const groups=['shared','menu','esm','meshes','textures','sounds','voices','video','misc'];
const page=65536,shard=256,row=82;
const binary='application/octet-stream';
export const audioAsset=/\.(?:wav|mp3|lip)$|[\\/]oblivion - (?:sounds|voices[12])\.bsa$/i;
const digest=s=>typeof s==='string' && /^[0-9a-f]{64}$/.test(s);
function check(ok,reason) {
  if (!ok) throw Error('invalid N0 '+reason);
}

async function identity(file,size) {
  const st=await file.stat({bigint:true});
  check(st.isFile() && st.size===BigInt(size),'file size');
  return [st.dev,st.ino,st.mtimeNs,st.ctimeNs].join('/');
}

async function withFile(path,size,run) {
  check(await realpath(path)===path,'path');
  const file=await open(path,constants.O_RDONLY|constants.O_NOFOLLOW|constants.O_NONBLOCK);
  try {
    const id=await identity(file,size);
    const data=await run(file,id);
    check(await identity(file,size)===id,'file changed during read');
    return data;
  } finally {await file.close();}
}

async function readInto(file,offset,bytes) {
  for (let i=0;i<bytes.length;) {
    const {bytesRead}=await file.read(bytes,i,bytes.length-i,offset+i);
    check(bytesRead>0,'short read');
    i+=bytesRead;
  }
  return bytes;
}

async function manifest(path,size,hash) {
  return withFile(path,size,async file=>{
    const bytes=await readInto(file,0,Buffer.allocUnsafe(size));
    check(createHash('sha256').update(bytes).digest('hex')===hash,'manifest digest');
    return bytes;
  });
}

// Hash each referenced object on first use only. Concurrent initial ranges
// share that check. Reopening a replaced file requires restarting the server.
async function verifyObject(file,{hash,size}) {
  const h=createHash('sha256'),buf=Buffer.allocUnsafe(Math.min(size,1<<20));
  for (let pos=0;pos<size;pos+=buf.length)
    h.update(await readInto(file,pos,buf.subarray(0,size-pos)));
  check(h.digest('hex')===hash,'object digest');
}

function totals(map) {
  let bytes=0,maxBytes=0;
  for (const item of map.values()) {
    bytes+=item.size;
    maxBytes=Math.max(maxBytes,item.size);
  }
  return {count:map.size,bytes,maxBytes};
}

// Read every locked index before listening. N0 writes unique pages in first
// occurrence order within each object, with no gaps or trailing padding.
async function loadTables(root,files,release) {
  const {catalog,catalogBytes}=release;
  check(digest(catalog) && Number.isSafeInteger(catalogBytes) && catalogBytes>0 && catalogBytes<=page &&
    release.pageBytes===page && release.indexPages===shard,'release');
  const name='catalog/'+catalog+'.json';
  const bytes=await manifest(join(root,name),catalogBytes,catalog);
  const {files:entries,...header}=JSON.parse(bytes);
  const schema=release.schema??1;
  check([1,2,3].includes(schema) &&
    isDeepStrictEqual(header,{schema,groups,pageBytes:page,indexPages:shard}),'catalog');
  const locked=new Map(files.map(file=>[file.path.toLowerCase(),file]));
  check(Array.isArray(entries) && entries.length===release.files && entries.length===files.length &&
    files.length>0 && locked.size===files.length,'file count');
  const indexes=new Map(),objects=new Map(),unique=new Map();
  let pages=0,sourceBytes=0;
  const counts=[0,0,0,0,0];
  for (const {indexes:hashes,...meta} of entries) {
    const key=meta.path.toLowerCase();
    check(isDeepStrictEqual(meta,locked.get(key)) && meta.role==='playerAssets' && digest(meta.sha256) &&
      Number.isSafeInteger(meta.bytes) && meta.bytes>=0,'player file');
    locked.delete(key);
    const count=Math.ceil(meta.bytes/page),critical=audioAsset.test(meta.path);
    check(Array.isArray(hashes) && hashes.length===Math.ceil(count/shard) && hashes.every(digest),'indexes');
    pages+=count;
    sourceBytes+=meta.bytes;
    for (const [n,hash] of hashes.entries()) {
      const path='index/'+hash+'.bin',size=row*Math.min(shard,count-n*shard);
      let index=indexes.get('/packs/'+path);
      if (!index) {
        index={size,bytes:await manifest(join(root,path),size,hash)};
        indexes.set('/packs/'+path,index);
      }
      check(index.size===size,'index size');
      if (critical) index.critical=true;
      for (let p=0;p<size;p+=row) {
        const data=index.bytes.subarray(p,p+row);
        const id=data.toString('hex',0,32),obj=data.toString('hex',32,64);
        const total=data.readUInt32LE(64),offset=data.readUInt32LE(68);
        const stored=data.readUInt32LE(72),raw=data.readUInt32LE(76),group=groups[data[80]],codec=data[81];
        check(group && codec<=(group==='sounds'?[0,1,3,4][schema]:1) && raw===Math.min(page,meta.bytes-(n*shard+p/row)*page) &&
          stored>0 && (codec?stored<raw:stored===raw) && offset+stored<=total && total<=(16<<20),'descriptor');
        const path='assets/'+group+'/'+obj+'.pack';
        let pack=objects.get('/packs/'+path);
        if (!pack) {
          pack={path:join(root,path),size:total,hash:obj,used:0};
          objects.set('/packs/'+path,pack);
        }
        if (critical) pack.critical=true;
        const prev=unique.get(id);
        if (prev) check(prev.equals(data),'duplicate page');
        else {
          check(total===pack.size && offset===pack.used,'object layout');
          pack.used+=stored;
          unique.set(id,data);
          counts[codec]++;
        }
      }
    }
  }
  check(pages===release.pages && sourceBytes===release.sourceBytes && unique.size===release.uniquePages &&
    ['raw','zstd','delta1','delta2','rice'].every((name,i)=>counts[i]===(release.codecs[name]??0)) &&
    isDeepStrictEqual(totals(indexes),release.index) && isDeepStrictEqual(totals(objects),release.assets),'totals');
  for (const pack of objects.values()) {
    check(pack.used===pack.size,'object length');
    pack.id=await withFile(pack.path,pack.size,(_,id)=>id);
  }
  indexes.set('/packs/'+name,{bytes,type:'application/json'});
  return {indexes,objects};
}

export async function playPacks(directory,files,release) {
  check(typeof directory==='string' && directory.trim(),'directory');
  const {indexes,objects}=await loadTables(await realpath(directory),files,release);
  return {
    packed:{catalog:release.catalog,catalogBytes:release.catalogBytes},
    async read(path,range) {
      const index=indexes.get(path);
      if (index) {
        if (range!==undefined) return {error:416};
        return {bytes:index.bytes,type:index.type??binary,priority:index.critical?'blocking':'needed'};
      }
      const pack=objects.get(path);
      if (!pack) return {error:404};
      const match=typeof range==='string' && /^bytes=(0|[1-9]\d{0,7})-(0|[1-9]\d{0,7})$/.exec(range);
      const start=Number(match?.[1]),end=Number(match?.[2]);
      if (!match || end<start || end>=pack.size || end-start>=2*page)
        return {error:416,range:'bytes */'+pack.size};
      try {
        const bytes=await withFile(pack.path,pack.size,async (file,id)=>{
          check(id===pack.id,'object changed');
          pack.verified??=verifyObject(file,pack);
          await pack.verified;
          return readInto(file,start,Buffer.allocUnsafe(end-start+1));
        });
        return {bytes,type:binary,priority:pack.critical?'blocking':'needed',
          range:'bytes '+start+'-'+end+'/'+pack.size};
      } catch {return {error:409};}
    }
  };
}
