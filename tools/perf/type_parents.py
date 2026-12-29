"""Count dynamic-cast callers and the two name-scan loops separately."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import type_scan
from tools.perf.stack_trial import build_trial

SLOTS = 96
SITES = (0x961899, 0x961637, 0x9616d1)
MAP = '9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778'


def callers():
    path = ROOT / 'generated/post/source-map.json'
    require(sha(path) == MAP, 'unexpected source map')
    result = {}
    with path.open() as stream:
        for line in stream:
            if '"targets":["0x0056183E"' not in line or '"exit":"call"' not in line:
                continue
            row = json.loads(line.split(':', 1)[1].rstrip(',\n'))
            pc = 0x400000 + int(row['endRva'], 16)
            require(row['targets'] == ['0x0056183E', row['endRva']] and pc not in result,
                    'unexpected cast continuation')
            result[pc] = int(row['guestVA'], 16)
    require(len(result) > 1500, 'missing cast callers')
    return result


# Explicit globals keep the histogram out of the guest and module data.
# Tag 0 counts the helper call. Tags 1 and 2 count the actual comparisons.
PROBE = r"""
#define CAST_SLOTS(X) @SLOTS@
#define CAST_GLOBAL __attribute__((address_space(1)))
#define CAST_VAR(i) static volatile uint64_t CAST_GLOBAL cast_slot##i;
CAST_SLOTS(CAST_VAR)
static volatile unsigned CAST_GLOBAL cast_dropped;
extern "C" void cast_clear() {
#define CAST_CLEAR(i) cast_slot##i=0;
    CAST_SLOTS(CAST_CLEAR)
    cast_dropped=0;
}
extern "C" uint64_t cast_get(unsigned index) {
#define CAST_LOAD(i) uint64_t v##i=cast_slot##i;
    CAST_SLOTS(CAST_LOAD)
#define CAST_GET(i) if (index==i) return v##i;
    CAST_SLOTS(CAST_GET)
    return cast_dropped;
}
#define CAST_PUT(i) static __attribute__((noinline)) void cast_put##i(uint64_t v) { cast_slot##i=v; }
CAST_SLOTS(CAST_PUT)
static __attribute__((noinline)) void cast_record(unsigned key) {
#define CAST_ENTRY(i) { uint64_t v=cast_slot##i; if (!v || unsigned(v)==key) { \
    cast_put##i((v?v:key)+(1ull<<32)); return; } }
    CAST_SLOTS(CAST_ENTRY)
    ++cast_dropped;
}
static inline void observe_cast(X86* c,unsigned stage) {
    unsigned bp=c->r[5],pc=0;
    // The inner function saves the CRT frame pointer and returns to 96189f.
    if (g_mem==arena && !reob_fault && bp>=GUEST_NULL_LIMIT && bp<=GUEST_SIZE-8u) {
        if (stage) bp=rd32(bp+4u)==0x96189fu?rd32(bp):0u;
        if (bp>=GUEST_NULL_LIMIT && bp<=GUEST_SIZE-8u) {
            unsigned ret=rd32(bp+4u);
            if (ret>=0x401000u && ret<0x975000u) pc=ret;
        }
    }
    cast_record((stage<<24)|pc);
}
""".replace('@SLOTS@', ' '.join(f'X({i})' for i in range(SLOTS)))


def transform(driver):
    require(driver.count(type_scan.ZONE) == 1 and 'observe_cast' not in driver, 'expected type scan zone')
    driver = driver.replace(type_scan.ZONE, PROBE + type_scan.ZONE)
    for stage, pc in enumerate(SITES):
        anchor = f'    L_{pc:08x}:\n        hot_{pc:08x}(c);'
        require(driver.count(anchor) == 1, 'missing cast counter site')
        driver = driver.replace(anchor, anchor + f'\n        observe_cast(c,{stage}u);')
    return driver


def rewrite(source, paired):
    type_scan.rewrite(source, paired, control=True)
    m = snapshot(source)
    path = source / 'driver.cpp'
    require(m['files']['source-map.json'] == MAP, 'unexpected cast sites')
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['cast_get', 'cast_clear'])
    m['generator']['tools/perf/type_parents.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    print(json.dumps(build_trial(cli.parse_args().output, True, rewrite, late_prefix=True)))
