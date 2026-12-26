"""Resolve locked maintainer dependencies without fetching or changing checkouts."""
import hashlib
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
PROFILE = 'tes4-1.0.228-cb6aa2fb'


def git(path, *args):
    return subprocess.check_output(['git', '-C', path, *args], text=True).strip()


def check_tree(path, revision):
    if git(path, 'rev-parse', 'HEAD') != revision or git(path, 'status', '--porcelain'):
        raise ValueError(f'Expected clean checkout {revision} at {path}')


def activate():
    if sys.version_info < (3, 11):
        raise RuntimeError('Maintainer tools require Python 3.11+')
    override = os.environ.get('RECOMP_CORE_ROOT')
    core = Path(override or ROOT / 'third_party/RecompCore').resolve()
    if override == '' or not (core / 'recompcore/dependencies.py').is_file():
        raise FileNotFoundError(f'Install pinned RecompCore first. Invalid path {core}')
    if override is None:
        check_tree(core, (ROOT / 'tools/recompcore.rev').read_text().strip())
    sys.path.insert(0, str(core))
    from recompcore.dependencies import checked_kit
    from recompcore.runtime import x86_header
    kit = checked_kit(ROOT.parent / 'RecompCore/vendor/recomp-kit')
    x86_header(kit / 'runtime/x86.h')
    return core, kit


def translator():
    core, kit = activate()
    sys.path.insert(0, str(kit / 'tools/recomp'))
    import translate
    translate.configure_intrinsics({})
    return translate, kit


def verify_files(root, files):
    """Reject altered bytes and references outside the declared input tree."""
    for name, digest in files.items():
        path = root / name
        if (not name or Path(name).is_absolute() or '..' in Path(name).parts
                or path.is_symlink() or not path.resolve().is_relative_to(root.resolve())
                or not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != digest):
            raise ValueError(f'Invalid input {name}')
