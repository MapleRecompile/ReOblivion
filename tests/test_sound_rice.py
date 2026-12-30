import json
import random
import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.pack import sound_rice as rice


class RicePages(unittest.TestCase):
    def test_known_codes_and_boundaries(self):
        self.assertEqual(rice.decode(bytes.fromhex('aabb01b4c0'),10),
                         bytes.fromhex('aa0000ffff0100feffbb'))
        self.assertEqual(rice.encode(bytes(65)),bytes.fromhex('0000ffffffff'))
        for n in (1,2,3,4,5,511,512,513,514,515,516,65535,65536):
            for page in (bytes(n),random.Random(n).randbytes(n)):
                wire = rice.encode(page)
                self.assertEqual(rice.decode(wire,n),page)

    def test_invalid_pages(self):
        for n in (0,65537,True,1.5):
            with self.assertRaises(ValueError):
                rice.decode(b'x',n)
        for data in (b'',bytes(65537)):
            with self.assertRaises(ValueError):
                rice.encode(data)
        for wire in ('00','005080','0000','000000','000081','00008000','000f80','000f200000'):
            with self.assertRaises(ValueError):
                rice.decode(bytes.fromhex(wire),3)

    def test_python_to_javascript(self):
        # Alternate smooth, interleaved, silent and random sections. Neither
        # decoder may reset the history at predictor changes.
        rng = random.Random(759)
        def block(step):
            return b''.join(((i*i*step+i%2*32000)&65535).to_bytes(2,'little') for i in range(256))
        page = (b'X'+(block(2)+rng.randbytes(512)+block(1)+bytes(512))*32)[:65536]
        rows = []
        for raw in (page,page[:515],page[:514],page[:513],page[-16:]):
            wire = rice.encode(raw)
            self.assertEqual(rice.decode(wire,len(raw)),raw)
            rows.append([wire.hex(),raw.hex()])
        subprocess.run(['node','--input-type=module','-e',"""
import {decodeRice} from './web/r2/sound_rice.mjs';
import {readFileSync} from 'node:fs';
import assert from 'node:assert/strict';
for (const [wire,raw] of JSON.parse(readFileSync(0))) {
  const bytes=decodeRice(Buffer.from(wire,'hex'),raw.length/2);
  assert.equal(Buffer.from(bytes).toString('hex'),raw);
}
"""],cwd=ROOT,input=json.dumps(rows).encode(),check=True)
