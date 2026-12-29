"""Audit a stock-space replay trace. All intervals are monotonic wall-clock nanoseconds."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re


FRAME = re.compile(
    r'Fork replay sync=(\d+) serial=(\d+) mode=(inline|worker) draws=(\d+) commands=(\d+) bytes=(\d+) '
    r'queued=(\d+) start=(\d+) first_draw=(\d+) last_draw=(\d+) end=(\d+) wait=(\d+) '
    r'status=(-?\d+) errors=(\d+) producer=(\d+) consumer=(\d+) inside=(\d+) sample=(\d+) cpu=(\d+)')
TICK = re.compile(r'Fork tick interval sync=(\d+) start=(\d+) end=(\d+)')
FALLBACK = re.compile(r'Fork fallback sync=(\d+) reason=(\S+)')


def summary(values):
    if not values:
        return {}
    times = sorted(values)
    return dict(mean=round(sum(times) / len(times)), p95=times[(95 * len(times) - 1) // 100], maximum=times[-1])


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
    fallbacks = Counter()
    modes = Counter()
    frames = []
    problems = []
    errors = failed = 0
    for number, line in enumerate(log.splitlines(), 1):
        if line.startswith('Fork replay failure'):
            problems.append(f'line {number} {line}')
        elif line.startswith('Fork replay'):
            match = FRAME.fullmatch(line)
            if not match:
                problems.append(f'line {number} malformed replay')
                continue
            (sync, serial, kind, draws, commands, size, queued, start, first, last,
             end, wait, status, faults, producer, consumer, inside, sample, cpu) = (
                value if i == 2 else int(value) for i, value in enumerate(match.groups()))
            modes[kind] += 1
            errors += faults
            failed += status != 0
            if serial in serials:
                problems.append(f'line {number} duplicate serial={serial}')
                continue
            serials.add(serial)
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
            frames.append(dict(sync=sync, serial=serial, draws=draws, commands=commands, bytes=size,
                               queued=queued, start=start, first_draw=first, last_draw=last, end=end,
                               wait=wait, producer=producer, consumer=consumer, mode=kind,
                               inside=inside, sample=sample, cpu=cpu))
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

    overlaps = []
    for frame in frames:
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
                break
        else:
            problems.append(f"serial={frame['serial']} unmatched draw completion for tick {following}")
    frames = [f for f in frames if f['mode'] == mode]
    return dict(mode=mode, recorded=dict(modes), presented=len(frames),
                ticks=sum(map(len, ticks.values())), fallbacks=dict(fallbacks),
                failed_presents=failed, errors=errors, issues=len(problems), first_issues=problems[:5],
                total_draws=sum(f['draws'] for f in frames), peak_bytes=max((f['bytes'] for f in frames), default=0),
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
