import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import time
import unittest

from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.worker_soak import instrument, intervals, summarize
from tools.perf.worker_budget import budget, describe


def fixture():
    marks=[]
    samples=[dict(frame=0,elapsedMs=0,switches=0)]
    cpu=50000
    for i in range(2):
        raw,demand=[],[]
        offset=0
        for n in range(1,750):
            us=60000 if n in (256,257) else 40000
            offset+=us
            stop=i*30000000+offset
            frame=i*749+n
            cpu+=35000
            if us>50000:
                demand.append([frame,us,0,100,0,0,0,0])
            if 10000000<=offset<=25000000:
                raw.append([frame,stop,831,0,n*100,us,offset/1000])
                marks.append([frame,80,7,stop+123456,cpu])
        samples.append(dict(frame=(i+1)*749,switches=i+1,elapsedMs=(i+1)*30000,clockRows=raw,
                            timing=dict(ms=30000,intervals=749,longestMs=60,overMs={'50':2,'100':0}),
                            waitMs=0,yieldMs=74.9,demand=dict(received=0,rows=demand)))
    return dict(reload=dict(soak=samples,wasmSha256='test',browser='Chrome',music=dict(underruns=0))),marks


class WorkerSoak(unittest.TestCase):
    def test_routes_are_temporary_and_poll_can_still_bind(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes,'worker-test-'))
        code=routes[name][1]()
        for marker in (b'rt.poll(65536)',b'performance.mark(label)',b'performance.clearMarks(label)',
                       b'worker-test-',b'await checkpoint({...sample()'):
            self.assertEqual(code.count(marker),1)
        with self.assertRaises(ValueError):
            instrument(routes,'different')

    def test_optional_detail_routes_bind_and_parse(self):
        soak='/tests/host/exterior_soak.mjs'
        media='/web/host/media_graph.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (soak,media,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes,'worker-test-',yield_detail=True))
        for name,markers in [(soak,[b'rt.poll(65536)',b"reading?'background':'yield'",b"step?.('resume')",
                                    b'workerTiming.step=step',b'at-times[0]>=25000']),
                             (media,[b'export const workerTiming',b"step?.('refill')",b"step?.('sent')"])]:
            code=routes[name][1]()
            for marker in markers:
                self.assertEqual(code.count(marker),1)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

    def test_detail_keeps_default_rows_and_nested_cpu(self):
        data,marks=fixture()
        clock={frame:(ts,cpu) for frame,_,_,ts,cpu in marks}
        key=1000000
        for row in data['reload']['soak'][1:]:
            demand=row['demand']
            demand['rows'][0][4:]=[1,2,65536,4]
            demand['received']=65543
            raw=row['clockRows']
            for i,record in enumerate(raw):
                if i==len(raw)-1:
                    continue
                ts,cpu=clock[record[0]]
                events=[('yield',2),('resume',91)]
                if raw[i+1][0]==demand['rows'][0][0]:
                    events=[('background',2),('refill',10),('sent',50),('resume',91)]
                steps=[]
                for kind,dt in events:
                    key+=1
                    steps.append([kind,key])
                    marks.append([key,80,7,ts+dt,cpu+dt])
                record.append(steps)
            raw[-1].append([])
        with self.assertRaises(ValueError):
            summarize(data,marks)
        report=summarize(data,marks[::-1],yield_detail=True)
        self.assertEqual(budget(report)['all']['cpuP95Ms'],35)
        for frame,w in zip((256,1005),report['windows']):
            detail=w['yieldDetail']
            self.assertEqual(detail['pages'],[[frame,1,2,65536,4]])
            self.assertEqual(w['all']['pages'],65543)
            self.assertEqual([s for s in detail['spans'] if s[0]==frame],
                             [[frame,'background',2,89,89,None],[frame,'refill',10,40,40,'background']])
            self.assertEqual(len(detail['spans']),w['all']['frames']+1)
        with self.assertRaisesRegex(ValueError,'missing yield trace mark'):
            summarize(data,marks[:-1],yield_detail=True)
        marks[-1][3]+=3000
        with self.assertRaisesRegex(ValueError,'scheduler exceeds measured park'):
            summarize(data,marks,yield_detail=True)

    def test_detail_multiple_yields_and_unrelated_callback(self):
        def spans(events):
            steps=[(k,1000001+i) for i,(k,_) in enumerate(events)]
            trace={key:(ts,ts//2) for (_,key),(_,ts) in zip(steps,events)}
            return intervals(100,steps,trace,(0,0),(100,50))
        valid=[('yield',1),('resume',10),('refill',22),('sent',30),
               ('background',42),('resume',72)]
        self.assertEqual(spans(valid),[[100,'yield',1,9,5,None],[100,'refill',22,8,4,None],
                                      [100,'background',42,30,15,None]])
        for invalid in (valid[:-1],valid+[('resume',87)],valid+[('background',60)],
                        [('yield',20),('resume',101)],[('yield',1),('yield',2),('resume',3)],
                        [('refill',1),('resume',2)],[]):
            with self.subTest(events=invalid),self.assertRaises(ValueError):
                spans(invalid)

    def test_cpu_budget_pairs_only_within_windows(self):
        data,marks=fixture()
        report=summarize(data,marks)
        stats=budget(report)
        self.assertEqual(stats['all']['cpuOver60'],748)
        self.assertEqual(stats['all']['cpuP95Ms'],35)
        self.assertEqual(stats['matchedSlow']['frames'],4)
        self.assertEqual(stats['matchedSlow']['cpuMs'],stats['control']['cpuMs'])
        self.assertEqual(stats['matchedSlow']['gapMs']-stats['control']['gapMs'],20)
        report['windows'][1]['rows'][0][3]+=1
        with self.assertRaisesRegex(ValueError,'mismatched Worker totals'):
            budget(report)

    def test_cpu_budget_boundary_and_no_matches(self):
        self.assertIsNone(describe([]))
        rows=[dict(cpu=t,elapsed=20000,trace=20000,draws=100,wait=1000,park=500,pages=0) for t in (16666,16667)]
        stats=describe(rows)
        self.assertEqual(stats['cpuOver60'],1)
        self.assertEqual(stats['meanExcessMs'],0)
        self.assertEqual(stats['gapMs'],3.3335)
        self.assertEqual(stats['waitAndParkMs'],1.5)
        rows=[dict(cpu=78024,elapsed=81401,trace=81328,draws=832,wait=0,park=41700,pages=65536)]
        stats=describe(rows)
        self.assertEqual((stats['wallOver50'],stats['cpuOver50'],stats['cpuOver50OutsideSlow']),(1,1,1))

    def test_unsorted_marks_two_windows_and_equal_cpu_despite_wall_time(self):
        data,marks=fixture()
        a,b=summarize(data,marks[::-1])['windows']
        self.assertEqual(a['all']['frames'],374)
        self.assertEqual((a['pairs'],b['pairs']),([[256,254,2]],[[1005,1003,2]]))
        self.assertEqual(a['matchedSlow']['cpu'],a['control']['cpu'])
        self.assertEqual(a['matchedSlow']['trace']-a['control']['trace'],40000)
        self.assertEqual(b['maxClockDifferenceUs'],0)

    def test_missing_duplicate_or_moving_worker_invalidates_comparison(self):
        for case in ('missing','duplicate','identity','zero','lag','decrease','extra','drop'):
            data,marks=fixture()
            if case=='missing': marks.pop()
            if case=='duplicate': marks.append(marks[0])
            if case=='identity': marks[-1][2]+=1
            if case=='zero': marks[-1][4]=None
            if case=='lag': marks[3][3]+=2000
            if case=='decrease': marks[10][4]=5
            if case=='extra': marks.append([5000,80,7,1,1])
            if case=='drop': data['reload']['soak'][1]['clockRows'].pop()
            with self.subTest(case=case),self.assertRaises(ValueError):
                summarize(data,marks)

    def test_clock_outlier_keeps_strict_threshold_and_reports_interval(self):
        data,marks=fixture()
        marks[3][3]+=1001
        with self.assertRaisesRegex(ValueError,
                r'inconsistent Worker interval 253 .*elapsed=40000, delta=40000, trace=41001, cpu=35000'):
            summarize(data,marks)

    def test_launcher_drains_on_termination_without_a_browser(self):
        with TemporaryDirectory() as folder:
            stub=Path(folder)/'child'
            out=Path(folder)/'record'
            prefix='worker-'+'1'*32+'-'
            stub.write_text('''#!/usr/bin/env python3
import os,json
def read():
    b=b""
    while not b.endswith(b"\\0"):
        x=os.read(3,4096)
        if not x: raise SystemExit(1)
        b+=x
    return json.loads(b[:-1])
def write(**event):
    os.write(4,json.dumps(event).encode()+b"\\0")
assert read()["method"]=="Tracing.start"
write(id=1,result={})
open(__file__+'.ready','x').close()
assert read()["method"]=="Tracing.end"
write(method="Tracing.dataCollected",params=dict(value=[dict(name="ignore"),
    dict(name="'''+prefix+'''250",pid=3,tid=4,ts=8,tts=7)]))
write(method="Tracing.tracingComplete",params={})
''')
            stub.chmod(0o700)
            with subprocess.Popen(['node',str(ROOT/'tools/perf/worker_soak.mjs'),str(stub),str(out),prefix,
                       '--headless','--user-data-dir='+folder,'http://127.0.0.1:2222/']) as proc:
                try:
                    deadline=time.monotonic()+4
                    while not stub.with_suffix('.ready').exists():
                        self.assertIsNone(proc.poll())
                        self.assertLess(time.monotonic(),deadline)
                        time.sleep(.01)
                    proc.terminate()
                    self.assertEqual(proc.wait(timeout=9),0)
                finally:
                    if proc.poll() is None:
                        proc.kill()
            self.assertEqual(json.loads(out.read_bytes()),dict(marks=[[250,3,4,8,7]]))
