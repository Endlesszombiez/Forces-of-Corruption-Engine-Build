"""Validate fresh-camera stock-space displays borrowing a previous snapshot's payload."""
import argparse
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import re

import analyze_frame_overlap as overlap
from analyze_scene_reuse import CLOCK, COST, fields, timings
from test_combat import RESAMPLE
from test_vulkan import require


VIEW = re.compile(
    r'Fork view snapshot sync=(\d+) source=(\d+) serial=(\d+) present_id=(\d+) '
    r'meshes=(\d+) poses=(\d+) moved=(\d+) uploads=(\d+) bytes=(\d+) quads=(\d+) '
    r'points=(\d+) inside=(\d+) first=(\d+) status=(-?\d+) errors=(\d+)')


WITNESS = re.compile(r'Fork mesh witness id=(\d+) track=(\d+) at=(\d+)')


def witnesses(log):
    """One successfully drawn track with its own AAY timestamp and local pixel changes."""
    rows = {}
    for line in log.splitlines():
        if not line.startswith('Fork mesh witness'):
            continue
        match = WITNESS.fullmatch(line)
        require(match, f'Malformed mesh witness {line}')
        pid, track, at = map(int, match.groups())
        require(pid and track and at and pid not in rows, f'Invalid mesh witness {line}')
        rows[pid] = dict(track=track, at=at)
    return rows


ORDER = re.compile(r'Fork visibility order serial=(\d+) tree=([01]) visible=(\d+) source=(\d+)')
LIST = re.compile(
    r'Fork visibility sync=\d+ source=\d+ serial=\d+ tree=[01] entries=\d+ visible=\d+ '
    r'worker=\d+ start=\d+ end=\d+ checked=[01] reused=\d+ branches=\d+ updated=\d+ moved=[01] endpoint=[01]')


def ordered_views(log):
    """Pair direct translated order with its verification, excluding paid and fallback lists."""
    orders, selected, completed = {}, {}, set()
    for line in log.splitlines():
        if replay := overlap.FRAME.fullmatch(line):
            completed.add(int(replay[2]))
        elif line.startswith('Fork visibility order '):
            # 222725Z recorded paid lists only. No translated evidence.
            if re.fullmatch(r'Fork visibility order serial=\d+ tree=[01] visible=\d+', line):
                continue
            match = ORDER.fullmatch(line)
            require(match, f'Malformed order {line}')
            serial, tree, count, source = map(int, match.groups())
            if not source:
                continue
            key = serial, tree
            require(source in completed and serial not in completed and source + 1 == serial
                    and key not in orders, f'Invalid direct order {line}')
            orders[key] = source, count
        elif LIST.fullmatch(line):
            row = fields(line)
            key = row['serial'], row['tree']
            if key not in orders:
                continue
            require(row['serial'] not in completed and key not in selected and orders[key] == (row['source'], row['visible'])
                    and row['reused'] == row['visible'] <= row['entries']
                    and not any(row[k] for k in ('updated', 'branches', 'moved', 'endpoint')),
                    f'Unmatched direct selection {line}')
            selected[key] = row
    require(orders.keys() == selected.keys(), 'Missing direct selection')
    return selected


def camera_pair(before, after, sync):
    """Both layers must share one uncut translated camera and retain their identity."""
    if set(before) != {1, 2} or before.keys() != after.keys():
        return False
    for views in before, after:
        a, b = views[1], views[2]
        if (a['sync'] != sync or b['sync'] != sync or a['cut'] or b['cut']
                or any(a[key] != b[key] for key in ('eye', 'forward', 'translated'))):
            return False
    a, b = before[1], after[1]
    # A final sample can use the exact endpoint (translated=0). Require
    # both actual eye motion and a translated camera in at least one display.
    return bool((a['translated'] or b['translated']) and a['eye'] != b['eye']
                and a['forward'] == b['forward']
                and all(before[k]['birth'] == after[k]['birth'] for k in before))


