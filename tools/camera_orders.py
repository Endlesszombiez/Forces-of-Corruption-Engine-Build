"""Audit requested camera classifications against the source and actual worker submissions."""
from collections import Counter, defaultdict
import re

from analyze_frame_overlap import FRAME, PRESENT, STORAGE
from analyze_scene_reuse import fields
from analyze_view_snapshot import LIST, VIEW
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import schema


REQUEST = schema('requested order', 'source serial tree exact known same visible checked')
ORDER = schema('camera order', 'source serial tree visible thread queued start end bound checked')
FALLBACK = re.compile(r'Fork camera fallback source=\d+ serial=\d+ tree=[01] reason=(?:absent|late|changed)')


def validate(gameplay):
    """Count only complete pairs of checked lists actually consumed on a presented view."""
    frames, views, storage, displays, samples = ({} for _ in range(5))
    lists, requests, orders, misses = ({} for _ in range(4))
    patterns = (
        ('Fork requested order ', REQUEST, requests), ('Fork camera order ', ORDER, orders),
        ('Fork camera fallback ', FALLBACK, misses), ('Fork visibility sync=', LIST, lists),
        ('Fork replay ', FRAME, frames), ('Fork present ', PRESENT, displays),
        ('Fork view snapshot ', VIEW, views), ('Fork frame storage ', STORAGE, storage),
        ('Fork resample ', RESAMPLE, samples),
    )
    previous, last = {}, None
    for line in gameplay.splitlines():
        require(not line.startswith('Fork visibility mismatch'), line)
        for prefix, pattern, table in patterns:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), 'Malformed ' + line)
            r = fields(line)
            if 'tree' in r:
                key = r['serial'], r['tree']
                require(r['tree'] in (0, 1) and r['serial'] not in frames
                        and (not r['source'] or r['source'] in frames), 'Out of sequence ' + line)
            else:
                key = r['id' if table is displays else 'serial']
            require(key not in table, 'Duplicate ' + line)
            table[key] = r
            if table is frames:
                previous[key], last = last, key
            break

    def worker(n):
        f = frames.get(n)
        p = displays.get(f.get('present_id')) if f else None
        require(n and f and p and p['id'] and f['mode'] == 'worker' and not f['errors']
                and f['producer'] and f['consumer'] and f['producer'] != f['consumer'] and f.get('generation')
                and f['sync'] == p['sync'] and f['status'] == p['status'] in (0, 141953144)
                and 0 < f.get('meshes', 0) <= f['draws'] <= f['commands']
                and 0 < f['queued'] <= f['start'] <= f['first_draw'] <= f['last_draw'] <= f['end'] <= p['at'],
                f'Invalid camera replay {n}')
        return f, p

    # Exact endpoint selections can be made without issuing a camera job.
    # A moved selection must have both a request and one explicit result.
    expected = {k for k, r in requests.items() if not r['exact']}
    require(expected == {k for k, r in lists.items() if r['source'] and r['moved']}
            and expected == orders.keys() | misses.keys() and orders.keys().isdisjoint(misses),
            'Missing or unexpected camera order or fallback')
    total = Counter(requested=len(expected), exact=len(requests) - len(expected), orders=len(orders),
                    absent=0, late=0, changed=0, pairs=0, occluded=0, visible=0, unknown=0,
                    queue_ns=0, work_ns=0, ready_ns=0)
    matched = defaultdict(dict)
    for key, request in requests.items():
        n, tree = key
        src = request['source']
        old, presented = worker(src)
        frame, _ = worker(n)
        view, arena, selection = views.get(n), storage.get(n), lists.get(key)
        require(view and not view['errors'] and view['source'] == src == previous[n] == n - 1
                and src not in views and src not in storage and src not in samples and n not in samples
                and all(frame[k] == old[k] for k in ('generation', 'sync', 'producer', 'consumer'))
                and all(view[k] == frame[k] for k in ('present_id', 'sync', 'status'))
                and old['present_id'] + 1 == frame['present_id'] and presented['at'] <= frame['queued']
                and arena and arena['pinned'] == old['bytes'] > 0 and arena['own'] == frame['bytes'] > 0,
                f'Unpinned camera view {n}')
        require(selection and selection['source'] == src and selection['sync'] == frame['sync']
                and selection['worker'] == old['consumer']
                and old['start'] <= selection['start'] <= selection['end'] <= old['end']
                and request['checked'] == selection['checked'] == 1 and not selection['endpoint']
                and request['same'] <= request['known'] <= 1
                and request['visible'] == selection['visible'] <= selection['entries'] <= 16384
                and request['exact'] + selection['moved'] == 1, f'Unverified requested list {key}')
        # If the paid list missed, no prior native ordering is known.
        # The new native visibility comparison is still mandatory.
        if request['known']:
            original = lists.get((src, tree))
            require(original and not original['source'] and original['sync'] == old['sync']
                    and original['worker'] not in (0, old['producer']) and original['checked']
                    and 0 < original['start'] <= original['end'] <= old['queued']
                    and original['visible'] <= original['entries']
                    and (not request['same'] or original['visible'] == request['visible']),
                    f'Missing source selection {key}')
        if request['exact']:
            continue
        total['unknown'] += not request['known']
        if key in misses:
            require(misses[key]['source'] == src, f'Unrelated camera fallback {key}')
            total[misses[key]['reason']] += 1
            continue
        order = orders[key]
        require(order['source'] == src and order['visible'] == request['visible'] and order['checked'] == 1
                and order['thread'] not in (0, frame['producer'], frame['consumer'])
                and presented['at'] <= order['queued'] <= order['start'] <= order['end']
                <= order['bound'] <= frame['queued'], f'Invalid camera order {key}')
        total['ready_ns'] += order['bound'] - order['end']
        matched[n][tree] = order

    for n, pair in matched.items():
        job = next(iter(pair.values()))
        total['queue_ns'] += job['start'] - job['queued']
        total['work_ns'] += job['end'] - job['start']
        if len(pair) != 2:
            continue
        a, b = pair[0], pair[1]
        require(all(a[k] == b[k] for k in ('thread', 'queued', 'start', 'end'))
                and a['bound'] <= b['bound']
                and all(lists[n, 0][k] == lists[n, 1][k] for k in ('start', 'end')),
                f'Mixed camera packets {n}')
        if a['visible']:
            if frames[n]['status']:
                total['occluded'] += 1
            else:
                total['pairs'] += 1
                total['visible'] += a['visible'] + b['visible']
    require(total['pairs'], 'No presented two-tree camera order with visible static entries')
    return dict(total)
