"""Compare a local door effect against native resampling in Chrome Web Audio."""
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
EXIT_PCM={'tunnel':(79564,79335,32767),'review':(119906,236972,32767)}
EFFECTS={'tunnel':('doors/drs_rustygateopen.wav',EXIT_PCM['tunnel']),
         'review':('ui/ui_message.wav',EXIT_PCM['review']),
         'gate':('doors/drs_rustygateclose.wav',GATE_PCM),
         'key':('itm/itm_key_down.wav',SEWER_PCM['key']),
         'enter':('doors/drs_manhole_open.wav',SEWER_PCM['enter']),
         'arrive':('doors/drs_manhole_close.wav',SEWER_PCM['arrive'])}


def gate_samples(image,effect='gate'):
    member,signature=EFFECTS[effect]
    channels=2 if effect=='review' else 1
    with open_source(Path(image),image=True) as source:
        archive,=[k for k in source.files if k.lower()=='data/oblivion - sounds.bsa']
        entry=bsa_entry(source,archive,'sound/fx/'+member)
        require(not entry['compressed'] and entry['size']==44+signature[0]*2*channels,'wrong door sound member')
        data=source.read_at(archive,entry['offset'],entry['size'])
    with wave.open(io.BytesIO(data)) as clip:
        require((clip.getframerate(),clip.getnchannels(),clip.getsampwidth())==(44100,channels,2),'gate format')
        pcm=clip.readframes(clip.getnframes())
    samples=[abs(v) for v, in struct.iter_unpack('<h',pcm)]
    require((len(samples)//channels,sum(bool(x) for x in samples),max(samples))==signature,'door PCM mismatch')
    return pcm


def check(image,chrome,effect='gate'):
    pcm=gate_samples(image,effect)
    frames,active,_=EFFECTS[effect][1]
    channels=2 if effect=='review' else 1
    page=f'<!doctype html><body data-channels="{channels}"><script type=module src="/tests/host/sanctum_audio.mjs"></script>'.encode()
    routes={'/':('text/html',lambda:page),'/gate.pcm':('application/octet-stream',lambda:pcm)}
    for path in ('tests/host/sanctum_audio.mjs','web/audio.mjs'):
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    body,_=check_browser(None,chrome,routes=routes,expected=None,timeout=25)
    result=json.loads(body)
    require('error' not in result,body)
    rows=result['renders']
    require([r['rate'] for r in rows]==[44100,48000] and
            all(r['frames']==(frames*r['rate']+44099)//44100 and len(r['channels'])==2 and
                sum(c['active'] for c in r['channels'])>=active and
                all(c['active']>=(active if channels==1 else 1) and c['missing']==0 and c['maxError']<1e-6 and c['tailPeak']==0
                    for c in r['channels']) for r in rows),body)
    return dict(mode='Chrome OfflineAudioContext, centered '+('mono' if channels==1 else 'stereo')+', unity gain, no device output',
                sourceFrames=frames,renders=rows)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--report',action='store_true')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--exit',action='store_true',help='compare the tunnel door and stereo menu effect')
    mode.add_argument('--sewer',action='store_true',help='compare the key and both manhole effects')
    args=parser.parse_args()
    image=os.environ['REOBLIVION_IMAGE']
    if args.exit:
        report={name:check(image,args.chrome,name) for name in EXIT_PCM}
        filename='escape-audio-local.json'
    elif args.sewer:
        report={name:check(image,args.chrome,name) for name in SEWER_PCM}
        filename='sewer-audio-local.json'
    else:
        report=check(image,args.chrome)
        filename='sanctum-gate-audio-local.json'
    if args.report:
        (REPORT/filename).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
