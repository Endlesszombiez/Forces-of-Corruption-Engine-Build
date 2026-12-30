"""Synthetic paid worker traces for source, translated and retimed shader layouts."""
import unittest

from shader_channels import validate
from test_frame_overlap import replay
from test_tick_assets import PROJECTED, trace
from test_view_snapshot import RECORD


MOVING = ('Fork moving inputs serial=1 moving=5 private=0 unsealed=1 program=0 semantics=3 layout=0 '
          'pose=0 clip=0 object=0 registers=0 capacity=0 packed=1\n')
SOURCE = ('Fork shader channels serial=1 planned=3 exact=2 fallback=1 matrices=4 eyes=1 lights=2 '
          'translated=0 moved=0 retimed=0\n')
VIEW = ('Fork shader channels serial=2 planned=0 exact=0 fallback=0 matrices=0 eyes=0 lights=0 '
        'translated=2 moved=1 retimed=0\n')
STORAGE = 'Fork frame storage serial=2 own=12345 pinned=12345\n'
SAMPLE = 'Fork resample sync=123 source=3 serial=4 present_id=14 worlds=3 quads=0 status=0 errors=0\n'
RETIME = VIEW.replace('serial=2', 'serial=4').replace('translated=2 moved=1 retimed=0',
                                                     'translated=0 moved=0 retimed=2')
VALID = trace() + MOVING + SOURCE + VIEW + PROJECTED + STORAGE


def sample_pair():
    def draw(serial, offset):
        log = replay(serial, inside=0, sample=0)
        for key, value in (('queued', 111), ('start', 222), ('first_draw', 333), ('last_draw', 444),
                           ('end', 555), ('at', 700 + serial)):
            log = log.replace(f'{key}={value}', f'{key}={value + offset}')
        return (log.rstrip() + ' quads=8 moved=0 meshes=6 other_meshes=0 adopted=0 billboards=2 '
                'worlds=3 rejected_worlds=0 tick_worlds=2 optional=0 derived_worlds=1\n')

    return ('Fork tick lease serial=3 sequence=7 sync=123 generation=4\n'
            + (MOVING + SOURCE).replace('serial=1', 'serial=3') + draw(3, 1000)
            + STORAGE.replace('serial=2 own=12345', 'serial=4 own=2048')
            + SAMPLE + RETIME + draw(4, 2000))


