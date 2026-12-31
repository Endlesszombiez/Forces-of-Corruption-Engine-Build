"""Audit a hidden scout campaign writer's graphics transitions and battle overlap."""
from collections import Counter
import re

from analyze_frame_overlap import FALLBACK, FRAME, PRESENT, accepted, analyze


_FIELDS = ('generation serial thread owner attached worker submitted reclaimed cancelled outstanding busy '
           'awaiting producing capturing uploads failed fault exception drained complete').split()
_TRANSITION = re.compile(
    r'Fork generation reason=(battle_load|mode_pop|mode_clear) phase=(before|after)' +
    ''.join(fr' {field}=(-?\d+)' for field in _FIELDS))
_RETIRE = re.compile(
    r'Fork retirement generation=(\d+) submitted=(\d+) reclaimed=(\d+) cancelled=(\d+) '
    r'peak=(\d+) unresolved=(\d+) owner=(\d+)')
_DISPATCH = re.compile(r'Fork frame dispatch id=(\d+) scheduled=([01]) requested=([01]) submitted=([01]) reason=(\w+)')
_GALAXY = re.compile(r'Fork galaxy id=([1-9]\d*) generation=([1-9]\d*) submitted=([01])')
_RESAMPLE = re.compile(
    r'Fork resample sync=(\d+) source=(\d+) serial=(\d+) present_id=(\d+) worlds=\d+ quads=\d+ status=0 errors=0')
_BORROWING = ('Fork resample', 'Fork view snapshot', 'Fork mapped view', 'Fork borrowed geometry',
              'Fork frame storage', 'Fork scene reuse', 'Fork sampled motion', 'Fork mapped sample',
              'Fork mapped resolve', 'Fork view templates', 'Fork projected view', 'Fork offscreen view')
# Begin() can reject a request before recording any commands. All other
# successful fallbacks flush a captured prefix and issue a retirement query.
_EARLY_FALLBACK = {'nested', 'fp_environment', 'worker_creation', 'gpu_event', 'arena',
                   'device_state', 'gpu_backpressure'}
_SHUTDOWN = 'Fork graphics shutdown: registered=0 device_refs=0'


def dispatch(report, *, tactical_slot=False):
    """Join each decision with its own Present, including direct draws."""
    active = False
    exit_reason = 'mode_clear' if tactical_slot else 'mode_pop'
    decisions, presents, replay = {}, {}, {}
    fallback = Counter()
    for line in report.splitlines():
        if line.startswith('Fork generation reason=battle_load phase=after '):
            active = True
        if line.startswith(f'Fork generation reason={exit_reason} phase=after '):
            active = False
        if not active:
            continue
        if line.startswith('Fork frame dispatch'):
            row = _DISPATCH.fullmatch(line)
            if not row or row[1] in decisions:
                raise ValueError('Invalid frame dispatch decision')
            decisions[row[1]] = row.groups()[1:]
        elif row := FRAME.fullmatch(line):
            if row[22] in replay or row[3] != 'worker' or row[13] != '0' or row[14] != '0':
                raise ValueError('Invalid frame replay')
            replay[row[22]] = row
        elif row := PRESENT.fullmatch(line):
            if row[1] in presents or row[3] != '0':
                raise ValueError('Invalid frame presentation')
            presents[row[1]] = row
        elif row := FALLBACK.fullmatch(line):
            fallback[row[1]] += 1
    if active or not decisions or decisions.keys() != presents.keys() or not replay.keys() <= decisions.keys():
        raise ValueError('Missing frame dispatch or presentation')
    counts = Counter()
    for key, (scheduled, requested, submitted, reason) in decisions.items():
        issued = key in replay
        sync = presents[key][2]
        if (issued != (submitted == '1') or (issued and replay[key][1] != sync)
                or (requested == '1') != (reason in ('scheduled', 'modal'))
                or (issued and requested != '1')):
            raise ValueError('Inconsistent dispatch for frame ' + key)
        if requested == '1' and scheduled != '1':
            raise ValueError('Unpaced worker submission')
        if not issued and requested == '1':
            fallback[sync] -= 1
        counts[reason, issued] += 1
    if any(fallback.values()):
        raise ValueError('Unexplained fallback')
    return counts


def uploads(report: str) -> dict:
    """Only count a recording if the checking command completed on a presented worker frame."""
    queued = {}
    completed = set()
    for line in report.splitlines():
        if line.startswith('Fork movie upload'):
            match = re.fullmatch(r'Fork movie upload serial=(\d+) generation=(\d+) width=(\d+) height=(\d+) bytes=(\d+)', line)
            if not match:
                raise ValueError('Malformed movie command')
            serial, generation, width, height, size = map(int, match.groups())
            if not (serial and generation and width and height and width * height * 4 <= size <= 4 * 1024 * 1024
                    and serial not in queued):
                raise ValueError('Invalid or duplicate movie command')
            queued[serial] = (generation, size)
        elif match := FRAME.fullmatch(line):
            serial = int(match[2])
            if serial not in queued:
                continue
            generation, size = queued[serial]
            if not (match[3] == 'worker' and match[13] == match[14] == '0' and int(match[6]) >= size
                    and match[20] == str(generation) and match[22] and serial not in completed):
                raise ValueError('Movie command replay mismatch')
            completed.add(serial)
    if not completed or completed != queued.keys():
        raise ValueError('Missing independently replayed movie commands')
    return dict(count=len(completed), bytes=sum(size for _, size in queued.values()))


