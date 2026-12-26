"""Read-only inventory sources for a local installation or MBR/FAT32 image."""

import os
import stat
import struct
from bisect import bisect_right
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path

ROOT_FILES = {
    "oblivion.exe", "oblivion_default.ini", "oblivionlauncher.exe",
    "binkw32.dll", "atimgpud.dll",
}


@dataclass(frozen=True)
class File:
    size: int
    fat_time: int | None
    # Logical start, physical start, byte count (excluding final cluster slack).
    extents: tuple[tuple[int, int, int], ...] = ()


def _select(parent, name, seen):
    if not name or name.endswith((" ", ".")) or any(
        c in '/\\:*?"<>|' or ord(c) < 32 for c in name
    ):
        raise ValueError(f"{parent}: unsafe component {name!r}")
    key = name.casefold()
    stem = key.split(".", 1)[0].rstrip(" ")
    if stem in {"con", "aux", "prn", "nul"} or (
        len(stem) == 4 and stem[:3] in {"com", "lpt"} and stem[3] in "123456789¹²³"
    ):
        raise ValueError(f"{parent}: reserved device name {name!r}")
    if name.startswith(".") or key in {"system volume information", "$recycle.bin"}:
        return None
    if not parent and key != "data" and key not in ROOT_FILES:
        return None
    if key in seen:
        raise ValueError(f"{parent}: name collision {seen[key]!r} and {name!r}")
    seen[key] = name
    return parent + name


def _read(fd, offset, length, name):
    block = os.pread(fd, length, offset)
    if len(block) != length:
        raise ValueError(f"{name}: truncated at [{offset}, {offset + length})")
    return block


class Source:
    geometry = None

    def __init__(self, fd):
        self.fd = fd
        self.files = {}

    def read_at(self, name: str, offset: int, length: int) -> bytes:
        file = self.files[name]
        if offset < 0 or length < 0:
            raise ValueError(f"{name}: invalid offset {offset}, length {length}")
        length = min(length, file.size - offset)
        if length <= 0:
            return b""
        if self.geometry is None:
            with _relative(self.fd, name) as fd:
                return _read(fd, offset, length, name)

        index = bisect_right(file.extents, offset, key=lambda run: run[0]) - 1
        blocks = []
        while length:
            start, physical, size = file.extents[index]
            skip = offset - start
            count = min(length, size - skip)
            blocks.append(_read(self.fd, physical + skip, count, name))
            offset += count
            length -= count
            index += 1
        return b"".join(blocks)


@contextmanager
def _relative(root, name):
    # Recheck every component even if a directory was replaced after scanning.
    fd = os.dup(root)
    try:
        for part in name.split("/"):
            child = os.open(part, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK, dir_fd=fd)
            os.close(fd)
            fd = child
        yield fd
    finally:
        os.close(fd)


def _directory(source, fd, parent=""):
    seen = {}
    for component in sorted(os.listdir(fd)):
        name = _select(parent, component, seen)
        if name is None:
            continue
        info = os.stat(component, dir_fd=fd, follow_symlinks=False)
        if stat.S_ISDIR(info.st_mode) and (parent or name.casefold() == "data"):
            with _relative(fd, component) as child:
                _directory(source, child, name + "/")
        elif stat.S_ISREG(info.st_mode) and name.casefold() != "data":
            source.files[name] = File(info.st_size, None)
        else:
            raise ValueError(f"{name}: link or unexpected file type")


def _u16(data, pos):
    return struct.unpack_from("<H", data, pos)[0]


def _u32(data, pos):
    return struct.unpack_from("<I", data, pos)[0]


def _filename(entry, parts, parent):
    if not parts:
        short = b"\xe5" + entry[1:8] if entry[0] == 5 else entry[:8]
        base = short.rstrip(b" ").decode("cp437")
        ext = entry[8:11].rstrip(b" ").decode("cp437")
        if entry[12] & 8:
            base = base.lower()
        if entry[12] & 16:
            ext = ext.lower()
        return base + ("." + ext if ext else "")
    checksum = 0
    for byte in entry[:11]:
        checksum = ((checksum >> 1) + ((checksum & 1) << 7) + byte) & 255
    raw = bytearray()
    for i, item in enumerate(reversed(parts), 1):
        ordinal = i | (64 if i == len(parts) else 0)
        if item[0] != ordinal or item[13] != checksum or item[12] or _u16(item, 26):
            raise ValueError(f"{parent}{entry[:11]!r}: invalid LFN sequence or checksum")
        raw.extend(item[1:11] + item[14:26] + item[28:32])
    name, _, padding = raw.decode("utf-16le").partition("\0")
    if len(padding) >= 13 or padding.strip("\uffff") or len(name.encode("utf-16le")) > 510:
        raise ValueError(f"{parent}{entry[:11]!r}: invalid LFN padding or length")
    return name


