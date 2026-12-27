"""Find a candidate walking route in a vanilla TES4 interior path grid.

Reads only group headers and the selected PGRD from the original image.
Distances are geometric. Door states, collision and combat still require a
live replay. No game objects or save state are changed.
"""
import argparse
import heapq
import json
import math
import os
from pathlib import Path
import struct
import zlib

from tools.image.resources import _File
from tools.image.source import open_source


def records(file,start,end):
    while start<end:
        file.check(end-start>=20,start,'truncated TES4 header')
        tag,size,flags,ident=file.unpack(start,'<4sIII')
        stop=start+size+(0 if tag==b'GRUP' else 20)
        file.check(start+20<=stop<=end,start,'record exceeds group')
        yield tag,flags,ident,start+20,stop
        start=stop


def interior_grid(source,cell):
    if not 0<cell<0x1000000:
        raise ValueError('expected master interior cell ID')
    paths=[p for p in source.files if p.lower()=='data/oblivion.esm']
    if len(paths)!=1:
        raise ValueError('missing or ambiguous Oblivion.esm')
    file=_File(source,paths[0])
    begin,end=0,file.size
    # Interior CELL block and sub-block labels are the units and tens
    # digits of the master form ID. Type 9 holds its temporary records.
    for label,kind in [(int.from_bytes(b'CELL','little'),0),(cell%10,2),(cell//10%10,3),(cell,6),(cell,9)]:
        found=[(a,b) for tag,f,i,a,b in records(file,begin,end) if (tag,f,i)==(b'GRUP',label,kind)]
        file.check(len(found)==1,begin,f'expected one interior group {kind} for {cell:#x}')
        (begin,end),=found
    grids=[r for r in records(file,begin,end) if r[0]==b'PGRD']
    file.check(len(grids)==1,begin,'expected one interior path grid')
    _,flags,form,start,end=grids[0]
    limit=4*1024*1024
    file.check(4<end-start<=limit,start,'invalid path grid length')
    data=file.read(start,end-start)
    if flags & 0x40000:
        length=int.from_bytes(data[:4],'little')
        file.check(0<length<=limit,start,'invalid unpacked grid length')
        decoder=zlib.decompressobj()
        data=decoder.decompress(data[4:],length+1)
        file.check(decoder.eof and not decoder.unused_data and len(data)==length,start,'invalid compressed path grid')
    return form,parse_grid(data)


def parse_grid(data):
    fields={}
    pos=0
    while pos<len(data):
        if len(data)-pos<6:
            raise ValueError('truncated path grid field')
        key,size=struct.unpack_from('<4sH',data,pos)
        pos+=6
        if pos+size>len(data):
            raise ValueError('path grid field exceeds record')
        if key in (b'DATA',b'PGRP',b'PGRR'):
            if key in fields:
                raise ValueError('duplicate path grid field')
            fields[key]=data[pos:pos+size]
        pos+=size
    count=fields.get(b'DATA',b'')
    points,arcs=fields.get(b'PGRP',b''),fields.get(b'PGRR',b'')
    if len(count)!=2 or not points or len(points)!=int.from_bytes(count,'little')*16 or len(arcs)%2:
        raise ValueError('invalid path grid dimensions')
    coords,links=[],[]
    indices=[v for v, in struct.iter_unpack('<H',arcs)]
    offset=0
    for x,y,z,degree in struct.iter_unpack('<fffB3x',points):
        if not all(map(math.isfinite,(x,y,z))):
            raise ValueError('nonfinite grid point')
        coords.append((x,y,z))
        links.append(indices[offset:offset+degree])
        offset+=degree
    if offset!=len(indices) or any(i>=len(coords) for i in indices):
        raise ValueError('invalid path grid edges')
    return coords,links


def intersects(a,b,zone):
    """Test the closed segment against a spherical exclusion in world units."""
    x,y,z,radius=zone
    delta=tuple(q-p for p,q in zip(a,b))
    length2=sum(d*d for d in delta)
    offset=tuple(q-p for p,q in zip(a,(x,y,z)))
    t=sum(q*d for q,d in zip(offset,delta))/length2 if length2 else 0
    t=max(0,min(t,1))
    return math.hypot(*(q-t*d for q,d in zip(offset,delta)))<=radius


def route(grid,start,end,avoid=()):
    coords,links=grid
    def nearest(point):
        if len(point)!=3 or not all(map(math.isfinite,point)):
            raise ValueError('expected finite x y z')
        return min(range(len(coords)),key=lambda i:math.dist(point,coords[i]))
    begin,goal=nearest(start),nearest(end)
    for zone in avoid:
        if len(zone)!=4 or not all(map(math.isfinite,zone)) or zone[-1]<=0:
            raise ValueError('expected finite x y z and positive radius')
        if any(intersects(coords[i],coords[i],zone) for i in (begin,goal)):
            raise ValueError('grid endpoint inside excluded sphere')
    queue=[(0,begin)]
    distance={begin:0}
    parent={}
    while queue:
        cost,i=heapq.heappop(queue)
        if cost!=distance[i]:
            continue
        if i==goal:
            path=[i]
            while path[-1]!=begin:
                path.append(parent[path[-1]])
            return list(reversed(path))
        for j in links[i]:
            total=cost+math.dist(coords[i],coords[j])
            if total<distance.get(j,math.inf) and not any(
                    intersects(coords[i],coords[j],zone) for zone in avoid):
                distance[j]=total
                parent[j]=i
                heapq.heappush(queue,(total,j))
    raise ValueError('disconnected interior path')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image',default=os.getenv('REOBLIVION_IMAGE'),type=Path)
    parser.add_argument('--cell',type=lambda s:int(s,0),required=True)
    parser.add_argument('--start',nargs=3,type=float,required=True)
    parser.add_argument('--end',nargs=3,type=float,required=True)
    parser.add_argument('--avoid',nargs=4,type=float,action='append',default=[],
                        metavar=('X','Y','Z','RADIUS'),help='exclude grid segments touching a sphere (repeatable)')
    args=parser.parse_args()
    if not args.image:
        parser.error('set REOBLIVION_IMAGE or supply --image')
    with open_source(args.image,image=True) as source:
        form,grid=interior_grid(source,args.cell)
    ids=route(grid,args.start,args.end,args.avoid)
    print(json.dumps(dict(cell=hex(args.cell),grid=hex(form),points=len(grid[0]),
                          path=[[i,*map(round,grid[0][i])] for i in ids])))


if __name__=='__main__':
    main()
