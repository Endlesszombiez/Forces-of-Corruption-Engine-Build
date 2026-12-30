"""Paid source, translated state program, and a separate resampled world."""
import unittest

from phase_blocks import validate, validate_programs
from test_frame_overlap import tick
from test_phase_blocks import PHASE, SOURCE, VALID as RESAMPLED
from test_shader_channels import STORAGE
from test_tick_assets import trace
from test_view_snapshot import RECORD


FIRST = (PHASE + SOURCE).replace('serial=3', 'serial=1').replace('first=1375 last=1440', 'first=34 last=39')
SECOND = (PHASE + SOURCE).replace('serial=3', 'serial=2').replace('first=1375 last=1440', 'first=375 last=440')
PROGRAM = ('Fork phase programs serial=2 source=1 offered=1 missing=0 shape=0 empty=0 matched=1 '
           'submitted=1 states=6 calls=5 patches=5 meshes=4 first=375 last=440\n')
PAIR = trace() + STORAGE + FIRST + SECOND + PROGRAM
VALID = PAIR + RESAMPLED


class PhasePrograms(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                self.assertIn(old, VALID)
                validate_programs(VALID.replace(old, new, 1))

    def test_matched(self):
        self.assertEqual(validate_programs(VALID), dict(views=1, presented=1, occluded=0, offered=1,
                         missing=0, shape=0, empty=0, matched=1, submitted=1, states=6, calls=5, patches=5,
                         meshes=4, overlapping=1, returns_inside=2))
        self.assertEqual(validate(VALID), validate(VALID.replace(PROGRAM, '')))

    def test_overlap_only_counts_observed_returns(self):
        for interval, count in (('', 0), (tick(375, 440), 0), (tick(380, 420), 0), (tick(380, 450), 1)):
            with self.subTest(interval=interval):
                totals = validate_programs(VALID.replace(tick(), interval))
                self.assertEqual((totals['overlapping'], totals['returns_inside']), (int(bool(count)), count))

    def test_missing_or_malformed_evidence(self):
        for row in (PROGRAM, STORAGE, RECORD, SECOND, tick()):
            if row != tick():
                self.reject([(row, '')])
            self.reject([(row, row * 2), (row, row.rstrip() + ' extra=1\n')])
        self.reject([(PROGRAM, PROGRAM + PROGRAM.replace('serial=2', 'serial=4')),
                     ('serial=2 source=1 offered=', 'serial=2 source=3 offered='),
                     ('serial=4 compiled=0', 'serial=4 compiled=1'), (FIRST, '')])

    def test_ownership_and_presentation(self):
        self.reject([('lease serial=1 sequence=7', 'lease serial=1 sequence=8'),
                     ('lease serial=2 sequence=7', 'lease serial=2 sequence=6'),
                     ('pinned=12345', 'pinned=101'), ('own=12345', 'own=101'),
                     ('producer=123', 'producer=124'), ('consumer=456', 'consumer=457'),
                     ('present id=12', 'present id=23'), ('at=100', 'at=115'),
                     ('snapshot sync=123', 'snapshot sync=125'), ('source=1 serial=2', 'source=3 serial=2'),
                     ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                     ('generation=4 baseline=27', 'generation=5 baseline=27')])
        with self.assertRaises(RuntimeError):
            validate_programs(PAIR.replace('status=0', 'status=141953144') + RESAMPLED)

    def test_reject_false_execution(self):
        for old, new in (('offered=1', 'offered=2'), ('matched=1', 'matched=0'), ('empty=0', 'empty=1'),
                         ('shape=0', 'shape=1'), ('missing=0', 'missing=1'), ('submitted=1', 'submitted=0'),
                         ('states=6', 'states=12'), ('calls=5', 'calls=7'), ('calls=5', 'calls=0'), ('calls=5', 'calls=4'),
                         ('patches=5', 'patches=6'), ('patches=5', 'patches=0'), ('meshes=4', 'meshes=5'),
                         ('meshes=4', 'meshes=0'), ('first=375', 'first=374'), ('last=440', 'last=445'),
                         ('last=440', 'last=374')):
            self.reject([(PROGRAM, PROGRAM.replace(old, new))])
        self.reject([(FIRST, FIRST.replace('states=11', 'states=5'))])

    def test_no_source_block_only_permits_a_miss(self):
        # Keep one genuine matched pair to isolate the accounting for a second, unmatched pair.
        miss = ('Fork phase programs serial=2 source=1 offered=1 missing=1 shape=0 empty=0 matched=0 '
                'submitted=0 states=0 calls=0 patches=0 meshes=0 first=0 last=0\n')
        second_pair = PAIR.replace(FIRST, '').replace(PROGRAM, miss).replace(tick(), '').replace(tick(1, 6, 123), '')
        second_pair = (second_pair.replace('serial=1 ', 'serial=5 ').replace('serial=2 ', 'serial=6 ')
                       .replace('source=1 ', 'source=5 ').replace('id=11 ', 'id=15 ').replace('id=12 ', 'id=16 '))
        self.assertEqual(validate_programs(VALID + second_pair)['missing'], 1)
        for old, new in (('missing=1 shape=0', 'missing=0 shape=1'), ('calls=0', 'calls=1'),
                         ('first=0 last=0', 'first=375 last=440'), ('patches=0', 'patches=1')):
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                validate_programs(VALID + second_pair.replace(old, new))


if __name__ == '__main__':
    unittest.main()
