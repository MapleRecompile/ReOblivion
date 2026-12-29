"""Check real WebCodecs decoding and scheduled stereo output without autoplay."""
import argparse
import json
from pathlib import Path

from tools.accept_probe import check_browser
from tools.analyze.pe import CONFIG, REPORT, ROOT, require
from tools.image.source import open_source


def check(image,chrome):
    files=json.loads((CONFIG/'inputs.lock.json').read_bytes())['files']
    track=next(row for key,row in sorted(files.items()) if key.startswith('data/music/') and key.endswith('.mp3'))
    with open_source(image,image=True) as source:
        entry=source.files[track['path']]
        require(entry.size==track['bytes'] and entry.fat_time==track['fatTime'],'music image mismatch')
        payload=source.read_at(track['path'],0,3*65536)
    page=b'<!doctype html><script type=module src="/tests/host/music_offline.mjs"></script>'
    routes={'/':('text/html',lambda:page),'/input':('application/octet-stream',lambda:payload)}
    for path in ('tests/host/music_offline.mjs','web/host/media_graph.mjs','web/music.mjs'):
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    body,_=check_browser(None,chrome,routes=routes,expected=None)
    result=json.loads(body)
    require('error' not in result and result['packets']==3 and result['bytes']==len(payload) and
            result['frames']>300000 and len(result['channels'])==2 and result['delayedUnderruns']==0 and
            len(result['releaseOffsets'])==2 and -1152<result['releaseOffsets'][0]<0<result['releaseOffsets'][1]<1152 and
            all(ch['active']>10000 and ch['peak']>0 for ch in result['channels']),body)
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--image',required=True,type=Path)
    cli.add_argument('--chrome',required=True)
    cli.add_argument('--report',action='store_true')
    args=cli.parse_args()
    summary=json.dumps(check(args.image,args.chrome),indent=2)
    if args.report:
        (REPORT/'music-offline.json').write_text(summary+'\n')
    print(summary)
