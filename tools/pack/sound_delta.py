"""Reversible page-local byte filters for Sounds.bsa, before compression.

Stride zero groups even bytes, then odd bytes. For strides one and two
keep byte zero unchanged because the observed 16-bit PCM words start at
odd offsets. Interpret the next complete pairs as little-endian words.
Keep a final unpaired byte unchanged (even page length). Store all low
bytes, then all high bytes of the modular differences. The predictor
starts at zero for each lane on every page, including mid-clip pages.
This also round-trips arbitrary headers, padding and non-PCM content.
"""
from array import array
import sys


def _words(raw):
    words = array('H', raw)
    if sys.byteorder != 'little':
        words.byteswap()
    return words


def _bytes(words):
    if sys.byteorder != 'little':
        words.byteswap()
    return words.tobytes()


def _join(planes):
    half = (len(planes) + 1) // 2
    data = bytearray(len(planes))
    data[::2], data[1::2] = planes[:half], planes[half:]
    return bytes(data)


def _check(data, stride):
    if type(stride) is not int or stride not in (0, 1, 2):
        raise ValueError('invalid sound delta stride')
    if not isinstance(data, bytes):
        raise TypeError('expected bytes')


def encode(data: bytes, stride: int) -> bytes:
    _check(data, stride)
    if stride == 0:
        return data[::2] + data[1::2]
    end = len(data) if len(data) % 2 else len(data) - 1
    if end < 3:
        return data
    words = _words(data[1:end])
    deltas = words[:stride]
    deltas.extend((x-y) & 65535 for x, y in zip(words[stride:], words))
    raw = _bytes(deltas)
    return data[:1] + raw[::2] + raw[1::2] + data[end:]


def decode(data: bytes, stride: int) -> bytes:
    _check(data, stride)
    if stride == 0:
        return _join(data)
    end = len(data) if len(data) % 2 else len(data) - 1
    if end < 3:
        return data
    words = _words(_join(data[1:end]))
    for i in range(stride, len(words)):
        words[i] = (words[i] + words[i-stride]) & 65535
    return data[:1] + _bytes(words) + data[end:]
