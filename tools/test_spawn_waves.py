"""Offline unit tests for tools/analyze_spawn_waves.py."""
from contextlib import redirect_stderr, redirect_stdout
import io
import json
from pathlib import Path
import tempfile
import unittest

from analyze_spawn_waves import (
    ASSET_TIMED_FIELDS,
    COUNT_ONLY_FIELDS,
    RAY_DETAIL_FIELDS,
    DEFAULT_TICKS,
    TIMED_FIELDS,
    analyze,
    main,
    parse_args,
)

SHUTDOWN = 'Development phase: tick_ms=64935203 tid=19180 phase=ShutdownReturned\n'


def work_row(sync, **overrides):
    fields = dict(goals=1000, goals_calls=1)
    for name in TIMED_FIELDS:
        fields[name] = 0
        fields[f'{name}_calls'] = 0
    for name in COUNT_ONLY_FIELDS:
        fields[name] = 0
        fields[f'{name}_calls'] = 0
    fields['aim_digest'] = 14695981039346656037
    fields.update(overrides)
    body = ' '.join(f'{k}={v}' for k, v in fields.items())
    return f'Fork work sync={sync} {body}\n'


def default_wave_log():
    # Intentionally includes non-nested global work (e.g. construct/opens/reads/place_bounds
    # larger than Lua spawn counters) and an unrelated Fork worker line.
    return (
        'Fork worker join serial=1475 generation=2 reason=quit wait=551300\n'
        'Fork draw work sync=126 scene=100 scene_calls=1\n'
        + work_row(
            126,
            scripts=950_000_000, scripts_calls=1,
            lua_spawn=900_000_000, lua_spawn_calls=36,
            spawn_create=895_000_000, spawn_create_calls=36,
            spawn_assets=12_500_000, spawn_assets_calls=36,
            spawn_place=45_250_000, spawn_place_calls=36,
            spawn_team=0, spawn_team_calls=0,
            spawn_publish=21_000_000, spawn_publish_calls=36,
            spawn_neighbors=4_500_000, spawn_neighbors_calls=36,
            construct=110_000_000, construct_calls=40,
            init_model=9_500_000, init_model_calls=40,
            init_behaviors=52_000_000, init_behaviors_calls=40,
            init_script=42_000_000, init_script_calls=36,
            opens=80_000_000, opens_calls=5511,
            reads=219_000_000, reads_calls=773,
            place_attempts_calls=120,
            place_bounds_calls=450,
        )
        + work_row(
            746,
            scripts=274_000_000, scripts_calls=34,
            lua_spawn=264_000_000, lua_spawn_calls=51,
            spawn_create=263_000_000, spawn_create_calls=51,
            spawn_assets=15_000_000, spawn_assets_calls=950,
            spawn_place=180_000_000, spawn_place_calls=950,
            spawn_team=6_000_000, spawn_team_calls=51,
            spawn_publish=14_000_000, spawn_publish_calls=950,
            spawn_neighbors=3_000_000, spawn_neighbors_calls=950,
            construct=20_000_000, construct_calls=960,
            init_model=6_000_000, init_model_calls=960,
            init_behaviors=11_000_000, init_behaviors_calls=960,
            opens=31_000_000, opens_calls=1849,
            reads=11_500_000, reads_calls=57,
            place_attempts_calls=3100,
            place_bounds_calls=18200,
        )
        + work_row(
            777,
            scripts=110_000_000, scripts_calls=34,
            lua_spawn=104_000_000, lua_spawn_calls=29,
            spawn_create=103_000_000, spawn_create_calls=29,
            spawn_assets=4_000_000, spawn_assets_calls=575,
            spawn_place=60_000_000, spawn_place_calls=575,
            spawn_team=2_000_000, spawn_team_calls=29,
            spawn_publish=8_000_000, spawn_publish_calls=575,
            spawn_neighbors=1_500_000, spawn_neighbors_calls=575,
            construct=10_500_000, construct_calls=580,
            init_model=3_000_000, init_model_calls=580,
            init_behaviors=6_000_000, init_behaviors_calls=580,
            opens=11_000_000, opens_calls=259,
            reads=4_000_000, reads_calls=13,
            place_attempts_calls=1900,
            place_bounds_calls=11400,
        )
        + work_row(
            808,
            scripts=88_000_000, scripts_calls=35,
            lua_spawn=84_000_000, lua_spawn_calls=10,
            spawn_create=83_500_000, spawn_create_calls=10,
            spawn_assets=2_000_000, spawn_assets_calls=357,
            spawn_place=50_000_000, spawn_place_calls=357,
            spawn_team=1_000_000, spawn_team_calls=10,
            spawn_publish=5_000_000, spawn_publish_calls=357,
            spawn_neighbors=1_000_000, spawn_neighbors_calls=357,
            construct=6_250_000, construct_calls=360,
            init_model=2_250_000, init_model_calls=360,
            init_behaviors=3_250_000, init_behaviors_calls=360,
            opens=9_000_000, opens_calls=129,
            reads=500_000, reads_calls=4,
            place_attempts_calls=1100,
            place_bounds_calls=7500,
        )
        + SHUTDOWN
    )


