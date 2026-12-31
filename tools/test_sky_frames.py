"""Cross-check generation, receipt order, timing and separate fallback accounting."""
import unittest

from sky_frames import validate
from test_frame_overlap import replay, tick


def display(serial=1):
    frame = replay(serial).rstrip() + (' quads=0 moved=0 meshes=8 other_meshes=0 adopted=0 billboards=0'
                                       ' worlds=6 rejected_worlds=0 tick_worlds=4 optional=0 derived_worlds=2\n')
    return (f'Fork sky inputs serial={serial} frozen=6 lights=6 reads=6 skipped=0 pinned=0 shared=6 uses=6 '
            'bypass=0 invalid=0 disabled=0\n' +
            frame.replace('Fork replay', f'Fork sky geometry sync=123 serial={serial} generation=4 bound=6 '
                          'submitted=6 first=340 last=380\n'
                          f'Fork sky draws sync=123 serial={serial} generation=4 count=2\nFork replay'))


CATALOGUE = 'Fork sky page sync=123 entries=4 parts=6 skipped=0 age=0\n'


class SkyFrames(unittest.TestCase):
    def test_two_displays_and_boundary(self):
        first = display()
        second = 'Fork sky lease serial=2 reason=movie\n' + display(2)
        totals = validate(CATALOGUE + first + tick() + second)
        self.assertEqual([totals[k] for k in ('movie', 'frames', 'submitted', 'poses', 'inside')], [1, 2, 12, 4, 2])
        boundary = validate(CATALOGUE + first + 'Skirmish battle ready:\n' + second + tick() + replay(3))
        self.assertEqual(boundary['submitted'], 6)
        self.assertEqual(boundary['missing_inputs'], 1)

    def test_disjoint_and_partial(self):
        log = CATALOGUE + display().replace('last=380', 'last=350') + tick() + display(2).replace(
            'pinned=0 shared=6', 'pinned=2 shared=4').replace('bound=6 submitted=6', 'bound=4 submitted=4')
        totals = validate(log)
        self.assertEqual((totals['inside'], totals['pinned'], totals['submitted']), (1, 2, 10))

    def test_facing_draws(self):
        line = 'Fork sky facing sync=123 serial=1 generation=4 projected=1 relative=1 fallback=0\n'
        log = CATALOGUE + display().replace('count=2', 'count=4').replace('Fork replay', line + 'Fork replay') + tick()
        totals = validate(log)
        self.assertEqual((totals['projected'], totals['relative'], totals['covered']), (1, 1, 1))
        partial = validate(log.replace('relative=1 fallback=0', 'relative=0 fallback=1'))
        self.assertEqual(partial['fallback'], 1)
        self.assertNotIn('covered', partial)
        for bad in [line + line, line.replace('serial=1', 'serial=2'), line.replace('sync=123', 'sync=124'),
                    line.replace('generation=4', 'generation=5'), line.replace('relative=1', 'relative=2'),
                    line.replace('projected=1 relative=1', 'projected=0 relative=0')]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(line, bad))
        for bad in [log.replace('derived_worlds=2', 'derived_worlds=1'),
                    log.replace('bound=6 submitted=6', 'bound=5 submitted=5')]:
            with self.assertRaises(RuntimeError):
                validate(bad)

    def test_owned_sky_materials(self):
        extra = ('Fork sky materials serial=1 bound=5 unique=4 shared=1 values=20 direct=3 misses=1 applied=7 '
                 'clean=5 refreshed=1 unsupported=0 stale=0 capacity=0 unknown=0 textures=0\n'
                 'Fork sky routes serial=1 issued=6 retired=6 accepted=2 tasks=6 dirty=0 missing=0 changed=0 '
                 'unmatched=0 overflow=0\n')
        log = CATALOGUE + display().replace('disabled=0\n', 'disabled=0\n' + extra) + tick()
        totals = validate(log)
        self.assertEqual((totals['material_clean'], totals['material_misses'], totals['retired']), (5, 1, 6))
        for bad in [extra + extra, extra.replace('clean=5', 'clean=7'), extra.replace('retired=6', 'retired=5'),
                    extra.replace('misses=1', 'misses=0'), extra.replace('direct=3', 'direct=5'),
                    extra.replace('serial=1', 'serial=2'), extra.replace('tasks=6', 'tasks=7'),
                    'Fork sky lease serial=1 reason=movie\n' + extra]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(extra, bad))

    def test_movie_material_proof(self):
        write = 'Fork scene miss sync=123 serial=1 reason=resource_write\n'
        lease = 'Fork sky lease serial=2 reason=disjoint\n'
        values = ('Fork sky materials serial=2 bound=6 unique=3 shared=3 values=15 direct=3 misses=0 applied=6 '
                  'clean=6 refreshed=0 unsupported=0 stale=0 capacity=0 unknown=0 textures=0\n')
        log = (CATALOGUE + display().replace('Fork sky geometry', write + 'Fork sky geometry') + tick()
               + lease + display(2).replace('disabled=0\n', 'disabled=0\n' + values))
        self.assertEqual(validate(log)['material_clean'], 6)
        for bad in [log.replace(write, ''), log.replace('reason=disjoint', 'reason=movie'),
                    log.replace(write, write.replace('serial=1', 'serial=2')),
                    log.replace('serial=2', 'serial=3')]:
            with self.assertRaises(RuntimeError):
                validate(bad)

    def test_sorted_program(self):
        line = ('Fork sky program sync=123 serial=1 generation=4 planned=6 compiled=6 status=2 '
                'begin=270 finish=310 streams=1\n')
        row = ('Fork sky sorted sync=123 serial=1 generation=4 runs=3 ops=20 draws=2 issued=3 submitted=2 '
               'first=345 last=349\n')
        log = CATALOGUE + display().replace('count=2', 'count=6').replace('derived_worlds=2', 'derived_worlds=0').replace(
            'tick_worlds=4', 'tick_worlds=6').replace(
            'Fork replay', line + row + 'Fork replay') + tick()
        self.assertEqual(validate(log)['stream_draws'], 2)
        self.assertNotIn('fetch_frames', validate(log))
        record = ('Fork sky fetch sync=123 serial=1 generation=4 uploads=2 completed=2 dynamic=2 '
                  'screen=0 quads=1 indexed=1 error=0\n')
        current = log.replace('streams=1', 'streams=2').replace(row, record + row)
        packet = 'Fork sky packet sync=123 serial=1 generation=4 steps=11 executed=11 transforms=0\n'
        closed = current.replace('streams=2', 'streams=3').replace(row, packet + row)
        self.assertEqual(validate(closed)['packet_steps'], 11)
        for bad in ['', packet * 2, packet.replace('executed=11', 'executed=10'),
                    packet.replace('generation=4', 'generation=5'), packet.replace('transforms=0', 'transforms=1'),
                    packet.replace('serial=1', 'serial=2'), packet.replace('sync=123', 'sync=0')]:
            with self.assertRaises(RuntimeError):
                validate(closed.replace(packet, bad))
        with self.assertRaises(RuntimeError):
            validate(closed.replace('streams=3', 'streams=2'))
        totals = validate(current)
        self.assertEqual([totals['fetch_' + k] for k in ('frames', 'completed', 'dynamic', 'indexed')], [1, 2, 2, 1])
        for bad in ['', record * 2, record.replace('sync=123', 'sync=124'), record.replace('generation=4', 'generation=5'),
                    record.replace('serial=1', 'serial=0'), record.replace('completed=2', 'completed=1'),
                    record.replace('uploads=2 completed=2', 'uploads=1 completed=1'),
                    record.replace('uploads=2 completed=2', 'uploads=33 completed=33'),
                    record.replace('screen=0', 'screen=1'), record.replace('error=0', 'error=1'),
                    record.replace('indexed=1', 'indexed=2')]:
            with self.assertRaises(RuntimeError):
                validate(current.replace(record, bad))
        with self.assertRaises(RuntimeError):
            validate(current.replace('streams=2', 'streams=1'))
        for bad in ['', row + row, row.replace('issued=3', 'issued=2'), row.replace('generation=4', 'generation=5'),
                    row.replace('first=345', 'first=309'), row.replace('submitted=2', 'submitted=1'),
                    row.replace('ops=20', 'ops=2049'), row.replace('sync=123', 'sync=124')]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(row, bad))
        for bad in [log.replace(' streams=1', ''), log.replace('bypass=0', 'bypass=1'),
                    log.replace('skipped=0 pinned', 'skipped=1 pinned'), log.replace('uses=6', 'uses=7')]:
            with self.assertRaises(RuntimeError):
                validate(bad)

    def test_whole_program(self):
        line = 'Fork sky program sync=123 serial=1 generation=4 planned=5 compiled=5 status=2 begin=270 finish=310\n'
        fixed = 'Fork sky fixed sync=123 serial=1 generation=4 count=1\n'
        facing = 'Fork sky facing sync=123 serial=1 generation=4 projected=1 relative=1 fallback=0\n'
        log = CATALOGUE + display().replace('count=2', 'count=4').replace(
            'Fork replay', line + fixed + facing + 'Fork replay') + tick()
        totals = validate(log)
        self.assertEqual((totals['program_ready'], totals['compiled']), (1, 5))
        early = validate(log.replace(tick(), tick(start=290)))
        self.assertEqual((early['preparation_ns'], early['preparation_overlaps'], early['preparation_overlap_ns']),
                         (40, 1, 20))
        for bad in [line.replace('finish=310', 'finish=341'), line.replace('begin=270', 'begin=180'),
                    line.replace('begin=270', 'begin=311'), line.replace('begin=270', 'begin=0')]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(line, bad))
        native = validate(log.replace('compiled=5 status=2', 'compiled=0 status=7').replace(
            'count=4', 'count=1').replace(facing, ''))
        self.assertEqual((native['program_layout'], native['compiled']), (1, 0))
        record = ('Fork sky fetch sync=123 serial=1 generation=4 uploads=0 completed=0 dynamic=0 '
                  'screen=0 quads=0 indexed=0 error=4\n')
        failed = log.replace('compiled=5 status=2', 'compiled=0 status=10').replace('count=4', 'count=1').replace(
            facing, record).replace('finish=310', 'finish=310 streams=2')
        totals = validate(failed)
        self.assertEqual(totals['fetch_error_vertex_range'], 1)
        self.assertNotIn('fetch_frames', totals)
        for bad in ['', record.replace('error=4', 'error=0'), record.replace('error=4', 'error=8'),
                    record.replace('dynamic=0', 'dynamic=1')]:
            with self.assertRaises(RuntimeError):
                validate(failed.replace(record, bad))
        with self.assertRaises(RuntimeError):
            validate(log.replace('compiled=5 status=2', 'compiled=0 status=7'))
        for bad in [line + line, line.replace('compiled=5', 'compiled=4'), line.replace('status=2', 'status=8'),
                    line.replace('status=2', 'status=3'), line.replace('serial=1', 'serial=2'),
                    line.replace('generation=4', 'generation=5'), line.replace('planned=5', 'planned=6')]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(line, bad))

    def test_fixed_subset(self):
        line = 'Fork sky fixed sync=123 serial=1 generation=4 count=1\n'
        log = CATALOGUE + display().replace('Fork replay', line + 'Fork replay') + tick()
        totals = validate(log)
        self.assertEqual((totals['poses'], totals['fixed']), (2, 1))
        for bad in [line + line, line.replace('serial=1', 'serial=2'), line.replace('sync=123', 'sync=124'),
                    line.replace('generation=4', 'generation=5'), line.replace('count=1', 'count=3'),
                    line.replace('count=1', 'count=0')]:
            with self.assertRaises(RuntimeError):
                validate(log.replace(line, bad))

    def test_corruption(self):
        for old, new in [('entries=4', 'entries=0'), ('age=0', 'age=30'), ('shared=6', 'shared=7'),
                         ('bound=6', 'bound=4'), ('submitted=6', 'submitted=0'), ('last=380', 'last=445'),
                         ('first=340', 'first=332'), ('count=2', 'count=5'), ('serial=1 generation=4', 'serial=1 generation=3'),
                         ('geometry sync=123', 'geometry sync=122'), ('uses=6', 'uses=4'),
                         ('serial=1 frozen', 'serial=2 frozen'), ('consumer=456', 'consumer=123')]:
            with self.subTest(field=old), self.assertRaises(RuntimeError):
                validate((CATALOGUE + display() + tick() + display(2)).replace(old, new, 1))
        for bad in ['', CATALOGUE + CATALOGUE, CATALOGUE + 'Fork sky lease serial=1 reason=resources\n']:
            with self.assertRaises(RuntimeError):
                validate(bad + display() + tick() + display(2))
