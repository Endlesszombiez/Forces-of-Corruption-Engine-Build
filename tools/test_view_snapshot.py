"""Synthetic fresh-camera traces. No installed game or test fixture is needed."""
import unittest

from analyze_view_snapshot import analyze
from test_frame_overlap import replay, tick, visual
from test_analyze_scene_reuse import cost


RECORD = ('Fork view snapshot sync=123 source=1 serial=2 present_id=12 meshes=5 poses=3 moved=2 '
          'uploads=1 bytes=384 quads=4 points=2 inside=1 first=390 status=0 errors=0\n')


def valid():
    coverage = (' quads=8 moved=3 meshes=6 other_meshes=0 adopted=0 billboards=2'
                ' worlds=4 rejected_worlds=1 tick_worlds=2 optional=0 derived_worlds=1\n')
    source = replay(1, inside=0, sample=0).replace('at=701', 'at=100')
    for key, before, after in (('queued', 111, 10), ('start', 222, 20), ('first_draw', 333, 30),
                               ('last_draw', 444, 40), ('end', 555, 50)):
        source = source.replace(f'{key}={before}', f'{key}={after}')
    second = replay(2).replace('Fork replay', RECORD + 'Fork replay')
    return (cost(600) + visual(11, 3) + source.rstrip() + coverage + cost(300)
            + visual(12, 4) + second.rstrip() + coverage + tick())


class ViewSnapshot(unittest.TestCase):
    def test_two_views_with_mesh_completion(self):
        stats = analyze('Fork replay failure\nSkirmish battle ready: map=Geonosis\n' + valid())
        self.assertEqual((stats['samples'], stats['visible'], stats['visible_inside']), (1, 1, 1))
        self.assertEqual((stats['meshes'], stats['poses'], stats['moved'], stats['points']), (5, 3, 2, 2))
        self.assertEqual((stats['uploads'], stats['bytes'], stats['quads']), (1, 384, 4))
        self.assertEqual(stats['owner_wall_time']['saved_ns']['median'], 300)
        example = stats['examples']['visible_inside']
        self.assertEqual((example['source']['serial'], example['second']['serial']), (1, 2))
        self.assertEqual(example['aay'], dict(sync=124, start=360, end=600, overlap_ns=84))

    def test_mesh_stamp_distinct_from_generic_draw(self):
        stats = analyze(valid().replace('inside=1 first=390', 'inside=0 first=0'))
        self.assertEqual((stats['visible'], stats['visible_inside']), (1, 0))
        self.assertNotIn('visible_inside', stats['examples'])

    def test_present_and_source_identity(self):
        for old, new in (('source=1', 'source=2'), ('source=1', 'source=0'), ('at=100', 'at=112'),
                         ('serial=2', 'serial=3'), ('generation=4', 'generation=5'),
                         ('snapshot sync=123', 'snapshot sync=124'), ('present_id=12', 'present_id=13'),
                         ('producer=123', 'producer=456'), ('status=0', 'status=-1'), ('errors=0', 'errors=1'),
                         ('present id=11', 'present id=10'), ('generation=4 baseline=27 present_id=11', '')):
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                analyze(valid().replace(old, new, 1))
        for bad in (valid() + RECORD, valid().replace(RECORD, ''), valid().replace(RECORD, RECORD.rstrip()+' extra=5\n')):
            with self.assertRaises(RuntimeError):
                analyze(bad)

    def test_bad_snapshot_counts_or_timing(self):
        for old, new in (('meshes=5', 'meshes=7'), ('poses=3', 'poses=5'), ('moved=2', 'moved=4'),
                         ('uploads=1', 'uploads=0'), ('bytes=384', 'bytes=383'), ('quads=4', 'quads=10'),
                         ('points=2', 'points=3'), ('inside=1', 'inside=3'), ('first=390', 'first=0'),
                         ('first=390', 'first=360'), ('first=390', 'first=445'), ('first=390', 'first=600'),
                         ('errors=0', 'errors=1'), ('status=0', 'status=-1')):
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                analyze(valid().replace(RECORD, RECORD.replace(old, new)))
        with self.assertRaises(RuntimeError):
            analyze(valid() + tick())

    def test_motion_and_region_cannot_be_borrowed(self):
        for old, new in (('region id=12', 'region id=13'), ('motion id=12', 'motion id=13'),
                         ('tiles=3', 'tiles=1'), ('nearby=2', 'nearby=0')):
            stats = analyze(valid().replace(old, new))
            self.assertEqual((stats['inside_frames'], stats['visible'], stats['visible_inside']), (1, 0, 0))

    def test_camera_translation_must_be_observed(self):
        for old, new in (('eye=4', 'eye=3'), ('cut=0', 'cut=1'), ('translated=1', 'translated=0'),
                         ('scene=2', 'scene=3'), ('birth=0', 'birth=5'), ('eye=4', 'eye=8')):
            with self.subTest(old=old, new=new):
                count = 1 if old in ('birth=0', 'scene=2') or new == 'eye=8' else -1
                stats = analyze(valid().replace(old, new, count))
                self.assertEqual((stats['translated'], stats['visible']), (0, 0))
        with self.assertRaises(RuntimeError):
            analyze(valid().replace('eye=4', 'eye=nan'))
        missing = '\n'.join(line for line in valid().splitlines() if 'scene camera' not in line)
        self.assertEqual(analyze(missing)['visible'], 0)

    def test_receipt_bound_to_same_track(self):
        proof = 'Fork mesh witness id=12 track=1234 at=400\n'
        stats = analyze(valid() + proof)
        self.assertEqual(stats['witnessed'], 1)
        self.assertEqual(stats['examples']['witnessed']['witness'], dict(track=1234, at=400))
        self.assertFalse(analyze(valid())['witnessed'])
        for trace in (valid() + proof*2, valid() + proof.replace('400', '385'),
                      valid() + proof.replace('400', '445'), valid() + proof.replace('1234', '0'),
                      valid().replace('nearby=2', 'nearby=0') + proof):
            with self.assertRaises(RuntimeError):
                analyze(trace)

    def test_tick_wrap(self):
        trace = valid().replace('sync=123', 'sync=4294967295').replace('sync=124', 'sync=0')
        self.assertEqual(analyze(trace)['examples']['visible_inside']['aay']['sync'], 0)


if __name__ == '__main__':
    unittest.main()