def verify(report: str) -> dict:
    """Require a successful worker timeline between battle load and the matching mode pop."""
    return _lifecycle(report)


def movie_transitions(report: str) -> dict:
    """Verify disjoint uploads and fresh endpoints across adjacent displays."""
    from analyze_scene_reuse import fields
    from test_vulkan import require
    from endpoint_assets import ENDPOINT, LEASE, DRAW
    pattern = re.compile(r'Fork movie transition serial=(\d+) sequence=(\d+) prior=(\d+) revision=(\d+)')
    write = re.compile(r'Fork scene miss sync=(\d+) serial=(\d+) reason=resource_write')
    issued, changed, pinned, drawn = set(), set(), set(), set()
    transfers, leases, endpoints, frames, displays = {}, {}, {}, {}, {}
    for line in report.splitlines():
        if line.startswith('Fork movie transition'):
            m = pattern.fullmatch(line)
            require(m, 'Malformed movie transition')
            n, sequence, before, after = map(int, m.groups())
            require(n > 1 and n not in transfers and n not in leases and sequence and
                    (n-1, frames.get(n-1, {}).get('sync')) in changed and n-1 in issued and
                    0 < after == before + 1 < 2**64, 'Unexpected upload revision or order')
            transfers[n] = sequence
        elif line.startswith('Fork movie upload '):
            row = fields(line)
            require(row['serial'] not in frames, 'Late movie command')
            issued.add(row['serial'])
        elif m := write.fullmatch(line):
            changed.add((int(m[2]), int(m[1])))
        elif line.startswith('Fork frame storage '):
            pinned.add(fields(line)['serial'])
        elif LEASE.fullmatch(line) or ENDPOINT.fullmatch(line) or FRAME.fullmatch(line) or PRESENT.fullmatch(line):
            row = fields(line)
            table = (leases if line.startswith('Fork tick lease ') else endpoints if line.startswith('Fork endpoint ')
                     else displays if line.startswith('Fork present ') else frames)
            key = row['id'] if table is displays else row['serial']
            require(key not in table, 'Duplicate movie frame identity')
            table[key] = row
        elif DRAW.fullmatch(line):
            drawn.add(fields(line)['serial'])
    if transfers:
        uploads(report)
    for n, sequence in transfers.items():
        a, b = frames.get(n-1), frames.get(n)
        src, dst = leases.get(n-1), endpoints.get(n)
        require(src and dst and a and b and n-1 not in pinned and n not in pinned and n-1 not in endpoints
                and sequence == src['sequence'] == dst['sequence'] and leases.get(n) == dst
                and src['sync'] == dst['sync'] == a['sync'] == b['sync']
                and src['generation'] == dst['generation'] == a['generation'] == b['generation']
                and a['mode'] == b['mode'] == 'worker' and not a['errors'] and not b['errors']
                and a['producer'] == b['producer'] and a['consumer'] == b['consumer'] != a['producer']
                and not a['status'] and not b['status'] and a['present_id']+1 == b['present_id'],
                f'Unverified movie transition {n}')
        p, q = displays.get(a['present_id']), displays.get(b['present_id'])
        require(p and q and not p['status'] and not q['status'] and p['sync'] == q['sync'] == a['sync']
                and 0 < a['queued'] <= a['start'] <= a['first_draw'] <= a['last_draw'] <= a['end']
                <= p['at'] <= b['queued'] <= b['end'] <= q['at'], f'Unordered movie transition {n}')
    return dict(count=len(transfers), draws=len(transfers.keys() & drawn))


