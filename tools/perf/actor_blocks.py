"""Compare raw little-endian guest PC traces from two single-stepped frames."""
from argparse import ArgumentParser
from array import array
from collections import Counter
from pathlib import Path
import sys


# Count the entire predicate (including nested virtual calls) exactly once.
# Only charge a completed invocation. At a frame boundary keep partial
# traces in the ordinary PC buckets instead of swallowing the rest of a frame.
LOOPS = {
    'reference': (0x667256, 0x66725c, 0x667264),
    'stream': (0x691e70, 0x691e90),
    'words': (0x4024a0, 0x4024a7),
    'objects': (0x626601, 0x626607, 0x62660b, 0x626611),
    'vertices': (0x744c16,),
    'endpoints': (0x7ce0a0,),
}


def census(trace):
    counts = Counter(trace)
    total = len(trace)
    calls = blocks = 0
    start = None
    for i, pc in enumerate(trace):
        if start is None:
            if pc == 0x666ea0:
                start = i
        elif pc == 0x666ea0:
            raise ValueError('nested or interrupted actor predicate')
        elif pc in (0x666fd7, 0x666fdd, 0x666fe3):
            calls += 1
            blocks += i + 1 - start
            counts.subtract(trace[start:i+1])
            start = None
    result = {'predicate': blocks}
    for label, pcs in LOOPS.items():
        result[label] = sum(counts.pop(pc, 0) for pc in pcs)
    result['other'] = sum(counts.values())
    if sum(result.values()) != total:
        raise ValueError('block count mismatch')
    return calls, result, counts


def read(path):
    trace = array('I')
    trace.frombytes(path.read_bytes())
    if sys.byteorder != 'little':
        trace.byteswap()
    return census(trace)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('direct', type=Path)
    parser.add_argument('chain', type=Path)
    args = parser.parse_args()
    a, left, before = read(args.direct)
    b, right, after = read(args.chain)
    print('category direct chain delta')
    print('calls', a, b, b-a)
    for key, n in left.items():
        print(key, n, right[key], right[key]-n)
    print('total', sum(left.values()), sum(right.values()), sum(right.values())-sum(left.values()))
    print('Largest increases among remaining PCs')
    for pc, n in (after-before).most_common(12):
        print(hex(pc), before[pc], after[pc], n)


if __name__ == '__main__':
    main()
