"""Replay a private Thrawn's Revenge Instant Action order log. Windows x64 only."""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time

from analyze_battle_frames import INDEX_MODES, analyze, impact_summary
from analyze_spawn_waves import DEFAULT_TICKS, PLACEMENT_MODES, analyze as spawn_waves
from test_combat import TRANSPARENT_MODES, dxvk_failed, index_coverage, threat_coverage, laser_coverage, verify_dxvk_replay
from test_story_rewards import click, close_fixture, fixture_window
from test_vulkan import checked_package, require, stage_install

WORKSHOP = '1125571106'
SEARCH_WORK_TIMED = ('spatial', 'reachtest')
SEARCH_WORK_COUNTS = ('candidates_seen', 'clean_chain', 'dirty_chain', 'inverse_hits', 'inverse_misses')
SEARCH_WORK_KEYS = SEARCH_WORK_TIMED + SEARCH_WORK_COUNTS
SEARCH_WORK_REQUIRED_KEYS = ('reaches',) + SEARCH_WORK_KEYS
SEARCH_WORK_FIELDS = tuple(field for key in SEARCH_WORK_REQUIRED_KEYS for field in (key, f'{key}_calls'))
SEARCH_AIM_MODES = ('search', 'search-verify')
ARC_VERIFY_AIM_MODES = ('verify', 'search-verify')


def arc_checkpoint(raw):
    require('Fork firing arcs mismatch' not in raw, 'Firing arc classification mismatch')
    arcs = re.findall(r'Fork firing arcs classified=(\d+) exact=(\d+) reused=(\d+) mismatch=0', raw)
    require(arcs and int(arcs[-1][0]), 'No firing arc classifications checked')
    return dict(zip(('classified', 'exact', 'reused'), map(int, arcs[-1])))


def search_work_coverage(raw, start, stop, *, require_reuse=False):
    require(isinstance(start, int) and isinstance(stop, int) and not isinstance(start, bool)
            and not isinstance(stop, bool) and 0 <= start <= stop, 'Invalid work profile window')
    require('Fork search inverse mismatch' not in raw, 'Search-scoped inverse reuse mismatch')
    rows = []
    seen = set()
    for line in re.findall(r'^Fork work [^\r\n]*', raw, re.M):
        tokens = line.split()
        require(len(tokens) >= 3 and tokens[0] == 'Fork' and tokens[1] == 'work',
                f'Malformed work profile line: {line}')
        sync_match = re.fullmatch(r'sync=([0-9]+)', tokens[2])
        require(sync_match, f'Malformed work profile sync in: {line}')
        sync = int(sync_match[1])
        if not start <= sync <= stop:
            continue
        require(sync not in seen, f'Duplicate work profile tick {sync}')
        seen.add(sync)
        row = {}
        for token in tokens[2:]:
            match = re.fullmatch(r'([A-Za-z_][A-Za-z0-9_]*)=([0-9]+)', token)
            require(match, f'Invalid work profile field {token!r} at tick {sync}')
            key, raw_value = match.groups()
            require(key not in row, f'Duplicate work profile field {key} at tick {sync}')
            value = int(raw_value)
            require(value >= 0, f'Negative work profile field {key} at tick {sync}')
            row[key] = value
        missing = [field for field in SEARCH_WORK_FIELDS if field not in row]
        require(not missing, f'Missing work profile fields {missing} at tick {sync}')
        require('aim_digest' in row and row['aim_digest'] < 2**64, f'Invalid aim digest at tick {sync}')
        require(row['clean_chain_calls'] + row['dirty_chain_calls'] <= row['reaches_calls'],
                f'More source chains than reachability queries at tick {sync}')
        for key in ('reaches',) + SEARCH_WORK_COUNTS:
            require(row[key] == 0, f'Unexpected duration for count-only {key} at tick {sync}')
        for timed in SEARCH_WORK_TIMED:
            require(not row[timed] or row[f'{timed}_calls'],
                    f'Nonzero timed work without calls for {timed} at tick {sync}')
        require(row['reachtest_calls'] <= row['candidates_seen_calls'],
                f'reachtest_calls exceeds candidates_seen_calls at tick {sync}')
        require(row['reachtest_calls'] <= row['reaches_calls'],
                f'reachtest_calls exceeds reaches_calls at tick {sync}')
        rows.append(row)
    require([row['sync'] for row in rows] == list(range(start, stop + 1)),
            f'Incomplete or unordered work profile coverage for {start}..{stop}')
    totals = {field: sum(row[field] for row in rows) for field in SEARCH_WORK_FIELDS}
    mean_per_tick = {field: totals[field] / len(rows) for field in SEARCH_WORK_FIELDS}
    inverse_lookups = totals['inverse_hits_calls'] + totals['inverse_misses_calls']
    inverse_hit_rate = totals['inverse_hits_calls'] / inverse_lookups if inverse_lookups else 0.0
    spatial_ms = totals['spatial'] / 1e6
    reachtest_ms = totals['reachtest'] / 1e6
    # Include call counts so empty or missing decision streams cannot match a populated one.
    trace = hashlib.sha256()
    for row in rows:
        for field in ('sync', 'aim_digest', 'spatial_calls', 'candidates_seen_calls', 'reachtest_calls', 'reaches_calls'):
            trace.update(row[field].to_bytes(8, 'little'))
    reachtest_per_candidate = (totals['reachtest_calls'] / totals['candidates_seen_calls']
                               if totals['candidates_seen_calls'] else 0.0)
    reachtest_of_reaches = (totals['reachtest_calls'] / totals['reaches_calls']
                            if totals['reaches_calls'] else 0.0)
    finite_values = list(mean_per_tick.values()) + [
        inverse_hit_rate, spatial_ms, reachtest_ms,
        reachtest_per_candidate, reachtest_of_reaches,
    ]
    require(all(math.isfinite(value) for value in finite_values),
            f'Non-finite work profile stats for {start}..{stop}')
    if require_reuse:
        require(totals['spatial_calls'] > 0 and totals['candidates_seen_calls'] > 0
                and totals['reachtest_calls'] > 0 and totals['reaches_calls'] > 0,
                f'No target search reachability work in {start}..{stop}')
        require(totals['inverse_hits_calls'] > 0 and totals['inverse_misses_calls'] > 0
                and 0.0 < inverse_hit_rate < 1.0,
                f'No meaningful search-scoped inverse reuse in {start}..{stop}')
    return dict(
        ticks=len(rows),
        first=start,
        last=stop,
        totals=totals,
        mean_per_tick=mean_per_tick,
        inverse_lookups=inverse_lookups,
        inverse_hit_rate=inverse_hit_rate,
        spatial_ms=spatial_ms,
        reachtest_ms=reachtest_ms,
        decision_sha256=trace.hexdigest(),
        reachtest_per_candidate=reachtest_per_candidate,
        reachtest_of_reaches=reachtest_of_reaches,
    )


