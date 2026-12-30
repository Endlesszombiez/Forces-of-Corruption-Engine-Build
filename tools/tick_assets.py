"""Validate paid scene asset leases and worker draws, independently of presentation."""
import re

from analyze_frame_overlap import FRAME, TICK
from test_vulkan import require


def schema(name, keys):
    return re.compile('Fork ' + name + ''.join(' ' + k + '=[0-9]+' for k in keys.split()))


ASSETS = schema('tick assets', 'sequence sync generation geometry lists values parts skipped ns')
CARRY = schema('asset continuation', 'sequence sync age')
LEASE = schema('tick lease', 'serial sequence sync generation')
MATERIAL = schema('tick material', 'serial hits values misses')
GEOMETRY = schema('tick geometry', 'serial hits distinct misses')
BINDINGS = schema('tick bindings', 'serial shared submitted')
MESH = schema('geometry bindings', 'serial shared submitted meshes errors')
INPUTS = schema('material inputs', 'serial bound unique shared values applied refreshed unsupported stale '
                'capacity unknown textures')


def gameplay_assets(log):
    """Readiness can fall between two renders of one paid tick.

    Only import the immediately preceding tick's ownership proof. Never
    import a pre-ready draw, task, lease, view or successful presentation.
    """
    from analyze_scene_reuse import fields
    before, ready, after = log.partition('Skirmish battle ready:')
    if not ready:
        return log
    for line in after.splitlines():
        if line.startswith(('Fork tick interval', 'Fork tick assets')):
            break
        if not line.startswith('Fork tick lease'):
            continue
        require(LEASE.fullmatch(line), 'Malformed first asset lease')
        rows = before.splitlines()
        start = next((i for i in range(len(rows)-1, -1, -1)
                      if rows[i].startswith('Fork tick interval')), None)
        require(start is not None and TICK.fullmatch(rows[start]), 'Missing boundary interval')
        evidence = [l for l in rows[start:] if l.startswith(('Fork tick interval', 'Fork tick assets',
                                                             'Fork asset continuation'))]
        require(len(evidence) in (2, 3) and ASSETS.fullmatch(evidence[1])
                and (len(evidence) == 2 or CARRY.fullmatch(evidence[2])), 'Invalid boundary publication')
        page, lease = fields(evidence[1]), fields(line)
        require(all(page[k] == lease[k] for k in ('sync', 'sequence', 'generation'))
                and fields(evidence[0])['sync'] == page['sync'], 'Unrelated boundary resource')
        return '\n'.join(evidence) + '\n' + after
    return after


