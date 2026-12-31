"""Join one-use tick resources, checked visibility and paid geometry returns inside N+1."""
from collections import Counter
import re

from analyze_frame_overlap import BORROWED, FRAME, PRESENT, STORAGE, TICK
from analyze_pose_commands import POSE
from analyze_scene_reuse import fields
from analyze_view_snapshot import LIST, VIEW
from phase_blocks import BLOCK, GROUPS, PHASE, SORTED
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import ASSETS, BINDINGS, GEOMETRY, INPUTS, LEASE, MATERIAL, MESH, schema


ENDPOINT = schema('endpoint assets', 'serial sequence sync generation')
APPLIED = schema('endpoint material', 'serial applied')
DRAW = schema('endpoint draw', 'serial id at')
UNAVAILABLE = re.compile(r'Fork endpoint unavailable serial=[0-9]+ '
                         r'reason=(?:scene|collection|identity|device|resources|mapping|tape)')
PATTERNS = {
    'removal collection': schema('removal collection', 'serial sequence pending'),
    'endpoint unavailable': UNAVAILABLE,
    'endpoint order': schema('endpoint order', 'serial groups'),
    'endpoint compiler': schema('endpoint compiler', 'serial planned compiled submitted layout identity capacity '
                                                     'begin end first last'),
    'endpoint objects': schema('endpoint objects', 'serial complete phase matrices affine eyes lights triples '
                                                   'dynamic retained unsupported unresolved first last'),
    'endpoint phase': schema('endpoint phase', 'serial id at'),
    'opaque groups': GROUPS, 'phase blocks': BLOCK, 'owned phase': PHASE, 'sorted state': SORTED,
    'endpoint rebound': schema('endpoint rebound', 'serial prior revision'),
    'visibility rebound': schema('visibility rebound', 'serial tree visible revision'),
    'scene retired': schema('scene retired', 'serial groups'),
    'endpoint assets': ENDPOINT, 'endpoint material': APPLIED, 'endpoint draw': DRAW,
    'tick assets': ASSETS, 'tick lease': LEASE, 'tick material': MATERIAL,
    'tick geometry': GEOMETRY, 'tick bindings': BINDINGS, 'material inputs': INPUTS,
    'geometry bindings': MESH, 'visibility sync=': LIST, 'pose commands': POSE,
    'tick interval': TICK, 'present ': PRESENT, 'replay ': FRAME, 'frame storage': STORAGE,
    'borrowed geometry': BORROWED, 'view snapshot': VIEW, 'resample ': RESAMPLE,
}
# Stream just the relevant records. Avoid another splitlines copy of a long battle.
ROWS = re.compile(r'^Fork (' + '|'.join(PATTERNS) + r'|endpoint |visibility mismatch).*$', re.M)


def _validate_compiler(row, frame, bindings, pose, following, totals):
    serial, planned, submitted = row['serial'], row['planned'], row['submitted']
    begin, end, first, last = (row[k] for k in ('begin', 'end', 'first', 'last'))
    require(planned == row['compiled'] + row['layout'] + row['identity']
            and row['identity'] in (0, planned) and submitted == row['compiled'],
            f'Invalid endpoint compiler counts {serial}')
    # A capacity miss never became part of the plan. There may be no
    # preparation command at all when every reservation failed.
    require((frame['start'] <= begin <= end <= frame['end']) if planned else (begin == end == 0),
            f'Invalid endpoint compiler interval {serial}')
    if planned:
        require(bindings and planned <= bindings['submitted'], f'Unbacked compiler plan {serial}')
    if submitted:
        require(bindings and pose and pose['sync'] == frame['sync']
                and submitted <= bindings['submitted'] and submitted <= pose['endpoints']
                <= pose['draws'] <= frame['meshes'], f'Unbacked compiler submissions {serial}')
        # Stamped separately just before Note_Draw. Neither stamp is
        # necessarily the endpoint draw selected by the replay audit.
        require(max(frame['first_draw'], end) <= first <= last <= frame['last_draw']
                and (submitted > 1 or first == last), f'Invalid compiler returns {serial}')
    else:
        require(first == last == 0, f'Unexpected compiler returns {serial}')

    for key in ('planned', 'compiled', 'submitted', 'layout', 'identity', 'capacity'):
        totals[key] += row[key]
    totals['duration_ns'] += end - begin
    if submitted and following:
        start, stop = following['start'], following['end']
        require(frame['queued'] <= start <= stop, f'Invalid compiler next tick {serial}')
        first_inside, last_inside = start < first < stop, start < last < stop
        totals['first_inside'] += first_inside
        totals['last_inside'] += last_inside
        totals['either_inside'] += first_inside or last_inside


