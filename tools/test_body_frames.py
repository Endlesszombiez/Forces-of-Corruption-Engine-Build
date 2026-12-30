"""Full-body worker submissions from a pinned source and a single next update."""
import unittest

from body_frames import validate
from test_analyze_scene_reuse import SAMPLED
from test_frame_overlap import tick
from test_view_snapshot import RECORD, valid


LEASE = 'Fork display lease serial=2 old=4 version=6 pages=2 selection=1\n'
BODY = ('Fork body sample sync=123 source=1 serial=2 prefix=3 world=100 suffix=20 '
        'uploads=5 frame_draws=123 applied=1 status=0\n')
SAMPLE = 'Fork resample sync=123 source=1 serial=2 present_id=12 worlds=2 quads=1 status=0 errors=0\n'
ARENA = 'Fork frame storage serial=2 own=256 pinned=12345\n'
VALID = (valid().replace(RECORD, SAMPLE + LEASE + BODY)
         .replace('Fork present id=12', ARENA + SAMPLED + 'Fork present id=12'))
STILL = SAMPLED.replace('points=1 inside=1 first=390', 'points=0 inside=0 first=0')


def extra(log):
    return (log.replace(tick(), '').replace('serial=1 ', 'serial=5 ').replace('serial=2 ', 'serial=6 ')
            .replace('source=1 ', 'source=5 ').replace('id=11 ', 'id=15 ').replace('id=12 ', 'id=16 '))


class BodyFrames(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, VALID)
                with self.assertRaises(RuntimeError):
                    validate(VALID.replace(old, new, 1))

    def test_presented_overlap(self):
        expected = dict(pages=2, bodies=1, moving=1, overlapping=1, moving_inside=1, prefix=3, world=100,
                        suffix=20, uploads=5, frame_draws=123, worlds=2, quads=1, points=1)
        self.assertEqual(validate(VALID), expected)
        wrapped = VALID.replace('sync=123', 'sync=4294967295').replace('sync=124', 'sync=0')
        self.assertEqual(validate(wrapped), expected)
        sky = VALID.replace('prefix=3 world=100', 'prefix=0 world=103').replace('uploads=5', 'uploads=0')
        self.assertEqual(validate(sky), dict(expected, prefix=0, world=103, uploads=0))

    def test_stationary_and_ordinary_resample_do_not_count_as_motion(self):
        still = VALID.replace(SAMPLED, STILL).replace('worlds=2 quads=1', 'worlds=0 quads=0')
        totals = validate(VALID + extra(still))
        self.assertEqual((totals['bodies'], totals['overlapping'], totals['moving_inside']), (2, 2, 1))
        self.assertEqual(validate(VALID + extra(VALID.replace(LEASE + BODY, ''))), validate(VALID))
        with self.assertRaises(RuntimeError):
            validate(still + extra(VALID.replace(LEASE + BODY, '')))
        self.reject([(SAMPLED, STILL), ('inside=2 sample=380', 'inside=0 sample=0'),
                     ('inside=1 first=390', 'inside=0 first=0')])

    def test_required_records_and_order(self):
        self.reject([('version=6', 'version=7'), ('pages=2', 'pages=1'),
                     ('version=6 pages=2', 'version=21 pages=17')])
        for row in (LEASE, BODY, SAMPLE, SAMPLED, ARENA, tick()):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' extra=1\n')])
        self.reject([(SAMPLE, SAMPLE + RECORD), (ARENA, ARENA + ARENA.replace('serial=2', 'serial=1')),
                     (SAMPLE, SAMPLE + SAMPLE.replace('serial=2', 'serial=1')),
                     (ARENA + SAMPLED, SAMPLED + ARENA)])
        for mark in ('Fork present id=12', tick()):
            with self.subTest(mark=mark), self.assertRaises(RuntimeError):
                validate(VALID.replace(BODY, '').replace(mark, BODY + mark))

    def test_draw_coverage(self):
        for old, new in (('sync=123', 'sync=124'), ('source=1', 'source=3'), ('serial=2', 'serial=3'),
                         ('prefix=3', 'prefix=2'), ('world=100 suffix=20', 'world=120 suffix=0'),
                         ('world=100 suffix=20', 'world=0 suffix=120'), ('uploads=5', 'uploads=457'),
                         ('frame_draws=123', 'frame_draws=122'), ('applied=1', 'applied=0'),
                         ('status=0', 'status=-1')):
            self.reject([(BODY, BODY.replace(old, new))])
        self.reject([('draws=123', 'draws=124'), ('serial=2 mode=worker draws=123', 'serial=2 mode=worker draws=124'),
                     ('worlds=2 quads=1', 'worlds=5 quads=1'), ('worlds=2 quads=1', 'worlds=2 quads=9'),
                     ('points=1', 'points=3'), ('points=1', 'points=0'), ('first=390', 'first=0')])

    def test_ancestry_and_ownership(self):
        self.reject([('present id=12', 'present id=13'), ('present id=11', 'present id=13'),
                     ('serial=1 mode=worker', 'serial=1 mode=inline'), ('serial=2 mode=worker', 'serial=2 mode=inline'),
                     ('producer=123', 'producer=456'), ('consumer=456', 'consumer=0'),
                     ('generation=4', 'generation=5'), ('generation=4', 'generation=0'), ('at=100', 'at=112'),
                     ('first_draw=333', 'first_draw=112'), ('end=555', 'end=703'),
                     ('status=0', 'status=141953144'), ('errors=0', 'errors=1'),
                     ('own=256', 'own=12345'), ('own=256', 'own=0'), ('pinned=12345', 'pinned=10'),
                     ('motion sync=123', 'motion sync=124')])
        for old, new in (('source=1', 'source=3'), ('present_id=12', 'present_id=11'),
                         ('sync=123', 'sync=124'), ('errors=0', 'errors=1'), ('status=0', 'status=141953144')):
            self.reject([(SAMPLE, SAMPLE.replace(old, new))])

    def test_observed_return_on_next_tick(self):
        self.reject([(tick(), tick(sync=125)), (tick(), tick(380, 444)), (tick(), tick(360, 390)),
                     (tick(), tick(360, 385) + tick(385, 444)), ('sample=380', 'sample=0'),
                     ('first=390', 'first=445'), ('inside=2 sample=380', 'inside=124 sample=380')])


if __name__ == '__main__':
    unittest.main()