def search_work_windows(raw, aim, stop, start=500):
    require_reuse = aim in SEARCH_AIM_MODES
    windows = {'measured': search_work_coverage(raw, start, stop, require_reuse=require_reuse)}
    if stop >= 1250 and start <= 1100:
        windows['peak'] = search_work_coverage(raw, 1100, 1250, require_reuse=require_reuse)
    return windows


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def formation(stage, data, log, count, spawn_contract=False):
    # Never edit Workshop files. The overlay is under the temporary game.
    ships = re.findall(r'produced IA_([A-Za-z0-9_]+) at INSTANTACTION_MARKER_([A-Za-z0-9_]+)\.',
                       log.read_text(errors='replace'))
    require(len(ships) >= count > 0, f'Need {count} orders, found {len(ships)}')
    folder = stage / 'FixedTest/Data'
    script = Path('Scripts/Story/Script_InstantAction_Tactical.lua')
    story = Path('XML/Conquests/InstantAction/Story_InstantAction_Tactical.xml')
    for path in (script, story):
        (folder / path).parent.mkdir(parents=True, exist_ok=True)
    extra = ['local setup_original = State_Setup_Start', 'function State_Setup_Start(message)',
             ' setup_original(message)', ' if message == OnUpdate and GetCurrentTime() > 4 and not perf_done then',
             ' perf_done = true']
    if spawn_contract:
        # Check the actual return before the next order. lc writes a short
        # diagnostic via the existing Lua debugger and private verbose log.
        # A large wave exhausts the verbose logger's one-second burst
        # allowance. Save only the report text, never the Lua handles.
        extra.insert(0, 'local spawn_report = nil')
        extra.insert(4, ' if message == OnUpdate and spawn_report and GetCurrentTime() > 6 then lc(spawn_report) spawn_report = nil end')
        extra += [' local checked = 0', ' local failed = 0',
                  ' local function spawn_check(kind, position, owner, order)',
                  '  local units = Spawn_Unit(kind, position, owner)',
                  '  if not units or table.getn(units) == 0 then failed = order return end',
                  '  for j = 1,table.getn(units) do',
                  '   local unit = units[j]',
                  '   if not unit or not unit.Is_Valid() or unit.Get_Owner() ~= owner or not unit.Get_Position() then',
                  '    failed = order return',
                  '   end',
                  '   checked = checked + 1',
                  '  end',
                  ' end']
    for i, (ship, marker) in enumerate(ships[:count]):
        faction = re.sub('[0-9]', '', marker) if marker != 'EXTRA' else 'Independent_Forces'
        call = 'spawn_check' if spawn_contract else 'Spawn_Unit'
        ordinal = f',{i+1}' if spawn_contract else ''
        extra.append(f' {call}(Find_Object_Type("{ship}"),Create_Position({(i%8-4)*425},'
                     f'{(i//8-2)*500},0),Find_Player("{faction}"){ordinal})')
    if spawn_contract:
        extra += [f' spawn_report = "FORK_IMMEDIATE_{count}_" .. checked .. "_" .. failed .. "_END"']
    extra += [f' DebugMessage("PERF_FLEET_READY_{count}")', ' end', 'end', '']
    (folder / script).write_bytes((data / script).read_bytes() + b'\r\n' + '\r\n'.join(extra).encode())
    xml, n = re.subn(rb'STORY_CLICK_GUI</Event_Type>(\s*)<Event_Param1>b_camera_t</Event_Param1>',
                     rb'STORY_ELAPSED</Event_Type>\1<Event_Param1>7.5</Event_Param1>', (data / story).read_bytes())
    require(n == 2, 'Unexpected Instant Action story version')
    (folder / story).write_bytes(xml)
    return {path.name: digest(folder / path) for path in (script, story)}


def replay_summary(log, mode, start, stop, *, scene_reuse=False, probe=None, repeats=None):
    import analyze_frame_overlap

    # Reject errors anywhere, including failures during warm-up or shutdown.
    audit = analyze_frame_overlap.analyze(log, mode)
    require(not audit['issues'] and set(audit['recorded']) <= {mode},
            f'Invalid frame replay trace: {audit["first_issues"]}, modes={audit["recorded"]}')
    retirement = [tuple(map(int, row)) for row in re.findall(
        r'^Fork retirement generation=\d+ submitted=(\d+) reclaimed=(\d+) cancelled=(\d+) peak=(\d+) unresolved=(\d+) owner=\d+$',
        log, re.M)]
    require(retirement and len(retirement) == log.count('Fork retirement ') and
            sum(row[0] for row in retirement) >= audit['presented'] and
            all(total == retired and not cancelled and 1 <= peak <= 3 and not unresolved
                for total, retired, cancelled, peak, unresolved in retirement) and
            'Fork graphics shutdown: registered=0 device_refs=0' in log, 'Unverified frame retirement')

    # Instant Action starts in the campaign. Require a continuous run of
    # space updates after the battle event. Keep both snapshot N and tick
    # N+1 in the measured interval even when the tick is logged first.
    space = {int(sync) for sync in re.findall(r'^Fork fixed step sync=(\d+) hz=\d+ credit=\d+ mode=2$', log, re.M)}
    require(all(sync in space for sync in range(start, stop + 1)), 'Incomplete timed space battle')
    records = re.compile(r'Fork (tick interval|replay|fallback|present id=\d+|scene camera|rigid|resample|sampled motion|visibility|view snapshot) sync=(\d+) ')
    # Keep storage receipts in original order. The worker can share uploads
    # only with the preceding source, which must be in the same interval.
    selected = {serial for sync, serial in re.findall(r'^Fork replay sync=(\d+) serial=(\d+) ', log, re.M)
                if start <= int(sync) < stop}
    gameplay = []
    for line in log.splitlines():
        receipt = re.match(r'Fork (?:frame storage|borrowed geometry) serial=(\d+) ', line)
        if receipt:
            if receipt[1] in selected:
                gameplay.append(line)
            continue
        if line.startswith(('Fork region ', 'Fork object motion ')):
            # These measurements are joined by present ID, not by sync.
            gameplay.append(line)
        elif match := records.match(line):
            sync = int(match[2])
            if match[1] == 'tick interval':
                sync -= 1
            if start <= sync < stop:
                gameplay.append(line)
    stats = analyze_frame_overlap.analyze('\n'.join(gameplay), mode)
    stats['retirement_all_frames'] = retirement
    print('Frame replay', stats, flush=True)
    require(analyze_frame_overlap.accepted(stats) and stats['exact_matches'] == stats['presented'],
            'No valid frame replay with exact present IDs in the measured space battle')
    if scene_reuse:
        from analyze_scene_reuse import analyze as analyze_reuse
        from analyze_frame_overlap import FRAME
        require('Fork visibility mismatch' not in log and 'Fork replay failure' not in log,
                'Visibility or replay failure in full trace')
        frames = {int(m[2]): m for line in gameplay if (m := FRAME.fullmatch(line))}
        geometry = {int(serial): int(uses) for serial, uses in re.findall(
            r'^Fork geometry inputs serial=(\d+) pinned=\d+ levels=\d+ uses=(\d+) ', log, re.M)}
        checked = set()
        endpoints = set()
        for line in gameplay:
            if not line.startswith('Fork visibility sync='):
                continue
            view = dict(field.split('=', 1) for field in line.split()[2:])
            serial = int(view['serial'])
            frame = frames.get(serial)
            require(view['checked'] == '1' and frame and view['sync'] == frame[1]
                    and 0 < int(view['worker']) != int(frame[15])
                    and 0 < int(view['start']) <= int(view['end']) <= int(frame[7])
                    and int(view['visible']) <= int(view['entries']),
                    f'Unverified visibility work on serial {serial}')
            if view['source'] == '0' and view['tree'] == '0' and int(view['entries']) > 1 and int(view['visible']) and geometry.get(serial):
                checked.add(serial)
                if view['endpoint'] == '1':
                    endpoints.add(serial)
        require(endpoints, 'No populated tick endpoint feeding sealed mesh draws')
        if probe == 'time':
            # Timing alone cannot certify visible reuse. Report the endpoint
            # work separately and leave the rigid and effect gates intact.
            stats['scene_endpoints'] = dict(checked_geometry_frames=len(checked),
                                            checked_endpoint_frames=len(endpoints), visibility_tested=False)
            print('Endpoint timing only', stats['scene_endpoints'], flush=True)
            return stats
        reuse = analyze_reuse('\n'.join(gameplay), repeats=repeats)
        reuse.pop('examples')
        reuse['checked_endpoint_frames'] = len(endpoints)
        reuse['checked_geometry_frames'] = len(checked)
        print('Scene reuse', reuse, flush=True)
        require(reuse['mesh_inside_visible_nearby'], 'No visible reused mesh overlap in measured battle')
        stats['scene_reuse'] = reuse
    return stats


