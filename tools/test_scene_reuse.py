"""Synthetic stock space replay and resampling checks. No game files needed."""
import contextlib
import io
import unittest
from unittest.mock import patch

from analyze_frame_overlap import accepted, analyze
from test_combat import scene_reuse_coverage
from test_frame_overlap import replay, tick, visual
import test_rebuild_checkpoint as checkpoint


def pair(source=1, worlds=1, quads=1, tiles=3):
    pid = source + 11
    coverage = (' quads=8 moved=3 meshes=4 other_meshes=0 adopted=0 billboards=2'
                ' worlds=3 rejected_worlds=1 tick_worlds=2 optional=0 derived_worlds=1\n')
    return (replay(source, inside=0, sample=0).rstrip() + coverage
            + visual(pid, 4).replace('tiles=3', f'tiles={tiles}')
            + replay(source + 1).rstrip() + coverage
            + f'Fork resample sync=123 source={source} serial={source + 1} present_id={pid} '
              f'worlds={worlds} quads={quads} status=0 errors=0\n' + tick())


class SceneReuse(unittest.TestCase):
    def test_transparent_pass_accounting(self):
        from test_combat import transparent_coverage
        packet = replay(7)
        record = ('Fork transparent sync=123 serial=7 runs=3 ops=14 bytes=400 draws=4 heat=1 reused=2 '
                  'recorded=14 submitted=4 capacity=0\n')
        good = packet + record
        self.assertEqual(transparent_coverage(good, 'resolve')['draws'], 4)
        self.assertEqual(transparent_coverage(good.replace('reused=2', 'reused=0'), 'exact')['ops'], 14)
        for bad in (packet, record, good + record, good.replace('recorded=14', 'recorded=13'),
                    good.replace('capacity=0', 'capacity=1'), good.replace('reused=2', 'reused=12'),
                    good.replace('heat=1', 'heat=5'), good.replace('submitted=4', 'submitted=2'),
                    good.replace('consumer=456', 'consumer=123'), good.replace('bytes=400', 'bytes=190'),
                    good.replace('reused=2', 'reused=0'), packet + record.replace('serial=7', 'serial=8')):
            with self.assertRaises(RuntimeError):
                transparent_coverage(bad, 'resolve')
        for policy in ('closures', 'exact'):
            with self.assertRaises(RuntimeError):
                transparent_coverage(good, policy)

    def test_offscreen(self):
        from test_combat import offscreen_coverage
        log = (pair().replace('status=0', 'status=141953144')
               + 'Fork mapped draws sync=123 serial=1 expected=1 submitted=1\n'
               + 'Fork offscreen sample sync=123 source=1 serial=2 generation=4 draws=4 mapped=1 fence=1\n'
               + 'Fork mapped sample sync=123 source=1 serial=2 expected=1 submitted=1 retimed=1\n')
        self.assertEqual(offscreen_coverage(log), dict(samples=1, mapped=1, retimed=1, overlapping_packets=1))
        with self.assertRaises(RuntimeError):
            scene_reuse_coverage(log)
        for old, new in [('fence=1', 'fence=0'), ('mapped=1', 'mapped=2'), ('retimed=1', 'retimed=0'),
                         ('generation=4', 'generation=5'), ('expected=1 submitted=1', 'expected=1 submitted=0'),
                         ('Fork offscreen sample', 'Fork missing sample'),
                         ('consumer=456', 'consumer=123'), ('source=1', 'source=2'),
                         ('status=141953144', 'status=0'), ('errors=0', 'errors=1')]:
            with self.subTest(change=old), self.assertRaises(RuntimeError):
                offscreen_coverage(log.replace(old, new, 1))

    def test_exact_visible_pair(self):
        for worlds, quads in ((1, 0), (0, 1), (1, 1)):
            log = pair(worlds=worlds, quads=quads)
            self.assertTrue(accepted(analyze(log, 'worker')))
            stats = scene_reuse_coverage(log)
            self.assertEqual((stats['samples'], stats['retimed'], stats['visible']), (1, 1, 1))
            self.assertEqual(stats['example'], dict(sync=123, source=1, serial=2, generation=4,
                                                     present_ids=[11, 12], worlds=worlds, quads=quads, tiles=3))

    def test_no_borrowed_evidence(self):
        log = pair()
        for bad in (log.partition('Fork resample')[0], pair(worlds=0, quads=0),
                    pair(worlds=4), pair(quads=9), pair(tiles=1), pair(tiles=0) + pair(3, worlds=0, quads=0),
                    log.replace('region id=12', 'region id=11'),
                    log.replace('changed=176', 'changed=0'),
                    log.replace('present id=12', 'present id=13'),
                    log.replace('replay sync=123', 'replay sync=124', 1),
                    log.replace('present_id=11', 'present_id=15'),
                    log.replace('present id=12 sync=123', 'present id=12 sync=124'),
                    log.replace('source=1', 'source=0'), log.replace('source=1', 'source=2'),
                    log.replace('source=1', 'source=9'), log.replace('serial=2 present_id=12', 'serial=3 present_id=12'),
                    log.replace('serial=2 present_id=12', 'serial=2 present_id=13'),
                    log.replace('sync=123 source', 'sync=122 source'),
                    log.replace('quads=1 status=0 errors=0', 'quads=1 status=0'),
                    log + next(line for line in log.splitlines() if line.startswith('Fork resample'))):
            with self.subTest(log=bad), self.assertRaises(RuntimeError):
                scene_reuse_coverage(bad)

    def test_failed_status_or_wrong_owner(self):
        log = pair()
        for token, replacement in (('generation=4', 'generation=5'), ('producer=123', 'producer=100'),
                                   ('consumer=456', 'consumer=123'), ('mode=worker', 'mode=inline'),
                                   ('status=0', 'status=-1'), ('errors=0', 'errors=1')):
            lines = log.splitlines()
            for i, line in enumerate(lines):
                if token in line:
                    bad = lines.copy()
                    bad[i] = line.replace(token, replacement)
                    with self.subTest(line=bad[i]), self.assertRaises(RuntimeError):
                        scene_reuse_coverage('\n'.join(bad))

    def test_invalid_options_stop_before_staging(self):
        base = ['checkpoint', '.', '--scene-reuse']
        needed = ['--frame-replay', 'worker', '--fixed-step', '--draw-clock', '--d3d9']
        cases = [[], needed[2:], ['--frame-replay', 'inline', *needed[2:]],
                 needed + ['--only', 'land'], needed + ['--skirmish', 'tr']]
        cases.extend([arg for arg in needed if arg != missing] for missing in needed[2:])
        with patch.object(checkpoint, 'idle', side_effect=AssertionError) as idle, contextlib.redirect_stderr(io.StringIO()):
            for args in cases:
                with self.subTest(args=args), patch('sys.argv', base + args), self.assertRaises(SystemExit):
                    checkpoint.main()
            idle.assert_not_called()


if __name__ == '__main__':
    unittest.main()
