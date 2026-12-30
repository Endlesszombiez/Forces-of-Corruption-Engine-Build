"""Audit a stock-space replay trace. All intervals are monotonic wall-clock nanoseconds."""
import argparse
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import re


FRAME = re.compile(
    r'Fork replay sync=(\d+) serial=(\d+) mode=(inline|worker) draws=(\d+) commands=(\d+) bytes=(\d+) '
    r'queued=(\d+) start=(\d+) first_draw=(\d+) last_draw=(\d+) end=(\d+) wait=(\d+) '
    r'status=(-?\d+) errors=(\d+) producer=(\d+) consumer=(\d+) inside=(\d+) sample=(\d+) cpu=(\d+)'
    r'(?: generation=(\d+) baseline=(\d+) present_id=(\d+)'
    r'(?: quads=(\d+) moved=(\d+)(?: meshes=(\d+) other_meshes=(\d+)'
    r'(?: adopted=(\d+)(?: billboards=(\d+)'
    r'(?: worlds=(\d+) rejected_worlds=(\d+) tick_worlds=(\d+) optional=(\d+)(?: derived_worlds=(\d+))?)?)?)?)?)?)?')
PRESENT = re.compile(r'Fork present id=(\d+) sync=(\d+) status=(-?\d+) at=(\d+) draw=(\d+) present=(\d+) after=(\d+) rgb=(\d+)')
REGION = re.compile(r'Fork region id=(\d+) tiles=(\d+) changed=(\d+) area=(\d+)')
MOTION = re.compile(r'Fork object motion id=(\d+) tracked=(\d+) moved=(\d+) nearby=(\d+) lost=(\d+)')
CAMERA = re.compile(r'Fork scene camera sync=(\d+) scene=(\d+) birth=(\d+) cut=([01]) eye=(\S+) forward=(\S+) translated=[01]')
TICK = re.compile(r'Fork tick interval sync=(\d+) start=(\d+) end=(\d+)')
FALLBACK = re.compile(r'Fork fallback sync=(\d+) reason=(\S+)')


STORAGE = re.compile(r'Fork frame storage serial=(\d+) own=(\d+) pinned=(\d+)')
BORROWED = re.compile(r'Fork borrowed geometry serial=(\d+) source=(\d+) uploads=(\d+) bytes=(\d+) unique=(\d+) quads=(\d+)')
SHARED_VIEW = re.compile(
    r'Fork view snapshot sync=(\d+) source=(\d+) serial=(\d+) present_id=(\d+) '
    r'meshes=\d+ poses=\d+ moved=\d+ uploads=(\d+) bytes=(\d+) quads=(\d+) '
    r'points=\d+ inside=\d+ first=\d+ status=0 errors=0')


