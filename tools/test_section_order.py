"""Typed section orders can be used before translated phase closure."""
import unittest

from phase_blocks import validate_order
from test_phase_programs import PAIR, PROGRAM, SECOND
from test_phase_slots import hidden_pair
from test_shader_channels import STORAGE
from test_view_snapshot import RECORD


PUBLISH = ('Fork section order serial=1 source=0 published=1 reused=0 changed=0 missing=0 tasks=0 '
           'direct=0 permuted=0 stale=0\n')
REUSE = ('Fork section order serial=2 source=1 published=0 reused=1 changed=0 missing=1 tasks=4 '
         'direct=2 permuted=1 stale=0\n')
SAVED = ('Fork sorted state sync=123 serial=1 source=0 sample=0 saved=2 reused=0 permuted=0 missed=0 '
         'planned=6 applied=6 borrowed=0 bytes=0 pins=0 fallback=0\n')
APPLIED = ('Fork sorted state sync=123 serial=2 source=1 sample=0 saved=0 reused=2 permuted=1 missed=1 '
           'planned=7 applied=7 borrowed=4 bytes=32 pins=2 fallback=0\n')
# The published phase has two nonsingleton groups. A second, unrelated
# phase accounts for two tasks and is not eligible for reuse.
BASE = (PAIR.replace(SECOND + PROGRAM, SECOND.replace('sorted=2', 'sorted=0'))
        .replace('groups=2 tasks=5', 'groups=3 tasks=6').replace('skin=1 material=', 'skin=2 material='))
VALID = BASE + SAVED + APPLIED + PUBLISH + REUSE
DEST = next(line for line in BASE.splitlines(True) if line.startswith('Fork opaque groups serial=2 '))
PARTIAL = VALID.replace(BASE[BASE.index(DEST) + len(DEST):], '')


class SectionOrder(unittest.TestCase):
    def reject(self, changes, log=VALID):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, log)
                with self.assertRaises(RuntimeError):
                    validate_order(log.replace(old, new, 1))

    def test_direct_and_unclosed_destination(self):
        expected = dict(sources=1, views=1, presented=2, occluded=0, published=1, reused=1,
                        changed=0, missing=1, tasks=4, direct=2, permuted=1, stale=0)
        self.assertEqual(validate_order(VALID), expected)
        self.assertNotIn('Fork owned phase serial=2', PARTIAL)
        self.assertEqual(validate_order(PARTIAL), expected)
        fallback = PARTIAL.replace('direct=2 permuted=1 stale=0', 'direct=1 permuted=1 stale=1')
        self.assertEqual(validate_order(fallback), dict(expected, direct=1, presented=1, stale=1))

    def test_only_presented_direct_applications_prove_reuse(self):
        hidden = hidden_pair(VALID)
        totals = validate_order(VALID + hidden)
        self.assertEqual((totals['presented'], totals['occluded']), (2, 2))
        singleton = VALID.replace(APPLIED, '').replace('direct=2 permuted=1', 'direct=0 permuted=0')
        with self.assertRaises(RuntimeError):
            validate_order(singleton + hidden)
        self.assertEqual(validate_order(VALID + hidden_pair(singleton))['reused'], 2)

    def test_no_published_order_can_miss_but_cannot_supply_reuse(self):
        miss = REUSE.replace('reused=1 changed=0 missing=1 tasks=4 direct=2 permuted=1',
                             'reused=0 changed=0 missing=2 tasks=0 direct=0 permuted=0')
        report = VALID + hidden_pair(VALID.replace(PUBLISH, '').replace(REUSE, miss))
        self.assertEqual(validate_order(report)['missing'], 3)
        self.reject([('changed=0 missing=2', 'changed=1 missing=1'),
                     ('tasks=0 direct=0 permuted=0 stale=0', 'tasks=0 direct=0 permuted=0 stale=1')],
                    hidden_pair(VALID.replace(PUBLISH, '').replace(REUSE, miss)) + VALID)
        changed = miss.replace('changed=0 missing=2', 'changed=1 missing=1')
        self.assertEqual(validate_order(VALID + hidden_pair(VALID.replace(REUSE, changed)))['changed'], 1)

    def test_strict_receipts(self):
        for row in (PUBLISH, REUSE, SAVED, APPLIED, DEST, STORAGE, RECORD):
            self.reject([(row, ''), (row, row * 2), (row, row.rstrip() + ' unknown=0\n')])
        self.reject([(PUBLISH, PUBLISH + PUBLISH.replace('serial=1', 'serial=4')),
                     ('serial=1 source=0 published=1', 'serial=1 source=1 published=1'),
                     ('serial=2 source=1 published=0', 'serial=2 source=2 published=0'),
                     ('published=1', 'published=2'), ('published=1', 'published=0'),
                     ('published=0', 'published=1'), ('published=1 reused=0', 'published=1 reused=1'),
                     ('compiled=1 capacity=0', 'compiled=1 capacity=1'),
                     ('began=1', 'began=0'), ('conflicts=0', 'conflicts=1')])

    def test_unpaid_or_wrong_frame(self):
        self.reject([('lease serial=1 sequence=7', 'lease serial=1 sequence=0'),
                     ('lease serial=2 sequence=7', 'lease serial=2 sequence=8'),
                     ('Fork tick lease serial=2 sequence=7 sync=123 generation=4\n', ''),
                     ('generation=4 baseline=27 present_id=12', 'generation=8 baseline=27 present_id=12'),
                     ('present id=12', 'present id=13'), ('at=100', 'at=115'), ('pinned=12345', 'pinned=33'),
                     ('serial=2 mode=worker', 'serial=2 mode=inline'), ('thread=789', 'thread=456'),
                     ('consumer=456', 'consumer=457'), ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                     ('status=0 errors=0 producer', 'status=0 errors=1 producer')])
        self.reject([(DEST, DEST.replace('thread=789', 'thread=123')), (DEST, DEST.replace('sorted=0', 'sorted=1')),
                     (DEST, DEST.replace('accepted=2', 'accepted=1')), (DEST, DEST.replace('local=4', 'local=5'))],
                    PARTIAL)

    def test_section_and_sort_counts(self):
        for old, new in (('reused=1', 'reused=2'), ('changed=0', 'changed=1'), ('missing=1', 'missing=0'),
                         ('tasks=4', 'tasks=0'), ('tasks=4', 'tasks=6'), ('direct=2', 'direct=3'),
                         ('permuted=1', 'permuted=2'), ('permuted=1', 'permuted=0'), ('stale=0', 'stale=2'),
                         ('reused=1 changed=0 missing=1', 'reused=0 changed=1 missing=1')):
            self.reject([(REUSE, REUSE.replace(old, new))])
        for old, new in (('source=1', 'source=0'), ('sync=123', 'sync=125'), ('sample=0', 'sample=1'),
                         ('saved=0', 'saved=1'), ('applied=7', 'applied=6'), ('reused=2', 'reused=1'),
                         ('permuted=1', 'permuted=0'), ('pins=2', 'pins=6')):
            self.reject([(APPLIED, APPLIED.replace(old, new))])
        self.reject([(SAVED, SAVED.replace('saved=2', 'saved=1')),
                     (SAVED, SAVED.replace('reused=0', 'reused=1'))])


if __name__ == '__main__':
    unittest.main()
