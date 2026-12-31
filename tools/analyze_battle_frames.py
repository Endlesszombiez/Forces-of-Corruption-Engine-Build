"""Summarize one continuous sync interval of a hidden FoC frame probe."""
import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import re
from statistics import fmean, median


def impact_summary(path, stop):
    """Count direct damage through the exact update boundary, before shutdown."""
    # Unlike the rate-limited verbose scoring messages, each damage event
    # is written directly, before the frame's AI/RNG boundary record.
    digest = hashlib.sha256()
    count = crossings = sync = 0
    started = False
    with path.open('rb') as stream:
        for line in stream:
            if line.startswith(b'Fork campaign begin:'):
                if started:
                    raise ValueError('Overlapping campaigns')
                started = True
            if not started:
                continue
            if line.startswith(b'AI trace frame='):
                sync += 1
                if not re.fullmatch(rb'AI trace frame=%d rng=\d+\r?\n' % sync, line):
                    raise ValueError(f'Incomplete trace at step {sync}')
                if sync == stop and count:
                    return dict(count=count, hp_crossings=crossings, sha256=digest.hexdigest())
                if sync >= stop:
                    break
            elif line.startswith(b'Combat impact:'):
                match = re.fullmatch(rb'Combat impact: frame=\d+ attacker=-?\d+ owner=-?\d+ '
                                     rb'unit=\S+ hp=([^,\s]+),(\S+) shield=\S+,\S+ hardpoint=\S+,\S+\r?\n', line)
                if not match:
                    raise ValueError(f'Malformed damage record after step {sync}')
                count += 1
                crossings += int(float(match[1]) > 0 >= float(match[2]))
                digest.update(line)
    raise ValueError(f'Missing impacts or AI trace boundary at step {stop}')


def distribution(ns):
    if not ns:
        return None
    ms = sorted(t / 1e6 for t in ns)
    return dict(n=len(ms), mean=fmean(ms), median=median(ms), worst=ms[-1], **{
        f'p{p}': ms[math.ceil(p * len(ms) / 100) - 1] for p in (50, 95, 99, 99.9)
    })


def tails(gaps):
    """Reciprocal of the mean duration of the slowest ceil(n * fraction) intervals."""
    ordered = sorted(gaps, reverse=True)
    result = {}
    for key, fraction in [('low_1', .01), ('low_0_1', .001)]:
        n = math.ceil(len(gaps)*fraction)
        result[key] = dict(fps=1e9/fmean(ordered[:n]), intervals=n)
    return result


def worker_intervals(frames, replays, ticks):
    """Separate ACQ recording from deferred replay and the next mode update.

    Every time here is elapsed, not thread CPU. The replay, next mode step
    and post-publication interval overlap. Only the three stages from ACQ
    start to queue, queue to Present entry and Present itself partition
    the display interval. The post-publication stage includes any readback.
    """
    spans = []
    ids = Counter(f['id'] for f in frames)
    for f in frames:
        r = replays.get(f['id'])
        if not r or ids[f['id']] != 1:
            continue
        before = f['at'] - f['present']
        begin = before - f['draw']
        queued = r['queued']
        if (f['status'] or r['status'] or r['errors'] or r['sync'] != f['sync']
                or not r['producer'] or not r['consumer'] or r['producer'] == r['consumer']
                or not 0 < begin <= queued <= r['start'] <= r['end'] <= before <= f['at']):
            continue
        tick = ticks.get(r['sync'] + 1)
        mode = overlap = None
        if tick and queued <= tick['start'] <= tick['end']:
            mode = max(0, min(before, tick['end']) - tick['start'])
            overlap = max(0, min(r['end'], tick['end']) - max(r['start'], tick['start']))
        spans.append(dict(capture=queued-begin, post_publication=before-queued, present=f['present'],
                          queue=r['start']-queued, replay=r['end']-r['start'], wait=r['wait'],
                          mode_inside_display=mode, replay_during_mode=overlap))
    return dict(displays=len(frames), measured=len(spans), excluded=len(frames)-len(spans),
                without_next_interval=sum(s['mode_inside_display'] is None for s in spans),
                with_next_mode=sum(bool(s['mode_inside_display']) for s in spans),
                overlapping=sum(bool(s['replay_during_mode']) for s in spans),
                elapsed_ms={k: distribution([s[k] for s in spans if s[k] is not None])
                            for k in spans[0]} if spans else {})


