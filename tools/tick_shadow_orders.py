"""Check primary shadow jobs against paid visibility, graphics submission and presentation."""
from collections import Counter
import re

from analyze_frame_overlap import BORROWED, FRAME, PRESENT, STORAGE
from analyze_scene_reuse import fields
from analyze_view_snapshot import LIST, VIEW
from test_combat import RESAMPLE
from test_vulkan import require
from tick_assets import LEASE, schema


FIT = schema('sun fit', 'sequence serial sync generation thread queued started classified end collect collected fits checked')
REFIT = schema('sun refit', 'sequence serial sync generation thread queued started classified end collect collected fits checked')
ORDER = schema('sun order', 'sequence serial tree visible thread bound checked reused branches updated')
FALLBACK = re.compile(r'Fork sun fallback serial=[0-9]+ reason=[a-z]+(?:_[a-z]+)*')
MISS = re.compile(r'Fork sun miss serial=[0-9]+ tree=[01] reason=[a-z]+(?:_[a-z]+)*')
PREFIX = schema('bounds prefix', 'serial remaining exact')
CLOSED = schema('bounds closed', 'serial remaining cut queued exact')
TRAVERSAL = schema('closed traversal', 'serial queued begin end tasks')
AFTER_FIT = {'membership', 'dispatch'}
TRAVERSAL_FALLBACKS = {'late', 'settings', 'generation', 'controls', 'camera', 'lighting'}


