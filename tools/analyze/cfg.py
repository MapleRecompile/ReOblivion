"""Discover code from evidence, never by treating every address-like word as code."""
from collections import Counter, deque
import argparse
import hashlib
import json
import re
import struct

from tools.analyze import pe
from tools.analyze.evidence import BASE, TEXT, RDATA, inside, crt_seeds, vtable, switch, JUMP, throw_helper

VSTORE = re.compile(r'dword ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\], (0x[0-9a-f]+)')
IAT = re.compile(r'dword ptr \[(0x[0-9a-f]+)\]')
VPTR = re.compile(r'(e\w\w), dword ptr \[(e\w\w)\]')
VCALL = re.compile(r'dword ptr \[(e\w\w)(?: \+ (0x[0-9a-f]+|\d+))?\]')
INTERIOR, TABLE = 255,254


class Graph:
    def __init__(self, image, iat, text=TEXT):
        self.image, self.iat, self.text = image, iat, text
        self.sizes = bytearray(text[1])
        self.leaders = bytearray(text[1])
        self.queue = deque()
        self.edges = {}
        self.sources = {}
        self.calls = set()
        self.rejected, self.gaps = [], []
        self.indirect, self.vtables, self.switches = {}, {}, {}
        self.switch_sites, self.vcalls, self.imports = {}, {}, {}
        self.direct = set()
        self.traps = {}
        self.stores = {}
        self.throw = (None,None)
        self.static_calls = {}

    def add(self, target, kind, source):
        if not inside(self.text,target) or self.sizes[target] >= TABLE:
            self.reject(target,kind,source)
            return
        if kind=='call':
            self.calls.add(target)
        if kind!='fallthrough':
            self.direct.add(target)
        if not self.leaders[target]:
            self.leaders[target] = 1
            self.sources[target] = (kind,source)
            if not self.sizes[target]:
                self.queue.append(target)

    def reject(self, target, kind, source):
        reason = 'outside-text'
        if inside(self.text,target):
            reason = 'table-data' if self.sizes[target]==TABLE else 'overlapping-instruction'
        self.rejected.append(dict(rva=target,kind=kind,source=source,reason=reason))

    def decode(self, start):
        d = self.image.data
        end = self.text[1]
        pos = start
        while pos<end:
            old = pos
            for va,n,m,op in self.image.md.disasm_lite(d[pos:min(end,pos+96)],BASE+pos):
                yield va-BASE,n,m,op
                pos += n
            if pos==old:
                return

    def walk(self):
        while self.queue:
            pos = self.queue.popleft()
            if self.sizes[pos]:
                if self.sizes[pos]>=TABLE:
                    self.reject(pos,*self.sources[pos])
                continue
            start = pos
            previous = None
            for pc,n,m,op in self.decode(start):
                if self.sizes[pc]:
                    self.add(pc,'fallthrough',pos)
                    break
                if any(self.sizes[pc+1:pc+n]) or any(self.leaders[pc+1:pc+n]):
                    self.gaps.append(dict(rva=pc,start=start,reason='overlap'))
                    break
                self.sizes[pc:pc+n] = bytes([n])+b'\xff'*(n-1)
                pos = pc+n
                if m=='mov' and op.startswith('dword ptr ['):
                    store = VSTORE.fullmatch(op)
                    if store:
                        r = int(store[1],16)-BASE
                        if inside(RDATA,r):
                            self.stores.setdefault(r,pc)
                if m.startswith(('ret','iret')) or m in ('int3','int','ud2','hlt'):
                    kind = 'return' if 'ret' in m else 'trap'
                    self.edges[pc] = (kind,())
                    if kind=='trap':
                        self.traps[pc]=m
                    break
                if m.startswith(('j','loop')) or m in ('call','lcall','ljmp'):
                    kind = 'call' if 'call' in m else 'jump' if 'jmp' in m else 'branch'
                    targets = []
                    if op.startswith('0x') and ':' not in op:
                        target = int(op,16)-BASE
                        targets.append(target)
                        self.add(target,kind,pc)
                    else:
                        mem = IAT.fullmatch(op)
                        slot = int(mem[1],16)-BASE if mem else None
                        if slot in self.iat:
                            self.imports[pc]=slot
                            kind='iat-'+kind
                        else:
                            self.indirect[pc]=op
                            kind='indirect-'+kind
                            if JUMP.fullmatch(op) and m=='jmp':
                                self.switch_sites[pc]=op
                            if previous and previous[1]=='mov' and m=='call':
                                load = VPTR.fullmatch(previous[2])
                                call = VCALL.fullmatch(op)
                                if load and call and load[1]==call[1]:
                                    offset = int(call[2] or '0',0)
                                    if offset%4==0 and offset<2048:
                                        self.vcalls[pc]=(previous[0],offset)
                    if (kind=='call' and targets[0]==self.throw[0]) or pc==self.throw[1]:
                        kind='throw' if kind=='call' else 'iat-throw'
                    elif m not in ('jmp','ljmp') and not (
                            pc in self.imports and self.iat[self.imports[pc]] in ('ExitProcess','ExitThread')):
                        targets.append(pos)
                        self.add(pos,'fallthrough',pc)
                    self.edges[pc]=(kind,tuple(targets))
                    break
                previous = (pc,m,op)
            else:
                self.gaps.append(dict(rva=pos,start=start,reason='decode-end'))

    def discover_tables(self):
        for slot,pc in sorted(self.stores.items()):
            if slot in self.vtables:
                continue
            row = vtable(self.image.data,slot)
            if row:
                self.vtables[slot]=dict(row,store=pc)
                for i,r in enumerate(row['targets']):
                    if self.sizes[r]>=TABLE:
                        self.reject(r,'vtable-prefix-end',slot+4*i)
                        row['targets']=row['targets'][:i]
                        break
                    self.add(r,'vtable',slot+i*4)
        self.discover_switches(self.switch_sites)

    def discover_switches(self, sites, *, guarded=None):
        """Resolve selected dispatches without also promoting newly observed vtables."""
        for pc in sorted(sites):
            pe.require(pc in self.switch_sites,'unseen switch site')
            if pc in self.switches:
                continue
            start = pc
            for _ in range(4 if guarded else 3):
                prev = start-1
                while prev >= self.text[0] and self.sizes[prev]==INTERIOR:
                    prev-=1
                if prev<self.text[0] or prev+self.sizes[prev]!=start:
                    break
                start=prev
            trace = []
            for r,n,m,op in self.decode(start):
                trace.append((r,m,op))
                if r>=pc:
                    break
            row = switch(self.image.data,trace,self.direct.__contains__)
            if not row and guarded and not any(r in self.direct for r,_,_ in trace[1:]):
                row = guarded(self.image,trace)
            if not row:
                continue
            ranges = [(row['table'],4*len(row['targets']))]
            if row['byteMap'] is not None:
                ranges.append((row['byteMap'],row['count']))
            if any(any(self.sizes[r:r+n]) or any(self.leaders[r:r+n]) for r,n in ranges):
                continue
            if any(any(r<=t<r+n for r,n in ranges) or self.sizes[t]>=TABLE for t in row['targets']):
                continue
            for r,n in ranges:
                if inside(self.text,r,n):
                    self.sizes[r:r+n] = bytes([TABLE])*n
            self.switches[pc]=row
            self.indirect.pop(pc)
            targets = tuple(sorted(set(row['targets'])))
            self.edges[pc]=('switch',targets)
            for target in targets:
                self.add(target,'switch',pc)

    def blocks(self):
        # Split after convergence so a newly discovered entry inside a run is
        # shared by every predecessor. Never decode the same byte twice.
        for start in range(*self.text):
            if not self.leaders[start] or not 0<self.sizes[start]<TABLE:
                continue
            run = []
            r = start
            while r<self.text[1] and 0<self.sizes[r]<TABLE:
                n = self.sizes[r]
                run.append((r,n))
                if r in self.edges:
                    kind,targets=self.edges[r]
                    break
                r+=n
                if r<self.text[1] and self.leaders[r]:
                    kind,targets='fallthrough',(r,)
                    break
            else:
                kind,targets='gap',()
            yield start,run,kind,targets

    def fixed_point(self):
        while self.queue:
            self.walk()
            self.discover_tables()
        slots={slot+i*4:(slot,r) for slot,row in self.vtables.items()
               for i,r in enumerate(row['targets'])}
        for pc,op in list(self.indirect.items()):
            m=IAT.fullmatch(op)
            if not m or self.edges[pc][0]!='indirect-call':
                continue
            ptr=int(m[1],16)-BASE
            if ptr not in slots:
                continue
            table,r=slots[ptr]
            if not 0<self.sizes[r]<TABLE:
                continue
            self.static_calls[pc]=dict(table=table,slot=ptr,target=r,store=self.vtables[table]['store'],
                                       locator=self.vtables[table]['locator'])
            self.edges[pc]=('vtable-call',(r,*self.edges[pc][1]))
            self.indirect.pop(pc)
        for pc,row in self.switches.items():
            if any(p in self.direct for p in range(row['guard']+1,pc+1)):
                raise ValueError(f'new predecessor bypasses switch guard at {pc:#x}')


