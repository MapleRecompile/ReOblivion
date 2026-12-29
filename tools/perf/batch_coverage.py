"""Offline coverage of possible poll-batch extensions in pan_imports snapshots."""
import argparse
from collections import Counter
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.perf.pan_imports import summarize

SCALARS = {'kernel32.dll!' + name for name in (
    'InterlockedIncrement', 'InterlockedDecrement', 'GetCurrentThreadId',
    'EnterCriticalSection', 'LeaveCriticalSection', 'GetLastError', 'SetLastError', 'TlsGetValue')}
YIELDS = {'kernel32.dll!' + name for name in (
    'Sleep', 'CreateThread', 'ResumeThread', 'ReleaseSemaphore')}
DEVICE = '@com!IDirect3DDevice9#'
CONSTANTS = {DEVICE+'94.SetVertexShaderConstantF', DEVICE+'109.SetPixelShaderConstantF'}
MATH = {'d3dx9_27.dll!D3DX' + name for name in (
    'MatrixRotationYawPitchRoll', 'MatrixTranspose', 'Vec4Transform', 'MatrixMultiply',
    'MatrixInverse', 'Vec3TransformNormal', 'Vec3TransformCoord', 'Vec3Normalize')}
STATE = {DEVICE+'69.SetSamplerState', DEVICE+'57.SetRenderState'}


def coverage(rows):
    calls, sites = Counter(), Counter()
    turns = 0
    clean = lower = upper = 0
    for row in rows:
        committed = row['calls']
        calls.update(committed)
        turns += row['turns']
        # Only unambiguous retained sites give a lower bound. Never use the
        # truncated PC table to estimate totals or infer consecutive runs.
        named = Counter()
        for pc, n, name in row['sites']:
            if name != 'mixed':
                named[name] += n
                if name in CONSTANTS:
                    sites[pc] += n
        require(all(n <= committed[name] for name, n in named.items()), 'impossible site counts')
        if sum(committed.values()) != row['turns'] or YIELDS.intersection(committed):
            continue
        # Conditional model only. All calls commit, Present is last. With a
        # fixed 32-turn quantum and no cooldown, an ordinary stop already
        # consumes the last turn in a batch. Thus each newly eligible setter
        # avoids one return unless the setter itself ends a quantum or window.
        n = sum(committed.get(k, 0) for k in CONSTANTS)
        t = row['turns']
        lower += max(0, n - (t+31)//32 - (t+2047)//2048)
        upper += n
        clean += 1
    def total(names):
        return sum(calls[k] for k in names)
    return dict(frames=len(rows), turns=turns, committed=calls.total(),
                scalar=total(SCALARS), residual=calls.total()-total(SCALARS),
                constants=total(CONSTANTS), math=total(MATH), state=total(STATE),
                constantSiteMinimum={hex(pc): n for pc, n in sites.most_common(4)},
                fixedQuantumNoCooldown=dict(frames=clean, minimum=lower, maximum=upper))


def thread_candidates(rows):
    """Estimate potential Enter -> thread ID sites without inferring call order."""
    sites=Counter()
    for row in rows:
        by_pc={pc:(n,name) for pc,n,name in row['sites']}
        require(len(by_pc)==len(row['sites']),'duplicate return address')
        for pc,(n,name) in by_pc.items():
            queries,other=by_pc.get(pc+6,(0,None))
            if name=='kernel32.dll!EnterCriticalSection' and other=='kernel32.dll!GetCurrentThreadId':
                sites[hex(pc)]+=min(n,queries)
    return dict(frames=len(rows),coincident=sites.total(),byReturn=sites)


def analyze(report,*,threads=False):
    require(report.get('batch') is True, 'expected JS batch probe')
    samples = report['reload']['soak']
    summarize(samples)  # Verify pairs, snapshots, turn bounds and one Present.
    pairs = samples[-1]['panPairs']
    if threads:
        return thread_candidates([pair[k] for pair in pairs for k in ('first','control')])
    return {key: coverage([pair[key] for pair in pairs]) for key in ('first', 'control')}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report', type=Path)
    cli.add_argument('--threads',action='store_true',help='find nearby lock and thread ID return addresses')
    args=cli.parse_args()
    print(json.dumps(analyze(json.loads(args.report.read_text()),threads=args.threads),indent=2))
