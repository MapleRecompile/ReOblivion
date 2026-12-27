from types import SimpleNamespace
import struct
import unittest
import zlib

from tools.analyze.interior_path import interior_grid,parse_grid,route


def field(tag,data):
    return struct.pack('<4sH',tag,len(data))+data


def grid(points,edges):
    return (field(b'DATA',struct.pack('<H',len(points)))+
            field(b'PGRP',b''.join(struct.pack('<fffB3x',*row) for row in points))+
            field(b'PGRR',b''.join(struct.pack('<H',i) for i in edges)))


def group(label,kind,content):
    return struct.pack('<4sIIII',b'GRUP',20+len(content),label,kind,0)+content


def source(payload):
    data=struct.pack('<4sIIII',b'PGRD',len(payload),0x40000,0x38177,0)+payload
    for label,kind in [(0x22ff6,9),(0x22ff6,6),(5,3),(0,2)]:
        data=group(label,kind,data)
    other=group(4,2,b'not a record')
    data=group(int.from_bytes(b'CELL','little'),0,other+data)
    return SimpleNamespace(files={'Data/Oblivion.esm':SimpleNamespace(size=len(data))},
                           read_at=lambda name,p,n:data[p:p+n])


class InteriorPath(unittest.TestCase):
    def test_compressed_interior_skips_unrelated_groups_and_follows_3d_costs(self):
        data=grid([(0,0,0,2),(1,0,20,1),(2,0,0,0),(1,1,0,1)],[1,3,2,2])
        wire=struct.pack('<I',len(data))+zlib.compress(data)
        form,graph=interior_grid(source(wire),0x22ff6)
        self.assertEqual(form,0x38177)
        self.assertEqual(route(graph,(0,0,0),(2.1,0,0)),[0,3,2])
        self.assertEqual(route(graph,(1,0,19),(1,0,20)),[1])
        with self.assertRaisesRegex(ValueError,'disconnected'):
            route(graph,(2,0,0),(0,0,0))
        with self.assertRaisesRegex(ValueError,'interior group'):
            interior_grid(source(wire),0x22ff7)
        for invalid in [wire+b'extra',wire[:-1],struct.pack('<I',10)+wire[4:]]:
            with self.assertRaises(ValueError):
                interior_grid(source(invalid),0x22ff6)

    def test_invalid_points_and_neighbors_are_rejected(self):
        good=grid([(0,1,2,0)],[])
        for data in [good[:-1],good+b'x',good+good,grid([(0,1,2,1)],[]),
                     grid([(0,1,2,1)],[1]),grid([(0,1,float('nan'),0)],[])]:
            with self.assertRaises(ValueError):
                parse_grid(data)

    def test_exclusions_cover_segment_interiors_tangency_and_vertical_clearance(self):
        start,end=(0,0,0),(10,0,0)
        graph=([start,end,(5,0,5),(5,6,0)],[[1,2,3],[],[1],[1]])
        self.assertEqual(route(graph,start,end),[0,1])
        zones=[(5,1,0,1)]
        self.assertEqual(route(graph,start,end,zones),[0,2,1])
        zones.append((5,0,5,1))
        self.assertEqual(route(graph,start,end,zones),[0,3,1])
        with self.assertRaisesRegex(ValueError,'disconnected'):
            route(graph,start,end,zones+[(5,6,0,1)])

    def test_exclusions_reject_invalid_spheres_and_unsafe_single_node(self):
        point=(1,2,3)
        for zone in [(1,2,3),(1,2,3,0),(1,2,3,-1),(1,2,float('inf'),1),(1,2,3,float('nan'))]:
            with self.assertRaisesRegex(ValueError,'positive radius'):
                route(([point],[[]]),point,point,[zone])
        with self.assertRaisesRegex(ValueError,'endpoint'):
            route(([point],[[]]),point,point,[(1,2,3,1)])
