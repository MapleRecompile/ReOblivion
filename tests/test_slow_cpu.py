import unittest

from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.slow_cpu import instrument, match, sensitivity, summarize


def fixture():
    samples=[dict(frame=0,elapsedMs=0,switches=0)]
    profiles=[]
    # Two 30s windows, 40ms frames except for a pair of 60ms frames.
    for p in (0,1):
        base=p*749
        begin=30000*p+10000
        end=begin+15000
        time=begin*1000
        frames=[]
        demand=[]
        for n in range(251,625):
            us=60000 if n in (256,257) else 40000
            time+=us
            frames.append([base+n,time,800,100,0,100])
            if us>50000:
                demand.append([base+n,us,0,100,0,0,0,0])
        spike=dict(first=base+250,last=base+624,begin=begin,end=end,armed=begin+2,closed=end+12,
                   leading=[begin+2,begin+12],trailing=[end,end+10],rows=frames)
        samples.append(dict(frame=base+749,switches=1,elapsedMs=(p+1)*30000,waitMs=0,yieldMs=74.9,
                            timing=dict(ms=30000,intervals=749,longestMs=60,overMs={'50':2,'100':0}),
                            spike=spike,demand=dict(received=0,rows=demand)))
        labels=[['js','spike_anchor.mjs'],['js','runtime.mjs'],['zone','00500000'],['gc','gc']]
        ticks=[[t*1000,0] for t in (3,6,11,15001,15005,15009)]
        ticks+=[[t*1000,1] for t in (140,180)]
        ticks+=[[t*1000,2] for t in (220,230,300)]
        ticks+=[[t*1000,3] for t in (200,259,262)]  # ambiguous samples on frame edges
        profiles.append(dict(interval=173,elapsedUs=15012000,labels=labels,ticks=sorted(ticks)))
    return dict(reload=dict(soak=samples,browser='Chrome',wasmSha256='abc',music=dict(underruns=0))),profiles


class SlowCPU(unittest.TestCase):
    def test_gap_filter_is_secondary_and_discards_pairs_together(self):
        slow=[dict(frame=i,elapsed=60000,draws=850,submit=100,wait=0,park=1000,pages=0,
                   interior=57000,hits={('js','run'):5},maxGap=1999) for i in range(6)]
        ref=[dict(r,frame=r['frame']+10,elapsed=43000,interior=40000) for r in slow]
        slow[1]['maxGap']=5000
        ref[2]['maxGap']=2000
        slow[3]['wait']=1
        ref[4]['pages']=65536
        slow[5]['hits']={}
        result=sensitivity(slow,ref)
        self.assertEqual(result['kept'],[[0,10]])
        self.assertEqual(result['matchedSlow']['frames'],result['control']['frames'])
        self.assertEqual(result['slowGaps'][0]['frame'],1)
        self.assertFalse(result['controlGaps'])
        self.assertEqual(len(slow),6)

    def test_markers_compose_with_poll_and_reset_at_each_checkpoint(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes))
        code=routes[name][1]()
        self.assertEqual(code.count(b'sampleAnchor(start)'),2)
        for mark in (b'rt.poll(65536)',b'at-times[0]>=10000',b'at-times[0]>=25000',b'spike=undefined;',
                     b"console.profile('walk-spike')",b"console.profileEnd('walk-spike')"):
            self.assertEqual(code.count(mark),1)
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_pair_only_samples_inside_all_feasible_alignments(self):
        data,profiles=fixture()
        profiles[1]['ticks'].remove([300000,2])  # No hits within second slow frame.
        a,b=summarize(data,profiles,173)['windows']
        self.assertEqual(a['originBoundsMs'],[9998,10002])
        self.assertEqual((a['anchorFrame'],a['first'],a['last'],a['intervals']),(251,252,624,373))
        self.assertEqual(a['pairs'],[[256,254,2]])
        self.assertEqual(a['matchedSlow']['hits'],{'zone':3})
        self.assertEqual(a['control']['hits'],{'js':2})
        self.assertEqual(a['matchedSlow']['elapsed'],120000)
        self.assertEqual(a['matchedSlow']['interior'],108000)
        self.assertEqual(b['pairs'],[[1005,1003,2]])
        self.assertEqual(b['matchedSlow']['emptyFrames'],1)
        self.assertEqual(b['matchedSlow']['maxGap'],54000)

    def test_reject_reversals_incomplete_windows_and_inconsistent_profiles(self):
        for bad in ('ticks','id','edge','drift','missing','frame','wait','submit','elapsed','rate','profiles'):
            data,profiles=fixture()
            p=profiles[-1]
            spike=data['reload']['soak'][-1]['spike']
            if bad=='ticks': p['ticks'][6][0]=0
            if bad=='id': p['ticks'][5][1]=-1
            if bad=='edge': p['ticks'].pop()
            if bad=='drift': spike['trailing'][0]+=5
            if bad=='missing': spike['rows'].pop()
            if bad=='frame': spike['rows'][2][0]-=1
            if bad=='wait': spike['rows'][5][4]+=100
            if bad=='submit': spike['rows'][1][3]=50000
            if bad=='elapsed': spike['rows'][4][1]-=41000
            if bad=='rate': p['interval']=100
            if bad=='profiles': profiles.pop()
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                summarize(data,profiles,173)

    def test_no_recycled_or_dissimilar_controls(self):
        rows=[dict(frame=i,elapsed=60000 if i%2 else 35000,slow=bool(i%2),draws=800) for i in (1,2,3)]
        self.assertEqual(match(rows)[2],[[1,2,1]])
        rows[1]['draws']=500
        self.assertEqual(match(rows)[2],[])
        rows[1].update(draws=800,elapsed=60000)  # wait-bound gap is not a short control
        self.assertEqual(match(rows)[2],[])
