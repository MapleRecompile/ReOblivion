"""Trace completed base Sounds.bsa ReadFile calls and their exact mount slices.

Rows: completion frame, archive offset, guest request, effective size, window
enabled (0/1), ordered [offset,length] slices. Empty slices mean resident hit
or zero bytes. No payload, guest pointer or handle crosses the worker boundary.
"""
from collections import Counter

from tools.analyze.pe import require
from tools.perf.scalar_soak import SOAK

FILES = '/web/vfs/read_files.mjs'
PAGE = 65536


def instrument(routes):
    def edit(path, prefix, changes):
        mime, read = routes[path]
        code = read().decode()
        for old, new in changes:
            require(code.count(old) == 1, 'unexpected sound window hook '+old)
            code = code.replace(old, new)
        routes[path] = mime, lambda: (prefix+code).encode()

    edit(FILES, '''let soundFrame=()=>0;
const soundCalls=[];
export function takeSoundWindows(clock) {
  soundFrame=clock;
  return soundCalls.splice(0);
}
''', [
        ('handles.set(handle,{pos:0,size,source:list?', '''handles.set(handle,{pos:0,size,
        traceSound:meta?.provider==='base' && meta.path.toLowerCase()==='data/oblivion - sounds.bsa',
        source:list?'''),
        ('async function fetchBytes(file,n) {', 'async function fetchBytes(file,n,slices) {'),
        ('if (n<=limit) return mount.readAt(file.source,file.pos,n);', '''if (n<=limit) {
      slices?.push([file.pos,n]);
      return mount.readAt(file.source,file.pos,n);
    }'''),
        ('bytes.set(await mount.readAt(file.source,pos,size),start);',
         '''slices?.push([pos,size]);
      bytes.set(await mount.readAt(file.source,pos,size),start);'''),
        ('const n=Math.max(0,Math.min(c,file.size-file.pos));',
         '''const n=Math.max(0,Math.min(c,file.size-file.pos));
        const slices=file.traceSound?(file.io?.slices??[]):undefined;'''),
        ("const io={thread,key:args.join(',')};", "const io={thread,key:args.join(','),slices};"),
        ('io.ready=fetchBytes(file,n).then', 'io.ready=fetchBytes(file,n,slices).then'),
        ('        file.pos+=n;\n        read+=n;', '''        if (slices) {
          if (soundCalls.length>=2048) throw Error('sound trace overflow');
          soundCalls.push([soundFrame(),file.pos,c,n,+file.soundWindow,slices]);
        }
        file.pos+=n;
        read+=n;''')])
    edit(SOAK, "import {takeSoundWindows} from '/web/vfs/read_files.mjs';\n", [
        ('lockHits:rt.lockCount(),', 'soundWindows:takeSoundWindows(()=>frame+1),lockHits:rt.lockCount(),')])


def summarize(samples):
    require(len(samples)>1 and samples[0]['frame']==0, 'missing sound checkpoints')
    previous = -1
    fields = ('calls', 'enabled', 'requestedBytes', 'bytes', 'aligned', 'exact128KiB',
              'large', 'slices', 'empty', 'resident', 'asynchronous', 'oldWindows',
              'newWindows', 'fewer')
    groups = {}
    for sample in samples:
        end = sample['frame']
        require(type(end) is int and end>previous and len(sample['soundWindows'])<=2048,
                'invalid sound checkpoint')
        group = groups.setdefault('startup' if not end else 'soak', Counter())
        last = previous+1
        for frame, pos, requested, n, enabled, slices in sample['soundWindows']:
            require(all(type(v) is int and 0<=v<2**32 for v in (frame,pos,requested,n,enabled))
                    and last<=frame<=end and enabled<=1 and n<=min(requested,16<<20)
                    and pos+n<=2**32 and isinstance(slices,list), 'invalid guest sound read')
            last = frame
            group.update(calls=1, enabled=enabled, requestedBytes=requested, bytes=n,
                         aligned=int(pos%PAGE==0), exact128KiB=int(n==2*PAGE),
                         large=int(n>2*PAGE), slices=len(slices))
            if not slices:
                require(n<=2*PAGE, 'missing large read slices')
                group['resident' if n else 'empty'] += 1
                continue
            old = (n+2*PAGE-1)//(2*PAGE)
            new = (pos%PAGE+n+3*PAGE-1)//(3*PAGE)
            cursor = pos
            for start, size in slices:
                limit = 3*PAGE-cursor%PAGE if enabled else 2*PAGE
                require(type(start) is int and type(size) is int and start==cursor and
                        size==min(limit,pos+n-cursor)>0, 'invalid sound slice')
                cursor += size
            require(cursor==pos+n and len(slices)==(new if enabled else old), 'missing sound slice')
            group.update(asynchronous=1, oldWindows=old, newWindows=new, fewer=int(new<old))
        previous = end
    return {key: {k: value[k] for k in fields} for key, value in groups.items()}


def locality(samples):
    """Offline best case for adjacent asynchronous calls. Does not change any requests."""
    summarize(samples)
    groups = []
    demanded, ahead = set(), set()
    previous = None
    pairs = full = 0
    for sample in samples[1:]:
        for frame, pos, _, size, _, slices in sample['soundWindows']:
            end = pos+size
            demanded.update(range(pos//PAGE, (end+PAGE-1)//PAGE))
            if not slices:
                previous = None
                continue
            if previous == (frame, pos):
                groups[-1][1] = end
                groups[-1][2] += len(slices)
                pairs += 1
            else:
                groups.append([pos, end, len(slices)])
            previous = (frame, end)
            if size == 2*PAGE:
                full += 1
                first = (end+PAGE-1)//PAGE
                ahead.update((first, first+1))
    windows = sum((start%PAGE+end-start+3*PAGE-1)//(3*PAGE) for start, end, _ in groups)
    return dict(groups=len(groups), pairs=pairs, actual=sum(n for _, _, n in groups),
                joined=windows, fullReads=full, nextPages=len(ahead), unused=len(ahead-demanded))
