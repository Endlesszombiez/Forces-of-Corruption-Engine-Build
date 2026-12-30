import unittest
from analyze_skin_groups import verify
from test_frame_overlap import replay, tick


def evidence():
    return (replay(1) + tick() +
            'Fork tick lease serial=1 sequence=7 sync=123 generation=4\n'
            'Fork opaque groups serial=1 thread=789 sealed=7 offered=2 attempts=2 accepted=1 groups=2 tasks=5 '
            'sorted=2 busy=0 unsupported=0 late=1 invalid=0 changed=0 capacity=0 local=4 closed=4 '
            'phase=0 skin=1 material=0 technique=0 registry=0\n'
            'Fork skin groups serial=1 grouped=3 compiled=2 submitted=2 repeated=0 exhausted=0 '
            'first=380 last=396 errors=0\n'
            'Fork skin runs serial=1 groups=2 tasks=3 recorded=3 inherited=0 cut=0\n'
            'Fork skin draws serial=1 attempts=3 unbound=0 layout=1 overwritten=0 capacity=0 recorded=2 draws=2 '
            'bones=6 unique=4 replayed=0 roots=2 root_only=0 first=380 last=396 errors=0\n')


class SkinGroups(unittest.TestCase):
    def test_fresh_worker_submission(self):
        self.assertEqual(verify(evidence())['overlapping'], 1)

    def test_reject_unearned_coverage(self):
        for field, change in [('thread=789', 'thread=456'), ('compiled=2', 'compiled=1'),
                              ('submitted=2', 'submitted=0'), ('grouped=3', 'grouped=2'),
                              ('first=380', 'first=110'), ('cut=0', 'cut=1'), ('generation=4', 'generation=5'),
                              ('repeated=0', 'repeated=1'), ('sync=124', 'sync=125'), ('closed=4', 'closed=0'),
                              ('status=0', 'status=141953144'), ('bones=6', 'bones=0'),
                              ('sync=123', 'sync=122'), ('inherited=0', 'inherited=1'),
                              ('layout=1', 'layout=0'), ('attempts=3', 'attempts=4'),
                              ('first=380', 'first=375'), ('last=396', 'last=397'),
                              ('layout=1 overwritten=0', 'layout=0 overwritten=1')]:
            with self.subTest(field=field), self.assertRaises(RuntimeError):
                verify(evidence().replace(field, change, 1))
        with self.assertRaises(RuntimeError):
            verify(evidence() + evidence())