def interval_work(frames, steps):
    """Account for work between Present returns on a single owner thread."""
    first, last = frames[0]['sync'], frames[-1]['sync']
    # A frame may repeat one sync or encompass several updates. The first
    # frame's update finished before the timed interval and must be excluded.
    if last <= first or last - first > len(steps):
        return None
    updates = [steps.get(i) for i in range(first + 1, last + 1)]
    if any(not s or s.get('total', 0) <= 0 for s in updates):
        return None
    rows = []
    for a, b in zip(frames, frames[1:]):
        batch = updates[a['sync'] - first:b['sync'] - first]
        gap = b['at'] - a['at']
        simulation = sum(s['total'] for s in batch)
        # The previous frame's tail is inside this gap. The next one's isn't.
        render = a['after'] + b['draw'] + b['present']
        rows.append(dict(gap=gap, update=simulation, render=render,
                         other=gap-simulation-render))
    index = max(range(len(rows)), key=lambda i: rows[i]['gap'])
    return dict(
        steps=len(updates),
        over_30hz=sum(s['total'] * 30 > 10**9 for s in updates),
        over_120hz=sum(s['total'] * 120 > 10**9 for s in updates),
        update_bound_steps_per_second=1e9/fmean(s['total'] for s in updates),
        total_ms={k: sum(r[k] for r in rows)/1e6 for k in rows[0]},
        worst_gap_ms={k: v/1e6 for k, v in rows[index].items()},
        worst_gap_sync=[frames[index]['sync'], frames[index + 1]['sync']])


def paired_camera_views(log):
    """The tether fixture submits two scene layers from a common view per frame."""
    views = {}
    pairs = missing = inconsistent = translated = 0
    for line in log.splitlines():
        if line.startswith('Fork scene camera '):
            fields = dict(re.findall(r'(\w+)=(\S+)', line))
            scene = int(fields['scene'])
            if scene in views:
                inconsistent += 1
            vector = tuple(float(x) for k in ('eye', 'forward') for x in fields[k].split(','))
            if len(vector) != 6 or not all(map(math.isfinite, vector)):
                inconsistent += 1
            views[scene] = (int(fields['sync']), fields['cut'], fields['translated'], vector)
        elif line.startswith('Fork present '):
            row = dict(re.findall(r'(\w+)=(-?\d+)', line))
            if views and int(row['status']) == 0:
                if views.keys() != {1, 2}:
                    missing += 1
                elif views[1] != views[2] or views[1][0] != int(row['sync']):
                    inconsistent += 1
                else:
                    pairs += 1
                    translated += int(views[1][2] == '1')
            views.clear()
    return dict(pairs=pairs, missing=missing, inconsistent=inconsistent, translated=translated)


