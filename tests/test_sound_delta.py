import random
import unittest

from tools.pack import sound_delta


class SoundDelta(unittest.TestCase):
    def test_odd_start_modular_wrap_and_stereo(self):
        # Prefix 99, words ffff 0001 0000 fffe, suffix 77.
        raw = bytes.fromhex('99 ffff 0100 0000 feff 77')
        for stride, text in [(1, '99 ff 02 ff fe ff 00 ff ff 77'),
                             (2, '99 ff 01 01 fd ff 00 00 ff 77')]:
            encoded = bytes.fromhex(text)
            self.assertEqual(sound_delta.encode(raw, stride), encoded)
            self.assertEqual(sound_delta.decode(encoded, stride), raw)
            self.assertEqual(sound_delta.encode(raw[:-1], stride), encoded[:-1])
            self.assertEqual(sound_delta.decode(encoded[:-1], stride), raw[:-1])

    def test_page_independence_and_short_tails(self):
        rng = random.Random(41)
        pages = [rng.randbytes(n) for n in (*range(18), 4097, 65535, 65536)]
        pages.append(bytes(65536))
        for stride in (0, 1, 2):
            blocks = [sound_delta.encode(raw, stride) for raw in pages]
            for raw, block in reversed(list(zip(pages, blocks))):
                self.assertEqual(len(raw), len(block))
                self.assertEqual(sound_delta.decode(block, stride), raw)

    def test_invalid_stride_rejected_even_on_empty_data(self):
        for fn in (sound_delta.encode, sound_delta.decode):
            for stride in (-1, True, 1.0, 3):
                with self.assertRaises(ValueError):
                    fn(b'', stride)
