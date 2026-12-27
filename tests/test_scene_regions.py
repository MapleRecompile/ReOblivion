"""Exercise a multiway path, a back edge and an exit from a hot region."""
import json
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.analyze.pe import BASE, hx
from tools.build_client import region_source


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

    def test_bad_inputs(self):
        from tools.export.refine import refine
        for args in [dict(post=False),dict(post=True,baseline=True),dict(post=True,scene_loops=True)]:
            with self.assertRaisesRegex(ValueError,'scene regions require'):
                refine(None,None,**args,scene_regions=True)
        for pcs in [(),(BASE,BASE),(BASE+8,BASE),(BASE+4,)]:
            with self.assertRaises(ValueError):
                region_source(None,{},pcs)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_edges(self):
        with tempfile.TemporaryDirectory() as tmp:
            dest=Path(tmp)
            lines=['using uint32_t=unsigned;', 'struct X86 { unsigned eip,n,fault; };',
                   'unsigned reob_fault;', 'void reob_stop(X86*,unsigned,unsigned);']
            mapping={}
            for pc,targets,code in [
                (0x401000,[0x401004,0x401008],'c->eip=++c->n%2 ? 0x401004 : 0x401008;'),
                (0x401004,[0x401000],'reob_fault=c->fault; c->eip=0x401000;'),
                (0x401008,[0x401200],'c->eip=0x401200;'),
                (0x401200,[0x401200],'c->eip=0x401200;')]:
                mapping[hx(pc-BASE)]=dict(guestVA=hx(pc),entry=f'fn_{pc:08x}',unit='src.cpp',
                                          line=len(lines)+1,targets=[hx(t-BASE) for t in targets])
                lines.extend([f'__attribute__((noinline)) void fn_{pc:08x}(X86* c) {{',code,'}'])
            (dest/'src.cpp').write_text('\n'.join(lines))
            pcs=tuple(int(row['guestVA'],16) for row in mapping.values())
            source=region_source(dest,mapping,pcs)
            mapping[hx(0x1000)]['line']+=1
            with self.assertRaisesRegex(ValueError,'wrong region body'):
                region_source(dest,mapping,pcs)
            source+="""
int main() {
    X86 c{};
    unsigned left=7, prev=0;
    if (region(&c,0x401001,left,prev) || c.n || left!=7 || prev) return 1;
    if (!region(&c,0x401000,left,prev) || c.n!=2 || left!=4 || prev!=0x401008 || c.eip!=0x401200) return 2;
    if (!region(&c,c.eip,left,prev) || left || prev!=0x401200) return 3;
    if (!region(&c,0x401000,left,prev) || left || prev!=0x401000 || c.eip!=0x401004) return 4;
    c.fault=9; left=4;
    if (!region(&c,c.eip,left,prev) || left!=4 || prev!=0x401004 || reob_fault!=9) return 5;
}
"""
            exe=dest/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
