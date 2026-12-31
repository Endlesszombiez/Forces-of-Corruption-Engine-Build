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

    def test_independent_registers(self):
        from test_combat import independent_coverage
        from test_view_snapshot import valid

        admission = ('Fork moving inputs serial=1 moving=5 private=0 unsealed=1 program=0 semantics=2 '
                     'layout=0 pose=0 clip=0 object=0 registers=0 capacity=0 packed=2\n')
        resolve = ('Fork source resolve serial=1 thread=456 planned=2 exact=2 pose=0 clip=0 object=0 '
                   'registers=0 native=352 packed=64\n')
        log = (valid() + admission + 'Fork mapped draws sync=123 serial=1 expected=3 submitted=3\n'
               + resolve + 'Fork mapped view sync=123 source=1 serial=2 expected=2 submitted=2 moved=1\n'
               + 'Fork independent registers serial=1 expected=2 submitted=2 views=0 moved=0 first=0\n'
               + 'Fork independent registers serial=2 expected=0 submitted=0 views=2 moved=1 first=391\n')
        expected = dict(packed=2, translated=2, moved=1, first_inside=1)
        self.assertEqual(independent_coverage(log), expected)
        self.assertEqual(independent_coverage(log.replace('status=0', 'status=141953144')), expected)
        sizes = 'native=352 packed=64'
        for boundary in ('native=320 packed=32', 'native=8160 packed=7872'):
            self.assertEqual(independent_coverage(log.replace(sizes, boundary)), expected)
        for replacement in ('', resolve * 2, resolve.rstrip() + ' extra=1\n', resolve.replace(' pose=0', ''),
                            resolve.replace('thread=456', 'thread=123'), resolve.replace('thread=456', 'thread=457'),
                            resolve.replace('planned=2', 'planned=1'), resolve.replace('exact=2', 'exact=1'),
                            resolve.replace('planned=2 exact=2', 'planned=1 exact=1').replace(sizes, 'native=176 packed=32'),
                            resolve.replace('serial=1', 'serial=2'), resolve + resolve.replace('serial=1', 'serial=2'),
                            resolve + resolve.replace('serial=1', 'serial=9'), resolve.replace('packed=64', 'packed=-1'),
                            resolve.replace(sizes, 'native=304 packed=16'), resolve.replace(sizes, 'native=8176 packed=7888'),
                            resolve.replace(sizes, 'native=353 packed=65'), resolve.replace('packed=64', 'packed=80')):
            with self.subTest(replacement=replacement), self.assertRaises(RuntimeError):
                independent_coverage(log.replace(resolve, replacement))
        for key in ('pose', 'clip', 'object', 'registers'):
            with self.subTest(fallback=key), self.assertRaises(RuntimeError):
                independent_coverage(log.replace(resolve, resolve.replace(key + '=0', key + '=1')))
        for bad in (log.replace('status=0 errors=0', 'status=-1 errors=0', 1),
                    log.replace('errors=0', 'errors=1', 1), log.replace('producer=123', 'producer=456', 1),
                    log.replace('consumer=456', 'consumer=0', 1).replace('thread=456', 'thread=0')):
            with self.assertRaises(RuntimeError):
                independent_coverage(bad)
        for old, new in [(admission, ''), (admission, admission * 2), ('moving=5', 'moving=6'),
                         ('semantics=2', 'semantics=3'), ('packed=2', 'packed=1'),
                         ('first=391', 'first=320'), ('submitted=2 views=0', 'submitted=1 views=0'),
                         ('views=2 moved=1', 'views=2 moved=0'), ('source=1', 'source=2'),
                         ('views=2', 'views=4'), ('generation=4', 'generation=6')]:
            with self.subTest(change=old), self.assertRaises(RuntimeError):
                independent_coverage(log.replace(old, new, 1))

    @staticmethod
    def asset_pages():
        return [
            'Fork geometry page serial=1 bytes=1200 published=2 levels=0 shared=6 borrowed=0 misses=0 allocation=0',
            'Fork geometry page serial=2 bytes=0 published=0 levels=0 shared=0 borrowed=5 misses=1 allocation=0',
            'Fork material page serial=1 bytes=3400 published=3 stored=8 reused=0 borrowed=0 misses=0 mismatch=0 full=0 allocation=0',
            'Fork material page serial=2 bytes=0 published=0 stored=0 reused=2 borrowed=6 misses=1 mismatch=0 full=0 allocation=0',
            'Fork geometry bindings serial=1 shared=6 submitted=6 meshes=6 errors=0',
            'Fork geometry bindings serial=2 shared=5 submitted=5 meshes=6 errors=0',
        ]

    def paid_pages(self, g=0, m=0):
        from test_view_snapshot import valid
        pages = '\n'.join(self.asset_pages()).replace('bytes=1200', f'bytes={g}').replace('bytes=3400', f'bytes={m}')
        source = ('Fork tick assets sequence=7 sync=123 generation=4 geometry=3 lists=4 values=16 '
                  'parts=12 skipped=1 ns=20000\n'
                  'Fork tick lease serial=1 sequence=7 sync=123 generation=4\n'
                  f'Fork tick geometry serial=1 hits={5 if g else 6} distinct={1 if g else 2} misses={int(bool(g))}\n'
                  f'Fork tick material serial=1 hits={2 if m else 3} values={6 if m else 8} misses={int(bool(m))}\n'
                  'Fork material inputs serial=1 bound=6 unique=3 shared=3 values=8 applied=6 refreshed=0 '
                  'unsupported=0 stale=0 capacity=0 unknown=0 textures=0\n'
                  f'Fork geometry supplement serial=1 bytes={g}\n'
                  f'Fork material supplement serial=1 bytes={m}\n')
        return source + valid() + pages + '\n'

    def test_endpoint_page_is_no_source_or_view(self):
        from test_combat import asset_coverage
        from test_frame_overlap import replay

        extra = ('Fork tick lease serial=3 sequence=7 sync=123 generation=4\n'
                 'Fork endpoint assets serial=3 sequence=7 sync=123 generation=4\n'
                 'Fork tick geometry serial=3 hits=5 distinct=2 misses=1\n'
                 'Fork tick material serial=3 hits=2 values=6 misses=1\n'
                 + replay(3) + '\n'.join(self.asset_pages()[i].replace('serial=2', 'serial=3')
                                         for i in (1, 3)) + '\n')
        base = self.paid_pages()
        self.assertEqual(asset_coverage(base + extra)['paid_sources'], 1)
        for old, new in [('borrowed=5', 'borrowed=4'), ('borrowed=6', 'borrowed=8'),
                         ('reused=2', 'reused=0'), ('published=0', 'published=2'),
                         ('bytes=0', 'bytes=16'), ('serial=3', 'serial=2'),
                         ('endpoint assets serial=3', 'endpoint assets serial=1'),
                         ('Fork endpoint assets', 'Missing')]:
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                asset_coverage(base + extra.replace(old, new, 1))

    def test_paid_supplement_allocations(self):
        from test_combat import asset_coverage

        for g in (0, 1200):
            for m in (0, 3400):
                log = self.paid_pages(g, m)
                stats = asset_coverage(log)
                self.assertEqual(stats, dict(views=1, meshes=5, lists=2, values=6, submitted=5,
                                             paid_sources=1, geometry_allocations=int(bool(g)),
                                             material_allocations=int(bool(m)), geometry_bytes=g, material_bytes=m))
                eager = '\n'.join(line for line in log.splitlines() if ' supplement ' not in line)
                if g and m:
                    self.assertNotIn('paid_sources', asset_coverage(eager))
                else:
                    with self.assertRaises(RuntimeError):
                        asset_coverage(eager)

    def test_supplement_identity(self):
        from test_combat import asset_coverage

        log = self.paid_pages()
        for line in log.splitlines(keepends=True):
            if not line.startswith(('Fork tick assets', 'Fork tick lease', 'Fork tick geometry',
                                    'Fork tick material', 'Fork geometry supplement', 'Fork material supplement',
                                    'Fork material inputs')):
                continue
            for replacement in ('', line * 2, line.rstrip() + ' extra=1\n'):
                with self.subTest(line=line, change=replacement), self.assertRaises(RuntimeError):
                    asset_coverage(log.replace(line, replacement))
        for kind in ('geometry', 'material'):
            for serial in (2, 999):
                with self.subTest(kind=kind, serial=serial), self.assertRaises(RuntimeError):
                    asset_coverage(log + f'Fork {kind} supplement serial={serial} bytes=0\n')
            key = f'Fork {kind} supplement serial=1 bytes='
            for size in ('-1', '1', '500'):
                with self.subTest(kind=kind, size=size), self.assertRaises(RuntimeError):
                    asset_coverage(log.replace(key + '0', key + size))
            allocated = self.paid_pages(1200, 3400)
            with self.assertRaises(RuntimeError):
                asset_coverage(allocated.replace(key, key + '1'))
        for old, new in [('lease serial=1', 'lease serial=2'), ('sequence=7', 'sequence=8'),
                         ('sync=123', 'sync=125'), ('generation=4', 'generation=5'),
                         ('hits=6', 'hits=0'), ('distinct=2', 'distinct=1'),
                         ('hits=3 values=8', 'hits=2 values=8'), ('hits=3 values=8', 'hits=3 values=7'),
                         ('levels=0', 'levels=1'), ('capacity=0', 'capacity=1'),
                         ('allocation=0', 'allocation=1'), ('full=0', 'full=1')]:
            with self.subTest(change=old), self.assertRaises(RuntimeError):
                asset_coverage(log.replace(old, new, 1))

    def test_asset_ownership(self):
        from test_combat import asset_coverage
        from test_view_snapshot import valid

        lines = self.asset_pages()
        log = valid() + '\n'.join(lines) + '\n'
        self.assertEqual(asset_coverage(log), dict(views=1, meshes=5, lists=2, values=6, submitted=5))
        for line in lines:
            with self.subTest(missing=line), self.assertRaises(RuntimeError):
                asset_coverage(log.replace(line, ''))
            with self.subTest(duplicate=line), self.assertRaises(RuntimeError):
                asset_coverage(log + line)
        for kind in ('geometry', 'material'):
            with self.assertRaises(RuntimeError):
                asset_coverage(log + f'Fork {kind} supplement serial=1 bytes=0\n')
        for old, new in [('bytes=0 published=0', 'bytes=1 published=0'), ('submitted=6', 'submitted=5'),
                         ('submitted=5', 'submitted=0'), ('borrowed=5', 'borrowed=0'), ('reused=2', 'reused=0'),
                         ('allocation=0', 'allocation=1'), ('source=1', 'source=2'), ('generation=4', 'generation=6')]:
            with self.subTest(change=old), self.assertRaises(RuntimeError):
                asset_coverage(log.replace(old, new, 1))

    def test_offscreen_views(self):
        from test_combat import offscreen_view_coverage
        from test_view_snapshot import valid

        # One compact source command can supply more than one destination draw.
        source = 'Fork mapped draws sync=123 serial=1 expected=1 submitted=1\n'
        fence = 'Fork offscreen view sync=123 source=1 serial=2 generation=4 fence=1\n'
        arena = 'Fork frame storage serial=2 own=12345 pinned=12345\n'
        shared = 'Fork borrowed geometry serial=2 source=1 uploads=1 bytes=384 unique=384 quads=4\n'
        attempts = ('Fork view templates sync=123 source=1 serial=2 candidates=4 unmatched=1 rejected=0 '
                    'capacity=0 recorded=3\n')
        proof = 'Fork mapped resolve sync=123 source=1 serial=2 recorded=3 exact=3 fallback=0\n'
        mapped = 'Fork mapped view sync=123 source=1 serial=2 expected=3 submitted=3 moved=2\n'
        log = (valid().replace('status=0', 'status=141953144')
               .replace('Fork replay sync=123 serial=1', source + 'Fork replay sync=123 serial=1')
               .replace('Fork present id=12', fence + arena + shared + 'Fork present id=12')
               .replace('Fork view snapshot', attempts + proof + mapped + 'Fork view snapshot'))
        expected = dict(views=1, mapped=3, moved=2, overlapping_packets=1)
        self.assertEqual(offscreen_view_coverage(log), expected)
        prefix, after = log.split('Fork present id=12')
        visible_destination = prefix + 'Fork present id=12' + after.replace('status=141953144', 'status=0')
        self.assertEqual(offscreen_view_coverage(visible_destination), expected)
        # A draw elsewhere in the packet cannot establish a moving mesh overlap.
        outside = log.replace('inside=1 first=390', 'inside=0 first=0')
        self.assertEqual(offscreen_view_coverage(outside), dict(expected, overlapping_packets=0))
        self.assertFalse(accepted(analyze(log, 'worker')))
        for row in (source, fence, arena, shared, attempts, proof, mapped, tick()):
            with self.subTest(missing=row), self.assertRaises(RuntimeError):
                offscreen_view_coverage(log.replace(row, ''))
            with self.subTest(duplicate=row), self.assertRaises(RuntimeError):
                offscreen_view_coverage(log + row)
        for old, new in (
                ('exact=3', 'exact=2'), ('exact=3 fallback=0', 'exact=2 fallback=1'),
                ('fallback=0', 'fallback=1'), ('serial=2 recorded=3', 'serial=3 recorded=3'),
                ('unmatched=1', 'unmatched=0'), ('recorded=3', 'recorded=1'),
                ('fence=1', 'fence=0'), ('generation=4 fence', 'generation=7 fence'),
                ('status=141953144', 'status=0'), ('consumer=456', 'consumer=123'),
                ('producer=123', 'producer=234'), ('mode=worker', 'mode=inline'),
                ('sync=123 source=1', 'sync=122 source=1'), ('source=1 serial=2', 'source=2 serial=2'),
                ('present_id=12', 'present_id=17'), ('at=100', 'at=112'), ('errors=0', 'errors=1'),
                ('pinned=12345', 'pinned=123'), ('own=12345', 'own=1'), ('unique=384', 'unique=128'),
                ('bytes=384 quads=4', 'bytes=382 quads=4'), ('source=1 uploads', 'source=3 uploads'),
                ('expected=1 submitted=1', 'expected=1 submitted=0'), ('submitted=3', 'submitted=2'),
                ('expected=3 submitted=3', 'expected=4 submitted=4'), ('submitted=3 moved=2', 'submitted=3 moved=0'),
                ('submitted=3 moved=2', 'submitted=3 moved=3'), ('serial=2 expected', 'serial=3 expected'),
                ('first=390', 'first=360'), ('first=390', 'first=500'), ('sample=380', 'sample=354'),
                ('tick interval sync=124', 'tick interval sync=125'), ('points=2', 'points=3')):
            with self.subTest(old=old, new=new), self.assertRaises(RuntimeError):
                offscreen_view_coverage(log.replace(old, new, 1))

    def test_offscreen_view_dependency(self):
        from test_combat import battle
        with self.assertRaisesRegex(RuntimeError, 'Offscreen views require'):
            battle(None, None, None, 'base', 'space', offscreen_views=True)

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

    @staticmethod
    def dxvk_device():
        return ("Graphics backend: Vulkan (DXVK)\nScene target: 1280x720 viewport=1280x720\n"
                "Development D3D CreateDevice: status=0x00000000 adapter=0 flags=0x844 window=1 "
                "size=1280x720 windowed=1 format=21 multisample=0 quality=0 swap=1\n"
                "Fork frame device backend=dxvk owner=123 worker=1 attached=1 mesh_worker=0\n")

    def test_dxvk_campaign_cycle(self):
        from test_combat import verify_dxvk_replay

        driver = "Vulkan: Found vkGetInstanceProcAddr\nVK_FORMAT_B8G8R8A8_UNORM\n"
        load = 'Fork generation reason=battle_load phase=after generation=2\n'
        pop = 'Fork generation reason=mode_pop phase=after generation=3\n'
        phases, results = [], []
        for i in (1, 2, 3):
            acquire = f'Fork vk enqueue id={10+i} presenter=765 frame={16+i} status=0\n'
            frame = replay(i).replace('generation=4', f'generation={i}')
            phases.append(acquire + frame + f'Fork retirement generation={i} submitted=1 reclaimed=1 owner=123\n')
            results.append(f'Fork vk result presenter=765 frame={16+i} status=0\n')
        # All three results arrive after the last replay, in reverse order.
        report = self.dxvk_device() + phases[0] + load + phases[1] + pop + phases[2] + ''.join(reversed(results))

        def verify(text, **options):
            return verify_dxvk_replay(text, driver, campaign_cycle=True, **options)

        self.assertEqual(verify(report), dict(replays=3, acquired=3, queued=3))
        for option in ('campaign', 'galactic'):
            with self.subTest(option=option), self.assertRaises(RuntimeError):
                verify(report, **{option: True})
        for bad in (report.replace(load, ''), report.replace(pop, ''), report + pop, report + load,
                    report.replace(load, pop).replace(pop + phases[2], load + phases[2])):
            with self.subTest(boundary=bad), self.assertRaises(RuntimeError):
                verify(bad)
        for phase, result in zip(phases, results):
            acquire, present, worker, retirement = phase.splitlines(keepends=True)
            for bad in (report.replace(phase, '').replace(result, ''), report.replace(acquire, ''),
                        report.replace(present, ''), report.replace(result, ''),
                        report.replace(worker, worker.replace('producer=123', 'producer=999')),
                        report.replace(worker, worker.replace('errors=0', 'errors=1')),
                        report.replace(retirement, retirement.replace('owner=123', 'owner=999')),
                        report.replace(present, present.replace('sync=123', 'sync=124')),
                        report.replace(present, present.replace('status=0', 'status=1')),
                        report.replace(acquire, acquire.replace('status=0', 'status=-4')),
                        report.replace(result, result.replace('status=0', 'status=-4')),
                        report.replace(result, result.replace('presenter=765', 'presenter=999'))):
                with self.subTest(phase=phase, trace=bad), self.assertRaises(RuntimeError):
                    verify(bad)

    def test_dxvk_fleet(self):
        from test_combat import verify_dxvk_replay

        driver = "Vulkan: Found vkGetInstanceProcAddr\nVK_FORMAT_B8G8R8A8_UNORM\n"
        target = 'Scene target: 1280x720 viewport=1280x720\n'
        fidelity = 'Fidelity backbuffer: requested=4 actual=4 quality=0 bias=1.00\n'
        begin = ('Fork campaign begin: name=CAMPAIGN_INSTANTACTION_EMPIREOFTHEHAND; '
                 'native context0/adjustment1; manual=0 background=1\n')
        acquire = 'Fork vk enqueue id=11 presenter=765 frame=17 status=0\n'
        result = 'Fork vk result presenter=765 frame=17 status=0\n'
        device = self.dxvk_device().replace(target, target + fidelity).replace('multisample=0', 'multisample=4')
        report = (device + replay(7) + begin + acquire + replay(1)
                  + 'Fork retirement generation=2 submitted=1 reclaimed=1 owner=123\n' + result)

        def verify(text, **options):
            return verify_dxvk_replay(text, driver, fleet=True, **options)

        for trace in (report, target + report):
            self.assertEqual(verify(trace), dict(replays=1, acquired=1, queued=1))
        for option in ('campaign', 'galactic', 'campaign_cycle', 'tactical_slot'):
            with self.subTest(option=option), self.assertRaises(RuntimeError):
                verify(report, **{option: True})
        with self.assertRaises(RuntimeError):
            verify_dxvk_replay(report, driver)
        for bad in (report.replace(begin, ''), report + begin, report.replace(begin, '') + begin,
                    report.replace(begin, 'Skirmish battle ready: map=Geonosis\n'),
                    report.replace('HAND;', 'HAND_EXTRA;'), report + begin.replace('HAND;', 'OTHER;'),
                    report.replace(fidelity, ''), report + fidelity, report.replace(target, ''),
                    report.replace('requested=4', 'requested=0'), report.replace('actual=4', 'actual=2'),
                    report.replace('size=1280x720', 'size=1920x1080'), target.replace('viewport=1280', 'viewport=1920') + report,
                    report.replace('windowed=1', 'windowed=0'), report.replace('multisample=4', 'multisample=0'),
                    report.replace('flags=0x844', 'flags=0x840'), report.replace('owner=123', 'owner=789', 1),
                    report.replace('backend=dxvk', 'backend=d3d9'), report.replace(acquire, ''),
                    report.replace(result, ''), report.replace('present id=11 sync=123', 'present id=11 sync=124'),
                    report.replace('status=0 at=', 'status=1 at='), report.replace('errors=0', 'errors=1'),
                    report.replace(result, result.replace('presenter=765', 'presenter=123'))):
            with self.subTest(trace=bad), self.assertRaises(RuntimeError):
                verify(bad)

    def test_dxvk_device_and_ownership(self):
        from test_combat import verify_dxvk_replay

        driver = "Vulkan: Found vkGetInstanceProcAddr\nVK_FORMAT_B8G8R8A8_UNORM\n"
        acquire = 'Fork vk enqueue id=11 presenter=765 frame=17 status=0\n'
        result = 'Fork vk result presenter=765 frame=17 status=0\n'
        ready = 'Skirmish battle ready: map=Geonosis\n'
        report = (self.dxvk_device() + ready + acquire + replay(1)
                  + "Fork retirement generation=2 submitted=1 reclaimed=1 owner=123\n" + result)
        self.assertEqual(verify_dxvk_replay(report, driver), dict(replays=1, acquired=1, queued=1))

        galaxy = report.replace(ready, '')
        self.assertEqual(verify_dxvk_replay(galaxy, driver, galactic=True)['queued'], 1)
        with self.assertRaises(RuntimeError):
            verify_dxvk_replay(galaxy.replace(result, ''), driver, galactic=True)
        with self.assertRaises(RuntimeError):
            verify_dxvk_replay(galaxy, driver, campaign=True, galactic=True)
        load = 'Fork generation reason=battle_load phase=after generation=2\n'
        pop = 'Fork generation reason=mode_pop phase=after generation=3\n'
        campaign = report.replace(ready, load).replace(result, pop + result)
        self.assertEqual(verify_dxvk_replay(campaign, driver, campaign=True)['queued'], 1)
        for bad in (report, campaign.replace(load, ''), campaign.replace(pop, ''), campaign + pop,
                    campaign.replace(load, load + pop).replace(pop + result, result),
                    campaign.replace(result, ''), campaign.replace(acquire, ''), campaign + replay(2)):
            with self.subTest(campaign=bad), self.assertRaises(RuntimeError):
                verify_dxvk_replay(bad, driver, campaign=True)
        with self.assertRaises(RuntimeError):
            verify_dxvk_replay(campaign, driver)

        # Results can lag later replays or belong to other frames entirely.
        # Two presenters can report the same DXVK frame number.
        other = acquire.replace('id=11', 'id=12').replace('presenter=765', 'presenter=957')
        other_result = result.replace('presenter=765', 'presenter=957')
        mixed = report.replace(ready, replay(7) + result.replace('frame=17', 'frame=16') + ready)
        mixed = mixed.replace(result, other + replay(2) + other_result + result)
        self.assertEqual(verify_dxvk_replay(mixed, driver), dict(replays=2, acquired=2, queued=2))
        early = report.replace(result, '').replace(ready, result + ready)
        for bad in (early, mixed.replace(other_result, ''), mixed.replace(result, ''),
                    mixed.replace(other, ''), mixed.replace(acquire, ''),
                    mixed.replace(other, other.replace('presenter=957', 'presenter=765')),
                    mixed.replace(other, other.replace('id=12', 'id=11')),
                    mixed.replace('present_id=12', 'present_id=11'),
                    report.replace(ready, ''), report + ready, report + replay(1),
                    report + replay(1).splitlines(keepends=True)[1],
                    report.replace('present_id=11', 'present_id=14'),
                    report.replace('present id=11 sync=123', 'present id=11 sync=124'),
                    report.replace('status=0 at=', 'status=1 at='),
                    report.replace('status=0 errors=0', 'status=1 errors=0'),
                    report.replace('status=0 errors=0', 'status=0 errors=1'),
                    report.replace(replay(1), replay(1, legacy=True)),
                    report.replace(acquire, 'Fork vk skipped id=11\n'),
                    'Fork vk failure queue=-4\n' + report, report + 'Fork vk failure queue=-4\n'):
            with self.subTest(report=bad), self.assertRaises(RuntimeError):
                verify_dxvk_replay(bad, driver)
        for record in (acquire, result):
            for replacement in ('', record * 2, record.rstrip() + ' extra=1\n', record.replace('status=0', 'status=-4'),
                                record.replace('status=0', 'status=1000001003'), record.replace('frame=17', 'frame=18'),
                                record.replace('presenter=765', 'presenter=100'), record.replace(' frame=17', '')):
                with self.subTest(record=record, replacement=replacement), self.assertRaises(RuntimeError):
                    verify_dxvk_replay(report.replace(record, replacement), driver)
        for token, changed in (('presenter=765', 'presenter=0'), ('frame=17', 'frame=0')):
            with self.subTest(token=token), self.assertRaises(RuntimeError):
                verify_dxvk_replay(report.replace(token, changed), driver)
        for token, changed in (("owner=123", "owner=9"), ("worker=1", "worker=0"),
                               ("attached=1", "attached=0"), ("mesh_worker=0", "mesh_worker=1"),
                               ("flags=0x844", "flags=0x840"), ("flags=0x844", "flags=0x44"),
                               ("consumer=456", "consumer=123"), ("producer=123", "producer=98"),
                               ("windowed=1", "windowed=0"), ("multisample=0", "multisample=4"),
                               ("backend=dxvk", "backend=d3d9"), ("viewport=1280", "viewport=1920"),
                               ("Graphics backend", "Vulkan unavailable\nGraphics backend")):
            with self.subTest(token=token), self.assertRaises(RuntimeError):
                verify_dxvk_replay(report.replace(token, changed, 1), driver)
        for bad in ("", driver + "VK_ERROR_DEVICE_LOST", driver + "err:", driver + "unhandled opcode:"):
            with self.assertRaises(RuntimeError):
                verify_dxvk_replay(report, bad)

    def test_invalid_options_stop_before_staging(self):
        base = ['checkpoint', '.', '--scene-reuse']
        needed = ['--frame-replay', 'worker', '--fixed-step', '--draw-clock', '--d3d9']
        cases = [[], needed[2:], ['--frame-replay', 'inline', *needed[2:]],
                 needed + ['--only', 'land'], needed + ['--skirmish', 'tr']]
        cases.extend([arg for arg in needed if arg != missing] for missing in needed[2:])
        dxvk = needed[:-1] + ['--dxvk-replay', '--only', 'space', '--verify-visibility']
        cases.extend([dxvk + ['--d3d9'], dxvk + ['--skirmish', 'tr'], dxvk[:-1],
                      dxvk[:-3], dxvk + ['--only', 'land'], dxvk + ['--frame-replay', 'inline']])
        with patch.object(checkpoint, 'idle', side_effect=AssertionError) as idle, contextlib.redirect_stderr(io.StringIO()):
            for args in cases:
                with self.subTest(args=args), patch('sys.argv', base + args), self.assertRaises(SystemExit):
                    checkpoint.main()
            idle.assert_not_called()


if __name__ == '__main__':
    unittest.main()
