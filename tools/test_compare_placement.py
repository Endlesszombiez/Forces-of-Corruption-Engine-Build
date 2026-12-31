"""Offline unit tests for tools/compare_placement.py."""
from contextlib import redirect_stderr, redirect_stdout
import io
import json
from pathlib import Path
import tempfile
import unittest

import compare_placement as cp

SHUTDOWN = 'Development phase: tick_ms=64935203 tid=19180 phase=ShutdownReturned\n'
FNV_INIT = 14695981039346656037
WAVE_SPECS = {
    126: dict(
        spawn_place=45_000_000, spawn_place_calls=36, lua_spawn=900_000_000, lua_spawn_calls=36,
        place_attempts_calls=120, place_bounds_calls=450, place_digest=111, aim_digest=101,
        reaches_calls=2, candidates_seen_calls=10, spatial=500_000, spatial_calls=4,
        searches=300_000, searches_calls=3, reachtest=100_000, reachtest_calls=2,
    ),
    746: dict(
        spawn_place=180_000_000, spawn_place_calls=950, lua_spawn=264_000_000, lua_spawn_calls=51,
        place_attempts_calls=3100, place_bounds_calls=18200, place_digest=222, aim_digest=202,
        reaches_calls=5, candidates_seen_calls=25, spatial=1_000_000, spatial_calls=8,
        searches=600_000, searches_calls=6, reachtest=200_000, reachtest_calls=5,
    ),
    777: dict(
        spawn_place=60_000_000, spawn_place_calls=575, lua_spawn=104_000_000, lua_spawn_calls=29,
        place_attempts_calls=1900, place_bounds_calls=11400, place_digest=333, aim_digest=303,
        reaches_calls=3, candidates_seen_calls=15, spatial=700_000, spatial_calls=5,
        searches=400_000, searches_calls=4, reachtest=150_000, reachtest_calls=3,
    ),
    808: dict(
        spawn_place=50_000_000, spawn_place_calls=357, lua_spawn=84_000_000, lua_spawn_calls=10,
        place_attempts_calls=1100, place_bounds_calls=7500, place_digest=444, aim_digest=404,
        reaches_calls=4, candidates_seen_calls=20, spatial=800_000, spatial_calls=6,
        searches=500_000, searches_calls=5, reachtest=120_000, reachtest_calls=4,
    ),
}
CAND_WAVE_RAYS = {126: 90, 746: 2790, 777: 1520, 808: 880}


def make_row(sync, **overrides):
    fields = {}
    for name in cp.TIMED_FIELDS:
        fields[name] = 0
        fields[f'{name}_calls'] = 0
    for name in cp.COUNT_ONLY_FIELDS:
        fields[name] = 0
        fields[f'{name}_calls'] = 0
    fields['aim_digest'] = FNV_INIT
    fields['place_digest'] = FNV_INIT
    fields.update(overrides)
    body = ' '.join(f'{k}={v}' for k, v in fields.items())
    return f'Fork work sync={sync} {body}\n'


def make_log(*, start=1, end=1350, candidate=False, verify=False, row_overrides=None, extra_fields=None,
             prefix='Fork worker join serial=1 generation=1 reason=quit wait=10\nFork draw work sync=1 scene=10 scene_calls=1\n',
             suffix=SHUTDOWN):
    row_overrides = row_overrides or {}
    extra_fields = extra_fields or {}
    lines = [prefix] if prefix else []
    for sync in range(start, end + 1):
        spec = dict(WAVE_SPECS.get(sync, {}))
        att = spec.get('place_attempts_calls', 0)
        if candidate and sync in CAND_WAVE_RAYS:
            rays = CAND_WAVE_RAYS[sync]
            saved = spec['spawn_place'] // 2
            spec['spawn_place'] -= saved
            spec['lua_spawn'] -= saved
            spec['place_rays_calls'] = rays
            spec['place_fallback_calls'] = att - rays
            spec['place_verified_calls'] = rays if verify else 0
        else:
            spec['place_rays_calls'] = 0
            spec['place_fallback_calls'] = att
            spec['place_verified_calls'] = 0
        spec.update(extra_fields)
        if sync in row_overrides:
            spec.update(row_overrides[sync])
        lines.append(make_row(sync, **spec))
    if suffix:
        lines.append(suffix)
    return ''.join(lines)


