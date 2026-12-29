"""Compare linked run, dispatch and named zone bodies in import-free engines.

Body bytes include local declarations and the final end, not the size LEB.
Equality means identical linked bytes, including any relocated operands.
In this build order, driver.cpp precedes initializers.cpp. Also report
named helpers before reob_initialize separately from the run/zone totals.
"""
import argparse
import json
import mmap
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.perf.spike_subset import uleb


ZONE=re.compile(rb'((?:[a-z0-9_]+_)?zone|hot)_([0-9a-f]{8})(?:\(|$)')


def number(data,pos,end):
    try:
        value,pos=uleb(data,pos)
    except IndexError as error:
        raise ValueError('truncated Wasm length') from error
    require(pos<=end and value<=0xffffffff,'invalid Wasm length')
    return value,pos


def sections(data,pos,end):
    while pos<end:
        kind=data[pos]
        size,start=number(data,pos+1,end)
        pos=start+size
        require(pos<=end,'truncated Wasm section')
        yield kind,start,pos


def names(data,start,end):
    count,p=number(data,start,end)
    selected={}
    prefix={}
    before_init=True
    previous=-1
    for _ in range(count):
        index,p=number(data,p,end)
        length,p=number(data,p,end)
        require(index>previous and p+length<=end,'invalid function names')
        previous=index
        if data[p:p+3]!=b'fn_':
            name=data[p:p+length]
            if name in (b'run',b'run_prefix') or name.startswith(b'dispatch('):
                selected[index]=name.split(b'(')[0].decode()
            elif match:=ZONE.match(name):
                selected[index]=(match[1]+b'_'+match[2]).decode()
            elif name==b'reob_initialize':
                selected.update(prefix)
                before_init=False
            elif before_init:
                prefix[index]='driver.'+name.decode()
        p+=length
    require(p==end,'trailing function names')
    return selected,previous


def inspect(data):
    require(data[:8]==b'\0asm\1\0\0\0','invalid Wasm header')
    code=labels=None
    for kind,start,end in sections(data,8,len(data)):
        require(kind!=2,'expected import-free engine')
        if kind==10:
            require(code is None,'duplicate code')
            code=start,end
        if kind!=0:
            continue
        length,p=number(data,start,end)
        require(p+length<=end,'invalid custom section')
        if data[p:p+length]!=b'name':
            continue
        for part,a,b in sections(data,p+length,end):
            if part==1:
                require(labels is None,'duplicate function names')
                labels,last=names(data,a,b)
    require(code and labels,'missing code or hot function names')
    start,end=code
    count,p=number(data,start,end)
    require(last<count,'function index outside code')
    bodies={}
    total=0
    for index in range(count):
        size,p=number(data,p,end)
        require(size and p+size<=end,'invalid body length')
        if index in labels:
            label=labels[index]
            require(label not in bodies,'ambiguous function '+label)
            bodies[label]=data[p:p+size]
        p+=size
        total+=size
    require(p==end and 'run' in bodies,'missing run or malformed code')
    return dict(wasmBytes=len(data),codeSectionBytes=end-start,bodyBytes=total,functions=count),bodies


def read(path):
    if path.is_dir():
        path=path/'oblivion.wasm'
    with path.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as data:
        return inspect(data)


def summary(old,new,keys):
    a=keys & old.keys()
    b=keys & new.keys()
    common=a & b
    unchanged={k for k in common if old[k]==new[k]}
    before=sum(len(old[k]) for k in a)
    after=sum(len(new[k]) for k in b)
    return dict(before=len(a),after=len(b),beforeBytes=before,afterBytes=after,deltaBytes=after-before,
                identical=len(unchanged),identicalBytes=sum(len(old[k]) for k in unchanged),
                changed=len(common-unchanged),
                sameSizeChanged=sum(len(old[k])==len(new[k]) for k in common-unchanged),
                added=len(b-a),addedBytes=sum(len(new[k]) for k in b-a),
                removed=len(a-b),removedBytes=sum(len(old[k]) for k in a-b))


def compare(old,new,details=False):
    groups={}
    for name in old.keys()|new.keys():
        family=name.rsplit('_',1)[0] if ZONE.match(name.encode()) else name
        if name.startswith('driver.'):
            family='helpers'
        groups.setdefault(family,set()).add(name)
    result={k:summary(old,new,groups[k]) for k in sorted(groups)}
    keys=old.keys()|new.keys()
    result['hot']=summary(old,new,keys-groups.get('helpers',set()))
    result['total']=summary(old,new,keys)
    result['addedNames']=sorted(new.keys()-old.keys())
    result['removedNames']=sorted(old.keys()-new.keys())
    if details:
        result['functions']={name:dict(before=len(old.get(name,b'')),after=len(new.get(name,b'')),
                                       identical=old.get(name)==new.get(name))
                             for name in sorted(old.keys()|new.keys())}
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('baseline',type=Path)
    cli.add_argument('candidates',type=Path,nargs='+')
    cli.add_argument('--details',action='store_true',help='include each named function')
    args=cli.parse_args()
    base,old=read(args.baseline)
    reports={}
    for path in args.candidates:
        meta,new=read(path)
        reports[str(path)]={**meta,'bodyDeltaBytes':meta['bodyBytes']-base['bodyBytes'],
                            'selected':compare(old,new,args.details)}
    print(json.dumps(dict(baseline=dict(path=str(args.baseline),**base),candidates=reports),indent=2))
