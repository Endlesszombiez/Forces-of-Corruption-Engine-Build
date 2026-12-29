"""Synthetic frame replay timelines, independent of the installed game."""
import io
import unittest
from unittest.mock import patch

from analyze_frame_overlap import accepted, analyze, main


def replay(serial=456, mode='worker', inside=2, sample=380):
    if mode == 'inline':
        inside = sample = 0
    consumer = 123 if mode == 'inline' else 456
    return (f'Fork replay sync=123 serial={serial} mode={mode} draws=123 commands=456 bytes=12345 '
            'queued=111 start=222 first_draw=333 last_draw=444 end=555 wait=123 status=0 errors=0 '
            f'producer=123 consumer={consumer} inside={inside} sample={sample} cpu=22242\n')


def tick(start=360, end=600, sync=124):
    return f'Fork tick interval sync={sync} start={start} end={end}\n'


class FrameOverlap(unittest.TestCase):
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
