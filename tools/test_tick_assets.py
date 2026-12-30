"""Synthetic paid asset ownership and worker submission traces."""
import unittest

from test_frame_overlap import tick
from test_view_snapshot import valid
from tick_assets import coverage


SINGLE = 'Fork rigid single serial=1 tasks=3 recorded=2 cut=1\n'
PROJECTED = ('Fork projected view sync=123 source=1 serial=2 planned=4 submitted=4 exact=3 '
             'moved=2 fallback=1 first=391\n')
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
    def test_opaque_groups(self):
        from tick_assets import opaque_coverage
        source = ('Fork sorted state sync=123 serial=1 source=0 sample=0 saved=1 reused=0 permuted=0 missed=0 '
                  'planned=6 applied=6 borrowed=0 bytes=0 pins=0 fallback=0\n')
        view = ('Fork sorted state sync=123 serial=2 source=1 sample=0 saved=0 reused=1 permuted=1 missed=1 '
                'planned=7 applied=7 borrowed=4 bytes=32 pins=2 fallback=0\n')
        def groups(n):
            return (f'Fork opaque groups serial={n} thread=888 sealed=7 offered=2 attempts=2 accepted=1 groups=2 tasks=5 '
                    f'sorted={2-n} busy=0 unsupported=1 late=1 invalid=0 changed=0 capacity=0 local=4 closed=4 '
                    'phase=0 skin=1 material=0 technique=0 registry=0\n'
                    f'Fork dense buckets serial={n} tracked=7 recycled=7 sealed=7 geometry=7 effects=5 cleanup=7 '
                    'misses=0\n')
        report = trace() + source + view + groups(1) + groups(2)
        stats = opaque_coverage(report)
        self.assertEqual((stats['pairs'], stats['tasks'], stats['sorted'], stats['late']), (1, 10, 1, 2))
        for old, new in [(groups(1), ''), (groups(2), ''), (groups(1), groups(1)*2),
                         ('skin=1', 'skin=0'), ('registry=0', 'registry=1'),
                         ('closed=4', 'closed=5'), ('closed=4', 'closed=0'), ('local=4', 'local=6'),
                         ('thread=888', 'thread=123'), ('thread=888', 'thread=456'),
                         ('thread=888 sealed=7', 'thread=888 sealed=6'), ('sealed=7 geometry', 'sealed=6 geometry'),
                         ('accepted=1', 'accepted=2'), ('late=1', 'late=2'), ('tasks=5', 'tasks=6'),
                         ('saved=1', 'saved=0'), ('reused=1', 'reused=0'), ('sorted=1', 'sorted=0'),
                         ('cleanup=7', 'cleanup=4'), ('lease serial=2 sequence=7', 'lease serial=2 sequence=8')]:
            self.assertIn(old, report)
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                opaque_coverage(report.replace(old, new, 1))

    def test_register_ownership(self):
        from tick_assets import register_coverage

        def shader(n):
            return (f'Fork vertex file serial={n} requested=9 submitted=6 skipped=3 trimmed=2 '
                    'registers=30 written=12 errors=0\n'
                    f'Fork rigid setters serial={n} draws=3 original=1 issued=7 retained=4 unchanged=1 '
                    'failed=0 material=1 layout=0 external=0 stale=0\n')

        log = trace() + shader(1) + shader(2)
        stats = register_coverage(log)
        self.assertEqual((stats['pairs'], stats['written'], stats['retained']), (1, 24, 8))
        for change in ('skipped=4', 'submitted=2', 'trimmed=7', 'written=29', 'requested=30',
                       'unchanged=4', 'failed=1', 'material=2', 'external=1', 'retained=0'):
            key = change.partition('=')[0]
            with self.subTest(change=change), self.assertRaises(RuntimeError):
                import re
                register_coverage(re.sub(r'\b' + key + r'=\d+', change, log))
        for bad in (log + shader(2), trace() + shader(1), log.replace('sequence=7 sync=123 generation=4\n',
                                                                    'sequence=6 sync=123 generation=4\n', 1)):
            with self.assertRaises(RuntimeError):
                register_coverage(bad)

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

    def test_projected_motion(self):
        from test_combat import projected_coverage
        report = trace() + SINGLE + PROJECTED
        expected = dict(views=1, submitted=4, exact=3, fallback=1, moved=2, first_inside=1,
                        single_tasks=3, single_recorded=2, single_cut=1)
        self.assertEqual(projected_coverage(report), expected)
        self.assertEqual(projected_coverage(report.replace('status=0', 'status=141953144')), expected)
        for stamp in (0, 333, 360):
            self.assertEqual(projected_coverage(report.replace('first=391', f'first={stamp}'))['first_inside'], 0)
        self.assertEqual(projected_coverage(report.replace(tick(), tick(sync=125)))['first_inside'], 0)

    def test_shared_sorted_states(self):
        from test_combat import projected_coverage
        source = ('Fork sorted state sync=123 serial=1 source=0 sample=0 saved=1 reused=0 permuted=0 missed=0 '
                  'planned=6 applied=6 borrowed=0 bytes=0 pins=0 fallback=0\n')
        other = ('Fork sorted state sync=123 serial=2 source=1 sample=0 saved=0 reused=1 permuted=1 missed=1 '
                 'planned=7 applied=7 borrowed=4 bytes=32 pins=2 fallback=0\n')
        report = trace() + SINGLE + PROJECTED + source + other
        self.assertEqual(projected_coverage(report, check_states=True)['sorted'],
                         dict(applied=13, translated=7, borrowed=4, bytes=32, pins=2, fallback=0,
                              reused=1, permuted=1, missed=1))
        for old, new in [(source, ''), (other, ''), (source, source * 2), ('applied=7', 'applied=6'),
                         ('borrowed=4', 'borrowed=8'), ('pins=2', 'pins=5'), ('bytes=32', 'bytes=31'),
                         ('permuted=1', 'permuted=2'), ('saved=1', 'saved=0'), ('source=1 sample=0', 'source=0 sample=1'),
                         ('serial=2 source=1', 'serial=2 source=2'), ('source=1 sample=0', 'source=1 sample=1')]:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                projected_coverage(report.replace(old, new, 1), check_states=True)

    def test_projected_receipts(self):
        from test_combat import projected_coverage
        report = trace() + SINGLE + PROJECTED
        for line in (SINGLE, PROJECTED):
            for replacement in ('', line * 2, line.rstrip() + ' extra=1\n'):
                with self.subTest(line=line, replacement=replacement), self.assertRaises(RuntimeError):
                    projected_coverage(report.replace(line, replacement))
        for old, new in [('single serial=1', 'single serial=3'), ('tasks=3', 'tasks=2'), ('cut=1', 'cut=-1'),
                         ('recorded=2', 'recorded=1'), ('projected view sync=123', 'projected view sync=124'),
                         ('source=1 serial=2 planned', 'source=2 serial=2 planned'),
                         ('serial=2 planned', 'serial=3 planned'), ('planned=4', 'planned=3'),
                         ('submitted=4 exact=3', 'submitted=3 exact=3'), ('fallback=1', 'fallback=0'),
                         ('exact=3 moved=2 fallback=1', 'exact=4 moved=2 fallback=0'),
                         ('exact=3 moved=2 fallback=1', 'exact=1 moved=2 fallback=3'),
                         ('exact=3 moved=2', 'exact=3 moved=3'), ('first=391', 'first=332'), ('first=391', 'first=445'),
                         ('moved=2 fallback=1 first=391', 'moved=0 fallback=1 first=0'),
                         ('planned=4 submitted=4 exact=3 moved=2 fallback=1',
                          'planned=6 submitted=6 exact=3 moved=2 fallback=3')]:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                projected_coverage(report.replace(old, new, 1))

    def test_projected_worker_identity(self):
        from test_combat import projected_coverage
        report = trace() + SINGLE + PROJECTED
        for old, new in [('mode=worker', 'mode=inline'), ('consumer=456', 'consumer=123'),
                         ('consumer=456', 'consumer=457'), ('producer=123', 'producer=124'),
                         ('generation=4 baseline', 'generation=5 baseline'), ('errors=0 producer', 'errors=1 producer'),
                         ('snapshot sync=123', 'snapshot sync=124'), ('source=1 serial=2', 'source=0 serial=2'),
                         ('present_id=12', 'present_id=13'), ('present id=12', 'present id=13'),
                         ('first=390 status=0 errors=0', 'first=390 status=0 errors=1'),
                         ('first=390 status=0', 'first=390 status=141953144'), ('at=100', 'at=112'),
                         ('queued=111', 'queued=223'), ('first_draw=333', 'first_draw=445')]:
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                projected_coverage(report.replace(old, new, 1))
        with self.assertRaises(RuntimeError):
            projected_coverage(report.replace('status=0', 'status=-1'))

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
        page = 'Fork task pages serial=1 blocks=3 limit=8192\n'
        large = report.replace('issued=5 retired=5', 'issued=4437 retired=4437', 1)
        self.assertEqual(batches(large + page)['tasks'], 4442)
        for bad in ('', page * 2, page.replace('blocks=3', 'blocks=2'), page.replace('serial=1', 'serial=9'),
                    page.replace('8192', '4096'), page.replace('8192', '16384')):
            with self.assertRaises(RuntimeError):
                batches(large + bad)
        dense = ('Fork dense buckets serial=1 tracked=5 recycled=3 sealed=4 geometry=3 effects=3 cleanup=3 misses=1\n')
        combined = report + dense + dense.replace('serial=1', 'serial=2')
        self.assertEqual(batches(combined, check_dense=True)['dense'],
                         dict(pairs=1, tracked=10, recycled=6, sealed=8, geometry=6, effects=6, cleanup=6, misses=2))
        for change in ('', dense * 2, dense.replace('effects=3', 'effects=0'), dense.replace('tracked=5', 'tracked=6'),
                       dense.replace('serial=1', 'serial=7'), dense.replace('sealed=4', 'sealed=6')):
            with self.assertRaises(RuntimeError):
                batches(combined.replace(dense, change), check_dense=True)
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
