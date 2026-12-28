"""Package the exact linked Wasm apart from assets, comparing 256 KiB and 1 MiB."""
import argparse
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.core_loader import PROFILE, ROOT
from tools.pack.assets import OBJECT, put, decode, encode, checked

SIZES=(256<<10,1<<20)


def block_size(length):
    # Bound the compact JSON before writing any packs. A chunk row with
    # two SHA-256 hex strings fits 148 bytes including its comma. At a
    # boundary each nonfinal object contains > OBJECT - size bytes.
    for size in SIZES:
        blocks=(length+size-1)//size
        objects=1+length//(OBJECT-size)
        if 256+148*blocks+96*objects<=65536:
            return size
    raise ValueError('engine index exceeds bootstrap limit')


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pack(wasm,root,size):
    if size not in SIZES:
        raise ValueError('unsupported chunk size')
    meta=dict(schema=1,blockBytes=size,objects=[],bytes=0)
    total=hashlib.sha256()
    rows=[]
    buf=bytearray()
    def flush():
        if rows:
            key=put(root,'engine','.pack',buf)
            meta['objects'].append([key,len(buf),rows.copy()])
            rows.clear()
            buf.clear()
    with wasm.open('rb') as stream:
        if stream.read(8)!=b'\0asm\x01\0\0\0':
            raise ValueError('expected Wasm v1')
        stream.seek(0)
        while raw:=stream.read(size):
            total.update(raw)
            meta['bytes']+=len(raw)
            codec,stored=encode(raw,level=8)
            if len(buf)+len(stored)>OBJECT:
                flush()
            rows.append([len(stored),codec,digest(stored),digest(raw)])
            buf.extend(stored)
    flush()
    meta['sha256']=total.hexdigest()
    data=json.dumps(meta,separators=(',',':'),sort_keys=True).encode()
    if len(data)>65536:
        raise ValueError('engine index exceeds bootstrap limit')
    return put(root,'catalog','.json',data),len(data)


def verify(wasm,root,index,length):
    meta=json.loads(checked(root/'catalog'/(index+'.json'),index,length))
    pos=encoded=blocks=0
    total=hashlib.sha256()
    with wasm.open('rb') as source:
        for key,size,rows in meta['objects']:
            if not 0<size<=OBJECT:
                raise ValueError('invalid object size')
            data=checked(root/'engine'/(key+'.pack'),key,size)
            offset=0
            for n,codec,h,raw_hash in rows:
                raw=min(meta['blockBytes'],meta['bytes']-pos)
                stored=data[offset:offset+n]
                if not 0<n<=raw or codec not in (0,1) or digest(stored)!=h:
                    raise ValueError('encoded chunk mismatch')
                payload=decode(stored,codec,raw)
                if len(payload)!=raw or digest(payload)!=raw_hash or payload!=source.read(raw):
                    raise ValueError('decoded chunk mismatch')
                total.update(payload)
                pos+=raw
                offset+=n
                blocks+=1
            if offset!=size:
                raise ValueError('trailing data')
            encoded+=size
        if source.read(1) or pos!=meta['bytes'] or total.hexdigest()!=meta['sha256']:
            raise ValueError('engine digest mismatch')
    return dict(wasmSha256=meta['sha256'],wasmBytes=pos,encodedBytes=encoded,blocks=blocks,
                blockBytes=meta['blockBytes'],objects=len(meta['objects']),catalog=index,catalogBytes=length)


def build(wasm,root,size=None):
    if size is None:
        size=block_size(wasm.stat().st_size)
    root.mkdir(parents=True,exist_ok=False)
    return verify(wasm,root,*pack(wasm,root,size))


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--wasm',type=Path,default=ROOT/'build/web/oblivion.wasm')
    cli.add_argument('--output',type=Path)
    cli.add_argument('--kib',type=int,choices=[256,1024],help="force chunk size instead of choosing by index budget")
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    if args.output:
        print(json.dumps(build(args.wasm,args.output,args.kib<<10 if args.kib else None),sort_keys=True))
        return
    results=[]
    minimum=block_size(args.wasm.stat().st_size)
    for size in SIZES:
        if size<minimum:
            continue
        with TemporaryDirectory() as tmp:
            first=build(args.wasm,Path(tmp)/'a',size)
            if first!=build(args.wasm,Path(tmp)/'b',size):
                raise ValueError('non-deterministic build')
            results.append(first)
    output=json.dumps(results,indent=2,sort_keys=True)
    if args.report:
        (ROOT/'reports'/PROFILE/'engine-packs.json').write_text(output+'\n')
    print(output)


if __name__=='__main__':
    main()