def pose_motion(log, start=0, stop=2**32-1):
    """Join pose use to adjacent successful repeated-sync presents and their image evidence."""
    previous = region = motion = None
    cameras, last_cameras = {}, {}
    used = 0
    result = dict(sampled_draws=0, extra_presents=0, rgb_changes=0, covered=0,
                  changed_pixels=0, max_changed_pixels=0, multi_tile=0,
                  moving_extras=0, moving_multi_tile=0, stationary_multi_tile=0, mixed_views=0,
                  projected=0, tracked=0, moved=0, nearby=0, lost=0,
                  nearby_frames=0, nearby_extras=0, nearby_moving_extras=0)
    for line in log.splitlines():
        if line.startswith('Fork scene camera '):
            values = dict(re.findall(r'(\w+)=(\S+)', line))
            if values['cut'] == '0':
                key = values['sync'], values['scene'], values['birth']
                cameras[key] = (values['eye'], values['forward'])
        elif line.startswith('Fork object motion '):
            motion = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
        elif line.startswith('Fork rigid sync='):
            match = re.search(r' used=(\d+)(?: |$)', line)
            if not match:
                raise ValueError(f'Malformed rigid pose count in {line}')
            used += int(match[1])
        elif line.startswith('Fork region '):
            region = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
        elif line.startswith('Fork present '):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(-?\d+)', line)}
            if not row['status'] and start <= row['sync'] <= stop:
                result['sampled_draws'] += used
                nearby = False
                if motion and motion['id'] == row['id'] and previous and previous['id'] + 1 == row['id']:
                    result['projected'] += 1
                    for key in ('tracked', 'moved', 'nearby', 'lost'):
                        result[key] += motion[key]
                    nearby = motion['nearby'] > 0
                    result['nearby_frames'] += int(nearby)
                if (used and previous and previous['sync'] == row['sync'] and
                        previous['id'] + 1 == row['id']):
                    result['extra_presents'] += 1
                    common = cameras.keys() & last_cameras.keys()
                    movement = {cameras[k] != last_cameras[k] for k in common if int(k[0]) == row['sync']}
                    moved = movement == {True} and cameras.keys() == last_cameras.keys()
                    result['mixed_views'] += int(len(movement) > 1)
                    result['moving_extras'] += int(moved)
                    if previous['rgb'] and row['rgb'] and previous['rgb'] != row['rgb']:
                        result['rgb_changes'] += 1
                    if region and region['id'] == row['id']:
                        result['covered'] += 1
                        result['changed_pixels'] += int(region['changed'] > 0)
                        result['max_changed_pixels'] = max(result['max_changed_pixels'], region['changed'])
                        result['multi_tile'] += int(region['tiles'] >= 2)
                        if nearby and region['tiles'] >= 2:
                            result['nearby_extras'] += 1
                            result['nearby_moving_extras'] += int(moved)
                        if region['tiles'] >= 2 and len(movement) == 1 and cameras.keys() == last_cameras.keys():
                            result['moving_multi_tile' if moved else 'stationary_multi_tile'] += 1
                previous = row
            else:
                previous = None
            last_cameras, cameras = cameras, {}
            region = motion = None
            used = 0
    return result


def workload(rows, *, per_draw=False):
    # Samples are observed post-checksum or after the elapsed-mode advance.
    # Missing ticks are not zeros, especially during fast-forward.
    keys = rows[0].keys() - {'sync'}
    if any(row.keys() - {'sync'} != keys for row in rows):
        raise ValueError('Partial workload sample')
    if any(b['sync'] < a['sync'] or (not per_draw and b['sync'] == a['sync'])
           for a, b in zip(rows, rows[1:])):
        raise ValueError('Overlapping workload intervals')
    result = dict(samples=len(rows), first=rows[0]['sync'], last=rows[-1]['sync'])
    for key in sorted(keys):
        peak = max(rows, key=lambda row: row[key])
        result[key] = dict(mean=fmean(row[key] for row in rows), peak=peak[key], peak_sync=peak['sync'])
    return result


def occupancy_summary(log, verify, start=0, stop=2**32-1):
    fields = 'trees indexed entries changes samples bypass rejected checked'.split()
    totals = dict.fromkeys(fields, 0)
    expected = [(int(t), int(n)) for t, n in re.findall(
        r'^Fork rays sync=(\d+) queries=\d+ trees=(\d+) ', log, re.M) if start <= int(t) <= stop]
    reports = []
    for match in re.finditer(r'^Fork occupancy (.*)$', log, re.M):
        row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', match[1])}
        tick = row.pop('sync')
        if not start <= tick <= stop:
            continue
        if (row.keys() != totals.keys() or row['rejected'] + row['bypass'] > row['trees']
                or row['samples'] > row['trees'] or row['indexed'] > row['samples']
                or row['checked'] != (row['rejected'] if verify else 0)):
            raise ValueError('Invalid projectile occupancy counters')
        reports.append((tick, row['trees']))
        for field in fields:
            totals[field] += row[field]
    if reports != expected or not totals['entries'] or not totals['rejected']:
        raise ValueError('Missing projectile field coverage')
    return totals