def batches(log, *, check_dense=False):
    """Require exact task retirement and indexed matches in both camera views."""
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW

    traces = {}
    for name, keys in [('mesh arena', 'serial issued retired unmatched overflow'),
                       ('task pages', 'serial blocks limit'),
                       ('indexed geometry', 'serial direct'), ('indexed material', 'serial direct'),
                       ('tick geometry', 'serial hits distinct misses'), ('tick material', 'serial hits values misses'),
                       ('tick bindings', 'serial shared submitted'), ('tick lease', 'serial sequence sync generation')]:
        pattern = schema(name, keys)
        table = traces[name] = {}
        for line in log.splitlines():
            if not line.startswith('Fork ' + name + ' '):
                continue
            require(pattern.fullmatch(line), f'Invalid batch proof {line}')
            row = fields(line)
            require(row['serial'] not in table, f'Duplicate batch proof {line}')
            table[row['serial']] = row
    routes = {}
    pattern = schema('mesh routes', 'serial accepted tasks dirty missing changed')
    for line in log.splitlines():
        if line.startswith('Fork mesh routes '):
            require(pattern.fullmatch(line), f'Invalid route proof {line}')
            row = fields(line)
            require(row['serial'] not in routes, f'Duplicate route proof {line}')
            routes[row['serial']] = row
    dense = {}
    if check_dense:
        pattern = schema('dense buckets', 'serial tracked recycled sealed geometry effects cleanup misses')
        for line in log.splitlines():
            if line.startswith('Fork dense buckets'):
                require(pattern.fullmatch(line), f'Invalid mesh bucket proof {line}')
                row = fields(line)
                serial = row['serial']
                require(serial not in dense and serial in traces['mesh arena']
                        and 0 < row['tracked'] <= traces['mesh arena'][serial]['issued']
                        and max(row[k] for k in ('recycled', 'sealed', 'geometry', 'effects', 'cleanup')) <= row['tracked'],
                        f'Unbalanced mesh bucket {serial}')
                dense[serial] = row
    arena = traces['mesh arena']
    require(routes.keys() == arena.keys(), 'Missing or orphaned mesh route evidence')
    leases = traces['tick lease']
    geometry, material = traces['indexed geometry'], traces['indexed material']
    require(leases and leases.keys() == geometry.keys() == material.keys() and leases.keys() <= arena.keys(),
            'Missing batch or lease evidence')
    pages = traces['task pages']
    require(pages.keys() <= arena.keys(), 'Orphaned task page')
    for serial, row in arena.items():
        page = pages.get(serial)
        limit = 2048
        if page:
            limit = page['limit']
            require(2 <= page['blocks'] == (row['issued'] + 2047) // 2048 <= 4
                    and limit in (4096, 6144, 8192) and (limit == 8192 or row['overflow']),
                    f'Invalid task page {serial}')
        route = routes[serial]
        require(route['tasks'] <= row['issued'] and (not route['tasks'] or route['accepted']),
                f'Unbacked route tasks {serial}')
        require(row['retired'] == row['issued'] <= limit and (not row['overflow'] or row['issued'] == limit),
                f'Unbalanced arena {serial}')
    used = set()
    for serial in leases:
        g, m = geometry[serial]['direct'], material[serial]['direct']
        require(serial in traces['tick geometry'] and serial in traces['tick material']
                and g <= min(arena[serial]['issued'], traces['tick geometry'][serial]['hits'])
                and m <= min(arena[serial]['issued'], traces['tick material'][serial]['hits']),
                f'Indexed counts exceed validated tasks {serial}')
        receipt = traces['tick bindings'].get(serial)
        if routes[serial]['tasks'] and g and m and receipt and receipt['shared'] == receipt['submitted'] > 0:
            used.add(serial)
    pairs = dense_pairs = 0
    for line in log.splitlines():
        if not VIEW.fullmatch(line):
            continue
        row = fields(line)
        src, dst = row['source'], row['serial']
        if src in used and dst in used and dst == src + 1 and not row['errors'] and row['meshes']:
            require(leases[src]['sequence'] == leases[dst]['sequence'] and
                    leases[src]['sync'] == leases[dst]['sync'] == row['sync'], f'Wrong paid pair {dst}')
            pairs += 1
            if check_dense and all(n in dense and all(dense[n][k] for k in
                    ('recycled', 'sealed', 'geometry', 'effects', 'cleanup')) for n in (src, dst)):
                dense_pairs += 1
    require(pairs, 'No matching pair of indexed source and view draws')
    result = dict(pairs=pairs, tasks=sum(r['issued'] for r in arena.values()),
                overflow=sum(r['overflow'] for r in arena.values()),
                unmatched=sum(r['unmatched'] for r in arena.values()),
                geometry=sum(r['direct'] for r in geometry.values()),
                material=sum(r['direct'] for r in material.values()),
                routes={key: sum(r[key] for r in routes.values())
                        for key in ('accepted', 'tasks', 'dirty', 'missing', 'changed')})
    if check_dense:
        require(dense_pairs, 'No dense mesh processing in a verified paid view pair')
        result['dense'] = {k: sum(r[k] for r in dense.values()) for k in
                           ('tracked', 'recycled', 'sealed', 'geometry', 'effects', 'cleanup', 'misses')}
        result['dense']['pairs'] = dense_pairs
    return result


