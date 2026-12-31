"""Isolated primary tick shadow receipt checks. No game files or running game."""
import unittest

from test_frame_overlap import replay
from test_phase_slots import hidden_pair
from test_shader_channels import SAMPLE, STORAGE
from test_view_snapshot import RECORD
from tick_shadow_orders import validate


FIT = ('Fork sun fit sequence=7 serial=2 sync=123 generation=4 thread=999 queued=101 started=102 '
       'classified=104 end=107 collect=103 collected=108 fits=1 checked=1\n')
LEASE = 'Fork tick lease serial=2 sequence=7 sync=123 generation=4\n'
EYE = ('Fork visibility sync=123 source=0 serial=2 tree=0 entries=6 visible=1 worker=789 '
       'start=25 end=40 checked=1 reused=1 branches=0 updated=0 moved=0 endpoint=0\n')
DISPLAY = (replay(2).rstrip() + ' quads=8 moved=0 meshes=6 other_meshes=0\n')


def order(tree):
    return (f'Fork sun order sequence=7 serial=2 tree={tree} visible={2-tree} thread=999 '
            f'bound={109+tree} checked=1 reused=1 branches=2 updated=3\n')


def fallback(reason):
    return f'Fork sun fallback serial=2 reason={reason}\n'


PAIR = order(0) + order(1)
VALID = EYE + FIT + PAIR + LEASE + DISPLAY


