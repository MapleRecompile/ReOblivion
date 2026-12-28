from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf import draw_prepare, quick_soak


class DrawPreparation(unittest.TestCase):
    def test_probe_on_actual_gpu_modules(self):
        names=['tests/host/exterior_worker','tests/host/exterior_soak','web/host/startup',
               'web/gpu/programmable','web/gpu/display','web/gpu/fixed','web/gpu/texture']
        with TemporaryDirectory() as tmp:
            for mode in ('baseline','candidate'):
                routes={'/'+n+'.mjs':('text/javascript',(ROOT/(n+'.mjs')).read_bytes) for n in names}
                routes['/profile']=('application/json',lambda:b'{"path":null}')
                quick_soak.seed(routes,30,True)
                draw_prepare.instrument(routes,mode=='candidate')
                for url,(_,read) in routes.items():
                    if not url.endswith('.mjs'):
                        continue
                    code=read()
                    if url=='/tests/host/exterior_soak.mjs':
                        self.assertIn(b'prep.blocked(stop)',code)
                        self.assertIn(b'polls.next(i)',code)
                        subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
                    if url.startswith(('/web/gpu/','/tools/perf/')):
                        path=Path(tmp)/mode/url[1:]
                        path.parent.mkdir(parents=True,exist_ok=True)
                        path.write_bytes(code.replace(b"from '/tools/perf/",b"from '../../tools/perf/"))
            subprocess.run(['node',ROOT/'tests/perf/draw_prepare.mjs',tmp],check=True)

    def test_draw_totals_agree_with_scheduler_even_when_origin_is_unknown(self):
        site=0x6cbf07
        timings=[[4,1,site,'program-new',9000],[6,1,site,'unknown',11000]]
        expected=[dict(thread=1,site=site,symbol=draw_prepare.DRAW,count=2,totalUs=20000)]
        sample=dict(frame=10,demand=dict(wakes=dict(sites=expected)),
                    preparation=dict(starts={'program-new':2},wakes=timings))
        rows=[dict(frame=0,preparation=dict(starts={})),sample]
        report=draw_prepare.summarize(rows)
        self.assertEqual(report['drawWakes']['0x6cbf07']['program-new']['totalUs'],9000)
        self.assertEqual(report['drawWakes']['0x6cbf07']['unknown']['maxUs'],11000)
        timings[1][-1]=10999
        with self.assertRaisesRegex(ValueError,'disagree'):
            draw_prepare.summarize(rows)
