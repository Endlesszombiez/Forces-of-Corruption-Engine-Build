"""World command accounting checks using synthetic frame replay records."""
import unittest

from analyze_world_commands import analyze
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


class WorldCommands(unittest.TestCase):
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
