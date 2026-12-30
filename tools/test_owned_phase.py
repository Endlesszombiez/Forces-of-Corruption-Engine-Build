import unittest

from analyze_owned_phase import verify
from test_skin_groups import evidence


def log():
    return evidence().replace('accepted=1', 'accepted=2').replace('late=1', 'late=0') + (
        'Fork phase materials serial=1 writes=8\n'
        'Fork owned phase serial=1 offered=2 closed=1 partial=1 unknown=0 nested=0 expected=4 began=1 '
        'ended=1 meshes=4 states=11 geometry=9 retained=3 resources=3 inherited=1 first_use=1 '
        'conflicts=0 first=375 last=440 errors=0\n')


class PhaseCoverage(unittest.TestCase):
    def test_complete(self):
        result = verify(log())
        self.assertEqual(result['totals']['materials'], 8)
        self.assertEqual(result['overlapping'], 1)
        self.assertEqual(result['totals']['meshes'], 4)
        self.assertEqual(result['witness']['at'], 375)

    def test_fixed_state(self):
        record = 'Fork phase fixed serial=1 transforms=2 lights=3\n'
        sample = log().replace('writes=8', 'writes=3') + record
        result = verify(sample)
        self.assertEqual(result['totals']['transforms'], 2)
        self.assertEqual(result['totals']['lights'], 3)
        for bad in [sample + record, sample.replace('lights=3', 'lights=4'),
                    sample.replace('serial=1 transforms', 'serial=2 transforms')]:
            with self.assertRaises(RuntimeError):
                verify(bad)

    def test_reject_incomplete(self):
        for field, change in [('writes=8', 'writes=9'), ('writes=8', 'writes=0'),
                              ('serial=1 writes', 'serial=2 writes'), ('thread=789', 'thread=123'), ('sync=123', 'sync=122'),
                              ('status=0', 'status=1'), ('end=600', 'end=365'),
                              ('meshes=4', 'meshes=3'), ('geometry=9', 'geometry=8'),
                              ('first=375', 'first=100'), ('last=440', 'last=451'),
                              ('partial=1', 'partial=0'), ('began=1', 'began=0'),
                              ('ended=1', 'ended=0'), ('conflicts=0', 'conflicts=1'),
                              ('resources=3', 'resources=12'), ('generation=4', 'generation=3')]:
            with self.subTest(field=field), self.assertRaises(RuntimeError):
                verify(log().replace(field, change, 1))
        with self.assertRaises(RuntimeError):
            verify(log() + log())
