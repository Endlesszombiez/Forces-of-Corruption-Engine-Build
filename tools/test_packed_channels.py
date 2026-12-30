"""Synthetic packed shader evidence on top of the existing paid worker fixture."""
import unittest

from shader_channels import validate, validate_packed
from test_shader_channels import PROJECTED, STORAGE, VALID, VIEW, sample_pair


PACKED = ('Fork packed channels serial=2 planned=2 submitted=2 moved=1 failed=0 capacity=0 '
          'native=384 static=180 first=395\n')


class PackedChannels(unittest.TestCase):
    def test_paid_worker_and_distinct_presentation_status(self):
        expected = dict(views=1, observed=1, presented=1, planned=2, submitted=2, moved=1,
                        failed=0, capacity=0, native=384, static=180)
        self.assertEqual(validate_packed(VALID + PACKED + sample_pair()), expected)
        self.assertEqual(validate_packed((VALID + PACKED).replace('status=0', 'status=141953144')),
                         dict(expected, presented=0))
        self.assertEqual(validate(VALID), validate(VALID + PACKED))

    def test_exact_lane_bounds_and_no_static_bytes(self):
        for native, static in ((128, 0), (448, 0), (512, 64), (512, 384)):
            row = PACKED.replace('native=384 static=180', f'native={native} static={static}')
            self.assertEqual(validate_packed(VALID + row)['static'], static)

    def test_reject_bad_packing_or_partial_submission(self):
        for old, new in (
            ('planned=2', 'planned=3'), ('submitted=2', 'submitted=1'),
            ('planned=2 submitted=2', 'planned=1 submitted=1'), ('moved=1', 'moved=0'),
            ('moved=1', 'moved=2'), ('capacity=0', 'capacity=1'),
            ('planned=2 submitted=2 moved=1 failed=0', 'planned=3 submitted=2 moved=1 failed=1'),
            ('native=384', 'native=385'), ('static=180', 'static=181'), ('static=180', 'static=388'),
            ('static=180', 'static=260'), ('native=384', 'native=632'),
            ('native=384 static=180', 'native=8176 static=8000'),
            ('native=384 static=180', 'native=0 static=0'),
        ):
            with self.subTest(new=new), self.assertRaises(RuntimeError):
                validate_packed(VALID + PACKED.replace(old, new))

    def test_one_record_per_translated_destination(self):
        capacity = ('Fork packed channels serial=4 planned=0 submitted=0 moved=0 failed=0 capacity=1 '
                    'native=0 static=0 first=0\n')
        for rows in ('', PACKED * 2, PACKED.rstrip() + ' extra=0\n', PACKED.replace('moved=1', 'moved=-1'),
                     PACKED.replace('serial=2', 'serial=1'), PACKED.replace('serial=2', 'serial=4'),
                     PACKED + capacity, PACKED + PACKED.replace('serial=2', 'serial=9')):
            with self.subTest(rows=rows), self.assertRaises(RuntimeError):
                validate_packed(VALID + sample_pair() + rows)

    def test_reject_unverified_source_or_destination(self):
        for old, new in (
            (VIEW, ''), (PROJECTED, ''), (STORAGE, ''), ('lease serial=2', 'lease serial=8'),
            ('source=1 serial=2', 'source=7 serial=2'), ('consumer=456', 'consumer=123'),
            ('serial=2 mode=worker', 'serial=2 mode=inline'),
            ('present id=12', 'present id=15'), ('pinned=12345', 'pinned=12344'),
            ('status=0 at=702', 'status=0 at=553'),
        ):
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                validate_packed(VALID.replace(old, new) + PACKED)

    def test_motion_and_observation_are_distinct(self):
        self.assertEqual(validate_packed(VALID + PACKED.replace('first=395', 'first=0'))['observed'], 0)
        all_packed = VALID.replace('exact=3 moved=2', 'exact=3 moved=1')
        self.assertEqual(validate_packed(all_packed + PACKED.replace('first=395', 'first=391'))['observed'], 1)
        for stamp in (0, 395):
            with self.subTest(stamp=stamp), self.assertRaises(RuntimeError):
                validate_packed(all_packed + PACKED.replace('first=395', f'first={stamp}'))
        for stamp in (332, 390, 445):
            with self.subTest(stamp=stamp), self.assertRaises(RuntimeError):
                validate_packed(VALID + PACKED.replace('first=395', f'first={stamp}'))
        with self.assertRaises(RuntimeError):
            validate_packed((VALID + PACKED).replace('moved=1 ', 'moved=0 ').replace('first=395', 'first=0'))


if __name__ == '__main__':
    unittest.main()
