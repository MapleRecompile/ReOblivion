"""Compare generated page routing with independent linear interval ownership."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.build_client import page_dispatch as dispatch


def check_routes(keys,last):
    # Return the selected shard key. This isolates routing from the per-unit
    # switches that still reject non-entry addresses.
    source=['using uint32_t=unsigned; struct X86 { unsigned selected; };']
    source.append(dispatch(keys,last))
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
