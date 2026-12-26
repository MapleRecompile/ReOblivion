"""Reproduce the first device boundary in three independent Node processes."""
import argparse
import json
import os
from pathlib import Path
import subprocess

from tools.analyze.pe import CONFIG, PROFILE, REPORT, ROOT, require
from tools.build_client import snapshot, sha


def check(image, report=False, browser_report=None):
    source = ROOT/'generated/post'
    build = ROOT/'build/post'
    manifest = snapshot(source)
    require(manifest['profile'] == PROFILE and
            manifest['postWindowSha256'] == sha(CONFIG/'post-window.json') and
            manifest['observedSha256'] == sha(CONFIG/'observed.json'), 'stale post export')
    receipt = json.loads((build/'objects.json').read_bytes())
    digest = sha(build/'oblivion.wasm')
    require(receipt['profile'] == PROFILE and receipt['wasm']['sha256'] == digest, 'changed binary')
    env = dict(os.environ, REOBLIVION_IMAGE=str(image.resolve()))
    command = ['node', 'tests/host/load_icon.mjs', '--window', '--evidence']
    def run(extra=()):
        result = subprocess.run([*command, *extra], check=True, cwd=ROOT, env=env,
                                capture_output=False, stdout=subprocess.PIPE, timeout=90)
        data = json.loads(result.stdout)
        require(data['wasmSha256'] == digest and data['result']['stop'] == 'DirectInput8Create',
                'unexpected build or stop')
        return data

    attempts = [run() for _ in range(3)]
    first = attempts[0]
    require(all(trial == first for trial in attempts), 'different process state at first device')
    vanilla = run(['--vanilla'])
    require(vanilla['result'] == first['result'] | dict(pluginListBytes=0) and
            vanilla['evidence'] == first['evidence'], 'plugin list changed initialization')
    if browser_report:
        browser = json.loads(browser_report.read_bytes())
        require(browser['engine']['wasmSha256'] == digest and browser['result'] == first['result'],
                'inconsistent browser build or device checkpoint')
    result = dict(profile=PROFILE, executableSha256=manifest['executable'],
                  manifestSha256=sha(source/'manifest.json'), nodeProcesses=len(attempts),
                  vanillaControl=vanilla['result'], **first)
    if browser_report:
        result['browserReportSha256'] = sha(browser_report)
    if report:
        (REPORT/'first-device.json').write_text(json.dumps(result, sort_keys=True, indent=2)+'\n')
    print(json.dumps(result))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--image', type=Path, required=True)
    cli.add_argument('--browser-report', type=Path)
    cli.add_argument('--report', action='store_true')
    args = cli.parse_args()
    check(args.image, args.report, args.browser_report)
