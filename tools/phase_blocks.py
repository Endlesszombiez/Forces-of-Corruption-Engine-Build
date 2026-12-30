"""Check ordered opaque blocks and their same-tick, GPU-pinned resamples."""
from collections import Counter

from analyze_frame_overlap import FRAME, PRESENT, STORAGE, TICK
from analyze_scene_reuse import fields
from analyze_view_snapshot import VIEW
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import LEASE, schema


BLOCK = schema('phase blocks', 'serial compiled capacity submitted sampled meshes')
PHASE = schema('owned phase', 'serial offered closed partial unknown nested expected began ended meshes '
               'states geometry retained resources inherited first_use conflicts first last errors')
GROUPS = schema('opaque groups', 'serial thread sealed offered attempts accepted groups tasks sorted busy '
                'unsupported late invalid changed capacity local closed phase skin material technique registry')


ORDER_COUNTS = 'published reused changed missing tasks direct permuted stale'
ORDER = schema('section order', 'serial source ' + ORDER_COUNTS)
SORTED = schema('sorted state', 'sync serial source sample saved reused permuted missed planned applied '
                'borrowed bytes pins fallback')
PROGRAM_COUNTS = 'offered missing shape empty matched submitted states calls patches meshes'
PROGRAM = schema('phase programs', 'serial source ' + PROGRAM_COUNTS + ' first last')
LAYOUT_COUNTS = 'planned exact fallback capacity bound submitted failed'
LAYOUT = schema('rigid layouts', 'serial ' + LAYOUT_COUNTS)
SLOT_COUNTS = 'planned submitted static projected failed bytes'
SLOTS = schema('phase slots', 'serial source ' + SLOT_COUNTS + ' first last')
MOTION = schema('slot motion', 'serial projected_first projected_last moved moving_first moving_last')


def validate(gameplay: str):
    return _audit(gameplay, check_programs=False)


def validate_order(gameplay: str):
    """Verify prior section permutations applied to live translated groups."""
    return _audit(gameplay, check_programs=False, check_order=True)


def validate_programs(gameplay: str):
    """Audit translated state programs only after all original and sampled blocks pass."""
    return _audit(gameplay, check_programs=True)


def validate_slots(gameplay: str, require_projected=False, require_layouts=False):
    """Strict coverage requires a presented moving slot during the next tick."""
    return _audit(gameplay, check_programs=False, check_slots=True, require_projected=require_projected,
                  require_layouts=require_layouts)


def _subset(n, kind, parent, total, count, first, last):
    """Each excluded endpoint needs a draw outside the subset."""
    if not count:
        require(first == last == 0, f'Unexpected {kind} timestamps {n}')
    else:
        require(0 < parent[0] <= first <= last <= parent[1]
                and (count > 1 or first == last)
                and (first > parent[0]) + (last < parent[1]) <= total - count,
                f'Invalid {kind} timestamps {n}')
    return first, last


