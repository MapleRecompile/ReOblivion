"""Fold consecutive failed list comparisons in the seven-path cold router."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import compose_cold, stack_trial

DRIVER = '3a652de14a4d09425632a26017bd524f8e44c4705d8f3eddc97ca4d2132476b9'
FULL = 'de112dd2c70560930a4a346a7aeec2e42dbb77e219b0a0ace27436eec7a7ecb2'
LEAN = '7059923b76d058f8fa73e5332d563f3b846a0f933e3f58558b85e2a1900cd7b0'
PREFIX = '1809b1681c920fcf16aa8ce87ac24235c80540c0d58dcfb16fc8572ac279852e'
INC = Path(__file__).with_suffix('.inc')
SHARD = '0900aed236bc7105b7810eaca024c8028d49549d591a2af7f91c67e9ea95a764'
ROUTER = 'bool cold_spike(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {'
GUARD = '    if (g_watch_len|g_dirty_count|recomp_frame_watch) return false;'


def transform(code):
    original = ROUTER+'\n'+GUARD+'\n    switch (va>>9) {'
    require(code.count(original) == 1 and 'list_miss(' not in code, 'unexpected cold router')
    hook = '''    if (va==0x467c50u && list_miss(c,left,prev)) return true;'''
    return code.replace(original, INC.read_text()+'\n'+ROUTER+'\n'+GUARD+'\n'+hook+'\n    switch (va>>9) {')


def rewrite(source, paired):
    compose_cold.rewrite(source, paired, combined_transform=True)
    m = snapshot(source)
    path = source/'prefix.cpp'
    require(sha(source/'src/blocks_00065fdf.cpp') == SHARD and
            m['files']['driver.cpp'] == DRIVER and m['files']['prefix.cpp'] == sha(path),
            'changed seven-path blocks')
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    for tool in (Path(__file__), INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    print(json.dumps(stack_trial.build_trial(cli.parse_args().output, True, rewrite, late_prefix=True)))
