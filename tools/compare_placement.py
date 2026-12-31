"""Compare reference scalar and candidate placement-ray FoC --work-profile logs."""
import argparse
import json
import sys
from pathlib import Path

import analyze_spawn_waves as asw

DEFAULT_STOP, WAVE_TICKS = 1350, asw.DEFAULT_TICKS
U32_MAX, I64_MAX, U64_MAX = (1 << 32) - 1, (1 << 63) - 1, (1 << 64) - 1
DIGEST_FIELDS = ('place_digest', 'aim_digest')
COUNT_ONLY_FIELDS = ('place_attempts', 'place_bounds', 'place_rays', 'place_verified', 'place_fallback', 'reaches', 'candidates_seen')
TIMED_FIELDS = ('lua_spawn', 'spawn_place', 'spatial', 'searches', 'reachtest')
EXACT_EQUAL_FIELDS = ('place_digest', 'place_attempts_calls', 'place_bounds_calls', 'spawn_place_calls', 'lua_spawn_calls',
                      'aim_digest', 'reaches_calls', 'candidates_seen_calls', 'spatial_calls', 'searches_calls', 'reachtest_calls')
REQUIRED_FIELDS = DIGEST_FIELDS + tuple(k for n in COUNT_ONLY_FIELDS + TIMED_FIELDS for k in (n, f'{n}_calls'))

def _validate_row(row, loc):
    missing = [f for f in REQUIRED_FIELDS if f not in row]
    if row['sync'] > U32_MAX or missing:
        raise ValueError(f'{loc}: ' + (f'missing {missing}' if missing else 'sync exceeds u32'))
    if bad := (next((f for f in DIGEST_FIELDS if f'{f}_calls' in row or row[f] > U64_MAX), None)
               or next((n for n in COUNT_ONLY_FIELDS if row[n] != 0 or row[f'{n}_calls'] > U32_MAX), None)
               or next((n for n in TIMED_FIELDS if row[n] > I64_MAX or row[f'{n}_calls'] > U32_MAX or (row[n] > 0 and row[f'{n}_calls'] == 0)), None)):
        raise ValueError(f'{loc}: invalid field {bad}')
    rays, fb, att = row['place_rays_calls'], row['place_fallback_calls'], row['place_attempts_calls']
    if rays + fb != att:
        raise ValueError(f'{loc}: rays+fallback ({rays}+{fb}) != attempts ({att})')

def parse_log(text, *, label, stop=DEFAULT_STOP):
    if isinstance(stop, bool) or not isinstance(stop, int) or stop < 1:
        raise ValueError(f'Invalid --stop {stop!r}; expected integer >= 1')
    rows, prev, expected, shutdowns = [], None, None, 0
    for line_no, line in enumerate(text.splitlines(), 1):
        if bad_marker := next((m for m in asw.FAILURE_MARKERS if m in line), None):
            raise ValueError(f'{label}:{line_no}: failure marker {bad_marker!r}')
        if asw.SHUTDOWN_RE.fullmatch(line):
            if shutdowns:
                raise ValueError(f'{label}:{line_no}: duplicate clean shutdown marker')
            shutdowns = 1
        elif line == 'Fork work' or line.startswith(('Fork work ', 'Fork work\t')):
            if shutdowns:
                raise ValueError(f'{label}:{line_no}: Fork work row after clean shutdown')
            try:
                sync, row = asw._parse_work_line(line)
            except ValueError as exc:
                raise ValueError(f'{label}:{line_no}: {exc}') from None
            _validate_row(row, f'{label}:{line_no} sync={sync}')
            if expected is None:
                if sync not in (0, 1):
                    raise ValueError(f'{label}:{line_no}: expected first sync 0 or 1, got {sync}')
                expected = sync
            elif sync <= prev:
                raise ValueError(f'{label}:{line_no}: duplicate or out-of-order sync {sync} after {prev}')
            if expected <= stop:
                if sync != expected:
                    raise ValueError(f'{label}:{line_no}: missing sync {expected} before {sync}')
                rows.append(row)
                expected += 1
            prev = sync
    if shutdowns != 1 or expected is None or expected <= stop:
        reason = 'missing clean shutdown marker' if shutdowns != 1 else ('no Fork work rows' if expected is None else f'incomplete syncs through stop={stop} (ended at {expected - 1})')
        raise ValueError(f'{label}: {reason}')
    return rows