def ray_summary(log, start=0, stop=2**32-1):
    fields = 'queries trees nodes scalar packed accepted rebuilt reused moved verified'.split()
    totals = dict.fromkeys(fields, 0)
    for match in re.finditer(r'^Fork rays (.*)$', log, re.M):
        row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', match[1])}
        if not start <= row.pop('sync') <= stop:
            continue
        if (row.keys() != totals.keys() or row['packed'] % 4
                or row['verified'] not in (0, row['packed'])
                or row['accepted'] > row['packed'] + row['scalar']
                or row['reused'] + row['rebuilt'] > row['nodes']):
            raise ValueError('Invalid projectile collision counters')
        for field in totals:
            totals[field] += row[field]
    return totals


DRAW_SPANS = ('lock', 'fill', 'unlock', 'limits', 'depth_sort', 'depth_draw')
PRIMITIVE_TOTALS = ('prim_batches', 'prim_listeners', 'prim_bytes')
DRAW_BREAKDOWN = frozenset(PRIMITIVE_TOTALS + tuple(
    key for span in DRAW_SPANS for key in (span, span + '_calls')))
EFFECT_FIELDS = ('draws', 'matched', 'changed', 'captured', 'overflow', 'submitted', 'previous')
INDEX_FIELDS = ('lookups', 'skipped', 'verified')
HINT_FIELDS = ('hints', 'hint_hits', 'hint_checks', 'prefetched')
INDEX_MODES = ('0', '1', 'verify')


def _profile_row(line, prefix, start, stop):
    fields = line[len(prefix):].split()
    if not fields or not re.fullmatch(r'sync=[0-9]+', fields[0]):
        raise ValueError(f'Invalid {prefix}sync')
    if not start <= int(fields[0][5:]) <= stop:
        return None
    row = {}
    for token in fields:
        field = re.fullmatch(r'([A-Za-z_][A-Za-z0-9_]*)=([0-9]+)', token)
        if not field or field[1] in row:
            raise ValueError(f'Invalid {prefix}field {token!r}')
        row[field[1]] = int(field[2])
    return row


def _check_draw(row):
    if DRAW_BREAKDOWN.isdisjoint(row):
        return
    sync = row['sync']
    if not DRAW_BREAKDOWN.issubset(row):
        raise ValueError(f'Incomplete draw breakdown at {sync}')
    for span in DRAW_SPANS:
        if row[span] and not row[span + '_calls']:
            raise ValueError(f'Nonzero {span} time without calls at {sync}')
    batches = row['prim_batches']
    if (not batches == row['lock_calls'] == row['fill_calls'] == row['unlock_calls']
            or row['prim_listeners'] < batches or (not batches and (row['prim_listeners'] or row['prim_bytes']))):
        raise ValueError(f'Invalid primitive batch counters at {sync}')
    if (row['depth_sort_calls'] != row['depth_draw_calls']
            or ('sorted_calls' in row and row['depth_sort_calls'] != row['sorted_calls'])
            or ('sorted' in row and row['depth_sort'] + row['depth_draw'] > row['sorted'])):
        raise ValueError(f'Invalid depth bucket counters at {sync}')


