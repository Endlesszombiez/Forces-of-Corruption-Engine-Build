"""Check sky page ownership and successful graphics returns in a single battle."""
from collections import Counter
import re

import analyze_frame_overlap as overlap
from analyze_scene_reuse import fields
from test_vulkan import require
from tick_assets import schema


PAGE = schema('sky page', 'sync entries parts skipped age')
INPUTS = schema('sky inputs', 'serial frozen lights reads skipped pinned shared uses bypass invalid disabled')
GEOMETRY = schema('sky geometry', 'sync serial generation bound submitted first last')
POSE = schema('sky draws', 'sync serial generation count')
FIXED = schema('sky fixed', 'sync serial generation count')
PROGRAM = schema('sky program', 'sync serial generation planned compiled status begin finish')
PROGRAM = re.compile(PROGRAM.pattern + r'(?: streams=[123])?')
SORTED = schema('sky sorted', 'sync serial generation runs ops draws issued submitted first last')
STATUS = ('', 'open', 'ready', 'incomplete', 'capacity', 'identity', 'pose', 'layout', 'untyped', 'nested', 'fetch')
PACKET = schema('sky packet', 'sync serial generation steps executed transforms')
FETCH = schema('sky fetch', 'sync serial generation uploads completed dynamic screen quads indexed error')
ERRORS = ('', 'uploads', 'binding', 'topology', 'vertex_range', 'index_range', 'index_value', 'layout')
FACING = schema('sky facing', 'sync serial generation projected relative fallback')
ROUTES = schema('sky routes', 'serial issued retired accepted tasks dirty missing changed unmatched overflow')
MATERIALS = schema('sky materials', 'serial bound unique shared values direct misses applied clean refreshed '
                                    'unsupported stale capacity unknown textures')
LEASE = re.compile(r'Fork sky lease serial=\d+ reason=(movie|disjoint|page|identity|resources|state)')


def check_geometry(frame, inputs, row):
    n = frame['serial']
    require(n == row['serial'] == inputs['serial'] and frame['sync'] == row['sync']
            and frame['generation'] == row['generation'] and frame['mode'] == 'worker'
            and frame['producer'] != frame['consumer'] and frame['errors'] == frame['status'] == 0,
            f'Invalid sky ownership {n}')
    require(0 < inputs['shared'] <= inputs['frozen'] and
            0 < row['bound'] == row['submitted'] <= min(inputs['uses'], frame['draws']),
            f'Incomplete sky draws {n}')
    require(frame['first_draw'] <= row['first'] <= row['last'] <= frame['last_draw']
            and (row['bound'] > 1 or row['first'] == row['last']), f'Invalid sky timestamps {n}')


def check_program(frame, geometry, row):
    status = row['status']
    require(0 < status < len(STATUS) and row['serial'] == frame['serial']
            and row['sync'] == frame['sync'] and row['generation'] == frame['generation']
            and row['planned'] <= 32 and (not row['planned'] or geometry and row['planned'] <= geometry['submitted']),
            'Invalid sky program identity or count')
    if not row['begin']:
        require(STATUS[status] == 'capacity' and not (row['planned'] or row['compiled'] or row['finish']),
                'Missing sky preparation interval')
    else:
        require(frame['start'] <= row['begin'] <= row['finish'] <= frame['end']
                and (not geometry or row['finish'] <= geometry['first']), 'Late sky preparation')
    require((STATUS[status] == 'ready' and 0 < row['compiled'] == row['planned'])
            or (STATUS[status] != 'ready' and not row['compiled']), 'Incomplete sky program')
    return STATUS[status]


