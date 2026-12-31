"""Offline scene-reuse evidence tests with synthetic worker timing."""
import unittest

from analyze_scene_reuse import analyze
from test_scene_reuse import pair
from test_combat import camera_contact


SAMPLED = 'Fork sampled motion sync=123 serial=2 points=1 inside=1 first=390\n'


def cost(ns):
    return f'Fork scale render: ns={ns}\nFork draw clock sync=123 cap=60 rest=0 carry=1\n'


def timed():
    return cost(8200) + pair().replace('Fork region', cost(2700) + SAMPLED + 'Fork region')


class AnalyzeReuse(unittest.TestCase):
    def test_camera_contact(self):
        rows = [f'Fork object motion id={i} tracked=4 moved=1 nearby={i%2} lost=0\n' for i in range(24)]
        self.assertTrue(camera_contact(''.join(rows)))
        for bad in (rows[1:], rows[:10] + rows[11:] + rows[:1],
                    [r.replace('tracked=4', 'tracked=1') for r in rows],
                    [r.replace('nearby=1', 'nearby=0') for r in rows]):
            self.assertFalse(camera_contact(''.join(bad)))

    def test_timeline_and_times(self):
        stats = analyze('Fork replay failure\nSkirmish battle ready: map=Geonosis\n' + timed())
        self.assertEqual(stats['both_visible_overlap'], 1)
        self.assertEqual(stats['mesh_inside_visible_nearby'], 1)
        row = stats['examples']['mesh_inside_visible_nearby']
        self.assertEqual((row['source_present']['id'], row['second_present']['id']), (11, 12))
        self.assertEqual(row['aay'], dict(sync=124, start=360, end=600, overlap_ns=84))
        self.assertEqual(row['motion']['nearby'], 2)
        self.assertEqual(row['sampled_motion']['first'], 390)
        self.assertEqual(stats['owner_wall_time']['saved_ns'], dict(mean=5500, median=5500))

    def test_debt_repeat_is_the_visible_pair(self):
        trace = timed().replace('queued=111', 'queued=101', 1)
        receipts = {123: (101, 111)}
        self.assertEqual(analyze(trace, repeats=receipts)['debt_visible_nearby'], 1)
        for bad in ({}, {124: (101, 111)}, {123: (111, 101)}, {123: (100, 111)}):
            with self.assertRaises(RuntimeError):
                analyze(trace, repeats=bad)
        for bad in (trace.replace(SAMPLED, ''), trace.replace('nearby=2', 'nearby=0')):
            with self.assertRaises(RuntimeError):
                analyze(bad, repeats=receipts)

    def test_old_record_is_not_mesh_proof(self):
        stats = analyze(pair())
        self.assertEqual(stats['visible_overlap'], 1)
        self.assertEqual(stats['mesh_inside'], 0)
        self.assertEqual(stats['measured'], 0)
        self.assertIsNone(stats['owner_wall_time']['source_ns'])
        self.assertEqual(analyze(pair(worlds=0))['both_visible_overlap'], 0)

    def test_unambiguous_costs_only(self):
        for trace in (cost(1) + timed(), timed().replace('clock sync=123', 'clock sync=122', 1),
                      timed().replace('Fork scale render: ns=2700\n', '')):
            with self.subTest(trace=trace):
                self.assertEqual(analyze(trace)['owner_wall_time']['pairs'], 0)

    def test_motion_needs_the_second_display(self):
        stats = analyze(timed().replace('motion id=12', 'motion id=11'))
        self.assertEqual(stats['mesh_inside_visible'], 1)
        self.assertEqual(stats['mesh_inside_visible_nearby'], 0)
        self.assertIsNone(stats['examples']['mesh_inside_visible']['motion'])

    def test_bad_evidence(self):
        for bad in (timed() + SAMPLED, timed().replace('nearby=2', 'nearby=6'),
                    timed().replace('generation=4', 'generation=5', 1),
                    timed().replace('present_id=11', 'present_id=22'),
                    timed().replace('first=390', 'first=0'),
                    timed().replace('first=390', 'first=360'),
                    timed().replace('first=390', 'first=445'),
                    timed().replace('first=390', 'first=600'),
                    timed().replace('points=1', 'points=2'),
                    timed().replace('motion sync=123', 'motion sync=124'),
                    timed().replace('serial=2 points', 'serial=1 points'),
                    timed().replace('points=1', 'points=x')):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                analyze(bad)

    def test_unrelated_only_overlap(self):
        log = timed().replace('inside=2 sample=380', 'inside=0 sample=0')
        # The source, not the second, completes an ordinary draw inside AAY.
        log = log.replace('inside=0 sample=0', 'inside=2 sample=380', 1)
        stats = analyze(log.replace('inside=1 first=390', 'inside=0 first=0'))
        self.assertEqual(stats['overlap'], 0)
        self.assertEqual(stats['mesh_inside'], 0)
        self.assertEqual(stats['examples'], {})

    def test_wraparound(self):
        log = timed().replace('sync=123', 'sync=4294967295').replace('sync=124', 'sync=0')
        self.assertEqual(analyze(log)['examples']['mesh_inside_visible']['aay']['sync'], 0)


if __name__ == '__main__':
    unittest.main()
