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
_SHUTDOWN = 'Fork graphics shutdown: registered=0 device_refs=0'


def dispatch(report):
    """Join each decision with its own Present, including direct draws."""
    active = False
    decisions, presents, replay = {}, {}, {}
    fallback = Counter()
    for line in report.splitlines():
        if line.startswith('Fork generation reason=battle_load phase=after '):
            active = True
        if line.startswith('Fork generation reason=mode_pop phase=after '):
            active = False
        if not active:
            continue
        if line.startswith('Fork frame dispatch'):
            row = re.fullmatch(r'Fork frame dispatch id=(\d+) scheduled=([01]) requested=([01]) submitted=([01]) reason=(\w+)', line)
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


def galactic(report: str) -> dict:
    """Audit a cold galactic load and require overlap in the restored game."""
    decisions, presents, replays = {}, {}, {}
    fallbacks, attempts = Counter(), Counter()
    generation = None
    epoch = restored = 0
    dialog = cleared = loaded = closing = False
    lines = report.splitlines()
    galaxy = re.compile(r'Fork galaxy id=([1-9]\d*) generation=([1-9]\d*) submitted=([01])')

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
            match = galaxy.fullmatch(line)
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
    after = analyze('\n'.join(tail), 'worker')
    require(accepted(after) and after['exact_matches'] == after['presented'] == sum(replays.values()),
            f'invalid restored timeline {after["first_issues"]}')
    summary = _lifecycle(report, after)
    summary['before_load'] = len(replays) - after['presented']
    summary['after_load'] = summary.pop('battle_presented')
    return summary


def _lifecycle(report, restored=None):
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
            elif reason == 'mode_clear':
                require(battle is None, 'battle cleared without a mode pop')
            elif battle is not None:
                # Include a final pending frame completed during the mode pop.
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
