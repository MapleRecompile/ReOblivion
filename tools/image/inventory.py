"""Lock a new input once, or verify and stage just the pinned translation inputs."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys
import tempfile

if __package__ in (None, ''):
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from tools.core_loader import ROOT, PROFILE
from tools.image.resources import inspect_resources
from tools.image.source import open_source

CHUNK = 4 << 20


def role(name):
    key = name.casefold()
    if key == 'oblivion.exe':
        return 'translationInputs'
    if key == 'oblivion_default.ini' or key.startswith('data/'):
        if key.endswith(('.exe', '.dll', '.asi', '.bat', '.cmd', '.com', '.ps1')):
            raise ValueError(f'Unexpected native content in player data: {name}')
        return 'playerAssets'
    return 'referenceOnly'


def collect(source):
    inventory = {}
    for name, meta in source.files.items():
        digest = hashlib.sha256()
        for offset in range(0, meta.size, CHUNK):
            n = min(CHUNK, meta.size - offset)
            data = source.read_at(name, offset, n)
            if len(data) != n:
                raise ValueError(f'Short read {name} at {offset}')
            digest.update(data)
        inventory[name.casefold()] = dict(path=name, bytes=meta.size, fatTime=meta.fat_time,
                                          sha256=digest.hexdigest(), role=role(name))
    return inventory


def compare(expected, actual, players_only=False):
    wanted = {k: v for k, v in expected.items()
              if not players_only or v['role'] == 'playerAssets'}
    differences = []
    for key in sorted(wanted.keys() | actual.keys()):
        if key not in wanted:
            differences.append('unexpected ' + key)
        elif key not in actual:
            differences.append('missing ' + key)
        else:
            for field in ('bytes', 'sha256', 'role'):
                if wanted[key][field] != actual[key][field]:
                    differences.append(f'{key} {field}: {actual[key][field]}')
    if differences:
        raise ValueError('Input lock mismatch:\n' + '\n'.join(differences))


def stage(source, files, output):
    output.mkdir(parents=True, exist_ok=True)
    item = files['oblivion.exe']
    path = output / 'Oblivion.exe'
    if path.exists():
        if path.is_symlink() or hashlib.sha256(path.read_bytes()).hexdigest() != item['sha256']:
            raise ValueError(f'Refusing to overwrite {path}')
        return
    with tempfile.TemporaryDirectory(dir=output) as temp:
        candidate = Path(temp) / path.name
        with candidate.open('xb') as stream:
            for offset in range(0, item['bytes'], CHUNK):
                stream.write(source.read_at(item['path'], offset, CHUNK))
        with candidate.open('rb') as stream:
            if hashlib.file_digest(stream, 'sha256').hexdigest() != item['sha256']:
                raise ValueError('Source changed during staging')
        path.hardlink_to(candidate)


def run(args):
    if not re.fullmatch(r'[a-z0-9][a-z0-9.-]*', args.profile):
        raise ValueError('Invalid profile')
    out = ROOT / 'profiles' / args.profile / 'inputs.lock.json'
    if args.init_lock and (out.exists() or args.players_only):
        raise ValueError('Use a new profile and a complete installation for --init-lock')
    expected = None if args.init_lock else json.loads(out.read_bytes())
    if expected is not None and (expected['schema'] != 1 or expected['profile'] != args.profile):
        raise ValueError('Wrong profile or schema')
    path = args.image or args.game_dir
    with open_source(path, image=bool(args.image)) as source:
        files = collect(source)
        if expected is not None:
            compare(expected['files'], files, args.players_only)
        else:
            for key in ('oblivion.exe', 'oblivion_default.ini', 'data/oblivion.esm'):
                if key not in files:
                    raise ValueError('Missing ' + key)
            if not args.profile.endswith('-' + files['oblivion.exe']['sha256'][:8]):
                raise ValueError('Profile suffix must match main executable SHA-256')
        resources = inspect_resources(source)
        if args.init_lock:
            image = None
            if args.image:
                with path.open('rb') as stream:
                    image = dict(bytes=path.stat().st_size, geometry=source.geometry,
                                 sha256=hashlib.file_digest(stream, 'sha256').hexdigest())
            lock = dict(schema=1, profile=args.profile, files=files, image=image)
            out.parent.mkdir(parents=True, exist_ok=True)
            with out.open('x') as stream:
                json.dump(lock, stream, indent=2, sort_keys=True)
                stream.write('\n')
        if not args.players_only:
            stage(source, files, ROOT / 'build/input' / args.profile)
        counts = {}
        for entry in files.values():
            row = counts.setdefault(entry['role'], dict(files=0, bytes=0))
            row['files'] += 1
            row['bytes'] += entry['bytes']
        summary = dict(profile=args.profile, counts=counts, resources=resources)
        if args.report:
            report = ROOT / 'reports' / args.profile / 'inventory.json'
            report.parent.mkdir(parents=True, exist_ok=True)
            report.write_text(json.dumps(summary, indent=2, sort_keys=True) + '\n')
        print(json.dumps(counts, sort_keys=True), 'BSA entries:', resources['bsa']['entries'],
              'unique shaders:', resources['sdp']['uniqueShaders'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    source = cli.add_mutually_exclusive_group(required=True)
    source.add_argument('--image', type=Path)
    source.add_argument('--game-dir', type=Path)
    cli.add_argument('--profile', default=PROFILE)
    cli.add_argument('--init-lock', action='store_true', help='create a new lock, never replace one')
    cli.add_argument('--players-only', action='store_true', help='verify stripped data directory only')
    cli.add_argument('--report', action='store_true')
    args = cli.parse_args()
    if args.players_only and (args.report or not args.game_dir):
        cli.error('--players-only expects --game-dir without --report')
    run(args)
