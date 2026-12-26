"""Bounded synthetic PE32 differential tests independent of the game installation."""

import argparse
from base64 import b64decode, b64encode
import hashlib
import json
from pathlib import Path
import random
import runpy
import struct
import subprocess
import tempfile
from tools.export.extended import translator as extended_translator

import unicorn as uc
import unicorn.x86_const as x86

from tools.core_loader import translator
from tools.diff.run import ESP, HERE, IDS, RETURN, SEED, REGS, hx, require


TEXT = 0x401000
PAGE = 0x18000
FS = PAGE + 0x200
# 32-byte slots. Spaces separate instructions for an independent decode check.
SAMPLES = {
    "adc": "0fbe06 11d0 c3",                 # movsx eax,byte [esi]; adc eax,edx
    "shl": "d3e0 c3",                         # shl eax,cl
    "rep": "f3a4 c3",                         # rep movsb
    "sse": "0f1006 0f104e10 0f58c1 0f1107 c3",  # movups x2; addps; movups
    "tls": "64a12c000000 8b4004 64890530000000 c3",  # FS:[2c] -> slot 1 -> FS:[30]
    "xadd": "f00fc107 c3",                    # lock xadd [edi],eax
    "stdcall": "8b442404 03442408 c20800",    # stack arguments, callee cleanup
    "fastcall": "8d0411 03442404 c20400",     # ECX + EDX + stack argument
    "indirect": "52 51 ff13 40 c3",           # push edx/ecx; call [ebx]; inc eax
    "switch": "83f802 7303 ff2483 31c0 c3",  # unsigned bounds; jmp [ebx+eax*4]; default
    "case0": "8d4201 c3",                     # eax = edx + 1
    "case1": "8d42ff c3",                     # eax = edx - 1
    "virtual": "8b01 ff10 c3",                 # call through [this]->vtable[0]
    "thiscall": "8b4104 01d0 c3",              # eax = this->field + edx
    "recursive": "85c9 7407 49 e8f6ffffff 40 c3",  # recurse ECX times, increment on unwind
    "xlat": "d7 c3",
    "shiftq": "0f1006 0f104e10 660fd3c1 660f73f10c c3",
    "shiftq_alias": "0f1006 660ff3c0 660f73d03f c3",
    "sub": "0f1006 0f104e10 660ffac1 660ffbc8 c3",
    "extract": "0f1006 660fc4c203 660fc5c003 660fd7d0 c3",
    "maxsw": "0f1006 0f104e10 660feec1 c3",
    "double": "0f1006 0f104e10 f30fe6c0 f30fe6c9 660f59c1 660f58c8 c3",
    "add_memory": "0f1006 660f5807 c3",
}
PC = {name: TEXT + 32 * i for i, name in enumerate(SAMPLES)}


def image_for_tests(kit, directory):
    from recompcore.pe import load_image
    minimal = Path(__import__("recompcore").__file__).parents[1] / "templates/minimal/build.py"
    data = runpy.run_path(str(minimal))["fixture"]()
    struct.pack_into("<I", data, 152 + 224 + 8, 1024)
    struct.pack_into("<I", data, 152 + 224 + 16, 1024)
    data[512:] = bytes([0xCC]) * 1024
    for name, instructions in SAMPLES.items():
        start = 512 + PC[name] - TEXT
        raw = bytes.fromhex(instructions)
        require(len(raw) <= 32 and start + 32 <= len(data), f"invalid slot {name}")
        data[start:start + len(raw)] = raw
    path = directory / "fixture.exe"
    path.write_bytes(data)
    return load_image(kit, path)


def translate_samples(kit, image):
    from recompcore.translate import translate_block
    engine = extended_translator(kit,image)
    for name, instructions in SAMPLES.items():
        rva = PC[name] - image.base
        run = []
        for instruction in instructions.split():
            size = len(bytes.fromhex(instruction))
            run.append((rva, size))
            rva += size
        yield name, translate_block(kit, engine, run)

# Ten boundaries, then deterministic random cases.
VALUES = (0, 1, 2, 7, 31, 32, 33, 0x80000000, 0x7FFFFFFF, 0xFFFFFFFF)
COUNT = len(VALUES) + 16
RUN = tuple(k for k in SAMPLES if k not in ("case0", "case1", "thiscall"))


