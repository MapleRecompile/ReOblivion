"""Select profiled return edges into known bounded second blocks."""
from collections import defaultdict
from tools.perf import arena_entries, dynamic_tail as tail
from tools.perf.spike_entries import COPY
from tools.perf.walk_cpu import graph
from tools.analyze.pe import ROOT
import json,re
src=ROOT/'generated/post'
inv=arena_entries.select()
safe=set(inv['added'])-{COPY}
rows=graph(src,safe|set(inv['excluded'])|{COPY})
edges=tail.choose(rows,json.loads(tail.PROFILE.read_bytes())['edges'],json.loads(tail.SAMPLE.read_bytes())['ordinary']['counts'])
units=defaultdict(list)
for pc,group in edges.items():
    if rows[pc]['exit']=='return' and pc in safe:
        units[rows[pc]['unit']].append((pc,[t for t in group if t in safe]))
cases=[]
for unit,entries in units.items():
    code=(src/unit).read_text().splitlines()
    for pc,targets in entries:
        n=rows[pc]['line']
        body='\n'.join(code[n:code.index('}',n)])
        if 'recomp_return(c)' not in body: continue
        parts=[line for line in body.splitlines() if 'c->r[4]' in line and 'recomp_return' not in line]
        if any(('c->r[4] =' in l or 'c->r[4] -=' in l or 'c->r[4] +=' in l and 'c->r[4] += 4' not in l) for l in parts):continue
        if re.search(r'wr[0-9]|wrf|atomic|rep_|recomp_shim',body):continue
        for t in targets:cases.append([pc,t])
assert len(cases) == 425 and len(set(map(tuple, cases))) == 425
print(json.dumps(sorted(cases)))
