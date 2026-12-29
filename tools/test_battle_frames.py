"""Synthetic timing checks. Requires no game files or graphics device."""
import tempfile
import unittest
from pathlib import Path

from analyze_battle_frames import analyze, impact_summary


def present(i, sync, t, rgb, status=0):
    return (f'Fork present id={i} sync={sync} status={status} at={t*1000000} '
            f'draw=1000000 present=500000 after={i*1000000} rgb={rgb}\n')


def update(sync, ms):
    return (f'Fork scale phases: cycles=999 mode={ms*1000000}\n'
            f'Fork scale update: ns={ms*1000000}\n'
            f'Fork campaign loop: stage=UpdateReturned sync_frame={sync}\n')


class BattleFrames(unittest.TestCase):
    def test_repeated_and_batched_steps(self):
        log = (update(5, 99) + present(1, 5, 100, 10) + present(2, 5, 110, 10)
               + update(6, 8) + update(7, 35) + present(3, 7, 160, 40)
               + present(4, 7, 200, 40))
        result = analyze(log, 5, 7)
        self.assertEqual(result['fps'], 30)
        self.assertEqual(result['steps_per_second'], 20)
        self.assertEqual(result['distinct_rgb'], 2)
        self.assertEqual(result['changed_rgb']['fps'], 10)
        self.assertEqual(result['changed_rgb']['trailing_static_ms'], 40)
        self.assertEqual(result['low_0_1'], dict(intervals=1, fps=20))
        work = result['interval_work']
        self.assertEqual(work['steps'], 2)
        self.assertEqual(work['over_30hz'], 1)
        self.assertEqual(work['over_120hz'], 1)
        self.assertEqual(work['worst_gap_sync'], [5, 7])
        self.assertEqual(work['worst_gap_ms'], dict(gap=50, update=43, render=3.5, other=3.5))
        self.assertEqual(work['total_ms'], dict(gap=100, update=43, render=10.5, other=46.5))

    def test_render_envelope(self):
        a = present(1, 5, 10, 1)
        b = present(2, 5, 30, 2)
        outer = 'Fork scale render: ns=5000000\n'
        report = analyze(a + outer + b + outer, 5, 5)
        self.assertEqual(report['render_outside_draw_ms']['mean'], 2)
        self.assertEqual(report['render_call_ms']['mean'], 5)
        self.assertEqual(report['draw_over_60hz'], 0)
        slow = b.replace('draw=1000000', 'draw=17000000')
        report = analyze(a + outer + slow + 'Fork scale render: ns=20000000\n', 5, 5)
        self.assertEqual(report['draw_over_60hz'], 1)
        for missing in (a + b + outer, a + outer + b,
                        a + 'Fork campaign loop: stage=RenderReturned\n' + outer + b + outer,
                        a + update(6, 2) + outer + b + outer,
                        a + 'Fork scale render: ns=100\n' + b + outer):
            self.assertNotIn('render_outside_draw_ms', analyze(missing, 5, 5))

    def test_missing_data(self):
        log = present(1, 5, 10, 1) + update(7, 5) + present(2, 7, 30, 0)
        result = analyze(log, 5, 7)
        self.assertNotIn('interval_work', result)
        self.assertNotIn('changed_rgb', result)
        self.assertEqual(result['pixel_checks'], 1)
        for middle in ['', present(2, 5, 14, 99, -1)]:
            log = present(1, 5, 10, 1) + middle + update(6, 5) + present(3, 6, 30, 1)
            result = analyze(log, 5, 6)
            self.assertEqual(result['failed'], int(bool(middle)))
            self.assertEqual(result['changed_rgb']['fps'], 0)
            self.assertNotIn('interval_work', result)

    def test_ordered_damage_until_update_boundary(self):
        hit = b'Combat impact: frame=1 attacker=4 owner=2 unit=SHIP hp=3,0 shield=0,0 hardpoint=1,1\r\n'
        other = hit.replace(b'3,0', b'5,3')
        start = hit + b'Fork campaign begin: test\r\nAI trace frame=1 rng=32\r\n'
        end = b'AI trace frame=2 rng=120\r\n' + hit
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'run.log'
            path.write_bytes(start + hit + other + end)
            result = impact_summary(path, 2)
            self.assertEqual((result['count'], result['hp_crossings']), (2, 1))
            path.write_bytes(start + other + hit + end)
            self.assertNotEqual(impact_summary(path, 2)['sha256'], result['sha256'])
            for bad in [start + hit, start + end, start + hit + end.replace(b'frame=2', b'frame=3')]:
                path.write_bytes(bad)
                with self.assertRaises(ValueError):
                    impact_summary(path, 2)

    def test_overlapping_intervals(self):
        with self.assertRaises(ValueError):
            analyze(update(1, 5) + update(1, 6), 1, 2)
        with self.assertRaises(ValueError):
            analyze(present(1, 2, 50, 1) + present(2, 1, 60, 2), 1, 2)


if __name__ == '__main__':
    unittest.main()
