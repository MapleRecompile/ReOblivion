"""Test the downloaded ZIP on Linux and Windows without an installed game."""
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import socket
import subprocess
import sys
import tempfile
import time
from urllib.error import HTTPError
from urllib.request import build_opener, ProxyHandler, Request
from zipfile import ZipFile

windows = os.name == 'nt'
launcher = ['cmd.exe', '/d', '/c', 'start.bat'] if windows else ['./start.sh']
http = build_opener(ProxyHandler({}))


def test(root, archive):
    with ZipFile(archive) as z:
        names = z.namelist()
        assert len(names) == len(set(names))
        assert [n for n in names if n.startswith('oblivion/')] == ['oblivion/']
        assert not any(re.search(r'(^generated/|\.(?:dll|exe|img|esm|esp|bsa|ini|ess|pack|mp3)$)', n, re.I) for n in names)
        assert z.getinfo('start.sh').external_attr >> 16 & 0o111
        z.extractall(root)
    (root / 'start.sh').chmod(0o755)
    build = root / 'build/web'
    player = build / 'player.json'
    config = json.loads(player.read_bytes())
    assert len(config['files']) == 65 and all(f['role'] == 'playerAssets' for f in config['files'])
    digest = sha256((build / 'oblivion.wasm').read_bytes()).hexdigest()
    assert digest == config['wasm']['sha256']
    assert (build / 'SHA256SUMS').read_text().split() == [digest, 'oblivion.wasm']
    subprocess.run(['node', Path(__file__).resolve().with_name('source_boot.mjs'), build], cwd=root, check=True)
    menu = (root / 'web/host/menu_blocks_local.mjs').read_text().split("'")[1]
    assert sha256(base64.b64decode(menu)).hexdigest() == '7f3ee06c33c2e77897cef015e53fdaf4e7ebe0c9bb197d8561bd52267bbee564'
    with socket.socket() as sock:
        sock.bind(('127.0.0.1', 0))
        port = sock.getsockname()[1]
    env = dict(os.environ, CI='1', REOBLIVION_PORT=str(port), REOBLIVION_GAME_DIR='')
    def fails(message):
        proc = subprocess.run(launcher, cwd=root, env=env, capture_output=True, timeout=20)
        assert proc.returncode == 1 and message in proc.stdout + proc.stderr, proc
    fails(b'Oblivion_default.ini')

    # Use only synthetic files in the disposable extracted copy.
    data = bytes(range(256)) * 257
    folder = root / 'Game Files' / 'data'
    folder.mkdir(parents=True)
    item = folder / 'Sample.txt'
    env['REOBLIVION_GAME_DIR'] = str(folder.parent)
    config['files'] = [dict(path='Data/Sample.txt', bytes=len(data), sha256=sha256(data).hexdigest())]
    player.write_text(json.dumps(config), encoding='utf8')
    item.write_bytes(bytes(len(data)))
    fails(b'SHA-256 mismatch')
    item.write_bytes(data)
    proc = subprocess.Popen(launcher, cwd=root, env=env)
    def get(path, headers=None, status=200):
        req = Request(f'http://127.0.0.1:{port}'+path, headers=headers or {})
        try:
            resp = http.open(req, timeout=25)
        except HTTPError as e:
            resp = e
        with resp:
            assert resp.status == status, (path, resp.status)
            return resp.read()
    try:
        for _ in range(150):
            assert proc.poll() is None, 'Launcher exited unexpectedly'
            try:
                assert b'/web/play.mjs' in get('/')
                break
            except OSError:
                time.sleep(.1)
        else:
            raise TimeoutError('Launcher did not start')
        profile = json.loads(get('/profile'))
        version = profile['assetVersion']
        assert get(f'/asset/{version}/0/1') == data[65536:]
        get('/asset/1/0', status=416)
        get('/asset/0/0', {'Origin':'https://invalid.example'}, 403)
        get('/oblivion/Data/Sample.txt', status=404)
        for path in names:
            if path.endswith(('.mjs','.js','.css')) and (not path.startswith('tools/') or path=='tools/bink_fixture.mjs'):
                assert get('/'+path) == (root / path).read_bytes(), path
        assert sha256(get('/game.wasm')).hexdigest() == digest
        release = json.loads(get('/stream/release.json'))
        assert release['wasmSha256'] == digest
        catalog = json.loads(get('/stream/catalog/'+release['catalog']+'.json'))
        obj = '/stream/engine/'+catalog['objects'][0][0]+'.pack'
        assert len(get(obj, {'Range':'bytes=0-63'}, 206)) == 64
        get(obj, {'Range':'bytes=0-200000'}, 416)
        assert get('/vendor/zstd.wasm').startswith(b'\x00asm')
        print('Player ZIP verified', flush=True)
    finally:
        if windows:
            subprocess.run(['taskkill', '/PID', str(proc.pid), '/T', '/F'], check=False)
        else:
            proc.terminate()
        proc.wait(timeout=10)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(prefix='ReOblivion ZIP ') as folder:
        test(Path(folder), Path(sys.argv[1]))
