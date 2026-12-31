"""Summarize --work-profile spawn wave ticks from a hidden FoC run.log."""
import argparse
import json
import math
from pathlib import Path
import re

DEFAULT_TICKS = (126, 746, 777, 808)
TIMED_FIELDS = (
    'scripts',
    'lua_spawn',
    'spawn_create',
    'spawn_assets',
    'spawn_place',
    'spawn_team',
    'spawn_publish',
    'spawn_neighbors',
    'construct',
    'init_model',
    'init_behaviors',
    'init_script',
    'opens',
    'reads',
)
ASSET_TIMED_FIELDS = (
    'asset_model', 'asset_anims', 'asset_open', 'asset_read', 'asset_clone',
    'asset_material', 'asset_shader', 'asset_texture', 'asset_mesh', 'asset_upload',
)
RAY_DETAIL_FIELDS = ('place_short', 'place_dense', 'place_invalid', 'place_tail')
COUNT_ONLY_FIELDS = (
    'place_attempts',
    'place_bounds',
)
PLACEMENT_MODES = ('0', '1', 'verify')
RAY_FIELDS = ('place_rays', 'place_verified', 'place_fallback')
REQUIRED_FIELDS = tuple(
    field for name in TIMED_FIELDS + COUNT_ONLY_FIELDS for field in (name, f'{name}_calls')
)
DEFAULT_SPAWN_CALLS = (
    'lua_spawn',
    'spawn_create',
    'spawn_assets',
    'spawn_publish',
    'spawn_neighbors',
    'construct',
)
DEFAULT_PLACEMENT_TIMED_CALLS = ('spawn_place',)
DEFAULT_PLACEMENT_COUNTS = ('place_attempts_calls', 'place_bounds_calls')

SHUTDOWN_RE = re.compile(r'Development phase: tick_ms=[0-9]+ tid=[0-9]+ phase=ShutdownReturned')
SYNC_RE = re.compile(r'sync=([0-9]+)')
FIELD_RE = re.compile(r'([A-Za-z_][A-Za-z0-9_]*)=([0-9]+)')
FAILURE_MARKERS = ('UNRESOLVED', 'probe failed', 'Fork placement mismatch')


def _validate_ticks(ticks):
    selected = tuple(ticks)
    if not selected:
        raise ValueError('At least one tick must be requested')
    seen = set()
    for tick in selected:
        if not isinstance(tick, int) or isinstance(tick, bool) or tick < 0:
            raise ValueError(f'Invalid tick {tick!r}')
        if tick in seen:
            raise ValueError(f'Duplicate requested tick {tick}')
        seen.add(tick)
    return selected


def _parse_work_line(line):
    tokens = line.split()
    if len(tokens) < 3 or tokens[0] != 'Fork' or tokens[1] != 'work':
        raise ValueError(f'Malformed work profile line: {line}')
    sync_match = SYNC_RE.fullmatch(tokens[2])
    if not sync_match:
        raise ValueError(f'Malformed work profile sync: {line}')
    sync = int(sync_match[1])
    row = {}
    for token in tokens[2:]:
        match = FIELD_RE.fullmatch(token)
        if not match:
            raise ValueError(f'Malformed work profile field {token!r} at tick {sync}')
        key, raw_value = match.groups()
        if key in row:
            raise ValueError(f'Duplicate work profile field {key} at tick {sync}')
        row[key] = int(raw_value)
    return sync, row


def _ns_to_ms(ns, label):
    ms = ns / 1e6
    if not math.isfinite(ms):
        raise ValueError(f'Non-finite duration for {label}')
    return ms