def fixture(name, index):
    rng = random.Random(SEED + index)
    x = VALUES[index] if index < len(VALUES) else rng.getrandbits(32)
    y = rng.getrandbits(32)
    data = bytearray([0xA5]) * 4096
    regs = [x, x, y, PAGE + 0x100, ESP, rng.getrandbits(32), PAGE + 0x401,
            PAGE + 0x600, 0x202 | (index & 1)]
    struct.pack_into("<III", data, ESP - PAGE, RETURN, x, y)
    struct.pack_into("<II", data, 0x100, PC["case0"], PC["case1"])
    struct.pack_into("<I", data, 0x22C, PAGE + 0x300)
    struct.pack_into("<I", data, 0x304, x)
    struct.pack_into("<I", data, 0x600, y)
    data[0x401:0x481] = rng.randbytes(128)
    data[0x401] = x & 255
    if name == "rep":
        regs[1] = x % 129
        if index % 2:
            regs[8] |= 1 << 10
            regs[6] += 127
            regs[7] += 127
    elif name in ("shiftq","shiftq_alias"):
        n = [0,1,31,32,63,64,65,1<<32,1<<63][index%9]
        struct.pack_into("<Q",data,0x411 if name=="shiftq" else 0x401,n)
    elif name=="add_memory":
        for offset in (0x401,0x600):
            struct.pack_into("<2d",data,offset,rng.uniform(-100,100),rng.uniform(-100,100))
    elif name == "sse":
        regs[7] += 3
        struct.pack_into("<8f", data, 0x401, *(rng.uniform(-1e5, 1e5) for _ in range(8)))
    elif name == "indirect":
        struct.pack_into("<I", data, 0x100, PC["stdcall"])
    elif name == "virtual":
        regs[1] = PAGE + 0x180
        struct.pack_into("<II", data, 0x180, PAGE + 0x100, x)
        struct.pack_into("<I", data, 0x100, PC["thiscall"])
    elif name == "recursive":
        regs[1] = x % 8
    return dict(pc=PC[name], initial=regs, memory=[b64encode(data).decode()])


