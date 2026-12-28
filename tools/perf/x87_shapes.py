"""Read-only static screening for balanced x87 fragments, never a rewrite rule."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha
from tools.perf.walk_cpu import graph

# Only recognize simple addresses. Each operation is one complete generated
# statement or a sequence with all its temporary reads in the same pattern.
ADDR=r'(?:0x[\da-f]+u|c->r\[[0-7]\]|\(c->r\[[0-7]\] \+ 0x[\da-f]+u\))'
ST=r'ST\(c, [0-7]\)'
PAIR=rf'const uint32_t left_ = rd32\({ADDR}\); fpush\(c, \(double\)std::bit_cast<float>\(left_\)\); const uint32_t right_ = rd32\({ADDR}\); fset\(c, 0, reob_x87_binary<(?:true|false)>\(c, left_, right_\)\);'
OPS=[
    ('pair',PAIR),
    ('push',rf'fpush\(c, \(double\)rdf32\({ADDR}\)\);'),
    ('arith',rf'double v_ = \(double\)rdf32\({ADDR}\); fset\(c, [0-7], fx87\(c, {ST} [*+-] v_\)\);'),
    ('arith',rf'fset\(c, [0-7], fx87\(c, {ST} [*+-] {ST}\)\);'),
    ('store',rf'wrf32\({ADDR}, (?:fto_float|reob_x87_store)\(c, ST\(c, 0\)\)\);'),
    ('compare',rf'f(?:u)?com\(c, {ST}, (?:{ST}|\(double\)rdf32\({ADDR}\))\);'),
    ('drop',r'fdrop\(c\);'),
    ('move',rf'c->r\[[0-7]\] = rd32\({ADDR}\);')]
PATTERNS=[(op,re.compile(pattern)) for op,pattern in OPS]


def tokens(body):
    # Keep unknown statements, transfers and labels as hard barriers.
    parts=[]
    for line in re.sub(r'/\*.*?\*/','',body).splitlines():
        line=line.strip()
        if line not in ('','{','}'):
            parts.append(line.removeprefix('{ ').strip())
    pos=0
    text=' '.join(parts)
    while pos<len(text):
        for kind,pattern in PATTERNS:
            found=pattern.match(text,pos)
            if found:
                yield kind,found[0]
                pos=found.end()+1
                break
        else:
            yield 'barrier',''
            end=text.find(';',pos)
            if end<0:
                return
            pos=end+2


def slices(body):
    ops=list(tokens(body))
    i=0
    while i<len(ops):
        if ops[i][0] not in ('push','pair'):
            i+=1
            continue
        depth=peak=0
        for j in range(i,len(ops)):
            kind,line=ops[j]
            if kind=='barrier':
                break
            if kind in ('push','pair'):
                depth+=1
                peak=max(peak,depth)
                if depth>8:
                    break
            indices=re.findall(r'(?:ST|fset)\(c, (\d)',line)
            if any(int(n)>=depth for n in indices):
                break
            if kind=='drop':
                depth-=1
                if not depth:
                    yield ops[i:j+1],peak
                    i=j
                    break
        i+=1


def dot3(rows):
    # An exact subfamily. Two partial sums are rounded before their next use.
    if [k for k,_ in rows]!=['pair','pair','arith','drop','pair','arith','drop','store','drop']:
        return False
    return all('reob_x87_binary<true>' in rows[i][1] for i in (0,1,4)) and all(
        rows[i][1]=='fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));' for i in (2,5))


def describe(body):
    tags=len(re.findall(r'\b(?:fpush|fdrop|fset)\(',body))
    if not tags:
        return Counter()
    result=Counter(blocks=1,tagSites=tags)
    for rows,peak in slices(body):
        kinds=Counter(op for op,_ in rows)
        arith=kinds['arith']+kinds['pair']
        writes=kinds['store']
        shape='compare' if kinds['compare'] else 'mathStore' if arith and writes else 'other'
        if shape=='mathStore':
            shape='multi' if arith>=3 else 'scalar'
        sites=kinds['push']+kinds['drop']+kinds['pair']+arith
        result.update({shape:1,'slices':1,'covered':sites,'redundant':sites-peak,
                       'arithmetic':arith,'stores':writes})
        if dot3(rows):
            result['dot3']+=1
        if [op for op,_ in rows]==['pair','store','drop']:
            result['pairStore']+=1
        if [op for op,_ in rows]==['push','compare','drop']:
            result['loadCompare']+=1
        if kinds['move']:
            result['registerReload']+=1
        if any(k=='store' and any('rd' in s for _,s in rows[i+1:]) for i,(k,_) in enumerate(rows)):
            result['readAfterStore']+=1
        if any('reob_x87_' in line for _,line in rows):
            result['payloadHelper']+=1
    if result['slices']:
        result['matchedBlocks']=1
    return result


def collect(source,plan):
    manifest=json.loads((source/'manifest.json').read_bytes())
    require(plan['strategy']=='block-visits' and sha(source/'regions.cpp')==plan['regions'] and
            sha(source/'source-map.json')==plan['sourceMap'],'wrong visit plan')
    code=(source/'regions.cpp').read_text()
    bodies={int(k,16):v for k,v in re.findall(r'void hot_([0-9a-f]{8})\([^\n]*\) \{\n(.*?)\n\}',code,re.S)}
    original=set(bodies)
    require(original==set(int(x,16) for x in manifest['sceneRegions']),'wrong zone set')
    added=set(int(x,16) for x in plan['selection']['added'])
    units=defaultdict(list)
    for pc,row in graph(source,added).items():
        units[row['unit']].append((pc,row['line']-1))
    for name,items in units.items():
        raw=(source/name).read_bytes()
        require(hashlib.sha256(raw).hexdigest()==manifest['files'][name],'stale unit')
        lines=raw.decode().splitlines()
        for pc,i in items:
            require(f'void fn_{pc:08x}(' in lines[i],'wrong entry')
            bodies[pc]='\n'.join(lines[i+1:lines.index('}',i+1)])
    require(len(bodies)==plan['selection']['blocks'] and
            len({pc>>9 for pc in bodies})==plan['selection']['zones'],'incomplete expansion')
    return original,bodies


def analyze(source,plan,chrome):
    old,bodies=collect(source,plan)
    profiles=[chrome[rate][mode] for rate in ('100','173') for mode in ('cold','warm')]
    tops=[{int(row[0],16) for row in p['hot']['zone']['top'][:6]} for p in profiles]
    scores={pc:describe(body) for pc,body in bodies.items()}
    def group(pcs):
        counts=Counter()
        for pc in pcs:
            counts.update(scores[pc])
        return dict(entries=len(pcs),**counts)
    frequent={}
    for zone in sorted(set.intersection(*tops)):
        pcs={pc for pc in old if pc&~511==zone}
        frequent[hex(zone)]=group(pcs)
    added=set(bodies)-old
    cold=[{int(label,16):a+b for label,a,b in p['hot']['fn']['top']} for p in profiles]
    intersect=added.intersection(*cold)
    matched=[dict(pc=hex(pc),hits=[row[pc] for row in cold],**scores[pc]) for pc in sorted(intersect)]
    ranked=sorted((pc for pc in bodies if scores[pc]['redundant']),
                  key=lambda pc:(-scores[pc]['redundant'],pc))
    return dict(regions=plan['regions'],sourceMap=plan['sourceMap'],wide=group(old),
                added=group(added),expanded=group(set(bodies)),chromeCommonTopSix=frequent,
                sampleOrder=['100-cold','100-warm','173-cold','173-warm'],
                wasmSamples=[p['wasm'] for p in profiles],addedFromChromeTopTen=matched,
                dot3PCs=[hex(pc) for pc in ranked if scores[pc]['dot3']],
                topStatic=[dict(pc=hex(pc),**scores[pc]) for pc in ranked[:12]])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('reports',type=Path)
    args=cli.parse_args()
    def load(name):
        return json.loads((args.reports/name).read_bytes())
    print(json.dumps(analyze(args.source,load('walk-visits.json'),load('walk-chrome-cpu.json')),indent=2))
