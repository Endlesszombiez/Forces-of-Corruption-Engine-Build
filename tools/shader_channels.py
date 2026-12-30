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


def validate(gameplay):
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
    return dict(totals)
