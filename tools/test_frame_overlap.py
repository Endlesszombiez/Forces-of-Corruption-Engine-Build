"""Synthetic frame replay timelines, independent of the installed game."""
import io
import unittest
from unittest.mock import patch

from analyze_frame_overlap import accepted, analyze, main


def replay(serial=456, mode='worker', inside=2, sample=380, legacy=False):
    pid = serial + 10
    present = (f'Fork present id={pid} sync=123 status=0 at={700 + serial} draw=460 present=32 after=17 rgb=332\n')
    suffix = '' if legacy else f' generation=4 baseline=27 present_id={pid}'
    if mode == 'inline':
        inside = sample = 0
    consumer = 123 if mode == 'inline' else 456
    return (present + f'Fork replay sync=123 serial={serial} mode={mode} draws=123 commands=456 bytes=12345 '
            'queued=111 start=222 first_draw=333 last_draw=444 end=555 wait=123 status=0 errors=0 '
            f'producer=123 consumer={consumer} inside={inside} sample={sample} cpu=22242{suffix}\n')


def tick(start=360, end=600, sync=124):
    return f'Fork tick interval sync={sync} start={start} end={end}\n'


def visual(pid, x):
    return (f'Fork scene camera sync=123 scene=1 birth=0 cut=0 eye={x},2,3 forward=0,0,1 translated=1\n'
            f'Fork scene camera sync=123 scene=2 birth=0 cut=0 eye={x},2,3 forward=0,0,1 translated=1\n'
            'Fork rigid sync=123 poses=12 submitted=1 ready=1 used=6 late=0 rejected=0\n'
            f'Fork object motion id={pid} tracked=11 moved=4 nearby=2 lost=0\n'
            f'Fork region id={pid} tiles=3 changed=176 area=12345\n')


