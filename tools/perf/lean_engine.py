"""Produce a pinned release copy without changing any standard Wasm section."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf.cold_spike import COLD
from tools.perf.driver_sizes import sections,number
from tools.perf.play_compact import SCAN, ZERO_STOS, scan_objects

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
    require(base in (SCAN,COLD,ZERO_STOS) and record.get('latePrefix') is True and 'postLink' not in record and
            record['wasm']==dict(path='oblivion.wasm',sha256=base),'expected pinned scan object record')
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
        expected=LEAN_ZERO_STOS if base==ZERO_STOS else LEAN_COLD if base==COLD else LEAN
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