def opaque_coverage(log):
    """Count only worker partitions rebound on a leased frame. Visibility is checked separately."""
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW
    from collections import Counter

    counts = 'sealed offered attempts accepted groups tasks sorted busy unsupported late invalid changed capacity local closed phase skin material technique registry'
    batches, buckets, states, frames, views, leases = {}, {}, {}, {}, {}, {}
    records = (
        ('opaque groups', schema('opaque groups', 'serial thread ' + counts), batches),
        ('dense buckets', schema('dense buckets', 'serial tracked recycled sealed geometry effects cleanup misses'),
         buckets),
        ('sorted state', schema('sorted state', 'sync serial source sample saved reused permuted missed planned '
                                'applied borrowed bytes pins fallback'), states),
        ('replay', FRAME, frames), ('view snapshot', VIEW, views), ('tick lease', LEASE, leases),
    )
    for line in log.splitlines():
        if not line.startswith('Fork '):
            continue
        for name, pattern, records_by_id in records:
            if not line.startswith('Fork ' + name + ' '):
                continue
            require(pattern.fullmatch(line), f'Malformed opaque group evidence {line}')
            row = fields(line)
            require(row['serial'] not in records_by_id, f'Duplicate opaque group evidence {line}')
            records_by_id[row['serial']] = row
            break
    total = Counter()
    for n, row in batches.items():
        lease, frame = leases.get(n), frames.get(n)
        require(frame and lease and lease['sequence'] and frame['mode'] == 'worker' and not frame['errors']
                and frame['producer'] != frame['consumer'] and frame['status'] in (0, 141953144)
                and frame['generation'] == lease['generation'] and frame['sync'] == lease['sync'],
                f'Invalid opaque frame {n}')
        bucket = buckets.get(n)
        require(row['attempts'] <= row['offered'] <= 9
                and bool(row['offered']) == bool(row['sealed'])
                and (not row['offered'] or bucket and row['sealed'] <= bucket['sealed'])
                and row['tasks'] + 2 * (row['offered'] - row['accepted']) <= row['sealed'] <= 2048
                and row['attempts'] == sum(row[k] for k in ('accepted', 'late', 'invalid', 'changed', 'capacity'))
                and row['accepted'] <= row['groups'] <= row['tasks']
                and row['closed'] <= row['local'] <= row['tasks']
                and sum(row[k] for k in ('local', 'phase', 'skin', 'material', 'technique', 'registry')) == row['tasks']
                and row['sorted'] <= row['groups'] and row['accepted'] * 2 <= row['tasks']
                and bool(row['accepted']) == bool(row['tasks']) == bool(row['thread']),
                f'Invalid opaque counts {n}')
        total.update({k: row[k] for k in counts.split()})
        if not row['accepted']:
            continue
        state = states.get(n)
        require(row['thread'] not in (frame['producer'], frame['consumer']) and bucket
                and row['tasks'] <= min(bucket[k] for k in ('tracked', 'effects', 'cleanup')),
                f'Unbound opaque tasks {n}')
        if row['sorted']:
            require(n not in views and state and not state['source'] and not state['sample']
                    and row['sorted'] <= state['saved'] and state['sync'] == frame['sync'],
                    f'Unverified opaque sort {n}')
        if n in views and state and state['reused'] and batches.get(n-1, {}).get('sorted'):
            original = leases.get(n-1)
            require(original and views[n]['source'] == state['source'] == n-1 and not views[n]['errors']
                    and state['sync'] == views[n]['sync'] == frame['sync']
                    and all(original[k] == lease[k] for k in ('generation', 'sync', 'sequence')),
                    f'Invalid opaque pair {n}')
            total['pairs'] += 1
            if row['closed'] and batches[n-1]['closed']:
                total['local_pairs'] += 1
    require(total['pairs'], 'No translated worker groups paired with worker-sorted source')
    require(total['local_pairs'], 'No source and translated pair with frame-local effect ranges')
    return dict(total)