def submission_summary(log, mode, workers):
    rows = [line for line in log.splitlines() if line.startswith('Fork submission ')]
    barriers = re.findall(r'Fork mesh fences device=(\d+) binding=(\d+) pixel=(\d+) pass=(\d+) '
                          r'bypassed=(\d+) reclaimed=(\d+)', log)
    if not workers or not mode:
        require(not rows and not barriers, 'Unexpected mesh command submission')
        return {}
    requests = re.findall(r'Development D3D CreateDevice: status=0x00000000 .*?flags=0x([0-9a-fA-F]+)', log)
    require(requests and all(int(flags, 16) & 4 for flags in requests), 'Expected multithreaded device')
    totals = dict.fromkeys(('draws', 'worker_draws', 'batches', 'fences', 'errors', 'work', 'overlap', 'wait'), 0)
    for line in rows:
        values = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', line)}
        require(values.keys() == totals.keys() and not values['errors'] and
                values['worker_draws'] <= values['draws'] and values['overlap'] <= values['work'],
                f'Invalid submission or failed device command in {line}')
        for key in totals:
            totals[key] += values[key]
    require(totals['draws'] and len(barriers) == len(rows), 'Missing draw or barrier records')
    counts = [sum(map(int, column)) for column in zip(*barriers)]
    require(sum(counts[:4]) == totals['fences'], 'Incomplete submission barriers')
    totals['barriers'] = dict(zip(('device', 'binding', 'pixel', 'pass', 'bypassed', 'reclaimed'), counts))
    require(totals['worker_draws'] == 8 * totals['batches'] and
            totals['worker_draws'] + counts[5] * 8 <= totals['draws'], 'Incorrect batch accounting')
    require(bool(totals['worker_draws']) == (mode == '1'), 'Wrong mesh submission path')
    if mode == '1':
        require(totals['batches'] and totals['overlap'], 'No mesh worker overlap measured')
    return totals


def shader_summary(log, mode, workers):
    frames = [line for line in log.splitlines() if line.startswith('Fork shaders ')]
    jobs = re.findall(r'Fork shader work source=\d+ ops=\d+ worker=(\d+) overlap=(\d+)', log)
    if not workers:
        require(not frames and 'Fork shader work' not in log, 'Serial reference submitted shader work')
        return {}
    require(frames and jobs, 'No shader packet activity')
    require(all(f'verify={int(mode == "verify")} mismatch=0' == line.split('combined=')[-1].split(' ', 1)[-1]
                for line in frames), 'Shader output differs from serial or verification mode is wrong')
    totals = {}
    for key in ('inv', 'mul', 'sh', 'combined'):
        pairs = re.findall(rf' {key}=(\d+)/(\d+)', log)
        require(len(pairs) == len(frames), 'Incomplete shader counters')
        totals[key] = [sum(map(int, column)) for column in zip(*pairs)]
    overlap = sum(int(pair[1]) for pair in jobs)
    require(overlap and any(pair[0] for pair in totals.values()), 'No worker overlap or results used')
    return dict(frames=len(frames), jobs=len(jobs), overlap_ns=overlap, hits_and_requests=totals)


def pose_batch(raw, policy, mode, start, stop):
    paid = [int(n) for n in re.findall(r'Fork tick poses sync=(\d+) ', raw) if start <= int(n) <= stop]
    require(paid == list(range(start, stop + 1)), 'Missing or duplicate paid transform publication')
    fields = ('sync models bones rigs sent used products checked unsupported capacity late missing '
              'changed invalid worker_ns').split()
    pattern = 'Fork skeleton batch ' + ' '.join(k + r'=(\d+)' for k in fields) + r'(?=\r?$)'
    rows = [dict(zip(fields, map(int, row), strict=True)) for row in re.findall(pattern, raw, re.M)
            if start <= int(row[0]) <= stop]
    failures = [int(n) for n in re.findall(r'Fork skeleton fallback sync=(\d+) ', raw)
                if start <= int(n) <= stop]
    require(not failures, f'Skeleton queue failures at {failures[:5]}')
    if policy == 'inline':
        require(not rows, 'Unexpected skeleton batch in inline control')
        return dict(policy=policy, ticks=len(paid))
    require([r['sync'] for r in rows] == paid, 'Missing or duplicate skeleton batch')
    for r in rows:
        require(r['models'] <= 4096 and 2 * r['models'] <= r['bones'] <= 65536 and r['rigs'] <= 1024
                and r['sent'] == int(bool(r['models'])) and (r['sent'] or not (r['used'] or r['worker_ns']))
                and 2 * r['used'] <= r['products'] <= 510 * r['used'] and not r['products'] % 2
                and r['checked'] == (r['products'] if mode == 'verify' else 0), f'Invalid skeleton batch {r}')
    require(any(r['used'] for r in rows), 'No static skeleton worker results consumed')
    return dict(policy=policy, ticks=len(rows), **{k: sum(r[k] for r in rows) for k in fields[1:]})


def transform_reduction(raw, policy, start, stop):
    # Paid ticks are inclusive here, as in the fixed-step debt audit.
    paid = [int(n) for n in re.findall(r'Fork tick poses sync=(\d+) ', raw) if start <= int(n) <= stop]
    require(paid == list(range(start, stop + 1)), 'Missing or duplicate paid transform publication')
    pattern = (r'Fork transform reduction sync=(\d+) prefix=(\d+) tail=(\d+) sent=([01]) '
               r'consumed=([01]) worker_ns=(\d+) reason=(\w+)')
    rows = [(*map(int, m[:6]), m[6]) for m in re.findall(pattern, raw) if start <= int(m[0]) <= stop]
    if policy == 'inline':
        require(not rows, 'Unexpected transform worker in inline control')
        return dict(policy=policy, ticks=len(paid))
    require([r[0] for r in rows] == paid, 'Missing or duplicate transform reduction')
    reasons = {}
    for tick, prefix, tail, sent, consumed, ns, reason in rows:
        require(prefix <= 32768 and tail <= 2048 and consumed <= sent and (consumed or not ns)
                and (sent or not tail) and (reason != 'none' or consumed), f'Invalid reduction at {tick}')
        if reason != 'none':
            reasons[reason] = reasons.get(reason, 0) + 1
    require(any(r[4] for r in rows), 'No transform worker results adopted')
    return dict(policy=policy, ticks=len(paid), prefix=sum(r[1] for r in rows), tail=sum(r[2] for r in rows),
                submitted=sum(r[3] for r in rows), consumed=sum(r[4] for r in rows),
                worker_elapsed_ns=sum(r[5] for r in rows), reasons=reasons)


def _busy_timing(log, busy):
    """Compare each busy source with its next paid tick, independent of receipt order."""
    from statistics import median
    from analyze_frame_overlap import TICK
    ticks = {}
    if busy:
        for row in re.finditer(r'^Fork tick interval .*$', log, re.M):
            match = TICK.fullmatch(row[0])
            require(match, 'Bad tick interval for busy timing')
            sync, begin, end = map(int, match.groups())
            if sync - 1 in busy:
                ticks.setdefault(sync, []).append((begin, end))
    delays, offsets = [], []
    missing = ambiguous = 0
    for sync, (source, finished) in busy.items():
        intervals = ticks.get(sync + 1)
        if not intervals:
            missing += 1
        elif len(intervals) != 1:
            ambiguous += 1
        else:
            begin, end = intervals[0]
            require(source <= begin <= end and source <= finished, f'Invalid busy timing at {sync}')
            delays.append(begin - source)
            offsets.append(finished - begin)
    return dict(n=len(offsets), missing_ticks=missing, ambiguous_ticks=ambiguous,
                replay_end_after_next_start=sum(delta > 0 for delta in offsets),
                median_queue_to_next_start_ns=median(delays) if delays else None,
                median_replay_end_minus_next_start_ns=median(offsets) if offsets else None)


