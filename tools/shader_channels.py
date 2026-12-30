"""Audit graphics worker shader-channel receipts, without claiming visible presentation."""
from collections import Counter
import re

from analyze_frame_overlap import FRAME, PRESENT, STORAGE
from test_vulkan import require
from tick_assets import LEASE, schema


COUNTS = 'planned exact fallback matrices eyes lights translated moved retimed'
CHANNELS = schema('shader channels', 'serial ' + COUNTS)
REASONS = 'private unsealed program semantics layout pose clip object registers capacity packed'
MOVING = schema('moving inputs', 'serial moving ' + REASONS)
PROJECTED = schema('projected view', 'sync source serial planned submitted exact moved fallback first')
PACKED_COUNTS = 'planned submitted moved failed capacity native static'
PACKED = schema('packed channels', 'serial ' + PACKED_COUNTS + ' first')


def validate(gameplay):
    return _audit(gameplay, check_packed=False)


def validate_packed(gameplay):
    """Require packed receipts for all translated alternate layouts, including unobserved draws."""
    return _audit(gameplay, check_packed=True)


def _audit(gameplay, check_packed):
    """Join post-ready channel receipts to paid originals and their dependent worker draws."""
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW
    from test_combat import RESAMPLE

    frames, presents, storage, leases = {}, {}, {}, {}
    channels, moving, projected, views, samples = {}, {}, {}, {}, {}
    misses, geometry, materials, issued, applied = {}, {}, {}, {}, {}
    from tick_assets import MESH, INPUTS
    miss = re.compile(r'Fork collection miss serial=\d+ reason=(?:membership|identity|birth|no_publication)')
    g = schema('geometry page', 'serial bytes published levels shared borrowed misses allocation')
    m = schema('material page', 'serial bytes published stored reused borrowed misses mismatch full allocation')
    records = (
        ('Fork collection miss ', miss, misses, 'serial'),
        ('Fork geometry page ', g, geometry, 'serial'),
        ('Fork material page ', m, materials, 'serial'),
        ('Fork geometry bindings ', MESH, issued, 'serial'),
        ('Fork material inputs ', INPUTS, applied, 'serial'),
        ('Fork shader channels', CHANNELS, channels, 'serial'),
        ('Fork moving inputs', MOVING, moving, 'serial'),
        ('Fork projected view', PROJECTED, projected, 'serial'),
        ('Fork view snapshot', VIEW, views, 'serial'),
        ('Fork resample ', RESAMPLE, samples, 'serial'),
        ('Fork frame storage', STORAGE, storage, 'serial'),
        ('Fork tick lease', LEASE, leases, 'serial'),
        ('Fork replay ', FRAME, frames, 'serial'),
        ('Fork present ', PRESENT, presents, 'id'),
    )
    packed = {}
    if check_packed:
        records += (('Fork packed channels', PACKED, packed, 'serial'),)
    previous, last = {}, None
    for line in gameplay.splitlines():
        for prefix, pattern, table, key in records:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), f'Malformed shader evidence {line}')
            row = fields(line)
            identity = row[key]
            require(identity not in table, f'Duplicate shader evidence {line}')
            if table is frames:
                previous[identity], last = last, identity
            table[identity] = row
            break

    def worker(serial):
        frame = frames.get(serial)
        present = presents.get(frame.get('present_id')) if frame else None
        require(serial and frame and present and present['id'] and frame['mode'] == 'worker'
                and frame.get('generation') and not frame['errors']
                and frame['producer'] and frame['consumer'] and frame['producer'] != frame['consumer']
                and frame['sync'] == present['sync'] and frame['status'] == present['status'] in (0, 141953144)
                and 0 < frame.get('meshes', 0) <= frame['draws'] <= frame['commands']
                and 0 < frame['queued'] <= frame['start'] <= frame['first_draw'] <= frame['last_draw']
                <= frame['end'] <= present['at'], f'Invalid shader worker {serial}')
        return frame

    def paid(serial, frame):
        lease = leases.get(serial)
        require(lease and lease['sequence'] and lease['sync'] == frame['sync']
                and lease['generation'] == frame['generation'], f'Invalid shader lease {serial}')
        return lease['sequence']

    totals = Counter(sources=0, views=0, samples=0)
    for serial, row in channels.items():
        frame = worker(serial)
        planned, exact = row['planned'], row['exact']
        translated, moved, retimed = row['translated'], row['moved'], row['retimed']
        require(sum(bool(n) for n in (planned, translated, retimed)) == 1
                and planned == exact + row['fallback'] and exact <= row['matrices'] <= 3 * exact
                and row['eyes'] <= exact and row['lights'] <= exact and moved <= translated,
                f'Invalid shader channel counts {serial}')
        totals.update({key: row[key] for key in COUNTS.split()})
        if planned:
            if serial in leases:
                paid(serial, frame)
            else:
                # A changed scene can invalidate collection before the asset
                # lease. This draw must own fresh pages. Never count these
                # frames as leased or accept them for a translated pair.
                page, values = geometry.get(serial), materials.get(serial)
                draw, bound = issued.get(serial), applied.get(serial)
                require(serial in misses and page and values and draw and bound
                        and page['bytes'] and values['bytes'] and not page['borrowed']
                        and not values['reused'] and not values['borrowed']
                        and not page['allocation'] and not values['allocation']
                        and not values['full'] and not bound['capacity']
                        and not draw['errors'] and draw['meshes'] == frame['meshes']
                        and 0 < page['published'] <= page['shared']
                        and planned <= draw['shared'] == draw['submitted'] <= frame['meshes']
                        and page['shared'] == draw['shared'] and not page['misses']
                        and not values['misses'] and not values['mismatch']
                        # Bind creates a proxy even for an empty list. Capture
                        # publishes only nonempty lists, each with 1..256 values.
                        and 0 < values['published'] <= bound['unique']
                        and bound['unique'] + bound['shared'] == bound['bound']
                        and values['published'] <= values['stored'] <= 256 * values['published']
                        and values['stored'] == bound['values'] <= values['bytes']
                        and planned <= bound['applied'],
                        f'Unverified frame-owned shader source {serial}')
                totals['private_sources'] += 1
                totals['private_exact'] += exact
            inputs = moving.get(serial)
            require(serial not in views and serial not in samples and serial not in storage
                    and serial not in projected and inputs
                    and planned <= inputs['semantics'] <= inputs['moving'] <= frame['meshes']
                    and inputs['moving'] == sum(inputs[key] for key in REASONS.split()),
                    f'Invalid shader source {serial}')
            totals['sources'] += 1
            continue

        dependent = views.get(serial) if translated else samples.get(serial)
        require(dependent and not (serial in views and serial in samples) and not dependent['errors']
                and dependent['sync'] == frame['sync'] and dependent['present_id'] == frame['present_id']
                and dependent['status'] == frame['status'], f'Invalid shader dependency {serial}')
        source = dependent['source']
        original = worker(source)
        arena = storage.get(serial)
        require(source == previous[serial] == serial - 1 and channels.get(source, {}).get('exact')
                and all(original[key] == frame[key] for key in ('producer', 'consumer', 'sync', 'generation'))
                and original['present_id'] + 1 == frame['present_id']
                and presents[original['present_id']]['at'] <= frame['queued']
                and arena and arena['own'] > 0 and arena['pinned'] == original['bytes'] > 0,
                f'Invalid retained shader source {serial}')
        if translated:
            # Multiple projected draws can use the same verified source layout.
            layout = projected.get(serial)
            require(arena['own'] == frame['bytes']
                    and paid(serial, frame) == paid(source, original) and layout
                    and layout['source'] == source and layout['sync'] == frame['sync']
                    and layout['planned'] == layout['submitted'] == layout['exact'] + layout['fallback']
                    <= dependent['meshes'] <= frame['meshes']
                    and translated <= layout['exact'] <= dependent['poses'] <= dependent['meshes']
                    and moved <= layout['moved'] <= min(layout['exact'], dependent['moved'])
                    and dependent['moved'] <= dependent['poses'], f'Invalid translated channels {serial}')
            totals['views'] += 1
        else:
            # Resampling skips collection and uses only the retained original's lease.
            # replay.bytes includes the source world range but excludes its
            # prefix and suffix. storage.own counts only fresh allocations.
            require(0 < frame['bytes'] - arena['own'] <= arena['pinned']
                    and frame['adopted'] + frame['optional'] <= frame['bytes']
                    and serial not in leases and serial not in projected
                    and retimed <= channels[source]['exact'] and retimed <= dependent['worlds'] <= frame['meshes'],
                    f'Invalid retimed channels {serial}')
            totals['samples'] += 1
    require(totals['exact'] and totals['moved'], 'Missing exact source or moving translated shader channels')
    if check_packed:
        return _packed_totals(packed, channels, projected, frames)
    return dict(totals)