def _validate_objects(row, compiler, phase, following, totals):
    serial, complete = row['serial'], row['complete']
    require(complete + row['unsupported'] + row['unresolved'] == compiler['planned'] - compiler['identity']
            and row['phase'] <= complete <= compiler['submitted'], f'Invalid endpoint object counts {serial}')
    if row['phase']:
        require(phase and phase['closed'] and row['phase'] <= phase['meshes'],
                f'Unbacked endpoint object phase {serial}')
    matrices, affine = row['matrices'], row['affine']
    eyes, lights, triples = row['eyes'], row['lights'], row['triples']
    require(complete <= matrices <= 3 * complete and affine <= complete
            and eyes <= complete and triples <= lights <= complete, f'Invalid endpoint channels {serial}')
    # A three-register affine matrix omits one float4. A packed light
    # shares its fourth lane with a retained material scalar.
    lanes = 16 * matrices - 4 * affine + 4 * (eyes + lights) - triples
    require(row['dynamic'] == lanes and (lanes + row['retained']) % 4 == 0
            and lanes + row['retained'] <= 1020 * complete,
            f'Invalid endpoint object lanes {serial}')
    first, last = row['first'], row['last']
    if complete:
        require(compiler['first'] <= first <= last <= compiler['last'] and (complete > 1 or first == last),
                f'Invalid endpoint object returns {serial}')
        if following:
            totals['either_inside'] += any(following['start'] < stamp < following['end'] for stamp in (first, last))
    else:
        require(first == last == 0, f'Unexpected endpoint object returns {serial}')
    for key in ('complete', 'phase', 'matrices', 'affine', 'eyes', 'lights', 'triples', 'dynamic', 'retained',
                'unsupported', 'unresolved'):
        totals[key] += row[key]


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
        elif kind in ('visibility sync=', 'visibility rebound'):
            key = key, row['tree']
        elif kind == 'endpoint assets':
            require(key and latest and row['sequence'] and row['generation']
                    and all(row[k] == latest[k] for k in ('sequence', 'sync', 'generation'))
                    and rows['tick lease'].get(key) == row, 'Unleased endpoint ' + line)
        elif kind in ('endpoint material', 'endpoint draw', 'endpoint rebound', 'endpoint order', 'endpoint phase',
                      'endpoint compiler', 'endpoint objects'):
            require(key in rows['endpoint assets'], 'Orphaned endpoint receipt ' + line)
        require(key not in rows[kind], 'Duplicate endpoint evidence ' + line)
        rows[kind][key] = row

    compilers = rows['endpoint compiler']
    if compilers:
        require(compilers.keys() == rows['endpoint assets'].keys(), 'Missing endpoint compiler')
        totals = Counter(first_inside=0, last_inside=0, either_inside=0)
    objects = rows['endpoint objects']
    if objects:
        require(objects.keys() == compilers.keys(), 'Missing endpoint object or compiler receipt')
        object_totals = Counter(either_inside=0)
    removals = rows['removal collection']
    for n, pending in removals.items():
        lease = rows['endpoint assets'].get(n)
        require(pending['pending'] and pending['sequence'] and n in rows['replay ']
                and (not lease or pending['sequence'] == lease['sequence']),
                f'Unverified removal collection {n}')
    misses = rows['endpoint unavailable']
    require(misses.keys().isdisjoint(rows['tick lease']) and misses.keys() <= rows['replay '].keys(),
            'Missing frame or conflicting lease on an unavailable endpoint')
    result = Counter(leases=len(rows['endpoint assets']), checked=0, exact=0, overlaps=0,
                     presented=0, submissions=0, applications=0)
    result['pending'] = len(removals)
    result['pending_leases'] = len(removals.keys() & rows['endpoint assets'].keys())
    result['pending_presented'] = 0
    result['rebound'] = result['rebound_presented'] = 0
    result['worker_orders'] = result['closed_phases'] = result['phase_presented'] = 0
    example = phase_example = None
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
        bridge = rows['endpoint rebound'].get(n)
        if bridge:
            prior = rows['replay '].get(n - 1)
            drain = rows['scene retired'].get(n - 1)
            display = rows['present '].get(prior.get('present_id')) if prior else None
            require(prior and drain and display and prior['sync'] == display['sync'] == sync
                    and all(prior[k] == frame[k] for k in ('generation', 'producer', 'consumer', 'mode'))
                    and prior['display'] == display['id'] == present['id'] - 1
                    and prior['status'] == display['status'] in (0, 141953144) and not prior['errors']
                    and 0 < prior['queued'] <= prior['start'] <= prior['first_draw'] <= prior['last_draw']
                    <= prior['end'] <= display['at'] <= frame['queued']
                    and 0 < drain['groups'] == bridge['revision'] - bridge['prior'],
                    f'Unproved particle removal {n}')
            result['rebound'] += 1
        for i in (0, 1):
            eye = rows['visibility sync='].get((n, i))
            rechecked = rows['visibility rebound'].get((n, i))
            require((not bridge and not rechecked) or
                    (bridge and rechecked and eye and rechecked['revision'] == bridge['revision']
                     and rechecked['visible'] == eye['visible']), f'Unverified live tree {n}/{i}')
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
        pose = rows['pose commands'].get(n)
        following = rows['tick interval'].get(sync + 1)
        phase = rows['owned phase'].get(n)
        if compilers:
            verified = checked and applied['applied'] and not frame['status'] and n in rows['endpoint draw']
            interval = following if verified else None
            _validate_compiler(compilers[n], frame, bindings, pose, interval, totals)
            if objects:
                _validate_objects(objects[n], compilers[n], phase, interval, object_totals)
        order = rows['endpoint order'].get(n)
        groups = rows['opaque groups'].get(n)
        block = rows['phase blocks'].get(n)
        state = rows['sorted state'].get(n)
        if order:
            require(not state or not any(state[k] for k in ('source', 'sample', 'saved', 'reused', 'borrowed')),
                    f'Dependent endpoint ordering {n}')
            if order['groups']:
                require(groups and not groups['sorted'] and groups['thread'] not in
                        (0, frame['producer'], frame['consumer']) and
                        order['groups'] <= groups['groups'] <= groups['tasks'] and groups['accepted'],
                        f'Invalid endpoint ordering {n}')
                result['worker_orders'] += order['groups']
            if phase and phase['closed']:
                require(groups and block and not phase['errors'] and not phase['conflicts']
                        and block['compiled'] == block['submitted'] == phase['closed']
                        == phase['began'] == phase['ended'] <= groups['accepted']
                        and phase['meshes'] == phase['expected'] <= groups['closed']
                        and frame['first_draw'] <= phase['first'] <= phase['last'] <= frame['last_draw'],
                        f'Invalid endpoint phase {n}')
                result['closed_phases'] += phase['closed']
        draw = rows['endpoint draw'].get(n)
        marked = rows['endpoint phase'].get(n)
        require(not marked or draw, f'Unbacked phase return {n}')
        if not draw:
            continue
        require(bindings and pose and following and pose['sync'] == sync
                and 0 < pose['sourced'] <= pose['inside'] <= pose['endpoints'] <= pose['draws'] <= frame['meshes']
                and pose['inside'] <= frame['inside'] <= frame['draws']
                and pose['sourced'] <= frame.get('tick_worlds', 0) + frame.get('derived_worlds', 0)
                and pose['id'] >> 62 in (1, 2) and draw['id'] >> 62 == 2
                and (pose['sourced'] > 1 or (pose['id'], pose['at']) == (draw['id'], draw['at']))
                and frame['first_draw'] <= pose['at'] <= draw['at'] <= frame['last_draw']
                and frame['queued'] <= following['start'] < pose['at'] <= draw['at'] < following['end'],
                f'Invalid paid geometry return {n}')
        if marked:
            require(order and phase and phase['closed'] and marked['id'] >> 62 == 2
                    and phase['first'] <= marked['at'] <= phase['last']
                    and draw['at'] <= marked['at'] < following['end']
                    and (pose['sourced'] > 1 or marked == draw), f'Invalid phase draw {n}')
        result['overlaps'] += 1
        if checked and applied['applied'] and not frame['status']:
            result['pending_presented'] += int(n in removals)
            result['rebound_presented'] += int(bool(bridge))
            if marked and order['groups']:
                result['phase_presented'] += 1
                if not phase_example or (bridge and not phase_example['rebound']):
                    phase_example = dict(**marked, sync=sync, sequence=lease['sequence'], present_id=present['id'],
                                         start=following['start'], end=following['end'], rebound=bool(bridge),
                                         meshes=phase['meshes'], worker=groups['thread'], groups=order['groups'])
            result.update(presented=1, submissions=bindings['submitted'], applications=applied['applied'])
            if not example:
                example = dict(**draw, sync=sync, sequence=lease['sequence'], present_id=present['id'],
                               start=following['start'], end=following['end'])
    if rows['endpoint order']:
        require(rows['endpoint assets'].keys() == rows['endpoint order'].keys(), 'Missing endpoint order')
    require(example, 'No presented paid geometry return inside N+1 on a checked endpoint with paid material')
    proof = dict(result, example=example, phase_example=phase_example,
                 unavailable=dict(Counter(row['reason'] for row in misses.values())))
    if compilers:
        proof['compiler'] = dict(totals)
    if objects:
        proof['objects'] = dict(object_totals)
    return proof