def visual_clock(log, start, stop, *, repeats=None):
    """Link the predicted handoff to adjacent actual paid captures and receipts."""
    from analyze_frame_overlap import FRAME
    paid, queued, first = {}, {}, {}
    replay_ends = {}
    for row in re.finditer(r'^Fork fixed step sync=(\d+) hz=30 credit=(\d+) mode=2$', log, re.M):
        sync, credit = map(int, row.groups())
        if start <= sync < stop:
            require(sync not in paid, 'Duplicate paid sync')
            paid[sync] = credit
    for row in re.finditer(r'^Fork replay .*$', log, re.M):
        require(FRAME.fullmatch(row[0]), 'Bad replay for visual clock')
        values = dict(re.findall(r'(\w+)=(\S+)', row[0]))
        sync = int(values['sync'])
        if start <= sync < stop:
            key = sync, int(values['queued'])
            require(key not in queued, 'Duplicate visual handoff')
            queued[key] = (values['mode'] == 'worker' and not int(values['errors']) and
                           not int(values['status']) and int(values['start']) >= key[1])
            if repeats is not None:
                replay_ends[key] = int(values['end'])
    samples = interpolated = 0
    captures = {}
    seen = set()
    for row in re.finditer(r'^Fork visual capture .*$', log, re.M):
        match = re.fullmatch(r'Fork visual capture sync=(\d+) age=(\d+) lead=(\d+) alpha=([0-9.e+-]+) '
                             r'credit=(\d+) elapsed=(\d+) queued=(\d+)', row[0])
        require(match, 'Invalid visual capture')
        sync, age, lead, alpha, credit, elapsed, at = (
            convert(v) for convert, v in zip((int, int, int, float, int, int, int), match.groups()))
        if not start-1 <= sync < stop:
            continue
        key = sync, at
        require(0 <= alpha <= 1 and 0 < elapsed < at and key not in seen, 'Invalid capture timing')
        seen.add(key)
        repeat = sync in first
        first.setdefault(sync, elapsed)
        if sync < start or credit < 1000:
            continue
        require(queued.get(key) and paid.get(sync) == credit, f'Unverified paid capture {sync}')
        if lead:
            require(first.get(sync-1) == lead, f'Unmatched capture estimate {sync}')
        expected = min(1., (age+lead)*30/1e9) if lead and not repeat else 1.
        require(abs(alpha-expected) < 1e-7, f'Wrong sample time {sync}')
        if repeats is not None:
            captures[key] = (alpha, repeat, elapsed)
        samples += 1
        interpolated += 0 < alpha < 1
    require(interpolated, 'No intermediate visual fraction during backlog')
    stats = dict(debt_captures=samples, intermediate=interpolated)
    if repeats is None:
        return stats
    # Only validate attempts attached to the first, intermediate paid draw.
    # Match by handoff time. A different repeat at the same sync cannot qualify.
    reasons = {}
    attempted = set()
    busy = {}
    for row in re.finditer(r'^Fork debt repeat .*$', log, re.M):
        m = re.fullmatch(r'Fork debt repeat sync=(\d+) source=(\d+) reason=([a-z_]+) queued=(\d+)', row[0])
        require(m, 'Invalid debt repeat')
        sync, source, reason, target = int(m[1]), int(m[2]), m[3], int(m[4])
        if not start <= sync < stop:
            continue
        original = captures.get((sync, source))
        require(sync not in attempted and original and not original[1] and 0 < original[0] < 1
                and (reason == 'submitted') == bool(target), f'Invalid repeat source {sync}')
        attempted.add(sync)
        if reason == 'busy':
            busy[sync] = source, replay_ends[sync, source]
        reasons[reason] = reasons.get(reason, 0) + 1
        if target:
            extra = captures.get((sync, target))
            require(extra and extra[:2] == (1., True) and source < target - extra[2],
                    f'Invalid repeat target {sync}')
            repeats[sync] = (source, target)
    timing = _busy_timing(log, busy)
    print('Debt repeat attempts', reasons, 'busy timing', timing, flush=True)
    require(repeats, 'No second handoff during backlog')
    return dict(stats, repeat_attempts=reasons, busy_timing=timing)


def collection_summary(raw, mode, start, stop):
    counts = dict(children=0, slots=0, misses=0)
    for line in raw.splitlines():
        if not line.startswith('Fork collect '):
            continue
        match = re.fullmatch(r'Fork collect sync=([0-9]+) children=([0-9]+) slots=([0-9]+) misses=([0-9]+)', line)
        if not match:
            raise ValueError(f'Invalid child slot verification: {line}')
        frame, children, slots, misses = map(int, match.groups())
        if not children or misses > slots or mode != 'verify':
            raise ValueError(f'Unexpected child slot report at {frame}')
        if start <= frame <= stop:
            counts['children'] += children
            counts['slots'] += slots
            counts['misses'] += misses
    if mode == 'verify' and not counts['slots']:
        raise ValueError('No checked hierarchy slots during measured interval')
    return counts


