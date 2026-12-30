"""Probe the two guarded virtual calls and missing bitmap at 004d8220."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import compose_cold, route_engine
from tools.perf.stack_trial import build_trial

CANDIDATE = '2efa4d6e403809ba20615e6a9aa1018c9f51a0df8ef455c819caa2d6f75cada0'
DRIVER = '3a652de14a4d09425632a26017bd524f8e44c4705d8f3eddc97ca4d2132476b9'
INC = Path(__file__).with_suffix('.inc')
CONTROL = """
static unsigned __attribute__((address_space(1))) object_enabled,object_runs,object_calls,object_hits;
extern "C" void object_select(unsigned on) { object_enabled=on!=0; }
extern "C" unsigned object_count() { return object_hits; }
extern "C" unsigned object_attempts() { return object_calls; }
extern "C" void route_select(unsigned on) { object_select(on); }
extern "C" unsigned route_count() { return object_runs; }
"""


def transform(driver, *, release=False):
    inline = 'static __attribute__((always_inline)) bool inline_zone_004d8200('
    outer = '__attribute__((noinline)) bool arena_zone_004d8200('
    marker = '    L_004d8220:\n        hot_004d8220(c);'
    kernel = route_engine.KERNEL
    require(driver.count(inline)==driver.count(outer)==driver.count(kernel)==1 and
            driver.count(marker)==3 and driver[driver.index(inline):].count(marker)==2 and 'object_chain(' not in driver, 'unexpected object routes')
    for name in (inline, outer):
        start = driver.index(name)
        require(driver[start:driver.index('\n}', start)].count(marker)==1, 'missing object case')
    hook = """    L_004d8220:
        if (object_enabled) {
            ++object_calls;
            if (object_chain(c,left,prev)) {
                ++object_hits;
                return true;
            }
        }
        hot_004d8220(c);"""
    # Do not alter the inactive stack-only definition, which shares its label.
    pos = driver.index(inline)
    helper = INC.read_text()
    if release:
        # Adding a function here renumbers the cold calls in the streamed module.
        marker_decl = 'static __attribute__((noinline)) bool object_chain('
        require(helper.count(marker_decl) == 1, 'unexpected object helper')
        helper = helper.replace(marker_decl, 'static __attribute__((always_inline)) inline bool object_chain(')
        hook = """    L_004d8220:
        if (object_chain(c,left,prev)) return true;
        hot_004d8220(c);"""
    code = driver[:pos] + helper+'\n'+driver[pos:].replace(marker, hook)
    if release:
        return code
    return CONTROL + code.replace(kernel, kernel+'\n    object_runs+=object_enabled;')


def rewrite(source, paired):
    compose_cold.rewrite(source, paired, combined_transform=True)
    m = snapshot(source)
    path = source/'driver.cpp'
    require(m['files'][path.name] == sha(path) == DRIVER, 'unexpected seven-path driver')
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['object_select','object_count','object_attempts','route_count','route_select'])
    for tool in (Path(__file__), INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    print(json.dumps(build_trial(cli.parse_args().output, True, rewrite, late_prefix=True)))
