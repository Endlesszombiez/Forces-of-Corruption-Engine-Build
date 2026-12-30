"""Synthetic paid asset ownership and worker submission traces."""
import unittest

from test_frame_overlap import tick
from test_view_snapshot import valid
from tick_assets import coverage


PAID = tick(1, 6, 123)
PAGE = ('Fork tick assets sequence=7 sync=123 generation=4 geometry=3 lists=4 values=16 '
        'parts=12 skipped=1 ns=20000\n')


def evidence(serial):
    return (f'Fork tick lease serial={serial} sequence=7 sync=123 generation=4\n'
            f'Fork tick geometry serial={serial} hits=5 distinct=3 misses=1\n'
            f'Fork material inputs serial={serial} bound=6 unique=4 shared=2 values=16 applied=5 refreshed=0 '
            'unsupported=0 stale=0 capacity=0 unknown=0 textures=0\n'
            f'Fork tick material serial={serial} hits=3 values=10 misses=1\n'
            f'Fork geometry bindings serial={serial} shared=5 submitted=5 meshes=6 errors=0\n'
            f'Fork tick bindings serial={serial} shared=4 submitted=4\n')


def pair():
    return (valid().replace('Fork present id=11', evidence(1) + 'Fork present id=11')
            .replace('Fork present id=12', evidence(2) + 'Fork present id=12'))


def trace():
    return PAID + PAGE + pair()


