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


PROGRAM_COUNTS = 'offered missing shape empty matched submitted states calls patches meshes'
PROGRAM = schema('phase programs', 'serial source ' + PROGRAM_COUNTS + ' first last')


def validate(gameplay: str):
    return _audit(gameplay, check_programs=False)


def validate_programs(gameplay: str):
    """Audit translated state programs only after all original and sampled blocks pass."""
    return _audit(gameplay, check_programs=True)


def _audit(gameplay, check_programs):
    blocks, phases, groups, leases, frames, presents, samples, storage, views = ({} for _ in range(9))
    records = (
        ('phase blocks', BLOCK, blocks), ('owned phase', PHASE, phases), ('opaque groups', GROUPS, groups),
        ('tick lease', LEASE, leases), ('replay', FRAME, frames), ('present', PRESENT, presents),
        ('resample', RESAMPLE, samples), ('frame storage', STORAGE, storage), ('view snapshot', VIEW, views),
    )
    programs, ticks = {}, {}
    if check_programs:
        records += (('phase programs', PROGRAM, programs), ('tick interval', TICK, ticks))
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
    for n, phase in phases.items():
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
        view, f, arena = views[n], frames[n], storage.get(n)
        src = row['source']
        require(src == view['source'] == previous[n] == n - 1 and src not in samples
                and src not in views and src not in storage and not view['errors']
                and all(view[k] == f[k] for k in ('sync', 'present_id', 'status')),
                f'Invalid translated phase view {n}')
        # A fresh source may have no complete phases. It must still be a
        # paid and pinned frame, and all destination programs must miss.
        old = worker(src)
        require(leases.get(src) and all(leases[src][k] == leases[n][k] for k in ('sync', 'generation', 'sequence'))
                and all(old[k] == f[k] for k in ('producer', 'consumer', 'sync', 'generation'))
                and old['present_id'] + 1 == f['present_id'] and presents[old['present_id']]['at'] <= f['queued']
                and arena and arena['pinned'] == old['bytes'] > 0 and arena['own'] == f['bytes'] > 0,
                f'Unpinned phase program source {n}')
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
        # Count only distinct observed mesh returns, never a time span
        # crossing the next tick or the entire program's draw count.
        tick = ticks.get(f['sync'] + 1)
        if tick and f['inside']:
            hits = sum(tick['start'] < at < tick['end'] for at in {row['first'], row['last']})
            result['returns_inside'] += hits
            result['overlapping'] += bool(hits)
    require(result['matched'] and result['calls'] and result['patches'] and result['presented'],
            'Missing presented programs, source calls or destination patches')
    return dict(result)
