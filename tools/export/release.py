"""Maintainer-only export. Ordinary builds consume the resulting source tree."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.build_client import snapshot
from tools.export.menu_blocks import export_menu
from tools.perf.zone_stack_single import ROOT, REPORT, prepare, specialize_visits, combine, rewrite


def export(destination):
    if destination.exists():
        raise FileExistsError(destination)
    destination.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=destination.parent) as temp:
        target = Path(temp)
        src = target / 'engine'
        prepare(ROOT / 'generated/post', src, 'visits')
        specialize_visits(src, json.loads((REPORT / 'walk-zone-dot.json').read_bytes()))
        combine(src)
        rewrite(src, 'both')
        snapshot(src)
        menu = target / 'menu'
        menu.mkdir()
        export_menu(ROOT / 'generated/post', ROOT / 'generated/video', menu)
        destination.mkdir()
        for folder in (src, menu):
            folder.rename(destination / folder.name)


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('destination', type=Path)
    export(parser.parse_args().destination)
