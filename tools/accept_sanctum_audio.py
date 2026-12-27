"""Compare a local door effect against a mono reference in Chrome Web Audio."""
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


SEWER_PCM={'key':(13257,12397,32768),'enter':(60281,55751,32320),'arrive':(84205,72003,26905)}
EFFECTS={'gate':('doors/drs_rustygateclose.wav',GATE_PCM),
         'key':('itm/itm_key_down.wav',SEWER_PCM['key']),
         'enter':('doors/drs_manhole_open.wav',SEWER_PCM['enter']),
         'arrive':('doors/drs_manhole_close.wav',SEWER_PCM['arrive'])}


def gate_samples(image,effect='gate'):
    member,signature=EFFECTS[effect]
    with open_source(Path(image),image=True) as source:
        archive,=[k for k in source.files if k.lower()=='data/oblivion - sounds.bsa']
        entry=bsa_entry(source,archive,'sound/fx/'+member)
        require(not entry['compressed'] and entry['size']==44+signature[0]*2,'wrong door sound member')
        data=source.read_at(archive,entry['offset'],entry['size'])
    with wave.open(io.BytesIO(data)) as clip:
        require((clip.getframerate(),clip.getnchannels(),clip.getsampwidth())==(44100,1,2),'gate format')
        pcm=clip.readframes(clip.getnframes())
    samples=[abs(v) for v, in struct.iter_unpack('<h',pcm)]
    require((len(samples),sum(bool(x) for x in samples),max(samples))==signature,'door PCM mismatch')
    return pcm


def check(image,chrome,effect='gate'):
    pcm=gate_samples(image,effect)
    frames,active,_=EFFECTS[effect][1]
    page=b'<!doctype html><script type=module src="/tests/host/sanctum_audio.mjs"></script>'
    routes={'/':('text/html',lambda:page),'/gate.pcm':('application/octet-stream',lambda:pcm)}
    for path in ('tests/host/sanctum_audio.mjs','web/audio.mjs'):
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    body,_=check_browser(None,chrome,routes=routes,expected=None,timeout=25)
    result=json.loads(body)
    require('error' not in result,body)
    rows=result['renders']
    require([r['rate'] for r in rows]==[44100,48000] and
            all(r['frames']==(frames*r['rate']+44099)//44100 and len(r['channels'])==2 and
                all(c['active']>=active and c['missing']==0 and c['maxError']<1e-6 and c['tailPeak']==0
                    for c in r['channels']) for r in rows),body)
    return dict(mode='Chrome OfflineAudioContext, centered mono, unity gain, no device output',
                sourceFrames=frames,renders=rows)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--sewer',action='store_true',help='compare the key and both manhole effects')
    args=parser.parse_args()
    image=os.environ['REOBLIVION_IMAGE']
    if args.sewer:
        report={name:check(image,args.chrome,name) for name in SEWER_PCM}
        filename='sewer-audio-local.json'
    else:
        report=check(image,args.chrome)
        filename='sanctum-gate-audio-local.json'
    if args.report:
        (REPORT/filename).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
