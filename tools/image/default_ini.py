"""Read only the locked template from a local image. Never export the other assets."""
import hashlib
import json
from pathlib import Path
import sys

from tools.core_loader import PROFILE, ROOT
from tools.image.source import open_source


def read_template(image):
    lock = json.loads((ROOT/'profiles'/PROFILE/'inputs.lock.json').read_text())
    item = lock['files']['oblivion_default.ini']
    if item['role'] != 'playerAssets' or not 0 < item['bytes'] <= 1048576:
        raise ValueError('invalid INI lock')
    with open_source(image, image=True) as source:
        data = source.read_at(item['path'], 0, item['bytes'])
        if (source.files[item['path']].size != len(data) or
                hashlib.sha256(data).hexdigest() != item['sha256']):
            raise ValueError('default INI mismatch')
        return data


if __name__ == '__main__':
    sys.stdout.buffer.write(read_template(Path(sys.argv[1])))
