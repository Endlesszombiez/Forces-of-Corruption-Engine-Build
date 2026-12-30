"""Shadow orders must be bound after a matching fit and before frame publication."""
import unittest

from shadow_orders import validate
from test_camera_orders import VALID as CAMERA
from test_phase_slots import hidden_pair
from test_shader_channels import STORAGE
from test_view_snapshot import RECORD


FIT = ('Fork shadow fit source=1 serial=2 sync=123 generation=4 thread=999 queued=101 started=102 '
       'classified=104 end=107 collect=103 collected=108 fits=1 checked=1\n')


def order(tree):
    return (f'Fork shadow order source=1 serial=2 tree={tree} visible={2-tree} '
            f'thread=999 bound={109+tree} checked=1\n')


def miss(tree):
    return f'Fork shadow miss serial=2 tree={tree} reason=view_order\n'


def fallback(reason):
    return f'Fork shadow fallback serial=2 reason={reason}\n'


PAIR = order(0) + order(1)
VALID = CAMERA.replace(STORAGE, FIT + PAIR + STORAGE)


class ShadowOrders(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, VALID)
                with self.assertRaises(RuntimeError):
                    validate(VALID.replace(old, new, 1))

    def test_presented_pair_and_independent_verification(self):
        result = validate(VALID)
        self.assertEqual((result['pairs'], result['visible'], result['moving'], result['overlapping']),
                         (1, 3, 1, 1))
        self.assertEqual((result['queue_ns'], result['work_ns'], result['collect_ns'], result['overlap_ns']),
                         (1, 5, 5, 4))
        unchecked = VALID.replace(FIT, FIT.replace('checked=1', 'checked=0'))
        self.assertEqual(validate(unchecked, verify=False), result)
        for log, verify in ((unchecked, True), (VALID, False), (unchecked.replace('checked=1', 'checked=0'), False)):
            with self.assertRaises(RuntimeError):
                validate(log, verify=verify)

    def test_fallbacks_and_unfitted_camera(self):
        for reason in ('disabled', 'source', 'snapshot', 'submit', 'capacity', 'late', 'controls',
                       'camera', 'generation', 'bounds', 'lighting', 'settings', 'membership', 'dispatch'):
            before = reason not in ('membership', 'dispatch')
            changed = VALID.replace(FIT + PAIR if before else PAIR, fallback(reason))
            self.assertEqual(validate(VALID + hidden_pair(changed))['fallbacks'], {reason: 1})
            self.reject([(PAIR if before else FIT + PAIR, fallback(reason))])
        no_fit = FIT.replace('fits=1', 'fits=0')
        result = validate(VALID + hidden_pair(VALID.replace(FIT + PAIR, no_fit)))
        self.assertEqual((result['jobs'], result['fits'], result['orders']), (2, 1, 2))
        self.reject([(FIT, no_fit), (FIT, FIT.replace('fits=1', 'fits=2')),
                     (PAIR, fallback('unrecognized')), (PAIR, fallback('membership') * 2),
                     (PAIR, fallback('dispatch') + PAIR), (FIT + PAIR, fallback('membership') + FIT),
                     (FIT + PAIR, no_fit + fallback('dispatch'))])

    def test_explicit_misses_do_not_count_as_pairs(self):
        for trees in ((0,), (1,), (0, 1)):
            partial = VALID
            for tree in trees:
                partial = partial.replace(order(tree), miss(tree))
            with self.assertRaises(RuntimeError):
                validate(partial)
            result = validate(VALID + hidden_pair(partial))
            self.assertEqual(result['misses'], {'view_order': len(trees)})
            self.assertEqual((result['pairs'], result['orders'], result['occluded']), (1, 4 - len(trees), 0))
            for bad in (partial.replace('view_order', 'mismatch'), partial.replace('view_order', 'bad-token'),
                        partial.replace(miss(trees[0]), miss(trees[0]) * 2)):
                with self.assertRaises(RuntimeError):
                    validate(VALID + hidden_pair(bad))

    def test_malformed_duplicate_and_missing_outcomes(self):
        for row in (FIT, order(0), order(1), STORAGE, RECORD):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' extra=1\n')])
        self.reject([(FIT + PAIR, ''), (FIT + PAIR, PAIR + FIT), (PAIR, order(1) + order(0)),
                     (order(0), order(0) + miss(0)), (order(0), order(0).replace('tree=0', 'tree=2')),
                     (order(0), 'Fork shadow mismatch serial=2 tree=0\n' + order(0)),
                     (order(0), 'Fork visibility mismatch serial=2 tree=0\n' + order(0))])
        for extra in (CAMERA, VALID.replace(order(1), '')):
            with self.assertRaises(RuntimeError):
                validate(VALID + hidden_pair(extra))
        with self.assertRaises(RuntimeError):
            validate(CAMERA + FIT + PAIR)

    def test_job_identity_and_binding_timestamps(self):
        for old, new in (('serial=2', 'serial=3'), ('source=1', 'source=2'), ('sync=123', 'sync=124'),
                         ('generation=4', 'generation=5'), ('queued=101', 'queued=99'), ('started=102', 'started=100'),
                         ('classified=104', 'classified=101'), ('classified=104', 'classified=108'),
                         ('end=107', 'end=109'), ('collect=103', 'collect=100'), ('collected=108', 'collected=112')):
            self.reject([(FIT, FIT.replace(old, new))])
        for thread in (0, 123, 456):
            self.reject([(FIT + PAIR, (FIT + PAIR).replace('thread=999', f'thread={thread}'))])
        for old, new in (('thread=999', 'thread=888'), ('source=1', 'source=2'), ('visible=2', 'visible=7'),
                         ('checked=1', 'checked=0'), ('bound=109', 'bound=107'), ('bound=109', 'bound=111')):
            self.reject([(order(0), order(0).replace(old, new))])
        self.reject([('bound=110', 'bound=112')])

    def test_overlap_must_belong_to_a_presented_moving_view(self):
        hidden = hidden_pair(VALID)
        self.assertEqual(validate(VALID + hidden)['occluded'], 1)
        with self.assertRaises(RuntimeError):
            validate(hidden)
        for old, new in (('collect=103', 'collect=107'), ('collect=103', 'collect=108'),
                         ('eye=4', 'eye=3'), ('translated=1', 'translated=0'), ('cut=0', 'cut=1'),
                         ('eye=4', 'eye=nan')):
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                validate(VALID.replace(old, new) + hidden)
        earlier = VALID.replace('collect=103', 'collect=101')
        self.assertEqual(validate(earlier)['overlap_ns'], 5)
        self.reject([(PAIR, PAIR.replace('visible=1', 'visible=0').replace('visible=2', 'visible=0'))])

    def test_pin_and_presentation_integrity(self):
        self.reject([('serial=1 mode=worker', 'serial=1 mode=inline'), ('consumer=456', 'consumer=789'),
                     ('generation=4 baseline=27', 'generation=5 baseline=27'), ('pinned=12345', 'pinned=12'),
                     ('at=100', 'at=104'), ('id=11 sync=123', 'id=11 sync=125'), ('present id=12', 'present id=14'),
                     ('source=1 serial=2 present_id=12', 'source=2 serial=2 present_id=12'),
                     ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                     ('errors=0 producer=123', 'errors=1 producer=123')])


if __name__ == '__main__':
    unittest.main()