class TickShadowOrders(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, VALID)
                with self.assertRaises(RuntimeError):
                    validate(VALID.replace(old, new, 1))

    def test_primary_and_endpoint(self):
        result = validate(VALID)
        self.assertEqual((result['jobs'], result['pairs'], result['visible'], result['overlapping']), (1, 1, 3, 1))
        self.assertEqual((result['queue_ns'], result['work_ns'], result['fit_ns'], result['classify_ns'],
                          result['collect_ns'], result['overlap_ns']), (1, 5, 2, 3, 5, 4))
        self.assertEqual((result['reused'], result['branches'], result['updated']), (2, 4, 6))
        self.assertEqual(validate(VALID.replace(LEASE, '').replace('endpoint=0', 'endpoint=1')), result)
        self.assertEqual(validate(VALID.replace('collect=103', 'collect=101'))['overlap_ns'], 5)
        unchecked = VALID.replace(FIT, FIT.replace('checked=1', 'checked=0'))
        self.assertEqual(validate(unchecked, verify=False), result)
        for log, verify in ((unchecked, True), (VALID, False), (unchecked.replace('checked=1', 'checked=0'), False)):
            with self.assertRaises(RuntimeError):
                validate(log, verify=verify)

    def test_refit_cannot_satisfy_exact_fit(self):
        refit = VALID.replace('sun fit', 'sun refit').replace('fits=1 checked=1', 'fits=1 checked=0')
        with self.assertRaises(RuntimeError):
            validate(refit)
        totals = validate(VALID + hidden_pair(refit))
        self.assertEqual((totals['fits'], totals['pairs'], totals['refits'], totals['occluded']), (1, 1, 1, 1))
        for bad in (refit.replace('fits=1', 'fits=0'), refit.replace('fits=1 checked=0', 'fits=1 checked=1'),
                    refit.replace('reused=1 branches=2', 'reused=0 branches=0'), FIT + refit):
            with self.assertRaises(RuntimeError):
                validate(VALID + hidden_pair(bad))

    def test_fallback_and_nonfit(self):
        for reason in ('late', 'bounds', 'tick_generation', 'membership', 'dispatch'):
            token = PAIR if reason in ('membership', 'dispatch') else FIT + PAIR
            trace = hidden_pair(VALID.replace(token, fallback(reason)))
            self.assertEqual(validate(VALID + trace)['fallbacks'], {reason: 1})
            for bad in (trace + trace, trace.replace(reason, 'mismatch'), trace.replace(reason, 'bad-token')):
                with self.assertRaises(RuntimeError):
                    validate(VALID + bad)
        no_fit = FIT.replace('fits=1', 'fits=0')
        result = validate(VALID + hidden_pair(VALID.replace(FIT + PAIR, no_fit)))
        self.assertEqual((result['jobs'], result['fits'], result['orders']), (2, 1, 2))
        for bad in (FIT + fallback('late'), fallback('membership'), fallback('dispatch') + FIT,
                    no_fit + fallback('dispatch'), FIT + fallback('membership') + PAIR):
            with self.assertRaises(RuntimeError):
                validate(VALID + hidden_pair(VALID.replace(FIT + PAIR, bad)))

    def test_closed_submission(self):
        batch = 'Fork bounds closed serial=2 remaining=3 cut=89 queued=101 exact=1\n'
        eye = EYE.replace('entries=6 visible=1', 'entries=48 visible=25')
        log = VALID.replace(EYE, eye + batch)
        self.assertEqual(validate(log, require_closed=True)['closed_overlapping'], 1)
        miss = log.replace('exact=1', 'exact=0').replace(FIT + PAIR, fallback('bounds'))
        self.assertEqual(validate(VALID + hidden_pair(miss))['closed_exact'], 0)
        with self.assertRaises(RuntimeError):
            validate(log, require_prefix=True)
        for bad in (VALID, VALID + hidden_pair(log), log + batch, miss, log.replace('cut=89', 'cut=102'),
                    log.replace('cut=89', 'cut=35'), log.replace('remaining=3', 'remaining=4'),
                    log.replace('exact=1', 'exact=0'), log.replace('queued=101', 'queued=99', 1),
                    log.replace('serial=2 remaining', 'serial=3 remaining')):
            with self.assertRaises(RuntimeError):
                validate(bad, require_closed=True)

    def test_current_collection(self):
        prefix = 'Fork bounds prefix serial=2 remaining=3 exact=1\n'
        eye = EYE.replace('entries=6 visible=1', 'entries=48 visible=25')
        log = VALID.replace(EYE, eye + prefix)
        result = validate(log, require_prefix=True)
        self.assertEqual((result['prefixes'], result['prefix_exact'], result['prefix_overlapping'],
                          result['prefix_overlap_ns']), (1, 1, 1, 4))
        # An unrelated successful fit cannot certify a hidden prefix.
        for bad in (VALID, VALID + hidden_pair(log), log.replace(prefix, prefix * 2),
                    log.replace(prefix, '').replace(FIT, FIT + prefix), log.replace(eye, ''),
                    log.replace('remaining=3', 'remaining=4'), log.replace('remaining=3', 'remaining=0'),
                    log.replace('exact=1', 'exact=0'), log.replace('serial=2 remaining', 'serial=3 remaining'),
                    log.replace('end=40', 'end=102'), log.replace('exact=1', 'exact=1 unrelated=1')):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                validate(bad, require_prefix=True)
        repaired = log.replace('sun fit', 'sun refit').replace('fits=1 checked=1', 'fits=1 checked=0')
        with self.assertRaises(RuntimeError):
            validate(VALID + hidden_pair(repaired))
        proof = validate(VALID + hidden_pair(repaired.replace('exact=1', 'exact=0')))
        self.assertEqual((proof['prefixes'], proof['prefix_exact'], proof['prefix_overlapping']), (1, 0, 0))

    def test_tree_misses(self):
        for tree in (0, 1):
            miss = f'Fork sun miss serial=2 tree={tree} reason=sun_generation\n'
            changed = VALID.replace(order(tree), miss)
            with self.assertRaises(RuntimeError):
                validate(changed)
            result = validate(VALID + hidden_pair(changed))
            self.assertEqual(result['misses'], {'sun_generation': 1})
            self.assertEqual((result['orders'], result['occluded'], result['pairs']), (3, 0, 1))
            for bad in (miss * 2, miss + order(tree), miss.replace('sun_generation', 'mismatch')):
                with self.assertRaises(RuntimeError):
                    validate(VALID + hidden_pair(changed.replace(miss, bad)))

    def test_malformed_or_reordered(self):
        for row in (FIT, order(0), order(1), DISPLAY):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' extra=1\n')])
        self.reject([(PAIR, order(1) + order(0)), (FIT + PAIR, PAIR + FIT),
                     (FIT, FIT.replace('fits=1', 'fits=0')), (FIT, FIT.replace('fits=1', 'fits=2')),
                     (PAIR, PAIR.replace('tree=1', 'tree=2')), (FIT, FIT + 'Fork sun mismatch serial=2\n'),
                     (FIT, 'Fork visibility mismatch serial=2 tree=0\n' + FIT)])
        with self.assertRaises(RuntimeError):
            validate(DISPLAY + FIT + PAIR)

    def test_job_and_order_timing(self):
        for before, after in (('serial=2', 'serial=3'), ('sequence=7', 'sequence=0'), ('sync=123', 'sync=124'),
                              ('generation=4', 'generation=5'), ('queued=101', 'queued=0'),
                              ('started=102', 'started=100'), ('classified=104', 'classified=101'),
                              ('classified=104', 'classified=108'), ('end=107', 'end=109'),
                              ('collect=103', 'collect=100'), ('collected=108', 'collected=112')):
            self.reject([(FIT, FIT.replace(before, after))])
        for thread in (0, 123, 456):
            self.reject([(FIT + PAIR, (FIT + PAIR).replace('thread=999', f'thread={thread}'))])
        for before, after in (('thread=999', 'thread=888'), ('sequence=7', 'sequence=8'), ('visible=2', 'visible=7'),
                              ('checked=1', 'checked=0'), ('bound=109', 'bound=107'), ('bound=109', 'bound=111'),
                              ('reused=1', 'reused=7'), ('updated=3', 'updated=32769')):
            self.reject([(order(0), order(0).replace(before, after))])
        self.reject([('bound=110', 'bound=112'), (LEASE, LEASE.replace('sequence=7', 'sequence=5')),
                     ('source=0', 'source=1')])

    def test_only_presented_visible_overlap(self):
        hidden = hidden_pair(VALID)
        self.assertEqual(validate(VALID + hidden)['occluded'], 1)
        with self.assertRaises(RuntimeError):
            validate(hidden)
        for bad in (VALID.replace('collect=103', 'collect=107'), VALID.replace('collect=103', 'collect=108'),
                    VALID.replace('visible=1', 'visible=0').replace('visible=2', 'visible=0')):
            with self.assertRaises(RuntimeError):
                validate(bad + hidden)

    def test_no_source_pin_or_bad_present(self):
        for pin in (STORAGE, RECORD, SAMPLE.replace('serial=4', 'serial=2'),
                    'Fork borrowed geometry serial=2 source=1 uploads=1 bytes=4 unique=4 quads=0\n'):
            self.reject([(FIT, pin + FIT)])
        self.reject([('mode=worker', 'mode=inline'), ('producer=123', 'producer=456'),
                     ('errors=0', 'errors=1'), ('present id=12', 'present id=13'),
                     ('at=702', 'at=500'), ('status=0', 'status=-1'),
                     ('present id=12 sync=123', 'present id=12 sync=124')])


if __name__ == '__main__':
    unittest.main()
