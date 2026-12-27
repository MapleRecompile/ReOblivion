"""Compare a local gate effect against a mono reference in Chrome Web Audio."""
import argparse
import io
import json
import os
from pathlib import Path
import struct
import wave

from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.resources import bsa_entry
from tools.image.source import open_source


GATE_PCM=(72721,72210,32768)


def gate_samples(image):
    with open_source(Path(image),image=True) as source:
        archive,=[k for k in source.files if k.lower()=='data/oblivion - sounds.bsa']
        entry=bsa_entry(source,archive,'sound/fx/doors/drs_rustygateclose.wav')
        require(not entry['compressed'] and entry['size']==145486,'wrong gate sound member')
        data=source.read_at(archive,entry['offset'],entry['size'])
    with wave.open(io.BytesIO(data)) as clip:
        require((clip.getframerate(),clip.getnchannels(),clip.getsampwidth())==(44100,1,2),'gate format')
        pcm=clip.readframes(clip.getnframes())
    samples=[abs(v) for v, in struct.iter_unpack('<h',pcm)]
    require((len(samples),sum(bool(x) for x in samples),max(samples))==GATE_PCM,'gate PCM mismatch')
    return pcm


def check(image,chrome):
    pcm=gate_samples(image)
    page=b'<!doctype html><script type=module src="/tests/host/sanctum_audio.mjs"></script>'
    routes={'/':('text/html',lambda:page),'/gate.pcm':('application/octet-stream',lambda:pcm)}
    for path in ('tests/host/sanctum_audio.mjs','web/audio.mjs'):
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    body,_=check_browser(None,chrome,routes=routes,expected=None,timeout=25)
    result=json.loads(body)
    require('error' not in result,body)
    rows=result['renders']
    require([r['rate'] for r in rows]==[44100,48000] and
            all(r['frames']==(GATE_PCM[0]*r['rate']+44099)//44100 and len(r['channels'])==2 and
                all(c['active']>=GATE_PCM[1] and c['missing']==0 and c['maxError']<1e-6 and c['tailPeak']==0
                    for c in r['channels']) for r in rows),body)
    return dict(mode='Chrome OfflineAudioContext, centered mono, unity gain, no device output',
                sourceFrames=GATE_PCM[0],renders=rows)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    report=check(os.environ['REOBLIVION_IMAGE'],args.chrome)
    if args.report:
        (REPORT/'sanctum-gate-audio-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