def register_coverage(log):
    """Verify the physical register file and ACT setters on paid source/view pairs."""
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW

    vertex, setters, leases, views, frames = {}, {}, {}, {}, {}
    patterns = (
        ('vertex file', schema('vertex file', 'serial requested submitted skipped trimmed registers written errors'), vertex),
        ('rigid setters', schema('rigid setters', 'serial draws original issued retained unchanged failed '
                                 'material layout external stale'), setters),
        ('tick lease', LEASE, leases), ('view snapshot', VIEW, views), ('replay sync=', FRAME, frames))
    for line in log.splitlines():
        for name, pattern, table in patterns:
            if not line.startswith('Fork ' + name):
                continue
            require(pattern.fullmatch(line), f'Malformed {name} evidence {line}')
            row = fields(line)
            serial = row['serial']
            require(serial not in table, f'Duplicate {name} receipt {serial}')
            table[serial] = row
            break
    for n, r in vertex.items():
        f = frames.get(n)
        lease = leases.get(n)
        require(f and lease and f['mode'] == 'worker' and f['producer'] != f['consumer']
                and not f['errors'] and not r['errors'] and lease['sync'] == f['sync']
                and lease['generation'] == f['generation'] > 0
                and 0 < r['requested'] == r['submitted'] + r['skipped'] <= 2 * f['meshes']
                and 0 < r['submitted'] <= r['written'] and r['trimmed'] <= r['submitted']
                and r['written'] + r['trimmed'] + r['skipped'] <= r['registers'] <= 255 * r['requested'],
                f'Unbalanced vertex register writes {n}')
    for n, r in setters.items():
        require(n in leases and n in frames and not frames[n]['errors'] and not r['failed']
                and r['draws'] + r['original'] <= frames[n]['meshes']
                and r['unchanged'] <= r['draws'] <= r['issued'] + r['retained']
                and r['original'] == sum(r[k] for k in ('material', 'layout', 'external', 'stale')),
                f'Unbalanced numeric setters {n}')
    pairs = 0
    for n, r in views.items():
        src = r['source']
        if not all(k in setters and k in vertex and setters[k]['issued'] and setters[k]['retained']
                   and vertex[k]['skipped'] and vertex[k]['trimmed'] for k in (src, n)):
            continue
        require(n == src + 1 and not r['errors'] and r['sync'] == leases[src]['sync'] == leases[n]['sync']
                and leases[n]['sequence'] == leases[src]['sequence']
                and leases[n]['generation'] == leases[src]['generation']
                and frames[src]['end'] <= frames[n]['queued'], f'Unrelated shader pair {n}')
        pairs += 1
    require(pairs, 'No consecutive paid views with verified setter and register reductions')
    return dict(pairs=pairs, frames=len(vertex), **{
        key: sum(r[key] for r in table.values()) for table, keys in (
            (vertex, 'requested submitted skipped trimmed registers written'),
            (setters, 'draws original issued retained unchanged material layout external stale'))
        for key in keys.split()})