def discover():
    image,_,_=pe.load()
    report = json.loads((pe.REPORT/'pe.json').read_bytes())
    pe.require(hashlib.sha256(image.data).hexdigest()==report['mappedSha256'],'run A1 again')
    imports = json.loads((pe.CONFIG/'imports.json').read_bytes())
    graph = Graph(image,{int(i['iatRva'],16):i['name'] for i in imports})
    graph.throw=throw_helper(image)
    graph.add(pe.ENTRY,'pe-entry',0)
    seeds = Counter()
    for addr,kind,slot in crt_seeds(image):
        graph.add(addr,kind,slot)
        seeds[kind]+=1
    seh = report['safeSEH']
    for slot in range(int(seh['tableRva'],16),int(seh['tableRva'],16)+4*seh['count'],4):
        graph.add(struct.unpack_from('<I',image.data,slot)[0],'safe-seh',slot)
        seeds['safe-seh']+=1
    graph.fixed_point()
    return graph,seeds


def compact(row):
    return json.dumps(row,separators=(',',':'),sort_keys=True)


def write(graph,seeds,out):
    out.mkdir(parents=True,exist_ok=True)
    counts=Counter()
    blocked=[]
    edges=0
    digest=hashlib.sha256()
    insns=0
    used=0
    last=0
    with (out/'cfg.json').open('w') as stream:
        stream.write('{"blocks":[\n')
        for start,run,kind,targets in graph.blocks():
            pe.require(start>=last,'overlapping blocks')
            if last:
                stream.write(',\n')
            last=sum(run[-1])
            insns+=len(run)
            used+=last-start
            counts[kind]+=1
            for t in targets:
                edges+=1
                if not (inside(graph.text,t) and graph.leaders[t] and 0<graph.sizes[t]<TABLE):
                    blocked.append([run[-1][0],t])
            row=compact([start,run,kind,targets,graph.sources[start]])
            digest.update(row.encode())
            stream.write(row)
        stream.write('],\n"iat":'+compact(graph.imports)+',"traps":'+compact(graph.traps)+
                     ',"switches":'+compact(graph.switches)+',"vtables":'+compact(graph.vtables)+
                     ',"vcalls":'+compact(graph.vcalls)+',"staticCalls":'+compact(graph.static_calls)+'}\n')
    pe.require(used==len(graph.sizes)-graph.sizes.count(0)-graph.sizes.count(TABLE),'orphan instructions')
    (out/'decode-gaps.json').write_text(compact(dict(gaps=graph.gaps,blocked=blocked))+'\n')
    (out/'rejected.jsonl').write_text(''.join(compact(row)+'\n' for row in graph.rejected))
    with (out/'unresolved.jsonl').open('w') as stream:
        for r,op in sorted(graph.indirect.items()):
            stream.write(compact(dict(rva=r,operand=op,kind=graph.edges[r][0],
                                      vcall=graph.vcalls.get(r)))+'\n')
    report=dict(profile=pe.PROFILE,seedSlots=seeds, blocks=sum(counts.values()),instructions=insns,
                knownBytes=used,textBytes=graph.text[1]-graph.text[0],tableBytes=graph.sizes.count(TABLE),
                unclassifiedBytes=graph.sizes.count(0)-graph.text[0],byExit=counts,edges=edges,
                directCallTargets=len(graph.calls),unresolvedIndirect=len(graph.indirect),
                resolvedTableCalls=graph.static_calls,virtualCallPatterns=len(graph.vcalls),rttiTables=len(graph.vtables),
                boundedSwitches=len(graph.switches),unboundedIndexedJumps=len(graph.switch_sites)-len(graph.switches),
                byteMappedSwitches=sum(s['byteMap'] is not None for s in graph.switches.values()),
                blockedEdges=len(blocked),decodeGaps=len(graph.gaps),rejected=len(graph.rejected),
                blocksSha256=digest.hexdigest())
    (out/'coverage.json').write_text(json.dumps(report,sort_keys=True,indent=2)+'\n')
    return report


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    graph,seeds=discover()
    out=pe.ROOT/'analysis'/pe.PROFILE
    report=write(graph,seeds,out)
    if args.report:
        (pe.REPORT/'coverage.json').write_bytes((out/'coverage.json').read_bytes())
    print(compact(report))


if __name__=='__main__':
    main()