def display_admissions(report: str, *, galaxy=False) -> dict:
    """Join a repeat display to the fixed step admitted from the same pump."""
    from analyze_frame_overlap import TICK
    from analyze_scene_reuse import fields
    from endpoint_assets import DRAW, ENDPOINT, PATTERNS
    from test_vulkan import require
    step = re.compile(r'Fork fixed step sync=(\d+) hz=(\d+) credit=(\d+) mode=(\d+)')
    admission = re.compile(r'Fork display admission sync=(\d+) sampled=(\d+) credit=(\d+)')
    admitted, intervals, frames, endpoints, draws, phases = {}, {}, {}, {}, {}, set()
    eligible = pending = None
    publications = {}
    checked, applied = set(), set()
    for line in report.splitlines():
        if match := _GALAXY.fullmatch(line):
            eligible = int(match[1]) if galaxy and match[3] == '1' else None
            if eligible:
                publications[eligible] = int(match[2])
            pending = None
        elif match := _DISPATCH.fullmatch(line):
            eligible = int(match[1]) if not galaxy and match.groups()[1:] == ('1', '1', '1', 'scheduled') else None
            pending = None
        elif line.startswith(('Fork mouse update returned:', 'Fork generation', 'Fork retirement', 'Fork load ')):
            eligible = pending = None
        elif match := step.fullmatch(line):
            if eligible:
                require(int(match[1]) not in intervals, 'Late fixed step')
            pending = (eligible, *map(int, match.groups()))
            eligible = None
        elif match := TICK.fullmatch(line):
            row = fields(line)
            if pending and pending[0]:
                require(pending[1] == row['sync'] and row['sync'] not in intervals,
                        'Misordered or duplicate interval')
            intervals[row['sync']] = row
        elif line.startswith('Fork display admission'):
            match = admission.fullmatch(line)
            require(match and pending and pending[0], 'Unscheduled or duplicate admission')
            sync, _, credit = map(int, match.groups())
            pid, frame, hz, paid, mode = pending
            pending = None
            require(sync == frame and mode == (0 if galaxy else 2) and 0 < hz <= 1000 and credit == paid < 1000
                    and sync in intervals and pid not in admitted and sync not in admitted.values(),
                    'Incorrect admitted step')
            admitted[pid] = sync
        elif FRAME.fullmatch(line):
            row = fields(line)
            frames[row['present_id']] = row
        elif ENDPOINT.fullmatch(line):
            row = fields(line)
            endpoints[row['serial']] = row
        elif PATTERNS['visibility sync='].fullmatch(line):
            row = fields(line)
            if not row['tree'] and row['checked'] and row['visible'] and row['endpoint']:
                checked.add(row['serial'])
        elif PATTERNS['endpoint material'].fullmatch(line):
            row = fields(line)
            if row['applied']:
                applied.add(row['serial'])
        elif DRAW.fullmatch(line):
            row = fields(line)
            draws[row['serial']] = row
        elif PATTERNS['endpoint phase'].fullmatch(line):
            phases.add(fields(line)['serial'])
    matched = closed = 0
    example = None
    for pid, sync in admitted.items():
        frame = frames.get(pid)
        require(frame and frame['sync']+1 == sync and frame['mode'] == 'worker' and not frame['status']
                and not frame['errors'] and frame['queued'] <= intervals[sync]['start'],
                f'Invalid admitted display {pid}')
        serial = frame['serial']
        if galaxy:
            tick = intervals[sync]
            require(frame['generation'] == publications[pid] and frame['consumer'] != frame['producer'],
                    'Incorrect galactic generation or owner')
            if frame['inside']:
                require(tick['start'] < frame['sample'] < tick['end'] and
                        frame['first_draw'] <= frame['sample'] <= frame['last_draw'],
                        'Incorrect admitted galactic draw')
                matched += 1
                if not example:
                    example = dict(serial=serial, present_id=pid, sync=sync-1, generation=frame['generation'],
                                   producer=frame['producer'], consumer=frame['consumer'], queued=frame['queued'],
                                   first=frame['first_draw'], last=frame['last_draw'], at=frame['sample'],
                                   inside=frame['inside'], start=tick['start'], end=tick['end'])
            continue
        if serial not in draws or serial not in checked or serial not in applied:
            continue
        draw, tick = draws[serial], intervals[sync]
        require(serial in endpoints and endpoints[serial]['sync'] == frame['sync']
                and tick['start'] < draw['at'] < tick['end'], 'Incorrect admitted draw')
        matched += 1
        closed += serial in phases
        if not example:
            example = dict(**draw, present_id=pid, sync=sync-1, sequence=endpoints[serial]['sequence'],
                           start=tick['start'], end=tick['end'])
    if galaxy:
        require(example, 'No restored galactic draw during a step admitted after publication')
        return dict(admitted=len(admitted), matched=matched, example=example)
    require(example, 'No direct paid draw during a step admitted after publication')
    return dict(admitted=len(admitted), matched=matched, closed=closed, example=example)


def _sky_generation(lines, begin, end, generation):
    """Sky data can precede the restore callback but never the native load."""
    from test_vulkan import require
    found = False
    for i, line in enumerate(lines):
        if not line.startswith(('Fork sky page ', 'Fork sky inputs ', 'Fork sky lease ', 'Fork sky materials ',
                                'Fork sky routes ', 'Fork sky program ', 'Fork sky sorted ', 'Fork sky fetch ', 'Fork sky packet ', 'Fork sky geometry ', 'Fork sky fixed ',
                                'Fork sky draws ', 'Fork sky facing ')):
            continue
        require(begin < i < end, 'Sky publication outside tactical mode')
        if line.startswith(('Fork sky program ', 'Fork sky sorted ', 'Fork sky fetch ', 'Fork sky packet ', 'Fork sky geometry ', 'Fork sky fixed ',
                            'Fork sky draws ', 'Fork sky facing ')):
            require(f' generation={generation} ' in line + ' ', 'Wrong sky generation')
        found |= line.startswith(('Fork sky geometry ', 'Fork sky materials ', 'Fork sky program ', 'Fork sky sorted ', 'Fork sky fetch ', 'Fork sky packet '))
    if found:
        from sky_frames import validate
        return validate('\n'.join(lines[begin + 1:end]))
    return None