def fixed_camera(log, start, stop, verify=False, *, require_prefix=False, require_closed=False):
    """Keep whole primary displays in [start, stop), including their next paid tick.

    Instant Action has no translated-camera contract. Verify publication, draw and
    display identities directly. Run the ordinary replay and motion gates separately.
    """
    from tick_shadow_orders import validate as verify_sun

    selected = {}
    for match in re.finditer(r'^Fork replay .*$', log, re.M):
        line = match[0]
        require(FRAME.fullmatch(line), 'Malformed replay ' + line)
        row = fields(line)
        if start <= row['sync'] < stop:
            require(row['serial'] not in selected, 'Duplicate primary replay')
            selected[row['serial']] = row
    require(selected and start < stop, 'Missing primary replays')
    # A prior asset lease belongs to the same sync. Select by serial, not
    # line range, since publication N+1 can precede the receipt for N.
    kept = []
    for match in re.finditer(r'^Fork .*$', log, re.M):
        line = match[0]
        if (line.startswith(('Fork visibility mismatch', 'Fork replay failure')) or
                (line.startswith(('Fork sun ', 'Fork shadow ')) and 'reason=mismatch' in line)):
            raise RuntimeError(line)
        if line.startswith(('Fork tick assets ', 'Fork tick interval ', 'Fork present ')):
            row = fields(line)
            if start <= row['sync'] < stop + int(line.startswith('Fork tick interval ')):
                kept.append(line)
            continue
        if not (ROWS.match(line) or line.startswith(('Fork sun ', 'Fork bounds ', 'Fork closed '))):
            continue
        row = fields(line)
        require('serial' in row, 'Missing serial ' + line)
        if row['serial'] in selected:
            kept.append(line)
    play = '\n'.join(kept)
    proof = coverage(play)
    print('Primary endpoint evidence', proof, flush=True)
    require(proof['worker_orders'] and proof['phase_presented'], 'Missing fixed-camera phase return')
    require(proof['pending_presented'], 'No checked geometry overlap during pending removal')
    proof['shadows'] = verify_sun(play, verify=verify, require_prefix=require_prefix,
                                  require_closed=require_closed)
    return proof