def _effect_history(rows, mode, hint_mode=None):
    hinted = hint_mode is not None or any(key in row for row in rows for key in HINT_FIELDS)
    indexed = hinted or mode is not None or any(key in row for row in rows for key in INDEX_FIELDS)
    fields = EFFECT_FIELDS + (INDEX_FIELDS if indexed else ()) + (HINT_FIELDS if hinted else ())
    totals = dict.fromkeys(fields, 0)
    for row in rows:
        if not totals.keys() <= row.keys() or (indexed and 'work' not in row):
            raise ValueError(f'Incomplete effect history at {row["sync"]}')
        if indexed:
            lookups = row['lookups']
            if (row['skipped'] > lookups or row['verified'] > lookups
                    or (mode == '0' and row['skipped'])
                    or (mode is not None and row['verified'] != (lookups if mode == 'verify' else 0))):
                raise ValueError(f'Invalid effect index counters at {row["sync"]}')
        if hinted:
            # Ambiguous entries can be direct hits. Prefetches refer to sorted
            # inputs, including particles for which no previous lookup is due.
            hints = row['hints']
            if (hints not in (0, lookups) or row['hint_hits'] > hints or row['hint_checks'] not in (0, hints)
                    or (hint_mode == '0' and any(row[key] for key in HINT_FIELDS))
                    or (hint_mode in ('1', 'verify') and hints != lookups)
                    or (hint_mode is not None and row['hint_checks'] != (hints if hint_mode == 'verify' else 0))):
                raise ValueError(f'Invalid effect hint counters at {row["sync"]}')
        for key in fields:
            totals[key] += row[key]
    if mode is not None and (not totals['lookups'] or (mode != '0' and not totals['skipped'])):
        raise ValueError('No measured effect index coverage')
    if hint_mode in ('1', 'verify') and (not totals['hint_hits'] or not totals['prefetched']):
        raise ValueError('No measured effect hint coverage')
    return dict(samples=len(rows), **totals)