def _audit(gameplay, check_programs, check_slots=False, require_projected=False, require_layouts=False,
           check_order=False):
    blocks, phases, groups, leases, frames, presents, samples, storage, views = ({} for _ in range(9))
    records = (
        ('phase blocks', BLOCK, blocks), ('owned phase', PHASE, phases), ('opaque groups', GROUPS, groups),
        ('tick lease', LEASE, leases), ('replay', FRAME, frames), ('present', PRESENT, presents),
        ('resample', RESAMPLE, samples), ('frame storage', STORAGE, storage), ('view snapshot', VIEW, views),
    )
    programs, slots, motion, ticks, layouts = {}, {}, {}, {}, {}
    if check_slots or check_programs:
        records += (('tick interval', TICK, ticks),)
    if check_slots:
        records += (('phase slots', SLOTS, slots), ('slot motion', MOTION, motion), ('rigid layouts', LAYOUT, layouts))
    if check_programs:
        records += (('phase programs', PROGRAM, programs),)
    if check_order:
        orders, states = {}, {}
        records += (('section order', ORDER, orders), ('sorted state', SORTED, states))
    previous, last = {}, None
    for line in gameplay.splitlines():
        for name, pattern, table in records:
            if not line.startswith('Fork ' + name + ' '):
                continue
            require(pattern.fullmatch(line), 'Malformed ' + line)
            row = fields(line)
            key = row['id' if table is presents else 'sync' if table is ticks else 'serial']
            require(key not in table, 'Duplicate ' + line)
            table[key] = row
            if table is frames:
                previous[key], last = last, key
            break

    totals = Counter(presented=0, occluded=0, sources=0, samples=0)

    def worker(serial):
        f = frames.get(serial)
        p = presents.get(f.get('present_id')) if f else None
        require(serial and f and p and p['id'] and f['mode'] == 'worker' and not f['errors']
                and f['producer'] and f['consumer'] and f['producer'] != f['consumer'] and f.get('generation')
                and f['sync'] == p['sync'] and f['status'] == p['status'] in (0, 141953144)
                and 0 < f.get('meshes', 0) <= f['draws'] <= f['commands']
                and 0 < f['queued'] <= f['start'] <= f['first_draw'] <= f['last_draw'] <= f['end'] <= p['at'],
                f'Invalid phase block worker {serial}')
        return f

    # Keep the ordinary pass accounting independent of the timing of the next tick.
    originals = set()
    slot_sources = {row['source'] for row in slots.values()}
    for n, phase in phases.items():
        if check_slots and n not in slot_sources:
            continue
        f, g, lease = worker(n), groups.get(n), leases.get(n)
        count, meshes = phase['closed'], phase['expected']
        require(n not in samples and g and lease and lease['sequence'] and lease['sync'] == f['sync']
                and lease['generation'] == f['generation'] and g['thread'] not in (0, f['producer'], f['consumer'])
                and 0 < phase['offered'] <= g['accepted']
                and phase['offered'] == count + phase['partial'] + phase['unknown'] + phase['nested']
                and count == phase['began'] == phase['ended'] and not phase['conflicts'] and not phase['errors']
                and meshes == phase['meshes'] <= min(g['closed'], f['meshes'])
                and 3 * meshes == phase['geometry'] + phase['retained'] and phase['geometry'] >= 3 * count
                and phase['inherited'] <= phase['resources'] <= phase['states'] and phase['first_use'] <= phase['geometry'],
                f'Invalid block phase {n}')
        if not count:
            require(not (meshes or phase['states'] or phase['first'] or phase['last']), f'Partial block {n}')
            continue
        b = blocks.get(n)
        require(b and count == b['compiled'] == b['submitted'] and not (b['sampled'] or b['meshes'])
                and count <= meshes and f['first_draw'] <= phase['first'] <= phase['last'] <= f['last_draw'],
                f'Incomplete original blocks {n}')
        originals.add(n)

    def translated(n, src):
        view, f, arena = views.get(n), worker(n), storage.get(n)
        require(view and n not in samples and src == view['source'] == previous[n] == n - 1
                and src not in samples and src not in views and src not in storage and not view['errors']
                and all(view[k] == f[k] for k in ('sync', 'present_id', 'status')),
                f'Invalid translated phase view {n}')
        old = worker(src)
        require(leases.get(n) and leases.get(src) and leases[n]['sequence']
                and all(leases[src][k] == leases[n][k] for k in ('sync', 'generation', 'sequence'))
                and all(leases[n][k] == f[k] for k in ('sync', 'generation'))
                and all(old[k] == f[k] for k in ('producer', 'consumer', 'sync', 'generation'))
                and old['present_id'] + 1 == f['present_id'] and presents[old['present_id']]['at'] <= f['queued']
                and arena and arena['pinned'] == old['bytes'] > 0 and arena['own'] == f['bytes'] > 0,
                f'Unpinned translated phase source {n}')
        return view, f

    if check_order:
        return _check_order(orders, states, groups, views, originals, blocks, phases, worker, translated)

    def observe(result, f, span, prefix=''):
        # Only distinct observed mesh returns count, never the span between them.
        tick = ticks.get(f['sync'] + 1)
        hits = 0
        if tick and f['inside']:
            hits = sum(tick['start'] < at < tick['end'] for at in set(span))
        result[prefix + 'returns_inside'] += hits
        result[prefix + 'overlapping'] += bool(hits)

    if check_slots:
        # Older traces have no motion records. Once present, require the
        # complete set including static-only and occluded destinations.
        if motion or require_projected:
            require(motion.keys() == slots.keys(), 'Missing or unexpected slot motion')
        result = Counter(views=len(slots), presented=0, occluded=0, overlapping=0, returns_inside=0)
        if motion:
            for status in ('presented_', 'occluded_'):
                for key in ('projected', 'moved', 'returns_inside', 'overlapping',
                            'moving_returns_inside', 'moving_overlapping'):
                    result[status + key] = 0
        for n, row in slots.items():
            src = row['source']
            require(src in originals and not blocks[src]['capacity'], f'Missing compiled slot source {n}')
            view, f = translated(n, src)
            # A prefix may already have captured exact draw slots when a later
            # command rejects the enclosing phase or changes the program shape.
            count, projected = row['submitted'], row['projected']
            require(0 < row['planned'] == count == row['static'] + projected
                    and not row['failed'] and count <= view['meshes'] <= f['meshes']
                    and projected <= view['poses'] <= view['meshes'] - row['static']
                    and view['moved'] <= view['poses'],
                    f'Incomplete translated slot submissions {n}')
            size = row['bytes']
            # Static slots can borrow the full upload. Projected slots
            # retain at least one four-register view or clip matrix.
            require(size % 16 == 0 and 64 * projected <= size <= min(f['bytes'], 255 * 16 * count),
                    f'Invalid slot oracle size {n}')
            require(f['first_draw'] <= row['first'] <= row['last'] <= f['last_draw']
                    and (count > 1 or row['first'] == row['last']), f'Invalid slot timestamps {n}')
            result.update({k: row[k] for k in SLOT_COUNTS.split()})
            status = 'occluded' if f['status'] else 'presented'
            result[status] += count
            span = row['first'], row['last']
            observe(result, f, span)
            if motion or f['status']:
                observe(result, f, span, status + '_')
            if motion:
                m = motion[n]
                moved = m['moved']
                require(moved <= min(projected, view['moved']), f'Invalid slot movement {n}')
                projected_span = _subset(n, 'projected', span, count, projected,
                                         m['projected_first'], m['projected_last'])
                moving_span = _subset(n, 'moving', projected_span, projected, moved,
                                      m['moving_first'], m['moving_last'])
                result[status + '_projected'] += projected
                result[status + '_moved'] += moved
                observe(result, f, moving_span, status + '_moving_')
        require(result['presented'], 'Missing presented translated slots')
        if layouts or require_layouts:
            for n, row in layouts.items():
                f = worker(n)
                planned, bound = row['planned'], row['bound']
                require((planned or bound) and not (planned and bound) and not row['capacity']
                        and planned == row['exact'] + row['fallback'] and planned <= f['meshes']
                        and bound == row['submitted'] and not row['failed']
                        and leases.get(n) and leases[n]['sequence']
                        and all(leases[n][k] == f[k] for k in ('generation', 'sync')),
                        f'Incomplete rigid layout {n}')
                if planned:
                    require(n not in samples and n not in views and n not in slots, f'Dependent source {n}')
                else:
                    slot = slots.get(n)
                    require(slot and bound <= slot['projected']
                            and bound <= layouts.get(slot['source'], {}).get('exact', 0),
                            f'Unproven rigid draw slot {n}')
                    if not f['status']:
                        result['layout_presented'] += bound
                result.update({'layout_' + k: row[k] for k in LAYOUT_COUNTS.split()})
            require(result['layout_presented'], 'Missing presented rigid layout')
        if require_projected:
            require(result['presented_projected'] and result['presented_moving_returns_inside'],
                    'Missing presented moving projected slot during the next tick')
        return dict(result)

    # Require the receipt even if every block on the second display went missing.
    reused = {n for n, s in samples.items() if s['source'] in originals}
    require(blocks.keys() == originals | reused, 'Missing or unexpected phase blocks')
    for n, b in blocks.items():
        require(not b['capacity'], f'Uncompiled phase block {n}')
        f = frames[n] if n in originals else worker(n)
        totals['occluded' if f['status'] else 'presented'] += 1
        totals.update({k: v for k, v in b.items() if k != 'serial'})
        if n in originals:
            totals['sources'] += 1
            continue
        s, arena = samples[n], storage.get(n)
        src = s['source']
        old = frames[src]
        require(src == previous[n] == n - 1 and src not in views and src not in storage
                and n not in views and n not in leases and not s['errors']
                and all(s[k] == f[k] for k in ('sync', 'status', 'present_id'))
                and all(f[k] == old[k] for k in ('sync', 'generation', 'producer', 'consumer'))
                and f['present_id'] == old['present_id'] + 1 and presents[old['present_id']]['at'] <= f['queued']
                and arena and arena['pinned'] == old['bytes'] > 0 and 0 < arena['own'] < f['bytes'] <= arena['own'] + arena['pinned']
                and not (b['compiled'] or b['submitted']) and b['sampled'] == blocks[src]['compiled']
                and b['meshes'] == phases[src]['expected'] <= f['meshes'], f'Invalid sampled blocks {n}')
        totals['samples'] += 1
    require(totals['submitted'] and totals['sampled'] and totals['presented'], 'Missing presented phase block coverage')
    if not check_programs:
        return dict(totals)

    destinations = originals.intersection(views)
    require(programs.keys() == destinations, 'Missing or unexpected translated phase programs')
    result = Counter(views=len(programs), presented=0, occluded=0, overlapping=0, returns_inside=0)
    for n, row in programs.items():
        src = row['source']
        _, f = translated(n, src)
        # A fresh source may have no complete phases. It must still be a
        # paid and pinned frame, and all destination programs must miss.
        matched = row['matched']
        require(row['offered'] == blocks[n]['compiled'] == row['missing'] + row['shape'] + row['empty'] + matched
                and (src in originals or row['missing'] == row['offered']) and matched == row['submitted'],
                f'Invalid program accounting {n}')
        result.update({k: row[k] for k in PROGRAM_COUNTS.split()})
        if not matched:
            require(not any(row[k] for k in ('states', 'calls', 'patches', 'meshes', 'first', 'last')),
                    f'Unmatched phase executed {n}')
            continue
        phase = phases[n]
        require(matched <= blocks[src]['compiled'] and matched <= row['meshes'] <= phase['meshes']
                and matched <= row['states'] <= phases[src]['states'] and row['calls'] <= row['states']
                and row['states'] - row['calls'] <= phase['inherited']
                # Patches count all ops in destination runs, including
                # pinned prefixes and elided binds, not fresh device calls.
                and row['states'] + row['patches'] <= phase['states']
                and 0 < phase['first'] <= row['first'] <= row['last'] <= phase['last']
                and (row['meshes'] > 1 or row['first'] == row['last']), f'Invalid program execution {n}')
        result['occluded' if f['status'] else 'presented'] += matched
        observe(result, f, (row['first'], row['last']))
    require(result['matched'] and result['calls'] and result['patches'] and result['presented'],
            'Missing presented programs, source calls or destination patches')
    return dict(result)