def analyze(log):
    _, ready, gameplay = log.partition('Skirmish battle ready:')
    if ready:
        log = gameplay
    proof = witnesses(log)
    orders = ordered_views(log)
    audit = overlap.analyze(log, 'worker')
    require(overlap.accepted(audit) and audit['exact_matches'] == audit['presented'],
            f"Invalid worker replay timeline {audit['first_issues']}")
    frames, displays, shares, cameras, regions, motions, costs = {}, {}, {}, {}, {}, {}, {}
    ticks = defaultdict(list)
    resamples = set()
    pending, views = [], {}
    last_pid = None
    for line in log.splitlines():
        if match := overlap.TICK.fullmatch(line):
            ticks[int(match[1])].append((int(match[2]), int(match[3])))
        elif match := overlap.FRAME.fullmatch(line):
            frames[int(match[2])] = fields(line)
        elif line.startswith('Fork view snapshot'):
            match = VIEW.fullmatch(line)
            require(match and int(match[3]) not in shares, f'Malformed or duplicate record {line}')
            shares[int(match[3])] = fields(line)
        elif match := RESAMPLE.fullmatch(line):
            resamples.add(int(match[3]))
        elif line.startswith('Fork scene camera'):
            match = overlap.CAMERA.fullmatch(line)
            require(match, f'Malformed camera {line}')
            camera = fields(line)
            scene = camera['scene']
            require(scene not in views, f'Duplicate camera {line}')
            for key in ('eye', 'forward'):
                try:
                    vector = tuple(map(float, str(camera[key]).split(',')))
                except ValueError:
                    vector = ()
                require(len(vector) == 3 and all(map(math.isfinite, vector)), f'Invalid camera {line}')
                camera[key] = vector
            views[scene] = camera
        elif line.startswith('Fork region'):
            match = overlap.REGION.fullmatch(line)
            require(match, f'Malformed region {line}')
            pid, tiles, changed, area = map(int, match.groups())
            require(pid not in regions and pid not in displays and area and tiles <= 12
                    and tiles * ((area + 11999) // 12000) <= changed <= area, f'Invalid region {line}')
            regions[pid] = fields(line)
        elif line.startswith('Fork object motion'):
            match = overlap.MOTION.fullmatch(line)
            require(match and int(match[1]) not in motions and int(match[1]) not in displays
                    and int(match[4]) <= int(match[3]) <= int(match[2]), f'Invalid motion {line}')
            motions[int(match[1])] = fields(line)
        elif line.startswith(('Fork scale render:', 'Fork draw clock ')):
            pending.append(line)
        elif match := overlap.PRESENT.fullmatch(line):
            pid = int(match[1])
            displays[pid] = dict(**fields(line), previous=last_pid)
            cameras[pid], views = views, {}
            last_pid = pid
            if len(pending) == 2:
                cost, clock = COST.fullmatch(pending[0]), CLOCK.fullmatch(pending[1])
                if cost and clock and clock[1] == match[2]:
                    costs[pid] = int(cost[1])
            pending.clear()

    require(shares, 'No view snapshots')
    require(all(serial in shares for serial, _ in orders), 'Order without a translated view')
    totals = Counter(dict(meshes=0, poses=0, moved=0, uploads=0, bytes=0, quads=0, points=0,
                          inside=0, translated=0, moved_frames=0, nearby=0, visible=0,
                          inside_frames=0, visible_inside=0, witnessed=0, ordered=0,
                          ordered_inside=0, ordered_witnessed=0))
    examples, pairs = {}, []
    for serial, row in shares.items():
        source, sync, pid = row['source'], row['sync'], row['present_id']
        first, second = frames.get(source), frames.get(serial)
        require(first and second and 0 < source == serial - 1 and source not in shares
                and not {source, serial} & resamples and not row['status'] and not row['errors'],
                f'Invalid snapshot ancestry or status serial={serial}')
        require(first['mode'] == second['mode'] == 'worker' and first['sync'] == second['sync'] == sync
                and first['generation'] == second['generation'] and first['generation'] > 0
                and first['producer'] == second['producer'] and first['consumer'] == second['consumer']
                and first['present_id'] == pid - 1 and second['present_id'] == pid
                and displays[pid]['previous'] == pid - 1 and displays[pid-1]['at'] <= second['queued'],
                f'Unmatched worker display serial={serial}')
        require(row['inside'] <= row['points'] <= min(row['moved'], 2048)
                and row['moved'] <= row['poses'] <= row['meshes'] <= second.get('meshes', 0)
                and row['poses'] <= second.get('worlds', 0)
                and bool(row['first']) == bool(row['inside'])
                and row['uploads'] <= second['commands'] and bool(row['uploads']) == bool(row['bytes'])
                and row['quads'] <= second.get('quads', 0)
                and row['quads'] * 96 <= row['bytes'], f'Invalid coverage serial={serial}')
        for key in ('meshes', 'poses', 'moved', 'uploads', 'bytes', 'quads', 'points', 'inside'):
            totals[key] += row[key]
        if pid in costs and pid-1 in costs:
            pairs.append((costs[pid-1], costs[pid]))

        # Only the specific mesh receipt proves a moved draw completed inside
        # the next AAY. A generic successful draw in this replay is insufficient.
        interval = None
        if row['inside']:
            stamp, following = row['first'], (sync + 1) & 0xffffffff
            matches = [(a, b) for a, b in ticks[following] if a < stamp < b
                       and (not second['sample'] or a < second['sample'] < b)]
            require(len(matches) == 1 and second['first_draw'] <= stamp <= second['last_draw'],
                    f'Unmatched mesh completion serial={serial}')
            a, b = matches[0]
            interval = dict(sync=following, start=a, end=b,
                            overlap_ns=min(second['last_draw'], b) - max(second['first_draw'], a))
            totals['inside_frames'] += 1
        translated = camera_pair(cameras[pid-1], cameras[pid], sync)
        # Both lists must come from the same graphics command in the
        # preceding frame. Only a populated, verified primary counts.
        lists = [orders.get((serial, i)) for i in (0, 1)]
        for item in filter(None, lists):
            require(item['sync'] == sync and item['worker'] == first['consumer']
                    and first['start'] <= item['start'] <= item['end'] <= first['end'],
                    f'Invalid order timeline serial={serial}')
        ordered = translated and all(lists) and all(item['checked'] for item in lists) and lists[0]['visible'] > 0
        if ordered:
            require(all(lists[0][key] == lists[1][key] for key in ('start', 'end')),
                    f'Mixed order packets serial={serial}')
            totals['ordered'] += 1
            totals['ordered_inside'] += bool(interval)
        nearby = motions.get(pid, {}).get('nearby', 0) > 0
        totals['nearby'] += nearby
        totals['translated'] += translated
        totals['moved_frames'] += row['moved'] > 0
        receipt = proof.get(pid)
        if receipt:
            require(interval and nearby and row['first'] <= receipt['at'] <= second['last_draw']
                    and interval['start'] < receipt['at'] < interval['end'], f'Unmatched mesh witness {pid}')
        if translated and row['points'] and nearby and regions.get(pid, {}).get('tiles', 0) >= 2:
            totals['visible'] += 1
            example = dict(source=first, second=second, snapshot=row, aay=interval,
                           source_present=displays[pid-1], second_present=displays[pid],
                           source_views=cameras[pid-1], second_views=cameras[pid],
                           region=regions[pid], motion=motions[pid],
                           source_owner_ns=costs.get(pid-1), second_owner_ns=costs.get(pid))
            if receipt:
                if ordered:
                    totals['ordered_witnessed'] += 1
                    examples.setdefault('ordered_witnessed', dict(example, witness=receipt, lists=lists))
                totals['witnessed'] += 1
                examples.setdefault('witnessed', dict(example, witness=receipt))
            examples.setdefault('visible', example)
            if interval:
                totals['visible_inside'] += 1
                examples.setdefault('visible_inside', example)
    return dict(presented=audit['presented'], samples=len(shares), **totals,
                owner_wall_time=timings(pairs), examples=examples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    args = parser.parse_args()
    stats = analyze(args.log.read_text(errors='replace'))
    print(json.dumps(stats, indent=2))
    if not stats['visible_inside']:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