class ComparePlacementTests(unittest.TestCase):
    def test_default_stop_1350_and_four_wave_summary(self):
        ref = make_log(end=1351)
        cand = make_log(end=1351, candidate=True)
        out = cp.compare_logs(ref, cand)
        self.assertEqual(out['stop'], 1350)
        self.assertFalse(out['verify'])
        self.assertEqual(out['first_sync'], 1)
        self.assertEqual(out['last_sync'], 1350)
        self.assertEqual(out['compared_rows'], 1350)
        self.assertEqual(out['cand_ray_rows'], 4)
        self.assertEqual(list(out['waves']), ['126', '746', '777', '808'])

        w126 = out['waves']['126']
        self.assertEqual(w126['timing']['spawn_place_ms'], dict(ref=45.0, cand=22.5, delta=-22.5, ratio_pct=50.0))
        self.assertEqual(w126['timing']['lua_spawn_ms'], dict(ref=900.0, cand=877.5, delta=-22.5, ratio_pct=97.5))
        self.assertEqual(w126['rays'], dict(attempts=120, rays=90, fallback=30, verified=0, rays_pct=75.0))
        self.assertEqual(w126['counters']['place_digest'], 111)
        self.assertEqual(w126['counters']['aim_digest'], 101)
        self.assertEqual(w126['counters']['reachtest_calls'], 2)

        tot = out['totals']
        self.assertEqual(tot['timing']['spawn_place_ms'], dict(ref=335.0, cand=167.5, delta=-167.5, ratio_pct=50.0))
        self.assertEqual(tot['timing']['lua_spawn_ms'], dict(ref=1352.0, cand=1184.5, delta=-167.5, ratio_pct=87.61))
        self.assertEqual(tot['rays'], dict(attempts=6220, rays=5280, fallback=940, verified=0, rays_pct=84.89))
        self.assertNotIn('place_digest', tot['counters'])
        self.assertNotIn('aim_digest', tot['counters'])
        self.assertEqual(tot['counters'], dict(
            place_attempts_calls=6220, place_bounds_calls=37550, spawn_place_calls=1918, lua_spawn_calls=126,
            reaches_calls=14, candidates_seen_calls=70, spatial_calls=23, searches_calls=18, reachtest_calls=14,
        ))

    def test_verify_mode_and_sync_zero_support(self):
        ref = make_log(start=0, end=808)
        cand = make_log(start=0, end=808, candidate=True, verify=True)
        out = cp.compare_logs(ref, cand, stop=808, verify=True)
        self.assertTrue(out['verify'])
        self.assertEqual(out['first_sync'], 0)
        self.assertEqual(out['compared_rows'], 809)
        self.assertEqual(out['waves']['746']['rays']['verified'], 2790)
        self.assertEqual(out['totals']['rays']['verified'], 5280)

        # Mismatch on sync 0 is caught.
        bad_cand = make_log(start=0, end=808, candidate=True, verify=True, row_overrides={0: dict(aim_digest=9)})
        with self.assertRaisesRegex(ValueError, r'sync 0: aim_digest mismatch'):
            cp.compare_logs(ref, bad_cand, stop=808, verify=True)

        # Only one log having sync 0 is rejected.
        with self.assertRaisesRegex(ValueError, r'sync 0: present in reference only'):
            cp.compare_logs(ref, make_log(start=1, end=808, candidate=True, verify=True), stop=808, verify=True)
        with self.assertRaisesRegex(ValueError, r'sync 0: present in candidate only'):
            cp.compare_logs(make_log(start=1, end=808), cand, stop=808, verify=True)

    def test_handles_additional_unrelated_fields_and_zero_ns_nonzero_calls(self):
        ref = make_log(end=808, extra_fields=dict(new_metric=11, new_metric_calls=2, ref_only_extra=5),
                       row_overrides={50: dict(spatial=0, spatial_calls=3)})
        cand = make_log(end=808, candidate=True, extra_fields=dict(new_metric=999, new_metric_calls=7, cand_only_extra=8),
                        row_overrides={50: dict(spatial=0, spatial_calls=3)})
        out = cp.compare_logs(ref, cand, stop=808)
        self.assertEqual(out['compared_rows'], 808)

        # Malformed or duplicate extra field is still rejected by analyze_spawn_waves parser.
        bad = cand.replace('cand_only_extra=8', 'cand_only_extra=-1', 1)
        with self.assertRaisesRegex(ValueError, r'candidate:'):
            cp.compare_logs(ref, bad, stop=808)
        dup = cand.replace('cand_only_extra=8', 'cand_only_extra=8 cand_only_extra=8', 1)
        with self.assertRaisesRegex(ValueError, r'Duplicate work profile field'):
            cp.compare_logs(ref, dup, stop=808)

    def test_sync_coverage_shutdown_and_failure_markers(self):
        ref = make_log(end=808)
        cand = make_log(end=808, candidate=True)

        for bad_stop in (0, -1, True, 807):
            with self.subTest(stop=bad_stop), self.assertRaises(ValueError):
                cp.compare_logs(ref, cand, stop=bad_stop)

        # Missing shutdown, duplicate shutdown, Fork work after shutdown.
        with self.assertRaisesRegex(ValueError, r'missing clean shutdown'):
            cp.compare_logs(make_log(end=808, suffix=''), cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'duplicate clean shutdown'):
            cp.compare_logs(ref + SHUTDOWN, cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'after clean shutdown'):
            cp.compare_logs(ref + make_row(809), cand, stop=808)

        # All failure markers.
        for marker in ('UNRESOLVED', 'probe failed', 'Fork placement mismatch'):
            with self.subTest(marker=marker), self.assertRaisesRegex(ValueError, r'failure marker'):
                cp.compare_logs(ref, cand + f'log line {marker} detail\n', stop=808)

        # Gap, early end, late start, duplicate, out-of-order, empty.
        gap = ref.replace(make_row(500), '', 1)
        with self.assertRaisesRegex(ValueError, r'missing sync 500 before 501'):
            cp.compare_logs(gap, cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'incomplete syncs through stop=808 \(ended at 807\)'):
            cp.compare_logs(make_log(end=807), cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'expected first sync 0 or 1, got 2'):
            cp.compare_logs(make_log(start=2, end=808), cand, stop=808)
        dup_sync = ref.replace(make_row(100), make_row(100) + make_row(100), 1)
        with self.assertRaisesRegex(ValueError, r'duplicate or out-of-order sync 100'):
            cp.compare_logs(dup_sync, cand, stop=808)
        swapped = ref.replace(make_row(100) + make_row(101), make_row(101) + make_row(100), 1)
        with self.assertRaisesRegex(ValueError, r'missing sync 100 before 101'):
            cp.compare_logs(swapped, cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'no Fork work rows'):
            cp.compare_logs(SHUTDOWN, cand, stop=808)
        # Duplicate after stop is also rejected.
        dup_after = make_log(end=809)
        dup_after = dup_after.replace(make_row(809), make_row(809) + make_row(809), 1)
        with self.assertRaisesRegex(ValueError, r'duplicate or out-of-order sync 809'):
            cp.compare_logs(dup_after, cand, stop=808)

    def test_strict_fields_and_accounting(self):
        ref = make_log(end=808)
        cand = make_log(end=808, candidate=True)

        # Malformed Fork work lines.
        for bad_line in ('Fork work\n', 'Fork work\tsync=1\n', 'Fork work sync=abc\n'):
            with self.subTest(bad_line=bad_line), self.assertRaises(ValueError):
                cp.compare_logs(bad_line + ref, cand, stop=808)

        # Missing required field.
        with self.assertRaisesRegex(ValueError, r'missing'):
            cp.compare_logs(ref.replace('reachtest_calls=0 ', '', 1), cand, stop=808)

        # Forbidden *_digest_calls and u64 overflow.
        for override in (dict(place_digest_calls=0), dict(aim_digest_calls=0),
                         dict(place_digest=1 << 64), dict(aim_digest=1 << 64)):
            with self.subTest(override=override), self.assertRaisesRegex(ValueError, r'invalid field'):
                cp.compare_logs(make_log(end=808, row_overrides={10: override}), cand, stop=808)

        # Count-only nonzero ns or u32 overflow.
        for field in cp.COUNT_ONLY_FIELDS:
            with self.subTest(count_only=field), self.assertRaisesRegex(ValueError, rf'invalid field {field}'):
                cp.compare_logs(make_log(end=808, row_overrides={10: {field: 1}}), cand, stop=808)

        # Timed nonzero ns with zero calls or i64/u32 overflow.
        for field in cp.TIMED_FIELDS:
            with self.subTest(timed=field), self.assertRaisesRegex(ValueError, rf'invalid field {field}'):
                cp.compare_logs(make_log(end=808, row_overrides={10: {field: 50, f'{field}_calls': 0}}), cand, stop=808)
        with self.assertRaisesRegex(ValueError, r'invalid field spawn_place'):
            cp.compare_logs(make_log(end=808, row_overrides={10: dict(spawn_place=1 << 63, spawn_place_calls=1)}), cand, stop=808)

        # rays + fallback != attempts.
        bad_acct = make_log(end=808, candidate=True, row_overrides={126: dict(place_fallback_calls=29)})
        with self.assertRaisesRegex(ValueError, r'rays\+fallback'):
            cp.compare_logs(ref, bad_acct, stop=808)

        # Ref scalar violations.
        bad_ref_rays = make_log(end=808, row_overrides={126: dict(place_rays_calls=1, place_fallback_calls=119)})
        with self.assertRaisesRegex(ValueError, r'sync 126: reference not scalar'):
            cp.compare_logs(bad_ref_rays, cand, stop=808)
        bad_ref_ver = make_log(end=808, row_overrides={126: dict(place_verified_calls=1)})
        with self.assertRaisesRegex(ValueError, r'sync 126: reference not scalar'):
            cp.compare_logs(bad_ref_ver, cand, stop=808)

        # Candidate mode verification violations and zero-ray candidate.
        with self.assertRaisesRegex(ValueError, r'sync 126: candidate place_verified_calls=90 != expected 0'):
            cp.compare_logs(ref, make_log(end=808, candidate=True, verify=True), stop=808, verify=False)
        with self.assertRaisesRegex(ValueError, r'sync 126: candidate place_verified_calls=0 != expected 90'):
            cp.compare_logs(ref, cand, stop=808, verify=True)
        with self.assertRaisesRegex(ValueError, r'no positive place_rays_calls'):
            cp.compare_logs(ref, make_log(end=808, candidate=False), stop=808)

    def test_exact_equality_all_fields_and_first_difference(self):
        ref = make_log(end=808)
        for field in cp.EXACT_EQUAL_FIELDS:
            override = {field: WAVE_SPECS[746][field] + 1}
            if field == 'place_attempts_calls':
                override['place_fallback_calls'] = (WAVE_SPECS[746]['place_attempts_calls'] + 1) - CAND_WAVE_RAYS[746]
            cand = make_log(end=808, candidate=True, row_overrides={746: override})
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, rf'sync 746: {field} mismatch'):
                cp.compare_logs(ref, cand, stop=808)

        # Reports first differing sync when multiple syncs diverge.
        cand_two = make_log(end=808, candidate=True, row_overrides={
            200: dict(aim_digest=999),
            746: dict(place_digest=888),
        })
        with self.assertRaisesRegex(ValueError, r'sync 200: aim_digest mismatch'):
            cp.compare_logs(ref, cand_two, stop=808)

    def test_cli_json_output_and_error_exit(self):
        with tempfile.TemporaryDirectory() as tmp:
            ref_path, cand_path = Path(tmp) / 'ref.log', Path(tmp) / 'cand.log'
            ref_path.write_text(make_log(end=808), encoding='utf-8')
            cand_path.write_text(make_log(end=808, candidate=True, verify=True), encoding='utf-8')
            out_buf, err_buf = io.StringIO(), io.StringIO()
            with redirect_stdout(out_buf), redirect_stderr(err_buf):
                code = cp.main([str(ref_path), str(cand_path), '--stop', '808', '--verify'])
            self.assertEqual(code, 0)
            self.assertEqual(err_buf.getvalue(), '')
            parsed = json.loads(out_buf.getvalue())
            self.assertEqual(parsed['stop'], 808)
            self.assertTrue(parsed['verify'])
            self.assertEqual(parsed['totals']['rays']['verified'], 5280)

            out_buf, err_buf = io.StringIO(), io.StringIO()
            with redirect_stdout(out_buf), redirect_stderr(err_buf):
                code = cp.main([str(ref_path), str(cand_path), '--stop', '808'])
            self.assertEqual(code, 1)
            self.assertIn('ERROR: sync 126: candidate place_verified_calls=90 != expected 0', err_buf.getvalue())


if __name__ == '__main__':
    unittest.main()
