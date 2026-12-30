"""Verify complete opaque phase coverage independently of mesh groups."""
from collections import Counter
import json
from pathlib import Path
import sys

from analyze_frame_overlap import FRAME, TICK, PRESENT
from analyze_scene_reuse import fields
from test_vulkan import require
from tick_assets import LEASE, schema


def verify(log):
    phases, frames, ticks, leases, opaque, presents, materials = ({} for _ in range(7))
    fixed = {}
    patterns = [
        ('phase fixed', schema('phase fixed', 'serial transforms lights'), 'serial', fixed),
        ('phase materials', schema('phase materials', 'serial writes'), 'serial', materials),
        ('owned phase', schema('owned phase', 'serial offered closed partial unknown nested expected began ended '
                               'meshes states geometry retained resources inherited first_use conflicts first last errors'),
         'serial', phases),
        ('opaque groups', schema('opaque groups', 'serial thread sealed offered attempts accepted groups tasks sorted '
                                 'busy unsupported late invalid changed capacity local closed phase skin material '
                                 'technique registry'), 'serial', opaque),
        ('replay', FRAME, 'serial', frames),
        ('present', PRESENT, 'id', presents),
        ('tick interval', TICK, 'sync', ticks),
        ('tick lease', LEASE, 'serial', leases),
    ]
    for line in log.splitlines():
        for name, pattern, key, store in patterns:
            if line.startswith('Fork ' + name + ' '):
                require(pattern.fullmatch(line), 'Malformed ' + line)
                row = fields(line)
                require(row[key] not in store, 'Duplicate ' + line)
                store[row[key]] = row
                break
    require(fixed.keys() <= phases.keys(), 'Fixed state without phase')
    require(materials.keys() <= phases.keys(), 'Material without phase')
    totals, cases = Counter(), []
    for serial, p in phases.items():
        frame, groups, lease = frames.get(serial), opaque.get(serial), leases.get(serial)
        require(frame and groups and lease and frame['mode'] == 'worker' and not frame['status']
                and not frame['errors'] and frame['producer'] != frame['consumer']
                and groups['thread'] not in (0, frame['producer'], frame['consumer'])
                and frame['generation'] == lease['generation'] and lease['sequence']
                and frame['sync'] == lease['sync'], f'Wrong snapshot {serial}')
        present = presents.get(frame['present_id'])
        require(present and not present['status'] and frame['sync'] == present['sync']
                and frame['end'] <= present['at'], f'Missing success {serial}')
        require(0 < p['offered'] <= groups['accepted']
                and p['offered'] == sum(p[k] for k in ('partial', 'unknown', 'nested', 'closed'))
                and p['closed'] == p['began'] == p['ended']
                and p['expected'] == p['meshes'] <= groups['closed']
                and not (p['conflicts'] or p['errors']), f'Incomplete phase {serial}')
        budget = p['states'] - p['resources']
        if serial in fixed:
            writes = fixed[serial]['transforms'] + fixed[serial]['lights']
            require(0 < writes <= budget, f'Invalid fixed state count {serial}')
            budget -= writes
            for key in ('transforms', 'lights'):
                totals[key] += fixed[serial][key]
        if serial in materials:
            writes = materials[serial]['writes']
            require(0 < writes <= budget, f'Invalid material count {serial}')
            totals['materials'] += writes
        require(3 * p['meshes'] == p['geometry'] + p['retained']
                and p['inherited'] <= p['resources'] <= p['states']
                and p['first_use'] <= p['geometry'], f'Lost transition {serial}')
        totals.update({k: v for k, v in p.items() if k not in ('serial', 'first', 'last')})
        if not p['closed']:
            require(not any(p[k] for k in ('states', 'meshes', 'first', 'last')), f'Partial execution {serial}')
            continue
        require(0 < p['closed'] <= p['meshes'] and p['geometry'] >= 3 * p['closed']
                and frame['first_draw'] <= p['first'] <= p['last'] <= frame['last_draw'],
                f'Bad mesh return {serial}')
        tick = ticks.get(frame['sync'] + 1)
        if tick and frame['inside']:
            for stamp in (p['first'], p['last']):
                if tick['start'] < stamp < tick['end']:
                    cases.append(dict(frame=frame, phase=p, tick=tick, present=present, at=stamp,
                                      preparation=groups['thread']))
                    break
    require(totals['states'] and totals['meshes'] and totals['retained'] and cases,
            'No complete opaque pass overlapped the next simulation tick')
    best = max(cases, key=lambda c: (500 <= c['frame']['sync'] <= 1350,
                                     min(c['tick']['end'], c['phase']['last'])
                                     - max(c['tick']['start'], c['phase']['first'])))
    return dict(totals=totals, overlapping=len(cases), witness=best)


if __name__ == '__main__':
    print(json.dumps(verify(Path(sys.argv[1]).read_text(errors='replace').partition('Skirmish battle ready:')[2])))
