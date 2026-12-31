"""Count recorded world commands and their coverage of frame replays in a sync interval."""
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
WORLD = re.compile('Fork world commands ' + ' '.join(f'{key}=([0-9]+)' for key in FIELDS))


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


def analyze(log, start, stop):
    """Match diagnostics to later replays by generation and serial, even on repeated syncs."""
    if not 0 <= start <= stop:
        raise ValueError('Invalid sync interval')
    pending, seen = {}, set()
    totals = Counter()
    worlds = Counter()
    replays = profiles = 0
    for number, line in enumerate(log.splitlines(), 1):
        if line.startswith('Fork world commands'):
            match = WORLD.fullmatch(line)
            if not match:
                raise ValueError(f'Malformed world commands at line {number}')
            row = dict(zip(FIELDS, map(int, match.groups())))
            key = row['generation'], row['serial']
            if key in pending or key in seen:
                raise ValueError(f'Duplicate or late world commands at line {number}')
            pending[key] = row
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
        if not start <= sync <= stop:
            if row and start <= row['sync'] <= stop:
                raise ValueError(f'Mismatched sync at line {number}')
            continue
        replays += 1
        if row is None:
            continue
        validate(row, frame, number)
        profiles += 1
        totals.update({k: row[k] for k in COUNTS})
        worlds['target'] += bool(row['target'])
        worlds['surface_write'] += bool(row['clear'] or row['fill'] or row['stretch'])
        worlds['upload'] += bool(row['vb'] or row['ib'])
        worlds['external'] += bool(row['external'])
        worlds['unknown'] += bool(row['unknown'])

    for key, row in pending.items():
        if start <= row['sync'] <= stop:
            raise ValueError(f'Unmatched world commands generation={key[0]} serial={key[1]}')
    if not profiles:
        raise ValueError(f'No world command profiles among {replays} replays in sync {start}..{stop}')
    return dict(start=start, stop=stop, replays=replays, profiled=profiles, coverage=profiles/replays,
                totals=dict(totals), worlds_with=dict(worlds))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--start', type=int, default=500)
    parser.add_argument('--stop', type=int, default=1100)
    args = parser.parse_args()
    print(json.dumps(analyze(args.log.read_text(errors='replace'), args.start, args.stop), indent=2))


if __name__ == '__main__':
    main()
