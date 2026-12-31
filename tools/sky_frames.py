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
FACING = schema('sky facing', 'sync serial generation projected relative fallback')
LEASE = re.compile(r'Fork sky lease serial=\d+ reason=(movie|page|identity|resources|state)')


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
    pending, ticks, times = {}, {}, []
    presented = False
    for line in log.splitlines():
        if line.startswith('Fork sky page'):
            require(PAGE.fullmatch(line), 'Malformed ' + line)
            row = fields(line)
            require(row['sync'] not in pages and 0 < row['entries'] <= 32 and row['age'] < 30
                    and row['entries'] <= row['parts'] <= 512, 'Invalid ' + line)
            pages[row['sync']] = row
        elif line.startswith(('Fork sky inputs', 'Fork sky geometry', 'Fork sky draws', 'Fork sky fixed', 'Fork sky facing', 'Fork sky lease')):
            kind = line.split()[2]
            pattern = dict(inputs=INPUTS, geometry=GEOMETRY, draws=POSE, fixed=FIXED, facing=FACING, lease=LEASE).get(kind)
            require(pattern and pattern.fullmatch(line) and kind not in pending, 'Malformed or duplicate ' + line)
            if not pending and kind in ('inputs', 'lease'):
                presented = False
            require(presented == (kind in ('geometry', 'draws', 'fixed', 'facing')), 'Misplaced ' + line)
            pending[kind] = fields(line)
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
                require(reason == 'movie' or not g, 'Rejected sky lease was used')
            fixed = pending.get('fixed')
            if fixed:
                require(g and p and fixed['sync'] == f['sync'] and fixed['generation'] == f['generation']
                        and 0 < fixed['count'] <= min(p['count'], g['submitted']), 'Invalid fixed-function receipt')
                totals['fixed'] += fixed['count']
            facing = pending.get('facing')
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
    return dict(totals)
