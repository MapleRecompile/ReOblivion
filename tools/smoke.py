"""Rebuild the pinned Core PE32 fixture in an empty directory on every run."""
import argparse
import base64
import importlib.util
import os
from pathlib import Path
import subprocess
import tempfile

from core_loader import activate
from doctor import chrome


def smoke(browser):
    core, kit = activate()
    os.environ['RECOMP_KIT_ROOT'] = str(kit)
    spec = importlib.util.spec_from_file_location('minimal', core / 'templates/minimal/build.py')
    sample = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(sample)
    with tempfile.TemporaryDirectory(prefix='reob-smoke-') as tmp:
        sample.ROOT = Path(tmp)
        sample.main()
        out = sample.ROOT / 'build/minimal'
        wasm = out / 'sample.wasm'
        node = """
        const {instance} = await WebAssembly.instantiate(
            (await import('node:fs')).readFileSync(process.argv[1]))
        instance.exports._initialize?.()
        if (instance.exports.evaluate(35) !== 42) throw Error('unexpected result')
        """
        subprocess.run(['node', '--input-type=module', '-e', node, wasm], check=True)
        print('Node: 35 + 7 = 42', flush=True)
        if browser:
            page = out / 'index.html'
            data = base64.b64encode(wasm.read_bytes()).decode()
            page.write_text(page.read_text().replace("fetch('sample.wasm')",
                            f"fetch('data:application/wasm;base64,{data}')"))
            result = subprocess.run([chrome(), '--headless', '--no-first-run',
                '--disable-background-networking', '--no-default-browser-check',
                '--user-data-dir=' + tmp + '/chrome', '--virtual-time-budget=5000',
                '--dump-dom', page.as_uri()], capture_output=True, text=True, timeout=35)
            if result.returncode or '<output>35 + 7 = 42</output>' not in result.stdout:
                raise RuntimeError(f'Chrome failed ({result.returncode}): {result.stderr[-500:]}')
            print('Chrome: 35 + 7 = 42')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--browser', action='store_true')
    smoke(cli.parse_args().browser)
