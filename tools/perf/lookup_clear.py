"""Specialize just the 93-slot TLS clear in the cold-spike single-run engine."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER, ZONE


REP = '    rep_stosd(c);  /* 0041cdb7 STOSD.REP */'
FILL = '''    if (!c->eflags_df && !(g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) &&
        g_mem == arena && c->r[7] >= GUEST_NULL_LIMIT+4u && c->r[7] <= GUEST_SIZE-372u) {
        __builtin_memset(RECOMP_GUEST_BASE + c->r[7], 0, 372u);
        c->r[7] += 372u;
        c->r[1] = 0;
    } else {
    ''' + REP + '''
    }'''
ROUTER = 'static __attribute__((always_inline)) bool calls_region('
CALL = 'return zone_0041cc00(c,va,left,prev);'


def specialize(regions):
    # visits already links both edges. Retain the translated CMP, XOR (including
    # AF), owner write and node reload: even a node inside the TLS span is legal.
    header, body = regions.split(HEADER, 1)
    helpers, *zones = body.split(ZONE)
    group = [zone for zone in zones if zone.startswith('0041cc00(')]
    require(len(group) == 1, 'missing or duplicate lookup zone')
    zone = group[0]
    edges = '''        hot_0041cda2(c);
        prev=0x41cda2u;
        if (!left || reob_fault) return true;
        if (c->eip == 0x41cdaau) { --left; goto L_0041cdaa; }
        if (c->eip == 0x41cdbfu) { --left; goto L_0041cdbf; }
        return true;
    case 0x41cdaau:
    L_0041cdaa:
        hot_0041cdaa(c);
        prev=0x41cdaau;
        if (!left || reob_fault) return true;
        if (c->eip == 0x41cdbfu) { --left; goto L_0041cdbf; }
        return true;
    case 0x41cdbfu:
    L_0041cdbf:
        hot_0041cdbf(c);'''
    require(zone.count(edges) == 1, 'unexpected lookup budget or continuation')
    entries = [item for item in helpers.split(HEADER) if int(item[:8], 16) & ~511 == 0x41cc00]
    clear = [item for item in entries if item.startswith('0041cdaa(')]
    require(len(clear) == 1 and all(clear[0].count(s) == 1 for s in (
        'c->r[1] = 0x5du;', 'c->r[0] ^ c->r[0]', 'c->r[7] = (c->r[6] + 0x10u);',
        REP, 'wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));')), 'unexpected lookup clear')
    extra = ''.join(HEADER + (item.replace(REP, FILL) if item == clear[0] else item) for item in entries)
    extra += ZONE.replace('zone_', 'lookup_zone_') + zone
    return header, extra.replace('hot_', 'lookup_hot_')


def transform(driver, regions):
    header, extra = specialize(regions)
    require(header and driver.count(header) == driver.count(ROUTER) == 1 and
            driver.count('uint32_t run(uint32_t budget) {') == 1 and 'run_prefix' not in driver and
            'lookup_zone_0041cc00' not in driver, 'unexpected lookup driver')
    start = driver.index(ROUTER)
    end = driver.index('\n}\n', start) + 3
    active = driver[start:end]
    require(active.count(CALL) == 1, 'unexpected active lookup route')
    proto = 'bool lookup_zone_0041cc00(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    return (driver[:start] + proto + active.replace(CALL, CALL.replace('zone_', 'lookup_zone_')) +
            driver[end:] + '\n' + extra)


def rewrite(source, late):
    require(late, 'expected cold-spike late prefix')
    cold_spike.rewrite(source, True)
    m = snapshot(source)
    require(m['files']['regions.cpp'] == 'e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
            and m['sources'][-1] == 'prefix.cpp' and 'run' in m['exports'] and 'run_prefix' not in m['exports'],
            'unexpected cold-spike snapshot')
    driver = source / 'driver.cpp'
    driver.write_text(transform(driver.read_text(), (source / 'regions.cpp').read_text()))
    m['files'][driver.name] = sha(driver)
    m['generator']['tools/perf/lookup_clear.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', required=True, type=Path)
    print(json.dumps(build_trial(parser.parse_args().output, True, rewrite, late_prefix=True)))
