"""Non-overlapping paid phase blocks with an adjacent resampled display."""
import unittest

from phase_blocks import validate
from test_owned_phase import log
from test_shader_channels import SAMPLE, sample_pair


SOURCE = 'Fork phase blocks serial=3 compiled=1 capacity=0 submitted=1 sampled=0 meshes=0\n'
SECOND = 'Fork phase blocks serial=4 compiled=0 capacity=0 submitted=0 sampled=1 meshes=4\n'
PHASE = ''.join(line for line in log().splitlines(True) if line.startswith(('Fork opaque groups', 'Fork owned phase')))
PHASE = PHASE.replace('serial=1', 'serial=3').replace('first=375 last=440', 'first=1375 last=1440')
VALID = sample_pair() + PHASE + SOURCE + SECOND


class PhaseBlocks(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(change=(old, new)), self.assertRaises(RuntimeError):
                self.assertIn(old, VALID)
                validate(VALID.replace(old, new, 1))

    def test_complete_without_overlap(self):
        self.assertEqual(validate(VALID), dict(compiled=1, submitted=1, capacity=0, sampled=1, meshes=4,
                                              sources=1, samples=1, presented=2, occluded=0))

    def test_occluded_is_separate(self):
        mixed = VALID.replace('status=0', 'status=141953144', 2)
        totals = validate(mixed)
        self.assertEqual((totals['presented'], totals['occluded']), (1, 1))
        with self.assertRaises(RuntimeError):
            validate(VALID.replace('status=0', 'status=141953144'))

    def test_receipts(self):
        for row in (SOURCE, SECOND, SAMPLE, PHASE):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' extra=0\n')])
        self.reject([(SECOND, SECOND + SECOND.replace('serial=4', 'serial=7')),
                     ('serial=3 compiled=1', 'serial=3 compiled=0'),
                     ('capacity=0 submitted=1', 'capacity=1 submitted=1'),
                     ('capacity=0 submitted=0', 'capacity=1 submitted=0'),
                     ('submitted=1 sampled=0', 'submitted=0 sampled=0'),
                     ('submitted=1 sampled=0', 'submitted=1 sampled=1'),
                     ('sampled=0 meshes=0', 'sampled=0 meshes=1'),
                     ('compiled=0 capacity=0 submitted=0', 'compiled=1 capacity=0 submitted=1'),
                     ('sampled=1 meshes=4', 'sampled=2 meshes=4'),
                     ('sampled=1 meshes=4', 'sampled=1 meshes=3')])

    def test_source_integrity(self):
        self.reject([('thread=789', 'thread=456'), ('expected=4', 'expected=3'),
                     ('first=1375', 'first=1210'), ('partial=1', 'partial=0'), ('ended=1', 'ended=0'),
                     ('conflicts=0', 'conflicts=1'), ('retained=3', 'retained=2'),
                     ('tick lease serial=3', 'tick lease serial=4'), ('generation=4', 'generation=8')])

    def test_dependency_and_worker(self):
        self.reject([('source=3 serial=4', 'source=2 serial=4'), ('present_id=14 worlds', 'present_id=15 worlds'),
                     ('pinned=12345', 'pinned=111'), ('own=2048', 'own=12345'),
                     ('generation=4 baseline=27 present_id=14', 'generation=5 baseline=27 present_id=14'),
                     ('serial=4 mode=worker', 'serial=4 mode=inline'), ('producer=123', 'producer=456'),
                     ('consumer=456', 'consumer=987'), ('present id=14 sync=123', 'present id=14 sync=112'),
                     ('at=2704', 'at=2500'), ('queued=2111', 'queued=1700'),
                     ('quads=0 status=0 errors=0', 'quads=0 status=0 errors=1'),
                     ('status=0', 'status=141953144'), ('status=0 errors=0 producer', 'status=0 errors=1 producer')])


if __name__ == '__main__':
    unittest.main()