def _block(refs, cands, tag, include_digests):
    pct = lambda n, d: round((n / d) * 100.0, 2) if d > 0 else None
    timing = {}
    for k in ('spawn_place', 'lua_spawn'):
        r, c = sum(x[k] for x in refs), sum(x[k] for x in cands)
        timing[f'{k}_ms'] = dict(ref=asw._ns_to_ms(r, f'ref.{k}@{tag}'), cand=asw._ns_to_ms(c, f'cand.{k}@{tag}'),
                                 delta=asw._ns_to_ms(c - r, f'delta.{k}@{tag}'), ratio_pct=pct(c, r))
    att, rays, fb, ver = (sum(c[k] for c in cands) for k in ('place_attempts_calls', 'place_rays_calls', 'place_fallback_calls', 'place_verified_calls'))
    fields = EXACT_EQUAL_FIELDS if include_digests else [f for f in EXACT_EQUAL_FIELDS if f not in DIGEST_FIELDS]
    return dict(timing=timing, rays=dict(attempts=att, rays=rays, fallback=fb, verified=ver, rays_pct=pct(rays, att)),
                counters={f: sum(c[f] for c in cands) for f in fields})

def compare_logs(reference_text, candidate_text, *, stop=DEFAULT_STOP, verify=False):
    if isinstance(stop, bool) or not isinstance(stop, int) or stop < max(WAVE_TICKS):
        raise ValueError(f'Invalid --stop {stop!r}; expected integer >= {max(WAVE_TICKS)}')
    ref_rows, cand_rows = parse_log(reference_text, label='reference', stop=stop), parse_log(candidate_text, label='candidate', stop=stop)
    if ref_rows[0]['sync'] != cand_rows[0]['sync']:
        raise ValueError(f'sync 0: present in {"reference" if ref_rows[0]["sync"] == 0 else "candidate"} only')
    cand_ray_rows = 0
    for ref, cand in zip(ref_rows, cand_rows):
        sync, rays, ver = ref['sync'], cand['place_rays_calls'], cand['place_verified_calls']
        if ref['place_rays_calls'] or ref['place_verified_calls']:
            raise ValueError(f'sync {sync}: reference not scalar (rays={ref["place_rays_calls"]}, verified={ref["place_verified_calls"]})')
        if ver != (rays if verify else 0):
            raise ValueError(f'sync {sync}: candidate place_verified_calls={ver} != expected {rays if verify else 0}')
        cand_ray_rows += rays > 0
        if bad := next((f for f in EXACT_EQUAL_FIELDS if ref[f] != cand[f]), None):
            raise ValueError(f'sync {sync}: {bad} mismatch (ref={ref[bad]}, cand={cand[bad]})')
    if not cand_ray_rows:
        raise ValueError(f'candidate: no positive place_rays_calls through stop={stop}')
    offset = ref_rows[0]['sync']
    waves = {str(t): _block([ref_rows[t - offset]], [cand_rows[t - offset]], t, True) for t in WAVE_TICKS}
    totals = _block([ref_rows[t - offset] for t in WAVE_TICKS], [cand_rows[t - offset] for t in WAVE_TICKS], 'totals', False)
    return dict(stop=stop, verify=verify, first_sync=offset, last_sync=stop, compared_rows=len(ref_rows),
                cand_ray_rows=cand_ray_rows, waves=waves, totals=totals)

def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('reference', type=Path)
    p.add_argument('candidate', type=Path)
    p.add_argument('--stop', type=int, default=DEFAULT_STOP)
    p.add_argument('--verify', action='store_true')
    args = p.parse_args(argv)
    try:
        out = compare_logs(args.reference.read_text(encoding='utf-8', errors='replace'),
                           args.candidate.read_text(encoding='utf-8', errors='replace'), stop=args.stop, verify=args.verify)
    except (OSError, ValueError) as exc:
        print(f'ERROR: {exc}', file=sys.stderr)
        return 1
    print(json.dumps(out, indent=2))
    return 0

if __name__ == '__main__': raise SystemExit(main())
