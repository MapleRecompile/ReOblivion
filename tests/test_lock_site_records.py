"""Cross-check the instrumented run against frame, batch and audio records."""
import json
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import lock_sites as sites


class SiteRecord(unittest.TestCase):
    def test_instrumented_lock_budget(self):
        path=REPORT/f'lock-sites-120s-1920x1080-{sites.LEAN_COLD[:12]}-local.json'
        data=json.loads(path.read_bytes())
        game=data['reload']
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        report=sites.verify(data)
        self.assertEqual(report,data['summary']['lockSites'])
        self.assertEqual(len(report['windows']),4)
        for prior,window,metrics in zip(rows[:-1],rows[1:],report['windows'],strict=True):
            count=window['frame']-prior['frame']
            self.assertEqual(count,metrics['frames'])
            enter,both,addr,site=metrics['sums']
            self.assertGreater(enter,0)
            self.assertGreater(both,0)
            self.assertLessEqual(addr+site-both,enter)
            self.assertLessEqual(enter,sum(window['locks']))
            for name in ('slowest','busiest'):
                peak=metrics[name]
                i=peak['frame']-prior['frame']-1
                self.assertIn(i,range(count))
                self.assertEqual(peak['ms'],window['frameRows'][i][0]/1000)
                self.assertEqual(peak['locks'],window['locks'][i])
                self.assertEqual(peak['counts'],window['siteRows'][i])
            self.assertEqual(metrics['busiest']['counts'][1],max(r[1] for r in window['siteRows']))
            self.assertEqual(metrics['slowest']['ms'],max(r[0] for r in window['frameRows'])/1000)
