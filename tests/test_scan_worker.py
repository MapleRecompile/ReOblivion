import unittest

from tools.perf.scan_worker import correlate,union


class ScanWorker(unittest.TestCase):
    def test_nested_overlapping_and_boundary_spanning_collection(self):
        self.assertEqual(union([(10,30),(12,13),(26,36),(43,50)]),33)
        data={'fields':list('abc'),'windows':[{'rows':[[2,10,10],[3,10,10]]}]}
        trace={'marks':[[1,7,9,10,10],[2,7,9,20,20],[3,7,9,30,30],[1000001,7,9,17,16]],
               'spans':[[7,9,9,18,'gc'],[7,9,11,14,'gc'],[7,9,17,23,'jit'],
                        [7,9,19,25,'wasm'],[7,9,30,33,'gc']]}
        correlate(data,trace)
        self.assertEqual(data['fields'][3:],['gc','wasm','jit','engineUnion'])
        self.assertEqual(data['windows'][0]['rows'],[[2,10,10,8,1,3,10],[3,10,10,0,5,3,5]])
        trace['spans'][0][1]=10
        with self.assertRaisesRegex(ValueError,'unexpected trace span'):
            correlate(data,trace)
