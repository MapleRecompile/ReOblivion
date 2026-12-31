"""Build both translated modules from the checked-in C++ release sources."""
import argparse
import base64
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.build_client import ROOT, build
from tools.export.menu_blocks import build_menu
from tools.scene_routes import prepare


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cache', type=Path, help='optional local object cache')
    args = parser.parse_args()
    source = ROOT / 'generated/release'
    output = ROOT / 'build/release'
    output.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output) as work:
        raw = build_menu(source / 'menu', source / 'engine/include', Path(work))
        engine = Path(work) / 'engine'
        prepare(source / 'engine', engine)
        record = build(engine, output, int(os.environ.get('JOBS', '3')), args.cache,
                       simd_source='driver.cpp')
    (output / 'menu_blocks_local.mjs').write_bytes(b"export default '" + base64.b64encode(raw) + b"';\n")
    print(record['wasm']['sha256'], output / 'oblivion.wasm')


if __name__ == '__main__':
    main()
