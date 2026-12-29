"""Join changed linked zone bodies with two historical CPU sampling rates."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import REPORT,require
from tools.perf import driver_sizes,zone_ceiling


def zones(bodies):
    index={}
    for name,body in bodies.items():
        match=driver_sizes.ZONE.fullmatch(name.encode())
        if match and match[1].endswith(b'zone'):
            pc=int(match[2],16)
            require(pc not in index,'ambiguous zone address')
            index[pc]=(name,body)
    return index


def exposure(old,new,profiles):
    a,b=zones(old),zones(new)
    require(a and a.keys()==b.keys() and all(a[p][0]==b[p][0] for p in a),
            'mismatched zone inventory')
    changed={p for p in a if a[p]!=b[p]}
    resized={p for p in changed if len(a[p][1])!=len(b[p][1])}
    windows=zone_ceiling.compare_rates(*profiles)['windows']
    rows=[]
    for index,window in enumerate(windows):
        counts={row[0]:row[1+index%2] for row in profiles[index//2]['zones']}
        require(counts.keys()<=a.keys(),'profile has unknown zones')
        rows.append(dict(interval=window['interval'],active=window['active'],
                         changed=sum(counts.get(p,0) for p in changed),
                         resized=sum(counts.get(p,0) for p in resized)))
    return dict(zones=len(a),changed=len(changed),resized=len(resized),windows=rows)


def profiles():
    return [json.loads((REPORT/f'math-cpu-{rate}1920x1080-e498f94dc7f1-local.json').read_bytes())
            for rate in ('','733-')]


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('baseline',type=Path)
    cli.add_argument('candidates',type=Path,nargs='+')
    args=cli.parse_args()
    rates=profiles()
    old=driver_sizes.read(args.baseline)[1]
    for path in args.candidates:
        print(json.dumps(dict(path=str(path),**exposure(old,driver_sizes.read(path)[1],rates))))