def tactical_snapshots(report: str, *, require_admission=False) -> dict:
    """Join endpoint receipts only inside the verified battle generation."""
    from endpoint_assets import coverage
    from test_vulkan import require
    lines = report.splitlines()
    events = [(i, m[1], int(m[3])) for i, line in enumerate(lines)
              if (m := _TRANSITION.fullmatch(line)) and m[2] == 'after' and m[1] in ('battle_load', 'mode_pop')]
    require([event[1] for event in events] == ['battle_load', 'mode_pop'], 'Expected a single tactical interval')
    (begin, _, generation), (end, _, after) = events
    require(generation and after == generation + 1, 'Unverified tactical generation')
    for i, line in enumerate(lines):
        if line.startswith(('Fork endpoint ', 'Fork tick assets ', 'Fork tick lease ', 'Fork removal collection ',
                            'Fork movie transition')):
            require(begin < i < end, 'Tactical publication outside battle')
            if line.startswith(('Fork endpoint assets ', 'Fork tick assets ', 'Fork tick lease ')):
                require(f' generation={generation} ' in line + ' ', 'Wrong tactical asset generation')
    battle = '\n'.join(lines[begin+1:end])
    movies = movie_transitions(battle)
    proof = dict(coverage(battle), movie_transitions=movies)
    sky = _sky_generation(lines, begin, end, generation)
    if sky is not None:
        proof['sky'] = sky
    if require_admission:
        proof['admissions'] = display_admissions(battle)
    return proof


def cycle(report: str) -> dict:
    """Join one stock withdrawal's two galactic legs to its verified tactical interval."""
    summary = verify(report)
    dispatch(report)
    phase = 'before_battle'
    counts = Counter()
    generation = pending = fallback = source = dependent = None
    queries = last_id = 0
    draining = storage = False

    def require(ok, detail):
        if not ok:
            raise ValueError(f'Campaign cycle line {number}: {detail}')

    # ACQ publishes at most one pending frame. A final Present/replay may
    # occur inside the fence, but never after retirement or in the next mode.
    for number, line in enumerate(report.splitlines(), 1):
        if match := _TRANSITION.fullmatch(line):
            reason, edge = match[1], match[2]
            row = dict(zip(_FIELDS, map(int, match.groups()[2:])))
            if not row['attached']:
                require(reason == 'mode_clear' and not pending and not fallback, 'detached transition')
                continue
            draining = edge == 'before'
            if draining:
                require(generation in (None, row['generation'])
                        and 0 <= queries - row['submitted'] <= row['awaiting']
                        and not fallback and bool(pending) == bool(row['awaiting']), 'wrong generation at drain')
                generation = row['generation']
                continue
            require(not pending and not fallback and not queries, 'unfinished dispatch at transition')
            generation, queries, source = row['generation'], 0, None
            if reason == 'battle_load':
                require(phase == 'before_battle' and counts[phase], 'missing pre-battle galaxy')
                phase = 'battle'
            elif reason == 'mode_pop':
                require(phase == 'battle', 'unexpected battle return')
                phase = 'after_battle'
            elif phase == 'after_battle':
                phase = 'closed'
            else:
                require(phase == 'before_battle' and not counts[phase], 'unexpected mode clear')
        elif match := _RETIRE.fullmatch(line):
            require(not pending and not fallback and int(match[1]) == generation
                    and int(match[2]) == queries, 'untracked retirement')
            # Quit may drain before clear.
            generation, queries, source = generation + 1, 0, None
        elif line.startswith('Fork fallback'):
            match = FALLBACK.fullmatch(line)
            require(match and not draining and not pending and fallback is None, 'unexplained fallback')
            fallback = match.groups()
        elif line.startswith(('Fork galaxy', 'Fork frame dispatch')):
            tactical = phase == 'battle'
            match = (_DISPATCH if tactical else _GALAXY).fullmatch(line)
            require(match and phase != 'closed' and not draining and not pending
                    and int(match[1]) > last_id, 'stale or misplaced dispatch')
            if tactical:
                requested, issued = match[3] == '1', match[4] == '1'
            else:
                require(generation in (None, int(match[2])), 'stale galaxy generation')
                generation = int(match[2])
                requested, issued = True, match[3] == '1'
            require((fallback is not None) == (requested and not issued), 'unexplained fallback')
            if issued or (fallback and fallback[1] not in _EARLY_FALLBACK):
                queries += 1
            pending = int(match[1]), issued
        elif match := PRESENT.fullmatch(line):
            require(int(match[1]) > last_id, 'stale Present')
            last_id = int(match[1])
            if not pending:
                # Direct menu and loading draws have no galactic request.
                require(fallback is None and phase != 'battle', 'unmatched direct Present')
                continue
            require(last_id == pending[0] and (not fallback or fallback[0] == match[2]),
                    'wrong Present or fallback sync')
            fallback = None
            if not pending[1]:
                pending = source = None
        elif line.startswith(_BORROWING):
            require(phase == 'battle' and pending and pending[1] and source, 'unexpected tactical borrowing')
            # The full timeline checks borrowed geometry sizes and uploads.
            # Also bind every supporting receipt to this same tactical pair.
            fields = dict(re.findall(r'(\w+)=(\d+)', line))
            sync, serial, pid = source
            require(fields.get('serial') == str(serial + 1) and pending[0] == pid + 1
                    and fields.get('sync', sync) == sync and fields.get('source', str(serial)) == str(serial)
                    and fields.get('present_id', str(pid + 1)) == str(pid + 1), 'wrong tactical source')
            if line.startswith('Fork frame storage'):
                storage = True
            if line.startswith(('Fork resample', 'Fork view snapshot')):
                require(not dependent and (not line.startswith('Fork resample') or _RESAMPLE.fullmatch(line)),
                        'invalid dependent receipt')
                dependent = fields['serial']
        elif match := FRAME.fullmatch(line):
            require(pending == (last_id, True) and int(match[22]) == last_id
                    and int(match[20]) == generation, 'unmatched worker replay')
            require(storage == bool(dependent) and (not dependent or
                    (source[0] == match[1] and dependent == match[2])), 'incomplete tactical borrowing')
            storage = False
            counts[phase] += 1
            source = None if dependent else (match[1], int(match[2]), last_id)
            dependent = pending = None
        elif line.startswith('Fork graphics shutdown'):
            require(phase in ('after_battle', 'closed') and not pending and not fallback, 'premature shutdown')
            phase = 'closed'

    require(counts['after_battle'] and not pending and not fallback and not queries
            and counts['battle'] == summary['battle_presented'] and sum(counts.values()) == summary['presented'],
            'incomplete withdrawal cycle')
    summary.update(before_battle=counts['before_battle'], after_battle=counts['after_battle'])
    return summary


