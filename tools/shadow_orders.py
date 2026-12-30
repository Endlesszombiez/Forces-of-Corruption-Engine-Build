"""Audit shadow fitting and both ordered trees on fresh, pinned camera views."""
from collections import Counter
import math
import re

from analyze_frame_overlap import CAMERA, FRAME, PRESENT, STORAGE
from analyze_scene_reuse import fields
from analyze_view_snapshot import LIST, VIEW, camera_pair
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import schema


FIT = schema('shadow fit', 'source serial sync generation thread queued started classified end collect collected fits checked')
ORDER = schema('shadow order', 'source serial tree visible thread bound checked')
FALLBACK = re.compile(r'Fork shadow fallback serial=[0-9]+ reason=(?:disabled|source|snapshot|submit|capacity|'
                      r'late|controls|camera|generation|bounds|lighting|settings|membership|dispatch)')
MISS = re.compile(r'Fork shadow miss serial=[0-9]+ tree=[01] reason=[a-z]+(?:_[a-z]+)*')
AFTER_FIT = {'membership', 'dispatch'}


def validate(gameplay, verify=True):
    """Require actual fit work during ACT collection on a moving, presented two-tree view."""
    frames, displays, views, storage, samples, lists = ({} for _ in range(6))
    fits, orders, misses, fallbacks = ({} for _ in range(4))
    patterns = (
        ('Fork shadow fit', FIT, fits), ('Fork shadow order', ORDER, orders),
        ('Fork shadow miss', MISS, misses), ('Fork shadow fallback', FALLBACK, fallbacks),
        ('Fork replay ', FRAME, frames), ('Fork present ', PRESENT, displays),
        ('Fork view snapshot ', VIEW, views), ('Fork frame storage ', STORAGE, storage),
        ('Fork resample ', RESAMPLE, samples), ('Fork visibility sync=', LIST, lists),
    )
    cameras = {}
    last_frame = last_display = None
    for index, line in enumerate(gameplay.splitlines()):
        if line.startswith('Fork scene camera'):
            require(CAMERA.fullmatch(line), 'Malformed ' + line)
            camera = fields(line)
            require(camera['scene'] not in cameras, 'Duplicate ' + line)
            for field in ('eye', 'forward'):
                try:
                    vector = tuple(map(float, str(camera[field]).split(',')))
                except ValueError:
                    vector = ()
                require(len(vector) == 3 and all(map(math.isfinite, vector)), 'Invalid ' + line)
                camera[field] = vector
            cameras[camera['scene']] = camera
            continue
        require(not line.startswith('Fork visibility mismatch'), line)
        for prefix, pattern, table in patterns:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line) and 'mismatch' not in line, 'Malformed or mismatched ' + line)
            row = fields(line)
            key = row['id' if table is displays else 'serial']
            if 'tree' in row:
                require(row['tree'] in (0, 1), 'Bad tree ' + line)
                key = key, row['tree']
            require(key not in table, 'Duplicate ' + line)
            row['line'] = index
            table[key] = row
            if table is displays:
                row['cameras'], cameras = cameras, {}
                row['previous'], last_display = last_display, key
            elif table is frames:
                row['display'] = last_display
                row['previous'], last_frame = last_frame, key
            break
        else:
            require(not line.startswith('Fork shadow '), 'Unexpected ' + line)

    def worker(n):
        f = frames.get(n)
        p = displays.get(f.get('present_id')) if f else None
        require(n and f and p and f['mode'] == 'worker' and not f['errors']
                and f['display'] == p['id'] > 0 and f['sync'] == p['sync'] <= 0xffffffff
                and f['status'] == p['status'] in (0, 141953144)
                and f['producer'] and f['consumer'] and f['producer'] != f['consumer'] and f.get('generation')
                and 0 < f.get('meshes', 0) <= f['draws'] <= f['commands']
                and 0 < f['queued'] <= f['start'] <= f['first_draw'] <= f['last_draw'] <= f['end'] <= p['at'],
                f'Invalid shadow replay {n}')
        return f, p

    require(views.keys() == fits.keys() | fallbacks.keys(), 'Missing or unrelated shadow decision')
    expected = {(n, i) for n, job in fits.items() if job['fits'] and n not in fallbacks for i in (0, 1)}
    require(expected == orders.keys() | misses.keys() and orders.keys().isdisjoint(misses),
            'Missing or unexpected shadow tree outcome')
    totals = Counter(views=len(views), jobs=len(fits), fits=0, orders=len(orders), pairs=0,
                     occluded=0, moving=0, visible=0, overlapping=0, overlap_ns=0,
                     queue_ns=0, work_ns=0, collect_ns=0)
    for n, view in views.items():
        src = view['source']
        old, first = worker(src)
        frame, second = worker(n)
        arena = storage.get(n)
        require(0 < src == n - 1 == frame['previous'] and src not in views and src not in storage
                and src not in samples and n not in samples and not view['errors']
                and all(frame[k] == old[k] for k in ('sync', 'generation', 'producer', 'consumer'))
                and all(view[k] == frame[k] for k in ('sync', 'status', 'present_id'))
                and first['id'] == second['previous'] == second['id'] - 1 and first['at'] <= frame['queued']
                and arena and arena['pinned'] == old['bytes'] > 0 and arena['own'] == frame['bytes'] > 0
                and old['line'] < arena['line'] < second['line'] < view['line'] < frame['line']
                and view['points'] <= min(view['moved'], 2048)
                and view['moved'] <= view['poses'] <= view['meshes'] <= frame['meshes'],
                f'Invalid pinned shadow view {n}')
        job, fallback = fits.get(n), fallbacks.get(n)
        if fallback:
            require((fallback['reason'] in AFTER_FIT) == bool(job)
                    and (not job or job['fits'] and job['line'] < fallback['line'])
                    and old['line'] < fallback['line'] < arena['line'], f'Invalid shadow fallback {n}')
        if not job:
            continue
        require(job['source'] == src and job['sync'] == frame['sync'] and job['generation'] == frame['generation']
                and job['thread'] not in (0, frame['producer'], frame['consumer'])
                and job['checked'] == int(verify) and job['fits'] in (0, 1)
                and old['line'] < job['line'] < arena['line']
                and first['at'] <= job['queued'] <= job['started'] <= job['classified'] <= job['end']
                <= job['collected'] <= frame['queued'] and job['queued'] <= job['collect'] <= job['collected'],
                f'Invalid shadow fit {n}')
        totals.update(fits=job['fits'], queue_ns=job['started'] - job['queued'],
                      work_ns=job['end'] - job['started'], collect_ns=job['collected'] - job['collect'])
        if fallback or not job['fits']:
            continue
        previous, bound = job['line'], job['collected']
        for tree in (0, 1):
            key = n, tree
            outcome = orders.get(key) or misses[key]
            require(previous < outcome['line'] < arena['line'], f'Out-of-sequence shadow tree {key}')
            previous = outcome['line']
            if key in misses:
                continue
            # The light and eye frusta differ. Only the total tree size is shared.
            eye = lists.get(key)
            limit = eye['entries'] if eye else 16384
            require(outcome['source'] == src and outcome['thread'] == job['thread'] and outcome['checked'] == 1
                    and outcome['visible'] <= limit <= 16384 and bound <= outcome['bound'] <= frame['queued'],
                    f'Invalid shadow order {key}')
            bound = outcome['bound']
        if (n, 0) in misses or (n, 1) in misses:
            continue
        if frame['status']:
            totals['occluded'] += 1
            continue
        totals['pairs'] += 1
        visible = orders[n, 0]['visible'] + orders[n, 1]['visible']
        totals['visible'] += visible
        if not visible or not camera_pair(first['cameras'], second['cameras'], frame['sync']):
            continue
        # Queue wait and the gap before ACT binds either list are not worker execution.
        overlap = job['end'] - max(job['started'], job['collect'])
        totals.update(moving=1, overlapping=int(overlap > 0), overlap_ns=max(0, overlap))
    require(totals['moving'], 'No presented moving camera with a complete visible shadow pair')
    require(totals['overlapping'], 'No moving shadow pair overlapped ACT collection')
    return dict(totals, fallbacks=dict(Counter(r['reason'] for r in fallbacks.values())),
                misses=dict(Counter(r['reason'] for r in misses.values())))
