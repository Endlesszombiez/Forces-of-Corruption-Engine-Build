"""Translated draw slots are valid even if the enclosing phase cannot close."""
import unittest

from phase_blocks import validate, validate_programs, validate_slots
from test_frame_overlap import tick
from test_phase_programs import FIRST, PAIR, PROGRAM, SECOND, VALID as PROGRAMS
from test_shader_channels import SAMPLE, STORAGE
from test_view_snapshot import RECORD


SLOTS = ('Fork phase slots serial=2 source=1 planned=3 submitted=3 static=1 projected=2 '
         'failed=0 bytes=256 first=374 last=439\n')
VALID = PAIR + SLOTS
STATIC = ('Fork phase slots serial=2 source=1 planned=1 submitted=1 static=1 projected=0 '
          'failed=0 bytes=0 first=380 last=380\n')


MOTION = ('Fork slot motion serial=2 projected_first=374 projected_last=439 moved=1 '
          'moving_first=439 moving_last=439\n')
STILL = ('Fork slot motion serial=2 projected_first=0 projected_last=0 moved=0 '
         'moving_first=0 moving_last=0\n')
STRICT = VALID + MOTION


def hidden_pair(log):
    hidden = log.replace('status=0', 'status=141953144').replace(tick(), '').replace(tick(1, 6, 123), '')
    return (hidden.replace('serial=1 ', 'serial=5 ').replace('serial=2 ', 'serial=6 ')
            .replace('source=1 ', 'source=5 ').replace('id=11 ', 'id=15 ').replace('id=12 ', 'id=16 '))


