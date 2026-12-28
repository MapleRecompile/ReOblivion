from unittest import TestCase

from tools.perf.sound_demand import PAGE, SOUNDS, compare, events, replay


SIZE = 16 * PAGE + 3
ARCHIVE = SIZE, [(0, 6 * PAGE, 'a'), (6 * PAGE, SIZE, 'b')]


def read(f, p, n=PAGE, path=SOUNDS):
    return [f, path, SIZE, p * PAGE, n, n, 1]


class SoundDemand(TestCase):
    def test_training_only(self):
        train = [read(-1, 0), read(4, 0, 2 * PAGE), read(4, 2, 2 * PAGE),
                 read(4, 4, 2 * PAGE), read(44, 6)]
        test = [read(-1, 1), read(1, 2, 2 * PAGE), read(1, 10, 2 * PAGE),
                read(1, 3, path='other.mp3')]
        result = compare([train, test], ARCHIVE)
        self.assertEqual(result['trainedPages'], [1, 2, 3, 4, 5])
        trial, = result['heldOut']
        self.assertEqual(trial['usedHintBytes'], 2 * PAGE)
        self.assertEqual(trial['extraBytes'], 2 * PAGE)
        self.assertEqual(trial['maxSoundMisses'], 2)
        self.assertEqual(trial['demandBytes'], 3 * PAGE)

    def test_eviction_counts_both_reload_and_waste(self):
        rows = [read(-1, 0), read(1, 0), read(2, 16, 3)]
        data = replay(events(rows, ARCHIVE), SIZE, [16], capacity=1)
        self.assertEqual(data['wastedHintBytes'], 3)
        self.assertEqual(data['usedHintBytes'], 0)
        self.assertEqual(data['totalBytes'], PAGE + 6)
        self.assertEqual(data['bursts'][1]['clip'], 'b')

    def test_bounds(self):
        for rows in ([read(1, 16, 4)], [read(0, 1), read(-1, 2)],
                     [read(1, 1, path='music.mp3')], [read(1, 1, 0)]):
            with self.assertRaises(ValueError):
                replay(events(rows, ARCHIVE), SIZE)
        with self.assertRaises(ValueError):
            replay(events([read(1, 1)], ARCHIVE), SIZE, [17])