class FrameOverlap(unittest.TestCase):
    def test_fresh_pose_receipts(self):
        from analyze_pose_commands import verify
        log = (replay(2).rstrip() + ' quads=30 moved=16 meshes=5 other_meshes=0 adopted=500 billboards=10'
               ' worlds=4 rejected_worlds=0 tick_worlds=1 optional=128 derived_worlds=1\n' + tick() +
               'Fork source commands sync=123 serial=2 outputs=2 cached=1 draws=2\n'
               'Fork pose commands sync=123 serial=2 draws=4 endpoints=3 inside=2 sourced=1 id=4611686018427387906 at=388\n'
               'Fork visibility sync=123 source=0 serial=2 tree=0 entries=112 visible=24 worker=20 checked=1 moved=1 endpoint=1\n'
               'Fork mesh lifetime sync=123 serial=2 generation=4 id=12 producer=123 consumer=456 ordinal=100 '
               'draw=410 tick=124 start=360 end=600 destroyed=400 issue=601 retired=900 after=1\n')
        self.assertEqual(verify(log), dict(materialized=2, certified=1, draws=4, endpoints=3,
                                           inside=2, sourced=1, checked_packets=1,
                                           presented_packets=1, lifetimes=1, after=1))
        self.assertEqual(verify(log.replace('status=0', 'status=141953144'))['presented_packets'], 0)
        for old, new in [('outputs=2', 'outputs=3'), ('cached=1', 'cached=3'),
                         ('at=388', 'at=350'), ('id=4611686018427387906', 'id=7'),
                         ('sourced=1', 'sourced=3'), ('destroyed=400', 'destroyed=500'),
                         ('issue=601', 'issue=550'), ('after=1', 'after=0'), ('ordinal=100', 'ordinal=123'),
                         ('consumer=456', 'consumer=123'), ('generation=4 id', 'generation=3 id')]:
            with self.subTest(field=old), self.assertRaises(ValueError):
                verify(log.replace(old, new))

    def test_worker_clip_receipts(self):
        from analyze_pose_commands import verify
        draw = 'Fork clip draws sync=123 serial=2 count=1\n'
        log = (replay(2).rstrip() + ' quads=30 moved=16 meshes=5 other_meshes=0 adopted=500 billboards=10'
               ' worlds=4 rejected_worlds=0 tick_worlds=2 optional=128 derived_worlds=1\n' + tick() +
               'Fork attachment draws sync=123 serial=2 count=1\n'
               'Fork pose commands sync=123 serial=2 draws=4 endpoints=3 inside=2 sourced=1 '
               f'id={(11 << 60) | 2} at=388\n')
        stats = verify(log + draw)
        self.assertEqual((stats['static_draws'], stats['clip_draws'], stats['clip_endpoint_overlaps']), (1, 1, 1))
        for invalid in ('', draw * 2, draw.replace('123', '122'), draw.replace('count=1', 'count=2'),
                        draw.replace('serial=2', 'serial=3'), draw.replace('count=1', 'count=0')):
            with self.subTest(receipt=invalid), self.assertRaises(ValueError):
                verify(log + invalid)

    def test_present_timeline(self):
        log = replay(1, inside=0, sample=0) + replay(2) + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['exact_matches'], 2)
        self.assertEqual(stats['legacy_matches'], 0)
        self.assertEqual(stats['baseline_ns']['mean'], 27)
        self.assertEqual(stats['present_gap_ns']['mean'], 1)
        self.assertEqual(stats['age_at_present_ns']['maximum'], 591)
        self.assertEqual(stats['end_to_present_ns']['maximum'], 147)
        self.assertEqual(stats['present_ns']['mean'], 32)
        self.assertEqual(stats['example']['present_id'], 12)
        self.assertEqual(stats['example']['at'], 702)
        self.assertEqual(stats['region_and_motion_extras'], 0)
        self.assertIsNone(stats['motion_example'])

    def test_consumer_geometry(self):
        log = replay(2).rstrip() + ' quads=30 moved=16\n' + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual((stats['expanded_quads'], stats['interpolated_quads']), (30, 16))
        self.assertEqual(stats['overlap_with_interpolated_quads'], 1)
        for bad in (log.replace('moved=16', 'moved=31'), log.replace('quads=30', 'quads=130'),
                    log.replace('present_id=12', 'present_id=13')):
            self.assertFalse(accepted(analyze(bad, 'worker')))

    def test_mesh_packets(self):
        log = replay(2).rstrip() + ' quads=0 moved=0 meshes=88 other_meshes=1\n' + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual((stats['mesh_draws'], stats['other_meshes']), (88, 1))
        self.assertFalse(accepted(analyze(log.replace('meshes=88', 'meshes=124'), 'worker')))

    def test_external_upload_accounting(self):
        log = replay(2).rstrip().replace('bytes=12345', 'bytes=18000000')
        log += ' quads=12000 moved=1000 meshes=80 other_meshes=0 adopted=4000000\n' + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual((stats['peak_command_bytes'], stats['peak_adopted_bytes']), (14000000, 4000000))
        for bad in (0, 17000000, 18000001):
            self.assertFalse(accepted(analyze(log.replace('adopted=4000000', f'adopted={bad}'), 'worker')))

    def test_billboard_coverage(self):
        log = replay(2).rstrip() + ' quads=120 moved=45 meshes=80 other_meshes=0 adopted=0 billboards=90\n' + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['billboards'], 90)
        self.assertFalse(accepted(analyze(log.replace('billboards=90', 'billboards=121'), 'worker')))

    def test_world_coverage_and_storage(self):
        mib = 1024 * 1024
        suffix = (' quads=0 moved=0 meshes=80 other_meshes=0 adopted=0 billboards=0'
                  ' worlds=80 rejected_worlds=3 tick_worlds=58 optional=512\n')
        first = replay(1).rstrip() + suffix
        derived = first.rstrip() + ' derived_worlds=22\n'
        self.assertEqual(analyze(derived + tick(), 'worker')['derived_worlds'], 22)
        self.assertFalse(accepted(analyze(derived.replace('derived_worlds=22', 'derived_worlds=23') + tick(), 'worker')))
        second = (replay(2).rstrip() + suffix).replace('bytes=12345', f'bytes={33*mib}')
        second = second.replace('adopted=0', f'adopted={16*mib}').replace('optional=512', f'optional={mib}')
        stats = analyze(first + second + tick(), 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual((stats['worlds'], stats['rejected_worlds'], stats['tick_worlds']), (160, 6, 116))
        self.assertEqual((stats['peak_optional_bytes'], stats['optional_bytes']), (mib, mib + 512))
        self.assertEqual((stats['peak_command_bytes'], stats['peak_adopted_bytes']), (16*mib, 16*mib))
        self.assertEqual(stats['peak_bytes'], 33*mib)
        self.assertEqual(stats['example']['command_bytes'], 12345 - 512)
        for before, after in ((' worlds=80', ' worlds=81'), ('tick_worlds=58', 'tick_worlds=81'),
                              (' optional=512', ''), ('bytes=12345', 'bytes=512'),
                              ('bytes=12345', 'bytes=511'), ('quads=0', 'quads=125')):
            with self.subTest(change=after):
                self.assertFalse(accepted(analyze(first.replace(before, after) + tick(), 'worker')))
        for before, after in ((f'bytes={33*mib}', f'bytes={33*mib+1}'),
                              (f'adopted={16*mib}', f'adopted={16*mib+1}'),
                              (f'optional={mib}', f'optional={mib+1}')):
            with self.subTest(change=after):
                self.assertFalse(accepted(analyze(second.replace(before, after) + tick(), 'worker')))

    def test_borrowed_geometry_is_separate_from_current_arenas(self):
        # Two commands borrow the same 9,600 bytes. Only 8 quads must fit
        # in the second arena. The optional region contains no vertex data.
        suffix = (' quads=100 moved=0 meshes=5 other_meshes=0 adopted=0 billboards=0'
                  ' worlds=2 rejected_worlds=0 tick_worlds=0 optional=512 derived_worlds=0\n')
        source = replay(1, inside=0, sample=0).rstrip() + suffix
        for key, before, after in (('queued', 111, 1), ('start', 222, 2), ('first_draw', 333, 3),
                                   ('last_draw', 444, 4), ('end', 555, 5), ('at', 701, 6)):
            source = source.replace(f'{key}={before}', f'{key}={after}')
        storage = 'Fork frame storage serial=2 own=1280 pinned=12345\n'
        borrowed = 'Fork borrowed geometry serial=2 source=1 uploads=2 bytes=19200 unique=9600 quads=200\n'
        view = ('Fork view snapshot sync=123 source=1 serial=2 present_id=12 meshes=3 poses=2 moved=2 '
                'uploads=2 bytes=19200 quads=200 points=2 inside=1 first=390 status=0 errors=0\n')
        second = replay(2).rstrip().replace('bytes=12345', 'bytes=1280') + suffix.replace('quads=100', 'quads=208')
        trace = source + storage + borrowed + second.replace('Fork replay', view + 'Fork replay') + tick()
        stats = analyze(trace, 'worker')
        self.assertTrue(accepted(stats), stats['first_issues'])
        self.assertEqual(stats['borrowed_bytes'], 19200)
        self.assertEqual(stats['unique_borrowed_bytes'], 9600)
        self.assertEqual(stats['borrowed_quads'], 200)
        self.assertEqual(stats['peak_bytes'], 12345)
        self.assertEqual(stats['example']['command_bytes'], 768)
        for old, new in ((storage, ''), (borrowed, ''), (view, ''), (borrowed, borrowed * 2),
                         ('own=1280', 'own=1281'), ('pinned=12345', 'pinned=12344'),
                         ('source=1', 'source=0'), ('quads=208', 'quads=209'), ('quads=208', 'quads=199'),
                         ('quads=100', 'quads=99'),
                         ('unique=9600', 'unique=0'), ('unique=9600', 'unique=9599'),
                         ('unique=9600', 'unique=11834'), ('bytes=19200', 'bytes=19199'),
                         ('uploads=2', 'uploads=1'), ('uploads=2', 'uploads=457'),
                         ('generation=4 baseline=27 present_id=12', 'generation=5 baseline=27 present_id=12'),
                         ('present_id=12 meshes=', 'present_id=11 meshes='),
                         (view, view.replace('quads=200', 'quads=199')),
                         ('queued=111', 'queued=5')):
            with self.subTest(old=old, new=new):
                self.assertFalse(accepted(analyze(trace.replace(old, new), 'worker')))
        # Streaming metadata alone cannot establish a valid replay.
        self.assertFalse(accepted(analyze(replay(1) + tick() + borrowed, 'worker')))

    def test_legacy_trace(self):
        log = replay(legacy=True).replace('Fork replay', 'other thread\nFork replay') + tick()
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['legacy_matches'], 1)
        self.assertEqual(stats['exact_matches'], 0)
        self.assertEqual(stats['baseline_ns'], {})
        self.assertEqual((stats['worlds'], stats['rejected_worlds'], stats['tick_worlds']), (0, 0, 0))
        self.assertEqual((stats['peak_command_bytes'], stats['peak_optional_bytes']), (12345, 0))
        self.assertFalse(accepted(analyze(log + log.split('other thread\n')[1].replace('serial=456', 'serial=7'),
                                          'worker')))

    def test_thread_lifetime(self):
        first = replay(1, inside=0, sample=0)
        second = replay(2).replace('consumer=456', 'consumer=999')
        self.assertFalse(accepted(analyze(first + second + tick(), 'worker')))
        self.assertTrue(accepted(analyze(first + second.replace('generation=4', 'generation=5') + tick(), 'worker')))

    def test_present_pairing(self):
        present, record = replay(2).split('\n', 1)
        for bad in (record, present + '\n' + present + '\n' + record,
                    replay(2).replace(' present_id=12', ''),
                    replay(2).replace('present_id=12', 'present_id=13'),
                    replay(2).replace('sync=123', 'sync=122', 1),
                    replay(2).replace('status=0', 'status=-1', 1),
                    replay(2).replace('at=702', 'at=500'),
                    replay(2).replace('at=702', 'at=invalid')):
            with self.subTest(bad=bad):
                self.assertFalse(accepted(analyze(bad + tick(), 'worker')))
        stats = analyze(replay(2).replace('status=0', 'status=-1') + replay(3) + tick(), 'worker')
        self.assertEqual(stats['failed_presents'], 1)
        self.assertEqual(stats['presented'], 1)
        self.assertFalse(accepted(stats))

    def test_only_sync_records_contribute_pose_counts(self):
        log = (visual(11, 10) + replay(1, inside=0, sample=0) + 'Fork rigid runs serial=2 used=9\n'
               + visual(12, 12).replace('used=6', 'used=0') + replay(2) + tick())
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['motion_example']['used'], 0)
        self.assertFalse(accepted(analyze(log.replace('used=0', 'used=4x'), 'worker')))

    def test_motion_intersection(self):
        prev = visual(11, 10) + replay(1, inside=0, sample=0)
        current = visual(12, 12) + replay(2)
        stats = analyze(prev + current + tick(), 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['moving_extras'], 1)
        self.assertEqual(stats['nearby_moving_extras'], 1)
        self.assertEqual(stats['overlapping_nearby_moving_extras'], 1)
        self.assertEqual(stats['motion_example']['nearby'], 2)
        self.assertEqual(stats['motion_example']['tiles'], 3)
        for before, after in (('eye=12', 'eye=10'), ('birth=0', 'birth=1'), ('cut=0', 'cut=1'),
                              ('eye=12', 'eye=nan'), ('tiles=3', 'tiles=1'), ('nearby=2', 'nearby=0'),
                              ('region id=12', 'region id=11'), ('motion id=12', 'motion id=11')):
            with self.subTest(change=after):
                stats = analyze(prev + current.replace(before, after, 1) + tick(), 'worker')
                self.assertTrue(accepted(stats))
                self.assertEqual(stats['overlapping_nearby_moving_extras'], 0)
        for other in (current.replace('generation=4', 'generation=5'), visual(13, 12) + replay(3)):
            stats = analyze(prev + other + tick(), 'worker')
            self.assertEqual(stats['present_gap_ns'], {})
            self.assertEqual(stats['nearby_moving_extras'], 0)
        stats = analyze(visual(11, 10) + replay(1) + visual(12, 12) + replay(2, inside=0, sample=0)
                        + tick(), 'worker')
        self.assertEqual(stats['nearby_moving_extras'], 1)
        self.assertEqual(stats['overlapping_nearby_moving_extras'], 0)

    def test_order_and_repeated_sync(self):
        log = (tick() + 'unrelated message\nFork fallback sync=123 reason=Method\n'
               + replay(1, 'inline') + replay(2, inside=0, sample=0)
               + replay(3) + 'Fork fallback sync=124 reason=Method\n')
        stats = analyze(log, 'worker')
        self.assertTrue(accepted(stats))
        self.assertEqual(stats['recorded'], {'inline': 1, 'worker': 2})
        self.assertEqual(stats['presented'], 2)
        self.assertEqual(stats['fallbacks'], {'Method': 2})
        self.assertEqual(stats['overlapping_frames'], 1)
        self.assertEqual(stats['example']['serial'], 3)
        self.assertEqual(stats['example']['sample'], 380)
        self.assertEqual(stats['inside_draws'], 2)
        self.assertEqual(stats['inside_per_frame']['mean'], 1)
        self.assertEqual(stats['cpu_cycles']['mean'], 22242)
        self.assertEqual(stats['overlap_ns']['maximum'], 84)
        self.assertEqual(stats['queue_ns']['mean'], 111)
        self.assertEqual(stats['wait_ns']['maximum'], 123)
        self.assertEqual(stats['age_at_end_ns']['maximum'], 444)

    def test_overlap_requires_next_tick_inside_draw_span(self):
        for interval in ('', tick(111, 222), tick(222, 333), tick(444, 555), tick(555, 600),
                         tick(340, 340), tick(sync=123), tick(sync=125)):
            with self.subTest(interval=interval):
                self.assertFalse(accepted(analyze(replay() + interval, 'worker')))
        self.assertEqual(analyze(replay() + tick(350, 400), 'worker')['example']['overlap_ns'], 50)

    def test_measured_completions_only(self):
        for inside, sample in ((0, 0), (1, 0), (0, 380), (124, 380), (1, 332), (1, 445), (2, 360), (2, 400)):
            with self.subTest(inside=inside, sample=sample):
                log = replay(inside=inside, sample=sample) + tick(360, 400)
                self.assertFalse(accepted(analyze(log, 'worker')))
        self.assertTrue(accepted(analyze(replay(sample=444) + tick(), 'worker')))

    def test_standalone_requires_readiness(self):
        with patch('sys.argv', ['analyze_frame_overlap.py', 'fight.log']), patch('sys.stdout', new=io.StringIO()):
            with patch('pathlib.Path.read_text', return_value=replay() + tick()):
                with self.assertRaises(SystemExit):
                    main()
            with patch('pathlib.Path.read_text', return_value='Skirmish battle ready:\n' + replay() + tick()):
                main()

    def test_serial_integrity_and_gpu_failures(self):
        good = replay() + tick()
        for bad in (replay(), replay(1, inside=0).replace('cpu=22242', 'cpu=?'), replay(1, inside=0),
                    replay(1, sample=445), replay(1).replace('bytes=12345', 'bytes=0'),
                    'Fork replay failure sync=1 reason=completion_exception\n',
                    'Fork fallback sync=1 reason=gpu_fence_failed\n',
                    'Fork fallback sync=1 reason=gpu_drain_timeout\n',
                    'Fork fallback sync=1 reason=gpu_drain_failed\n'):
            self.assertFalse(accepted(analyze(good + bad, 'worker')))
        self.assertTrue(accepted(analyze(good + 'Fork fallback sync=1 reason=gpu_backpressure\n', 'worker')))

    def test_no_false_credit(self):
        for before, after in (('mode=worker', 'mode=inline'), ('consumer=456', 'consumer=123'),
                              ('draws=123', 'draws=0'), ('status=0', 'status=-1'), ('errors=0', 'errors=1'),
                              ('start=222', 'start=1111'), ('last_draw=444', 'last_draw=0')):
            with self.subTest(change=after):
                self.assertFalse(accepted(analyze(replay().replace(before, after) + tick(), 'worker')))
        self.assertFalse(accepted(analyze('Fork fallback sync=1 reason=unsupported\n', 'inline')))

    def test_errors_survive_later_success(self):
        for bad in ('Fork replay sync=10\n', 'Fork tick interval sync=1 start=10 end=8\n',
                    replay(1).replace('errors=0', 'errors=2'), replay(1).replace('status=0', 'status=1')):
            stats = analyze(bad + replay() + tick(), 'worker')
            self.assertEqual(stats['overlapping_frames'], 1)
            self.assertFalse(accepted(stats))

    def test_inline_and_wrap(self):
        self.assertTrue(accepted(analyze(replay(mode='inline'), 'inline')))
        self.assertFalse(accepted(analyze(replay(), 'inline')))
        log = replay().replace('sync=123', 'sync=4294967295') + tick(sync=0)
        self.assertTrue(accepted(analyze(log, 'worker')))


if __name__ == '__main__':
    unittest.main()