def play(exe, folder, args, workers, warm):
    root = folder / 'EngineFork/FoC'
    root.mkdir(parents=True)
    cache = root / 'cache/generated-mips'
    if warm and warm.is_dir():
        shutil.copytree(warm, cache)
    (root / 'enhancements.ini').write_text(
        f'Enabled=1\nVerboseLogging=1\nVulkan={int(not args.d3d9)}\nExplicitMSAA=1\nSamples=4\nUnitDetail=1\n'
        'EnhancedLighting=1\nWorldFiltering=1\nAnisotropy=8\n')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('EAW_FORK_', 'EAW_DEV_', 'DXVK_'))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND='1', EAW_FORK_MOUSE_INPUT='1',
               EAW_FORK_AUDIO_UPDATES='1', EAW_FORK_STORY_UPDATES='1', EAW_FORK_CAMPAIGN_FRAMES='0',
               EAW_FORK_SCALE_TIMING='1', EAW_FORK_SCALE_ALL_PHASES='1', EAW_FORK_AI_TRACE='1',
               EAW_FORK_FRAME_METRICS='1' if args.probe == 'time' else args.probe,
               EAW_FORK_CAMPAIGN='CAMPAIGN_INSTANTACTION_EMPIREOFTHEHAND', EAW_FORK_WORKERS=str(workers))
    if args.authored_mips:
        env['EAW_FORK_AUTHORED_MIPS'] = args.authored_mips
    if args.rays:
        env['EAW_FORK_RAYS'] = args.rays
    if args.pose_bank:
        env['EAW_FORK_POSE_BANK'] = args.pose_bank
    if args.projection:
        env['EAW_FORK_PROJECTION'] = args.projection
    if args.bindings:
        env['EAW_FORK_BINDINGS'] = args.bindings
    if args.behaviors:
        require(args.work_profile, 'Use --work-profile with --behaviors')
        env['EAW_FORK_BEHAVIORS'] = '1'
    if args.aim in SEARCH_AIM_MODES:
        require(args.work_profile, 'Use --work-profile with --aim search or search-verify')
    if args.work_profile:
        env['EAW_FORK_WORK_PROFILE'] = '1'
    if args.population:
        env['EAW_FORK_POPULATION'] = '1'
    if args.draw_carry:
        require(args.draw_clock, 'Carry needs scheduled draws')
        env['EAW_FORK_DRAW_CARRY'] = '1'
    if args.draw_clock:
        require(args.fixed_step and not args.reference_pacing and not args.fast, 'Use normal fixed step pacing')
        env['EAW_FORK_DRAW_CLOCK'] = '1'
    if args.frame_replay:
        env['EAW_FORK_FRAME_REPLAY'] = args.frame_replay
    if args.dxvk_replay:
        env['EAW_FORK_DXVK_REPLAY'] = '1'
    if args.scene_reuse:
        env.update(EAW_FORK_SCENE_REUSE='1', EAW_FORK_TICK_CULL='verify')
        if args.debt_repeat:
            env['EAW_FORK_DEBT_REPEAT'] = '1'
        if args.closed_bounds:
            env['EAW_FORK_CLOSED_BOUNDS'] = '1'
        if args.publication_clock:
            env['EAW_FORK_PUBLICATION_CLOCK'] = '1'
        if args.snapshot_scene:
            env.update(EAW_FORK_SHARE_ASSETS='1', EAW_FORK_TICK_ASSETS='1',
                       EAW_FORK_INDEPENDENT_REGISTERS='1', EAW_FORK_RIGID_RUNS='1',
                       EAW_FORK_MESH_LIFETIME='1', EAW_FORK_SHADOW_FRAMES=args.snapshot_scene)
        if args.transparent_pass:
            env['EAW_FORK_TRANSPARENT_PASS'] = args.transparent_pass
        if args.pose_batch:
            env['EAW_FORK_POSE_BATCH'] = args.pose_batch
        if args.transform_reduction:
            env['EAW_FORK_TRANSFORM_REDUCTION'] = args.transform_reduction
    if args.catch_up:
        require(args.draw_clock and args.fixed_step and not args.fast and not args.reference_pacing,
                'Catch-up needs normal local fixed steps with scheduled draws')
        env['EAW_FORK_CATCH_UP'] = '1'
    for name in ('laser_frames', 'threat_terms', 'type_index', 'aim', 'threat_cells', 'collision_walk',
                 'placement_region', 'placement_rays', 'particle_slots', 'particle_stream',
                 'effect_index', 'effect_hints', 'collect'):
        value = getattr(args, name, None)
        if value is not None:
            env['EAW_FORK_' + name.upper()] = value
    env['EAW_FORK_AIM_POSE'] = '1' if args.aim_pose else '0'
    if args.impacts:
        env['EAW_FORK_COMBAT'] = '1'
    if getattr(args, 'mesh_submit', None):
        env['EAW_FORK_MESH_SUBMIT'] = args.mesh_submit
    if args.resources:
        env.update(EAW_FORK_MESH_METRICS='1', EAW_FORK_TEXTURE_METRICS='1')
    if args.motion_probe:
        env['EAW_FORK_MOTION_PROBE'] = '1'
    if args.shader_packets:
        env['EAW_FORK_SHADER_PACKETS'] = args.shader_packets
    if args.async_depth:
        env['EAW_FORK_ASYNC_DEPTH'] = args.async_depth
    if args.effect_frames:
        env['EAW_FORK_EFFECT_FRAMES'] = '1'
    if args.rigid_frames:
        env['EAW_FORK_RIGID_FRAMES'] = '1'
    if args.fixed_step:
        env['EAW_FORK_FIXED_STEP'] = '1'
    if args.reference_pacing:
        env['EAW_FORK_REFERENCE_PACING'] = '1'
    command = [exe, 'WINDOWED', 'SCREENWIDTH=1280', 'SCREENHEIGHT=720', f'FPSCAP={args.cap}',
               'MODPATH=FixedTest\\', f'STEAMMOD={WORKSHOP}']
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = folder / 'run.log'
    driver_log = root / 'StarWarsG_vulkan.log'
    cpu_rows = []
    counters = None
    if args.utilization:
        import battle_utilization
    thread_id = None
    if args.cpu:
        from battle_cpu import sample, summarize
    started = fast = done = False
    report = tail = ''
    until = time.monotonic() + args.timeout
    with log.open('wb') as output:
        proc = subprocess.Popen(command, cwd=exe.parent, env=env, startupinfo=info,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=output, stderr=subprocess.STDOUT)
        try:
            if args.utilization:
                counters = battle_utilization.Sampler(proc.pid)
            with log.open(errors='replace') as reader:
                while proc.poll() is None and time.monotonic() < until:
                    time.sleep(.25)
                    # Scan only fresh output and the preceding partial line. A
                    # full profiled trace can exceed 35 MiB. Fixture input and
                    # close need only the device line retained before the click.
                    chunk = reader.read()
                    if not started:
                        report += chunk
                    recent = tail + chunk
                    tail = recent[recent.rfind('\n') + 1:]
                    if 'UNRESOLVED' in recent or 'probe failed' in recent:
                        break
                    if args.dxvk_replay and dxvk_failed(recent, driver_log):
                        break
                    verbose = next((root / 'logs').glob('verbose*'), None)
                    if not verbose:
                        continue
                    play_log = verbose.read_text(errors='replace').partition('[battle] EventReturned')[2]
                    if not started and 'mode=space frame=0 ' in play_log:
                        time.sleep(.9)
                        click(proc, report, 798, 663)
                        started = True
                    samples = re.findall(r'mode=space frame=(\d+)', play_log)
                    if not samples:
                        continue
                    frame = int(samples[-1])
                    if counters and started and frame >= 400 and proc.poll() is None:
                        counters.observe(frame)
                    if args.cpu and started and frame >= 450 and proc.poll() is None:
                        if thread_id is None:
                            win, window = fixture_window(proc, report)
                            thread_id = win.GetWindowThreadProcessId(window, None)
                        cpu_rows.append(sample(proc, thread_id, frame))
                    if args.fast and frame >= 320 and not fast:
                        click(proc, report, 168, 510)
                        fast = True
                    if frame >= args.stop:
                        done = True
                        break
            if proc.poll() is None and 'Development D3D CreateDevice:' in report:
                close_fixture(proc, report)
            proc.wait(timeout=55)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
            if counters:
                counters.close()
                (folder / 'utilization.json').write_text(json.dumps(counters.rows, indent=2) + '\n')
    raw = log.read_text(errors='replace')
    if args.dxvk_replay:
        require(driver_log.is_file() and not dxvk_failed(raw, driver_log),
                f'DXVK replay failed or missing driver evidence in {folder}')
    backend = 'Direct3D 9' if args.d3d9 else 'Vulkan'
    require(done and started and proc.returncode == 0 and 'phase=ShutdownReturned' in raw
            and f'Graphics backend: {backend}' in raw and 'Fidelity backbuffer: requested=4 actual=4' in raw
            and 'UNRESOLVED' not in raw and 'probe failed' not in raw, f'Run failed in {log}')
    verbose = verbose.read_text(errors='replace')
    require('[exit] result=0 steam=1' in verbose and 'missing=0' in verbose and
            not any(t in verbose for t in ('[guard]', '[crash]', 'sync_error=1', '[lua error]')),
            f'Inspect diagnostics in {folder}')
    if args.cpu:
        (folder / 'cpu.json').write_text(json.dumps(cpu_rows, indent=2) + '\n')
    require('Fork placement mismatch' not in raw, 'Reinforcement placement mismatch')
    stats = analyze(raw, 500, args.stop, effect_index=args.effect_index, effect_hints=args.effect_hints)
    if args.dxvk_replay:
        stats['dxvk_replay'] = verify_dxvk_replay(raw, driver_log.read_text(errors='replace'), fleet=True)
        print('Vulkan gameplay presentations', stats['dxvk_replay'], flush=True)
    if args.collect is not None:
        checked = collection_summary(raw, args.collect, 500, args.stop)
        if args.collect == 'verify':
            stats['collection_checks'] = checked
            print('Hierarchy slot checks', checked, flush=True)
    if args.placement_rays is not None:
        stats['spawn_waves'] = spawn_waves(raw, placement_rays=args.placement_rays)
        print('Placement waves', stats['spawn_waves']['aggregate']['counts'], flush=True)
    if args.spawn_contract:
        matches = re.findall(r'LuaOutput [^\n]*FORK_IMMEDIATE_(\d+)_(\d+)_(\d+)_END', verbose)
        require(len(matches) == 1, f'Expected one immediate spawn report in {folder}, got {matches}')
        orders, checked, failed = map(int, matches[0])
        require(orders == args.count and not failed and checked >= orders,
                f'Spawn contract failed at order {failed} with {checked} handles in {folder}')
        stats['spawn_contract'] = dict(orders=orders, handles=checked)
        print('Immediate spawn checks', stats['spawn_contract'], flush=True)
    if counters:
        util = battle_utilization.summarize(counters.rows, 500, args.stop)
        stats['utilization'] = util
        print('Utilization intervals', util.get('samples', 0), 'available counters',
              {k: len(v) for k, v in util.items() if isinstance(v, dict)}, flush=True)
    if args.cpu:
        stats['cpu'] = summarize(cpu_rows, 500, args.stop)
        require(stats['cpu'], 'Insufficient process samples')
        print('Process samples', stats['cpu'], flush=True)
    if args.fixed_step:
        require('fixed_step' in stats, 'No fixed steps in the timed interval')
    if args.transparent_pass:
        from test_combat import transparent_coverage
        stats['transparent_pass'] = transparent_coverage(raw, args.transparent_pass, 500, args.stop)
        print('Transparent passes', stats['transparent_pass'], flush=True)
    repeats = {} if args.debt_repeat else None
    if args.publication_clock:
        stats['publication_clock'] = visual_clock(raw, 500, args.stop, repeats=repeats)
        print('Visual clock', stats['publication_clock'], flush=True)
    if args.snapshot_scene:
        from endpoint_assets import fixed_camera
        stats['snapshot_scene'] = fixed_camera(raw, 500, args.stop, args.snapshot_scene == 'verify',
                                               require_prefix=args.require_prefix, require_closed=args.closed_bounds)
        print('Fixed-camera scene', stats['snapshot_scene'], flush=True)
    if args.pose_batch:
        stats['pose_batch'] = pose_batch(raw, args.pose_batch, args.pose_bank, 500, args.stop)
        print('Skeleton batches', stats['pose_batch'], flush=True)
    if args.transform_reduction:
        stats['transform_reduction'] = transform_reduction(raw, args.transform_reduction, 500, args.stop)
        print('Transform reduction', stats['transform_reduction'], flush=True)
    if args.rigid_frames:
        require(stats.get('rigid', {}).get('worker_draws', 0) > 0,
                f'No worker poses consumed inside measured interval in {log}')
    if args.laser_frames:
        stats['lasers'] = laser_coverage(raw, args.laser_frames, 500, args.stop)
        require(stats['lasers']['prepared'], f'No worker laser geometry consumed in {log}')
    if args.effect_frames and not args.frame_replay:
        require(stats.get('effect_history', {}).get('changed'), 'No effect samples consumed in interval')
    if args.threat_terms and args.threat_terms != '1':
        terms = threat_coverage(raw, args.threat_terms, 500, args.stop)
        require(terms['items'] and (args.threat_terms == 'reference' or terms['hits']),
                'No eligible threat work in measured interval')
        stats['threat_terms'] = terms
    if args.authored_mips:
        from test_combat import mip_coverage
        stats['authored'] = mip_coverage(raw, args.authored_mips)
        print('Authored mips', stats['authored'])
    if args.rays:
        from analyze_battle_frames import ray_summary
        coverage = ray_summary(raw, 500, args.stop)
        stats['rays'] = coverage
        print('Projectile collision', coverage, flush=True)
        require(coverage['packed'] and coverage['reused'], 'No packed ray reuse')
        if args.rays in ('grid', 'grid-verify'):
            from analyze_battle_frames import occupancy_summary
            stats['occupancy'] = occupancy_summary(raw, args.rays == 'grid-verify', 500, args.stop)
            print('Projectile field', stats['occupancy'], flush=True)
        if args.rays in ('verify', 'grid-verify'):
            require(coverage['packed'] == coverage['verified'], 'Unverified collision candidates')
    if args.pose_bank:
        from test_combat import pose_coverage
        stats['pose_bank'] = pose_coverage(raw, args.pose_bank, 500, args.stop)
        print('Pose sampling', stats['pose_bank'])
    if args.projection == 'verify':
        require('Fork projection pd=0 verified=' in raw, 'No verified hierarchy projections')
    if args.behaviors:
        require('Fork behavior sync=' in raw and not re.search(r'Fork behavior sync=\d+ missed=', raw),
                'Incomplete behavior profile')
    search_work = None
    if args.work_profile:
        draw = stats.get('inclusive_draw_ns_and_calls', {})
        require(draw.get('samples') and draw.get('scene_calls', {}).get('peak'), 'Missing active scene costs')
        work = stats.get('inclusive_work_ns_and_calls', {})
        require(work.get('samples') == args.stop - 499 and work.get('goals_calls', {}).get('peak'),
                'Missing simulation or AI service samples')
        require(all(field in work and math.isfinite(work[field]['mean']) for field in SEARCH_WORK_FIELDS),
                'Missing or non-finite search work profile fields')
        if args.aim_pose:
            require(work.get('pose_sources_calls', {}).get('peak'), 'No native source translations')
        else:
            require(not any(work.get(k, {}).get('peak') for k in ('pose_sources_calls','pose_targets_calls')),
                    'Unexpected direct pose reads')
        search_work = search_work_windows(raw, args.aim, args.stop, 500)
        stats['search_work'] = search_work['measured']
        print('Search work', stats['search_work'], flush=True)
        if args.bindings:
            require(work.get('reused_calls', {}).get('peak'), 'No binding reuse')
            if args.bindings in ('literal', 'verify', 'index', 'verify-index'):
                require(work.get('literal_calls', {}).get('peak'), 'No literal type cache hits')
                if args.bindings in ('index', 'verify-index'):
                    require(work.get('indexed_calls', {}).get('peak'), 'No secondary type index hits')
                if args.bindings in ('verify', 'verify-index'):
                    require('Fork literal verified=' in raw, 'No reference comparisons')
    if args.population:
        require(stats.get('population', {}).get('projectiles', {}).get('peak'), 'No live projectile samples')
        require(stats.get('effects', {}).get('particles', {}).get('peak'), 'No particle observations')
    if args.type_index:
        stats['type_index'] = index_coverage(raw, args.type_index, 500, args.stop)
    if args.catch_up:
        recovery = stats.get('deferred_draws', {})
        print('Coalesced presentations', recovery.get('samples', 0), 'debt', stats['fixed_step'], flush=True)
        require(stats['fixed_step']['samples'] == args.stop - 499, 'Missing recovery tick records')
    if args.draw_clock:
        slots = re.findall(r'Fork draw clock sync=(\d+) cap=(\d+) rest=(\d+)', raw)
        waits = [int(wait) for tick, cap, wait in slots if 500 <= int(tick) <= args.stop and int(cap) == args.cap]
        require(waits, 'No scheduled draws at requested cap')
        if args.draw_carry:
            require(len(re.findall(r'Fork draw clock sync=\d+ cap=\d+ rest=\d+ carry=1', raw)) == len(slots),
                    'Missing carry for scheduled draw')
        stats['draw_clock'] = dict(slots=len(waits), requested_rest_ms=sum(waits))
    if args.frame_replay:
        stats['frame_replay'] = replay_summary(raw, args.frame_replay, 500, args.stop, scene_reuse=args.scene_reuse,
                                              probe=args.probe, repeats=repeats)
        if args.effect_frames:
            require(stats.get('effect_history', {}).get('matched') and stats['frame_replay']['interpolated_quads'],
                    'No consumer effect motion in measured interval')
    if args.aim in ARC_VERIFY_AIM_MODES:
        stats['arc_checkpoint'] = arc_checkpoint(raw)
    if args.particle_stream:
        counts = stats.get('particle_stream', {})
        require(counts.get('survivors'), 'Particle stream did not engage')
        if args.particle_stream == 'verify':
            require(counts['checked'] == counts['batches'], 'Unchecked particle stream')
        print('Particle intervals', counts, flush=True)
    if args.stop >= 1250:
        stats['peak'] = analyze(raw, 1100, 1250)
        if counters:
            stats['peak']['utilization'] = battle_utilization.summarize(counters.rows, 1100, 1250)
        if args.cpu:
            stats['peak']['cpu'] = summarize(cpu_rows, 1100, 1250)
        if search_work and 'peak' in search_work:
            peak_work = stats['peak'].get('inclusive_work_ns_and_calls', {})
            require(all(field in peak_work and math.isfinite(peak_work[field]['mean'])
                        for field in SEARCH_WORK_FIELDS),
                    'Missing or non-finite peak search work profile fields')
            stats['peak']['search_work'] = search_work['peak']
            print('Peak search work', stats['peak']['search_work'], flush=True)
    require(stats['steps_ms']['total']['n'] == args.stop - 499 and stats['failed'] == 0,
            'Incomplete simulation or unsuccessful presentation')
    if args.motion_probe:
        require(any(int(draws) for draws in re.findall(r'Fork motion sync=\d+ alpha=\S+ draws=(\d+)', raw)),
                'No interpolated mesh draws')
    submission = submission_summary(raw, getattr(args, 'mesh_submit', None), workers)
    if submission:
        stats['submission'] = submission
        print('Mesh submission', submission, flush=True)
    if args.shader_packets:
        stats['shaders'] = shader_summary(raw, args.shader_packets, workers)
        print('Shader packets', stats['shaders'], flush=True)
    if args.async_depth:
        records = re.findall(r'Fork depth pass=\d+ count=(\d+) ready=(\d) matched=(\d) verify=(\d) mismatch=(\d)', raw)
        require(not any(int(row[4]) for row in records), 'Asynchronous draw order differs from serial')
        if not workers:
            require(not records, 'Serial reference submitted depth work')
        else:
            checked = [int(n) for n, _, used, verify, _ in records
                       if int(used) and int(verify) == (args.async_depth == 'verify')]
            require(checked, 'No asynchronous depth orders consumed')
            stats['depth'] = dict(attempts=len(records), resolved=len(checked), tasks=sum(checked))
            print('Depth batches', stats['depth'], flush=True)
    if getattr(args, 'particle_slots', None) == 'verify':
        counts = re.findall(r'Fork particle slots update=(\d+) draw=(\d+) .* mismatch=0', raw)
        require(counts and all(int(n) for n in counts[-1]), 'Missing particle update or draw checks')
        stats['particle_slots_checked'] = dict(zip(('update', 'draw'), map(int, counts[-1])))
    if getattr(args, 'threat_cells', None) == 'verify':
        cells = re.findall(r'Fork cell records built=(\d+) reused=(\d+) overflow=(\d+) runs=(\d+)', raw)
        require(cells, 'No shared threat cells checked')
        totals = [sum(map(int, values)) for values in zip(*cells)]
        stats['cells'] = dict(zip(('built', 'reused', 'overflow', 'runs'), totals))
        require(stats['cells']['reused'], 'No shared threat records reused')
        print('Threat records', stats['cells'], flush=True)
    if args.probe == 'regions':
        require('region_changes' in stats, 'Incomplete image-region samples')
    if args.probe in ('pixels', 'regions'):
        require(stats.get('pixel_checks') == stats['completed'], 'Missing pixel signatures')
    if args.impacts:
        stats['impacts'] = impact_summary(log, args.stop)
        print('Damage events', stats['impacts'], flush=True)
    (folder / 'frames.json').write_text(json.dumps(stats, indent=2) + '\n')
    print(f"{stats['fps']:.2f} presents/s, {stats['steps_per_second']:.2f} steps/s", flush=True)
    return cache, stats.get('impacts')


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path, help='Steam game root containing corruption and GameData')
    parser.add_argument('orders', type=Path, help='Private verbose log containing Instant Action production orders')
    parser.add_argument('--count', type=int, default=36)
    parser.add_argument('--spawn-contract', action='store_true',
                        help='Check Lua return values in a formation where every order must spawn.')
    parser.add_argument('--stop', type=int, default=1350)
    parser.add_argument('--workers', type=int, nargs='+', choices=range(5), default=[0, 1, 4])
    parser.add_argument('--fast', action='store_true')
    parser.add_argument('--cap', type=int, choices=(30, 60, 75, 144), default=144)
    parser.add_argument('--probe', choices=('time', 'gpu', 'pixels', 'regions'), default='time')
    parser.add_argument('--warm', action='store_true', help='Seed later profiles with the first generated mip cache')
    parser.add_argument('--resources', action='store_true')
    parser.add_argument('--impacts', action='store_true',
                        help='Compare ordered direct damage records through --stop. Adds logging overhead.')
    parser.add_argument('--frame-replay', choices=('inline', 'worker'),
                        help='Replay complete frames with --d3d9 or --dxvk-replay at scheduled fixed steps')
    parser.add_argument('--transform-reduction', choices=('worker', 'inline'),
                        help='Verify the paid transform publisher independently of graphics replay')
    parser.add_argument('--pose-batch', choices=('worker', 'inline'),
                        help='Check owned static skeleton batches or their synchronous control')
    parser.add_argument('--transparent-pass', choices=TRANSPARENT_MODES)
    parser.add_argument('--debt-repeat', action='store_true',
                        help='Check due, visible same-tick resampling during simulation backlog')
    parser.add_argument('--closed-bounds', action='store_true',
                        help='Require an exact fit overlapping the complete native bounds traversal')
    parser.add_argument('--publication-clock', action='store_true',
                        help='Sample the paid visual interval at predicted graphics handoff during backlog')
    parser.add_argument('--require-prefix', action='store_true',
                        help='Require a presented worker shadow fit from the current task collection')
    parser.add_argument('--snapshot-scene', choices=('verify', 'worker'),
                        help='Exercise immutable tick pages and primary shadow work with a fixed camera')
    parser.add_argument('--scene-reuse', action='store_true',
                        help='Verify fixed-camera worker scene reuse with regions or measure endpoint timing only')
    parser.add_argument('--mesh-submit', choices=('inline', '1'),
                        help='Record sorted mesh draws and submit inline or on a worker (hidden DXVK only)')
    parser.add_argument('--shader-packets', choices=('1', 'verify'),
                        help='Prepare shader values from the previous frame during simulation')
    parser.add_argument('--async-depth', choices=('1', 'verify'), help='Private scene depth packet experiment')
    parser.add_argument('--particle-stream', choices=('1', 'verify', 'profile', 'reference'))
    parser.add_argument('--utilization', action='store_true',
                        help='Intrusive Windows host core, fixture GPU engine and thread samples')
    parser.add_argument('--cpu', action='store_true', help='Sample private process and window-thread CPU and memory')
    parser.add_argument('--population', action='store_true')
    parser.add_argument('--behaviors', action='store_true')
    parser.add_argument('--work-profile', action='store_true')
    parser.add_argument('--authored-mips', choices=('1', 'verify'))
    parser.add_argument('--rays', choices=('packed', 'verify', 'grid', 'grid-verify'))
    parser.add_argument('--projection', choices=('packed', 'verify'))
    parser.add_argument('--pose-bank', choices=('packed', 'verify'))
    parser.add_argument('--bindings', nargs='?', const='1', choices=('1', 'literal', 'verify', 'index', 'verify-index'))
    parser.add_argument('--laser-frames', choices=('1', 'verify'))
    parser.add_argument('--effect-frames', action='store_true')
    parser.add_argument('--collect', choices=INDEX_MODES,
                        help='Reuse validated child slots during hierarchy collection')
    parser.add_argument('--effect-index', choices=INDEX_MODES,
                        help='Measure effect history lookups and validate the selected index mode')
    parser.add_argument('--effect-hints', choices=INDEX_MODES,
                        help='Measure direct effect history hits and sorted input prefetches')
    parser.add_argument('--threat-terms', choices=('1', 'verify', 'reference', 'profile'))
    parser.add_argument('--type-index', choices=('verify', '1'))
    parser.add_argument('--draw-clock', action='store_true')
    parser.add_argument('--draw-carry', action='store_true')
    parser.add_argument('--catch-up', action='store_true')
    parser.add_argument('--aim-pose', action='store_true', help='Read translations directly on clean native pose chains')
    parser.add_argument('--aim', choices=('0', '1', 'verify', 'arc', 'search', 'search-verify'),
                        help='Prepare weapon geometry per target')
    parser.add_argument('--threat-cells', choices=('0', '1', 'verify'), help='Share ordered cell membership during player updates')
    parser.add_argument('--collision-walk', choices=('0', '1'), help='Use predecoded collision walks for hot meshes')
    parser.add_argument('--particle-slots', choices=('0', '1', 'verify'), help='Index occupied particle slots')
    parser.add_argument('--placement-rays', choices=PLACEMENT_MODES,
                        help='Check batched reinforcement placement against the selected ray mode')
    parser.add_argument('--placement-region', choices=('0', '1'), help='Filter later placement rings to a local region')
    backend = parser.add_mutually_exclusive_group()
    backend.add_argument('--d3d9', action='store_true', help='Select Direct3D 9 with the same fidelity settings')
    backend.add_argument('--dxvk-replay', action='store_true',
                         help='Verify Vulkan worker scene replay with 4x MSAA and driver presentation records')
    parser.add_argument('--rigid-frames', action='store_true', help='Interpolate visible rigid poses')
    parser.add_argument('--fixed-step', action='store_true', help='Use the local tactical debt clock')
    parser.add_argument('--reference-pacing', action='store_true')
    parser.add_argument('--motion-probe', action='store_true',
                        help='Diagnostic rigid motion only, requires normal speed and pixel checks')
    parser.add_argument('--timeout', type=int, default=240)
    return parser


