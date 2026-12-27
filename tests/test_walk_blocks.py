import unittest

from tools.perf.walk_blocks import coverage


class WalkBlocks(unittest.TestCase):
    def test_training_only_with_bucket_and_metadata_guards(self):
        rows=[(1,2,5,1),(2,3,2,10),(3,2,0,4),(4,5,1,100),
              (3,512,50,50),(3,1,4,3)]
        result=coverage(rows,{1,2},{1:{2},2:{3},3:{2,512},4:{5}},limit=2)
        self.assertEqual(result['edges'],dict(linked=[5,1],localMissing=[3,114],
                                              crossBucket=[50,50],other=[4,3]))
        self.assertEqual(result['added'],['0x3'])
        self.assertEqual(result['extraLocal'],[2,14])

    def test_full_byte_index_allows_only_existing_buckets(self):
        hot={i*512 for i in range(255)}
        new=255*512
        result=coverage([(new,new,100,200),(1,1,2,1)],hot,{new:{new},1:{1}})
        self.assertEqual(result['added'],['0x1'])
        self.assertEqual(result['extraLocal'],[2,1])
