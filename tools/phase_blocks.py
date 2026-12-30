"""Check ordered opaque blocks and their same-tick, GPU-pinned resamples."""
from collections import Counter

from analyze_frame_overlap import FRAME, PRESENT, STORAGE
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


def validate(gameplay: str):
    blocks, phases, groups, leases, frames, presents, samples, storage, views = ({} for _ in range(9))
    records = (
        ('phase blocks', BLOCK, blocks), ('owned phase', PHASE, phases), ('opaque groups', GROUPS, groups),
        ('tick lease', LEASE, leases), ('replay', FRAME, frames), ('present', PRESENT, presents),
        ('resample', RESAMPLE, samples), ('frame storage', STORAGE, storage), ('view snapshot', VIEW, views),
    )
    previous, last = {}, None
    for line in gameplay.splitlines():
        for name, pattern, table in records:
            if not line.startswith('Fork ' + name + ' '):
                continue
            require(pattern.fullmatch(line), 'Malformed ' + line)
            row = fields(line)
            key = row['id' if table is presents else 'serial']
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
    return dict(totals)