class TickAssets(unittest.TestCase):
    def test_one_publication_two_views(self):
        expected = dict(publications=1, continued=0, leases=2, pairs=1, source_draws=4, translated_draws=4,
                        material_lists=6, material_values=20, binding_differences=0, skipped=1,
                        geometry_misses=2, material_misses=2, publication_ns=20000)
        self.assertEqual(coverage(trace()), expected)
        self.assertEqual(coverage('Fork tick assets bad\nSkirmish battle ready:\n' +
                                  trace().replace('status=0', 'status=141953144')), expected)

    def test_unleased_publication_and_partial_material_application(self):
        unused = PAGE.replace('sequence=7 sync=123', 'sequence=8 sync=125')
        stats = coverage(trace().replace('applied=5', 'applied=2') + unused)
        self.assertEqual((stats['publications'], stats['pairs'], stats['publication_ns']), (2, 1, 40000))

    def test_ready_between_displays(self):
        from tick_assets import gameplay_assets
        ready = 'Skirmish battle ready: test\n'
        before = PAID + PAGE + 'Fork replay sync=123 serial=0\n'
        self.assertEqual(coverage(before + ready + pair()), coverage(trace()))
        self.assertNotIn('serial=0', gameplay_assets(before + ready + pair()))
        for stale in ('', PAGE, PAID, PAID + PAGE * 2, PAID + PAGE + tick(10, 11, 124),
                      before.replace('generation=4', 'generation=5'), before.replace('sequence=7', 'sequence=8')):
            with self.assertRaises(RuntimeError):
                coverage(stale + ready + pair())

    def test_indexed_arenas(self):
        from tick_assets import batches
        report = trace()
        for serial in (1, 2):
            report += (f'Fork mesh arena serial={serial} issued=5 retired=5 unmatched=1 overflow=0\n'
                       f'Fork mesh routes serial={serial} accepted=2 tasks=4 dirty=1 missing=0 changed=0\n'
                       f'Fork indexed geometry serial={serial} direct=5\n'
                       f'Fork indexed material serial={serial} direct=3\n')
        self.assertEqual(batches(report), dict(pairs=1, tasks=10, overflow=0, unmatched=2, geometry=10, material=6,
                                               routes=dict(accepted=4, tasks=8, dirty=2, missing=0, changed=0)))
        route = next(l for l in report.splitlines(keepends=True) if l.startswith('Fork mesh routes '))
        for change in ('', route*2, route.replace('tasks=4', 'tasks=6'), route.replace('tasks=4', 'tasks=0'),
                       route.replace('accepted=2', 'accepted=0'), route.replace('serial=1', 'serial=3')):
            with self.assertRaises(RuntimeError):
                batches(report.replace(route, change))
        for before, after in [('retired=5', 'retired=4'), ('direct=3', 'direct=4'), ('direct=5', 'direct=6'),
                              ('overflow=0', 'overflow=1'), ('direct=5', 'direct=0'), ('direct=3', 'direct=0'),
                              ('serial=2 sequence=7', 'serial=2 sequence=8'), ('submitted=4', 'submitted=3')]:
            with self.assertRaises(RuntimeError):
                batches(report.replace(before, after, 1))
        with self.assertRaises(RuntimeError):
            batches(report + 'Fork indexed material serial=1 direct=3\n')

    def test_resource_continuity(self):
        newer = PAGE.replace('sequence=7 sync=123', 'sequence=9 sync=124')
        carry = 'Fork asset continuation sequence=9 sync=124 age=1\n'
        self.assertEqual(coverage(trace() + newer + carry)['continued'], 1)
        for suffix in (carry, newer + carry * 2, newer + carry.replace('age=1', 'age=30'),
                       newer + carry.replace('age=1', 'age=2'), newer + carry.replace('sync=124', 'sync=123'),
                       newer.replace('values=16', 'values=17') + carry, newer.replace('generation=4', 'generation=5') + carry):
            with self.assertRaises(RuntimeError):
                coverage(trace() + suffix)

    def test_missing_duplicate_malformed(self):
        for line in (PAID + PAGE + evidence(1) + evidence(2)).splitlines(keepends=True):
            for replacement in ('', line * 2, line.rstrip() + ' extra=1\n'):
                with self.subTest(line=line, replacement=replacement), self.assertRaises(RuntimeError):
                    coverage(trace().replace(line, replacement))

    def test_lease_identity_and_paid_timing(self):
        for old, new in [('sequence=7', 'sequence=0'), ('sequence=7', 'sequence=6'),
                         ('serial=2 sequence=7', 'serial=2 sequence=6'),
                         ('generation=4', 'generation=5'), ('sync=123 generation=4', 'sync=122 generation=4'),
                         ('end=6\n', 'end=11\n'), ('start=1 end=6', 'start=7 end=6'),
                         ('generation=4 baseline', 'generation=5 baseline'), ('source=1', 'source=2'),
                         ('serial=2 present_id=12', 'serial=2 present_id=13'),
                         ('snapshot sync=123', 'snapshot sync=125')]:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                coverage(trace().replace(old, new, 1))
        stale = PAGE.replace('sequence=7', 'sequence=8')
        for log in (PAID + pair() + PAGE, PAID + PAGE + stale + pair(),
                    trace().replace(evidence(2), stale + evidence(2).replace('sequence=7', 'sequence=8'))):
            with self.assertRaises(RuntimeError):
                coverage(log)

    def test_unverified_worker_or_bad_counts(self):
        for old, new in [('mode=worker', 'mode=inline'), ('consumer=456', 'consumer=123'),
                         ('producer=123', 'producer=124'), ('errors=0 producer', 'errors=1 producer'),
                         ('geometry=3', 'geometry=2'), ('distinct=3', 'distinct=6'),
                         ('hits=5', 'hits=-1'), ('lists=4', 'lists=2'), ('parts=12', 'parts=3'),
                         ('values=10', 'values=17'), ('values=10', 'values=2'),
                         ('values=16 applied=5', 'values=9 applied=5'), ('applied=5', 'applied=0'),
                         ('hits=3 values=10', 'hits=0 values=0'), ('shared=4 submitted=4', 'shared=4 submitted=3'),
                         ('shared=4 submitted=4', 'shared=6 submitted=6'),
                         ('submitted=5 meshes=6', 'submitted=3 meshes=6'),
                         ('meshes=6 errors=0', 'meshes=6 errors=1'), ('meshes=6 errors=0', 'meshes=5 errors=0')]:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                coverage(trace().replace(old, new, 1))

    def test_register_substitution_differences_are_not_credited(self):
        other = (pair().replace(tick(), '').replace('serial=1', 'serial=3').replace('serial=2', 'serial=4')
                 .replace('source=1', 'source=3').replace('id=11', 'id=13').replace('id=12', 'id=14'))
        for submitted in (3, 5):
            changed = other.replace('tick bindings serial=4 shared=4 submitted=4',
                                    f'tick bindings serial=4 shared=4 submitted={submitted}')
            stats = coverage(trace() + changed)
            self.assertEqual((stats['leases'], stats['pairs'], stats['binding_differences']), (4, 1, 1))
            with self.assertRaises(RuntimeError):
                coverage(PAID + PAGE + changed)


if __name__ == '__main__':
    unittest.main()
