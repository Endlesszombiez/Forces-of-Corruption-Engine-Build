"""World command accounting checks using synthetic frame replay records."""
import io
import unittest
from unittest.mock import patch

from analyze_world_commands import analyze, main
from test_frame_overlap import replay


WORLD = ('Fork world commands sync=123 serial=456 generation=4 commands=20 draws=6 '
         'mesh=2 primitive=1 other_draw=1 state=2 packed_state=2 packed_draw=2 '
         'target=1 clear=1 fill=1 stretch=1 vb=1 ib=1 movie=1 overlay=1 prepare=1 unknown=1 '
         'external=2 external_bytes=500\n')
EMPTY = ('Fork world commands sync=123 serial=457 generation=4 commands=0 draws=0 '
         'mesh=0 primitive=0 other_draw=0 state=0 packed_state=0 packed_draw=0 '
         'target=0 clear=0 fill=0 stretch=0 vb=0 ib=0 movie=0 overlay=0 prepare=0 unknown=0 '
         'external=0 external_bytes=0\n')
FRAME = (replay().rstrip() + ' quads=0 moved=0 meshes=2 other_meshes=0 adopted=500 billboards=0'
         ' worlds=0 rejected_worlds=0 tick_worlds=0 optional=128 derived_worlds=0\n')


SAMPLE = 'Fork resample sync=123 source=456 serial=457 present_id=467 worlds=1 quads=2 status=0 errors=0\n'
SECOND = (replay(457).rstrip() + ' quads=2 moved=0 meshes=2 other_meshes=0 adopted=500 billboards=0'
          ' worlds=1 rejected_worlds=0 tick_worlds=0 optional=128 derived_worlds=0\n')


