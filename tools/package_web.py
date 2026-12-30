"""Create the player ZIP without walking any installation or development build."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build/release'
SOURCE = ROOT / 'generated/release/engine'


def load(path):
    return json.loads(path.read_bytes())


def package(out):
    report = load(BUILD / 'objects.json')
    manifest = load(SOURCE / 'manifest.json')
    profile = manifest['profile']
    config = ROOT / 'profiles' / profile
    wasm = report['wasm']
    if report['profile'] != profile or wasm['sha256'] != load(ROOT / 'tools/perf/dispatch_builds.json')['stack-single']:
        raise ValueError('Unexpected player engine or profile')
    files = [f for f in load(config / 'inputs.lock.json')['files'].values() if f['role'] == 'playerAssets']
    player = dict(profile=profile, wasm=wasm, files=files, imports=load(config / 'imports.json'),
                  layout=load(SOURCE / 'initializers/initializers.json')['layout'])
    entries = {'README.md': ROOT / 'docs/player.md',
               'LICENSE': ROOT / 'LICENSE',
               'build/web/oblivion.wasm': BUILD / 'oblivion.wasm',
               'web/host/menu_blocks_local.mjs': BUILD / 'menu_blocks_local.mjs'}
    for name in ('start.sh', 'start.bat', 'tools/desktop.mjs', 'tools/play_server.mjs',
                 'tools/play_engine.mjs', 'tools/play_packs.mjs', 'tools/play_stops.mjs',
                 'tools/bink_fixture.mjs', 'tests/host/test_plugin.mjs', 'web/play.html',
                 'web/mods/manager.css', 'vendor/d9wg.js', 'vendor/sha2.js', 'vendor/utils.js',
                 'vendor/_md.js', 'vendor/_u64.js', 'vendor/zstd.mjs', 'vendor/zstd.wasm'):
        entries[name] = ROOT / name
    for path in (ROOT / 'web').rglob('*.mjs'):
        entries.setdefault(path.relative_to(ROOT).as_posix(), path)
    for name in ('com', 'managed', 'wait'):
        entries[f'third_party/RecompCore/web/{name}.mjs'] = ROOT / f'vendor/core/{name}.mjs'
    for name in ('kit-LICENSE', 'kit-NOTICE'):
        entries['licenses/' + name] = SOURCE / name
    for name in ('README.md','v86.txt','RecompCore.txt','RecompCore-NOTICES.md','noble-hashes.txt','zstd.txt'):
        entries['licenses/' + name] = ROOT / 'licenses' / name

    def write(name, data):
        info = ZipInfo(name)
        info.create_system = 3
        info.external_attr = (0o100755 if name == 'start.sh' else 0o100644) << 16
        archive.writestr(info, data, compress_type=ZIP_DEFLATED, compresslevel=6)

    out.parent.mkdir(parents=True, exist_ok=True)
    with ZipFile(out, 'w') as archive:
        empty = ZipInfo('oblivion/')
        empty.create_system = 3
        empty.external_attr = (0o40755 << 16) | 0x10
        archive.writestr(empty, b'')
        for name, path in sorted(entries.items()):
            if path.resolve() != path or not path.is_file() or not path.stat().st_size:
                raise ValueError(path)
            data = path.read_bytes()
            if name == 'build/web/oblivion.wasm' and sha256(data).hexdigest() != wasm['sha256']:
                raise ValueError('Stale build')
            if name == 'start.bat':
                data = data.replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')
            write(name, data)
        write('build/web/player.json', json.dumps(player, separators=(',', ':')).encode())
        write('build/web/SHA256SUMS', (wasm['sha256'] + '  oblivion.wasm\n').encode())
    print(out, out.stat().st_size, 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=ROOT / 'build/ReOblivion-wasm.zip')
    package(parser.parse_args().output)