class _Fat32:
    def __init__(self, source):
        self.source = source
        fd = source.fd
        mbr = _read(fd, 0, 512, "MBR")
        lba, sectors = struct.unpack_from("<II", mbr, 454)
        base = lba * 512
        if (mbr[510:] != b"\x55\xaa" or mbr[450] not in (11, 12) or not lba
                or not sectors or base + sectors * 512 > os.fstat(fd).st_size):
            raise ValueError("invalid FAT32 partition or MBR bounds")
        boot = _read(fd, base, 512, "BPB")
        bps, spc, reserved, copies = struct.unpack_from("<HBHB", boot, 11)
        total, fat_sectors, flags = struct.unpack_from("<IIH", boot, 32)
        root = _u32(boot, 44)
        first = reserved + copies * fat_sectors
        if (boot[510:] != b"\x55\xaa" or bps not in (512, 1024, 2048, 4096)
                or not spc or spc & (spc - 1) or not reserved or copies not in (1, 2)
                or _u16(boot, 17) or _u16(boot, 19) or _u16(boot, 22)
                or total * bps > sectors * 512 or first >= total):
            raise ValueError("invalid FAT32 BPB or volume bounds")
        self.limit = (total - first) // spc + 2
        active = flags & 15 if flags & 128 else 0
        if self.limit > min(fat_sectors * bps // 4, 0x0FFFFFF0) or active >= copies:
            raise ValueError("invalid FAT table bounds")
        fat_start = base + (reserved + active * fat_sectors) * bps
        self.fat = _read(fd, fat_start, self.limit * 4, "FAT")
        if copies == 2 and not flags & 128:
            if self.fat != _read(fd, fat_start + fat_sectors * bps, len(self.fat), "FAT2"):
                raise ValueError("inconsistent FAT mirrors")
        self.used = bytearray(self.limit)
        self.cluster = spc * bps
        self.data = base + first * bps
        source.geometry = dict(partition_type=mbr[450], lba=lba, partition_offset=base,
                               bytes_per_sector=bps, sectors_per_cluster=spc,
                               root_cluster=root, data_offset=self.data)
        self.scan("", root)

    def chain(self, name, cluster, size=None):
        pos = 0
        if size == 0 and cluster == 0:
            return
        while True:
            if not 2 <= cluster < self.limit or self.used[cluster] or (
                size is not None and pos >= size
            ):
                raise ValueError(f"{name}: bad, repeated or excess cluster {cluster} at {pos}")
            self.used[cluster] = 1
            yield self.data + (cluster - 2) * self.cluster
            pos += self.cluster
            cluster = _u32(self.fat, cluster * 4) & 0x0FFFFFFF
            if cluster >= 0x0FFFFFF8:
                if size is not None and pos < size:
                    raise ValueError(f"{name}: truncated chain [{pos}, {size})")
                return

    def extents(self, name, cluster, size):
        start = physical = pos = 0
        for address in self.chain(name, cluster, size):
            if address != physical + pos - start:
                if pos:
                    yield start, physical, pos - start
                start, physical = pos, address
            pos += self.cluster
        if pos:
            yield start, physical, size - start

    def scan(self, parent, cluster):
        parts, seen = [], {}
        ended = False
        for address in self.chain(parent or "/", cluster):
            if ended:
                continue
            block = _read(self.source.fd, address, self.cluster, parent or "/")
            for i in range(0, len(block), 32):
                entry = block[i:i + 32]
                if not entry[0]:
                    ended = True
                    break
                if entry[0] == 229:
                    parts.clear()
                    continue
                attr = entry[11]
                if attr == 15:
                    if len(parts) >= 20:
                        raise ValueError(f"{parent}: excessive LFN entries at {address+i}")
                    parts.append(entry)
                    continue
                if attr & 8 or (not parts and entry[:11] in (b".          ", b"..         ")):
                    parts.clear()
                    continue
                component = _filename(entry, parts, parent)
                parts.clear()
                name = _select(parent, component, seen)
                if name is None:
                    continue
                child = (_u16(entry, 20) << 16) | _u16(entry, 26)
                if not parent and bool(attr & 16) != (name.casefold() == "data"):
                    raise ValueError(f"{name}: unexpected file type")
                if attr & 16:
                    self.scan(name + "/", child)
                else:
                    size = _u32(entry, 28)
                    runs = tuple(self.extents(name, child, size))
                    self.source.files[name] = File(size, _u32(entry, 22), runs)
        if parts:
            raise ValueError(f"{parent}: orphaned LFN")


@contextmanager
def open_source(path: Path, *, image: bool):
    fd = os.open(path, os.O_RDONLY | os.O_NOFOLLOW | (0 if image else os.O_DIRECTORY))
    try:
        source = Source(fd)
        if image:
            _Fat32(source)
        else:
            _directory(source, fd)
        source.files = dict(sorted(source.files.items(), key=lambda pair: pair[0].casefold()))
        yield source
    finally:
        os.close(fd)
