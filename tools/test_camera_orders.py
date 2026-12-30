"""Camera jobs must classify the selected trees before ACT binds ordinal lists."""
import unittest

from camera_orders import validate
from test_phase_slots import hidden_pair
from test_shader_channels import STORAGE
from test_view_snapshot import RECORD, valid


def paid(i):
    return (f'Fork visibility sync=123 source=0 serial=1 tree={i} entries=6 visible={1-i} worker=789 '
            'start=3 end=7 checked=1 reused=1 branches=0 updated=0 moved=0 endpoint=0\n')


def order(i):
    return (f'Fork camera order source=1 serial=2 tree={i} visible={1-i} thread=888 '
            f'queued=101 start=102 end=105 bound={106+i} checked=1\n')


def requested(i):
    return (f'Fork requested order source=1 serial=2 tree={i} exact=0 known=1 same=1 visible={1-i} checked=1\n'
            f'Fork visibility sync=123 source=1 serial=2 tree={i} entries=6 visible={1-i} worker=456 '
            'start=35 end=39 checked=1 reused=1 branches=0 updated=1 moved=1 endpoint=0\n')


def fallback(i, reason):
    return f'Fork camera fallback source=1 serial=2 tree={i} reason={reason}\n'


BOTH = order(0) + requested(0) + order(1) + requested(1)
VALID = (valid().replace('Fork present id=11', paid(0) + paid(1) + 'Fork present id=11')
         .replace('Fork present id=12', BOTH + STORAGE + 'Fork present id=12'))


class CameraOrders(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, VALID)
                with self.assertRaises(RuntimeError):
                    validate(VALID.replace(old, new, 1))

    def test_checked_pair_and_occlusion(self):
        totals = validate(VALID + hidden_pair(VALID))
        self.assertEqual((totals['pairs'], totals['visible'], totals['occluded']), (1, 1, 1))
        self.assertEqual((totals['requested'], totals['orders']), (4, 4))
        with self.assertRaises(RuntimeError):
            validate(hidden_pair(VALID))
        with self.assertRaises(RuntimeError):
            validate(VALID.replace('visible=1', 'visible=0'))

    def test_source_order_can_change_or_be_unavailable(self):
        log = VALID.replace(paid(0), paid(0).replace('visible=1', 'visible=2')).replace('same=1', 'same=0', 1)
        self.assertEqual(validate(log)['pairs'], 1)
        log = VALID.replace(paid(1), '').replace('known=1 same=1 visible=0', 'known=0 same=0 visible=0')
        self.assertEqual(validate(log)['unknown'], 1)

    def test_per_tree_fallback_and_exact_endpoint(self):
        for reason in ('absent', 'late', 'changed'):
            one = VALID.replace(order(1), fallback(1, reason))
            with self.assertRaises(RuntimeError):
                validate(one)
            totals = validate(VALID + hidden_pair(one))
            self.assertEqual((totals['orders'], totals['pairs'], totals[reason]), (3, 1, 1))
        exact = (VALID.replace(order(1), '').replace(requested(1), requested(1).replace(
            'exact=0', 'exact=1').replace('moved=1', 'moved=0')))
        self.assertEqual(validate(VALID + hidden_pair(exact))['exact'], 1)
        self.reject([(order(1), fallback(1, 'unknown')), (order(1), fallback(1, 'late') + order(1)),
                     (order(0), fallback(0, 'late').replace('source=1', 'source=3'))])

    def test_mandatory_unique_records(self):
        for row in (paid(0), order(1), RECORD, STORAGE, *requested(0).splitlines(True)):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' more=2\n')])
        self.reject([(order(1) + requested(1), requested(1).splitlines(True)[1]),
                     (order(0), order(0).replace('tree=0', 'tree=2')),
                     (order(0), 'Fork visibility mismatch serial=2 tree=0\n' + order(0))])
        with self.assertRaises(RuntimeError):
            validate(VALID.replace(BOTH, '') + BOTH)

    def test_worker_timeline_and_native_check(self):
        for old, new in (('queued=101', 'queued=99'), ('start=102', 'start=100'), ('end=105', 'end=101'),
                         ('end=105', 'end=107'), ('bound=106', 'bound=112'), ('thread=888', 'thread=123'),
                         ('thread=888', 'thread=456'), ('thread=888', 'thread=0'), ('checked=1', 'checked=0'),
                         ('visible=1', 'visible=0'), ('source=1', 'source=3')):
            self.reject([(order(0), order(0).replace(old, new))])
        for old, new in (('known=1', 'known=0'), ('exact=0', 'exact=1'), ('checked=1', 'checked=0'),
                         ('worker=456', 'worker=123'), ('visible=1 worker=', 'visible=0 worker='),
                         ('start=35', 'start=19'), ('end=39', 'end=51'), ('start=35', 'start=36'),
                         ('moved=1', 'moved=0'), ('source=1 serial=2', 'source=2 serial=2')):
            self.reject([(requested(0), requested(0).replace(old, new, 1))])
        self.reject([('thread=888', 'thread=889'), ('bound=106', 'bound=108'),
                     ('queued=101', 'queued=100'), ('start=102', 'start=103'), ('end=105', 'end=104')])

    def test_wrong_frame_or_pinned_source(self):
        self.reject([('serial=1 mode=worker', 'serial=1 mode=inline'), ('consumer=456', 'consumer=789'),
                     ('generation=4 baseline=27', 'generation=5 baseline=27'), ('pinned=12345', 'pinned=12'),
                     ('at=100', 'at=104'), ('id=11 sync=123', 'id=11 sync=125'),
                     ('present id=12', 'present id=14'), ('source=1 serial=2 present_id=12', 'source=2 serial=2 present_id=12'),
                     ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                     ('errors=0 producer=123', 'errors=1 producer=123')])


if __name__ == '__main__':
    unittest.main()