def analyze(log, start, stop, *, effect_index=None, effect_hints=None):
    if effect_index is not None and effect_index not in INDEX_MODES:
        raise ValueError('Invalid effect index mode')
    if effect_hints is not None and (effect_hints not in INDEX_MODES or effect_index not in ('1', 'verify')):
        raise ValueError('Effect hints require a valid mode and an active effect index')
    if 'Fork effect hint mismatch' in log or 'Fork effect hints mismatch' in log:
        raise ValueError('Effect hint mismatch')
    if 'Fork effect index mismatch' in log:
        raise ValueError('Effect index mismatch')
    from analyze_frame_overlap import FRAME, TICK
    frames, steps, gpu = [], {}, {}
    worker = False
    replays, ticks = {}, {}
    phase = pending = None
    hitches, regions = {}, {}
    poses = []
    clocks = []
    deferred = []
    streams = []
    centers = []
    populations, effects, costs, draw_costs = [], [], [], []
    for line in log.splitlines():
        # The outer ACT render timer surrounds camera, particle and GUI
        # updates as well as the ACQ draw and present. Pair it only with
        # the preceding completed frame, even on repeated sync numbers.
        if line.startswith('Fork replay sync=') and ' mode=worker ' in line:
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(-?\d+)', line)}
            if start <= row['sync'] <= stop:
                worker = True
                if FRAME.fullmatch(line) and 'present_id' in row:
                    pid = row['present_id']
                    replays[pid] = row if pid not in replays else None
        elif line.startswith('Fork tick interval '):
            match = TICK.fullmatch(line)
            if match:
                sync, begin, end = map(int, match.groups())
                if start < sync <= stop + 1:
                    ticks[sync] = dict(start=begin, end=end) if sync not in ticks else None
        elif line.startswith('Fork draw work '):
            row = _profile_row(line, 'Fork draw work ', start, stop)
            if row is not None:
                _check_draw(row)
                draw_costs.append(row)
        elif line.startswith('Fork work sync='):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                row.pop('place_digest', None)
                row.pop('aim_digest', None)  # Ordered identities have no meaningful mean or peak.
                costs.append(row)
        elif line.startswith(('Fork population sync=', 'Fork active effects sync=')):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                (populations if line.startswith('Fork population') else effects).append(row)
        elif line.startswith('Fork effect history '):
            row = _profile_row(line, 'Fork effect history ', start, stop)
            if row is not None:
                centers.append(row)
        elif line.startswith('Fork particle stream sync='):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                streams.append(row)
        elif line.startswith('Fork deferred draw '):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                deferred.append(row)
        elif line.startswith('Fork fixed step '):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                clocks.append(row)
        elif line.startswith('Fork rigid sync='):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            if start <= row['sync'] <= stop:
                poses.append(row)
        elif line.startswith('Fork region '):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
            regions[row['id']] = row
        elif line.startswith('Fork scale render:'):
            if pending is not None:
                ns = int(line.split('ns=')[1])
                remainder = ns - sum(pending[k] for k in ('draw', 'present', 'after'))
                if remainder >= 0:
                    pending['outside_draw'] = remainder
            pending = None
        elif line.startswith('Fork GPU id='):
            key, ns = map(int, re.findall(r'\d+', line))
            gpu[key] = ns
        elif line.startswith('Fork present '):
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(-?\d+)', line)}
            pending = None
            if start <= row['sync'] <= stop:
                frames.append(row)
                pending = row
        elif line.startswith('Fork campaign loop: stage=RenderReturned'):
            pending = None
        elif line.startswith('Fork scale phases:'):
            pending = None
            phase = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
        elif line.startswith('Fork scale update:') and phase is not None:
            phase['total'] = int(line.split('ns=')[1])
        elif line.startswith('Fork campaign loop: stage=UpdateReturned') and phase:
            sync = int(re.search(r'sync_frame=(\d+)', line)[1])
            if sync in (126, 746, 777, 808) and sync <= stop:
                hitches[sync] = {key: value / 1e6 for key, value in phase.items() if key != 'cycles'}
            if start <= sync <= stop:
                if sync in steps:
                    raise ValueError('Overlapping simulation intervals')
                steps[sync] = phase
            phase = None
    ok = [f for f in frames if f['status'] == 0]
    if len(ok) < 2 or any(b['sync'] < a['sync'] or b['at'] <= a['at']
                          for a, b in zip(ok, ok[1:])):
        raise ValueError('Need one continuous presentation interval')
    gaps = [b['at'] - a['at'] for a, b in zip(ok, ok[1:])]
    seconds = sum(gaps) / 1e9
    report = dict(first_sync=ok[0]['sync'], last_sync=ok[-1]['sync'],
                  seconds=seconds, completed=len(ok), failed=len(frames)-len(ok),
                  fps=len(gaps)/seconds, frame_ms=distribution(gaps),
                  steps_per_second=(ok[-1]['sync']-ok[0]['sync'])/seconds,
                  sync_changes=sum(a['sync'] != b['sync'] for a, b in zip(ok, ok[1:])))
    report.update(tails(gaps))
    report['hitches_ms'] = hitches
    if draw_costs:
        report['inclusive_draw_ns_and_calls'] = workload(draw_costs, per_draw=True)
    if costs:
        report['inclusive_work_ns_and_calls'] = workload(costs)
    if populations:
        report['population'] = workload(populations)
    if effects:
        report['effects'] = workload(effects)
    if centers or effect_index is not None:
        report['effect_history'] = _effect_history(centers, effect_index, effect_hints)
    if streams:
        report['particle_stream'] = dict(samples=len(streams), **{
            key: sum(p[key] for p in streams)
            for key in ('batches', 'survivors', 'retired', 'checked', 'fallback', 'capacity', 'ns')})
    if poses:
        report['pose_motion'] = pose_motion(log, start, stop)
        report['rigid'] = dict(scenes=len(poses), **{
            key: sum(p[key] for p in poses)
            for key in ('poses', 'submitted', 'ready', 'used', 'late', 'rejected')})
        report['rigid']['owner_draws'] = sum(p.get('owner', 0) for p in poses)
        report['rigid']['worker_draws'] = report['rigid']['used'] - report['rigid']['owner_draws']
        for key in ('worker', 'age'):
            report['rigid'][key + '_ms'] = distribution([p[key] for p in poses if p['ready']])
    if deferred:
        ticks = {c['sync']: c for c in clocks}
        for row in deferred:
            step = ticks.get(row['sync'])
            if (not step or not row['remaining'] or row['credit'] != step['credit'] or
                    row['credit'] + row['elapsed'] * step['hz'] < 1000):
                raise ValueError('Deferred presentation without a due tick or available time')
        report['deferred_draws'] = workload(deferred)
    if clocks:
        if any(b['sync'] <= a['sync'] for a, b in zip(clocks, clocks[1:])):
            raise ValueError('Overlapping scheduler intervals')
        report['fixed_step'] = dict(
            samples=len(clocks), rates=sorted({c['hz'] for c in clocks}),
            first_credit=clocks[0]['credit'], last_credit=clocks[-1]['credit'],
            peak_debt_steps=max(c['credit'] // 1000 for c in clocks),
            last_debt_steps=clocks[-1]['credit'] // 1000,
            in_debt=sum(c['credit'] >= 1000 for c in clocks))
    for key in ('draw', 'present', 'after'):
        report[key + '_ms'] = distribution([f[key] for f in ok])
    if worker:
        # A deferred Present can end during the following update. Its
        # inclusive draw field cannot be added to that update again.
        report['worker_intervals'] = worker_intervals(frames, replays, ticks)
    elif all('outside_draw' in f for f in ok):
        report['render_outside_draw_ms'] = distribution([f['outside_draw'] for f in ok])
        # Optimistic work budgets if the two owners could run entirely
        # independently. This is accounting, not observed threaded FPS.
        # Count every completed call once, even if several share a step.
        report['render_call_ms'] = distribution([
            f['outside_draw'] + f['draw'] + f['present'] + f['after'] for f in ok])
        report['draw_over_60hz'] = sum(f['draw'] * 60 > 10**9 for f in ok)
    report['gpu_span_ms'] = distribution([gpu[f['id']] for f in ok if f['id'] in gpu])
    if any(f['rgb'] for f in ok):
        report['pixel_checks'] = sum(bool(f['rgb']) for f in ok)
        report['distinct_rgb'] = len({f['rgb'] for f in ok if f['rgb']})
        report['adjacent_rgb_changes'] = sum(bool(a['rgb'] and b['rgb'] and a['rgb'] != b['rgb'])
                                             for a, b in zip(ok, ok[1:]))
        # Only credit an adjacent change when every sample was available.
        # Use the whole interval for throughput, including a stationary tail.
        if report['pixel_checks'] == len(ok):
            changes = [ok[0]['at']] + [b['at'] for a, b in zip(ok, ok[1:]) if a['rgb'] != b['rgb']]
            intervals = [b-a for a, b in zip(changes, changes[1:])]
            report['changed_rgb'] = dict(fps=len(intervals)/seconds, frame_ms=distribution(intervals),
                                         trailing_static_ms=(ok[-1]['at']-changes[-1])/1e6)
            if intervals:
                report['changed_rgb'].update(tails(intervals))
    if regions and not report['failed'] and all(
            b['id'] == a['id'] + 1 and b['id'] in regions for a, b in zip(ok, ok[1:])):
        changes = [ok[0]['at']] + [b['at'] for b in ok[1:] if regions[b['id']]['tiles'] >= 2]
        intervals = [b-a for a, b in zip(changes, changes[1:])]
        report['region_changes'] = dict(fps=len(intervals)/seconds, frame_ms=distribution(intervals),
                                        trailing_static_ms=(ok[-1]['at']-changes[-1])/1e6)
        if intervals:
            report['region_changes'].update(tails(intervals))
    if steps:
        if not worker and not report['failed'] and all(b['id'] == a['id'] + 1 for a, b in zip(ok, ok[1:])):
            work = interval_work(ok, steps)
            if work:
                report['interval_work'] = work
        report['steps_ms'] = {k: distribution([s[k] for s in steps.values()])
                              for k in next(iter(steps.values())) if k != 'cycles'}
        report['mean_cycles'] = fmean(s['cycles'] for s in steps.values())
        report['slowest_steps_ms'] = [(i, steps[i]['total']/1e6) for i in
                                     sorted(steps, key=lambda i: -steps[i]['total'])[:8]]
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--start', type=int, default=500)
    parser.add_argument('--stop', type=int, default=1350)
    args = parser.parse_args()
    print(json.dumps(analyze(args.log.read_text(errors='replace'), args.start, args.stop), indent=2))
