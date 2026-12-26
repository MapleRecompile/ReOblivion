"""Read-only S1 structural checks for Oblivion's Data directory."""

import hashlib
import math
import re
import struct


class _File:
    def __init__(self, source, path):
        self.source = source
        self.path = path
        self.size = source.files[path].size

    def check(self, condition, offset, message):
        if not condition:
            raise ValueError(f"{self.path} at offset {offset}: {message}")

    def read(self, offset, length):
        self.check(offset + length <= self.size, offset, f"{length} bytes past file boundary")
        data = self.source.read_at(self.path, offset, length)
        self.check(len(data) == length, offset, f"short read, expected {length} bytes")
        return data

    def unpack(self, offset, fmt):
        return struct.unpack(fmt, self.read(offset, struct.calcsize(fmt)))


class _Table:
    """Independent bounded cursor for each sequential BSA table."""

    def __init__(self, file, start, end):
        self.file = file
        self.pos = start
        self.end = end
        self.base = start
        self.data = b""

    def take(self, length):
        self.file.check(self.pos + length <= self.end, self.pos, "BSA table overrun")
        if self.pos + length > self.base + len(self.data):
            self.base = self.pos
            self.data = self.file.read(self.pos, min(65536, self.end - self.pos))
        start = self.pos - self.base
        self.pos += length
        return self.data[start:start + length]

    def name(self):
        start = self.pos
        # Vanilla paths fit in MAX_PATH. Search only a bounded window for NUL.
        window = self.take(min(260, self.end - self.pos))
        length = window.find(b"\0")
        self.file.check(length > 0, start, "empty, overlong or unterminated BSA filename")
        self.pos = start + length + 1
        return window[:length]


def bsa_entry(source, archive, member):
    """Resolve one member without retaining an archive-sized path map or reading payloads."""
    target = member.replace("/", "\\").encode("ascii").lower()
    matches = []

    def visit(name, offset, size, compressed):
        if name == target:
            matches.append(dict(offset=offset, size=size, compressed=compressed))

    _bsa(_File(source, archive), visit=visit)
    if len(matches) != 1:
        raise ValueError(f"{archive}: expected one {member}, found {len(matches)}")
    return matches[0]


def _bsa(file, paths=None, visit=None):
    magic, version, offset, flags, folders, entries, dir_bytes, name_bytes, _ = file.unpack(0, "<4s8I")
    file.check((magic, version, offset) == (b"BSA\0", 103, 36), 0, "expected BSA 103 header")
    file.check(flags & 3 == 3, 12, "BSA requires directory and filename tables")
    blocks_start = offset + 16 * folders
    names_start = blocks_start + folders + dir_bytes + 16 * entries
    index_end = names_start + name_bytes
    file.check(index_end <= file.size, 16, f"BSA index ends beyond EOF at {index_end}")
    directories = _Table(file, offset, blocks_start)
    blocks = _Table(file, blocks_start, names_start)
    names = _Table(file, names_start, index_end)
    seen = compressed = empty = 0
    for _ in range(folders):
        count, address = struct.unpack("<8xII", directories.take(16))
        # BSA 103 folder offsets include the size of the trailing filename table.
        file.check(address == blocks.pos + name_bytes, directories.pos - 4, "bad folder offset")
        file.check(seen + count <= entries, directories.pos - 8, "too many file records")
        directory = blocks.take(blocks.take(1)[0])
        file.check(directory.endswith(b"\0") and b"\0" not in directory[:-1],
                   blocks.pos - len(directory), "invalid BSA directory name")
        for _ in range(count):
            raw, address = struct.unpack("<8xII", blocks.take(16))
            length = raw & 0x3FFFFFFF
            file.check(index_end <= address <= file.size - length, blocks.pos - 4,
                       f"invalid BSA data range [{address}, {address + length})")
            name = (directory[:-1] + b"\\" + names.name()).lower()
            packed = bool(flags & 4) ^ bool(raw & 0x40000000)
            if paths is not None:
                paths.add(name)
            if visit:
                visit(name, address, length, packed)
            compressed += packed
            empty += length == 0
            seen += 1
    file.check(seen == entries and blocks.pos == names_start, blocks.pos, "BSA record count or directory size mismatch")
    file.check(names.pos == index_end, names.pos, "unused BSA filename bytes")
    return dict(version=version, folders=folders, entries=seen, compressed=compressed,
                empty=empty, indexBytes=index_end, bytes=file.size)


def _esm(file):
    magic, length = file.unpack(0, "<4sI")
    pos = 20 + length
    file.check(magic == b"TES4" and 38 <= pos <= file.size, 0, "invalid TES4 record")
    tag, size, version = file.unpack(20, "<4sHf")
    file.check(tag == b"HEDR" and size == 12 and math.isfinite(version), 20, "invalid HEDR")
    groups = []
    while pos < file.size:
        tag, size, label, kind = file.unpack(pos, "<4sI4sI4x")
        file.check(tag == b"GRUP" and kind == 0 and 20 <= size <= file.size - pos,
                   pos, "invalid top-level GRUP")
        file.check(re.fullmatch(rb"[A-Z0-9_]{4}", label), pos + 8, "invalid GRUP label")
        groups.append(dict(label=label.decode("ascii"), bytes=size))
        pos += size
    return dict(version=version, groups=groups)


def sdp_ranges(source, path):
    """Yield bytecode offsets and sizes. Exhaust the iterator to check EOF."""
    file = _File(source, path)
    version, count, length = file.unpack(0, "<III")
    file.check(version == 100, 0, f"unsupported SDP version {version}")
    file.check(length == file.size - 12, 8, "invalid SDP payload length")
    pos = 12
    for _ in range(count):
        size, = file.unpack(pos + 256, "<I")
        pos += 260
        file.check(8 <= size <= file.size - pos and size % 4 == 0, pos - 4, "invalid shader size")
        yield pos, size
        pos += size
    file.check(pos == file.size, pos, "unconsumed SDP data")


def _sdp(file, shaders):
    count = 0
    for pos, size in sdp_ranges(file.source, file.path):
        count += 1
        digest = hashlib.sha256()
        for offset in range(pos, pos + size, 65536):
            digest.update(file.read(offset, min(65536, pos + size - offset)))
        shaders.add(digest.digest())
    return count


def inspect_resources(source):
    """Summarize available resources. The profile determines which files must exist."""
    archives, masters, packages = {}, {}, {}
    paths, shaders = set(), set()
    for path in sorted(source.files):
        key = path.casefold()
        if not key.startswith("data/"):
            continue
        if key.endswith(".bsa"):
            archives[path] = _bsa(_File(source, path), paths)
        elif key.endswith(".esm"):
            masters[path] = _esm(_File(source, path))
        elif key.endswith(".sdp"):
            packages[path] = _sdp(_File(source, path), shaders)
    totals = {key: sum(a[key] for a in archives.values()) for key in ("entries", "bytes", "indexBytes")}
    return {
        "bsa": dict(archives=archives, uniquePaths=len(paths), **totals),
        "esm": masters,
        "sdp": dict(packages=packages, entries=sum(packages.values()), uniqueShaders=len(shaders)),
    }