def coverage(log):
    """Count source/view pairs with matching paid binding and draw totals.

    Material receipts establish ACT use of paid lists in a replayed frame. Geometry
    has separate worker draw receipts. No per-material worker identity, presentation
    outcome, visible pixels, GPU overlap or performance benefit is inferred.
    """
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW

    play = gameplay_assets(log)
    assets, leases, materials, geometry, bindings = {}, {}, {}, {}, {}
    frames, views, meshes, inputs, ticks = {}, {}, {}, {}, {}
    continued = {}
    records = (
        ('Fork asset continuation', CARRY, continued, 'sequence'),
        ('Fork tick interval', TICK, ticks, 'sync'),
        ('Fork tick assets', ASSETS, assets, 'sequence'),
        ('Fork tick lease', LEASE, leases, 'serial'),
        ('Fork tick material', MATERIAL, materials, 'serial'),
        ('Fork tick geometry', GEOMETRY, geometry, 'serial'),
        ('Fork tick bindings', BINDINGS, bindings, 'serial'),
        ('Fork geometry bindings', MESH, meshes, 'serial'),
        ('Fork material inputs', INPUTS, inputs, 'serial'),
        ('Fork replay ', FRAME, frames, 'serial'),
        ('Fork view snapshot', VIEW, views, 'serial'),
    )
    latest = 0
    for line in play.splitlines():
        for prefix, pattern, table, key in records:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), f'Malformed asset proof {line}')
            row = fields(line)
            identity = row[key]
            require(identity not in table, f'Duplicate asset proof {line}')
            if table is assets:
                require(identity > latest and row['generation'] and 0 < row['geometry'] <= row['parts']
                        and row['lists'] <= row['parts'] and row['lists'] <= row['values'] <= 256 * row['lists'],
                        f'Invalid publication {line}')
                latest = identity
            elif table is continued:
                require(identity == latest and identity in assets and 1 <= row['age'] < 30
                        and row['sync'] == assets[identity]['sync'], f'Invalid asset age {line}')
            elif table is ticks:
                require(0 < row['start'] <= row['end'], f'Invalid paid interval {line}')
            elif table is leases:
                page = assets.get(row['sequence'])
                require(identity and page and latest == row['sequence'] and row['generation'] == page['generation']
                        and row['sync'] == page['sync'],
                        f'Lease without matching prior publication {line}')
            elif table is materials or table is geometry or table is bindings:
                require(identity in leases, f'Asset receipt before lease {line}')
            table[identity] = row
            break

    # The first publication after the battle-ready marker can start
    # partway through an asset lifetime. All later carries need a parent.
    previous = None
    for sequence, page in assets.items():
        if sequence in continued and previous:
            age = continued.get(previous['sequence'], {}).get('age', 0)
            require(continued[sequence]['age'] == age + 1 and page['sync'] == previous['sync'] + 1
                    and all(page[k] == previous[k] for k in ('generation', 'parts', 'skipped', 'geometry', 'lists', 'values')),
                    f'Broken resource continuity {sequence}')
        previous = page
    exact = set()
    differences = 0
    for serial, lease in leases.items():
        page = assets[lease['sequence']]
        frame = frames.get(serial)
        tick = ticks.get(lease['sync'])
        require(frame and frame['sync'] == lease['sync'] and frame.get('generation') == lease['generation']
                and frame['mode'] == 'worker' and frame['producer'] and frame['consumer']
                and frame['producer'] != frame['consumer'] and not frame['errors']
                and (not tick or tick['end'] <= frame['queued']), f'Invalid leased replay {serial}')
        material, task, draw = materials.get(serial), geometry.get(serial), bindings.get(serial)
        if material:
            hits, values = material['hits'], material['values']
            require(hits <= page['lists'] and hits <= values <= min(256 * hits, page['values']),
                    f'Invalid tick material {serial}')
            if hits:
                actual = inputs.get(serial)
                require(actual and hits <= actual['unique'] <= actual['bound']
                        and actual['bound'] == actual['unique'] + actual['shared']
                        and values <= actual['values'], f'Unmatched material inputs {serial}')
        if task:
            require(bool(task['hits']) == bool(task['distinct'])
                    and task['distinct'] <= min(page['geometry'], task['hits']), f'Invalid tick geometry {serial}')
        if not draw:
            continue
        proof = meshes.get(serial)
        require(task and task['hits'] and proof and not proof['errors']
                and 0 < draw['shared'] <= proof['shared'] <= proof['meshes']
                and draw['submitted'] <= proof['submitted'] <= proof['meshes']
                and proof['meshes'] == frame.get('meshes') <= frame['draws'], f'Invalid tick bindings {serial}')
        if draw['shared'] != draw['submitted']:
            # A translated register substitution may use the source binding.
            differences += 1
        elif tick and material and material['hits'] and inputs[serial]['applied']:
            exact.add(serial)

    pairs = source_draws = translated_draws = lists = values = 0
    for serial, view in views.items():
        source = view['source']
        if serial not in leases:
            continue
        require(source == serial - 1 and source not in views and source in leases
                and leases[serial]['sequence'] == leases[source]['sequence'], f'Wrong paid source {serial}')
        first, second = frames[source], frames[serial]
        require(view['sync'] == second['sync'] and not view['errors']
                and view['present_id'] == second['present_id'] == first['present_id'] + 1
                and view['status'] == second['status'] and first['producer'] == second['producer']
                and first['consumer'] == second['consumer'] and first['end'] <= second['queued']
                and view['meshes'] <= second.get('meshes', 0), f'Invalid translated replay {serial}')
        if not view['meshes'] or source not in exact or serial not in exact:
            continue
        pairs += 1
        source_draws += bindings[source]['submitted']
        translated_draws += bindings[serial]['submitted']
        lists += materials[source]['hits'] + materials[serial]['hits']
        values += materials[source]['values'] + materials[serial]['values']
    require(pairs, 'No paid scene assets verified on both source and translated worker draws')
    return dict(publications=len(assets), continued=len(continued), leases=len(leases), pairs=pairs, source_draws=source_draws,
                translated_draws=translated_draws, material_lists=lists, material_values=values,
                binding_differences=differences, skipped=sum(p['skipped'] for p in assets.values()),
                geometry_misses=sum(g['misses'] for g in geometry.values()),
                material_misses=sum(m['misses'] for m in materials.values()),
                publication_ns=sum(p['ns'] for p in assets.values()))
