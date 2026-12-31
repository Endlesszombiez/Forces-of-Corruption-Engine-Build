"""Audit stock space snapshot reuse and paired ACT wall time from an existing fight.log."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
from statistics import mean, median

import analyze_frame_overlap as overlap
from test_combat import RESAMPLE, scene_reuse_coverage
from test_vulkan import require


SAMPLED = re.compile(r'Fork sampled motion sync=(\d+) serial=(\d+) points=(\d+) inside=(\d+) first=(\d+)')
COST = re.compile(r'Fork scale render: ns=(\d+)')
CLOCK = re.compile(r'Fork draw clock sync=(\d+) cap=\d+ rest=\d+ carry=[01]')


def timings(pairs):
    """ACT wall time includes pacing before extraction. It is neither CPU nor GPU time."""
    def summary(values):
        return dict(median=median(values), mean=round(mean(values), 2)) if values else None

    return dict(pairs=len(pairs), source_ns=summary([a for a, b in pairs]),
                second_ns=summary([b for a, b in pairs]),
                saved_ns=summary([a - b for a, b in pairs]))


def fields(line):
    return {key: int(value) if value.isdecimal() else value
            for key, value in (token.split('=', 1) for token in line.split() if '=' in token)}


def analyze(log, *, repeats=None):
    # Use the identical gameplay window and acceptance gates as the stock harness.
    _, ready, gameplay = log.partition('Skirmish battle ready:')
    if ready:
        log = gameplay
    audit = overlap.analyze(log, 'worker')
    require(overlap.accepted(audit) and audit['exact_matches'] == audit['presented'],
            f"Rejected worker replay timeline {audit['first_issues']}")
    reuse = scene_reuse_coverage(log)
    ticks = defaultdict(list)
    samples, measurements, presents, frames, costs = {}, {}, {}, {}, {}
    regions, motions = {}, {}
    pending = []
    for line in log.splitlines():
        if match := overlap.TICK.fullmatch(line):
            ticks[int(match[1])].append((int(match[2]), int(match[3])))
        elif match := RESAMPLE.fullmatch(line):
            samples[int(match[3])] = fields(line)
        elif line.startswith('Fork sampled motion'):
            match = SAMPLED.fullmatch(line)
            require(match and int(match[2]) not in measurements, f'Bad or duplicate record {line}')
            measurements[int(match[2])] = fields(line)
        elif match := overlap.FRAME.fullmatch(line):
            frames[int(match[2])] = fields(line)
        elif match := overlap.REGION.fullmatch(line):
            regions[int(match[1])] = fields(line)
        elif line.startswith('Fork object motion'):
            match = overlap.MOTION.fullmatch(line)
            require(match and int(match[1]) not in motions and int(match[4]) <= int(match[3]) <= int(match[2]),
                    f'Bad or duplicate record {line}')
            motions[int(match[1])] = fields(line)
        elif line.startswith(('Fork scale render:', 'Fork draw clock ')):
            pending.append(line)
        elif match := overlap.PRESENT.fullmatch(line):
            pid = int(match[1])
            presents[pid] = fields(line)
            # One in-flight frame. ACT emits an unnumbered elapsed time then
            # the sync-tagged draw clock, before its worker Present. A second
            # measurement, missing clock or wrong sync makes the cost ambiguous.
            if len(pending) == 2:
                cost, clock = COST.fullmatch(pending[0]), CLOCK.fullmatch(pending[1])
                if cost and clock and clock[1] == match[2]:
                    costs[pid] = int(cost[1])
            pending.clear()

    result = Counter(dict(both=0, worlds_changed=0, quads_changed=0, nearby=0, overlap=0,
                          retimed_overlap=0, visible_overlap=0, both_visible_overlap=0,
                          measured=0, mesh_inside=0, mesh_inside_visible=0, mesh_inside_visible_nearby=0))
    pairs = []
    examples = {}
    if repeats is not None:
        result.update(debt_resampled=0, debt_visible_nearby=0)
    for serial, motion in measurements.items():
        require(serial in samples and samples[serial]['sync'] == motion['sync'],
                f'Unmatched sampled motion serial={serial}')
    for serial, sample in samples.items():
        pid, sync = sample['present_id'], sample['sync']
        first, second = frames[sample['source']], frames[serial]
        if pid in costs and pid - 1 in costs:
            pairs.append((costs[pid - 1], costs[pid]))
        world, quad = sample['worlds'] > 0, sample['quads'] > 0
        result['worlds_changed'] += world
        result['quads_changed'] += quad
        result['both'] += world and quad
        region = regions.get(pid)
        nearby = motions.get(pid, {}).get('nearby', 0) > 0
        result['nearby'] += nearby
        visible = bool((world or quad) and region and region['tiles'] >= 2)
        following = (sync + 1) & 0xffffffff
        interval = None
        measured = measurements.get(serial)
        at = measured['first'] if measured else 0
        # The mesh stamp precedes constant restoration. The ordinary draw
        # stamp follows it and can legitimately fall beyond the AAY fence.
        stamps = [v for v in (second['sample'], at) if v]
        if stamps:
            matching = [(a, b) for a, b in ticks[following] if all(a < stamp < b for stamp in stamps)]
            require(len(matching) == 1, f'Ambiguous AAY interval serial={serial}')
            a, b = matching[0]
            interval = dict(sync=following, start=a, end=b,
                            overlap_ns=min(second['last_draw'], b) - max(second['first_draw'], a))
        if second['inside']:
            result['overlap'] += 1
            result['retimed_overlap'] += world or quad
            result['visible_overlap'] += visible
            result['both_visible_overlap'] += visible and world and quad
        if measured:
            result['measured'] += 1
            require(bool(at) == bool(measured['inside'])
                    and measured['inside'] <= measured['points'] <= min(2048, sample['worlds']),
                    f'Inconsistent retimed motion count serial={serial}')
            if at:
                require(interval and interval['start'] < at < interval['end']
                        and second['first_draw'] <= at <= second['last_draw'],
                        f'Retimed draw outside matched AAY interval serial={serial}')
                result['mesh_inside'] += 1
                result['mesh_inside_visible'] += visible
                result['mesh_inside_visible_nearby'] += visible and nearby
        if repeats is not None and repeats.get(sync) == (first['queued'], second['queued']):
            result['debt_resampled'] += 1
            if measured and measured['inside'] and visible and nearby:
                result['debt_visible_nearby'] += 1
        if interval and visible:
            evidence = dict(source=first, second=second, resample=sample, sampled_motion=measured,
                            source_present=presents[pid - 1], second_present=presents[pid],
                            region=region, motion=motions.get(pid), aay=interval,
                            source_owner_ns=costs.get(pid - 1), second_owner_ns=costs.get(pid))
            if second['inside']:
                examples.setdefault('visible_overlap', evidence)
                if world and quad:
                    examples.setdefault('both_visible_overlap', evidence)
            if measured and measured['inside']:
                examples.setdefault('mesh_inside_visible', evidence)
                if nearby:
                    examples.setdefault('mesh_inside_visible_nearby', evidence)

    if repeats is not None:
        require(result['debt_visible_nearby'], 'No visible nearby resampled mesh during backlog')
    return dict(presented=audit['presented'], samples=reuse['samples'], retimed=reuse['retimed'],
                visible=reuse['visible'], retimed_worlds=reuse['worlds'], retimed_quads=reuse['quads'],
                **result, owner_wall_time=timings(pairs), examples=examples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    args = parser.parse_args()
    print(json.dumps(analyze(args.log.read_text(errors='replace')), indent=2))


if __name__ == '__main__':
    main()