def parse_args(argv=None):
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.collect is not None and not (args.rigid_frames and args.work_profile):
        parser.error('--collect requires --rigid-frames and --work-profile')
    if args.effect_index is not None and not (args.effect_frames and args.work_profile):
        parser.error('--effect-index requires --effect-frames and --work-profile')
    if args.effect_hints is not None and args.effect_index not in ('1', 'verify'):
        parser.error('--effect-hints requires --effect-index 1 or verify')
    if args.placement_rays is not None and (not args.work_profile or args.stop < max(DEFAULT_TICKS)):
        parser.error(f'--placement-rays requires --work-profile and --stop >= {max(DEFAULT_TICKS)}')
    if args.aim_pose and (args.aim not in ('arc', 'verify') or not args.work_profile):
        parser.error('--aim-pose requires --aim arc or verify and --work-profile')
    if args.aim in SEARCH_AIM_MODES and not args.work_profile:
        parser.error('--aim search and search-verify require --work-profile')
    if args.debt_repeat and not (args.publication_clock and args.cap > 30 and args.probe == 'regions'):
        parser.error('--debt-repeat needs --publication-clock, --probe regions and a cap above 30')
    if args.closed_bounds and (not args.snapshot_scene or args.require_prefix):
        parser.error('--closed-bounds needs --snapshot-scene and is separate from --require-prefix')
    if args.publication_clock and not args.snapshot_scene:
        parser.error('--publication-clock requires --snapshot-scene')
    if args.require_prefix and not args.snapshot_scene:
        parser.error('--require-prefix requires --snapshot-scene')
    if args.dxvk_replay and not (args.frame_replay == 'worker' and args.scene_reuse and args.fixed_step
                                 and args.draw_clock and 0 not in args.workers):
        parser.error('--dxvk-replay needs --frame-replay worker --scene-reuse --fixed-step --draw-clock and nonzero workers')
    if args.snapshot_scene and not (args.scene_reuse and args.pose_bank and args.transparent_pass == 'program'
                                    and args.population and (args.d3d9 or (args.dxvk_replay and args.snapshot_scene == 'worker'))):
        parser.error('--snapshot-scene needs scene reuse, pose bank, program passes, population counts '
                     'and --d3d9 or --dxvk-replay (worker only)')
    if args.transparent_pass and not args.scene_reuse:
        parser.error('--transparent-pass requires --scene-reuse')
    if args.pose_batch and not (args.scene_reuse and args.pose_bank):
        parser.error('--pose-batch requires --scene-reuse and --pose-bank')
    if args.transform_reduction and not args.scene_reuse:
        parser.error('--transform-reduction requires --scene-reuse')
    return args


