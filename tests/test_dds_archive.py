"""Cross-check the browser parser against the local 1.0.228 texture catalog."""
import json
import os
from pathlib import Path
import struct
import subprocess
import unittest
import zlib

from tools.image.resources import _bsa, _File
from tools.image.source import open_source


# Pass only headers and declared sizes. The parser does not read texels.
CHECK = """
import {readFileSync} from 'node:fs';
import {ddsInfo} from './web/host/d3dx.mjs';
const records=readFileSync(0),counts={};
const buffer=new Uint8Array(8*1024*1024);
for (let i=0;i<records.length;i+=132) {
  const size=records.readUInt32LE(i);
  buffer.set(records.subarray(i+4,i+132));
  const info=ddsInfo(buffer.subarray(0,size));
  if (!info) throw Error('unrecognized DDS at record '+i/132);
  const last=info.levels.at(-1);
  if (last.offset+last.size!==size) throw Error('wrong mip length at record '+i/132);
  counts[info.format]=(counts[info.format]??0)+1;
}
console.log(JSON.stringify(counts));
"""


class TextureArchiveTests(unittest.TestCase):
    @unittest.skipUnless(os.getenv("REOBLIVION_IMAGE"), "optional local image")
    def test_dds_headers_and_mip_lengths(self):
        records = bytearray()
        with open_source(Path(os.environ["REOBLIVION_IMAGE"]), image=True) as source:
            archive = _File(source, "Data/Oblivion - Textures - Compressed.bsa")
            entries = []
            _bsa(archive, visit=lambda *args: entries.append(args))
            for name, offset, length, packed in sorted(entries, key=lambda row: row[1]):
                if not name.endswith(b'.dds'):
                    continue
                header = archive.read(offset, min(length, 512 if packed else 128))
                if packed:
                    length = struct.unpack_from('<I', header)[0]
                    header = zlib.decompressobj().decompress(header[4:], 128)
                self.assertEqual(len(header), 128, name)
                self.assertLessEqual(length, 8 * 1024 * 1024, name)
                records.extend(struct.pack('<I', length))
                records.extend(header)
        result = subprocess.run(['node', '--input-type=module', '-e', CHECK],
                                cwd=Path(__file__).resolve().parents[1],
                                input=records, stdout=subprocess.PIPE, check=True)
        self.assertEqual(json.loads(result.stdout), {
            '21': 72, '23': 1, '26': 48, '50': 415,
            str(0x31545844): 5188, str(0x33545844): 5144, str(0x35545844): 7105,
        })