def galactic(report: str, *, require_admission=False) -> dict:
    """Audit a cold galactic load and require overlap in the restored game."""
    decisions, presents, replays = {}, {}, {}
    fallbacks, attempts = Counter(), Counter()
    generation = None
    epoch = restored = 0
    dialog = cleared = loaded = closing = False
    lines = report.splitlines()

    def require(ok, detail):
        if not ok:
            raise ValueError(f'Galactic replay line {number}: {detail}')

    for number, line in enumerate(lines, 1):
        if line.startswith('Fork load dialog opened:'):
            require(not dialog and re.search(r' title=Fork(Postbattle|Arrival) title_match=1 ', line),
                    'wrong native load dialog')
            dialog = True
        elif line.startswith('Fork generation'):
            match = _TRANSITION.fullmatch(line)
            require(match and match[1] == 'mode_clear', 'unexpected tactical transition')
            row = dict(zip(_FIELDS, map(int, match.groups()[2:])))
            if not row['attached']:
                continue
            if match[2] == 'before':
                require(generation is None or row['generation'] == generation, 'clear skipped a generation')
                require(row['submitted'] <= attempts[row['generation']], 'untracked submission before clear')
            else:
                epoch += 1
                generation = row['generation']
                if restored:
                    closing = True
                elif dialog:
                    require(not loaded, 'clear after native restore')
                    cleared = True
        elif line.startswith('Fork save load returned:'):
            require(cleared and not loaded and line == 'Fork save load returned: result=1', 'missing load fence')
            loaded = True
        elif line.startswith('Fork load state restored:'):
            require(loaded and not restored, 'unexpected campaign restoration')
            restored = number
        elif line.startswith('Fork galaxy'):
            match = _GALAXY.fullmatch(line)
            require(match and not closing, 'invalid or late galactic dispatch')
            pid, gen, submitted = map(int, match.groups())
            require(pid not in decisions and pid not in presents and generation in (None, gen),
                    'stale or duplicate galactic dispatch')
            generation = gen
            decisions[pid] = gen, submitted, epoch, bool(restored)
            attempts[gen] += 1
        elif line.startswith('Fork present '):
            match = PRESENT.fullmatch(line)
            require(match and match[3] == '0' and int(match[1]) not in presents, 'invalid Present')
            presents[int(match[1])] = epoch, int(match[2])
        elif line.startswith('Fork replay'):
            match = FRAME.fullmatch(line)
            require(match and match[22] and match[20], 'unidentified replay')
            pid = int(match[22])
            require(pid in decisions and pid not in replays
                    and decisions[pid][:3] == (int(match[20]), 1, epoch)
                    and presents.get(pid) == (epoch, int(match[1])), 'unmatched galactic replay')
            replays[pid] = decisions[pid][3]
        elif line.startswith('Fork fallback'):
            match = FALLBACK.fullmatch(line)
            require(match, 'malformed fallback')
            fallbacks[epoch, int(match[1])] += 1
        elif line.startswith('Fork retirement'):
            match = _RETIRE.fullmatch(line)
            require(match and int(match[1]) == generation and int(match[2]) <= attempts[generation],
                    'untracked retirement')
            # Quit also drains before mode_clear. A drain advances the
            # generation even when it is outside a mode transition.
            generation += 1
        elif line.startswith(('Fork frame dispatch', 'Fork resample', 'Fork view snapshot', 'Fork mapped view',
                              'Fork borrowed geometry', 'Fork frame storage', 'Fork scene reuse')):
            raise ValueError('Unexpected tactical dispatch or scene reuse')

    if not restored or not closing:
        raise ValueError('Missing campaign restore or final mode clear')
    for pid, (_, submitted, phase, _) in decisions.items():
        require(pid in presents and presents[pid][0] == phase and submitted == (pid in replays),
                f'incomplete galactic dispatch {pid}')
        if not submitted:
            fallbacks[presents[pid]] -= 1
    require(not any(fallbacks.values()), 'unexplained fallback')
    # The last packet published before the restoration callback can finish
    # during the next update. It cannot count toward the restored timeline.
    tail = []
    for line in lines[restored:]:
        if line.startswith('Fork replay') and not replays[int(FRAME.fullmatch(line)[22])]:
            continue
        tail.append(line)
    timeline = '\n'.join(tail)
    after = analyze(timeline, 'worker')
    require(accepted(after) and after['exact_matches'] == after['presented'] == sum(replays.values()),
            f'invalid restored timeline {after["first_issues"]}')
    summary = _lifecycle(report, after)
    summary['before_load'] = len(replays) - after['presented']
    summary['after_load'] = summary.pop('battle_presented')
    if require_admission:
        summary['admissions'] = display_admissions(timeline, galaxy=True)
    return summary


