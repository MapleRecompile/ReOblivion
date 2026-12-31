"""Validate the separate 0x100 console family in the pinned English player."""
from hashlib import sha256

from tools.analyze.evidence import DATA, RDATA, TEXT, inside, word
from tools.analyze.pe import BASE, require


TABLE = 0x6b6ee0
COUNT = 0x83
DIGEST = '957de80d24d631ae04c211bdf498bf2915aab34eee348769c18d77ad4d04580e'


def console_commands(image):
    data = image.data
    def instructions(start, end):
        return {pc-BASE: (op, args) for pc, _, op, args in
                image.md.disasm_lite(data[start:end], BASE+start)}

    lookup = instructions(0xf2ad0, 0xf2af5)
    require(lookup.get(0xf2ad6) == ('cmp', 'ecx, 0x100') and
            lookup.get(0xf2adc) == ('jl', '0x4f2af5') and
            lookup.get(0xf2ade) == ('cmp', 'ecx, 0x183') and
            lookup.get(0xf2ae4) == ('jge', '0x4f2af5') and
            lookup.get(0xf2ae6) == ('lea', 'eax, [ecx + ecx*4 - 0x500]') and
            lookup.get(0xf2aed) == ('lea', 'eax, [eax*8 + 0xab6ee0]'),
            'changed console lookup')
    execute = instructions(0x10cb94, 0x10cbc7)
    require(execute.get(0x10cb99) == ('mov', 'ecx, dword ptr [eax + 0x18]') and
            execute.get(0x10cbc2) == ('call', 'ecx') and
            execute.get(0x10cbc4) == ('add', 'esp, 0x20'), 'changed console execute call')
    require(inside(DATA, TABLE, COUNT*40) and
            sha256(data[TABLE:TABLE+COUNT*40]).hexdigest() == DIGEST, 'changed console table')
    targets = set()
    for i in range(COUNT):
        p = TABLE+40*i
        name = word(data, p)-BASE
        flags, args, target = (word(data, p+k) for k in (16, 20, 24))
        count = flags >> 16
        require(inside(RDATA, name, 32) and 0 < data[name:name+32].find(b'\0') < 32 and
                word(data, p+8) == 0x100+i and flags & 65535 in (0, 1) and count <= 6 and
                (inside(DATA, args-BASE, 12*count) if count else args == 0) and
                inside(TEXT, target-BASE) and not target%16 and
                word(data, p+28) == 0x4f3d90 and not word(data, p+32),
                f'bad console command {0x100+i:#x}')
        targets.add(target-BASE)
    require(len(targets) == 129, 'unexpected console handlers')
    return sorted(targets)


def command_parsers(image):
    # MessageBox, Message and EssentialDeathReload use two specialized
    # parsers. The rest share the console parser at 0x4f3d90.
    table, count = 0x6b8380, 363
    require(sha256(image.data[table:table+count*40]).hexdigest() ==
            '52f26d09fda47da2690f8fdb12597821520656fd7a2eaa03da9df528b7fd1fbe',
            'changed script command table')
    parsers = {word(image.data, table+40*i+28)-BASE for i in range(count)}
    require(parsers == {0xf3d90, 0xf6590, 0xf65b0}, 'changed command parsers')
    return sorted(parsers)
