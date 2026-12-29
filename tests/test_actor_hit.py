from hashlib import sha256
import json
import struct
import unittest

import pefile

from tools.analyze.pe import CONFIG, EXE
from tools.perf import actor_hit


class ActorHit(unittest.TestCase):
    def test_changes_map_slots(self):
        digest = json.loads((CONFIG/'inputs.lock.json').read_bytes())['files']['oblivion.exe']['sha256']
        self.assertEqual(sha256(EXE.read_bytes()).hexdigest(), digest)
        data = pefile.PE(str(EXE), fast_load=True).get_memory_mapped_image()

        def word(va):
            return struct.unpack_from('<I', data, va-0x400000)[0]

        table = 0x9f62b8
        name = word(word(table-4)+12)+8-0x400000
        self.assertEqual(data[name:data.index(0, name)], b'.?AVChangesMap@@')
        self.assertEqual([word(table+i) for i in (4, 8)], [0x552c70, 0x552c80])

    def test_guarded_hit_and_original_fallback(self):
        self.assertEqual(actor_hit.run(), dict(checks=1431, hits=384, declined=15, traps=5, full=0))