def tactical_restore(report: str) -> dict:
    """Verify a native mid-battle restore with no parent galaxy or battle pop."""
    from endpoint_assets import coverage
    from test_vulkan import require
    lines = report.splitlines()

    def single(prefix):
        matches = [i for i, line in enumerate(lines) if line.startswith(prefix)]
        require(len(matches) == 1, 'Expected exactly one ' + prefix)
        return matches[0]

    dialog = single('Fork load dialog opened:')
    loaded = single('Fork save load returned:')
    restored = single('Fork tactical state restored:')
    done = single('Fork space tactical complete:')
    events = [(i, m) for i, line in enumerate(lines) if (m := _TRANSITION.fullmatch(line))]
    require([(m[1], m[2]) for _, m in events] == [('mode_clear', 'before'), ('mode_clear', 'after')] * 2,
            'Expected tactical load and shutdown clears')
    first, opened, close, _ = events
    require(dialog < first[0] < opened[0] < loaded < restored < done < close[0] and
            ' title=ForkTacticalProbe title_match=1 ' in lines[dialog] and
            lines[loaded] == 'Fork save load returned: result=1', 'Invalid tactical load order')
    fence = dict(zip(_FIELDS, map(int, opened[1].groups()[2:])))
    generation = fence['generation']
    require(fence['attached'] and generation, 'Tactical load did not drain the graphics channel')

    # The first RenderReturned verifies the restored actors during Present.
    # Its replay log follows that callback. Verify the entire display and
    # retirement, but never use it as post-restore overlap evidence.
    bootstrap = None
    decisions, displays, replays = {}, {}, {}
    for i, line in enumerate(lines):
        if line.startswith(('Fork galaxy ', 'Fork fallback', 'Fork visibility mismatch')):
            raise ValueError('Unexpected cold tactical path ' + line)
        if line.startswith(('Fork endpoint ', 'Fork tick lease ', 'Fork tick assets ', 'Fork removal collection ')):
            require(loaded < i < close[0] and
                    (restored < i or line.startswith(('Fork tick assets ', 'Fork tick lease '))),
                    'Asset published outside restored mode')
            if line.startswith(('Fork endpoint assets ', 'Fork tick lease ', 'Fork tick assets ')):
                require(f' generation={generation} ' in line + ' ', 'Wrong restored asset generation')
        elif line.startswith('Fork frame dispatch'):
            row = _DISPATCH.fullmatch(line)
            require(row and row[1] not in decisions, 'Malformed or duplicate tactical dispatch')
            decisions[row[1]] = i, row.groups()[1:]
        elif line.startswith('Fork present '):
            row = PRESENT.fullmatch(line)
            require(row and row[1] not in displays, 'Invalid tactical presentation')
            displays[row[1]] = i, row[2], row[3]
        elif line.startswith('Fork replay'):
            row = FRAME.fullmatch(line)
            require(row and row[22] in decisions and row[22] in displays and row[22] not in replays,
                    'Unmatched restored replay')
            pid = row[22]
            dispatch_at, decision = decisions[pid]
            present_at, sync, status = displays[pid]
            require(loaded < dispatch_at < present_at < i < close[0] and decision == ('1', '1', '1', 'scheduled')
                    and row[1] == sync and row[13] == row[14] == status == '0' and row[3] == 'worker'
                    and int(row[20] or 0) == generation and int(row[2]) > fence['serial'],
                    'Stale or unsuccessful tactical replay')
            if dispatch_at < restored:
                require(not replays and present_at < restored < i and int(row[2]) == fence['serial'] + 1
                        and any(event.startswith('Fork campaign loop: stage=RenderReturned ')
                                and f' renders={pid} sync_frame={sync} ' in event
                                for event in lines[present_at+1:restored]), 'Invalid first restored display')
                bootstrap = i
            replays[pid] = i

    require(bootstrap and len(replays) > 1 and all((flags[1] == flags[2] == '1' and pid in replays) or
                             (flags[1] == flags[2] == '0' and pid not in replays)
                             for pid, (_, flags) in decisions.items()), 'Missing tactical replay')
    battle = '\n'.join(lines[bootstrap+1:close[0]])
    stats = analyze(battle, 'worker')
    require(accepted(stats) and stats['exact_matches'] == stats['presented'] == len(replays) - 1,
            f'Invalid restored tactical timeline {stats["first_issues"]}')
    summary = _lifecycle(report, stats)
    require(summary['retired'] == {generation: len(replays)}, 'Unmatched restored retirement')
    summary['after_load'] = summary.pop('battle_presented')
    summary['snapshots'] = coverage(battle)
    sky = _sky_generation(lines, loaded, close[0], generation)
    if sky is not None:
        # Includes the first restored display for lifetime checks only.
        # Only post-bootstrap admissions can witness simulation overlap.
        summary['sky'] = sky
    summary['admissions'] = display_admissions(battle)
    require(summary['admissions']['example']['present_id'] in
            {int(pid) for pid, i in replays.items() if i < done}, 'No in-battle restored admission')
    return summary


