import shutil
import unittest

from tools.analyze.pe import ROOT
from tools.perf import matrix_pair


class MatrixPair(unittest.TestCase):
    @unittest.skipUnless((ROOT/'generated/post/regions.cpp').is_file() and
                         shutil.which('em++') and shutil.which('node'),
                         'requires the private post translation, emsdk and Node')
    def test_original_chain_and_guarded_result(self):
        seven = ROOT/'build/fps-locks/seven-full'
        matrix_pair.run(reference=seven if (seven/'oblivion.wasm').is_file() else None)


if __name__ == '__main__':
    unittest.main()
