import hashlib
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

from tools.analyze import pe
from tools.export.initializers import emit


class Initializers(unittest.TestCase):
    @unittest.skipUnless(os.getenv('REOBLIVION_IMAGE') or pe.EXE.is_file(), 'requires staged A1 input')
    def test_isolated_build(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            metadata = emit(root / 'a')
            second = emit(root / 'b')
            self.assertEqual(metadata, second)

            def hashes(path):
                return {p.name: hashlib.sha256(p.read_bytes()).digest() for p in path.iterdir()}

            src = root / 'a/initializers'
            self.assertEqual(hashes(src), hashes(root / 'b/initializers'))
            size = metadata['layout']['guestBytes']
            (src / 'test.cpp').write_text(f'''#include "initializers.h"
static unsigned char arena[{size}];
extern "C" {{
unsigned char* guest() {{ return arena; }}
void initialize_sections() {{ reob_initialize(arena); }}
void bind_imports() {{ reob_bind(arena); }}
unsigned init_tls(unsigned slot) {{ return reob_tls(arena, slot); }}
}}
''')
            subprocess.run([
                'em++', '-std=c++20', '-O2', '-mbulk-memory', '-c',
                'initializers.cpp', 'test.cpp',
            ], cwd=src, check=True)
            linker = subprocess.check_output(['em++', '-print-prog-name=wasm-ld'], text=True).strip()
            subprocess.run([
                linker, '--no-entry', '--export-memory', 'initializers.o', 'test.o',
                '--export=guest', '--export=initialize_sections', '--export=bind_imports', '--export=init_tls',
                '-o', 'client.wasm',
            ], cwd=src, check=True)
            subprocess.run(['node', Path(__file__).with_name('initializers.mjs').resolve(),
                            'client.wasm', 'initializers.json'], cwd=src, check=True)
