"""Check a DirectSound Play/Stop pair within a single Web Audio quantum."""
import argparse
import json

from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, require


def check(chrome):
    page=b'<!doctype html><script type=module src="/tests/host/audio_stop.mjs"></script>'
    routes={'/':('text/html',lambda:page)}
    for path in ('tests/host/audio_stop.mjs','web/audio.mjs'):
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    body,_=check_browser(None,chrome,routes=routes,expected=None,timeout=20)
    result=json.loads(body)
    require('error' not in result and result['muted']['peak']==result['quiet']['peak']==0,body)
    playing=result['playing']
    require(0<playing['fade']<playing['peak']<0.02 and playing['tail']==0,body)
    return result


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',required=True)
    print(json.dumps(check(parser.parse_args().chrome)))
