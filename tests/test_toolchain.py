import hashlib
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from tools.core_loader import activate, check_tree, verify_files


class ToolchainTest(unittest.TestCase):
    def test_clean_revision(self):
        core, kit = activate()
        with self.assertRaises(ValueError):
            check_tree(core, '0' * 40)
        with patch.dict(os.environ, RECOMP_CORE_ROOT=''):
            with self.assertRaises(FileNotFoundError):
                activate()
        from recompcore.runtime import x86_header
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'x86.h'
            path.write_bytes(x86_header(kit / 'runtime/x86.h') + b' ')
            with self.assertRaisesRegex(ValueError, 'ABI header'):
                x86_header(path)

    def test_manifest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'a').write_bytes(b'a')
            digest = hashlib.sha256(b'a').hexdigest()
            verify_files(root, {'a': digest})
            for name in ['missing', '../a', str(root / 'a')]:
                with self.assertRaises(ValueError):
                    verify_files(root, {name: digest})
            (root / 'a').write_bytes(b'b')
            with self.assertRaises(ValueError):
                verify_files(root, {'a': digest})
