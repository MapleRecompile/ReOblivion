"""Count compiled hot-zone state accesses on short differential paths.

Only instrument a temporary copy. Offsets come from the matching LLVM
disassembler; refuse other encodings instead of guessing instruction sizes.
"""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import sha


def leb(n):
    require(n>=0,'negative length')
    out=bytearray()
    while n>=128:
        out.append((n&127)|128)
        n>>=7
    out.append(n)
    return bytes(out)


def number(data,p):
    v=0
    for shift in range(0,35,7):
        b=data[p]
        p+=1
        v|=(b&127)<<shift
        if b<128:
            return v,p
    raise ValueError('bad wasm length')


def constant(n):
    raw=leb(n)
    if raw[-1]&64:
        raw=raw[:-1]+bytes([raw[-1]|128,0])
    return b'\x41'+raw


def record(opcode,offset=0):
    # Globals 1..5 are the address and typed store operand. 6 points at
    # a fresh page added by the Node test. No function indices change.
    address=b'\x23\x01'
    cursor=b'\x23\x06'
    put=b'\x36\x02'
    saved=restore=b''
    if opcode:
        types=[2,3,4,5,2,2,3,3,3]
        store=opcode>=0x36
        width=[4,8,4,8,1,1,2,2,1,1,2,2,4,4,4,8,4,8,1,2,1,2,4][opcode-0x28]
        if store:
            slot=types[opcode-0x36]
            saved=bytes([0x24,slot])
            restore=bytes([0x23,slot])
        saved+=b'\x24\x01'
        restore=address+restore
        effective=address+constant(offset)+b'\x6a'
        tag=width+(16 if store else 0)
    else:
        effective=constant(0)
        tag=0
    return (saved+cursor+b'\x04\x40'+cursor+effective+put+b'\x00'+cursor+constant(tag)+put+b'\x04'+
            cursor+constant(8)+b'\x6a\x24\x06\x0b'+restore)


def sites(path,data,tool,zones):
    current=None
    seen=set()
    with subprocess.Popen([tool,'-d','--no-show-raw-insn',path],stdout=subprocess.PIPE,text=True) as proc:
        try:
            for line in proc.stdout:
                if re.match(r'^[0-9a-f]+ <',line):
                    current=None
                    if seen==zones:
                        break
                    zone=re.search(r'<zone_([0-9a-f]{8})\(',line)
                    if zone:
                        current=int(zone[1],16)
                        require(current in zones and current not in seen,'unexpected zone')
                        seen.add(current)
                        entry=True
                    continue
                if current is None:
                    continue
                parts=line.split()
                if len(parts)<2 or not parts[0].endswith(':') or parts[0].startswith('#'):
                    continue
                pos=int(parts[0][:-1],16)
                code=data[pos]
                if entry:
                    yield pos,record(0)
                    entry=False
                if 0x28<=code<=0x3e:
                    require('load' in parts[1] or 'store' in parts[1],'opcode mismatch')
                    _,arg=number(data,pos+1)
                    offset,_=number(data,arg)
                    require(offset==int(parts[2].split(':')[0]) and offset<2**31,'memory offset mismatch')
                    yield pos,record(code,offset)
                elif parts[1] in ('call','memory.copy') or re.match(r'i\d+\.(div|rem)',parts[1]):
                    yield pos,record(0)
                else:
                    require(not re.search(r'load|store|call|memory\.|atomic|unreachable',parts[1]),'unknown barrier')
        finally:
            proc.terminate()
    require(seen==zones,'incomplete hot function list')


def rewrite(path,out,tool,zones):
    data=path.read_bytes()
    require(data[:8]==b'\0asm\x01\0\0\0','bad wasm header')
    patches=iter(sites(path,data,tool,zones))
    seen=set()
    with out.open('xb') as f:
        f.write(data[:8])
        start=8
        while start<len(data):
            section=data[start]
            size,p=number(data,start+1)
            end=p+size
            if section not in (6,7,10):
                require(section!=2,'expected no imports')
                f.write(data[start:end])
            else:
                seen.add(section)
                count,i=number(data,p)
                if section==6:
                    require(count==1,'unexpected global layout')
                    payload=leb(7)+data[i:end]
                    for typ,zero in [(127,b'\x41\0'),(127,b'\x41\0'),(126,b'\x42\0'),
                                     (125,b'\x43'+bytes(4)),(124,b'\x44'+bytes(8)),(127,b'\x41\0')]:
                        payload+=bytes([typ,1])+zero+b'\x0b'
                elif section==7:
                    payload=leb(count+1)+data[i:end]+b'\x0ctrace_cursor\x03\x06'
                else:
                    payload=bytearray(leb(count))
                    pos,addition=next(patches)
                    while i<end and pos<end:
                        length,body=number(data,i)
                        stop=body+length
                        if pos>=stop:
                            payload.extend(data[i:stop])
                        else:
                            block=bytearray()
                            while pos<stop:
                                require(body<=pos,'out-of-order patch')
                                block.extend(data[body:pos])
                                block.extend(addition)
                                body=pos
                                pos,addition=next(patches,(end,None))
                            block.extend(data[body:stop])
                            payload.extend(leb(len(block)))
                            payload.extend(block)
                        i=stop
                    require(addition is None,'unconsumed patches')
                    payload.extend(data[i:end])
                f.write(bytes([section])+leb(len(payload)))
                f.write(payload)
            start=end
    require(seen=={6,7,10},'missing wasm sections')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('build',type=Path)
    cli.add_argument('--objdump',default=shutil.which('llvm-objdump'))
    args=cli.parse_args()
    require(args.objdump,'provide --objdump from the Emscripten LLVM toolchain')
    m=json.loads((args.source/'manifest.json').read_text())
    wasm=args.build/'oblivion.wasm'
    require(sha(wasm)==json.loads((args.build/'objects.json').read_text())['wasm']['sha256'],'wrong wasm')
    with TemporaryDirectory() as temp:
        out=Path(temp)/'measured.wasm'
        rewrite(wasm,out,args.objdump,{int(pc,16)&~511 for pc in m['sceneRegions']})
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),wasm,out],check=True)