class WorldCommands(unittest.TestCase):
    def test_successful_resample_only_counts_toward_completeness(self):
        log = WORLD + FRAME + SAMPLE + SECOND
        report = analyze(log, 123, 123, require_complete=True)
        self.assertEqual((report['profiled'], report['resampled'], report['unaccounted']), (1, 1, 0))
        self.assertEqual(report['coverage'], .5)
        self.assertEqual(report['totals'], analyze(WORLD + FRAME, 123, 123)['totals'])
        self.assertEqual(report['worlds_with']['target'], 1)
        self.assertEqual(analyze(log + replay(458), 123, 123)['unaccounted'], 1)

    def test_resample_needs_a_unique_matching_offer_and_replay(self):
        first = WORLD + FRAME
        for log in (first + SAMPLE, first + SECOND + SAMPLE, first + SAMPLE * 2 + SECOND,
                    first + EMPTY + SAMPLE + SECOND, first + replay(458) + SAMPLE + SECOND,
                    first + SAMPLE + SECOND.replace('generation=4', 'generation=5'),
                    first + SAMPLE + SECOND.replace('consumer=456', 'consumer=789'),
                    first + SAMPLE + SECOND.replace('present_id=467', 'present_id=468'),
                    first + SAMPLE + SECOND.replace('mode=worker', 'mode=inline'),
                    first + SAMPLE + SECOND.replace('status=0', 'status=1'),
                    first.replace('errors=0', 'errors=1') + SAMPLE + SECOND,
                    WORLD.rstrip() + ' offered=0\n' + FRAME + SAMPLE + SECOND):
            with self.subTest(log=log), self.assertRaises(ValueError):
                analyze(log, 123, 123)

    def test_resample_invalid_fields_or_failed_receipt(self):
        for old, new in [('source=456', 'source=455'), ('serial=457', 'serial=458'),
                         ('sync=123', 'sync=124'), ('present_id=467', 'present_id=466'),
                         ('worlds=1', 'worlds=2'), ('quads=2', 'quads=3'),
                         ('errors=0', 'errors=1'), ('status=0', 'status=-1'), ('errors=0', '')]:
            with self.subTest(field=old), self.assertRaises(ValueError):
                analyze(WORLD + FRAME + SAMPLE.replace(old, new) + SECOND, 123, 123)

    def test_coverage_on_repeated_sync_and_new_generation(self):
        second = (WORLD + FRAME).replace('generation=4', 'generation=5').replace('sync=123', 'sync=124')
        log = (WORLD + FRAME + replay(458) + EMPTY + replay(457, mode='inline') + second
               + replay(459).replace('sync=123', 'sync=125'))
        result = analyze(log, 123, 124)
        self.assertEqual((result['replays'], result['profiled'], result['coverage']), (4, 3, .75))
        self.assertEqual(result['worlds_with'], dict(target=2, surface_write=2, upload=2, external=2, unknown=2))
        counts = result['totals']
        self.assertEqual((counts['commands'], counts['draws'], counts['packed_draw']), (40, 12, 4))
        self.assertEqual((counts['unknown'], counts['external'], counts['external_bytes']), (2, 4, 1000))
        self.assertEqual(analyze(log, 124, 124)['profiled'], 1)

    def test_offered_fresh_and_legacy_profiles(self):
        fresh = WORLD.rstrip() + ' offered=0\n' + FRAME
        offered = EMPTY.rstrip() + ' offered=1\n' + replay(457)
        legacy = (WORLD + FRAME).replace('generation=4', 'generation=5')
        self.assertEqual(analyze(fresh, 123, 123)['fresh'], 1)
        self.assertEqual(analyze(offered, 123, 123)['offered'], 1)
        self.assertEqual(analyze(legacy, 123, 123)['offered'], 1)
        result = analyze(fresh + offered + legacy, 123, 123, require_complete=True)
        self.assertEqual((result['profiled'], result['offered'], result['fresh']), (3, 2, 1))
        self.assertEqual(result['totals']['commands'], 40)
        self.assertNotIn('offered', result['totals'])
        for value in ('', '-1', '2', '01', '1 offered=0'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                analyze(WORLD.rstrip() + f' offered={value}\n' + FRAME, 123, 123)

    def test_require_complete_only_in_window(self):
        log = WORLD + FRAME + replay(457).replace('sync=123', 'sync=124')
        self.assertEqual(analyze(log, 123, 124)['coverage'], .5)
        self.assertEqual(analyze(log, 123, 123, require_complete=True)['coverage'], 1)
        with self.assertRaisesRegex(ValueError, 'Missing world profile.*serial=457'):
            analyze(log, 123, 124, require_complete=True)
        args = ['analyze_world_commands.py', 'run.log', '--start', '123', '--stop', '124', '--require-complete']
        with patch('sys.argv', args), patch('pathlib.Path.read_text', return_value=log), \
                patch('sys.stderr', new_callable=io.StringIO) as errors, self.assertRaises(SystemExit) as exit_code:
            main()
        self.assertEqual(exit_code.exception.code, 2)
        self.assertIn('Missing world profile', errors.getvalue())

    def test_distinct_world_counts(self):
        for field, category in [('clear', 'surface_write'), ('fill', 'surface_write'),
                                ('stretch', 'surface_write'), ('vb', 'upload'), ('ib', 'upload'),
                                ('target', 'target'), ('unknown', 'unknown')]:
            with self.subTest(field=field):
                record = EMPTY.replace('commands=0', 'commands=1').replace(f' {field}=0', f' {field}=1')
                result = analyze(record + replay(457), 123, 123)['worlds_with']
                self.assertIs(type(result[category]), int)
                self.assertEqual(result[category], 1)
                self.assertEqual(sum(result.values()), 1)

    def test_missing_duplicate_late_or_mismatched(self):
        for log in (FRAME, WORLD, FRAME + WORLD, WORLD * 2 + FRAME, WORLD + FRAME * 2,
                    WORLD + replay(legacy=True), WORLD + replay(457),
                    WORLD + FRAME.replace('generation=4', 'generation=5'),
                    WORLD + FRAME.replace('sync=123', 'sync=124'),
                    WORLD.replace('sync=123', 'sync=124') + FRAME + EMPTY + replay(457)):
            with self.subTest(log=log), self.assertRaises(ValueError):
                analyze(log, 123, 123)
        with self.assertRaises(ValueError):
            analyze(WORLD + FRAME, 124, 123)

    def test_malformed_or_unbalanced(self):
        for old, new in [('external_bytes=500', ''), ('unknown=1', 'unknown=-1'),
                         ('unknown=1', 'unknown=1 unknown=1'), ('state=2', 'state=3'),
                         ('mesh=2 primitive=1', 'primitive=1 mesh=2'), ('draws=6', 'draws=5'),
                         ('packed_draw=2', 'packed_draw=1'), ('external=2', 'external=3'),
                         ('external=2', 'external=0'), ('external_bytes=500', 'external_bytes=0')]:
            with self.subTest(old=old, new=new), self.assertRaises(ValueError):
                analyze(WORLD.replace(old, new) + FRAME, 123, 123)

    def test_frame_bounds_and_schema(self):
        for old, new in [('draws=123', 'draws=5'), ('commands=456', 'commands=19'),
                         ('meshes=2', 'meshes=1'), ('adopted=500', 'adopted=499'),
                         ('bytes=12345', 'bytes=499'), ('optional=128', 'optional=abc')]:
            with self.subTest(old=old), self.assertRaises(ValueError):
                analyze(WORLD + FRAME.replace(old, new), 123, 123)


if __name__ == '__main__':
    unittest.main()
