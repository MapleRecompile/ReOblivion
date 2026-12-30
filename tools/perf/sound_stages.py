"""Partition the last returned sound page of each serial packed read.

Times are microseconds. Parallel sibling ranges can overlap; never add their
durations. The last reply marks the end of the visible dependency, not the
cause of every preceding delay. Queued time can include scheduler latency.
"""
import argparse
from collections import Counter
import json
from pathlib import Path

from tools.analyze.pe import REPORT, require
from tools.perf import sound_reads, sound_timing

# Allow sub-millisecond skew only between clocks, never within one Worker.
SKEW = 500
STAGES = ('toWorker', 'index', 'prepare', 'queue', 'headers', 'body', 'decode',
          'verify', 'returnCopy', 'toGame')


def unpack(row):
    require(len(row)==len(sound_timing.FIELDS), 'invalid page clock width')
    p = dict(zip(sound_timing.FIELDS,row))
    network = p['wire'] is not None
    require(all(type(v) is int and v>=0 for v in row[:2]+row[3:6]+row[-2:]) and
            p['id']>0 and p['page']<65536, 'invalid page clock')
    if network:
        require(type(p['wire']) is int and 0<p['wire']<=65536 and
                all(type(v) is int for v in row[6:-2]), 'missing range clock')
    else:
        require(all(v is None for v in row[6:-2]), 'unexpected partial range')
    middle = row[4:-1] if network else [p['enter'],p['index'],p['reply']]
    require(middle==sorted(middle), 'page worker clock reversed')
    require(p['post']<=p['receive'] and p['enter']+SKEW>=p['post'] and
            p['receive']+SKEW>=p['reply'], 'inconsistent worker clocks')
    points = [p['post'],*middle,p['receive']]
    keys = STAGES if network else ('toWorker','index','local','toGame')
    return p, dict(zip(keys,(b-a for a,b in zip(points,points[1:]))))


def checked_sizes(game, root):
    from tools.pack import assets
    from tools.perf.sound_demand import SOUNDS
    release = json.loads((REPORT/'packs-sound-compact.json').read_bytes())
    require(game['assets']['release']=={k:release[k] for k in ('catalog','catalogBytes')},
            'expected compact sound catalog')
    reader = assets.Reader(root,release['catalog'])
    def checked(page):
        reader.page(reader.files[SOUNDS.casefold()],page)
        return assets.RECORD.unpack_from(reader.index,(page%assets.PAGES)*assets.RECORD.size)[4]
    return checked


def read_rows(samples, checked=None):
    """Only group receipts where calls are serial and entirely inside one frame."""
    seen = set()
    previous = 0
    for window in samples[1:]:
        d = window['demand']
        spans, reads = d['soundSpans'], d['soundReads']
        timing, receipts = d['soundTiming'], d['soundReceipts']
        require(len(spans)==len(reads) and len(timing)==len(receipts), 'incomplete sound timing')
        pos = 0
        for span, (first,last,offset,size,us,count) in zip(spans,reads):
            require(len(span)==2 and all(type(v) is int for v in span) and
                    previous<=span[0]<=span[1] and span[1]-span[0]<=us+1 and
                    first==last and 0<=count<=3, 'overlapping or invalid sound span')
            previous = span[1]
            require(pos+count<=len(timing), 'missing page timing')
            pages = []
            for i in range(pos,pos+count):
                frame,number,_ = receipts[i]
                page,stages = unpack(timing[i])
                require(first==frame and page['page']==number and
                        offset//65536<=number<=(offset+size-1)//65536 and
                        page['id'] not in seen and number not in [r['page'] for r in pages],
                        'wrong sound request')
                require(span[0]<=page['post']<=page['receive']<=span[1] and
                        (not pages or pages[-1]['receive']<=page['receive']), 'receipt outside read')
                seen.add(page['id'])
                if checked and page['wire'] is not None:
                    require(checked(number)==page['wire'], 'wrong packed range length')
                pages.append(dict(**page,stages=stages))
            pos += count
            if not pages:
                continue
            final = pages[-1]
            parts = dict(beforePost=final['post']-span[0], **final['stages'],
                         afterReceive=span[1]-final['receive'])
            require(sum(parts.values())==span[1]-span[0], 'unbalanced sound timing')
            yield dict(frame=first, offset=offset, us=span[1]-span[0], page=final['page'],
                       pages=len(pages), bytes=sum(p['wire'] or 0 for p in pages),
                       network=sum(p['wire'] is not None for p in pages), stages=parts)
        require(pos==len(timing), 'unclaimed sound receipt')


def analyze(data, root=None):
    reads = sound_reads.summarize(data)
    game = data['reload']
    rows = list(read_rows(game['soak'],checked_sizes(game,root) if root else None))
    require(rows and len(rows)<=reads['reads'], 'no sound timings')
    totals, dominant = Counter(), Counter()
    for row in rows:
        stages = row['stages']
        totals.update(stages)
        if row['us']>20000:
            dominant[max(stages,key=stages.get)]+=1
    return dict(**reads, withPages=len(rows), pages=sum(r['pages'] for r in rows),
                network=sum(r['network'] for r in rows), bytes=sum(r['bytes'] for r in rows),
                totalUs=sum(r['us'] for r in rows), stagesUs=dict(totals), longestStageOver20ms=dict(dominant),
                slowest=sorted(rows,key=lambda row:-row['us'])[:10])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    cli.add_argument('--packs',type=Path)
    args=cli.parse_args()
    print(json.dumps(analyze(json.loads(args.report.read_bytes()),args.packs),indent=2))