def reference(case):
    cpu = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
    cpu.mem_map(TEXT, 4096, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
    for name, raw in SAMPLES.items():
        cpu.mem_write(PC[name], bytes.fromhex(raw))
    cpu.mem_map(RETURN, 4096, uc.UC_PROT_EXEC)
    cpu.mem_map(PAGE, 4096, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
    cpu.mem_write(PAGE, b64decode(case["memory"][0]))
    if case["pc"] == PC["tls"]:
        # One present, writable data descriptor with byte granularity.
        gdt = PAGE + 4096
        cpu.mem_map(gdt, 4096)
        cpu.mem_write(gdt + 8, struct.pack("<HHBBBB", 4095, FS & 65535, FS >> 16, 0x93, 0x40, 0))
        cpu.mem_write(gdt + 16, struct.pack("<HHBBBB", 0xffff, 0, 0, 0x93, 0xcf, 0))
        cpu.reg_write(x86.UC_X86_REG_GDTR, (0, gdt, 23, 0))
        cpu.reg_write(x86.UC_X86_REG_SS, 16)
        cpu.reg_write(x86.UC_X86_REG_FS, 8)
    for reg, value in zip(IDS, case["initial"]):
        cpu.reg_write(reg, value)
    cpu.reg_write(x86.UC_X86_REG_MXCSR, 0x1F80)
    cpu.reg_write(x86.UC_X86_REG_FPCW, 0x37F)
    writes = [0xFFFFFFFF, 0]

    def write(_, access, addr, size, value, user):
        require(PAGE <= addr < addr + size <= PAGE + 4096, "out-of-page store")
        writes[0] = min(writes[0], addr)
        writes[1] = max(writes[1], addr + size)

    cpu.hook_add(uc.UC_HOOK_MEM_WRITE, write)
    cpu.emu_start(case["pc"], RETURN, count=256)
    regs = [cpu.reg_read(reg) for reg in IDS]
    require(regs[-1] == RETURN, "missed return sentinel")
    regs.extend([(cpu.reg_read(x86.UC_X86_REG_FPSW) >> 11) & 7,
                 cpu.reg_read(x86.UC_X86_REG_FPCW), 0, 0, *writes])
    xmm = [cpu.reg_read(x86.UC_X86_REG_XMM0 + i) for i in (0, 1)]
    return dict(regs=regs, xmm=[(r >> n) & 0xFFFFFFFF for r in xmm for n in range(0, 128, 32)],
                memory=[b64encode(cpu.mem_read(PAGE, 4096)).decode()])


def differences(name, case, ref, got):
    if "trap" in got:
        return {"trap": got["trap"]}
    # SHL defines OF only for count 1, AF for count 0 (no operation).
    undefined = 0
    if name == "shl":
        count = case["initial"][1] & 31
        undefined = (16 if count else 0) | (2048 if count > 1 else 0)
    if name == "recursive" or (name == "switch" and case["initial"][0] >= 2):
        # At depth zero TEST is last, otherwise INC defines AF.
        if name == "switch" or not case["initial"][1]:
            undefined = 16
    diff = {}
    fields = REGS + ["TOP", "CW", "reserved0", "reserved1", "writeStart", "writeEnd"]
    for field, a, b in zip(fields, ref["regs"], got["regs"], strict=True):
        if field == "EFLAGS":
            a, b = a & ~undefined, b & ~undefined
        if a != b:
            diff[field] = [hx(a), hx(b)]
    memory = zip(b64decode(ref["memory"][0]), b64decode(got["memory"][0]), strict=True)
    for offset, (a, b) in enumerate(memory):
        if a != b:
            diff[hx(PAGE + offset)] = [a, b]
    if ref["xmm"] != got["xmm"]:
        diff["xmm"] = [ref["xmm"], got["xmm"]]
    return diff


def generate(kit, image):
    lines = ['#include "x86.h"', '#include "intrinsics.h"']
    for name, translated in translate_samples(kit, image):
        lines.extend(translated)
    lines.append("static void dispatch(X86 *c, uint32_t pc) { switch (pc) {")
    for pc in PC.values():
        lines.append(f"case {pc}: fn_{pc:08x}(c); return;")
    lines.append("default: __builtin_trap(); } }")
    lines.append((HERE/"synthetic.cpp").read_text())
    return "\n".join(lines)


def run(sample=None, index=None):
    kit, path = translator()
    pairs = [(n, i) for n in RUN if sample in (None, n) for i in range(COUNT) if index in (None, i)]
    require(bool(pairs), "empty sample set")
    cases = [fixture(*pair) for pair in pairs]
    expected = [reference(case) for case in cases]
    data = json.dumps(cases)
    report = dict(seed=SEED, unicorn=uc.__version__, casesSha256=hashlib.sha256(data.encode()).hexdigest(),
                  entries={n: hx(PC[n]) for n in RUN}, builds={})
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        image = image_for_tests(kit, root)
        report["fixtureSha256"] = image.core_module.digest
        source, wasm = root/"fixture.cpp", root/"fixture.wasm"
        source.write_text(generate(kit, image))
        for level in ("-O0", "-O2"):
            subprocess.run(["em++", level, "-std=c++20", "-I", path/"runtime", source,
                            "--no-entry", "-sSTANDALONE_WASM", "-sEXPORTED_FUNCTIONS=_registers,_guest,_evaluate",
                            "-o", wasm], check=True)
            output = subprocess.check_output(["node", HERE/"synthetic.mjs", wasm], text=True, input=data)
            failures = []
            for pair, case, ref, line in zip(pairs, cases, expected, output.splitlines(), strict=True):
                diff = differences(pair[0], case, ref, json.loads(line))
                if diff:
                    failures.append(dict(sample=pair[0], index=pair[1], differences=diff))
            report["builds"][level] = dict(cases=len(cases), passed=len(cases)-len(failures), failures=failures)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sample", choices=RUN)
    parser.add_argument("--index", type=int, choices=range(COUNT))
    parser.add_argument("--check", type=Path)
    args = parser.parse_args()
    result = run(args.sample, args.index)
    print(json.dumps(result, indent=2, sort_keys=True))
    if any(b["failures"] for b in result["builds"].values()):
        raise SystemExit(1)
    if args.check and json.loads(args.check.read_text()) != result:
        parser.error("synthetic baseline mismatch")


if __name__ == "__main__":
    main()
