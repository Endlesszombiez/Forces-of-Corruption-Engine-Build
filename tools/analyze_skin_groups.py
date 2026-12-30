"""Check worker-prepared, ACT-bound and graphics-submitted skin commands."""
from pathlib import Path
import argparse
import json

from analyze_frame_overlap import FRAME, TICK, PRESENT
from analyze_scene_reuse import fields
from tick_assets import LEASE, schema
from test_vulkan import require


def verify(log):
    frames, ticks, presents, leases, groups, runs, draws, opaque = ({} for _ in range(8))
    patterns = [
        ('replay', FRAME, 'serial', frames),
        ('tick interval', TICK, 'sync', ticks),
        ('present', PRESENT, 'id', presents),
        ('tick lease', LEASE, 'serial', leases),
        ('skin groups', schema('skin groups', 'serial grouped compiled submitted repeated exhausted first last errors'),
         'serial', groups),
        ('skin runs', schema('skin runs', 'serial groups tasks recorded inherited cut'), 'serial', runs),
        ('skin draws', schema('skin draws', 'serial attempts unbound layout overwritten capacity recorded draws '
                              'bones unique replayed roots root_only first last errors'), 'serial', draws),
        ('opaque groups', schema('opaque groups', 'serial thread sealed offered attempts accepted groups tasks sorted '
                                 'busy unsupported late invalid changed capacity local closed phase skin material '
                                 'technique registry'), 'serial', opaque),
    ]
    for line in log.splitlines():
        if not line.startswith('Fork '):
            continue
        for kind, pattern, key, store in patterns:
            if not line.startswith('Fork ' + kind + ' '):
                continue
            require(pattern.fullmatch(line), 'Malformed record ' + line)
            row = fields(line)
            require(row[key] not in store, 'Repeated record ' + line)
            store[row[key]] = row
            break
    require(groups and runs and runs.keys() <= groups.keys(), 'Missing skin dispatch')
    compiled = repeated = grouped = exhausted = 0
    witnesses = []
    for serial, row in groups.items():
        frame = frames.get(serial)
        require(frame and frame['mode'] == 'worker' and not frame['status'] and not frame['errors']
                and frame['producer'] != frame['consumer'] and not row['errors'], f'Invalid frame {serial}')
        present = presents.get(frame['present_id'])
        require(present and present['sync'] == frame['sync'] and not present['status'] and present['at'] >= frame['end'], f'Missing present {serial}')
        exhausted += row['exhausted']
        if not row['grouped'] and not row['repeated']:
            require(row['exhausted'] and not any(row[k] for k in ('first', 'last', 'submitted', 'compiled')),
                    f'Unbound skin result {serial}')
            continue
        skin = draws.get(serial)
        require(skin and not skin['errors'] and skin['draws'] == skin['recorded'] + skin['replayed']
                and not (skin['unbound'] or skin['overwritten'] or skin['capacity'])
                and skin['attempts'] == skin['recorded'] + skin['layout']
                and row['grouped'] <= skin['attempts']
                and row['grouped'] - row['compiled'] <= skin['layout']
                and row['repeated'] <= skin['replayed'] and row['submitted'] <= skin['recorded']
                and row['submitted'] == row['compiled'] <= row['grouped'], f'Missing skin return {serial}')
        repeated += row['repeated']
        if row['grouped']:
            run, batch, lease = runs.get(serial), opaque.get(serial), leases.get(serial)
            require(lease and lease['sequence'] and frame['generation'] == lease['generation']
                    and frame['sync'] == lease['sync'] and batch and batch['accepted']
                    and batch['thread'] not in (0, frame['producer'], frame['consumer'])
                    and 0 < batch['closed'] <= batch['local'] <= batch['tasks'], f'Wrong skin owner {serial}')
            require(run and 0 < run['groups'] <= run['tasks'] == row['grouped'] == run['recorded']
                    and not run['cut'] and not run['inherited'],
                    f'Broken skin dispatch {serial}')
        grouped += row['grouped']
        compiled += row['compiled']
        if not row['first'] and not row['last']:
            continue
        require(row['submitted'] and skin['bones'] and frame['first_draw'] <= skin['first'] <= row['first'] <= row['last']
                <= skin['last'] <= frame['last_draw'], f'Invalid worker timestamps {serial}')
        tick = ticks.get(frame['sync'] + 1)
        if tick and frame['inside']:
            for stamp in (row['first'], row['last']):
                if tick['start'] < stamp < tick['end']:
                    witnesses.append(dict(serial=serial, sync=frame['sync'], at=stamp, present=present['id'],
                                          producer=frame['producer'], consumer=frame['consumer'],
                                          preparation=opaque[serial]['thread'], start=tick['start'], end=tick['end']))
                    break
    require(compiled and witnesses, 'No freshly prepared palette drawn during the next tick')
    return dict(grouped=grouped, compiled=compiled, repeated=repeated, exhausted=exhausted,
                overlapping=len(witnesses), witness=witnesses[0])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    args = parser.parse_args()
    print(json.dumps(verify(args.log.read_text(errors='replace').partition('Skirmish battle ready:')[2])))