def validate(log):
    before, ready, after = log.partition('Skirmish battle ready:')
    # The first post-ready view may use the last pre-ready tick.
    pages = {}
    if ready:
        log = after
        last = next((s for s in reversed(before.splitlines()) if s.startswith('Fork sky page ')), None)
        if last:
            require(PAGE.fullmatch(last), 'Malformed initial sky page')
            row = fields(last)
            pages[row['sync']] = row
    report = overlap.analyze(log, 'worker')
    require(overlap.accepted(report) and report['exact_matches'] == report['presented'],
            'Incomplete sky replay timeline')
    totals = Counter()
    previous = None
    writes = set()
    pending, ticks, times, plans = {}, {}, [], []
    presented = False
    for line in log.splitlines():
        if line.startswith('Fork sky page'):
            require(PAGE.fullmatch(line), 'Malformed ' + line)
            row = fields(line)
            require(row['sync'] not in pages and 0 < row['entries'] <= 32 and row['age'] < 30
                    and row['entries'] <= row['parts'] <= 512, 'Invalid ' + line)
            pages[row['sync']] = row
        elif line.startswith(('Fork sky inputs', 'Fork sky geometry', 'Fork sky draws', 'Fork sky fixed', 'Fork sky facing',
                               'Fork sky lease', 'Fork sky routes', 'Fork sky materials', 'Fork sky program', 'Fork sky sorted', 'Fork sky fetch', 'Fork sky packet')):
            kind = line.split()[2]
            pattern = dict(inputs=INPUTS, geometry=GEOMETRY, draws=POSE, fixed=FIXED, facing=FACING, lease=LEASE,
                           routes=ROUTES, materials=MATERIALS, program=PROGRAM, sorted=SORTED, fetch=FETCH, packet=PACKET).get(kind)
            require(pattern and pattern.fullmatch(line) and kind not in pending, 'Malformed or duplicate ' + line)
            if not pending and kind in ('inputs', 'lease'):
                presented = False
            require(presented == (kind in ('geometry', 'draws', 'fixed', 'facing', 'program', 'sorted', 'fetch', 'packet')), 'Misplaced ' + line)
            pending[kind] = fields(line)
        elif line.startswith('Fork scene miss ') and line.endswith(' reason=resource_write'):
            write = fields(line)
            writes.add((write['serial'], write['sync']))
        elif match := overlap.TICK.fullmatch(line):
            sync, start, end = map(int, match.groups())
            require(sync not in ticks, 'Duplicate tick interval')
            ticks[sync] = start, end
        elif overlap.PRESENT.fullmatch(line):
            require(not presented or not pending, 'Sky records crossed display boundary')
            presented = True
        elif overlap.FRAME.fullmatch(line):
            f = fields(line)
            require(presented and all(r['serial'] == f['serial'] for r in pending.values()),
                    'Mismatched sky replay')
            presented = False
            g, i, p = (pending.get(k) for k in ('geometry', 'inputs', 'draws'))
            if 'lease' in pending:
                reason = pending['lease']['reason']
                totals[reason] += 1
                require(reason in ('movie', 'disjoint') or not g, 'Rejected sky lease was used')
                if reason == 'disjoint':
                    require(previous and previous['serial'] + 1 == f['serial']
                            and previous['sync'] == f['sync'] and previous['generation'] == f['generation']
                            and (previous['serial'], previous['sync']) in writes,
                            'Missing adjacent movie write for sky materials')
            previous = f if g and 'lease' not in pending else None
            routes = pending.get('routes')
            if routes:
                require(routes['issued'] == routes['retired'] and routes['tasks'] <= routes['issued'],
                        'Unretired or invalid sky tasks')
                totals['routed'] += routes['tasks']
                totals['retired'] += routes['retired']
                for key in ('dirty', 'missing', 'changed', 'unmatched', 'overflow'):
                    totals['routes_' + key] += routes[key]
            material = pending.get('materials')
            if material:
                require(i and ('lease' not in pending or pending['lease']['reason'] == 'disjoint') and f['sync'] in pages
                        and material['direct'] <= material['unique'] <= material['values']
                        and material['unique'] + material['shared'] == material['bound']
                        and material['clean'] + material['refreshed'] <= material['applied'],
                        'Invalid sky material application')
                failures = ('misses', 'unsupported', 'stale', 'capacity', 'unknown', 'textures')
                require(material['bound'] + sum(material[k] for k in failures) == i['shared'],
                        'Unaccounted sky material')
                for key in ('bound', 'unique', 'values', 'direct', 'applied', 'clean', 'refreshed', *failures):
                    totals['material_' + key] += material[key]
            elif i:
                totals['without_material_page'] += i['shared']
            fixed = pending.get('fixed')
            if fixed:
                require(g and p and fixed['sync'] == f['sync'] and fixed['generation'] == f['generation']
                        and 0 < fixed['count'] <= min(p['count'], g['submitted']), 'Invalid fixed-function receipt')
                totals['fixed'] += fixed['count']
            facing = pending.get('facing')
            program = pending.get('program')
            stream = pending.get('sorted')
            require(not stream or program and program.get('streams'), 'Orphan sky stream')
            packet = pending.get('packet')
            require(not packet or program and program.get('streams') == 3, 'Orphan sky packet')
            fetch = pending.get('fetch')
            require(not fetch or program and program.get('streams') in (2, 3), 'Orphan sky fetch')
            if program:
                status = check_program(f, g, program)
                require(status != 'fetch' or fetch, 'Unexplained sky fetch rejection')
                if program.get('streams') == 3:
                    require(bool(packet) == (status == 'ready'), 'Missing or unexpected sky packet')
                    if packet:
                        require(packet['sync'] == f['sync'] and packet['generation'] == f['generation']
                                and g and stream and fetch and (fixed['count'] if fixed else 0) <= packet['transforms'] <= 32
                                and packet['steps'] == packet['executed'] <= 256 and packet['steps'] ==
                                g['submitted'] + stream['runs'] + fetch['completed'] + packet['transforms'],
                                'Incomplete sky packet')
                        totals.update(packets=1, packet_steps=packet['steps'], packet_transforms=packet['transforms'])
                if program.get('streams') in (2, 3):
                    require(bool(fetch) == (status in ('ready', 'fetch')), 'Missing or unexpected sky fetch')
                if fetch:
                    require(fetch['sync'] == f['sync'] and fetch['generation'] == f['generation'],
                            'Wrong sky fetch identity')
                    if status == 'fetch':
                        require(0 < fetch['error'] < len(ERRORS) and not any(
                            fetch[k] for k in ('uploads', 'completed', 'dynamic', 'screen', 'quads', 'indexed')),
                            'Invalid rejected sky fetch')
                        totals['fetch_error_' + ERRORS[fetch['error']]] += 1
                    else:
                        require(stream and not fetch['error'] and fetch['uploads'] == fetch['completed'] <= 32
                                and fetch['dynamic'] + fetch['screen'] == stream['submitted']
                                and fetch['quads'] + fetch['indexed'] <= fetch['dynamic']
                                and bool(fetch['dynamic']) + bool(fetch['indexed']) <= fetch['uploads'],
                                'Incomplete sky fetch')
                        totals['fetch_frames'] += 1
                        for key in ('completed', 'dynamic', 'screen', 'quads', 'indexed'):
                            totals['fetch_' + key] += fetch[key]
                if program.get('streams'):
                    require(bool(stream) == (status == 'ready'), 'Missing or rejected sky stream')
                    if stream:
                        require(g and i and i['uses'] == g['submitted'] and i['frozen'] == i['shared']
                                and not any(i[k] for k in ('pinned', 'bypass', 'invalid', 'disabled', 'skipped')),
                                'Incomplete sky mesh coverage')
                if stream:
                    require(stream['sync'] == f['sync'] and stream['generation'] == f['generation']
                            and stream['runs'] == stream['issued'] <= 128
                            and stream['runs'] <= stream['ops'] <= 2048
                            and bool(stream['runs']) == bool(stream['ops'])
                            and stream['submitted'] == stream['draws'] <= stream['ops']
                            and g and g['submitted'] + stream['submitted'] <= f['draws'],
                            'Incomplete sky stream')
                    if stream['draws']:
                        require(program['finish'] <= stream['first'] <= stream['last'] <= f['last_draw']
                                and f['first_draw'] <= stream['first']
                                and (stream['draws'] > 1 or stream['first'] == stream['last']),
                                'Invalid sky stream timestamps')
                    else:
                        require(stream['first'] == stream['last'] == 0, 'Invented sky stream timestamps')
                    totals.update(stream_frames=1, stream_runs=stream['runs'], stream_ops=stream['ops'],
                                  stream_draws=stream['submitted'])
                if status == 'ready':
                    plans.append(((f['sync'] + 1) & 0xffffffff, program['begin'], program['finish']))
                fixed_count = fixed['count'] if fixed else 0
                direct = p['count'] if p else 0
                oriented = facing['projected'] + facing['relative'] if facing else 0
                if status == 'ready':
                    count = program['compiled']
                    require(g and 0 < count == program['planned']
                            and count + fixed_count == g['submitted'] == direct + oriented,
                            'Partial graphics sky program')
                else:
                    require(not program['compiled'] and direct == fixed_count and not oriented,
                            'Rejected sky program reported programmable pose draws')
                totals['program_' + status] += 1
                totals['compiled'] += program['compiled']
            elif g:
                totals['without_program'] += 1
            pending.clear()
            if facing:
                oriented = facing['projected'] + facing['relative']
                require(facing['generation'] == f['generation'] and facing['sync'] == f['sync']
                        and oriented + facing['fallback'] > 0
                        and oriented <= f.get('derived_worlds', 0)
                        and (not oriented or g and oriented <= g['submitted'])
                        and i and oriented + facing['fallback'] <= i['uses'],
                        'Invalid camera-dependent sky submission')
                totals.update({k: facing[k] for k in ('projected', 'relative', 'fallback')})
            if p:
                require(p['sync'] == f['sync'] and p['generation'] == f['generation']
                        and 0 < p['count'] <= f.get('tick_worlds', 0), 'Invalid sky pose receipts')
                totals['poses'] += p['count']
            if i:
                require(i['lights'] <= i['frozen'] == i['pinned'] + i['shared'] + i['invalid'] + i['disabled'],
                        'Invalid sky task count')
                totals.update({k: i[k] for k in ('frozen', 'pinned', 'shared', 'skipped', 'bypass', 'uses')})
            else:
                totals['missing_inputs'] += 1
            if g:
                require(i and f['sync'] in pages, 'Missing sky inputs or page')
                check_geometry(f, i, g)
                totals['frames'] += 1
                totals['submitted'] += g['submitted']
                if facing and p and not (i['pinned'] or i['invalid'] or i['disabled'] or i['bypass']):
                    count = facing['projected'] + facing['relative'] + p['count']
                    require(count <= g['submitted'], 'Sky submissions counted twice')
                    if count == g['submitted'] == i['uses'] and not facing['fallback']:
                        totals['covered'] += 1
                if f['inside']:
                    times.append((f['sync'] + 1, g))
            else:
                totals['no_shared_draws'] += 1
    require(not pending and totals['submitted'] and totals['poses'], 'Incomplete sky coverage')
    for sync, row in times:
        start, end = ticks[sync & 0xffffffff]
        if start < row['first'] < end or start < row['last'] < end:
            totals['inside'] += 1
    for sync, begin, finish in plans:
        totals['preparation_ns'] += finish - begin
        if sync in ticks:
            start, end = ticks[sync]
            duration = max(0, min(end, finish) - max(start, begin))
            totals['preparation_overlaps'] += int(duration > 0)
            totals['preparation_overlap_ns'] += duration
        else:
            totals['without_next_interval'] += 1
    return dict(totals)