def _packed_totals(packed, channels, projected, frames):
    # The audit above tied every translated draw to a paid source, the pinned
    # arena, its graphics worker and its own Present. Require a bijection here
    # so neither missing receipts nor a capacity-only packet can disappear.
    destinations = {serial for serial, row in channels.items() if row['translated']}
    require(packed.keys() == destinations, 'Missing or unexpected packed shader destination')
    totals = Counter(views=len(packed), observed=0, presented=0)
    for serial, row in packed.items():
        frame, layout, translated = frames[serial], projected[serial], channels[serial]
        count, moved = row['planned'], row['moved']
        require(count == row['submitted'] + row['failed'] and not row['failed'] and not row['capacity']
                and 0 < row['submitted'] == translated['translated'] and moved == translated['moved'],
                f'Incomplete packed shader submission {serial}')
        native, static = row['native'], row['static']
        # A float3 light can leave its scalar W in the static payload.
        # One full matrix is mandatory. At most three matrices and two
        # vectors may be omitted across the two spans (255 registers total).
        require(native % 4 == static % 4 == 0 and native <= 255 * 16 * count
                and 16 * 4 * count <= native - static <= 56 * 4 * count,
                f'Invalid packed shader byte counts {serial}')
        first, projected_first = row['first'], layout['first']
        # The first observed projected draw precedes or coincides with
        # the first observed draw from its packed subset.
        require((not projected_first or (layout['moved'] and frame['first_draw'] <= projected_first <= frame['last_draw']))
                and (not first or (moved and 0 < projected_first <= first <= frame['last_draw']))
                and (layout['moved'] != moved or projected_first == first),
                f'Invalid packed shader timestamp {serial}')
        totals.update({key: row[key] for key in PACKED_COUNTS.split()})
        totals['observed'] += bool(first)
        totals['presented'] += frame['status'] == 0
    require(totals['planned'] and totals['moved'], 'Missing moving packed shader channels')
    return dict(totals)