def placement_row(sync, rays=0, verified=0, fallback=0, **overrides):
    fields = dict(place_attempts_calls=rays + fallback, place_rays=0, place_rays_calls=rays,
                  place_verified=0, place_verified_calls=verified, place_fallback=0,
                  place_fallback_calls=fallback, place_digest=2**64 - 1)
    fields.update(overrides)
    return work_row(sync, **fields)


def empty_counters(names):
    return {key: 0 for name in names for key in (name, f'{name}_calls')}


class SpawnWaves(unittest.TestCase):
    def test_optional_asset_timings(self):
        assets = empty_counters(ASSET_TIMED_FIELDS)
        first = dict(assets, asset_model=1_250_000, asset_model_calls=1, asset_anims_calls=3)
        second = dict(assets, asset_model=500_000, asset_model_calls=2, asset_upload=250_000,
                      asset_upload_calls=1)
        report = analyze(work_row(500, **first) + work_row(501, **second) + SHUTDOWN, [500, 501])
        self.assertEqual(report['by_tick']['500']['inclusive_ms']['asset_model'], 1.25)
        self.assertEqual(report['aggregate']['inclusive_ms']['asset_model'], 1.75)
        self.assertEqual(report['aggregate']['inclusive_ms']['asset_upload'], .25)
        self.assertEqual(report['aggregate']['calls']['asset_model'], 3)
        self.assertEqual(report['aggregate']['calls']['asset_anims'], 3)
        self.assertNotIn('place_short_calls', report['aggregate']['counts'])
        # Unselected ticks cannot change the schema of a historical report.
        old = work_row(500)
        self.assertEqual(analyze(old + work_row(501, **second) + SHUTDOWN, [500]),
                         analyze(old + SHUTDOWN, [500]))

    def test_optional_placement_counts(self):
        details = dict(empty_counters(RAY_DETAIL_FIELDS), place_short_calls=2, place_dense_calls=1,
                       place_invalid_calls=1, place_tail_calls=1)
        first = placement_row(500, 2, 2, 5, **details)
        second = placement_row(501, **empty_counters(RAY_DETAIL_FIELDS))
        report = analyze(first + second + SHUTDOWN, [500, 501], placement_rays='verify')
        for name in RAY_DETAIL_FIELDS:
            key = f'{name}_calls'
            self.assertEqual(report['by_tick']['500']['counts'][key], details[key])
            self.assertEqual(report['aggregate']['counts'][key], details[key])
            self.assertNotIn(name, report['aggregate']['inclusive_ms'])
        self.assertNotIn('asset_model', report['aggregate']['calls'])
        self.assertNotIn('place_short_calls', analyze(first + SHUTDOWN, [500])['aggregate']['counts'])
        combined = placement_row(500, 2, 2, 5, **details, **empty_counters(ASSET_TIMED_FIELDS))
        both = analyze(combined + SHUTDOWN, [500], placement_rays='verify')
        self.assertIn('asset_model', both['aggregate']['calls'])
        self.assertEqual(both['aggregate']['counts']['place_short_calls'], 2)

    def test_partial_or_invalid_optional_counters(self):
        assets = empty_counters(ASSET_TIMED_FIELDS)
        details = empty_counters(RAY_DETAIL_FIELDS)
        for fields in (assets, details):
            # Both a single missing key and a lone receipt (including a
            # zero-valued calls-only field) must invalidate the entire bundle.
            for key in fields:
                partial = fields.copy()
                del partial[key]
                for invalid in ({key: 0}, partial):
                    with self.subTest(key=key), self.assertRaises(ValueError):
                        analyze(placement_row(500, 1, **invalid) + SHUTDOWN, [500], placement_rays='1')
            for first, second in (({}, fields), (fields, {})):
                with self.assertRaises(ValueError):
                    analyze(placement_row(500, 1, **first) + placement_row(501, 1, **second) + SHUTDOWN,
                            [500, 501], placement_rays='1')
        for invalid in (dict(assets, asset_shader=1), dict(details, place_invalid=1),
                        dict(details, place_tail=1), dict(details, place_short_calls=2),
                        dict(details, place_dense_calls=2)):
            with self.subTest(fields=invalid), self.assertRaises(ValueError):
                analyze(placement_row(500, 1, 0, 1, **invalid) + SHUTDOWN, [500], placement_rays='1')


    def test_placement_modes_and_digest(self):
        for mode, rays, verified in [('0', 0, 0), ('1', 2, 0), ('verify', 2, 2)]:
            log = placement_row(500, rays, verified, 3) + placement_row(501, place_digest=0) + SHUTDOWN
            report = analyze(log, [500, 501], placement_rays=mode)
            self.assertEqual(report['by_tick']['500']['place_digest'], 2**64 - 1)
            self.assertEqual(report['by_tick']['501']['place_digest'], 0)
            self.assertEqual(report['by_tick']['500']['counts'], report['aggregate']['counts'])
            self.assertEqual(report['aggregate']['counts'], dict(place_attempts_calls=rays + 3,
                             place_bounds_calls=0, place_rays_calls=rays, place_verified_calls=verified,
                             place_fallback_calls=3))
            self.assertNotIn('place_digest', report['aggregate'])

    def test_placement_rejects_invalid_or_incomplete_receipts(self):
        for mode, rows in (
            ('verify', work_row(500)),
            ('verify', placement_row(500, fallback=1)),
            ('1', placement_row(500, fallback=1)),
            ('1', placement_row(500, 1, 1)),
            ('0', placement_row(500, 1)),
            ('0', placement_row(500, 0, 1)),
            ('verify', placement_row(500, 1, 1, place_attempts_calls=2)),
            ('verify', placement_row(500, 1, 1, place_digest=2**64)),
            ('verify', placement_row(500, 1, 1, place_digest_calls=0)),
            ('verify', placement_row(500, 1, 1, place_rays=1)),
            ('verify', placement_row(500, 1, 1).replace('place_fallback_calls=0 ', '')),
            ('verify', placement_row(500, 1, 1).replace('place_digest=', 'bogus=')),
            ('verify', placement_row(500, 1, 1) + 'Fork placement mismatch tick=999\n'),
            ('invalid', placement_row(500, 1, 1)),
        ):
            with self.subTest(mode=mode, rows=rows), self.assertRaises(ValueError):
                analyze(rows + SHUTDOWN, [500], placement_rays=mode)
        # A surplus on one wave cannot make up for a missed check on another.
        for rows in (placement_row(500, 2, 1) + placement_row(501, 1, 2),
                     placement_row(500, 2, 2, place_attempts_calls=1)
                     + placement_row(501, 1, 1, place_attempts_calls=2)):
            with self.assertRaises(ValueError):
                analyze(rows + SHUTDOWN, [500, 501], placement_rays='verify')

    def test_placement_cli(self):
        from test_battle_distribution import parse_args as battle_args

        self.assertIsNone(battle_args(['game', 'orders']).placement_rays)
        for mode in ('0', '1', 'verify'):
            self.assertEqual(parse_args(['run.log', '--placement-rays', mode]).placement_rays, mode)
            args = ['game', 'orders', '--placement-rays', mode]
            self.assertEqual(battle_args(args + ['--work-profile', '--stop', '808']).placement_rays, mode)
            for extra in ([], ['--work-profile', '--stop', '807']):
                with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                    battle_args(args + extra)

    def test_default_ticks_and_aggregate(self):
        report = analyze(default_wave_log())
        self.assertEqual(report['ticks'], list(DEFAULT_TICKS))
        self.assertEqual(list(report['by_tick']), ['126', '746', '777', '808'])
        t126 = report['by_tick']['126']
        self.assertEqual(t126['sync'], 126)
        self.assertEqual(set(t126['inclusive_ms']), set(TIMED_FIELDS))
        self.assertEqual(set(t126['calls']), set(TIMED_FIELDS))
        self.assertEqual(
            t126['counts'],
            dict(place_attempts_calls=120, place_bounds_calls=450),
        )
        self.assertAlmostEqual(t126['inclusive_ms']['scripts'], 950.0)
        self.assertAlmostEqual(t126['inclusive_ms']['spawn_place'], 45.25)
        self.assertEqual(t126['calls']['lua_spawn'], 36)
        agg = report['aggregate']
        self.assertEqual(agg['tick_count'], 4)
        self.assertAlmostEqual(agg['inclusive_ms']['lua_spawn'], 1352.0)
        self.assertAlmostEqual(agg['inclusive_ms']['spawn_place'], 335.25)
        self.assertEqual(agg['calls']['spawn_publish'], 1918)
        self.assertEqual(
            agg['counts'],
            dict(place_attempts_calls=6220, place_bounds_calls=37550),
        )

    def test_allows_global_exceeding_lua_without_nesting_assumption(self):
        # Global counters can exceed Lua counters (e.g. non-Lua spawns/IO) and
        # fast calls can record 0 ns with nonzero calls.
        log = (
            work_row(
                500,
                scripts=1_000_000, scripts_calls=1,
                lua_spawn=500_000, lua_spawn_calls=1,
                spawn_create=0, spawn_create_calls=2,
                spawn_assets=2_000_000, spawn_assets_calls=5,
                spawn_place=3_000_000, spawn_place_calls=4,
                construct=10_000_000, construct_calls=20,
                opens=25_000_000, opens_calls=50,
                reads=30_000_000, reads_calls=60,
                place_attempts_calls=1,
                place_bounds_calls=9,
            )
            + SHUTDOWN
        )
        report = analyze(log, ticks=[500])
        t500 = report['by_tick']['500']
        self.assertEqual(t500['inclusive_ms']['spawn_create'], 0.0)
        self.assertEqual(t500['calls']['spawn_create'], 2)
        self.assertAlmostEqual(t500['inclusive_ms']['construct'], 10.0)
        self.assertEqual(t500['counts']['place_bounds_calls'], 9)

    def test_cli_override_allows_zero_spawn_on_non_default_ticks(self):
        log = work_row(500) + work_row(501, opens=2_500_000, opens_calls=3) + SHUTDOWN
        args = parse_args(['run.log', '--ticks', '500', '501'])
        self.assertEqual(args.ticks, [500, 501])
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'run.log'
            path.write_text(log, encoding='utf-8')
            buf = io.StringIO()
            with redirect_stdout(buf):
                main([str(path), '--ticks', '500', '501'])
            parsed = json.loads(buf.getvalue())
            self.assertEqual(parsed['ticks'], [500, 501])
            self.assertEqual(parsed['by_tick']['500']['calls']['lua_spawn'], 0)
            self.assertAlmostEqual(parsed['aggregate']['inclusive_ms']['opens'], 2.5)

    def test_rejects_malformed_duplicate_absent_incomplete_and_shutdown(self):
        good = default_wave_log()
        bad_logs = [
            good.replace(SHUTDOWN, ''),
            good + SHUTDOWN,
            good + work_row(809),
            good + 'UNRESOLVED ORIGINAL\n',
            good + 'probe failed\n',
            good.replace('Fork work sync=777', 'Fork work sync=746'),
            work_row(746) + good,
            good.replace('Fork work sync=808 ', ''),
            'Fork work\n' + good,
            'Fork work sync=abc scripts=0\n' + good,
            good.replace('spawn_place=45250000', 'spawn_place=-1', 1),
            good.replace('spawn_place=45250000', 'spawn_place=4.5', 1),
            good.replace('spawn_place=45250000', 'spawn_place=nan', 1),
            good.replace('spawn_place=45250000', 'spawn_place=45250000 spawn_place=45250000', 1),
            good.replace('spawn_place=45250000', 'spawn_place=45250000 extra', 1),
            good.replace('spawn_place=45250000 ', '', 1),
            good.replace('spawn_place_calls=36 ', '', 1),
            good.replace('place_attempts=0 ', '', 1),
            good.replace('place_attempts_calls=120 ', '', 1),
            good.replace('place_bounds=0 ', '', 1),
            good.replace('place_bounds_calls=450 ', '', 1),
            good.replace('place_attempts=0', 'place_attempts=10', 1),
            good.replace('place_bounds=0', 'place_bounds=10', 1),
            good.replace('spawn_assets_calls=36', 'spawn_assets_calls=0', 1),
        ]
        for case in bad_logs:
            with self.subTest(case=case[:80]), self.assertRaises(ValueError):
                analyze(case)

        # Incomplete requested ticks on CLI override too.
        with self.assertRaises(ValueError):
            analyze(work_row(500) + SHUTDOWN, ticks=[500, 501])
        for bad_ticks in ([], [-1], [126, 126], [True]):
            with self.assertRaises(ValueError):
                analyze(good, ticks=bad_ticks)

    def test_default_aggregate_requires_tactical_spawn_and_placement_work(self):
        zero_all = ''.join(work_row(t) for t in DEFAULT_TICKS) + SHUTDOWN
        with self.assertRaises(ValueError):
            analyze(zero_all)

        # Populated on only one default tick still satisfies the default aggregate.
        one_wave = (
            work_row(
                126,
                lua_spawn=100, lua_spawn_calls=1,
                spawn_create=100, spawn_create_calls=1,
                spawn_assets=100, spawn_assets_calls=1,
                spawn_place=100, spawn_place_calls=1,
                spawn_publish=100, spawn_publish_calls=1,
                spawn_neighbors=100, spawn_neighbors_calls=1,
                construct=100, construct_calls=1,
                place_attempts_calls=1,
                place_bounds_calls=1,
            )
            + work_row(746)
            + work_row(777)
            + work_row(808)
            + SHUTDOWN
        )
        self.assertEqual(analyze(one_wave)['aggregate']['counts']['place_bounds_calls'], 1)

        # Zeroing any required tactical spawn or placement signal in aggregate fails.
        for key in (
            'lua_spawn',
            'spawn_create',
            'spawn_assets',
            'spawn_place',
            'spawn_publish',
            'spawn_neighbors',
            'construct',
        ):
            reduced = one_wave.replace(f'{key}=100 {key}_calls=1', f'{key}=0 {key}_calls=0', 1)
            with self.subTest(missing=key), self.assertRaises(ValueError):
                analyze(reduced)
        for key in ('place_attempts_calls', 'place_bounds_calls'):
            reduced = one_wave.replace(f'{key}=1', f'{key}=0', 1)
            with self.subTest(missing=key), self.assertRaises(ValueError):
                analyze(reduced)


if __name__ == '__main__':
    unittest.main()
