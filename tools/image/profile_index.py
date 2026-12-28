"""Resolve only selected player files in a local image. Never serve this index."""
import json
import os
import re
from pathlib import Path
import sys

from tools.core_loader import PROFILE, ROOT
from tools.image.source import open_source


def index(image):
    lock = json.loads((ROOT / 'profiles' / PROFILE / 'inputs.lock.json').read_text())
    with open_source(image, image=True) as source:
        stat = os.fstat(source.fd)
        runs = {}
        for key, item in lock['files'].items():
            if item['role'] != 'playerAssets' or not (
                key == 'oblivion_default.ini' or
                (key.startswith('data/music/') and key.endswith('.mp3')) or
                re.fullmatch(r'data/shaders/shaderpackage[0-9]{3}\.sdp', key) or
                key.startswith('data/') and key.endswith(('.bsa', '.esm', '.esp'))
            ):
                continue
            path = item['path']
            file = source.files[path]
            if file.size != item['bytes'] or file.fat_time != item['fatTime']:
                raise ValueError(f'image metadata mismatch for {path}')
            runs[path] = file.extents
        return dict(identity=[str(n) for n in (stat.st_dev, stat.st_ino, stat.st_size,
                                               stat.st_mtime_ns, stat.st_ctime_ns)],
                    runs=runs)


if __name__ == '__main__':
    print(json.dumps(index(Path(sys.argv[1]))))
