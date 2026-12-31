"""Synthetic worker HUD receipts. No installed game or GPU required."""
import unittest

from overlay_frames import validate
from test_frame_overlap import replay, tick


def receipt(n=1, **changes):
    row = dict(serial=n, generation=4, offered=2, planned=2, submitted=2, quads=100, groups=20,
               cold=0, capacity=0, unsafe=0, runs=22, recorded=300, applied=300,
               draws=20, rendered=20, fallback=0, first=390, last=440)
    row.update(changes)
    return 'Fork overlay ' + ' '.join(f'{k}={v}' for k, v in row.items()) + '\n'


def display(n=1, **changes):
    return replay(n).replace('Fork replay', receipt(n, **changes) + 'Fork replay')


class OverlayFrames(unittest.TestCase):
    def test_success_and_optional_records(self):
        direct = replay(0).split('Fork replay')[0]
        log = direct + display() + replay(2) + tick() + display(3, offered=8, cold=1,
                                                              capacity=2, unsafe=3, fallback=4)
        self.assertEqual(validate(log), dict(covered=2, missing=1, assembled=1, overlapping=2,
                         offered=10, planned=4, submitted=4, groups=40, quads=200,
                         cold=1, capacity=2, unsafe=3, runs=44, recorded=600, applied=600,
                         draws=40, rendered=40, fallback=4))
        single = display(2, offered=1, planned=1, submitted=1, groups=1, draws=1, rendered=1, first=440)
        self.assertEqual(validate(tick() + display(first=340, last=350) + single)['overlapping'], 1)

    def test_every_group_needs_a_draw_or_explicit_fallback(self):
        one_draw = dict(draws=1, rendered=1, first=440)
        for changes in (dict(groups=2, **one_draw), dict(groups=3, fallback=1, **one_draw),
                        dict(groups=19), dict(groups=19, fallback=1)):
            with self.subTest(changes=changes), self.assertRaisesRegex(RuntimeError, 'Unaccounted overlay groups 2'):
                validate(display() + tick() + display(2, **changes))
        totals = validate(display() + tick() + display(2, groups=2, fallback=1, **one_draw))
        self.assertEqual([totals[k] for k in ('assembled', 'groups', 'rendered', 'fallback')], [1, 22, 21, 1])

    def test_fallback_without_packed_draws(self):
        cold = display(2, planned=0, submitted=0, quads=0, groups=0, cold=2, runs=0, recorded=0,
                       applied=0, draws=0, rendered=0, first=0, last=0, fallback=3)
        totals = validate(display() + cold + tick())
        self.assertEqual([totals[k] for k in ('covered', 'assembled', 'overlapping', 'cold', 'fallback')],
                         [2, 1, 1, 2, 3])

    def test_every_receipt_checked(self):
        for changes in (dict(generation=3), dict(serial=1), dict(offered=1), dict(cold=1),
                        dict(submitted=1), dict(groups=1), dict(quads=19),
                        dict(planned=0, submitted=0, cold=2), dict(runs=301), dict(recorded=299),
                        dict(applied=301), dict(rendered=19), dict(draws=124, rendered=124),
                        dict(recorded=19, applied=19, runs=1), dict(first=332), dict(last=445),
                        dict(first=441), dict(first=0), dict(draws=0, rendered=0),
                        dict(draws=1, rendered=1, fallback=19), dict(unsafe=-1), dict(last='440 '),
                        dict(runs='22,'), dict(extra=1)):
            with self.subTest(changes=changes), self.assertRaises(RuntimeError):
                validate(display() + tick() + display(2, **changes))

    def test_ownership_and_present_identity(self):
        for old, new in [('present_id=12', 'present_id=11'), ('sync=123', 'sync=122'),
                         ('consumer=456', 'consumer=123'), ('mode=worker', 'mode=inline'),
                         ('errors=0', 'errors=1'), ('status=0', 'status=141953144'),
                         ('at=702', 'at=554'), ('id=12', 'id=11'), ('generation=4 baseline', 'generation=8 baseline')]:
            with self.subTest(field=old), self.assertRaises(RuntimeError):
                validate(display() + tick() + display(2).replace(old, new, 1))
        with self.assertRaises(RuntimeError):
            validate(display() + tick() + replay(2, legacy=True).replace('Fork replay', receipt(2) + 'Fork replay'))

    def test_misplaced_or_duplicate(self):
        present, frame = replay(2).splitlines(keepends=True)
        other = replay(3).split('Fork replay')[0]
        for bad in (receipt(2) + present + frame, present + frame + receipt(2), present + receipt(2),
                    present + receipt(2) * 2 + frame, other + receipt(2) + present + frame,
                    display(2) + display(2), display(2).replace('submitted=', 'invalid='), tick()):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                validate(display() + tick() + bad)

    def test_assembly_requires_combined_upload_and_packed_draw_without_fallback(self):
        for changes in (dict(groups=2, draws=2, rendered=2), dict(fallback=1), dict(cold=1, offered=3),
                        dict(capacity=1, offered=3), dict(unsafe=1, offered=3),
                        dict(draws=0, rendered=0, first=0, last=0)):
            with self.subTest(changes=changes), self.assertRaises(RuntimeError):
                validate(display(**changes) + tick())
        with self.assertRaises(RuntimeError):
            validate(display() + tick() + 'Skirmish battle ready:\n' + replay(2) + tick())

    def test_strict_last_draw_overlap(self):
        for bad in (tick(end=440), tick(end=439), tick(start=440), tick(sync=125), '', tick(end=350)):
            with self.subTest(interval=bad), self.assertRaises(RuntimeError):
                validate(display() + bad)
        # Keep the ordinary worker overlap valid while testing the HUD start boundary.
        with self.assertRaises(RuntimeError):
            validate(display(first=340, last=360) + tick())
        log = display().replace('sync=123', 'sync=4294967295') + tick(sync=0)
        self.assertEqual(validate(log)['overlapping'], 1)
