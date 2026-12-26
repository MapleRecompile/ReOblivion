"""Small, bounded differential runs against the locked executable."""

import argparse
from base64 import b64decode, b64encode
from dataclasses import dataclass
import hashlib
import json
import math
from pathlib import Path
import random
import struct
import subprocess
import tempfile
from types import SimpleNamespace

import unicorn as uc
import unicorn.x86_const as x86

from tools.export.fp import PRELUDE, X87Adapter
from tools.analyze.pe import BASE, ENTRY, hx, load, require

HERE = Path(__file__).parent
PAGES = (0x18000, 0xADD000)
ESP, THIS, RETURN, CALL = 0x18800, 0x18400, 0x20000, 0x966478
SEED = 228
REGS = "EAX ECX EDX EBX ESP EBP ESI EDI EFLAGS EIP".split()
IDS = [getattr(x86, f"UC_X86_REG_{reg}") for reg in REGS]
BOUNDARIES = [(0, 0), (1, 1), (0xFFFFFFFF, 0x3F800000), (0x7FFFFFFF, 0),
              (0x80000000, 0x80000000), (0x7F800000, 0x40000000),
              (0xFF800000, 0x3F800000), (0x7FC00000, 0x40000000),
              (0x3F800000, 0x33800000), (0x7F7FFFFF, 0x7F7FFFFF)]


@dataclass(frozen=True)
class Block:
    rva: int
    sizes: tuple
    digest: str

    @property
    def pc(self):
        return BASE + self.rva


BLOCKS = {
    "entry": Block(ENTRY, (2, 5, 5), "9cb1136db6a54290ae5a9457c4ed640df667222b496f425df838a13592527df2"),
    "integer": Block(0x1101E0, (4, 3, 3, 1), "a67aa67b827972e0f171cf23d315c55ef06b0718f78ca25e792df035296d71b6"),
    "copy": Block(0xF00B0, (4, 2, 4, 2, 1), "3c722b187883ad8a5f3eba668e8aaf3351b98e152718b9772a8e499608ec27ed"),
    "x87": Block(0x21C110, (4, 6, 6, 3), "968806f9b2df3166bbabcc93275af9a6eb1d7bb37a38bd3a1321092193b94fb3"),
    "caller": Block(0x1D30D0, (5, 1, 5, 1, 1), "eb8af9a26660cee19f656b7f0dfd7abc192518efb30c8f17dd66c546b21dbeac"),
    "callee": Block(0x13BD30, (6, 4, 1), "47c58a6fd8684d6230797fc6dc152523d2ff768295f6e0fa59bb1b794010a815"),
}


def code(image, block):
    raw = image.data[block.rva:block.rva + sum(block.sizes)]
    require(hashlib.sha256(raw).hexdigest() == block.digest, f"block changed at {hx(block.rva)}")
    return raw


def generate(image, kit, adapter):
    from recompcore.translate import translate_block
    engine = kit.Translator(image, set(), SimpleNamespace(eager_flags=True, x87_direct=True))
    lines = ['#include "x86.h"', '#include "intrinsics.h"', PRELUDE]
    cases = []
    for name, block in BLOCKS.items():
        code(image, block)
        run = []
        rva = block.rva
        for size in block.sizes:
            run.append((rva, size))
            rva += size
        if name == "entry":
            # Stop at the external CALL after the generated push of the continuation.
            lines.append("#define recomp_call(c, target) do { (c)->eip = (target); return; } while (0)")
        translated = translate_block(kit, engine, run)
        require(bool(translated), f"empty translation for {name}")
        lines.extend(adapter.adapt(translated))
        if name == "entry":
            lines.append("#undef recomp_call")
        cases.append(f"case {block.pc}: fn_{block.pc:08x}(c); return;")
    lines.extend(["void dispatch(X86 *c) { switch (c->eip) {", *cases,
                  "default: __builtin_trap(); } }", (HERE / "driver.cpp").read_text()])
    return "\n".join(lines)


