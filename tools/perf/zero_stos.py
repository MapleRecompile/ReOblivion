"""Trial a guarded zero REP STOSD on the cold-spike dispatcher."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.stack_trial import build_trial


# Keep the original MOVS overlap checks and the element loop on every miss.
# Check the entire span before writing so a fault still reports partial progress.
FILL = """    if (stos == 1 && width == 4 && !c->r[R_EAX] && !c->eflags_df &&
        !g_watch_len && !g_dirty_count && !recomp_frame_watch && g_mem == arena) {
        const uint64_t bytes = uint64_t(c->r[R_ECX]) * 4;
        const uint32_t dst = c->r[R_EDI];
        if (bytes >= RECOMP_REP_BULK_MIN && bytes <= GUEST_SIZE &&
            dst >= GUEST_NULL_LIMIT && dst <= GUEST_SIZE - bytes) {
            const uint32_t n = uint32_t(bytes);
            __builtin_memset(RECOMP_GUEST_BASE + dst, 0, n);
            c->r[R_EDI] += n;
            c->r[R_ECX] = 0;
            return 1;
        }
    }
"""


def rewrite(source, paired):
    cold_spike.rewrite(source, paired)
    manifest = snapshot(source)
    path = source / 'driver.cpp'
    driver = path.read_text()
    hook = (ROOT / 'runtime/rep_movs.inc').read_text()
    marker = '    if (stos || c->eflags_df ||'
    require(driver.count(hook) == 1 and hook.count(marker) == 1, 'unexpected bulk hook')
    path.write_text(driver.replace(hook, hook.replace(marker, FILL + marker)))
    manifest['files'][path.name] = sha(path)
    manifest['generator']['tools/perf/zero_stos.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', required=True, type=Path)
    print(json.dumps(build_trial(parser.parse_args().output, True, rewrite, late_prefix=True)))
