"""Attribute the late outdoor lock burst to verified callers of three TLS accessors."""
import argparse
import json
import os
from pathlib import Path
import sys
from unittest.mock import patch

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf import approach,lock_cache,lock_sites,lookup_sites,opt_soak,plane_soak,queue_probe
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.lock_soak import RUNTIME
from tools.perf.scalar_soak import SOAK

DIGEST='b41f42ea321054a0d69cb06bbce0fe344632afa9dda44d351c1771ecb0435c8c'
# wrapper return -> (byte key, direct entry, possible tail callers)
WRAPPERS={0x41d1b7:(0x32,0x41d1b0,0x4cde00),
          0x41d2b7:(0x27,0x41d2b0,0x4c0bd0,0x4cda80,0x47db90),
          0x41d197:(0x31,0x41d190,0x4cdf00)}
SLOTS=96


def parents():
    path=ROOT/'generated/post/source-map.json'
    require(sha(path)=='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778','wrong caller map')
    entries={f'0x{x-0x400000:08X}':(wrapper,x)
             for wrapper,(_, *targets) in WRAPPERS.items() for x in targets}
    result={}
    with path.open() as stream:
        for line in stream:
            if '"exit":"call"' not in line:
                continue
            target=line.split('"targets":["')[1][:10]
            if target not in entries:
                continue
            row=json.loads(line.split(':',1)[1].rstrip(',\n'))
            wrapper,entry=entries[target]
            ret=0x400000+int(row['endRva'],16)
            require(row['targets']==[target,row['endRva']] and ret not in result,'ambiguous parent')
            result[ret]=[wrapper,entry,int(row['guestVA'],16)]
    require(len(result)==280,'unexpected lookup caller set')
    return result


def extend(source):
    body=lock_sites.extend(source)
    code=Path(lookup_sites.__file__).with_suffix('.inc').read_text().split('// sp refers')[0]
    require(code.count(' X(31)\n')==1,'unexpected caller slots')
    code=code.replace(' X(31)\n',' X(31)'+''.join(f' X({i})' for i in range(32,SLOTS))+'\n')
    # The imported shared memory must remain entirely untouched by the probe.
    # Preserve frequencies in private globals. Never copy a stack into JS.
    code+='''
static void inspect_parent(U a) {
    if (!valid_span(a,36)) { bucket1++; return; }
    U child=load(guest+a+24),key=load(guest+a+28),tag;
    if (child==0x41d1b7 && key==0x32) tag=1;
    else if (child==0x41d2b7 && key==0x27) tag=2;
    else if (child==0x41d197 && key==0x31) tag=3;
    else { bucket2++; return; }
    U parent=load(guest+a+32);
    if (parent-base>=length || parent>=0x1000000) parent=0;
    remember((tag<<24)|parent);
}
'''
    marker='static inline U lock_fast('
    hit='    addr+=guest;'
    require(body.count(marker)==body.count(hit)==1,'unexpected lock fast path')
    return body.replace(marker,code+marker).replace(hit,
        '    if (!exiting && addr==0xad5b00u && target==0x41cd8eu) inspect_parent(a);\n'+hit)


def prepare(host):
    return lock_sites.prepare(host,extension=extend,digest=DIGEST)


def instrument(routes):
    lock_sites.instrument(routes)
    queue_probe.instrument(routes)
    valid={ret:row[0] for ret,row in parents().items()}
    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected parent probe hook '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())
    edit(RUNTIME,[('lockBatch,lockCount,','''lockBatch,lockCount,
    resetParents:()=>candidate.lookupReset(),
    parentRows:()=>{
      const allowed='''+json.dumps(valid)+''',wrappers='''+json.dumps([0,*WRAPPERS])+''';
      const rows=[],unknown=[0,0,0];
      for (let i=0;i<'''+str(SLOTS)+''';i++) {
        const v=candidate.lookupCaller(i);
        if (!v) break;
        const tag=Number((v>>24n)&255n),pc=Number(v&0xffffffn),count=Number(v>>32n);
        if (!wrappers[tag]) throw Error('invalid accessor');
        if (allowed[pc]===wrappers[tag]) rows.push([pc,count]);
        else unknown[tag-1]+=count;
      }
      const [bad,other,overflow]=[1,2,9].map(i=>Number(candidate.lookupCount(i)));
      return {bad,other,overflow,rows,unknown};
    },''')])
    edit(SOAK,[
        ('  let previousSites=rt.lockSites();','''  let previousSites=rt.lockSites();
  let peakParents=null;
  rt.resetParents();'''),
        ('        previousSites=sites;','''        previousSites=sites;
        const counts=siteRows.at(-1);
        if (!peakParents || peakParents.hits<counts[1])
          peakParents={frame,hits:counts[1],...rt.parentRows()};
        rt.resetParents();'''),
        ('siteRows:siteRows.splice(0)','siteRows:siteRows.splice(0),peakParents'),
        ('          frameRows=[];', '          frameRows=[];\n          peakParents=null;')])


