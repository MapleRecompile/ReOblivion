"""Exercise a multiway path, a back edge and an exit from a hot region."""
import json
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.analyze.pe import BASE, hx
from tools.build_client import region_router, region_source


class SceneRegions(unittest.TestCase):
    def test_profile_selection(self):
        from tools.export.regions import SCENE_PCS
        path=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb/scene-regions.json'
        rows=json.loads(path.read_bytes())['selection']['candidates']
        groups={}
        for pc,count in rows:
            pc=int(pc,16)
            self.assertTrue(0x6d3000<=pc<0x715000 and count>=30)
            groups.setdefault(pc & ~511,{})[pc]=count
        selected=[g for g in groups.values() if len(g)>1 and sum(g.values())>=400]
        self.assertEqual(len(selected),27)
        self.assertEqual(sum(sum(g.values()) for g in selected),120692)
        self.assertEqual(SCENE_PCS,tuple(sorted(pc for g in selected for pc in g)))

    def test_expanded_sample(self):
        from tools.export.regions import SCENE_PCS, EXPANDED_PCS
        path=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb/scene-expanded.json'
        rows=json.loads(path.read_bytes())['selection']['counts']
        groups={}
        for pc,count in rows:
            pc=int(pc,16)
            self.assertGreaterEqual(count,10)
            groups.setdefault(pc & ~511,{})[pc]=count
        selected=[g for g in groups.values() if len(g)>1 and sum(g.values())>=100]
        self.assertEqual(len(selected),150)
        self.assertEqual(sum(sum(g.values()) for g in selected),178633)
        self.assertTrue(set(SCENE_PCS).issubset(EXPANDED_PCS))
        self.assertEqual(EXPANDED_PCS,tuple(sorted(pc for g in selected for pc in g)))

    def test_container_sample(self):
        from tools.export.regions import CONTAINER_PCS, EXPANDED_PCS
        path=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb/chest-regions.json'
        data=json.loads(path.read_bytes())
        cpu=data['cpu']
        sampled={int(k,16):v for k,v in cpu['sampledEntries'].items()}
        buckets={}
        for pc,count in sampled.items():
            key=hex(pc & ~511)
            buckets[key]=buckets.get(key,0)+count
        self.assertEqual(buckets,cpu['sampleBuckets'])
        self.assertTrue(all(v>=4 for v in buckets.values()))
        chosen=set(sampled)
        for pair in data['sampleEdges']:
            src,dst=(int(p,16) for p in pair)
            self.assertEqual(src & ~511,dst & ~511)
            self.assertTrue(src in sampled or dst in sampled)
            chosen.update((src,dst))
        self.assertEqual(tuple(sorted(chosen.difference(EXPANDED_PCS))),CONTAINER_PCS)
        self.assertEqual(len(CONTAINER_PCS),244)
        counts=data['guest']['containerHitsInTop800']
        self.assertTrue(all(int(p,16) in CONTAINER_PCS for p in counts))
        self.assertEqual(sum(counts.values()),144584)

    def test_walk_sample(self):
        from tools.export.regions import WALK_PCS, CONTAINER_PCS, EXPANDED_PCS
        path=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb/walk-blocks.json'
        edges=json.loads(path.read_bytes())['coverage']['trainingLeaders'][:4]
        selected={(int(row['src'],16),int(row['dst'],16)) for row in edges}
        self.assertEqual(len(selected),4)
        for a,b in selected:
            self.assertIn((b,a),selected)
            self.assertEqual(a>>9,b>>9)
        self.assertEqual(tuple(sorted(src for src,_ in selected)),WALK_PCS)
        self.assertTrue(set(WALK_PCS).isdisjoint(CONTAINER_PCS+EXPANDED_PCS))

    def test_bad_inputs(self):
        from tools.export.refine import refine
        for args in [dict(post=False),dict(post=True,baseline=True),dict(post=True,scene_loops=True)]:
            with self.assertRaisesRegex(ValueError,'scene regions require'):
                refine(None,None,**args,scene_regions=True)
        with self.assertRaisesRegex(ValueError,'expanded regions require'):
            refine(None,None,post=True,scene_regions=False,expanded_regions=True)
        with self.assertRaisesRegex(ValueError,'walk regions require'):
            refine(None,None,post=True,expanded_regions=False,walk_regions=True)
        with self.assertRaisesRegex(ValueError,'container regions require'):
            refine(None,None,post=True,expanded_regions=False,container_regions=True)
        with self.assertRaisesRegex(ValueError,'driver lookup requires'):
            refine(None,None,post=True,expanded_regions=False,driver_regions=True)
        for pcs in [(),(BASE,BASE),(BASE+8,BASE),(BASE+4,)]:
            with self.assertRaises(ValueError):
                region_source(None,{},pcs)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_edges(self):
        for indexed,front in [(False,False),(True,False),(True,True)]:
            with self.subTest(indexed=indexed,front=front):
                self.edges(indexed,front)

    def edges(self,indexed,front):
        with tempfile.TemporaryDirectory() as tmp:
            dest=Path(tmp)
            lines=['using uint32_t=unsigned;', 'struct X86 { unsigned eip,n,fault; };',
                   'unsigned reob_fault;', 'void reob_stop(X86*,unsigned,unsigned);']
            mapping={}
            for pc,targets,code in [
                (0x401000,[0x401004,0x401008],'c->eip=++c->n%2 ? 0x401004 : 0x401008;'),
                (0x401004,[0x401000],'reob_fault=c->fault; c->eip=0x401000;'),
                (0x401008,[0x401400],'c->eip=0x401400;'),
                (0x401400,[0x401400],'c->eip=0x401400;')]:
                mapping[hx(pc-BASE)]=dict(guestVA=hx(pc),entry=f'fn_{pc:08x}',unit='src.cpp',
                                          line=len(lines)+1,targets=[hx(t-BASE) for t in targets])
                lines.extend([f'__attribute__((noinline)) void fn_{pc:08x}(X86* c) {{',code,'}'])
            (dest/'src.cpp').write_text('\n'.join(lines))
            pcs=tuple(int(row['guestVA'],16) for row in mapping.values())
            source=region_source(dest,mapping,pcs,indexed=indexed,front=front)
            units=[]
            if front:
                self.assertNotIn('bool region(',source)
                unit=dest/'regions.cpp'
                unit.write_text(source)
                units.append(unit)
                source='\n'.join(lines[:2]+['extern unsigned reob_fault;',''])
                source+=region_router(pcs,indexed=indexed,front=True)
            mapping[hx(0x1000)]['line']+=1
            with self.assertRaisesRegex(ValueError,'wrong region body'):
                region_source(dest,mapping,pcs)
            source+="""
int main() {
    X86 c{};
    unsigned left=7, prev=0;
    unsigned holes[]={0u,0x400fffu,0x401001u,0x401200u,0x401600u,0xffffffffu};
    for (unsigned va:holes)
        if (region(&c,va,left,prev) || c.n || left!=7 || prev) return 1;
    if (!region(&c,0x401000,left,prev) || c.n!=2 || left!=4 || prev!=0x401008 || c.eip!=0x401400) return 2;
    if (!region(&c,c.eip,left,prev) || left || prev!=0x401400) return 3;
    if (!region(&c,0x401000,left,prev) || left || prev!=0x401000 || c.eip!=0x401004) return 4;
    c.fault=9; left=4;
    if (!region(&c,c.eip,left,prev) || left!=4 || prev!=0x401004 || reob_fault!=9) return 5;
}
"""
            exe=dest/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-',*units,'-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
