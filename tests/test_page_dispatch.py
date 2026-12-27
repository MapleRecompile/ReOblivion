"""Compare generated page routing with independent linear interval ownership."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.build_client import page_dispatch as dispatch


def check_routes(keys,last,*,inline=False):
    # Return the selected shard key. This isolates routing from the per-unit
    # switches that still reject non-entry addresses.
    source=['using uint32_t=unsigned; struct X86 { unsigned selected; };']
    source.append(dispatch(keys,last,inline=inline))
    for key in keys:
        source.append(f'bool unit_{key:08x}(X86* c, unsigned) {{ c->selected={key}u; return true; }}')
    source.append('constexpr unsigned keys[]={'+','.join(map(str,keys))+'};')
    source.append(f'''
int main() {{
    unsigned owner=0;
    X86 cpu{{}};
    for (unsigned pc=keys[0];pc<={last}u;pc++) {{
        while (owner+1<sizeof(keys)/sizeof(keys[0]) && keys[owner+1]<=pc) ++owner;
        if (!dispatch(&cpu,pc) || cpu.selected!=keys[owner]) return 1;
    }}
    return dispatch(&cpu,keys[0]-1) || dispatch(&cpu,{last+1}u) || dispatch(&cpu,0xffffffffu);
}}''')
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'routes'
        subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                       input='\n'.join(source),text=True,check=True)
        subprocess.run([exe],check=True)


class PageDispatch(unittest.TestCase):
    def test_bad_keys(self):
        for keys,last in [([],1),([4,4],5),([3,2],4),([1,4],3),([-1],2),([0],2**24),([3],2**32)]:
            with self.assertRaises(ValueError):
                dispatch(keys,last)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_shard_boundaries(self):
        check_routes([0x40100f,0x401011,0x401fff,0x402000,0x402001,0x407000,
                      0x407fff,0x408001,0x40a0ff],0x40b092)
        check_routes([0x401fff],0x401fff)
        check_routes([0x401004],0x40ab00)
        check_routes([0x401004,0x401101,0x405000,0x405fff],0x40ab00,inline=True)

    def test_inline_image_guards(self):
        from tools.export.refine import fast_image_dispatch, refine
        for post,baseline in [(False,False),(True,True)]:
            with self.assertRaisesRegex(ValueError,'inline dispatch requires'):
                refine(None,None,post,baseline=baseline,inline_dispatch=True)
        with self.assertRaises(ValueError):
            fast_image_dispatch('uint32_t run(uint32_t budget) { return 0; }')
        self.assertIn('always_inline',dispatch([0x401000],0x402000,inline=True))
        self.assertNotIn('always_inline',dispatch([0x401000],0x402000))

    def test_loop_pages(self):
        for loops in [[0x400fff],[0x407001],[0x401000,0x401000]]:
            with self.assertRaises(ValueError):
                dispatch([0x401000],0x407000,loops)
        code=dispatch([0x401000],0x407000,[0x404111])
        self.assertIn('case 0x403u:\n        return unit_00401000',code)
        self.assertIn('case 0x404u:\n        if (va == 0x404111u)',code)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_loop_edges_and_budgets(self):
        from tools.export.refine import link_scene_loops
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            unit=root/'unit.cpp'
            driver=root/'driver.cpp'
            driver.write_text('dispatch(&cpu, target)')
            unit.write_text(
                '__attribute__((noinline)) void fn_00403100(X86* c) { c->eip=0x403104; }\n'
                '__attribute__((noinline)) void fn_00403104(X86* c) {\n'
                '    if (++c->n==3) reob_fault=1;\n'
                '    c->eip=c->n==2 ? 0x403108 : 0x403100;\n}\n')
            cycle=(0x403100,0x403104)
            def row(pc,target,line):
                return dict(guestVA=f'0x{pc:08X}',unit=unit.name,line=line,
                            exit='branch',entry=f'fn_{pc:08x}',
                            targets=[f'0x{target-0x400000:08X}','0x00003108'])
            a,b=cycle
            mapping={'0x00003100':row(a,b,1),'0x00003104':row(b,a,2)}
            for bad in [dict(exit='return'),dict(entry='fn_00403100'),dict(unit='other.cpp'),
                        dict(targets=['0x00003108']),dict(line=1),
                        dict(exit='fallthrough',endRva='0x00003108',targets=['0x00003100'])]:
                with self.assertRaises(ValueError):
                    link_scene_loops(root,{**mapping,'0x00003104':{**mapping['0x00003104'],**bad}},[cycle])
            mapping['0x00003100'].update(exit='fallthrough',endRva='0x00003104',targets=['0x00003104'])
            self.assertEqual(link_scene_loops(root,mapping,[cycle]),{unit.name})
            self.assertEqual(driver.read_text(),'dispatch(&cpu, target, budget, previous)')
            source='using uint32_t=unsigned; struct X86 {unsigned eip,n;}; unsigned reob_fault;\n'
            source+=unit.read_text()+dispatch([0x401000],0x405000,[a])
            source+="""
bool unit_00401000(X86*,unsigned) {return false;}
int main() {
    for (unsigned i=0;i<7;i++) {
        X86 cpu{0x403100,0};
        unsigned left=i, last=0;
        if (!dispatch(&cpu,cpu.eip,left,last)) return 1;
        unsigned used=i<4 ? i+1 : 4;
        if (cpu.n!=used/2 || left!=i+1-used || last!=(used%2?0x403100:0x403104)) return 2;
        if (cpu.eip!=(used==4?0x403108:used%2?0x403104:0x403100)) return 3;
        if (dispatch(&cpu,0x403101,left,last)) return 4;
    }
    X86 cpu{0x403100,2};
    unsigned left=9,last=0;
    if (!dispatch(&cpu,cpu.eip,left,last)) return 5;
    return !(reob_fault && left==8 && last==0x403104 && cpu.n==3);
}
"""
            exe=root/'test'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