def peak(sample,busiest,table):
    info=sample['peakParents']
    require(info['frame']==busiest['frame'] and info['hits']==busiest['counts'][1],
            'wrong parent peak')
    pairs=info['rows']
    unknown=info['unknown']
    rest=[info[k] for k in ('bad','other','overflow')]
    require(len(unknown)==3 and all(type(x) is int and x>=0 for x in [*rest,*unknown]),
            'invalid unclassified counts')
    require(len(pairs)<=SLOTS and len({p for p,n in pairs})==len(pairs) and
            all(type(p) is int and p in table and type(n) is int and n>0 for p,n in pairs) and
            sum(n for p,n in pairs)+sum(rest)+sum(unknown)==info['hits'],
            'invalid parent histogram')
    ranked=[]
    for pc,n in sorted(pairs,key=lambda item:-item[1]):
        wrapper,entry,block=table[pc]
        ranked.append(dict(returnPC=hex(pc),hits=n,block=hex(block),entry=hex(entry),
                           wrapper=hex(wrapper),key=hex(WRAPPERS[wrapper][0])))
    return dict(frame=info['frame'],hits=info['hits'],unknown=unknown,bad=rest[0],other=rest[1],
                overflow=rest[2],ranked=ranked)


def analyze(data):
    game=data['reload']
    require(game['wasmSha256']==LEAN_COLD and data['sidecarSha256']==DIGEST and
            data['soakSeconds']==120 and data['summary']['approach']==approach.verify(game),
            'unexpected instrumented player')
    frames=opt_soak.verify(data,'distance')
    require(all(frames[k]==data['summary']['frames'][k] for k in frames if k!='fields')
            and list(frames['fields'])==list(data['summary']['frames']['fields']),'invalid frame summary')
    rows=game['soak']
    lock_sites.lock_soak.verify(rows,timing=True,seconds=120)
    locks=lock_sites.summarize(rows)
    require(rows[0]['peakParents'] is None,'warmup parent samples')
    table=parents()
    windows=[peak(sample,stats['busiest'],table)
             for sample,stats in zip(rows[1:],locks['windows'],strict=True)]
    return dict(locks=locks,parents=windows,queue=queue_probe.summarize(rows))


def regular_turns(routes):
    """Test a low priority task at existing yield points at least 64 ms apart."""
    mime,read=routes[SOAK]
    code=read().decode()
    for old,new in [
        ('  const queueProbe=', '''  let taskAt=performance.now(),extraTurns=0,musicTurns=0;
  const queueProbe='''),
        ("        if (reading) await scheduler.postTask(()=>{},{priority:'background'});",
         """        if (reading || before-taskAt>=64) {
          if (reading) musicTurns++; else extraTurns++;
          await scheduler.postTask(()=>{},{priority:'background'});
          taskAt=performance.now();
        }"""),
        ('    samples.at(-1).queueProbe=queueProbe;', '''    samples.at(-1).queueProbe=queueProbe;
    samples.at(-1).taskCounts={extraTurns,musicTurns};''')]:
        require(code.count(old)==1,'unexpected task boundary')
        code=code.replace(old,new)
    routes[SOAK]=(mime,lambda:code.encode())


def run(image,chrome,key,build,*,regular=False):
    launch=plane_soak.inline_run
    def measured(image,chrome,key,build,digest,mode,setup,*,module,seconds):
        require(module is lock_cache,'unexpected baseline')
        def probe(routes,host):
            setup(routes,host)
            instrument(routes)
            if regular:
                regular_turns(routes)
        return launch(image,chrome,key,build,digest,mode,probe,module=sys.modules[__name__],seconds=seconds)
    with patch.object(plane_soak,'inline_run',measured):
        return approach.run(image,chrome,key,build,LEAN_COLD,seconds=120,preset='distance')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    for name in ('build','chrome','output'):
        cli.add_argument('--'+name,required=True,type=Path)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--regular',action='store_true',help='test periodic background task boundaries')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,regular=args.regular)
    require(('taskCounts' in data['reload']['soak'][-1])==args.regular,'missing task counts')
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    report=analyze(data)
    print(report['parents'][-1])
    print(report['queue']['callbackDelayMs'])