def main():
    args = parse_args()
    require(not args.laser_frames or args.rigid_frames, "Laser geometry requires rigid frames")
    require(not args.effect_frames or args.rigid_frames, 'Effect frames require rigid frames')
    require(not args.rigid_frames or (args.fixed_step and not args.motion_probe and
            not args.fast and not args.reference_pacing and 0 not in args.workers),
            'Rigid frames need local normal fixed steps, workers and standard pacing')
    require(not args.frame_replay or ((args.d3d9 or args.dxvk_replay) and args.fixed_step and args.draw_clock and
            not args.fast and not args.reference_pacing and not args.mesh_submit and args.probe != 'gpu'),
            'Frame replay requires --d3d9 or --dxvk-replay, --fixed-step --draw-clock, normal pacing, '
            'no mesh submission or GPU probe')
    require(not args.scene_reuse or (args.frame_replay == 'worker' and args.rigid_frames
            and args.effect_frames and args.probe in ('regions', 'time')),
            'Scene reuse needs worker replay, rigid and effect frames and regions or time probe')
    require(args.stop >= 550, 'Expected a usable combat interval')
    require(not args.motion_probe or (args.probe == 'pixels' and not args.fast and not args.reference_pacing),
            'Use --motion-probe with --probe pixels at normal speed and standard pacing')
    build = Path(__file__).resolve().parents[1] / 'build'
    package, sha = checked_package(build)
    data = args.game.resolve().parents[1] / 'workshop/content/32470' / WORKSHOP / 'Data'
    with tempfile.TemporaryDirectory(dir=build, prefix='battle-install-') as private:
        exe = stage_install(args.game, Path(private), package, sha)
        files = formation(exe.parent, data, args.orders, args.count, args.spawn_contract)
        reference = warm = None
        for workers in args.workers:
            running = subprocess.check_output(['tasklist', '/FI', 'IMAGENAME eq StarWarsG.exe', '/NH'])
            require(b'starwarsg.exe' not in running.lower(), 'Another game is active')
            folder = Path(tempfile.mkdtemp(dir=build, prefix=f'check-battle-{workers}-'))
            print(folder, sha, flush=True)
            (folder / 'case.json').write_text(json.dumps(dict(exe=sha, overrides=files, orders=digest(args.orders),
                count=args.count, spawn_contract=args.spawn_contract, workers=workers, d3d9=args.d3d9,
                dxvk_replay=args.dxvk_replay, fast=args.fast, cap=args.cap, probe=args.probe,
                warm=bool(warm), laser_frames=args.laser_frames, effect_frames=args.effect_frames,
                effect_index=args.effect_index, effect_hints=args.effect_hints, collect=args.collect,
                fixed_step=args.fixed_step, rigid_frames=args.rigid_frames, motion_probe=args.motion_probe, reference_pacing=args.reference_pacing,
                async_depth=args.async_depth, shader_packets=args.shader_packets, mesh_submit=args.mesh_submit,
                frame_replay=args.frame_replay, scene_reuse=args.scene_reuse, transform_reduction=args.transform_reduction,
                pose_batch=args.pose_batch, transparent_pass=args.transparent_pass, snapshot_scene=args.snapshot_scene,
                require_prefix=args.require_prefix, publication_clock=args.publication_clock, closed_bounds=args.closed_bounds,
                debt_repeat=args.debt_repeat,
                catch_up=args.catch_up, draw_carry=args.draw_carry, pose_bank=args.pose_bank, authored_mips=args.authored_mips, rays=args.rays, projection=args.projection, population=args.population, bindings=args.bindings, work_profile=args.work_profile, behaviors=args.behaviors, threat_terms=args.threat_terms, type_index=args.type_index, draw_clock=args.draw_clock,
                aim=args.aim, aim_pose=args.aim_pose, threat_cells=args.threat_cells, collision_walk=args.collision_walk,
                placement_region=args.placement_region, placement_rays=args.placement_rays,
                particle_slots=args.particle_slots, particle_stream=args.particle_stream,
                resources=args.resources, impacts=args.impacts, cpu=args.cpu, utilization=args.utilization), indent=2)+'\n')
            cache, impacts = play(exe, folder, args, workers, warm)
            if reference is None:
                reference = folder / 'run.log'
                reference_impacts = impacts
                if args.warm:
                    warm = cache
            else:
                import sys
                subprocess.run([sys.executable, '-B', Path(__file__).with_name('compare_ai_trace.py'),
                                reference, folder / 'run.log', '--through', str(args.stop)], check=True)
                require(impacts == reference_impacts, f'Combat impacts differ in {reference} and {folder}')


if __name__ == '__main__':
    main()
