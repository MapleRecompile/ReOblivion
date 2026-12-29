import shutil
import unittest

from tools.perf import run_link


class RunLink(unittest.TestCase):
    def test_reject_unsafe_fixture(self):
        header = b'\0asm\1\0\0\0'
        code = b'\x0a\x04\x01\x02\x00\x0b'
        self.assertEqual(run_link.bodies(header+code), [b'\x00\x0b'])
        for blob in (header, header+code[:-1], header+b'\x08\x01\x00'+code,
                     header+code+b'\x0b\x01\x00', header+b'\x0a\x03\x01\x03\x00'):
            with self.assertRaises(ValueError):
                run_link.bodies(blob)

    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'), 'requires emsdk and Node')
    def test_identical_code_and_sidecar_state(self):
        run_link.run()


if __name__ == '__main__':
    unittest.main()