def vectors():
    rng = random.Random(SEED)
    return BOUNDARIES + [(rng.getrandbits(32), rng.getrandbits(32)) for _ in range(24)] + [
        (0x7F800000, 0), (0x7F800000, 0xFF800000),
        (0xFFC00005, 0x7FC00001), (0x7FC00001, 0xFFC00005),
        (0xFFC00003, 0x7FC00003), (0x7FC00003, 0xFFC00003),
        (0x3F800000, 0xFFC00007), (0xFFC00007, 0x3F800000),
    ]


def fixture(name, index):
    x, y = vectors()[index]
    rng = random.Random(SEED + index)
    initial = [rng.getrandbits(32) for _ in range(8)] + [0x202 | (x & 0xCD5)]
    initial[1], initial[4] = THIS, ESP
    data = [bytearray([0xA5]) * 4096 for _ in PAGES]
    struct.pack_into("<III", data[0], ESP - PAGES[0], RETURN, x, y)
    struct.pack_into("<I", data[0], 0x648, y)
    struct.pack_into("<I", data[1], 0x588, x)
    struct.pack_into("<I", data[1], 0x338, y)
    if name == "copy":
        struct.pack_into("<II", data[0], 0x804, THIS + 1, THIS + 11)
        struct.pack_into("<I", data[0], 0x401, x)
    return dict(pc=BLOCKS[name].pc, initial=initial, memory=[b64encode(p).decode() for p in data])


def st0_bits(machine, top):
    significand, exponent = machine.reg_read(x86.UC_X86_REG_FP0 + top)
    sign = exponent >> 15
    exp = exponent & 0x7FFF
    if exp == 0x7FFF:
        # Preserve the high payload bits when converting x87 special values.
        return (sign << 63) | (0x7FF << 52) | ((significand & ((1 << 63) - 1)) >> 11)
    value = math.ldexp(float(significand), exp - 16383 - 63)
    return int.from_bytes(struct.pack("<d", -value if sign else value), "little")


