"""Synthetic timing checks. Requires no game files or graphics device."""
import tempfile
import unittest
from pathlib import Path

from analyze_battle_frames import analyze, impact_summary, paired_camera_views, pose_motion


def present(i, sync, t, rgb, status=0):
    return (f'Fork present id={i} sync={sync} status={status} at={t*1000000} '
            f'draw=1000000 present=500000 after={i*1000000} rgb={rgb}\n')


def update(sync, ms):
    return (f'Fork scale phases: cycles=999 mode={ms*1000000}\n'
            f'Fork scale update: ns={ms*1000000}\n'
            f'Fork campaign loop: stage=UpdateReturned sync_frame={sync}\n')


class BattleFrames(unittest.TestCase):
    def test_visual_time_uses_previous_handoff_and_keeps_debt(self):
        from test_battle_distribution import visual_clock
        from test_frame_overlap import replay
        prior = 'Fork visual capture sync=122 age=1 lead=0 alpha=1 credit=3000 elapsed=12000000 queued=18000000\n'
        paid = 'Fork fixed step sync=123 hz=30 credit=5000 mode=2\n'
        capture = 'Fork visual capture sync=123 age=3000000 lead=12000000 alpha=0.45 credit=5000 elapsed=68 queued=111\n'
        log = prior + paid + capture + replay()
        self.assertEqual(visual_clock(log, 123, 124), dict(debt_captures=1, intermediate=1))
        for bad in (log.replace(prior, ''), log.replace(paid, ''), log.replace('lead=12', 'lead=13'),
                    log.replace('alpha=0.45', 'alpha=1'), log.replace('errors=0', 'errors=1'),
                    log.replace('credit=5000 mode', 'credit=4000 mode'), log + capture,
                    log.replace('queued=111 start', 'queued=112 start'), log + replay()):
            with self.assertRaises(RuntimeError):
                visual_clock(bad, 123, 124)

    def test_paid_repeat_timestamps(self):
        from test_battle_distribution import visual_clock
        from test_frame_overlap import replay
        prior = 'Fork visual capture sync=122 age=1 lead=0 alpha=1 credit=3000 elapsed=12000000 queued=18000000\n'
        paid = 'Fork fixed step sync=123 hz=30 credit=5000 mode=2\n'
        first = 'Fork visual capture sync=123 age=3000000 lead=12000000 alpha=0.45 credit=5000 elapsed=68 queued=111\n'
        extra = 'Fork visual capture sync=123 age=3000100 lead=12000000 alpha=1 credit=5000 elapsed=68 queued=211\n'
        claim = 'Fork debt repeat sync=123 source=111 reason=submitted queued=211\n'
        trace = prior + paid + first + replay(1) + extra + claim + replay(2).replace('queued=111', 'queued=211')
        repeats = {}
        stats = visual_clock(trace, 123, 124, repeats=repeats)
        self.assertEqual(stats['repeat_attempts'], {'submitted': 1})
        self.assertEqual(stats['busy_timing']['n'], 0)
        self.assertIsNone(stats['busy_timing']['median_queue_to_next_start_ns'])
        self.assertIsNone(stats['busy_timing']['median_replay_end_minus_next_start_ns'])
        self.assertEqual(repeats, {123: (111, 211)})
        for bad in (trace + claim, trace.replace(claim, ''), trace.replace(extra, ''),
                    trace.replace('source=111', 'source=110'), trace.replace('reason=submitted', 'reason=late'),
                    trace.replace('queued=211', 'queued=170'), trace.replace('age=3000100 lead=12000000 alpha=1',
                                                                           'age=3000100 lead=12000000 alpha=0.8')):
            with self.assertRaises(RuntimeError):
                visual_clock(bad, 123, 124, repeats={})

    def test_busy_timing_joins_source_and_next_tick(self):
        from test_battle_distribution import visual_clock
        from test_frame_overlap import replay, tick
        # The submitted pair is still required. The busy sync has a different
        # replay at the same sync, and another sync reuses the source timestamp.
        log = ('Fork debt repeat sync=124 source=111 reason=busy queued=0\n'
               'Fork debt repeat sync=123 source=111 reason=submitted queued=211\n'
               'Fork fixed step sync=123 hz=30 credit=5000 mode=2\n'
               'Fork fixed step sync=124 hz=30 credit=5000 mode=2\n'
               'Fork visual capture sync=122 age=1 lead=0 alpha=1 credit=3000 elapsed=68 queued=75\n'
               'Fork visual capture sync=123 age=32 lead=68 alpha=0.000003 credit=5000 elapsed=68 queued=111\n'
               'Fork visual capture sync=123 age=32 lead=68 alpha=1 credit=5000 elapsed=68 queued=211\n'
               'Fork visual capture sync=124 age=32 lead=68 alpha=0.000003 credit=5000 elapsed=68 queued=111\n')
        source = replay(3).replace('sync=123', 'sync=124').replace('end=555', 'end=600')
        other = replay(4).replace('sync=123', 'sync=124').replace('queued=111', 'queued=212')
        log += source + other + replay(1) + replay(2).replace('queued=111', 'queued=211') + tick()
        def timing(interval):
            return visual_clock(interval + log, 123, 125, repeats={})['busy_timing']
        for begin in (590, 600, 610):
            self.assertEqual(timing(tick(begin, 700, 125)),
                             dict(n=1, missing_ticks=0, ambiguous_ticks=0, replay_end_after_next_start=int(begin < 600),
                                  median_queue_to_next_start_ns=begin - 111,
                                  median_replay_end_minus_next_start_ns=600 - begin))
        for interval, reason in (('', 'missing_ticks'), (tick(sync=125) * 2, 'ambiguous_ticks')):
            stats = timing(interval)
            self.assertEqual((stats['n'], stats[reason]), (0, 1))
            self.assertIsNone(stats['median_replay_end_minus_next_start_ns'])
        for bad in (log + source, log.replace(source, ''), log.replace('source=111 reason=busy', 'source=212 reason=busy')):
            with self.assertRaises(RuntimeError):
                visual_clock(bad, 123, 125, repeats={})

    def test_deferred_present_includes_next_mode(self):
        from test_frame_overlap import replay, tick
        first = replay(1).replace('draw=460', 'draw=310').replace('queued=111', 'queued=379')
        first = first.replace('start=222 first_draw=333', 'start=390 first_draw=400')
        second = present(12, 124, 10, 77)
        report = analyze(first + tick(401, 600) + update(124, 1) + second, 123, 124)
        self.assertNotIn('interval_work', report)
        self.assertNotIn('render_call_ms', report)
        times = report['worker_intervals']
        self.assertEqual((times['measured'], times['excluded'], times['overlapping']), (1, 1, 1))
        spans = times['elapsed_ms']
        for k, ns in dict(capture=20, post_publication=290, present=32, queue=11, replay=165,
                          mode_inside_display=199, replay_during_mode=154).items():
            self.assertAlmostEqual(spans[k]['mean'] * 1e6, ns)
        for change in ('queued=358', 'queued=391'):
            bad = first.replace('queued=379', change) + second
            self.assertFalse(analyze(bad, 123, 124)['worker_intervals']['measured'])
        later = analyze(first + second + tick(800, 810), 123, 124)['worker_intervals']
        self.assertEqual(later['without_next_interval'], 0)
        self.assertEqual(later['elapsed_ms']['replay_during_mode']['mean'], 0)
        for extra in (tick() * 2, tick(21, 55), ''):
            bad = analyze(first + second + extra, 123, 124)['worker_intervals']
            self.assertFalse(bad['overlapping'])
            self.assertEqual(bad['without_next_interval'], 1)
            self.assertIsNone(bad['elapsed_ms']['replay_during_mode'])
        duplicate = first.splitlines(keepends=True)[0].replace('at=701', 'at=720')
        self.assertEqual(analyze(first + duplicate, 123, 124)['worker_intervals']['measured'], 0)

    def test_transparent_program_buckets(self):
        from test_combat import transparent_coverage
        from test_frame_overlap import replay

        frame = (replay(7) + 'Fork transparent sync=123 serial=7 runs=3 ops=14 bytes=400 draws=4 heat=1 '
                 'reused=2 recorded=14 submitted=4 capacity=0\n')
        # Two buckets on one frame, another frame on the same sync with no phase-8 calls.
        frames = frame + frame.replace('serial=7', 'serial=8')
        capture = ('Fork programs sync=123 serial=7 calls=5 captured=1 compared=0 replayed=0 ops=0 '
                   'skipped=1 inputs=1 unsupported=1 unstable=1 failed=0\n')
        compare = ('Fork programs sync=123 serial=7 calls=2 captured=0 compared=2 replayed=0 ops=0 '
                   'skipped=0 inputs=0 unsupported=0 unstable=0 failed=0\n')
        execute = compare.replace('compared=2 replayed=0 ops=0', 'compared=0 replayed=2 ops=7')
        verify = frames + capture + compare
        # No replay credit before the interval or at its exclusive upper bound.
        outside = execute.replace('sync=123', 'sync=122') + execute.replace('sync=123', 'sync=125')
        stats = transparent_coverage(verify + outside, 'program-verify', 123, 125)
        self.assertEqual(stats['frames'], 2)
        self.assertEqual(stats['programs'], dict(buckets=2, calls=7, captured=1, compared=2, replayed=0,
                                                 ops=0, skipped=1, inputs=1, unsupported=1, unstable=1, failed=0))
        good = verify + execute
        stats = transparent_coverage(good, 'program', 123, 125)
        self.assertEqual((stats['ops'], stats['programs']['ops'], stats['programs']['replayed']), (28, 7, 2))
        for bad in (verify + outside, frames + execute, frames + capture + execute, frames + compare + execute,
                    good.replace('reused=2', 'reused=0'), good.replace('calls=5', 'calls=6'),
                    good.replace('unstable=1 failed=0', 'unstable=0 failed=1'),
                    good.replace('ops=7', 'ops=1'), good.replace('ops=7', 'ops=0'),
                    good.replace('ops=0', 'ops=1'), good.replace('inputs=1', 'inputs=?'),
                    good + compare.replace('calls=2 captured=0 compared=2', 'calls=0 captured=0 compared=0'),
                    good + execute.replace('serial=7', 'serial=9'), good + execute.replace('sync=123', 'sync=124')):
            with self.assertRaises(RuntimeError):
                transparent_coverage(bad, 'program', 123, 125)
        for bad in (frames, good, verify.replace('ops=0', 'ops=1'), verify.replace('compared=2', 'compared=3')):
            with self.assertRaises(RuntimeError):
                transparent_coverage(bad, 'program-verify', 123, 125)

    def test_pose_batch_coverage(self):
        from test_battle_distribution import pose_batch
        paid = 'Fork tick poses sync=9 step=9\n'
        row = ('Fork skeleton batch sync=9 models=2 bones=12 rigs=1 sent=1 used=1 products=10 checked=10 '
               'unsupported=0 capacity=0 late=0 missing=0 changed=0 invalid=0 worker_ns=2100\n')
        log = paid + row
        self.assertEqual(pose_batch(paid, 'inline', 'verify', 9, 9)['ticks'], 1)
        self.assertEqual(pose_batch(log, 'worker', 'verify', 9, 9)['products'], 10)
        for bad in (paid, row, log + row, log.replace('bones=12', 'bones=65537'),
                    log.replace('sent=1', 'sent=0'), log.replace('checked=10', 'checked=0'),
                    log.replace('used=1', 'used=0'), log.replace('models=2', 'models=7'),
                    log + 'Fork skeleton fallback sync=9 reason=busy\n'):
            with self.assertRaises(RuntimeError):
                pose_batch(bad, 'worker', 'verify', 9, 9)
        with self.assertRaises(RuntimeError):
            pose_batch(log, 'inline', 'verify', 9, 9)
        with self.assertRaises(RuntimeError):
            pose_batch(log, 'worker', 'packed', 9, 9)

    def test_transform_publication_coverage(self):
        from test_battle_distribution import transform_reduction
        paid = 'Fork tick poses sync=3 step=3\nFork tick poses sync=4 step=4\n'
        prefix = 'Fork transform reduction sync=3 prefix=350 tail=2 sent=1 consumed=1 worker_ns=4500 reason=none\n'
        late = 'Fork transform reduction sync=4 prefix=500 tail=0 sent=1 consumed=0 worker_ns=0 reason=late\n'
        log = paid + prefix + late
        self.assertEqual(transform_reduction(paid, 'inline', 3, 4)['ticks'], 2)
        self.assertEqual(transform_reduction(log, 'worker', 3, 4),
                         dict(policy='worker', ticks=2, prefix=850, tail=2, submitted=2, consumed=1,
                              worker_elapsed_ns=4500, reasons={'late': 1}))
        for bad in (paid, paid + prefix, log + prefix, log + paid, log.replace('tail=2 ', 'tail=2049 '),
                    log.replace('sent=1', 'sent=0'), log.replace('worker_ns=0', 'worker_ns=5'),
                    log.replace(prefix, late.replace('sync=4', 'sync=3'))):
            with self.assertRaises(RuntimeError):
                transform_reduction(bad, 'worker', 3, 4)
        with self.assertRaises(RuntimeError):
            transform_reduction(log, 'inline', 3, 4)

    def test_projected_motion_requires_adjacent_matching_presents(self):
        def moving(i):
            return (f'Fork scene camera sync=5 scene=2 birth=1 cut=0 eye={i},0,0 forward=0,0,1\n'
                    'Fork rigid sync=5 used=2\n'
                    f'Fork object motion id={i} tracked=5 moved=2 nearby=1 lost=0\n'
                    f'Fork region id={i} changed=52 tiles=2\n')
        log = (moving(1) + present(1, 5, 100, 10) + moving(2) + present(2, 5, 110, 11)
               + moving(3) + present(3, 5, 120, 12, -1) + moving(4) + present(4, 5, 130, 13)
               + moving(6) + present(6, 5, 140, 14) + moving(6) + present(7, 5, 150, 15))
        results = pose_motion(log)
        self.assertEqual(results['projected'], 1)
        self.assertEqual(results['tracked'], 5)
        self.assertEqual(results['nearby_moving_extras'], 1)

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

    def test_fixed_step_and_spawn(self):
        log = (update(126, 340) + 'Fork fixed step sync=500 hz=30 credit=1234\n'
               + present(1, 500, 0, 0) + present(2, 500, 10, 0)
               + 'Fork fixed step sync=501 hz=30 credit=534\n' + present(3, 501, 40, 0))
        report = analyze(log, 500, 501)
        self.assertEqual(report['fixed_step']['peak_debt_steps'], 1)
        self.assertEqual(report['fixed_step']['last_debt_steps'], 0)
        self.assertEqual(report['hitches_ms'][126]['total'], 340)
        self.assertEqual(report['frame_ms']['median'], 20)
        self.assertEqual(report['frame_ms']['p99.9'], 30)
        with self.assertRaises(ValueError):
            analyze(log + 'Fork fixed step sync=501 hz=30 credit=1\n', 500, 501)

    def test_ray_counts(self):
        import re
        from analyze_battle_frames import ray_summary
        row = ('Fork rays sync=27 queries=3 trees=6 nodes=5 scalar=3 packed=12 '
               'accepted=1 rebuilt=1 reused=2 moved=1 verified=12\n')
        self.assertEqual(ray_summary(row + row.replace('=27', '=28'), 27, 27)['verified'], 12)
        for bad in ('verified=8', 'reused=6', 'accepted=16', 'packed=11'):
            with self.assertRaises(ValueError):
                ray_summary(re.sub(bad.split('=')[0]+r'=\d+', bad, row))

    def test_projectile_field(self):
        from analyze_battle_frames import occupancy_summary
        rays = 'Fork rays sync=20 queries=6 trees=16 nodes=2\n'
        field = ('Fork occupancy sync=20 trees=16 indexed=2 entries=4 changes=1 '
                 'samples=6 bypass=1 rejected=11 checked=11\n')
        self.assertEqual(occupancy_summary(rays + field, True)['rejected'], 11)
        self.assertEqual(occupancy_summary(rays + field.replace('checked=11', 'checked=0'),
                                           False)['entries'], 4)
        for bad in ('', field + field, field.replace('checked=11', 'checked=10'),
                    field.replace('trees=16', 'trees=15'), field.replace('sync=20', 'sync=21'),
                    field.replace('bypass=1', 'bypass=6')):
            with self.assertRaises(ValueError):
                occupancy_summary(rays + bad, True)

    def test_work_profile(self):
        a = 'Fork work sync=20 goals=500 goals_calls=10 select=300 select_calls=1\n'
        b = 'Fork work sync=21 goals=200 goals_calls=1 select=0 select_calls=0\n'
        report = analyze(a + present(1, 20, 0, 0) + b + present(2, 21, 35, 0), 20, 21)
        work = report['inclusive_work_ns_and_calls']
        self.assertEqual(work['goals']['mean'], 350)
        self.assertEqual(work['select']['mean'], 150)
        self.assertEqual(work['goals_calls']['peak_sync'], 20)

    def test_deferred_presentation(self):
        a = 'Fork fixed step sync=20 hz=30 credit=700 mode=2\n'
        b = 'Fork deferred draw sync=20 remaining=1 credit=700 elapsed=10\n'
        end = present(1, 20, 0, 0) + present(2, 21, 35, 0)
        self.assertEqual(analyze(a + b + end, 20, 21)['deferred_draws']['samples'], 1)
        for invalid in [b.replace('=10', '=9'), b.replace('remaining=1', 'remaining=0'),
                        b.replace('=700', '=1000'), b.replace('=20', '=21'), b+b]:
            with self.assertRaises(ValueError):
                analyze(a + invalid + end, 20, 21)

    def test_multiple_draws_per_tick(self):
        a = 'Fork draw work sync=20 hierarchy=20 scene=100 scene_calls=2\n'
        b = 'Fork draw work sync=20 hierarchy=30 scene=300 scene_calls=2\n'
        report = analyze(a + present(1, 20, 0, 0) + b + present(2, 20, 17, 0)
                         + present(3, 21, 35, 0), 20, 21)
        draws = report['inclusive_draw_ns_and_calls']
        self.assertEqual(draws['samples'], 2)
        self.assertEqual(draws['scene']['mean'], 200)
        self.assertEqual(draws['hierarchy']['peak'], 30)
        with self.assertRaises(ValueError):
            analyze(a.replace('sync=20', 'sync=21') + present(1, 20, 0, 0)
                    + b + present(2, 21, 35, 0), 20, 21)

    def test_draw_breakdown_on_each_display(self):
        end = present(1, 20, 0, 0) + present(2, 20, 17, 0)
        base = 'Fork draw work sync=20 sorted=50 sorted_calls=2 '
        extras = ('lock=5 lock_calls=1 fill=14 fill_calls=1 unlock=0 unlock_calls=1 '
                  'limits=0 limits_calls=0 depth_sort=11 depth_sort_calls=2 '
                  'depth_draw=38 depth_draw_calls=2 prim_batches=1 prim_listeners=4 prim_bytes=240\n')
        a = base + extras
        b = a.replace('fill=14', 'fill=10').replace('prim_bytes=240', 'prim_bytes=0')
        report = analyze(a + b + end, 20, 21)['inclusive_draw_ns_and_calls']
        self.assertEqual(report['samples'], 2)
        self.assertEqual(report['fill']['mean'], 12)
        self.assertEqual(report['depth_sort_calls']['peak'], 2)
        self.assertEqual(report['prim_bytes']['mean'], 120)
        self.assertEqual(report['prim_listeners']['peak'], 4)
        for token in extras.split():
            # Reject a field missing from every row as well as a mixed schema.
            partial = a.replace(token, '')
            with self.subTest(token=token), self.assertRaises(ValueError):
                analyze(partial + end, 20, 21)
        for bad in (base + '\n', a.replace('limits=0', 'limits=2'),
                    a.replace('prim_listeners=4', 'prim_listeners=0'),
                    a.replace('prim_batches=1', 'prim_batches=2'),
                    a.replace('lock_calls=1', 'lock_calls=2'),
                    a.replace('depth_draw_calls=2', 'depth_draw_calls=1'),
                    a.replace('sorted_calls=2', 'sorted_calls=1'),
                    a.replace('depth_draw=38', 'depth_draw=40'),
                    a.replace('lock=5', 'lock=5 lock=5'),
                    a.replace('fill=14', 'fill=14.5'), a.replace('limits=0', 'limits=-1')):
            with self.subTest(row=bad), self.assertRaises(ValueError):
                analyze(bad + b + end, 20, 21)

    def test_effect_index_modes(self):
        end = present(1, 20, 0, 0) + present(2, 20, 17, 0)
        old = ('Fork effect history sync=20 draws=8 matched=4 changed=1 captured=6 '
               'overflow=0 submitted=1 previous=1 work=12500')
        def row(lookups, skipped, verified):
            return old + f' lookups={lookups} skipped={skipped} verified={verified}\n'

        empty = row(0, 0, 0)
        for mode, skipped, verified in [('0', 0, 0), ('1', 3, 0), ('verify', 3, 7)]:
            log = row(7, skipped, verified) + empty + end
            summary = analyze(log, 20, 21, effect_index=mode)['effect_history']
            self.assertEqual(summary, analyze(log, 20, 21)['effect_history'])
            self.assertEqual((summary['samples'], summary['lookups'], summary['skipped'], summary['verified']),
                             (2, 7, skipped, verified))
        verify = row(7, 3, 7)
        for mode, rows in (
            ('0', ''), ('0', old + '\n'), ('0', empty), ('0', row(1, 1, 0)),
            ('0', row(1, 0, 1)), ('1', verify), ('1', row(1, 0, 0)),
            ('verify', row(3, 0, 3)), ('verify', row(5, 1, 4) + row(1, 1, 2)),
            ('verify', row(2, 3, 2) + verify), ('verify', verify + old + '\n'),
            ('verify', verify.replace('skipped=3', 'skipped=3 skipped=3')),
            ('verify', verify.replace('lookups=7', 'lookups=7.2')),
            ('verify', verify.replace('work=12500', '')),
            ('verify', verify + 'Fork effect index mismatch sync=1\n'),
            ('1', empty + row(1, 1, 0).replace('sync=20', 'sync=19')),
            (None, verify.replace('verified=7', '')), (None, verify + old + '\n'),
        ):
            with self.subTest(mode=mode, rows=rows), self.assertRaises(ValueError):
                analyze(rows + end, 20, 21, effect_index=mode)

    def test_effect_hint_modes(self):
        end = present(1, 20, 0, 0) + present(2, 20, 17, 0)
        indexed = ('Fork effect history sync=20 draws=12 matched=2 changed=1 captured=12 overflow=0 '
                   'submitted=1 previous=1 work=12500 lookups=7 skipped=3 verified=0')
        def row(hints=7, hits=4, checks=0, prefetched=10):
            return indexed + f' hints={hints} hint_hits={hits} hint_checks={checks} prefetched={prefetched}\n'

        disabled = row(0, 0, 0, 0)
        empty = disabled.replace('lookups=7 skipped=3', 'lookups=0 skipped=0')
        for mode, line in [('0', disabled), ('1', row()), ('verify', row(checks=7))]:
            for index in ('1', 'verify'):
                log = line + empty + end
                if index == 'verify':
                    log = log.replace('skipped=3 verified=0', 'skipped=3 verified=7')
                stats = analyze(log, 20, 21, effect_index=index, effect_hints=mode)['effect_history']
                self.assertEqual(stats, analyze(log, 20, 21)['effect_history'])
                self.assertEqual(stats['samples'], 2)
                self.assertEqual((stats['hints'], stats['hint_hits'], stats['hint_checks'], stats['prefetched']),
                                 (0, 0, 0, 0) if mode == '0' else (7, 4, 7 if mode == 'verify' else 0, 10))
        self.assertNotIn('hints', analyze(indexed + '\n' + end, 20, 21, effect_index='1')['effect_history'])
        for mode, rows in (
            ('0', indexed + '\n'), ('0', row()), ('0', row(0, 0, 0, 1)),
            ('1', row(checks=7)), ('1', row(hits=8)), ('1', row(hints=6)), ('1', disabled + row()),
            ('1', row(hits=0) + row().replace('sync=20', 'sync=19')), ('1', row(prefetched=0)),
            ('verify', row(checks=4)), ('verify', row(checks=7) + row()),
            ('verify', row(checks=7) + 'Fork effect hint mismatch sync=1\n'),
            (None, row().replace('hint_hits=4', '')), (None, row() + indexed + '\n'),
            (None, row(hits=8)), (None, row(checks=6)), (None, row().replace('hints=7', 'hints=7 hints=7')),
        ):
            with self.subTest(mode=mode, rows=rows), self.assertRaises(ValueError):
                analyze(rows + end, 20, 21, effect_index='1', effect_hints=mode)
        for index, hints in [(None, '0'), ('0', '1'), ('1', 'bad')]:
            with self.assertRaises(ValueError):
                analyze(row() + end, 20, 21, effect_index=index, effect_hints=hints)

    def test_effect_hint_cli(self):
        import io
        from contextlib import redirect_stderr
        from test_battle_distribution import parse_args
        self.assertIsNone(parse_args(['game', 'orders']).effect_hints)
        flags = ['--effect-frames', '--work-profile']
        for mode in ('0', '1', 'verify'):
            args = ['game', 'orders', '--effect-hints', mode]
            for index in ('1', 'verify'):
                self.assertEqual(parse_args(args + flags + ['--effect-index', index]).effect_hints, mode)
            for extra in (flags, flags + ['--effect-index', '0'], ['--effect-index', '1', '--effect-frames'],
                          ['--effect-index', 'verify', '--work-profile']):
                with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                    parse_args(args + extra)

    def test_fleet_worker_backend(self):
        import io
        from contextlib import redirect_stderr
        from test_battle_distribution import parse_args
        required = ['--scene-reuse', '--fixed-step', '--draw-clock']
        base = ['game', 'orders', '--dxvk-replay', '--rigid-frames', '--effect-frames']
        worker = ['--frame-replay', 'worker', '--workers', '4']
        snapshot = ['--snapshot-scene', 'worker', '--pose-bank', 'packed', '--population',
                    '--transparent-pass', 'program']
        full = base + required + worker
        self.assertTrue(parse_args(full + snapshot).dxvk_replay)
        self.assertFalse(parse_args(['game', 'orders']).dxvk_replay)
        for invalid in ([arg for arg in full if arg != flag] for flag in required):
            with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                parse_args(invalid)
        for invalid in (full + ['--d3d9'], base + required, full[:-1] + ['0', '4'],
                        base + required + ['--frame-replay', 'inline', '--workers', '4'],
                        full + ['--snapshot-scene', 'verify'] + snapshot[2:]):
            with self.subTest(args=invalid), redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                parse_args(invalid)

    def test_collection_checks(self):
        import io
        from contextlib import redirect_stderr
        from test_battle_distribution import collection_summary, parse_args
        line = 'Fork collect sync=512 children=50 slots=40 misses=8\n'
        self.assertEqual(collection_summary(line * 2, 'verify', 500, 520),
                         dict(children=100, slots=80, misses=16))
        for log, mode in [(line, '0'), (line, '1'), (line.replace('512', '521'), 'verify'),
                          (line.replace('misses=8', 'misses=41'), 'verify'),
                          (line + 'Fork collect stale child slot', 'verify')]:
            with self.assertRaises(ValueError):
                collection_summary(log, mode, 500, 520)
        args = ['game', 'orders', '--collect', 'verify']
        with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            parse_args(args)
        self.assertEqual(parse_args(args + ['--rigid-frames', '--work-profile']).collect, 'verify')

    def test_effect_index_cli(self):
        import io
        from contextlib import redirect_stderr
        from test_battle_distribution import parse_args
        self.assertIsNone(parse_args(['game', 'orders']).effect_index)
        for mode in ('0', '1', 'verify'):
            args = ['game', 'orders', '--effect-index', mode]
            self.assertEqual(parse_args(args + ['--effect-frames', '--work-profile']).effect_index, mode)
            for extra in ([], ['--work-profile'], ['--effect-frames']):
                with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                    parse_args(args + extra)

    def test_population(self):
        a = 'Fork population sync=20 combatants=13 projectiles=50 fighter_mask=4\n'
        b = 'Fork population sync=21 combatants=12 projectiles=80 fighter_mask=4\n'
        e = 'Fork active effects sync=21 groups=5 emitters=7 particles=80\n'
        raw = a + present(1, 20, 0, 0) + b + e + present(2, 21, 35, 0)
        report = analyze(raw, 20, 21)
        self.assertEqual(report['population']['projectiles'], dict(mean=65, peak=80, peak_sync=21))
        self.assertEqual(report['population']['combatants']['peak_sync'], 20)
        self.assertEqual(report['effects']['samples'], 1)
        with self.assertRaises(ValueError):
            analyze(raw + e, 20, 21)
        with self.assertRaises(ValueError):
            analyze(raw.replace('combatants=12 ', ''), 20, 21)

    def test_effect_publication(self):
        def sample(frame, submitted, changed):
            return (f'Fork effect history sync={frame} draws=6 matched=4 changed={changed} captured={submitted*6} '
                    f'overflow=0 submitted={submitted} previous=1 work=12500\n')
        log = (sample(4, 1, 2) + present(1, 5, 0, 0) + sample(5, 1, 2)
               + present(2, 5, 10, 0) + sample(5, 0, 4) + present(3, 6, 20, 0)
               + sample(6, 1, 3) + sample(7, 1, 1))
        self.assertEqual(analyze(log, 5, 6)['effect_history'], dict(
            samples=3, draws=18, matched=12, changed=9, captured=12, overflow=0, submitted=2, previous=3))

    def test_particle_intervals(self):
        def sample(frame):
            return (f'Fork particle stream sync={frame} batches=7 survivors=14 retired=2 '
                    'checked=7 fallback=1 capacity=19 ns=1100\n')
        log = (sample(4) + present(1, 5, 0, 0) + present(2, 5, 10, 0) + sample(5)
               + present(3, 6, 20, 0) + sample(6) + sample(7))
        self.assertEqual(analyze(log, 5, 6)['particle_stream'], dict(
            samples=2, batches=14, survivors=28, retired=4, checked=14, fallback=2, capacity=38, ns=2200))

    def test_regions_require_coverage(self):
        log = (present(1, 5, 0, 100) + 'Fork region id=2 tiles=1 changed=25 area=10000\n'
               + present(2, 5, 10, 200) + 'Fork region id=3 tiles=3 changed=90 area=10000\n'
               + present(3, 6, 50, 300))
        report = analyze(log, 5, 6)
        self.assertEqual(report['region_changes']['fps'], 20)
        self.assertEqual(report['changed_rgb']['fps'], 40)
        self.assertNotIn('region_changes', analyze(log.replace('region id=2', 'region id=4'), 5, 6))

    def test_rigid_snapshot(self):
        a = 'Fork rigid sync=5 poses=8 submitted=1 ready=1 used=7 late=0 rejected=0 worker=900 age=6200\n'
        b = 'Fork rigid sync=6 poses=9 submitted=1 ready=0 used=0 late=1 rejected=0 worker=0 age=0\n'
        row = analyze(a + present(1, 5, 0, 0) + b + present(2, 6, 20, 0), 5, 6)['rigid']
        self.assertEqual((row['used'], row['poses'], row['late']), (7, 17, 1))
        self.assertEqual(row['age_ms']['n'], 1)

    def test_rigid_diagnostics_are_not_poses(self):
        log = (present(1, 5, 0, 10) + 'Fork rigid runs serial=2\nFork rigid setters serial=2 used=80\n'
               'Fork rigid sync=5 poses=8 submitted=1 ready=1 used=0 late=0 rejected=0 worker=900 age=6200\n'
               'Fork region id=2 tiles=2 changed=53 area=10000\n' + present(2, 5, 10, 11))
        self.assertEqual(analyze(log, 5, 5)['rigid']['used'], 0)
        self.assertEqual(pose_motion(log)['multi_tile'], 0)
        for field in ('', 'unused=3', 'used=5x'):
            with self.assertRaisesRegex(ValueError, 'rigid pose count'):
                pose_motion(log.replace('used=0', field))

    def test_pose_motion(self):
        sample = 'Fork rigid sync=5 poses=8 submitted=1 ready=1 used=7 late=0 rejected=0 worker=900 age=6200\n'
        region = 'Fork region id=2 tiles=2 changed=53 area=10000\n'
        log = present(1, 5, 0, 10) + sample + region + present(2, 5, 10, 11)
        self.assertEqual(pose_motion(log)['multi_tile'], 1)
        self.assertEqual(pose_motion(log.replace('region id=2', 'region id=1'))['covered'], 0)
        for skipped in (log.replace('status=0', 'status=-1', 1), log.replace('present id=2', 'present id=3'),
                        log.replace('used=7', 'used=0'), log.replace('id=2 sync=5', 'id=2 sync=6')):
            self.assertEqual(pose_motion(skipped)['extra_presents'], 0)

    def test_camera_motion(self):
        camera = 'Fork scene camera sync=5 scene=2 birth=7 cut=0 eye=0,0,0 forward=0,0,1\n'
        first = camera + present(1, 5, 0, 1)
        last = ('Fork rigid sync=5 used=7\nFork region id=2 tiles=2 changed=100 area=10000\n'
                + present(2, 5, 10, 2))
        moving = camera.replace('eye=0', 'eye=1')
        self.assertEqual(pose_motion(first + moving + last)['moving_multi_tile'], 1)
        self.assertEqual(pose_motion(first + camera + last)['stationary_multi_tile'], 1)
        other = camera.replace('scene=2', 'scene=1')
        partial = pose_motion(other + first + other + moving + last)
        self.assertEqual(partial['mixed_views'], 1)
        self.assertEqual(partial['moving_multi_tile'], 0)
        for field in ('scene=2', 'birth=7', 'cut=0', 'sync=5'):
            self.assertEqual(pose_motion(first + moving.replace(field, field + '1') + last)['moving_extras'], 0)

    def test_paired_camera_views(self):
        a = 'Fork scene camera sync=5 scene=1 birth=7 cut=0 eye=1,0,0 forward=0,0,1 translated=1\n'
        b = a.replace('scene=1', 'scene=2')
        end = present(1, 5, 10, 1)
        self.assertEqual(paired_camera_views(a + b.replace('eye=1', 'eye=1.0') + end),
                         dict(pairs=1, translated=1, missing=0, inconsistent=0))
        self.assertEqual(paired_camera_views(a + end + b + end)['missing'], 2)
        for old, new in [('eye=1', 'eye=2'), ('eye=1', 'eye=nan'), ('sync=5', 'sync=4'),
                         ('cut=0', 'cut=1'), ('translated=1', 'translated=0')]:
            self.assertGreater(paired_camera_views(a + b.replace(old, new) + end)['inconsistent'], 0)
        self.assertGreater(paired_camera_views(a + a + b + end)['inconsistent'], 0)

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

    def test_aim_cli_and_arc_checkpoint(self):
        import io
        from contextlib import redirect_stderr
        from test_battle_distribution import arc_checkpoint, parse_args

        for mode in ('arc', 'verify'):
            self.assertTrue(parse_args(['game','orders','--aim',mode,'--aim-pose','--work-profile']).aim_pose)
        for extra in ([], ['--aim','arc'], ['--aim','search','--work-profile']):
            with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                parse_args(['game','orders','--aim-pose',*extra])
        for mode in ('0', '1', 'verify', 'arc'):
            args = parse_args(['game', 'orders', '--aim', mode])
            self.assertEqual(args.aim, mode)
            self.assertFalse(args.work_profile)
        for mode in ('search', 'search-verify'):
            args = parse_args(['game', 'orders', '--aim', mode, '--work-profile'])
            self.assertEqual(args.aim, mode)
            self.assertTrue(args.work_profile)
            with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                parse_args(['game', 'orders', '--aim', mode])

        arcs = ('Fork firing arcs classified=8 exact=2 reused=3 mismatch=0\n'
                'Fork firing arcs classified=16 exact=4 reused=9 mismatch=0\n')
        self.assertEqual(arc_checkpoint(arcs), dict(classified=16, exact=4, reused=9))
        for bad in ('', 'Fork firing arcs classified=0 exact=4 reused=0 mismatch=0\n',
                    arcs + 'Fork firing arcs mismatch=1\n'):
            with self.assertRaises(RuntimeError):
                arc_checkpoint(bad)

    def test_search_work_profile_coverage(self):
        import math
        from test_battle_distribution import search_work_coverage, search_work_windows

        def work_row(sync, **overrides):
            fields = dict(
                goals=100, goals_calls=1,
                reaches=0, reaches_calls=5, aim_digest=124,
                spatial=300, spatial_calls=2,
                reachtest=500, reachtest_calls=4,
                candidates_seen=0, candidates_seen_calls=6,
                clean_chain=0, clean_chain_calls=0,
                dirty_chain=0, dirty_chain_calls=0,
                inverse_hits=0, inverse_hits_calls=3,
                inverse_misses=0, inverse_misses_calls=1,
            )
            fields.update(overrides)
            body = ' '.join(f'{k}={v}' for k, v in fields.items())
            return f'Fork work sync={sync} {body}\n'

        # Zero pose chains are permitted; ticks outside 500..502 are excluded from totals.
        outside = work_row(499, inverse_hits_calls=99) + work_row(503, inverse_hits_calls=88)
        rows = work_row(500) + work_row(501, clean_chain_calls=2, dirty_chain_calls=0) + work_row(502)
        summary = search_work_coverage(outside + rows, 500, 502, require_reuse=True)
        self.assertEqual((summary['ticks'], summary['first'], summary['last']), (3, 500, 502))
        self.assertEqual(summary['totals']['spatial'], 900)
        self.assertEqual(summary['totals']['reachtest_calls'], 12)
        self.assertEqual(summary['totals']['candidates_seen_calls'], 18)
        self.assertEqual(summary['totals']['clean_chain_calls'], 2)
        self.assertEqual(summary['totals']['dirty_chain_calls'], 0)
        self.assertEqual((summary['totals']['inverse_hits_calls'], summary['totals']['inverse_misses_calls']), (9, 3))
        self.assertEqual(summary['inverse_lookups'], 12)
        altered = search_work_coverage(rows.replace('aim_digest=124', 'aim_digest=125', 1), 500, 502)
        self.assertNotEqual(summary['decision_sha256'], altered['decision_sha256'])
        retimed = search_work_coverage(rows.replace('spatial=300', 'spatial=301'), 500, 502)
        self.assertEqual(summary['decision_sha256'], retimed['decision_sha256'])
        self.assertAlmostEqual(summary['inverse_hit_rate'], 0.75)
        self.assertTrue(all(math.isfinite(v) for v in summary['mean_per_tick'].values()))

        # Non-search work-profile control allows zero inverse reuse while keeping strict validation.
        baseline = ''.join(work_row(t, spatial=0, spatial_calls=0, reachtest=0, reachtest_calls=0,
                                    candidates_seen_calls=0, reaches=0, reaches_calls=0,
                                    inverse_hits_calls=0, inverse_misses_calls=0) for t in range(500, 503))
        base_summary = search_work_coverage(baseline, 500, 502, require_reuse=False)
        self.assertEqual(base_summary['inverse_lookups'], 0)
        self.assertEqual(base_summary['inverse_hit_rate'], 0.0)
        with self.assertRaises(RuntimeError):
            search_work_coverage(outside + baseline, 500, 502, require_reuse=True)

        # Window helper reports 500..stop and 1100..1250 only when available.
        short = search_work_windows(rows, 'search', 502, 500)
        self.assertEqual(set(short), {'measured'})
        full_log = ''.join(
            work_row(t, inverse_hits_calls=5 if 1100 <= t <= 1250 else 2,
                     inverse_misses_calls=2 if 1100 <= t <= 1250 else 1)
            for t in range(500, 1251)
        )
        full = search_work_windows(full_log, 'search-verify', 1250, 500)
        self.assertEqual(set(full), {'measured', 'peak'})
        self.assertEqual(full['measured']['ticks'], 751)
        self.assertEqual(full['peak']['ticks'], 151)
        self.assertEqual(full['peak']['totals']['inverse_hits_calls'], 151 * 5)
        self.assertEqual(full['measured']['totals']['inverse_hits_calls'], 600 * 2 + 151 * 5)

        # Strict rejection checks for coverage, parsing, bounds, reuse, and mismatch marker.
        for bad in (
            work_row(500) + work_row(502),
            rows + work_row(501),
            work_row(501) + work_row(500) + work_row(502),
            rows.replace('spatial=300 ', '', 1),
            rows.replace('inverse_hits_calls=3 ', '', 1),
            rows.replace('dirty_chain_calls=0 ', '', 1),
            rows.replace('reaches_calls=5 ', '', 1),
            rows.replace('aim_digest=124 ', '', 1),
            rows.replace('clean_chain_calls=0', 'clean_chain_calls=6', 1),
            rows.replace('reaches=0', 'reaches=1', 1),
            rows.replace('inverse_hits_calls=3', 'inverse_hits_calls=-1', 1),
            rows.replace('spatial=300', 'spatial=3.5', 1),
            rows.replace('spatial=300', 'spatial=nan', 1),
            rows.replace('reachtest_calls=4', 'reachtest_calls=abc', 1),
            rows.replace('spatial=300', 'spatial=300 spatial=300', 1),
            rows.replace('spatial_calls=2', 'spatial_calls=0', 1),
            rows.replace('reachtest_calls=4', 'reachtest_calls=7', 1),
            rows.replace('reachtest_calls=4', 'reachtest_calls=6', 1),
            rows + 'Fork search inverse mismatch sync=499\n',
            ''.join(work_row(t, inverse_hits_calls=0) for t in range(500, 503)),
            ''.join(work_row(t, inverse_misses_calls=0) for t in range(500, 503)),
        ):
            with self.assertRaises(RuntimeError):
                search_work_coverage(bad, 500, 502, require_reuse=True)


if __name__ == '__main__':
    unittest.main()
