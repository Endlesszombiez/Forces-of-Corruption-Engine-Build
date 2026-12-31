"""Count recorded world commands and their coverage of frame replays in a sync interval.

An offered profile marks a closed source world range. Older diagnostics without
the flag always described such ranges. A fresh profile (offered=0) describes
an ordinary primary without a closed reuse range. An offer alone does not
establish whether a later replay accepted the range. Verified resamples count
toward completeness separately. Coverage and command totals use profiles only.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import re

from analyze_frame_overlap import FRAME


DRAWS = ('mesh', 'primitive', 'other_draw', 'packed_draw')
FAMILIES = ('mesh', 'primitive', 'other_draw', 'state', 'packed_state', 'packed_draw',
            'target', 'clear', 'fill', 'stretch', 'vb', 'ib', 'movie', 'overlay', 'prepare', 'unknown')
COUNTS = ('commands', 'draws', *FAMILIES, 'external', 'external_bytes')
FIELDS = ('sync', 'serial', 'generation', *COUNTS)
WORLD = re.compile('Fork world commands ' + ' '.join(f'{key}=([0-9]+)' for key in FIELDS)
                   + r'(?: offered=([01]))?')
RESAMPLE = re.compile(
    r'Fork resample sync=([0-9]+) source=([0-9]+) serial=([0-9]+) present_id=([0-9]+) '
    r'worlds=([0-9]+) quads=([0-9]+) status=(-?[0-9]+) errors=([0-9]+)')


def validate(row, frame, number):
    """Compare logical commands, counting each packed operation once."""
    detail = f'line {number} generation={row["generation"]} serial={row["serial"]}'
    if row['sync'] != int(frame[1]):
        raise ValueError(f'Mismatched sync at {detail}')
    if row['commands'] != sum(row[k] for k in FAMILIES) or row['draws'] != sum(row[k] for k in DRAWS):
        raise ValueError(f'Unbalanced world command or draw counts at {detail}')
    if (row['external'] > row['vb'] + row['ib']
            or bool(row['external']) != bool(row['external_bytes'])
            or row['external'] > row['external_bytes']):
        raise ValueError(f'Invalid external uploads at {detail}')
    # FRAME permits older records without the mesh and adopted-byte suffix.
    if (row['draws'] > int(frame[4]) or row['commands'] > int(frame[5])
            or row['external_bytes'] > int(frame[6])
            or (frame[25] is not None and row['mesh'] > int(frame[25]))
            or (frame[27] is not None and row['external_bytes'] > int(frame[27]))):
        raise ValueError(f'World counts exceed replay at {detail}')


def validate_resample(sample, source, frame, number):
    """A SampleScene replay must consume the immediately preceding offered world."""
    sync, original, serial, pid, worlds, quads, status, errors = sample
    if (source is None or status or errors or pid <= 1
            or int(source[2]) != original or original + 1 != serial or serial != int(frame[2])
            or int(source[1]) != sync or sync != int(frame[1])
            or int(source[22]) + 1 != pid or pid != int(frame[22])
            or source[20] != frame[20] or source[3] != 'worker' or frame[3] != 'worker'
            or source.group(15, 16) != frame.group(15, 16) or not 0 < int(frame[15]) != int(frame[16]) > 0
            or any(int(f[i]) for f in (source, frame) for i in (13, 14))
            or worlds > int(frame[29] or 0) or quads > int(frame[23] or 0)):
        raise ValueError(f'Unverified resample at line {number} sync={sync} source={original} serial={serial}')


def analyze(log, start, stop, *, require_complete=False):
    """Match diagnostics to later replays by generation and serial, even on repeated syncs."""
    if not 0 <= start <= stop:
        raise ValueError('Invalid sync interval')
    pending, seen = {}, set()
    totals = Counter()
    worlds = Counter()
    replays = profiles = offered = resampled = 0
    sample = previous_offer = None
    for number, line in enumerate(log.splitlines(), 1):
        if line.startswith('Fork world commands'):
            match = WORLD.fullmatch(line)
            if not match:
                raise ValueError(f'Malformed world commands at line {number}')
            row = dict(zip((*FIELDS, 'offered'), map(int, match.groups('1')), strict=True))
            key = row['generation'], row['serial']
            if key in pending or key in seen:
                raise ValueError(f'Duplicate or late world commands at line {number}')
            pending[key] = row
            continue
        if line.startswith('Fork resample'):
            match = RESAMPLE.fullmatch(line)
            if not match or sample is not None:
                raise ValueError(f'Malformed or duplicate resample at line {number}')
            sample = tuple(map(int, match.groups()))
            continue
        if not line.startswith('Fork replay sync'):
            continue
        frame = FRAME.fullmatch(line)
        if not frame or frame[20] is None:
            raise ValueError(f'Malformed or unversioned replay at line {number}')
        sync = int(frame[1])
        key = int(frame[20]), int(frame[2])
        if not all(key) or key in seen:
            raise ValueError(f'Invalid or duplicate replay at line {number}')
        seen.add(key)
        row = pending.pop(key, None)
        # Resample records omit generation. Finish logs one before its
        # replay, so only that next FRAME can supply the missing identity.
        receipt, sample = sample, None
        source, previous_offer = previous_offer, None
        if not start <= sync <= stop:
            if (row and start <= row['sync'] <= stop) or (receipt and start <= receipt[0] <= stop):
                raise ValueError(f'Mismatched sync at line {number}')
            continue
        replays += 1
        if receipt:
            if row is not None:
                raise ValueError(f'Both world profile and resample at line {number}')
            validate_resample(receipt, source, frame, number)
            resampled += 1
            continue
        if row is None:
            if require_complete:
                raise ValueError(f'Missing world profile or resample at line {number} '
                                 f'sync={sync} generation={key[0]} serial={key[1]}')
            continue
        validate(row, frame, number)
        profiles += 1
        offered += row['offered']
        if row['offered']:
            previous_offer = frame
        totals.update({k: row[k] for k in COUNTS})
        worlds['target'] += bool(row['target'])
        worlds['surface_write'] += bool(row['clear'] or row['fill'] or row['stretch'])
        worlds['upload'] += bool(row['vb'] or row['ib'])
        worlds['external'] += bool(row['external'])
        worlds['unknown'] += bool(row['unknown'])

    if sample and start <= sample[0] <= stop:
        raise ValueError(f'Unmatched resample serial={sample[2]}')
    for key, row in pending.items():
        if start <= row['sync'] <= stop:
            raise ValueError(f'Unmatched world commands generation={key[0]} serial={key[1]}')
    if not profiles:
        raise ValueError(f'No world command profiles among {replays} replays in sync {start}..{stop}')
    return dict(start=start, stop=stop, replays=replays, profiled=profiles, coverage=profiles/replays,
                offered=offered, fresh=profiles-offered, resampled=resampled,
                unaccounted=replays-profiles-resampled, totals=dict(totals), worlds_with=dict(worlds))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--start', type=int, default=500)
    parser.add_argument('--stop', type=int, default=1100)
    parser.add_argument('--require-complete', action='store_true',
                        help='require a world profile or verified resample for every replay in the sync interval')
    args = parser.parse_args()
    try:
        report = analyze(args.log.read_text(errors='replace'), args.start, args.stop,
                         require_complete=args.require_complete)
    except ValueError as error:
        parser.error(str(error))
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