def reference(image, name, case):
    cpu = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
    pcs = []
    for part in ([name, "callee"] if name == "caller" else [name]):
        block = BLOCKS[part]
        cpu.mem_map(block.pc & ~4095, 4096, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        cpu.mem_write(block.pc, code(image, block))
        pc = block.pc
        for size in block.sizes:
            pcs.append(pc)
            pc += size
    if name == "caller":
        pcs = pcs[:3] + pcs[5:] + pcs[3:5]
    for page, data in zip(PAGES, case["memory"]):
        cpu.mem_map(page, 4096, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        cpu.mem_write(page, b64decode(data))
    for reg, value in zip(IDS, case["initial"]):
        cpu.reg_write(reg, value)
    cpu.reg_write(x86.UC_X86_REG_FPCW, 0x37F)
    cpu.reg_write(x86.UC_X86_REG_FPTAG, 0xFFFF)
    writes = [0xFFFFFFFF, 0]

    def write(_, access, addr, size, value, user):
        writes[0] = min(writes[0], addr)
        writes[1] = max(writes[1], addr + size)

    cpu.hook_add(uc.UC_HOOK_MEM_WRITE, write)
    trace = []
    cpu.hook_add(uc.UC_HOOK_CODE, lambda _, pc, *args: trace.append(pc))
    stop = CALL if name == "entry" else RETURN
    cpu.mem_map(stop & ~4095, 4096, uc.UC_PROT_EXEC)
    cpu.emu_start(case["pc"], stop, count=len(pcs) + 1)
    require(trace == pcs and cpu.reg_read(IDS[-1]) == stop, f"unexpected x86 path for {name}")
    top = (cpu.reg_read(x86.UC_X86_REG_FPSW) >> 11) & 7
    bits = st0_bits(cpu, top) if top else 0
    regs = [cpu.reg_read(reg) for reg in IDS] + [top, cpu.reg_read(x86.UC_X86_REG_FPCW),
                                                bits & 0xFFFFFFFF, bits >> 32]
    return dict(regs=regs + writes, memory=[b64encode(cpu.mem_read(p, 4096)).decode() for p in PAGES])


def compare(name, expected, actual):
    if "trap" in actual:
        return {"trap": actual["trap"]}
    differences = {}
    for field, a, b in zip(REGS + ["TOP", "CW", "ST0.lo", "ST0.hi", "writeStart", "writeEnd"], expected["regs"], actual["regs"], strict=True):
        if field == "EFLAGS" and name == "integer":
            a, b = a & ~16, b & ~16  # AND leaves AF undefined.
        if field.startswith("ST0") and expected["regs"][10] == 0:
            continue
        if a != b:
            differences[field] = [hx(a), hx(b)]
    for page, a, b in zip(PAGES, expected["memory"], actual["memory"], strict=True):
        for i, (x, y) in enumerate(zip(b64decode(a), b64decode(b), strict=True)):
            if x != y:
                differences[hx(page + i)] = [x, y]
    return differences


def run(sample=None, index=None):
    image, kit, path = load()
    pairs = [(name, i) for name in BLOCKS if sample in (None, name)
             for i in range(len(vectors())) if index in (None, i)]
    require(bool(pairs), "no cases selected")
    cases = [fixture(*pair) for pair in pairs]
    expected = [reference(image, name, case) for (name, _), case in zip(pairs, cases)]
    report = dict(command=".venv/bin/python -m tools.diff.run", seed=SEED, unicorn=uc.__version__, executable=image.core_module.digest,
                  pages=list(map(hx, PAGES)), vectorsSha256=hashlib.sha256(json.dumps(cases).encode()).hexdigest(),
                  blocks={name: dict(rva=hx(b.rva), sizes=b.sizes, sha256=b.digest,
                                     stopVA=hx(CALL if name == "entry" else RETURN))
                          for name, b in BLOCKS.items()}, builds={})
    with tempfile.TemporaryDirectory() as tmp:
        source, wasm = Path(tmp)/"run.cpp", Path(tmp)/"run.wasm"
        try:
            adapter = X87Adapter(path)
            source.write_text(generate(image, kit, adapter))
            report["x87Adaptations"] = adapter.counts
        except Exception as error:
            report["translationError"] = dict(type=type(error).__name__, message=str(error))
            return report
        for level in ("-O0", "-O2"):
            subprocess.run(["em++", level, "-std=c++20", "-I", path/"runtime", source, "--no-entry",
                            "-sSTANDALONE_WASM", "-sINITIAL_MEMORY=32MB",
                            "-sEXPORTED_FUNCTIONS=_registers,_guest,_evaluate", "-o", wasm], check=True)
            output = subprocess.check_output(["node", HERE/"run.mjs", wasm], text=True,
                                             input=json.dumps(dict(pages=PAGES, cases=cases)))
            failures = []
            for (name, i), ref, line in zip(pairs, expected, output.splitlines(), strict=True):
                diff = compare(name, ref, json.loads(line))
                if diff:
                    failures.append(dict(sample=name, index=i, differences=diff))
            report["builds"][level] = dict(cases=len(cases), passed=len(cases) - len(failures), failures=failures)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sample", choices=BLOCKS)
    parser.add_argument("--index", type=int, choices=range(len(vectors())))
    parser.add_argument("--check", type=Path, help="check reproducibility, including recorded failures")
    args = parser.parse_args()
    result = run(args.sample, args.index)
    rendered = json.dumps(result, indent=2, sort_keys=True)
    if "translationError" in result:
        print(rendered)
        raise SystemExit(1)
    if args.check:
        if json.loads(rendered) != json.loads(args.check.read_text()):
            parser.error("differential report changed, rerun without --check to inspect")
        for level, build in result["builds"].items():
            print(level, build["passed"], "passed,", len(build["failures"]), "recorded differences")
        return
    print(rendered)
    if any(build["failures"] for build in result["builds"].values()):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