def validate(gameplay, verify=True, *, require_prefix=False, require_closed=False):
    """Only a successful, unpinned display can prove a visible two-tree overlap."""
    fits, orders, misses, fallbacks = ({} for _ in range(4))
    frames, displays, leases, lists = ({} for _ in range(4))
    refits, prefixes, closed, traversals = ({} for _ in range(4))
    patterns = (
        ('Fork bounds prefix', PREFIX, prefixes),
        ('Fork bounds closed', CLOSED, closed),
        ('Fork closed traversal', TRAVERSAL, traversals),
        ('Fork sun refit', REFIT, refits),
        ('Fork sun fit', FIT, fits), ('Fork sun order', ORDER, orders),
        ('Fork sun fallback', FALLBACK, fallbacks), ('Fork sun miss', MISS, misses),
        ('Fork replay ', FRAME, frames), ('Fork present ', PRESENT, displays),
        ('Fork tick lease ', LEASE, leases), ('Fork visibility sync=', LIST, lists),
        ('Fork frame storage ', STORAGE, None), ('Fork borrowed geometry ', BORROWED, None),
        ('Fork resample ', RESAMPLE, None), ('Fork view snapshot ', VIEW, None),
    )
    pinned = set()
    pending = None
    for index, line in enumerate(gameplay.splitlines()):
        require(not line.startswith('Fork visibility mismatch'), line)
        for prefix, pattern, table in patterns:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line) and 'mismatch' not in line, 'Malformed or mismatched ' + line)
            row = fields(line)
            key = row['id' if table is displays else 'serial']
            if table is None:
                pinned.add(key)
                break
            if 'tree' in row:
                require(row['tree'] in (0, 1), 'Bad tree ' + line)
                key = key, row['tree']
            require(key not in table, 'Duplicate ' + line)
            row['line'] = index
            table[key] = row
            if table is displays:
                pending = key
            elif table is frames:
                row['display'], pending = pending, None
            break
        else:
            require(not line.startswith(('Fork sun ', 'Fork bounds ', 'Fork closed ')), 'Unexpected ' + line)

    require(fits.keys().isdisjoint(refits), 'Primary fit and refit on the same display')
    require(not (prefixes and (closed or traversals)) and not (require_prefix and require_closed),
            'Duplicate shadow strategy')
    for n, batch in closed.items():
        eye, fit, miss = lists.get((n, 0)), fits.get(n), fallbacks.get(n)
        traversal = traversals.get(n)
        dynamic = lists.get((n, 1))
        if dynamic:
            require(eye and traversal and not dynamic['source'] and dynamic['checked'] == 1
                    and dynamic['sync'] == eye['sync'] and dynamic['visible'] <= dynamic['entries'] <= 16384
                    and 0 < dynamic['end'] <= batch['queued']
                    and eye['line'] < dynamic['line'] < traversal['line'], f'Invalid second eye list {n}')
        require(eye and eye['checked'] == 1 and not eye['source']
                and traversal and eye['line'] < traversal['line'] < batch['line']
                and eye['visible'] <= eye['entries'] <= 16384
                and 0 < batch['remaining'] == eye['visible'] // 8
                and 0 < eye['end'] <= batch['cut'] <= batch['queued']
                and traversal['queued'] == batch['queued']
                and n not in refits and n in frames and frames[n]['sync'] == eye['sync']
                and 0 < traversal['queued'] <= traversal['begin'] <= traversal['end'] <= frames[n]['queued']
                and traversal['tasks'] > 0
                and ((batch['exact'] == 1 and fit and fit['queued'] == batch['queued']
                      and batch['line'] < fit['line']
                      and fit['collect'] <= traversal['begin'] <= traversal['end'] <= fit['collected'])
                     or (batch['exact'] == 0 and not fit and miss and miss['reason'] == 'bounds'
                         and batch['line'] < miss['line'])), f'Invalid closed shadow batch {n}')
    for n, traversal in traversals.items():
        if n in closed:
            continue
        frame, miss, eye = frames.get(n), fallbacks.get(n), lists.get((n, 0))
        require(n and n not in fits and n not in refits and frame and miss
                and miss['reason'] in TRAVERSAL_FALLBACKS
                and traversal['line'] < miss['line']
                and (not eye or (not eye['source'] and eye['checked'] == 1
                                 and eye['sync'] == frame['sync']
                                 and eye['line'] < traversal['line']
                                 and 0 < eye['end'] <= traversal['queued']))
                and 0 < traversal['queued'] <= traversal['begin'] <= traversal['end'] <= frame['queued']
                and traversal['tasks'] > 0, f'Invalid unmatched closed traversal {n}')
    exact = len(fits)
    fits.update(refits)
    for n, prefix in prefixes.items():
        eye, fit = lists.get((n, 0)), fits.get(n)
        # The producer splits the checked list, after binding and before
        # submitting the worker. The proof cannot use a later or hidden fit.
        require(eye and fit and not eye['source'] and eye['checked'] == 1 and eye['sync'] == fit['sync']
                and eye['line'] < prefix['line'] < fit['line'] and 0 < eye['end'] <= fit['queued']
                and eye['visible'] <= eye['entries'] <= 16384
                and 0 < prefix['remaining'] == eye['visible'] // 8
                and prefix['exact'] == int(n not in refits), f'Invalid shadow prefix {n}')
    expected = {(n, i) for n, job in fits.items() if job['fits'] and n not in fallbacks for i in (0, 1)}
    require(expected == orders.keys() | misses.keys() and orders.keys().isdisjoint(misses),
            'Missing or unexpected primary shadow tree outcome')
    totals = Counter(jobs=exact, fits=0, orders=len(orders), pairs=0, occluded=0,
                     refits=len(refits), repaired_pairs=0, repaired_overlap=0, repaired_visible=0,
                     visible=0, overlapping=0, overlap_ns=0, queue_ns=0, work_ns=0,
                     fit_ns=0, classify_ns=0, collect_ns=0, reused=0, branches=0, updated=0)
    if closed or traversals:
        totals.update(closed=len(closed), closed_exact=sum(r['exact'] for r in closed.values()),
                      closed_traversals=len(traversals),
                      closed_traversal_ns=sum(r['end'] - r['begin'] for r in traversals.values()),
                      closed_traversal_tasks=sum(r['tasks'] for r in traversals.values()),
                      closed_overlapping=0, closed_overlap_ns=0,
                      closed_classify_overlapping=0, closed_classify_overlap_ns=0)
    if prefixes:
        totals.update(prefixes=len(prefixes), prefix_exact=sum(r['exact'] for r in prefixes.values()),
                      prefix_overlapping=0, prefix_overlap_ns=0)
    for n in fits.keys() | fallbacks.keys():
        frame = frames.get(n)
        present = displays.get(frame.get('present_id')) if frame else None
        require(n and n not in pinned and frame and present and frame['mode'] == 'worker'
                and not frame['errors'] and frame['display'] == present['id'] > 0
                and frame['sync'] == present['sync'] <= 0xffffffff and frame.get('generation')
                and frame['status'] == present['status'] in (0, 141953144)
                and frame['producer'] and frame['consumer'] and frame['producer'] != frame['consumer']
                and 0 < frame.get('meshes', 0) <= frame['draws'] <= frame['commands']
                and 0 < frame['queued'] <= frame['start'] <= frame['first_draw'] <= frame['last_draw']
                <= frame['end'] <= present['at'], f'Invalid primary shadow replay {n}')
        job, fallback = fits.get(n), fallbacks.get(n)
        if fallback:
            require((fallback['reason'] in AFTER_FIT) == bool(job)
                    and (not job or job['fits'] and job['line'] < fallback['line'])
                    and fallback['line'] < present['line'], f'Invalid primary shadow fallback {n}')
        if not job:
            continue
        lease = leases.get(n)
        require(job['sequence'] and job['sync'] == frame['sync'] and job['generation'] == frame['generation']
                and (not lease or all(lease[k] == job[k] for k in ('sync', 'generation', 'sequence')))
                and job['thread'] not in (0, frame['producer'], frame['consumer'])
                and job['checked'] == int(verify and n not in refits) and job['fits'] in (0, 1)
                and (n not in refits or job['fits'])
                and job['line'] < present['line']
                and 0 < job['queued'] <= job['started'] <= job['classified'] <= job['end']
                <= job['collected'] <= frame['queued'] and job['queued'] <= job['collect'] <= job['collected'],
                f'Invalid primary shadow fit {n}')
        totals.update(fits=job['fits'] if n not in refits else 0, queue_ns=job['started'] - job['queued'],
                      work_ns=job['end'] - job['started'], fit_ns=job['classified'] - job['started'],
                      classify_ns=job['end'] - job['classified'], collect_ns=job['collected'] - job['collect'])
        if fallback or not job['fits']:
            continue
        previous, bound = job['line'], job['collected']
        for tree in (0, 1):
            key = n, tree
            outcome = orders.get(key) or misses[key]
            require(previous < outcome['line'] < present['line'], f'Out-of-sequence sun tree {key}')
            previous = outcome['line']
            if key in misses:
                continue
            # Compare only the shared tree capacity, not visibility from different cameras.
            eye = lists.get(key)
            limit = eye['entries'] if eye else 16384
            require((not eye or not eye['source'] and eye['sync'] == frame['sync'] and eye['checked'])
                    and outcome['sequence'] == job['sequence'] and outcome['thread'] == job['thread']
                    and outcome['checked'] == 1 and outcome['visible'] <= limit <= 16384
                    and outcome['reused'] <= limit and outcome['branches'] <= 16384
                    and (n not in refits or not outcome['visible'] or outcome['branches'] or outcome['reused'])
                    and outcome['updated'] <= limit + 16384
                    and bound <= outcome['bound'] <= frame['queued'], f'Invalid primary shadow order {key}')
            bound = outcome['bound']
            totals.update({k: outcome[k] for k in ('reused', 'branches', 'updated')})
        if (n, 0) in misses or (n, 1) in misses:
            continue
        if frame['status']:
            totals['occluded'] += 1
            continue
        visible = orders[n, 0]['visible'] + orders[n, 1]['visible']
        if n in refits:
            # A serial fit with partially reused worker classifications
            # never satisfies the independent fit coverage requirement.
            overlap = job['end'] - max(job['started'], job['collect'])
            totals.update(repaired_pairs=1, repaired_visible=visible, repaired_overlap=int(visible > 0 and overlap > 0))
            continue
        totals.update(pairs=1, visible=visible)
        if visible:
            overlap = job['end'] - max(job['started'], job['collect'])
            totals.update(overlapping=int(overlap > 0), overlap_ns=max(0, overlap))
            if n in closed:
                traversal = traversals[n]
                fit_overlap = min(job['classified'], traversal['end']) - max(job['started'], traversal['begin'])
                classify_overlap = min(job['end'], traversal['end']) - max(job['classified'], traversal['begin'])
                if fit_overlap > 0:
                    totals.update(closed_overlapping=1, closed_overlap_ns=fit_overlap)
                if classify_overlap > 0:
                    totals.update(closed_classify_overlapping=1, closed_classify_overlap_ns=classify_overlap)
            if n in prefixes and overlap > 0:
                totals.update(prefix_overlapping=1, prefix_overlap_ns=overlap)
    if require_closed:
        require(totals['closed_overlapping'], 'No presented exact shadow pair overlapped native closed bounds traversal')
    if require_prefix:
        require(totals['prefix_overlapping'], 'No presented exact shadow pair from current collection')
    require(totals['overlapping'], 'No visible primary shadow pair overlapped ACT collection on a presented frame')
    return dict(totals, fallbacks=dict(Counter(r['reason'] for r in fallbacks.values())),
                misses=dict(Counter(r['reason'] for r in misses.values())))