def _check_order(orders, states, groups, views, originals, blocks, phases, worker, translated):
    # A fresh phase can compile without publishing an order. Conversely a
    # translated group can reuse an order even if a later callback prevents
    # closing its destination phase. Derive required receipts at admission.
    destinations = {n for n in views if groups.get(n, {}).get('accepted')}
    sources = orders.keys() - destinations
    require(sources <= originals - views.keys() and destinations <= orders.keys(),
            'Missing or unexpected section order')
    total = Counter(sources=len(sources), views=len(destinations), presented=0, occluded=0)
    for n, row in orders.items():
        f = worker(n)
        g = groups[n]
        src, state = row['source'], states.get(n)
        require(g['thread'] not in (0, f['producer'], f['consumer'])
                and 0 < g['accepted'] <= g['attempts'] <= g['offered'] <= 9
                and g['attempts'] == sum(g[k] for k in ('accepted', 'late', 'invalid', 'changed', 'capacity'))
                and g['accepted'] <= g['groups'] <= g['tasks']
                and 2 * g['accepted'] <= g['tasks'] <= g['sealed'] <= 2048
                and g['closed'] <= g['local'] <= g['tasks']
                and sum(g[k] for k in ('local', 'phase', 'skin', 'material', 'technique', 'registry')) == g['tasks'],
                f'Invalid section groups {n}')
        if state:
            require(state['sync'] == f['sync'] and state['source'] == src and not state['sample']
                    and state['planned'] == state['applied'] <= f['commands']
                    and state['permuted'] <= state['reused']
                    and state['pins'] <= state['borrowed'] <= state['applied']
                    and not state['bytes'] % 16 and state['bytes'] <= 4096 * state['borrowed'],
                    f'Invalid section sorted state {n}')
        total.update({k: row[k] for k in ORDER_COUNTS.split()})
        if n in sources:
            require(not src and not blocks[n]['capacity'] and 0 < row['published'] <= blocks[n]['compiled']
                    and not any(row[k] for k in ORDER_COUNTS.split() if k != 'published')
                    and g['sorted'] <= g['groups'] and (not g['sorted'] or state and g['sorted'] <= state['saved'])
                    and not (state and (state['reused'] or state['missed'] or state['borrowed'])),
                    f'Invalid published section order {n}')
            continue

        translated(n, src)
        reused, tasks, direct = row['reused'], row['tasks'], row['direct']
        misses = row['changed'] + row['missing']
        require(not row['published'] and not g['sorted'] and not (state and state['saved'])
                and reused + misses == g['accepted']
                and bool(tasks) == bool(reused) and 2 * reused <= tasks <= g['tasks'] - 2 * misses
                and (misses or tasks == g['tasks'])
                and row['permuted'] <= direct and 2 * direct <= tasks
                and direct + row['stale'] <= g['groups'] and (reused or not row['stale']),
                f'Invalid translated section counts {n}')
        # A changed section also requires a published candidate. Absence
        # of a candidate is recorded separately as a missing section.
        if reused or row['changed']:
            require(src in sources and reused + row['changed'] <= orders[src]['published']
                    and tasks <= phases[src]['meshes'],
                    f'Unpublished section order {n}')
        # A section of singletons needs no sorting and may have no state
        # record. Only successful nonsingleton applications prove the path.
        if direct:
            require(state and direct <= state['reused'] and row['permuted'] <= state['permuted']
                    and direct - row['permuted'] <= state['reused'] - state['permuted'],
                    f'Unverified direct section order {n}')
        total['occluded' if f['status'] else 'presented'] += direct
    require(total['presented'], 'Missing presented direct section order')
    return dict(total)
