"""Verify worker HUD uploads and packed draw returns on presented battle frames."""
from collections import Counter

import analyze_frame_overlap as overlap
from analyze_scene_reuse import fields
from test_vulkan import require
from tick_assets import schema


COUNTERS = ('offered planned submitted quads groups cold capacity unsafe '
            'runs recorded applied draws rendered fallback')
OVERLAY = schema('overlay', 'serial generation ' + COUNTERS + ' first last')


def check_display(row, frame):
    n = row['serial']
    require(n == frame['serial'] and row['generation'] == frame.get('generation')
            and frame['mode'] == 'worker' and frame['producer'] != frame['consumer']
            and frame['status'] == frame['errors'] == 0, f'Invalid overlay worker {n}')
    planned, groups, quads = row['planned'], row['groups'], row['quads']
    require(row['offered'] == planned + row['cold'] + row['capacity'] + row['unsafe']
            and planned == row['submitted'] <= groups <= quads and bool(planned) == bool(quads),
            f'Invalid overlay upload accounting {n}')
    count, first, last = row['rendered'], row['first'], row['last']
    require(row['runs'] <= row['applied'] == row['recorded']
            and row['draws'] == count <= min(row['applied'], frame['draws']),
            f'Incomplete overlay operations {n}')
    # Each packed group needs one draw. Fallback can also count state
    # operations, so it bounds the missing draws rather than matching them.
    require(count <= groups <= count + row['fallback'], f'Unaccounted overlay groups {n}')
    if count:
        require(frame['first_draw'] <= first <= last <= frame['last_draw']
                and (count > 1 or first == last), f'Invalid overlay draw timestamps {n}')
    else:
        require(first == last == 0, f'Unexpected overlay draw timestamps {n}')


def validate(log: str):
    """Require successful assembly and a packed draw during the next tick."""
    _, ready, after = log.partition('Skirmish battle ready:')
    if ready:
        log = after
    # Reuse the replay audit for unique IDs, exact preceding Present, matching
    # sync, ownership, generation, clock order and successful completion.
    audit = overlap.analyze(log, 'worker')
    require(overlap.accepted(audit) and audit['exact_matches'] == audit['presented'],
            f"Rejected overlay replay timeline {audit['first_issues']}")
    totals = Counter(covered=0, missing=0, assembled=0, overlapping=0)
    pending = None
    presented = False
    ticks, returns = {}, []
    for line in log.splitlines():
        if overlap.PRESENT.fullmatch(line):
            require(pending is None, 'Overlay crossed a present boundary')
            presented = True
        elif line.startswith('Fork overlay'):
            require(OVERLAY.fullmatch(line), 'Malformed ' + line)
            require(presented and pending is None, 'Misplaced or duplicate ' + line)
            pending = fields(line)
        elif overlap.FRAME.fullmatch(line):
            presented = False
            if pending is None:
                totals['missing'] += 1
                continue
            frame, row, pending = fields(line), pending, None
            check_display(row, frame)
            totals['covered'] += 1
            totals.update({key: row[key] for key in COUNTERS.split()})
            if row['rendered']:
                if row['groups'] > row['planned'] and not any(
                        row[key] for key in ('cold', 'capacity', 'unsafe', 'fallback')):
                    totals['assembled'] += 1
                if frame['inside']:
                    returns.append(((frame['sync'] + 1) & 0xffffffff, row['last']))
        elif match := overlap.TICK.fullmatch(line):
            sync, start, end = map(int, match.groups())
            require(sync not in ticks, f'Duplicate tick interval {sync}')
            ticks[sync] = start, end
    require(pending is None, 'Overlay without a replay')
    # A draw span intersecting the tick does not prove a draw returned inside it.
    for sync, stamp in returns:
        start, end = ticks[sync]
        totals['overlapping'] += start < stamp < end
    require(totals['assembled'], 'Missing fully assembled worker overlay')
    require(totals['overlapping'], 'Missing packed overlay draw during the next tick')
    return dict(totals)
