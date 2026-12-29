"""Produce a pinned release copy without changing any standard Wasm section."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf.bitmap_wrappers import BITMAP,LEAN_BITMAP
from tools.perf.cold_spike import COLD
from tools.perf.combined import COMBINED,LEAN_COMBINED,INLINE,LEAN_INLINE
from tools.perf.compose_cold import COMBINED_TRANSFORM, LEAN_COMBINED_TRANSFORM
from tools.perf.frontier import FRONTIER,LEAN_FRONTIER
from tools.perf.driver_sizes import sections,number
from tools.perf.play_compact import SCAN, ZERO_STOS, WATCH_PAIR, LEAN_WATCH_PAIR, scan_objects

COMPOSE_COLD='592384e193b13cbd4442f75072fded380772413f7bd671cdbf9e8488f4dbf20c'
COMPOSE_DRIVER='bc58bddc5880fa877acdf4d51a58dade838170f339bcff5c8d543e187c86c0c5'
LEAN_COMPOSE='6fcf1f2d509b08882c7b83c02405ca59eef0b6a7ac8c29b21455011567075072'
PAIRED_FLAGS='5cc5527df32318e91131a10d918f19ee88c42b7d69b81a673c0d2358fcec9a4c'
PAIRED_FLAGS_DRIVER='efb7f1220f7ea278ee1be901994b7f3d9debeb647c4643008627d119bed67f26'
LEAN_PAIRED_FLAGS='1e5fe5d0c44bd06cd1c5d829cdb02a81c9c267e648543fb2c643ac04673f5f72'
LOOKUP_CLEAR='6fe36c3bf2e5e52c950ad029455713a73e10a1ffecb9b7187cc848b2a6e8266a'
LOOKUP_DRIVER='4a3a5d879d7e894d4e837705ab7b03dd32a10f9b01cfc938baaab544a0e08bde'
LEAN_LOOKUP_CLEAR='98a1e12114fd7583e611e80c7ca99a537fa6f724db9940be41dabf613dcf54a4'
LEAN_COLD='76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822'
LEAN_ZERO_STOS='c27e4838ac534993221fb1a7a3459efbaa179958f37d9066b6574df5c209ce89'
LEAN='6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc'


def copy_release(data,dest):
    require(data[:8]==b'\0asm\1\0\0\0','invalid Wasm header')
    raw=memoryview(data)
    dest.write(raw[:8])
    cursor=8
    for kind,start,end in sections(data,8,len(data)):
        keep=True
        if kind==0:
            n,p=number(data,start,end)
            require(p+n<=end,'invalid custom name')
            name=data[p:p+n]
            keep=name not in (b'name',b'producers') and not name.startswith(b'.debug_')
        if keep:
            dest.write(raw[cursor:end])
        cursor=end


def strip_build(build,output):
    require(not output.exists() and not output.is_symlink(),'fresh lean output required')
    record=json.loads((build/'objects.json').read_bytes())
    base=record.get('wasm',{}).get('sha256')
    require(base in (SCAN,COLD,ZERO_STOS,LOOKUP_CLEAR,FRONTIER,WATCH_PAIR,BITMAP,COMBINED,INLINE,PAIRED_FLAGS,COMPOSE_COLD,COMBINED_TRANSFORM) and record.get('latePrefix') is True and 'postLink' not in record and
            record['wasm']==dict(path='oblivion.wasm',sha256=base),'expected pinned scan object record')
    if base in (PAIRED_FLAGS,COMPOSE_COLD):
        expected_driver=COMPOSE_DRIVER if base==COMPOSE_COLD else PAIRED_FLAGS_DRIVER
        from tools.perf.cold_spike import COLD_PREFIX
        drivers=[o['sha256'] for o in record['objects'] if o['source']=='driver.cpp']
        tails=[o['sha256'] for o in record['objects'] if o['source']=='prefix.cpp']
        require(drivers==[expected_driver] and tails==[COLD_PREFIX] and
                record['objects'][-1]['source']=='prefix.cpp', 'unexpected compose objects' if base==COMPOSE_COLD else 'unexpected paired flags objects')
    if base==COMBINED_TRANSFORM:
        scan_objects(record,combined_transform=True)
    if base in (COMBINED,INLINE):
        scan_objects(record,combined=True)
    if base==BITMAP:
        scan_objects(record,bitmap_wrappers=True)
    if base==WATCH_PAIR:
        scan_objects(record,watch_pair=True)
    if base==FRONTIER:
        scan_objects(record,frontier=True)
    if base==LOOKUP_CLEAR:
        drivers=[o['sha256'] for o in record['objects'] if o['source']=='driver.cpp']
        require(drivers==[LOOKUP_DRIVER],'unexpected lookup clear driver')
    if base==ZERO_STOS:
        scan_objects(record,zero_stos=True)
    data=(build/'oblivion.wasm').read_bytes()
    require(sha256(data).hexdigest()==base,'changed scan engine')
    output.parent.mkdir(exist_ok=True,parents=True)
    with TemporaryDirectory(dir=output.parent,prefix='.lean-') as tmp:
        stage=Path(tmp)/'candidate'
        stage.mkdir()
        wasm=stage/'oblivion.wasm'
        with wasm.open('xb') as f:
            copy_release(data,f)
        del data
        expected={COMBINED_TRANSFORM:LEAN_COMBINED_TRANSFORM,COMPOSE_COLD:LEAN_COMPOSE,ZERO_STOS:LEAN_ZERO_STOS, COLD:LEAN_COLD, LOOKUP_CLEAR:LEAN_LOOKUP_CLEAR,
                  FRONTIER:LEAN_FRONTIER,WATCH_PAIR:LEAN_WATCH_PAIR,BITMAP:LEAN_BITMAP,COMBINED:LEAN_COMBINED,
                  INLINE:LEAN_INLINE,PAIRED_FLAGS:LEAN_PAIRED_FLAGS}.get(base,LEAN)
        require(sha256(wasm.read_bytes()).hexdigest()==expected,'unexpected lean binary')
        record.update(postLink=dict(mode='lean',base=base))
        record['wasm']['sha256']=expected
        (stage/'objects.json').write_text(json.dumps(record,sort_keys=True,indent=2)+'\n')
        stage.rename(output)
    return record


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    print(json.dumps(strip_build(args.build,args.output)['wasm']))
