"""Join one-use tick resources, checked visibility and paid geometry returns inside N+1."""
from collections import Counter
import re

from analyze_frame_overlap import BORROWED, FRAME, PRESENT, STORAGE, TICK
from analyze_pose_commands import POSE
from analyze_scene_reuse import fields
from analyze_view_snapshot import LIST, VIEW
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import ASSETS, BINDINGS, GEOMETRY, INPUTS, LEASE, MATERIAL, MESH, schema


ENDPOINT = schema('endpoint assets', 'serial sequence sync generation')
APPLIED = schema('endpoint material', 'serial applied')
DRAW = schema('endpoint draw', 'serial id at')
UNAVAILABLE = re.compile(r'Fork endpoint unavailable serial=[0-9]+ '
                         r'reason=(?:scene|collection|identity|device|resources|mapping|tape)')
PATTERNS = {
    'endpoint unavailable': UNAVAILABLE,
    'endpoint assets': ENDPOINT, 'endpoint material': APPLIED, 'endpoint draw': DRAW,
    'tick assets': ASSETS, 'tick lease': LEASE, 'tick material': MATERIAL,
    'tick geometry': GEOMETRY, 'tick bindings': BINDINGS, 'material inputs': INPUTS,
    'geometry bindings': MESH, 'visibility sync=': LIST, 'pose commands': POSE,
    'tick interval': TICK, 'present ': PRESENT, 'replay ': FRAME, 'frame storage': STORAGE,
    'borrowed geometry': BORROWED, 'view snapshot': VIEW, 'resample ': RESAMPLE,
}
# Stream just the relevant records. Avoid another splitlines copy of a long battle.
ROWS = re.compile(r'^Fork (' + '|'.join(PATTERNS) + r'|endpoint |visibility mismatch).*$', re.M)


def coverage(log):
    """Run after tick_assets.coverage and the replay audits on the same gameplay window.

    A paid draw receipt ties the geometry and pose to one successful draw. Material
    application and culling are evidence for the same display, not the same draw.
    """
    rows = {key: {} for key in PATTERNS}
    latest = pending = None
    pinned = set()
    for match in ROWS.finditer(log):
        kind, line = match[1], match[0].rstrip('\r')
        require(kind in PATTERNS and PATTERNS[kind].fullmatch(line), 'Invalid endpoint evidence ' + line)
        row = fields(line)
        if kind in ('frame storage', 'view snapshot', 'borrowed geometry', 'resample '):
            pinned.add(row['serial'])
            if 'source' in row:
                pinned.add(row['source'])
            continue
        key = row.get('serial')
        if kind == 'tick assets':
            latest = row
            key = row['sequence']
        elif kind == 'tick interval':
            key = row['sync']
        elif kind == 'present ':
            key = pending = row['id']
        elif kind == 'replay ':
            row['display'], pending = pending, None
        elif kind == 'visibility sync=':
            key = key, row['tree']
        elif kind == 'endpoint assets':
            require(key and latest and row['sequence'] and row['generation']
                    and all(row[k] == latest[k] for k in ('sequence', 'sync', 'generation'))
                    and rows['tick lease'].get(key) == row, 'Unleased endpoint ' + line)
        elif kind in ('endpoint material', 'endpoint draw'):
            require(key in rows['endpoint assets'], 'Orphaned endpoint receipt ' + line)
        require(key not in rows[kind], 'Duplicate endpoint evidence ' + line)
        rows[kind][key] = row

    misses = rows['endpoint unavailable']
    require(misses.keys().isdisjoint(rows['tick lease']) and misses.keys() <= rows['replay '].keys(),
            'Missing frame or conflicting lease on an unavailable endpoint')
    result = Counter(leases=len(rows['endpoint assets']), checked=0, exact=0, overlaps=0,
                     presented=0, submissions=0, applications=0)
    example = None
    for n, lease in rows['endpoint assets'].items():
        sync = lease['sync']
        frame = rows['replay '].get(n)
        present = rows['present '].get(frame.get('present_id')) if frame else None
        tick = rows['tick interval'].get(sync)
        require(n not in pinned and frame and present and tick and frame['mode'] == 'worker'
                and frame['generation'] == lease['generation'] and sync == frame['sync'] == present['sync']
                and frame['display'] == present['id'] > 0 and not frame['errors']
                and frame['status'] == present['status'] in (0, 141953144)
                and frame['consumer'] and frame['producer'] and frame['consumer'] != frame['producer']
                and 0 < tick['start'] <= tick['end'] <= frame['queued'] <= frame['start']
                <= frame['first_draw'] <= frame['last_draw'] <= frame['end'] <= present['at'],
                f'Invalid one-use endpoint {n}')
        for i in (0, 1):
            eye = rows['visibility sync='].get((n, i))
            if eye:
                require(eye['sync'] == sync and not eye['source'] and eye['checked'] and eye['endpoint']
                        and eye['worker'] not in (0, frame['producer'], frame['consumer'])
                        and 0 < eye['start'] <= eye['end'] <= frame['queued']
                        and eye['visible'] <= eye['entries'] <= 16384, f'Invalid endpoint visibility {n}/{i}')
        eye = rows['visibility sync='].get((n, 0))
        checked = bool(eye and eye['visible'])
        result['checked'] += checked
        applied = rows['endpoint material'].get(n)
        material = rows['tick material'].get(n)
        inputs = rows['material inputs'].get(n)
        require(applied and material and inputs and applied['applied'] <= inputs['applied']
                and (not applied['applied'] or 0 < material['hits'] <= inputs['unique']
                     and material['hits'] <= material['values'] <= inputs['values']),
                f'Invalid endpoint material {n}')
        bindings = rows['tick bindings'].get(n)
        if bindings:
            geometry = rows['tick geometry'].get(n)
            mesh = rows['geometry bindings'].get(n)
            require(geometry and geometry['hits'] and mesh and not mesh['errors']
                    and 0 < bindings['shared'] == bindings['submitted'] <= mesh['submitted']
                    <= mesh['shared'] <= mesh['meshes'] == frame['meshes'] <= frame['draws'],
                    f'Invalid endpoint geometry {n}')
            result['exact'] += int(bool(applied['applied']))
        draw = rows['endpoint draw'].get(n)
        if not draw:
            continue
        pose = rows['pose commands'].get(n)
        following = rows['tick interval'].get(sync + 1)
        require(bindings and pose and following and pose['sync'] == sync
                and 0 < pose['sourced'] <= pose['inside'] <= pose['endpoints'] <= pose['draws'] <= frame['meshes']
                and pose['inside'] <= frame['inside'] <= frame['draws']
                and pose['sourced'] <= frame.get('tick_worlds', 0) + frame.get('derived_worlds', 0)
                and pose['id'] >> 62 in (1, 2) and draw['id'] >> 62 == 2
                and (pose['sourced'] > 1 or (pose['id'], pose['at']) == (draw['id'], draw['at']))
                and frame['first_draw'] <= pose['at'] <= draw['at'] <= frame['last_draw']
                and frame['queued'] <= following['start'] < pose['at'] <= draw['at'] < following['end'],
                f'Invalid paid geometry return {n}')
        result['overlaps'] += 1
        if checked and applied['applied'] and not frame['status']:
            result.update(presented=1, submissions=bindings['submitted'], applications=applied['applied'])
            if not example:
                example = dict(**draw, sync=sync, sequence=lease['sequence'], present_id=present['id'],
                               start=following['start'], end=following['end'])
    require(example, 'No presented paid geometry return inside N+1 on a checked endpoint with paid material')
    return dict(result, example=example, unavailable=dict(Counter(row['reason'] for row in misses.values())))