class ShaderChannels(unittest.TestCase):
    def reject_changes(self, log, changes):
        for before, after in changes:
            with self.subTest(before=before, after=after):
                self.assertIn(before, log)
                with self.assertRaises(RuntimeError):
                    validate(log.replace(before, after, 1))

    def test_paid_views_with_or_without_occlusion(self):
        expected = dict(sources=1, views=1, samples=0, planned=3, exact=2, fallback=1, matrices=4,
                        eyes=1, lights=2, translated=2, moved=1, retimed=0)
        for status in (0, 141953144):
            self.assertEqual(validate(VALID.replace('status=0', f'status={status}')), expected)

    def test_repeated_layout_and_optional_sample(self):
        self.assertEqual(validate(VALID.replace('translated=2', 'translated=3'))['translated'], 3)
        stats = validate(VALID + sample_pair())
        self.assertEqual((stats['sources'], stats['views'], stats['samples'], stats['retimed']), (2, 1, 1, 2))

    def test_required_unique_records(self):
        for record in (MOVING, SOURCE, VIEW, PROJECTED, STORAGE, RECORD):
            self.reject_changes(VALID, [(record, ''), (record, record * 2), (record, record.rstrip() + ' ?\n')])
        self.reject_changes(VALID, [('serial=2 planned=0', 'serial=9 planned=0'),
                                    ('translated=2 moved=1', 'translated=0 moved=0'),
                                    ('translated=2 moved=1', 'translated=2 moved=0')])

    def test_source_and_role_accounting(self):
        self.reject_changes(VALID, [
            ('unsealed=1', 'unsealed=0'), ('semantics=3', 'semantics=2'),
            ('moving=5 private=0', 'moving=7 private=2'), ('planned=3', 'planned=2'),
            ('matrices=4', 'matrices=1'), ('matrices=4', 'matrices=7'),
            ('eyes=1', 'eyes=3'), ('lights=2', 'lights=3'),
            ('translated=0 moved=0', 'translated=1 moved=0'),
            ('translated=2 moved=1 retimed=0', 'translated=2 moved=1 retimed=1'),
            ('exact=2 fallback=1 matrices=4 eyes=1 lights=2', 'exact=0 fallback=3 matrices=0 eyes=0 lights=0'),
        ])

    def test_invalid_worker_or_lifetime(self):
        self.reject_changes(VALID, [
            ('lease serial=1', 'lease serial=8'), ('lease serial=2', 'lease serial=9'),
            ('sequence=7 sync=123 generation=4\nFork tick geometry serial=1',
             'sequence=0 sync=123 generation=4\nFork tick geometry serial=1'),
            ('lease serial=2 sequence=7', 'lease serial=2 sequence=8'),
            ('replay sync=123', 'replay sync=124'), ('mode=worker', 'mode=inline'),
            ('consumer=456', 'consumer=123'), ('producer=123', 'producer=789'),
            ('generation=4 baseline=', 'generation=5 baseline='), ('errors=0 producer=', 'errors=1 producer='),
            ('present id=12', 'present id=13'), ('at=100 draw=', 'at=112 draw='),
            ('first_draw=333', 'first_draw=445'), ('own=12345', 'own=12344'), ('pinned=12345', 'pinned=0'),
            (STORAGE, STORAGE + STORAGE.replace('serial=2', 'serial=1')),
            ('Fork replay sync=123 serial=2', replay(9) + 'Fork replay sync=123 serial=2'),
        ])

    def test_invalid_projection(self):
        self.reject_changes(VALID, [
            ('snapshot sync=123 source=1', 'snapshot sync=123 source=3'),
            ('snapshot sync=123', 'snapshot sync=124'), ('projected view sync=123', 'projected view sync=124'),
            ('projected view sync=123 source=1', 'projected view sync=123 source=2'),
            ('planned=4 submitted=4', 'planned=4 submitted=3'), ('poses=3 moved=2', 'poses=3 moved=1'),
            ('exact=3 moved=2', 'exact=3 moved=0'), ('translated=2 moved=1', 'translated=4 moved=1'),
            ('translated=2 moved=1', 'translated=2 moved=3'),
        ])

    def test_private_source_needs_owned_pages_and_cannot_supply_translations(self):
        def owned(n):
            return (f'Fork collection miss serial={n} reason=membership\n'
                    f'Fork geometry page serial={n} bytes=1024 published=3 levels=0 shared=5 borrowed=0 '
                    'misses=0 allocation=0\n'
                    f'Fork material page serial={n} bytes=2048 published=4 stored=16 reused=0 borrowed=0 '
                    'misses=0 mismatch=0 full=0 allocation=0\n')

        from test_tick_assets import evidence
        lease = 'Fork tick lease serial=3 sequence=7 sync=123 generation=4\n'
        private = owned(3) + ''.join(row for row in evidence(3).splitlines(True)
                                     if not row.startswith('Fork tick '))
        log = VALID + sample_pair().replace(lease, private)
        self.assertEqual(validate(log)['private_exact'], 2)
        empty = log.replace('published=4 stored=16', 'published=3 stored=16')
        self.assertEqual(validate(empty)['private_exact'], 2)
        self.reject_changes(log, [('published=4', 'published=5'), ('published=4', 'published=0'),
                                  ('shared=5 borrowed=', 'shared=6 borrowed='),
                                  ('bytes=2048', 'bytes=15'), ('mismatch=0', 'mismatch=1'),
                                  ('serial=3 bound=6', 'serial=3 bound=7'),
                                  (owned(3), ''), ('bytes=1024', 'bytes=0'),
                                  ('borrowed=0', 'borrowed=1'), ('stored=16', 'stored=15'),
                                  ('reused=0', 'reused=1'), ('allocation=0', 'allocation=1')])
        for size in (2, 769):
            with self.assertRaises(RuntimeError):
                validate(empty.replace('stored=16', f'stored={size}')
                         .replace('serial=3 bound=6 unique=4 shared=2 values=16',
                                  f'serial=3 bound=6 unique=4 shared=2 values={size}'))
        with self.assertRaises(RuntimeError):
            validate(VALID.replace(lease.replace('serial=3', 'serial=1'), owned(1)))

    def test_invalid_sample(self):
        self.reject_changes(VALID + sample_pair(), [
            ('own=2048', 'own=12345'), ('own=2048', 'own=0'),
            ('serial=4 mode=worker draws=123 commands=456 bytes=12345',
             'serial=4 mode=worker draws=123 commands=456 bytes=14394'),
            (SAMPLE, ''), (SAMPLE, SAMPLE * 2), ('source=3 serial=4', 'source=1 serial=4'),
            ('present_id=14 worlds=3', 'present_id=14 worlds=1'), ('retimed=2', 'retimed=3'),
            ('present_id=14 worlds=3', 'present_id=14 worlds=7'),
            (SAMPLE, SAMPLE + 'Fork tick lease serial=4 sequence=7 sync=123 generation=4\n'),
        ])


if __name__ == '__main__':
    unittest.main()
