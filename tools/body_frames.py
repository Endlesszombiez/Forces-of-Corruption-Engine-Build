"""Verify entire second-display command bodies and their in-tick motion receipts."""
from collections import Counter, defaultdict
import re

from analyze_frame_overlap import FRAME, PRESENT, STORAGE, TICK
from analyze_scene_reuse import SAMPLED, fields
from analyze_view_snapshot import VIEW
from test_combat import RESAMPLE
from test_vulkan import require


LEASE = re.compile(r'Fork display lease serial=\d+ old=\d+ version=\d+ pages=\d+ selection=\d+')
BODY = re.compile(r'Fork body sample sync=\d+ source=\d+ serial=\d+ prefix=\d+ world=\d+ suffix=\d+ '
                  r'uploads=\d+ frame_draws=\d+ applied=\d+ status=-?\d+')


def validate(gameplay):
    frames, displays, views, storage, samples, motions, bodies = ({} for _ in range(7))
    leases = {}
    patterns = (
        ('Fork display lease ', LEASE, leases),
        ('Fork body sample ', BODY, bodies), ('Fork replay ', FRAME, frames),
        ('Fork present ', PRESENT, displays), ('Fork view snapshot ', VIEW, views),
        ('Fork frame storage ', STORAGE, storage), ('Fork resample ', RESAMPLE, samples),
        ('Fork sampled motion ', SAMPLED, motions),
    )
    ticks = defaultdict(list)
    last_frame = last_display = None
    for line_no, line in enumerate(gameplay.splitlines()):
        if line.startswith('Fork tick interval '):
            tick = TICK.fullmatch(line)
            require(tick, 'Malformed ' + line)
            sync, start, end = map(int, tick.groups())
            require(0 < start <= end and sync <= 0xffffffff, 'Invalid ' + line)
            ticks[sync].append((start, end))
            continue
        for prefix, pattern, table in patterns:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), 'Malformed ' + line)
            r = fields(line)
            key = r['id' if table is displays else 'serial']
            require(key not in table, 'Duplicate ' + line)
            r['line'] = line_no
            table[key] = r
            if table is displays:
                r['previous'], last_display = last_display, key
            elif table is frames:
                r['previous'], last_frame = last_frame, key
                r['display'] = last_display
            break

    def worker(serial):
        f = frames.get(serial)
        p = displays.get(f.get('present_id')) if f else None
        require(f and p and f['mode'] == 'worker' and not (f['errors'] or f['status'] or p['status'])
                and f['display'] == p['id'] > 0 and f['sync'] == p['sync'] <= 0xffffffff
                and f['producer'] and f['consumer'] and f['producer'] != f['consumer'] and f.get('generation')
                and 0 < f.get('meshes', 0) <= f['draws'] <= f['commands']
                and 0 < f['queued'] <= f['start'] <= f['first_draw'] <= f['last_draw'] <= f['end'] <= p['at']
                and f['inside'] <= f['draws'] and bool(f['inside']) == bool(f['sample'])
                and (not f['inside'] or f['first_draw'] <= f['sample'] <= f['last_draw']),
                f'Invalid body worker or Present {serial}')
        return f, p

    result = Counter(bodies=len(bodies), moving=0, overlapping=0, moving_inside=0)
    require(leases.keys() == bodies.keys(), 'Unpaired display leases')
    for n, body in bodies.items():
        src, sync = body['source'], body['sync']
        old, first = worker(src)
        frame, second = worker(n)
        lease = leases[n]
        require(second['line'] < lease['line'] < body['line'] and
                lease['version'] - lease['old'] == lease['pages'] <= 16, f'Invalid display lease {n}')
        result.update(pages=lease['pages'])
        sample, motion, arena = samples.get(n), motions.get(n), storage.get(n)
        require(0 < src == n - 1 == frame['previous'] and src not in samples and src not in storage
                and src not in views and n not in views and src not in bodies
                and first['id'] == second['previous'] == second['id'] - 1 and first['at'] <= frame['queued']
                and all(frame[k] == old[k] for k in ('sync', 'producer', 'consumer', 'generation'))
                and arena and arena['pinned'] == old['bytes'] > 0
                and 0 < arena['own'] < frame['bytes'] <= arena['own'] + arena['pinned'],
                f'Invalid pinned body source {n}')
        require(sample and motion and sync == frame['sync'] == sample['sync'] == motion['sync']
                and sample['source'] == src and sample['present_id'] == second['id']
                and not (sample['errors'] or sample['status'] or body['status'])
                and old['line'] < arena['line'] < motion['line'] < second['line']
                and second['line'] < body['line'] < frame['line']
                and second['line'] < sample['line'] < frame['line'], f'Unmatched body receipts {n}')
        require(body['applied'] == 1 and body['world'] and body['suffix']
                and body['frame_draws'] == old['draws'] == frame['draws']
                == body['prefix'] + body['world'] + body['suffix']
                and body['uploads'] <= old['commands'], f'Incomplete body submission {n}')
        require(motion['inside'] <= motion['points'] <= min(2048, sample['worlds'])
                and sample['worlds'] <= min(frame.get('worlds', 0), body['world'])
                and sample['quads'] <= frame.get('quads', 0)
                and bool(motion['inside']) == bool(motion['first'])
                and (not motion['inside'] or frame['first_draw'] <= motion['first'] <= frame['last_draw']),
                f'Invalid retimed body geometry {n}')
        # A mesh receipt is stamped before register restoration. The normal
        # draw return can be later. Require both on one actual next tick.
        stamps = [at for at in (frame['sample'], motion['first']) if at]
        if stamps:
            intervals = ticks.get((sync + 1) & 0xffffffff, ())
            require(sum(a < min(stamps) and max(stamps) < b for a, b in intervals) == 1,
                    f'Unverified body timing {n}')
        result.update({k: body[k] for k in ('prefix', 'world', 'suffix', 'uploads', 'frame_draws')})
        result.update(worlds=sample['worlds'], quads=sample['quads'], points=motion['points'],
                      moving=bool(motion['points']), overlapping=bool(frame['inside']),
                      moving_inside=bool(frame['inside'] and motion['inside']))
    require(result['moving_inside'], 'Missing presented moving body during the next tick')
    return dict(result)