def tactical_save(report: str) -> dict:
    """Require worker draws on both sides of the stock native tactical writer."""
    from endpoint_assets import coverage
    from test_vulkan import require
    lines = report.splitlines()
    events = [(i, m) for i, line in enumerate(lines) if (m := _TRANSITION.fullmatch(line))]
    require([(m[1], m[2]) for _, m in events] ==
            [(reason, phase) for reason in ('battle_load', 'mode_clear') for phase in ('before', 'after')],
            'Expected one tactical entry and shutdown without a pop')
    begin, opened = events[1]
    end = events[2][0]
    gen = int(opened[3])
    require(gen and int(opened[4]) == 0, 'Unexpected pre-battle graphics work')
    markers = ('Fork scout save request:', 'Fork tactical snapshot:', 'Fork save file write returned:',
               'Fork save file verified:', 'Fork tactical save complete:', 'Fork save dialog complete:')
    # A campaign autosave can precede tactical play. The requested
    # checkpoint owns the native return between capture and verification.
    request = next((i for i, line in enumerate(lines) if line.startswith(markers[0])), len(lines))
    indices = [i for i, line in enumerate(lines) if line.startswith(markers)
               and (not line.startswith(markers[2]) or i > request)]
    require(len(indices) == len(markers) and all(lines[i].startswith(s) for i, s in zip(indices, markers))
            and begin < indices[0] and indices[-1] < end and lines[indices[2]] == markers[2] + ' result=1',
            'Incorrect tactical writer order')
    requested, _, _, verified, resumed, _ = indices
    before = after = 0
    decisions = {}
    for i, line in enumerate(lines):
        if line.startswith(('Fork galaxy ', 'Fork fallback', 'Fork visibility mismatch')):
            raise ValueError('Unexpected tactical writer path ' + line)
        if line.startswith(('Fork endpoint ', 'Fork tick lease ', 'Fork tick assets ', 'Fork removal collection ')):
            require(begin < i < end, 'Tactical writer assets outside battle')
            if line.startswith(('Fork endpoint assets ', 'Fork tick lease ', 'Fork tick assets ')):
                require(f' generation={gen} ' in line + ' ', 'Wrong tactical writer asset generation')
        elif row := _DISPATCH.fullmatch(line):
            decisions[row[1]] = i
        elif row := FRAME.fullmatch(line):
            start = decisions.get(row[22], -1)
            require(begin < start < i < end and int(row[20] or 0) == gen, 'Stale tactical writer replay')
            if lines[start].endswith(' reason=scheduled'):
                before += i < requested
                after += verified < start and i < resumed
    require(before and after, 'Missing worker playback before save or after verified file write')
    counts = dispatch(report, tactical_slot=True)
    result = _lifecycle(report, tactical_slot=True)
    require(result['retired'] == {gen: result['presented']} and
            result['presented'] == sum(n for (_, issued), n in counts.items() if issued),
            'Unmatched tactical writer submissions')
    battle = '\n'.join(lines[begin+1:end])
    result.update(before_save=before, after_save=after, dispatch=dict(counts),
                  snapshots=coverage(battle), admissions=display_admissions(battle))
    return result