class PhaseSlots(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                self.assertIn(old, VALID)
                validate_slots(VALID.replace(old, new, 1))

    def test_mixed_slots(self):
        self.assertEqual(validate_slots(VALID), dict(views=1, planned=3, submitted=3, static=1, projected=2,
                         failed=0, bytes=256, presented=3, occluded=0, overlapping=1, returns_inside=2))
        for audit in validate, validate_programs:
            self.assertEqual(audit(PROGRAMS), audit(PROGRAMS + SLOTS))

    def test_static_only_and_unmatched_phase(self):
        for report in (PAIR.replace(SECOND + PROGRAM, ''), PAIR.replace(PROGRAM, PROGRAM.replace(
                'shape=0 empty=0 matched=1 submitted=1 states=6 calls=5 patches=5 meshes=4 first=375 last=440',
                'shape=1 empty=0 matched=0 submitted=0 states=0 calls=0 patches=0 meshes=0 first=0 last=0'))):
            result = validate_slots(report + STATIC)
            self.assertEqual((result['static'], result['projected'], result['bytes'], result['returns_inside']),
                             (1, 0, 0, 1))
        with self.assertRaises(RuntimeError):
            validate_slots(PAIR + STATIC.replace('last=380', 'last=381'))

    def test_partial_phase(self):
        partial = SECOND.split('Fork owned phase')[0] + (
            'Fork owned phase serial=2 offered=2 closed=0 partial=2 unknown=0 nested=0 expected=0 '
            'began=0 ended=0 meshes=0 states=0 geometry=0 retained=0 resources=0 inherited=0 '
            'first_use=0 conflicts=0 first=0 last=0 errors=0\n')
        self.assertEqual(validate_slots(VALID.replace(SECOND + PROGRAM, partial)), validate_slots(VALID))

    def test_tick_diagnostics(self):
        for interval, count in (('', 0), (tick(374, 439), 0), (tick(380, 420), 0), (tick(380, 450), 1)):
            totals = validate_slots(VALID.replace(tick(), interval))
            self.assertEqual((totals['overlapping'], totals['returns_inside']), (int(bool(count)), count))
        self.assertFalse(validate_slots(VALID.replace('inside=2 sample=380', 'inside=0 sample=0'))['overlapping'])

    def test_presentation(self):
        hidden = VALID.replace('status=0', 'status=141953144')
        with self.assertRaises(RuntimeError):
            validate_slots(hidden)
        totals = validate_slots(PAIR + STATIC + hidden_pair(VALID))
        self.assertEqual((totals['presented'], totals['occluded'], totals['static'], totals['projected']),
                         (1, 3, 2, 2))

    def test_rigid_layout(self):
        a = 'Fork rigid layouts serial=1 planned=3 exact=2 fallback=1 capacity=0 bound=0 submitted=0 failed=0\n'
        b = 'Fork rigid layouts serial=2 planned=0 exact=0 fallback=0 capacity=0 bound=2 submitted=2 failed=0\n'
        totals = validate_slots(STRICT + a + b, require_projected=True, require_layouts=True)
        self.assertEqual((totals['layout_exact'], totals['layout_fallback'], totals['layout_presented']), (2, 1, 2))
        for extra in ('', a, b, a + b + a, a + b + b, a.replace('exact=2', 'exact=1') + b,
                      a.replace('exact=2 fallback=1', 'exact=1 fallback=2') + b,
                      a + b.replace('submitted=2', 'submitted=1'), a + b.replace('failed=0', 'failed=1'),
                      a.replace('capacity=0', 'capacity=1') + b, a + b.replace('serial=2', 'serial=7')):
            with self.subTest(extra=extra), self.assertRaises(RuntimeError):
                validate_slots(STRICT + extra, require_layouts=True)

    def test_strict_motion(self):
        totals = validate_slots(STRICT + hidden_pair(STRICT), require_projected=True)
        for status in ('presented', 'occluded'):
            self.assertEqual(totals[status + '_projected'], 2)
            self.assertEqual(totals[status + '_moved'], 1)
            self.assertEqual(totals[status + '_returns_inside'], 2)
            self.assertEqual(totals[status + '_overlapping'], 1)
            self.assertEqual(totals[status + '_moving_returns_inside'], 1)
            self.assertEqual(totals[status + '_moving_overlapping'], 1)
        partial = STRICT.replace(SECOND + PROGRAM, '') + hidden_pair(PAIR + STATIC + STILL)
        self.assertEqual(validate_slots(partial, require_projected=True)['occluded_moved'], 0)
        both = STRICT.replace('moved=1 moving_first=439', 'moved=2 moving_first=374')
        self.assertEqual(validate_slots(both, require_projected=True)['presented_moving_returns_inside'], 2)

    def test_motion_requires_real_presented_overlap(self):
        quiet = STRICT.replace('moved=1 moving_first=439 moving_last=439', 'moved=0 moving_first=0 moving_last=0')
        static = PAIR + STATIC + STILL
        for log in (VALID, static, quiet, quiet + hidden_pair(STRICT), static + hidden_pair(STRICT),
                    STRICT.replace(tick(), ''), STRICT.replace(tick(), tick(360, 439)),
                    STRICT.replace(tick(), tick(439, 510)), STRICT.replace(tick(), tick(sync=125)),
                    STRICT.replace('inside=2 sample=380', 'inside=0 sample=0')):
            with self.subTest(log=log[-170:]), self.assertRaises(RuntimeError):
                validate_slots(log, require_projected=True)
        totals = validate_slots(quiet + hidden_pair(STRICT))
        self.assertEqual((totals['presented_moving_returns_inside'], totals['occluded_moving_returns_inside']), (0, 1))

    def test_motion_bijection_and_bounds(self):
        for row in ('', MOTION * 2, MOTION.rstrip() + ' extra=0\n', MOTION.replace('serial=2', 'serial=3')):
            with self.subTest(row=row), self.assertRaises(RuntimeError):
                validate_slots(VALID + row, require_projected=True)
        for old, new in (('projected_first=374', 'projected_first=373'), ('projected_last=439', 'projected_last=440'),
                         ('projected_first=374', 'projected_first=0'), ('moving_first=439', 'moving_first=373'),
                         ('moving_last=439', 'moving_last=440'), ('moving_first=439', 'moving_first=410'),
                         ('moving_last=439', 'moving_last=0'), ('moved=1', 'moved=3'), ('moved=1', 'moved=0'),
                         ('moved=1', 'moved=2'), ('projected_last=439', 'projected_last=438')):
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                validate_slots(VALID + MOTION.replace(old, new))
        for invalid in (PAIR + STATIC, PAIR + STATIC + STILL.replace('projected_first=0', 'projected_first=380'),
                        PAIR + STATIC + STILL.replace('moving_last=0', 'moving_last=380'),
                        STRICT.replace('poses=3 moved=2', 'poses=3 moved=0')):
            with self.subTest(log=invalid[-170:]), self.assertRaises(RuntimeError):
                validate_slots(STRICT + hidden_pair(invalid), require_projected=True)

    def test_records(self):
        for row in (SLOTS, RECORD, STORAGE, FIRST, tick()):
            if row != tick():
                self.reject([(row, '')])
            self.reject([(row, row * 2), (row, row.rstrip() + ' extra=1\n')])
        self.reject([(SLOTS, SLOTS + SAMPLE.replace('source=3 serial=4', 'source=1 serial=2')),
                     (SLOTS, SLOTS.replace('source=1', 'source=2')),
                     (SLOTS, SLOTS.replace('serial=2', 'serial=3')),
                     ('serial=1 compiled=1', 'serial=1 compiled=0'),
                     ('capacity=0 submitted=1', 'capacity=1 submitted=1'),
                     ('serial=1 sequence=7', 'serial=1 sequence=8'),
                     ('serial=2 sequence=7', 'serial=2 sequence=9'),
                     ('Fork tick lease serial=2 sequence=7 sync=123 generation=4\n', '')])

    def test_worker_and_pin(self):
        self.reject([('serial=2 mode=worker', 'serial=2 mode=inline'),
                     ('producer=123', 'producer=124'), ('consumer=456', 'consumer=457'),
                     ('present id=12', 'present id=23'), ('at=100', 'at=115'),
                     ('snapshot sync=123', 'snapshot sync=124'), ('source=1 serial=2', 'source=3 serial=2'),
                     ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                     ('pinned=12345', 'pinned=234'), ('own=12345', 'own=234'),
                     ('generation=4 baseline=27', 'generation=5 baseline=27'),
                     ('meshes=5 poses=3', 'meshes=7 poses=3'), ('meshes=5 poses=3', 'meshes=2 poses=2'),
                     ('meshes=5 poses=3', 'meshes=5 poses=1'), ('meshes=5 poses=3', 'meshes=3 poses=3')])

    def test_accounting_and_bounds(self):
        for old, new in (('planned=3', 'planned=4'), ('submitted=3', 'submitted=2'), ('static=1', 'static=2'),
                         ('projected=2', 'projected=1'), ('failed=0', 'failed=1'), ('bytes=256', 'bytes=0'),
                         ('bytes=256', 'bytes=112'), ('bytes=256', 'bytes=257'), ('bytes=256', 'bytes=12256'),
                         ('first=374', 'first=332'), ('last=439', 'last=445'), ('last=439', 'last=373')):
            self.reject([(SLOTS, SLOTS.replace(old, new))])
        self.reject([(SLOTS, STATIC.replace('=1 submitted=1 static=1', '=0 submitted=0 static=0'))])


if __name__ == '__main__':
    unittest.main()
