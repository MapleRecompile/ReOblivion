"""Validate exact bucket selection against a simple instruction map."""
from bisect import bisect_right
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import page_dispatch, region_router, sha, snapshot
from tools.perf.unit_table import entries, packed, pair, units


class UnitTable(unittest.TestCase):
    def test_holes_and_split_units(self):
        keys=[0x107f,0x1080,0x1200,0x15fe,0x15ff,0x1e51]
        hot={0x107f,0x1080,0x11ff,0x1200,0x121f,0x1220,0x1670,0x1e5a}
        last=0x1e5a
        zones,slots,mask=entries(hot,keys,last)
        for pc in range(keys[0],last+1):
            tag=slots[(pc>>9)-(keys[0]>>9)]
            index=tag>>16
            if index:
                self.assertEqual(index,bisect_right(keys,pc))
            else:
                self.assertIn(pc>>9,(0x8,0xa,0xf))
            i=tag&65535
            if i:
                self.assertEqual(zones[i-1],pc&~511)
            self.assertEqual(bool(i and mask[(i-1)*16+((pc>>5)&15)]&(1<<(pc&31))),pc in hot)

    def test_packed_never_skips_valid_entry(self):
        keys=[0x1402,0x15ff,0x17ff,0x1800,0x1b40]
        hot={0x1402,0x143f,0x1440,0x15ff,0x1a01,0x1b80}
        zones,slots,_=entries(hot,keys,0x1bff)
        tags=packed(hot,keys[0],slots)
        for pc in range(keys[0],0x1c00):
            i=(pc>>9)-(keys[0]>>9)
            tag=tags[i]
            self.assertEqual(tag>>20,slots[i]>>16)
            self.assertEqual(tag&4095,slots[i]&65535)
            allowed=bool(tag&(1<<(12+((pc>>6)&7))))
            self.assertEqual(allowed,any(pc>>6==x>>6 for x in hot))
            if allowed:
                self.assertEqual(zones[(tag&4095)-1],pc&~511)
        for overflow in (4096,4096<<16):
            with self.assertRaises(ValueError):
                packed([],0,[overflow])

    def test_partial_single_bucket(self):
        self.assertEqual(units([0x1020],0x1037),[0x1020])
        self.assertEqual(units([0x1020,0x1037],0x1037),[None])
        self.assertEqual(units([0x1020,0x1200],0x1200),[0x1020,0x1200])

    def test_only_private_driver_changes(self):
        with TemporaryDirectory() as tmp:
            source=Path(tmp)/'base'
            source.mkdir()
            pcs=[0x401000,0x401230]
            router=region_router(pcs,indexed=True,front=True,wide=True)
            kernel='''extern "C" {
uint32_t run(uint32_t budget) {
    return ((target >= 0x401000u && target < 0x975000u) && region(&cpu,target,budget,previous)) || dispatch(&cpu, target);
}
}
'''
            (source/'driver.cpp').write_text(router+kernel)
            (source/'dispatch.inc').write_text(page_dispatch([0x401000,0x401012],0x401888))
            (source/'regions.cpp').write_text('// untouched')
            m=dict(schema=1,profile='test',generator={},regionIndex='u16-driver',
                   sceneRegions=list(map(hex,pcs)),dispatch='pages-4k',exports=['run'],
                   sources=['driver.cpp','regions.cpp'],files={f.name:sha(f) for f in source.iterdir()})
            (source/'manifest.json').write_text(json.dumps(m))
            for mode in ('packed','exact'):
                dest=Path(tmp)/mode
                pair(source,dest,mode,verify=True)
                trial=snapshot(dest)
                self.assertEqual(snapshot(source),m)
                self.assertEqual(trial['exports'],['run','run_prefix'])
                self.assertEqual([k for k,v in m['files'].items() if v!=trial['files'][k]],['driver.cpp'])
                self.assertNotEqual((source/'driver.cpp').stat().st_ino,(dest/'driver.cpp').stat().st_ino)
                self.assertEqual((source/'regions.cpp').stat().st_ino,(dest/'regions.cpp').stat().st_ino)

            dest=Path(tmp)/'standalone'
            pair(source,dest,'packed',single=True)
            self.assertEqual(snapshot(dest)['exports'],['run'])
            self.assertNotIn('run_prefix',(dest/'driver.cpp').read_text())
            self.assertEqual((dest/'driver.cpp').read_text().count('route(&cpu,target,budget,previous)'),1)
            self.assertEqual(snapshot(source),m)

    def test_invalid(self):
        for keys in ([],[10,9],[10,10],[1<<32],[-1]):
            with self.assertRaises(ValueError):
                units(keys,11)
        with self.assertRaises(ValueError):
            entries({0x1000},[0x1100],0x1100)