def _lifecycle(report, restored=None, *, tactical_slot=False):
    lines = report.splitlines()
    pending = battle = None
    shutdown = False
    transitions = Counter()
    replays = Counter()
    retired = {}
    owner = last_serial = serial_floor = generation_floor = 0
    battle_stats = restored
    number = 0

    def require(ok, message):
        if not ok:
            raise ValueError(f'Graphics lifecycle line {number}: {message}')

    def check_owner(tid):
        nonlocal owner
        require(tid > 0 and (not owner or tid == owner), 'graphics owner changed')
        owner = tid

    for number, line in enumerate(lines, 1):
        if line.startswith('Fork graphics shutdown'):
            require(line == _SHUTDOWN and not shutdown and not pending, 'invalid graphics shutdown')
            shutdown = True
        elif line.startswith('Fork replay'):
            match = FRAME.fullmatch(line)
            require(match and match[3] == 'worker' and match[20] and match[22] and not shutdown,
                    'missing worker replay, generation or present ID')
            check_owner(int(match[15]))
            gen, serial = int(match[20]), int(match[2])
            require(gen >= generation_floor and gen > 0 and gen not in retired and serial > last_serial,
                    'stale or out-of-order replay')
            if pending:
                before = pending[1]
                require(before['awaiting'] and serial == before['serial'] and gen == before['generation'],
                        'unexpected replay during drain')
            else:
                require(serial > serial_floor, 'replay predates transition')
            replays[gen] += 1
            last_serial, generation_floor = serial, gen
        elif line.startswith('Fork retirement'):
            match = _RETIRE.fullmatch(line)
            require(match and not shutdown, 'invalid retirement')
            gen, total, reclaimed, cancelled, peak, unresolved, tid = map(int, match.groups())
            check_owner(tid)
            require(gen >= generation_floor and gen > 0 and gen not in retired and total == reclaimed
                    and total >= replays.get(gen, 0) and 1 <= peak <= min(3, total) and not (cancelled or unresolved),
                    'inconsistent retirement')
            if pending:
                before = pending[1]
                require(gen == before['generation'] and total <= before['serial']
                        and 0 <= total - before['submitted'] <= before['awaiting']
                        and peak >= before['busy'], 'retirement does not match drain')
            retired[gen] = total
            generation_floor = gen + 1
        elif line.startswith('Fork generation'):
            match = _TRANSITION.fullmatch(line)
            require(match, 'malformed generation marker')
            reason, phase = match[1], match[2]
            row = dict(zip(_FIELDS, map(int, match.groups()[2:])))
            gen, serial = row['generation'], row['serial']
            check_owner(row['thread'])
            attached = row['attached']
            require(attached in (0, 1) and row['worker'] in (0, 1) and row['awaiting'] in (0, 1)
                    and row['submitted'] <= serial and 0 <= row['reclaimed'] <= row['submitted']
                    and 0 <= row['outstanding'] == row['busy'] == row['submitted'] - row['reclaimed'] <= 3
                    and not any(row[k] for k in ('cancelled', 'producing', 'capturing', 'uploads',
                                                 'failed', 'fault', 'exception')), 'invalid graphics state')
            if attached:
                require(not shutdown and row['worker'] and row['owner'] == owner and gen > 0,
                        'attached channel missing worker or wrong owner')
            else:
                # Startup and final teardown can clear modes without a device.
                require(reason != 'battle_load' and battle is None and not row['submitted'] and not row['awaiting'],
                        'unexpected detached transition')
            if phase == 'before':
                require(not pending and not row['drained'] and not row['complete']
                        and gen >= generation_floor and serial >= max(last_serial, serial_floor)
                        and row['submitted'] >= replays.get(gen, 0)
                        and (not row['awaiting'] or serial > max(last_serial, serial_floor)),
                        'invalid transition start')
                pending = reason, row
                generation_floor = gen
                continue

            require(pending and pending[0] == reason, 'unpaired transition')
            before = pending[1]
            pending = None
            old = before['generation']
            require(all(row[k] == before[k] for k in ('serial', 'thread', 'owner', 'attached', 'worker'))
                    and gen == old + attached and row['drained'] == row['complete'] == 1
                    and not row['submitted'] and not row['awaiting'], 'incomplete transition')
            if before['submitted'] or before['awaiting']:
                require(old in retired, 'missing retirement inside drain')
            if before['awaiting']:
                require(last_serial == serial and replays.get(old), 'awaited frame never completed')
            serial_floor, generation_floor = serial, gen
            transitions[reason] += 1
            if reason == 'battle_load':
                require(battle is None, 'nested battle load')
                battle = number
            elif reason == 'mode_clear' and not tactical_slot:
                require(battle is None, 'battle cleared without a mode pop')
            elif battle is not None:
                # Include a final pending frame completed during the drain.
                stats = analyze('\n'.join(lines[battle:number]), 'worker')
                require(accepted(stats) and stats['exact_matches'] == stats['presented'],
                        f'no verified in-battle worker overlap {stats["first_issues"]}')
                battle_stats = stats
                battle = None

    require(shutdown and pending is None and battle is None and battle_stats,
            'missing shutdown or complete battle transition')
    require(replays.keys() <= retired.keys(), 'unretired replay generation')
    timeline = analyze(report, 'worker')
    require(accepted(timeline) and timeline['exact_matches'] == timeline['presented'] == sum(replays.values()),
            f'invalid worker timeline {timeline["first_issues"]}')
    return dict(owner=owner, transitions=dict(transitions), retired=retired,
                presented=timeline['presented'], battle_presented=battle_stats['presented'],
                overlapping_frames=battle_stats['overlapping_frames'], inside_draws=battle_stats['inside_draws'],
                example=battle_stats['example'], fallbacks=timeline['fallbacks'])