def summary(values):
    if not values:
        return {}
    times = sorted(values)
    return dict(mean=round(sum(times) / len(times)), p95=times[(95 * len(times) - 1) // 100], maximum=times[-1])


def moving_views(previous, current):
    """Require the same uncut views with changed transforms in every layer."""
    return bool(current and previous and current.keys() == previous.keys()
                and all(previous[k] != current[k] for k in current))


def analyze(log, mode):
    """Use the recorded Present result, never infer completion from another frame's present ID.

    The draw span runs from the first draw's start to the last draw's end. It can
    include intervening state changes. It is neither GPU time nor summed draw CPU.
    Require a successful draw completion inside the next active-mode update.
    A repeated sync can publish several frames. Match the next simulation tick
    by sync and time, regardless of which thread logged its completion first.
    """
    ticks = defaultdict(list)
    serials = set()
    owners = {}
    fallbacks = Counter()
    modes = Counter()
    frames = []
    problems = []
    errors = failed = 0
    present_ids = set()
    storage, borrowed, shared_views = {}, {}, {}
    dependents = set()
    pending = region = motion = None
    views = {}
    used = 0
    for number, line in enumerate(log.splitlines(), 1):
        if line.startswith(('Fork frame storage ', 'Fork borrowed geometry ', 'Fork view snapshot ')):
            if line.startswith('Fork frame storage '):
                records, pattern, index = storage, STORAGE, 1
            elif line.startswith('Fork borrowed geometry '):
                records, pattern, index = borrowed, BORROWED, 1
            else:
                records, pattern, index = shared_views, SHARED_VIEW, 3
            match = pattern.fullmatch(line)
            if not match or int(match[index]) in records or int(match[index]) in serials:
                problems.append(f'line {number} malformed, late or duplicate geometry record')
            else:
                serial = int(match[index])
                records[serial] = tuple(map(int, match.groups()))
                dependents.add(serial)
        elif line.startswith('Fork resample '):
            match = re.search(r'\bserial=(\d+)', line)
            if match:
                dependents.add(int(match[1]))
        elif line.startswith('Fork scene camera '):
            match = CAMERA.fullmatch(line)
            if views is None:
                continue
            if not match or match[4] != '0':
                views = None
                continue
            key = tuple(map(int, match.groups()[:3]))
            try:
                vector = tuple(float(x) for field in match.groups()[4:] for x in field.split(','))
            except ValueError:
                vector = ()
            if key in views or len(vector) != 6 or not all(map(math.isfinite, vector)):
                views = None
            else:
                views[key] = vector
        elif line.startswith('Fork rigid sync='):
            match = re.search(r' used=(\d+)(?: |$)', line)
            if match:
                used += int(match[1])
            else:
                problems.append(f'line {number} malformed rigid pose count')
        elif line.startswith('Fork region '):
            region = REGION.fullmatch(line)
        elif line.startswith('Fork object motion '):
            motion = MOTION.fullmatch(line)
        elif line.startswith('Fork present '):
            # Finish emits one Present before the corresponding replay. Direct
            # fallback presents may have no replay. Never reuse a consumed ID.
            pending = None
            match = PRESENT.fullmatch(line)
            if not match:
                problems.append(f'line {number} malformed present')
            else:
                pid, sync, status, at, draw, duration, after, rgb = map(int, match.groups())
                failed += status != 0
                if status:
                    problems.append(f'line {number} present id={pid} status={status}')
                if not 0 < pid <= 0xffffffff or pid in present_ids or not at:
                    problems.append(f'line {number} invalid or duplicate present id={pid}')
                else:
                    present_ids.add(pid)
                    tiles = nearby = None
                    if region and int(region[1]) == pid and int(region[2]) <= int(region[3]) <= int(region[4]):
                        tiles = int(region[2])
                    if motion and int(motion[1]) == pid and int(motion[4]) <= int(motion[3]) <= int(motion[2]):
                        nearby = int(motion[4])
                    if views and any(key[0] != sync for key in views):
                        views = None
                    pending = dict(present_id=pid, present_sync=sync, present_status=status, at=at,
                                   present_ns=duration, views=views, tiles=tiles, nearby=nearby, used=used)
            views, used, region, motion = {}, 0, None, None
        elif line.startswith('Fork replay failure'):
            problems.append(f'line {number} {line}')
        elif line.startswith('Fork replay'):
            present, pending = pending, None
            match = FRAME.fullmatch(line)
            if not match:
                problems.append(f'line {number} malformed replay')
                continue
            (sync, serial, kind, draws, commands, size, queued, start, first, last,
             end, wait, status, faults, producer, consumer, inside, sample, cpu) = (
                value if i == 2 else int(value) for i, value in enumerate(match.groups()[:19]))
            generation, baseline, pid = (int(v) if v is not None else None for v in match.groups()[19:22])
            quads, interpolated = (int(v or 0) for v in match.groups()[22:24])
            meshes, other_meshes = (int(v or 0) for v in match.groups()[24:26])
            adopted = int(match.groups()[26] or 0)
            billboards = int(match.groups()[27] or 0)
            worlds, rejected_worlds, tick_worlds, optional = (int(v or 0) for v in match.groups()[28:32])
            derived = int(match.groups()[32] or 0)
            command_bytes = size - adopted - optional
            if not (0 < command_bytes <= 16 * 1024 * 1024 and adopted <= 16 * 1024 * 1024
                    and optional <= 1024 * 1024):
                problems.append(f'line {number} serial={serial} invalid arena accounting')
                continue
            if not tick_worlds + derived <= worlds <= meshes <= draws:
                problems.append(f'line {number} serial={serial} invalid mesh coverage')
                continue
            # Only explicit reservations backed by the preceding source
            # and matching successful uploads can cover external quads.
            # Legacy frames keep the full original arena coverage check.
            shared_bytes = unique_bytes = shared_quads = 0
            if serial in borrowed:
                _, source, uploads, shared_bytes, unique_bytes, shared_quads = borrowed[serial]
                previous = frames[-1] if frames else None
                if not (previous and previous['serial'] == source == serial - 1
                        and source not in dependents and previous['sync'] == sync
                        and kind == previous['mode'] == 'worker' and generation
                        and previous['generation'] == generation and previous['exact_id']
                        and pid == previous['present_id'] + 1 and previous['at'] <= queued
                        and storage.get(serial) == (serial, size, previous['bytes'])
                        and shared_views.get(serial) == (sync, source, serial, pid, uploads, shared_bytes, shared_quads)
                        and uploads <= commands and bool(uploads) == bool(unique_bytes)
                        and unique_bytes <= previous['bytes'] - previous['optional']
                        and unique_bytes <= shared_bytes <= min(0xffffffff, uploads * unique_bytes)
                        and shared_quads <= min(quads, uploads * previous['quads'])
                        and shared_quads * 96 <= shared_bytes):
                    problems.append(f'line {number} serial={serial} invalid borrowed geometry')
                    continue
            if max(interpolated, billboards) > quads or (quads - shared_quads) * 96 > size - optional:
                problems.append(f'line {number} serial={serial} invalid geometry coverage')
                continue
            modes[kind] += 1
            errors += faults
            if status and (not present or not present['present_status']):
                failed += 1
            if serial in serials:
                problems.append(f'line {number} duplicate serial={serial}')
                continue
            serials.add(serial)
            if not present or (pid is not None and pid != present['present_id']):
                problems.append(f'line {number} serial={serial} missing or mismatched present id={pid}')
                continue
            if sync != present['present_sync'] or status != present['present_status'] or end > present['at']:
                problems.append(f'line {number} serial={serial} inconsistent present sync, status or timestamp')
                continue
            if status or faults:
                problems.append(f'line {number} serial={serial} status={status} errors={faults}')
                continue
            if not (sync <= 0xffffffff and serial and size and 0 < draws <= commands and producer and consumer
                    and 0 < queued <= start <= first <= last <= end and inside <= draws
                    and bool(inside) == bool(sample) and (not inside or kind == 'worker' and first <= sample <= last)):
                problems.append(f'line {number} serial={serial} invalid replay data')
                continue
            if (producer != consumer) != (kind == 'worker'):
                problems.append(f'line {number} serial={serial} inconsistent thread IDs')
                continue
            if generation is not None:
                key = (kind, generation)
                if not generation or owners.setdefault(key, (producer, consumer)) != (producer, consumer):
                    problems.append(f'line {number} serial={serial} graphics ownership changed within generation')
                    continue
            frames.append(dict(sync=sync, serial=serial, draws=draws, commands=commands, bytes=size,
                               queued=queued, start=start, first_draw=first, last_draw=last, end=end,
                               wait=wait, producer=producer, consumer=consumer, mode=kind,
                               inside=inside, sample=sample, cpu=cpu, generation=generation, baseline=baseline,
                               exact_id=pid is not None, quads=quads, interpolated=interpolated,
                               meshes=meshes, other_meshes=other_meshes, adopted=adopted, billboards=billboards,
                               worlds=worlds, rejected_worlds=rejected_worlds, tick_worlds=tick_worlds,
                               borrowed_bytes=shared_bytes, unique_borrowed_bytes=unique_bytes, borrowed_quads=shared_quads,
                               optional=optional, derived_worlds=derived, command_bytes=command_bytes, **present))
        elif line.startswith('Fork tick interval'):
            match = TICK.fullmatch(line)
            if match and int(match[1]) <= 0xffffffff and 0 < int(match[2]) <= int(match[3]):
                ticks[int(match[1])].append((int(match[2]), int(match[3])))
            else:
                problems.append(f'line {number} invalid tick interval')
        elif line.startswith('Fork fallback'):
            match = FALLBACK.fullmatch(line)
            if match:
                reason = match[2]
                fallbacks[reason] += 1
                if reason.startswith(('gpu_fence', 'gpu_drain')):
                    problems.append(f'line {number} {reason}')
            else:
                problems.append(f'line {number} malformed fallback')

    for serial in borrowed.keys() - serials:
        problems.append(f'borrowed geometry without replay serial={serial}')
    frames_for_mode = []
    overlaps, gaps, combined = [], [], []
    previous = last_views = None
    repeated = moving = nearby_moving = covered = 0
    for frame in frames:
        # Camera records use tuple keys. Retain only the comparison, keeping
        # the timeline examples JSON serializable and small.
        views = frame.pop('views')
        frame['moving_extra'] = False
        if frame['mode'] == mode:
            frames_for_mode.append(frame)
            if (previous and previous['present_id'] + 1 == frame['present_id']
                    and previous['generation'] == frame['generation']):
                gap = frame['at'] - previous['at']
                if gap <= 0:
                    problems.append(f"serial={frame['serial']} non-increasing present time")
                else:
                    gaps.append(gap)
                    if previous['sync'] == frame['sync']:
                        repeated += 1
                        covered += frame['nearby'] is not None and frame['tiles'] is not None
                        if moving_views(last_views, views):
                            moving += 1
                            if frame['nearby'] and (frame['tiles'] or 0) >= 2:
                                nearby_moving += 1
                                frame['moving_extra'] = True
            previous, last_views = frame, views
        else:
            previous = None
        if not frame['inside']:
            continue
        following = (frame['sync'] + 1) & 0xffffffff
        for start, end in ticks.get(following, ()):
            overlap = min(end, frame['last_draw']) - max(start, frame['first_draw'])
            # A completion may equal last_draw. Tick bounds exclude any
            # completion at the dispatch or synchronization boundary.
            if start < frame['sample'] < end and overlap > 0:
                if frame['mode'] == mode:
                    overlaps.append(dict(**frame, tick=following, tick_start=start, tick_end=end, overlap_ns=overlap))
                    if frame['moving_extra']:
                        combined.append(overlaps[-1])
                break
        else:
            problems.append(f"serial={frame['serial']} unmatched draw completion for tick {following}")
    frames = frames_for_mode
    return dict(mode=mode, recorded=dict(modes), presented=len(frames),
                ticks=sum(map(len, ticks.values())), fallbacks=dict(fallbacks),
                failed_presents=failed, errors=errors, issues=len(problems), first_issues=problems[:5],
                total_draws=sum(f['draws'] for f in frames), peak_bytes=max((f['bytes'] for f in frames), default=0),
                exact_matches=sum(f['exact_id'] for f in frames),
                peak_adopted_bytes=max((f['adopted'] for f in frames), default=0),
                adopted_bytes=sum(f['adopted'] for f in frames),
                borrowed_bytes=sum(f['borrowed_bytes'] for f in frames),
                unique_borrowed_bytes=sum(f['unique_borrowed_bytes'] for f in frames),
                borrowed_quads=sum(f['borrowed_quads'] for f in frames),
                billboards=sum(f['billboards'] for f in frames),
                peak_command_bytes=max((f['command_bytes'] for f in frames), default=0),
                peak_optional_bytes=max((f['optional'] for f in frames), default=0),
                optional_bytes=sum(f['optional'] for f in frames),
                worlds=sum(f['worlds'] for f in frames),
                rejected_worlds=sum(f['rejected_worlds'] for f in frames),
                tick_worlds=sum(f['tick_worlds'] for f in frames),
                derived_worlds=sum(f['derived_worlds'] for f in frames),
                mesh_draws=sum(f['meshes'] for f in frames),
                other_meshes=sum(f['other_meshes'] for f in frames),
                expanded_quads=sum(f['quads'] for f in frames),
                interpolated_quads=sum(f['interpolated'] for f in frames),
                overlap_with_interpolated_quads=sum(f['interpolated'] > 0 for f in overlaps),
                legacy_matches=sum(not f['exact_id'] for f in frames),
                baseline_ns=summary([f['baseline'] for f in frames if f['baseline'] is not None]),
                age_at_present_ns=summary([f['at'] - f['queued'] for f in frames]),
                end_to_present_ns=summary([f['at'] - f['end'] for f in frames]),
                present_ns=summary([f['present_ns'] for f in frames]),
                adjacent_pairs=len(gaps), present_gap_ns=summary(gaps),
                extra_presents=repeated, region_and_motion_extras=covered, moving_extras=moving,
                nearby_moving_extras=nearby_moving, overlapping_nearby_moving_extras=len(combined),
                motion_example=max(combined, key=lambda row: row['overlap_ns'], default=None),
                cpu_cycles=summary([f['cpu'] for f in frames]),
                inside_draws=sum(f['inside'] for f in overlaps),
                inside_per_frame=summary([f['inside'] for f in frames]),
                queue_ns=summary([f['start'] - f['queued'] for f in frames]),
                draw_span_ns=summary([f['last_draw'] - f['first_draw'] for f in frames]),
                age_at_end_ns=summary([f['end'] - f['queued'] for f in frames]),
                wait_ns=summary([f['wait'] for f in frames]), overlapping_frames=len(overlaps),
                overlap_ns=summary([f['overlap_ns'] for f in overlaps]),
                example=max(overlaps, key=lambda row: row['overlap_ns'], default=None))


def accepted(stats):
    return (not stats['issues'] and stats['presented'] > 0 and
            (stats['mode'] == 'inline' or stats['overlapping_frames'] > 0))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--mode', choices=('inline', 'worker'), default='worker')
    args = parser.parse_args()
    text = args.log.read_text(errors='replace')
    _, ready, gameplay = text.partition('Skirmish battle ready:')
    stats = analyze(gameplay if ready else text, args.mode)
    print(json.dumps(dict(skirmish_ready=bool(ready), **stats), indent=2))
    if not ready or not accepted(stats):
        raise SystemExit(1)


if __name__ == '__main__':
    main()
