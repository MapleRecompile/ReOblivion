"""Shared validation and page transport settings for local Chrome trials."""
from hashlib import sha256
import json

from tools.analyze.pe import ROOT, require


def compare_objects(base,candidate):
    require(base['profile']==candidate['profile']=='tes4-1.0.228-cb6aa2fb' and
            base['schema']==candidate['schema'],'incompatible walk build')
    def hashes(manifest):
        rows=manifest['objects']
        result={o['source']:o['sha256'] for o in rows}
        require(len(result)==len(rows),'duplicate walk object')
        return result
    left,right=hashes(base),hashes(candidate)
    require(left.keys()==right.keys() and {k for k in left if left[k]!=right[k]}=={'driver.cpp','regions.cpp'},
            'changes outside walk dispatch')


def pace_routes(routes,pace):
    # Use a separate versioned namespace on this temporary test origin.
    profile=json.loads(routes['/profile'][1]())
    version=sha256(json.dumps(profile['files'],sort_keys=True).encode()).hexdigest()
    profile.update(pace=pace,assetVersion=version)
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    for path in list(routes):
        if path.startswith('/asset/'):
            routes['/asset/'+version+'/'+path[7:]]=routes.pop(path)
    for module in ['play-pacing','r2/pacing','r2/transport']:
        path='web/'+module+'.mjs'
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)


def check_worker(assets,enabled):
    worker=assets.get('ioWorker')
    require(bool(worker)==enabled,'unexpected page worker')
    if enabled:
        require(worker['transferred']==assets['received'] and worker['errors']==0 and
                worker.get('cancelled',0)==worker['pending']==0 and
                worker['responses']==worker['requests']>0,'page worker transfer mismatch')


def io_routes(routes,io_worker,io_window=None):
    profile=json.loads(routes['/profile'][1]())
    profile['ioWorker']=io_worker
    if io_window:
        profile['ioWindow']=io_window
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    for name in ['worker-assets','page-worker','play-pacing','r2/transport','r2/pacing']:
        path='web/'+name+'.mjs'
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