def analyze(log, ticks=DEFAULT_TICKS, *, require_spawn_work=None, placement_rays=None):
    if placement_rays is not None and placement_rays not in PLACEMENT_MODES:
        raise ValueError(f'Invalid placement ray mode {placement_rays!r}')
    selected = _validate_ticks(ticks)
    wanted = set(selected)
    if require_spawn_work is None:
        require_spawn_work = wanted == set(DEFAULT_TICKS)

    rows = {}
    prev_sync = None
    shutdowns = 0
    for line in log.splitlines():
        for marker in FAILURE_MARKERS:
            if marker in line:
                raise ValueError(f'Run log contains failure marker {marker!r}')
        if SHUTDOWN_RE.fullmatch(line):
            shutdowns += 1
            if shutdowns > 1:
                raise ValueError('Duplicate clean shutdown marker')
            continue
        if line == 'Fork work' or line.startswith('Fork work '):
            if shutdowns:
                raise ValueError('Work profile row appeared after clean shutdown')
            sync, row = _parse_work_line(line)
            if prev_sync is not None and sync <= prev_sync:
                raise ValueError(f'Duplicate or out-of-order work profile tick {sync}')
            prev_sync = sync
            if sync in wanted:
                rows[sync] = row

    if shutdowns != 1:
        raise ValueError('Missing clean shutdown marker')
    missing_ticks = [tick for tick in selected if tick not in rows]
    if missing_ticks:
        raise ValueError(f'Incomplete requested ticks: {missing_ticks}')

    # A single duration or call count opts the entire selected window into
    # its group. Historical traces omit whole groups, never individual keys.
    def present(names):
        return any(name in row or f'{name}_calls' in row for row in rows.values() for name in names)

    assets = ASSET_TIMED_FIELDS if present(ASSET_TIMED_FIELDS) else ()
    details = RAY_DETAIL_FIELDS if placement_rays is not None and present(RAY_DETAIL_FIELDS) else ()
    rays_required = RAY_FIELDS if placement_rays is not None else ()
    timed = TIMED_FIELDS + assets
    counts = COUNT_ONLY_FIELDS + rays_required + details
    required = REQUIRED_FIELDS + tuple(
        key for name in assets + rays_required + details for key in (name, f'{name}_calls')
    )
    if placement_rays is not None:
        required += ('place_digest',)

    by_tick = {}
    agg_ns = dict.fromkeys(timed, 0)
    agg_calls = dict.fromkeys(timed, 0)
    agg_counts = {f'{name}_calls': 0 for name in counts}

    for tick in selected:
        row = rows[tick]
        absent = [field for field in required if field not in row]
        if absent:
            raise ValueError(f'Absent required fields {absent} at tick {tick}')
        for name in counts:
            if row[name] != 0:
                raise ValueError(f'Unexpected nonzero duration for count-only {name} at tick {tick}')
        for name in timed:
            if row[name] > 0 and row[f'{name}_calls'] == 0:
                raise ValueError(f'Nonzero duration with zero calls for {name} at tick {tick}')

        tick_ms = {name: _ns_to_ms(row[name], f'{name}@{tick}') for name in timed}
        tick_calls = {name: row[f'{name}_calls'] for name in timed}
        tick_counts = {f'{name}_calls': row[f'{name}_calls'] for name in counts}
        by_tick[str(tick)] = dict(
            sync=tick,
            inclusive_ms=tick_ms,
            calls=tick_calls,
            counts=tick_counts,
        )
        if placement_rays is not None:
            if row['place_digest'] >= 2**64 or 'place_digest_calls' in row:
                raise ValueError(f'Invalid placement digest at tick {tick}')
            rays = row['place_rays_calls']
            if rays + row['place_fallback_calls'] != row['place_attempts_calls']:
                raise ValueError(f'Unaccounted placement attempts at tick {tick}')
            if row['place_verified_calls'] != (rays if placement_rays == 'verify' else 0):
                raise ValueError(f'Incorrect placement verification count at tick {tick}')
            if placement_rays == '0' and rays:
                raise ValueError(f'Unexpected placement rays at tick {tick}')
            if details:
                if row['place_short_calls'] > rays:
                    raise ValueError(f'Short-ring hits exceed successful placement rays at tick {tick}')
                if row['place_dense_calls'] > row['place_fallback_calls']:
                    raise ValueError(f'Dense queries exceed placement fallbacks at tick {tick}')
            by_tick[str(tick)]['place_digest'] = row['place_digest']
        for name in timed:
            agg_ns[name] += row[name]
            agg_calls[name] += row[f'{name}_calls']
        for key, value in tick_counts.items():
            agg_counts[key] += value

    if placement_rays in ('1', 'verify') and not agg_counts['place_rays_calls']:
        raise ValueError('No placement rays in requested ticks')

    aggregate = dict(
        tick_count=len(selected),
        inclusive_ms={name: _ns_to_ms(agg_ns[name], f'aggregate.{name}') for name in timed},
        calls=agg_calls,
        counts=agg_counts,
    )

    if require_spawn_work:
        missing_spawn = [name for name in DEFAULT_SPAWN_CALLS if aggregate['calls'][name] <= 0]
        if missing_spawn:
            raise ValueError(f'Missing tactical spawn work in default aggregate: {missing_spawn}')
        missing_placement = (
            [name for name in DEFAULT_PLACEMENT_TIMED_CALLS if aggregate['calls'][name] <= 0]
            + [key for key in DEFAULT_PLACEMENT_COUNTS if aggregate['counts'][key] <= 0]
        )
        if missing_placement:
            raise ValueError(f'Missing placement work in default aggregate: {missing_placement}')

    return dict(
        ticks=list(selected),
        note=(
            'Inclusive milliseconds per counter. Counters overlap and global counters '
            'include non-Lua work; do not sum across counters or assume nesting.'
        ),
        by_tick=by_tick,
        aggregate=aggregate,
    )


def parse_args(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path, help='Path to --work-profile run.log')
    parser.add_argument(
        '--ticks',
        type=int,
        nargs='+',
        default=list(DEFAULT_TICKS),
        help='Simulation sync ticks to extract (default: 126 746 777 808)',
    )
    parser.add_argument('--placement-rays', choices=PLACEMENT_MODES,
                        help='Check per-wave placement counts and report exact placement digests')
    return parser.parse_args(argv)


def main(argv=None):
    args = parse_args(argv)
    report = analyze(args.log.read_text(errors='replace'), args.ticks, placement_rays=args.placement_rays)
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
