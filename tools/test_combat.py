"""Run stock land and space combat first, then optional installed Workshop skirmishes."""
import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import re
import subprocess
import struct
import tempfile
import time

from test_hyper_jump import close_fixture, stock_xml
from test_story_rewards import click, deploy_first_ship, fixture_window
from test_vulkan import checked_package, require, stage_install


MODS = {"rr": "3417277973", "tr": "1125571106"}
IMPACT = re.compile(r"Combat impact: frame=(\d+) attacker=([01]) owner=([01]) unit=(\S+) hp=([\d.e+-]+),([\d.e+-]+)")


@contextmanager
def bounty_fleet(data):
    """Add the stock bounty ability to one ship in a disposable mixed fleet."""
    xml = data / "XML"
    xml.mkdir(exist_ok=True)
    factions = stock_xml(data / "Config.meg", "FACTIONS.XML")
    for fighter, fleet in (
        (b"Rebel_X-Wing_Squadron", b"Corellian_Corvette, Corellian_Corvette, Nebulon_B_Frigate, Calamari_Cruiser"),
        (b"TIE_Interceptor_Squadron", b"Tartan_Patrol_Cruiser, Victory_Destroyer_No_Fighters, Star_Destroyer"),
    ):
        pair = fighter + b", " + fighter
        require(factions.count(pair) == 1, "Unexpected stock starting fleet")
        factions = factions.replace(pair, pair + b", " + fleet)
    ships = stock_xml(data / "Config.meg", "SPACEUNITSCORVETTES.XML")
    start = ships.index(b'<SpaceUnit Name="Corellian_Corvette">')
    end = ships.index(b"</SpaceUnit>", start)
    ability = (b'<Abilities SubObjectList="Yes"><Bounty_On_Faction_Ability Name="Combat_Test_Bounty">'
               b'<Bounty_Percentage_Amount>1.0</Bounty_Percentage_Amount><Stacking_Category>1</Stacking_Category>'
               b'<Target_Faction_Names>Empire</Target_Faction_Names><Apply_To_All_Allies>Yes</Apply_To_All_Allies>'
               b'</Bounty_On_Faction_Ability></Abilities>')
    loose = []
    try:
        for name, content in (("FACTIONS.XML", factions), ("SPACEUNITSCORVETTES.XML", ships[:end] + ability + ships[end:])):
            path = xml / name
            with path.open("xb") as output:
                loose.append(path)
                output.write(content)
        yield
    finally:
        for path in loose:
            path.unlink()


@contextmanager
def starting_units(exe, game):
    """Enable the skirmish starting-units option in a private Revan's Revenge overlay."""
    workshop = game.resolve().parents[1] / "workshop/content/32470" / MODS["rr"]
    constants = (workshop / "Data/XML/GameConstants.xml").read_bytes()
    constants, count = re.subn(rb"(<MP_Default_Free_Starting_Units>\s*)(?:no|yes)(?=\s*</MP_Default_Free_Starting_Units>)",
                               rb"\g<1>yes", constants, flags=re.I)
    require(count == 1, "Unexpected skirmish settings in Revan's Revenge")
    with tempfile.TemporaryDirectory(dir=exe.parent, prefix="troops-") as overlay:
        xml = Path(overlay) / "Data/XML"
        xml.mkdir(parents=True)
        (xml / "GameConstants.xml").write_bytes(constants)
        yield Path(overlay).name


def move(proc, report, x, y):
    win, window = fixture_window(proc, report)
    for message, buttons in ((0x200, 0), (0x204, 2), (0x205, 0)):
        require(win.PostMessageW(window, message, buttons, x + (y << 16)), "Minimap order failed")
        time.sleep(.2)


def mip_coverage(log, setting):
    rows = re.findall(r'Fork authored (compare|upload) bytes=(\d+) levels=(\d+)(?: match=(\d+))?', log)
    expected = ('compare', '1') if setting == 'verify' else ('upload', '')
    require(rows and all((kind, match) == expected for kind, _, _, match in rows),
            'No validated authored mip chain or mismatch')
    return dict(chains=len(rows), bytes=sum(int(r[1]) for r in rows), levels=sum(int(r[2]) for r in rows),
                fallback=log.count('Fork authored fallback'))


def laser_coverage(log, setting, first=0, last=2**32):
    keys = ('queued', 'draws', 'prepared', 'checked', 'fallback')
    totals = dict.fromkeys(keys, 0)
    for match in re.finditer(r'Fork lasers sync=(\d+) queued=(\d+) draws=(\d+) prepared=(\d+) '
                             r'checked=(\d+) fallback=(\d+)', log):
        tick, *values = map(int, match.groups())
        if first <= tick <= last:
            for key, value in zip(keys, values):
                totals[key] += value
    require('Fork laser mismatch' not in log, 'Projectile geometry mismatch')
    require(totals['fallback'] + totals['prepared'] == totals['draws'], 'Incomplete laser accounting')
    if setting == 'verify':
        require(totals['checked'] == totals['prepared'], 'Unchecked projectile geometry')
    print('Laser geometry', totals, flush=True)
    return totals


def threat_coverage(log, setting, first=0, last=2**32):
    keys = ('queries', 'cells', 'items', 'hits', 'checked', 'ns')
    totals = dict.fromkeys(keys, 0)
    for match in re.finditer(r'Fork threat terms sync=(\d+) queries=(\d+) cells=(\d+) items=(\d+) '
                             r'hits=(\d+) checked=(\d+) ns=(\d+)', log):
        tick, *values = map(int, match.groups())
        if first <= tick <= last:
            for key, value in zip(keys, values):
                totals[key] += value
    require('Fork threat term mismatch' not in log, 'Threat contribution mismatch')
    if setting == 'verify':
        require(totals['checked'] == totals['hits'], 'Unchecked threat terms')
    print('Threat terms', totals, flush=True)
    return totals


def index_coverage(log, setting, first=0, last=2**32):
    rows = re.findall(r'Fork type index sync=(\d+) queries=(\d+) reused=(\d+) avoided=(\d+) '
                      r'returned=(\d+) checked=(\d+) fallback=(\d+)', log)
    keys = ('queries', 'reused', 'avoided', 'returned', 'checked', 'fallback')
    totals = dict.fromkeys(keys, 0)
    for tick, *values in rows:
        if first <= int(tick) <= last:
            for key, value in zip(keys, values):
                totals[key] += int(value)
    if setting == 'verify':
        require(totals['checked'] == totals['queries'], 'Unchecked registry queries')
    require('Fork type index mismatch' not in log, 'Registry result mismatch')
    print('Type index', totals, flush=True)
    return totals


def pose_coverage(report, mode, start=0, stop=2**32):
    rows = re.findall(r'Fork pose sync=(\d+) products=(\d+) checked=(\d+) fallback=(\d+) '
                      r'leases=(\d+) stored=(\d+) hits=(\d+) reused=(\d+)', report)
    results = [list(map(int, row[1:])) for row in rows if start <= int(row[0]) <= stop]
    require(results, 'Missing pose data')
    stats = dict(zip(('products', 'checked', 'fallback', 'leases', 'stored', 'hits', 'reused'),
                     map(sum, zip(*results)), strict=True))
    require(stats['products'] and stats['checked'] == (stats['products'] if mode == 'verify' else 0),
            'Missing pose matrix coverage')
    return stats


RESAMPLE = re.compile(
    r'Fork resample sync=(\d+) source=(\d+) serial=(\d+) present_id=(\d+) '
    r'worlds=(\d+) quads=(\d+) status=(-?\d+) errors=(\d+)')


PROGRAM_MODES = ('program-verify', 'program')
TRANSPARENT_MODES = ('closures', 'exact', 'resolve', *PROGRAM_MODES)


def transparent_coverage(log, policy, start=0, stop=2**32):
    from analyze_frame_overlap import FRAME

    def measured(label, fields):
        keys = ('sync', 'serial', *fields)
        prefix = f'Fork {label} '
        pattern = '^' + prefix + ' '.join(k + r'=(\d+)' for k in keys) + r'$'
        records = re.findall(pattern, log, re.M)
        require(len(records) == log.count(prefix), f'Malformed {label} pass trace')
        return [dict(zip(keys, map(int, r), strict=True)) for r in records if start <= int(r[0]) < stop]

    fields = 'runs ops bytes draws heat reused recorded submitted capacity'.split()
    frames = [m for m in FRAME.finditer(log) if start <= int(m[1]) < stop]
    rows = measured('transparent', fields)
    require(frames and len(frames) == len(rows), 'Incomplete transparent pass trace')
    for m, row in zip(frames, rows, strict=True):
        require((row['sync'], row['serial']) == (int(m[1]), int(m[2])) and m[3] == 'worker'
                and int(m[15]) != int(m[16]) and not int(m[13]) and not int(m[14]),
                f'Unmatched transparent graphics owner {row}')
        require(row['heat'] <= row['draws'] == row['submitted'] <= int(m[4])
                and row['draws'] + row['reused'] <= row['ops'] == row['recorded'] <= int(m[5])
                and row['runs'] <= row['ops'] and bool(row['runs']) == bool(row['ops'])
                and 16 * row['ops'] <= row['bytes'] <= int(m[6]) and not row['capacity'],
                f'Unaccounted transparent work {row}')
    stats = {k: sum(r[k] for r in rows) for k in fields}
    if policy == 'closures':
        require(not any(stats.values()), 'Unexpected compact pass in closure control')
    else:
        require(stats['draws'] and stats['ops'] > stats['runs'], 'No compact transparent draw sequences')
        require(bool(stats['reused']) == (policy in ('resolve', *PROGRAM_MODES)), 'Unexpected transparent state reuse')

    # A frame can have several phase-8 buckets, and a bucket without calls emits no line.
    # Match by both IDs because multiple frames can share the same simulation tick.
    if policy in PROGRAM_MODES:
        emitted = {(r['sync'], r['serial']) for r in rows}
        categories = 'captured compared replayed skipped inputs unsupported unstable failed'.split()
        fields = 'calls captured compared replayed ops skipped inputs unsupported unstable failed'.split()
        buckets = measured('programs', fields)
        for b in buckets:
            require((b['sync'], b['serial']) in emitted, f'Unmatched program bucket {b}')
            require(b['calls'] > 0 and b['calls'] == sum(b[k] for k in categories) and not b['failed'],
                    f'Unaccounted or failed program work {b}')
            require(b['ops'] >= b['replayed'] and bool(b['ops']) == bool(b['replayed']),
                    f'Incorrect program setup count {b}')
        totals = {k: sum(b[k] for b in buckets) for k in fields}
        require(totals['captured'] and totals['compared'], 'Missing program capture or comparison')
        require(bool(totals['replayed']) == (policy == 'program'), 'Unexpected program replay coverage')
        stats['programs'] = dict(buckets=len(buckets), **totals)
    return dict(policy=policy, frames=len(rows), **stats)


def offscreen_coverage(log):
    """CPU submissions from GPU-completed occluded sources. No visual credit."""
    from analyze_frame_overlap import FRAME, PRESENT
    replays, presents, sources, mapped, resampled = {}, {}, {}, {}, {}
    samples = {}
    for line in log.splitlines():
        if match := RESAMPLE.fullmatch(line):
            require(int(match[3]) not in samples, 'Duplicate resample')
            samples[int(match[3])] = match
        elif match := FRAME.fullmatch(line):
            fields = dict(token.split('=', 1) for token in line.split()[2:])
            serial = int(match[2])
            require(serial not in replays, 'Duplicate replay')
            replays[serial] = fields
        elif match := PRESENT.fullmatch(line):
            require(match[1] not in presents, 'Duplicate Present')
            presents[match[1]] = (match[2], match[3])
        elif line.startswith(('Fork offscreen sample ', 'Fork mapped sample ', 'Fork mapped draws ')):
            fields = dict(token.split('=', 1) for token in line.split()[2:] if '=' in token)
            collection = (sources if line.startswith('Fork offscreen') else
                          mapped if line.startswith('Fork mapped draws') else
                          resampled)
            serial = int(fields['serial'])
            require(serial not in collection, 'Duplicate sample receipt')
            collection[serial] = fields
    total = retimed = inside = 0
    for serial, record in sources.items():
        source = int(record['source'])
        first, second = replays.get(source), replays.get(serial)
        sample = samples.get(serial)
        require(first and second and sample and source + 1 == serial and source not in samples
                and record['fence'] == '1' and first['status'] == '141953144'
                and second['status'] in ('0', '141953144') and int(record['draws']) > 0
                and record['sync'] == sample[1] == first['sync'] == second['sync']
                and record['source'] == sample[2] and second['present_id'] == sample[4]
                and second['status'] == sample[7] and sample[8] == '0'
                and int(first['present_id']) + 1 == int(second['present_id'])
                and first['generation'] == record['generation'] == second['generation']
                and first['producer'] == second['producer'] != first['consumer'] == second['consumer']
                and all(frame['mode'] == 'worker' and frame['errors'] == '0'
                        and presents.get(frame['present_id']) == (frame['sync'], frame['status'])
                        and int(frame['draws']) >= int(record['draws']) for frame in (first, second)),
                f'Invalid offscreen dependency {serial}')
        inside += int(second['inside']) > 0
        if source in mapped or int(record['mapped']):
            draw, replay = mapped.get(source), resampled.get(serial)
            require(draw and replay and record['source'] == replay['source']
                    and draw['sync'] == replay['sync'] == record['sync']
                    and draw['expected'] == draw['submitted'] == record['mapped']
                    == replay['expected'] == replay['submitted']
                    and 0 <= int(replay['retimed']) <= int(sample[5])
                    and int(replay['retimed']) <= int(record['mapped']) <= int(record['draws']),
                    f'Invalid offscreen mapped draws {serial}')
            total += int(record['mapped'])
            retimed += int(replay['retimed'])
    if any(frame['status'] == '141953144' for frame in replays.values()):
        require(sources and total and retimed, 'No compact object motion in offscreen samples')
    return dict(samples=len(sources), mapped=total, retimed=retimed, overlapping_packets=inside)


def projected_coverage(log, *, check_states=False):
    """Verify worker-built mesh layouts and singleton dispatch, including occluded CPU draws."""
    from analyze_frame_overlap import FRAME, PRESENT, TICK
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW
    from tick_assets import schema

    frames, displays, views, projected, singles, ticks = {}, {}, {}, {}, {}, {}
    layouts = schema('projected view', 'sync source serial planned submitted exact moved fallback first')
    single = schema('rigid single', 'serial tasks recorded cut')
    records = (
        ('Fork projected view', layouts, projected, 'serial'), ('Fork rigid single', single, singles, 'serial'),
        ('Fork view snapshot', VIEW, views, 'serial'), ('Fork replay ', FRAME, frames, 'serial'),
        ('Fork present ', PRESENT, displays, 'id'), ('Fork tick interval', TICK, ticks, 'sync'),
    )
    states = {}
    if check_states:
        layout = schema('sorted state', 'sync serial source sample saved reused permuted missed planned applied '
                        'borrowed bytes pins fallback')
        records += (('Fork sorted state', layout, states, 'serial'),)
    previous, last = {}, None
    for line in log.splitlines():
        for prefix, pattern, table, key in records:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), f'Malformed projection evidence {line}')
            row = fields(line)
            identity = row[key]
            require(identity not in table, f'Duplicate projection evidence {line}')
            if table is frames:
                previous[identity], last = last, identity
            elif table is ticks:
                require(0 < row['start'] <= row['end'], f'Invalid tick interval {line}')
            table[identity] = row
            break

    def worker(serial):
        frame = frames.get(serial)
        display = displays.get(frame.get('present_id')) if frame else None
        require(serial and frame and display and frame['mode'] == 'worker' and not frame['errors']
                and frame['producer'] and frame['consumer'] and frame['producer'] != frame['consumer']
                and frame.get('generation') and frame['sync'] == display['sync']
                and frame['status'] == display['status'] in (0, 141953144)
                and 0 < frame['draws'] <= frame['commands']
                and 0 < frame['queued'] <= frame['start'] <= frame['first_draw'] <= frame['last_draw']
                <= frame['end'] <= display['at'], f'Invalid projection worker {serial}')
        return frame

    tasks = recorded = cut = 0
    for serial, row in singles.items():
        frame = worker(serial)
        require(0 < row['tasks'] == row['recorded'] + row['cut'] and row['recorded'] <= frame.get('meshes', 0),
                f'Invalid rigid singleton counts {serial}')
        tasks += row['tasks']
        recorded += row['recorded']
        cut += row['cut']

    exact = fallback = moved = inside = 0
    for serial, row in projected.items():
        source, sync = row['source'], row['sync']
        a, b, view = worker(source), worker(serial), views.get(serial)
        require(view and not view['errors'] and source == serial - 1 == previous[serial] == view['source']
                and source not in views and sync == a['sync'] == b['sync'] == view['sync']
                and a['generation'] == b['generation'] and a['consumer'] == b['consumer']
                and a['producer'] == b['producer'] and b['status'] == view['status']
                and 1 < view['present_id'] == b['present_id'] == a['present_id'] + 1
                and displays[a['present_id']]['at'] <= b['queued'], f'Invalid projected view pair {serial}')
        require(0 < row['planned'] == row['submitted'] == row['exact'] + row['fallback'] <= view['meshes']
                and row['moved'] <= row['exact'] <= view['poses']
                and row['moved'] <= view['moved'] <= view['poses'] <= view['meshes'] <= b.get('meshes', 0) <= b['draws'],
                f'Invalid projected view counts {serial}')
        at = row['first']
        if at:
            require(row['moved'] and b['first_draw'] <= at <= b['last_draw'], f'Invalid projected motion stamp {serial}')
            interval = ticks.get((sync + 1) & 0xffffffff)
            if interval and interval['start'] < at < interval['end']:
                inside += 1
        exact += row['exact']
        fallback += row['fallback']
        moved += row['moved']
    require(tasks and moved, 'No singleton tasks or no moving projected view')
    result = dict(views=len(projected), submitted=exact + fallback, exact=exact, fallback=fallback, moved=moved,
                  first_inside=inside, single_tasks=tasks, single_recorded=recorded, single_cut=cut)
    if check_states:
        from collections import Counter
        totals = Counter()
        for serial, row in states.items():
            frame = worker(serial)
            source, sample = row['source'], row['sample']
            require(row['sync'] == frame['sync'] and row['planned'] == row['applied'] <= frame['commands']
                    and row['permuted'] <= row['reused'] and row['pins'] <= row['borrowed'] <= row['applied']
                    and not row['bytes'] % 16 and row['bytes'] <= 4096 * row['borrowed']
                    and not (source and sample), f'Invalid sorted state counts {serial}')
            if not source:
                require(not (row['reused'] or row['missed'] or row['borrowed'] or serial in views),
                        f'Borrowing without a translated view {serial}')
            prior = source or sample
            if prior:
                a = worker(prior)
                require(not row['saved'] and prior == previous[serial] == serial - 1
                        and a['sync'] == frame['sync'] and a['generation'] == frame['generation']
                        and a['consumer'] == frame['consumer'] and a['producer'] == frame['producer']
                        and a['present_id'] + 1 == frame['present_id']
                        and displays[a['present_id']]['at'] <= frame['queued'],
                        f'Invalid sorted state source {serial}')
                if source:
                    base = states.get(source)
                    require(views.get(serial, {}).get('source') == source and base
                            and not (base['source'] or base['sample'])
                            and (not row['reused'] or base['saved'])
                            and (not row['borrowed'] or base['applied']), f'Unverified sorted state pair {serial}')
                    totals['translated'] += row['applied']
                else:
                    require(prior in states and row['planned'] == states[prior]['planned'],
                            f'Incomplete sampled states {serial}')
            totals.update({k: row[k] for k in ('applied', 'reused', 'permuted', 'missed', 'borrowed',
                                               'bytes', 'pins', 'fallback')})
        require(totals['permuted'] and totals['bytes'] and totals['pins'], 'No sorted state reuse evidence')
        result['sorted'] = dict(totals)
    return result


def independent_coverage(log):
    """Count only successful independently packed uploads with real source and worker receipts."""
    from analyze_frame_overlap import FRAME, TICK
    from analyze_scene_reuse import fields

    from analyze_view_snapshot import VIEW
    from tick_assets import schema
    frames, sources, translated, receipts, ticks, snapshots = {}, {}, {}, {}, {}, {}
    admissions, resolves = {}, {}
    reasons = 'private unsealed program semantics layout pose clip object registers capacity packed'.split()
    records = (
        ('Fork replay ', FRAME, frames),
        ('Fork mapped draws', schema('mapped draws', 'sync serial expected submitted'), sources),
        ('Fork mapped view', schema('mapped view', 'sync source serial expected submitted moved'), translated),
        ('Fork view snapshot', VIEW, snapshots),
        ('Fork moving inputs', schema('moving inputs', 'serial moving ' + ' '.join(reasons)), admissions),
        ('Fork independent registers', schema('independent registers', 'serial expected submitted views moved first'),
         receipts),
        ('Fork source resolve', schema('source resolve', 'serial thread planned exact pose clip object registers '
                                                        'native packed'), resolves),
    )
    for line in log.splitlines():
        if match := TICK.fullmatch(line):
            sync, start, end = map(int, match.groups())
            ticks.setdefault(sync, []).append((start, end))
        for prefix, pattern, table in records:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), f'Malformed packed record {line}')
            row = fields(line)
            serial = row['serial']
            require(serial and serial not in table, f'Invalid or duplicate packed record {line}')
            if table is admissions:
                require(row['moving'] == sum(row[k] for k in reasons) > 0,
                        f'Unbalanced source admission {serial}')
            table[serial] = row
            break
    require(resolves.keys() == {n for n, row in receipts.items() if row['expected']},
            'Missing or orphaned worker source resolution')
    for n, row in admissions.items():
        frame = frames.get(n)
        require(frame and frame['mode'] == 'worker' and frame['producer'] != frame['consumer']
                and not frame['errors'] and row['moving'] <= frame['meshes']
                and row['packed'] == receipts.get(n, {}).get('expected', 0) and n not in snapshots,
                f'Unmatched source admission {n}')
    packed = views = moved = inside = 0
    for serial, row in receipts.items():
        frame = frames.get(serial)
        # Occlusion permits CPU verification only. The presentation gate runs separately.
        require(frame and frame['mode'] == 'worker' and frame['producer'] and frame['consumer']
                and frame['producer'] != frame['consumer'] and not frame['errors']
                and frame['status'] in (0, 141953144), f'Invalid packed frame {serial}')
        if row['expected']:
            source = sources.get(serial)
            require(serial in admissions and source and source['sync'] == frame['sync']
                    and not (row['views'] or row['moved'] or row['first'])
                    and row['expected'] == row['submitted'] <= source['submitted'] == source['expected']
                    <= frame['meshes'], f'Invalid packed source {serial}')
            resolve = resolves[serial]
            draws, native = row['expected'], resolve['native']
            # Each resolved draw replaces nine float4 registers with owned inputs.
            require(resolve['thread'] == frame['consumer'] and resolve['planned'] == resolve['exact'] == draws
                    and not any(resolve[k] for k in ('pose', 'clip', 'object', 'registers'))
                    and native % 16 == 0 and 10 * draws <= native // 16 <= 255 * draws
                    and resolve['packed'] == native - 144 * draws, f'Invalid worker source resolution {serial}')
            packed += row['submitted']
            continue
        view = translated.get(serial)
        prior = receipts.get(serial - 1)
        snapshot = snapshots.get(serial)
        require(view and prior and prior['expected'] and snapshot and not snapshot['errors']
                and view['source'] == snapshot['source'] == serial - 1 and not row['submitted']
                and snapshot['sync'] == frame['sync'] and snapshot['present_id'] == frame['present_id']
                and snapshot['moved'] >= view['moved']
                and view['sync'] == frame['sync'] == frames[serial - 1]['sync']
                and frame['generation'] == frames[serial - 1]['generation']
                and 0 < row['views'] <= view['expected'] == view['submitted'] <= frame['meshes']
                and row['moved'] <= min(row['views'], view['moved']), f'Invalid packed view {serial}')
        views += row['views']
        moved += row['moved']
        at = row['first']
        if at:
            require(row['moved'] and frame['first_draw'] <= at <= frame['last_draw'], f'Bad packed stamp {serial}')
            if any(a < at < b for a, b in ticks.get(frame['sync'] + 1, ())):
                inside += 1
    require(packed and views and moved, 'No moving independently packed mesh in a translated view')
    return dict(packed=packed, translated=views, moved=moved, first_inside=inside)


def asset_coverage(log):
    """Join ACT ownership, translated leases and successful graphics submissions."""
    from analyze_frame_overlap import FRAME
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW
    from tick_assets import ASSETS, GEOMETRY, INPUTS, LEASE, MATERIAL, schema

    frames, views, geometry, material, bindings = {}, {}, {}, {}, {}
    paid, leases, tasks, lists_used, inputs = {}, {}, {}, {}, {}
    extra_geometry, extra_material, endpoints = {}, {}, {}
    records = (
        ('Fork tick assets', ASSETS, paid),
        ('Fork tick lease', LEASE, leases),
        ('Fork endpoint assets', schema('endpoint assets', 'serial sequence sync generation'), endpoints),
        ('Fork tick geometry', GEOMETRY, tasks),
        ('Fork tick material', MATERIAL, lists_used),
        ('Fork material inputs', INPUTS, inputs),
        ('Fork geometry supplement', schema('geometry supplement', 'serial bytes'), extra_geometry),
        ('Fork material supplement', schema('material supplement', 'serial bytes'), extra_material),
        ('Fork replay ', FRAME, frames), ('Fork view snapshot ', VIEW, views),
        ('Fork geometry page ', re.compile(
            r'Fork geometry page serial=\d+ bytes=\d+ published=\d+ levels=\d+ shared=\d+ borrowed=\d+ '
            r'misses=\d+ allocation=\d+'), geometry),
        ('Fork material page ', re.compile(
            r'Fork material page serial=\d+ bytes=\d+ published=\d+ stored=\d+ reused=\d+ borrowed=\d+ '
            r'misses=\d+ mismatch=\d+ full=\d+ allocation=\d+'), material),
        ('Fork geometry bindings ', re.compile(
            r'Fork geometry bindings serial=\d+ shared=\d+ submitted=\d+ meshes=\d+ errors=\d+'), bindings),
    )
    latest = 0
    for line in log.splitlines():
        for prefix, pattern, table in records:
            if line.startswith(prefix):
                require(pattern.fullmatch(line), f'Invalid asset trace {line}')
                row = fields(line)
                key = row['sequence'] if table is paid else row['serial']
                require(key not in table, f'Duplicate asset trace {line}')
                if table is paid:
                    require(key > latest, f'Stale asset publication {line}')
                    latest = key
                elif table is leases:
                    require(key and latest and row['sequence'] == latest, f'Stale or missing paid assets {line}')
                table[key] = row
                break
    require(views and bindings and geometry and material, 'Missing translated asset coverage')
    for serial, row in bindings.items():
        frame = frames.get(serial)
        require(frame and frame['mode'] == 'worker' and not row['errors'] and not frame['errors']
                and frame['meshes'] == row['meshes'] >= max(row['shared'], row['submitted'])
                and frame['producer'] != frame['consumer'], f'Invalid geometry receipt {serial}')
    # Eager builds always allocated a source page. With lazy allocation a
    # zero byte source must independently prove where its descriptors live.
    # A single-use endpoint may reference only the simulation pages. It
    # has no supplemental allocation and cannot back a translated pair.
    linked = views.keys() | {view['source'] for view in views.values()}
    for serial, endpoint in endpoints.items():
        g, m = geometry.get(serial), material.get(serial)
        task, used = tasks.get(serial), lists_used.get(serial)
        frame, page = frames.get(serial), paid.get(endpoint['sequence'])
        require(serial not in linked and serial not in extra_geometry and serial not in extra_material
                and leases.get(serial) == endpoint and g and m and task and used and page and frame
                and frame['sync'] == endpoint['sync'] == page['sync']
                and frame['generation'] == endpoint['generation'] == page['generation']
                and not any(g[k] for k in ('published', 'levels', 'shared', 'bytes'))
                and not any(m[k] for k in ('published', 'stored', 'bytes', 'full'))
                and g['borrowed'] == task['hits'] and m['reused'] == used['hits']
                and m['borrowed'] == used['values'], f'Invalid endpoint ownership {serial}')
    supplements = bool(extra_geometry or extra_material)
    if supplements:
        sources = leases.keys() - views.keys() - endpoints.keys()
        require(sources == extra_geometry.keys() == extra_material.keys()
                and sources <= tasks.keys() <= leases.keys() and sources <= lists_used.keys() <= leases.keys(),
                'Missing or orphaned source supplement')
        for serial in sources:
            lease = leases[serial]
            page, frame = paid[lease['sequence']], frames.get(serial)
            g, m = geometry.get(serial), material.get(serial)
            task, used = tasks[serial], lists_used[serial]
            require(frame and frame['mode'] == 'worker' and not frame['errors']
                    and frame['producer'] != frame['consumer']
                    and frame['sync'] == lease['sync'] == page['sync']
                    and 0 < frame.get('generation', 0) == lease['generation'] == page['generation'],
                    f'Unverified supplement lease {serial}')
            require(g and m and g['bytes'] == extra_geometry[serial]['bytes']
                    and m['bytes'] == extra_material[serial]['bytes']
                    and not m['full'] and serial in inputs and not inputs[serial]['capacity']
                    and task['distinct'] <= min(task['hits'], page['geometry'], g['published'])
                    and task['hits'] <= g['shared'] and used['hits'] <= min(page['lists'], m['published'])
                    and used['hits'] <= used['values'] <= min(page['values'], m['stored'], 256 * used['hits']),
                    f'Invalid supplement accounting {serial}')
            if not g['bytes']:
                require(0 < g['published'] == task['distinct'] and not g['levels'] and not g['misses']
                        and g['shared'] == task['hits'], f'Unbacked geometry page {serial}')
            if not m['bytes']:
                require(0 < m['published'] == used['hits'] and m['stored'] == used['values']
                        and used['hits'] <= inputs[serial]['unique'] and used['values'] <= inputs[serial]['values']
                        and not m['reused'], f'Unbacked material page {serial}')
    for table, extra in ((geometry, extra_geometry), (material, extra_material)):
        for serial, row in table.items():
            consumer = serial in views or serial in endpoints
            require(not row['allocation'] and (bool(row['bytes']) == (not consumer) or serial in extra)
                    and (not row['borrowed'] or consumer), f'Invalid page owner {serial}')
    meshes = lists = values = submitted = 0
    for serial, view in views.items():
        source = view['source']
        first, second = frames.get(source), frames.get(serial)
        require(first and second and serial == source + 1 and first['sync'] == second['sync'] == view['sync']
                and 0 < first['generation'] == second['generation'] and source not in views
                and not view['errors'], f'Invalid asset source {serial}')
        a, b = geometry.get(source), geometry.get(serial)
        m, n = material.get(source), material.get(serial)
        draw, replay = bindings.get(source), bindings.get(serial)
        require(a and b and m and n and draw and replay and 0 < a['published'] <= a['shared']
                and not a['borrowed'] and not b['shared'] and not b['published'] and not b['levels']
                and 0 < draw['shared'] == draw['submitted'] and replay['submitted'] and replay['shared']
                and 0 < m['published'] <= m['stored'] and not m['borrowed'] and not m['reused']
                and not n['published'] and not n['stored'] and n['reused'] <= n['borrowed']
                and bool(n['reused']) == bool(n['borrowed']), f'Incomplete asset receipts {serial}')
        meshes += b['borrowed']
        lists += n['reused']
        values += n['borrowed']
        submitted += replay['submitted']
    require(meshes and lists and submitted, 'No verified translated resource use')
    stats = dict(views=len(views), meshes=meshes, lists=lists, values=values, submitted=submitted)
    if supplements:
        stats.update(paid_sources=len(extra_geometry),
                     geometry_allocations=sum(bool(r['bytes']) for r in extra_geometry.values()),
                     material_allocations=sum(bool(r['bytes']) for r in extra_material.values()),
                     geometry_bytes=sum(r['bytes'] for r in extra_geometry.values()),
                     material_bytes=sum(r['bytes'] for r in extra_material.values()))
    return stats


def offscreen_view_coverage(log):
    """Audit the worker's translated submissions without granting presentation credit."""
    from analyze_frame_overlap import BORROWED, FRAME, PRESENT, STORAGE, TICK
    from analyze_scene_reuse import fields
    from analyze_view_snapshot import VIEW

    dependency = re.compile(r'Fork offscreen view sync=(\d+) source=(\d+) serial=(\d+) generation=(\d+) fence=1')
    mapped = re.compile(r'Fork mapped draws sync=(\d+) serial=(\d+) expected=(\d+) submitted=(\d+)')
    receipt = re.compile(r'Fork mapped view sync=(\d+) source=(\d+) serial=(\d+) expected=(\d+) submitted=(\d+) moved=(\d+)')
    templates = re.compile(r'Fork view templates sync=(\d+) source=(\d+) serial=(\d+) candidates=(\d+) '
                           r'unmatched=(\d+) rejected=(\d+) capacity=(\d+) recorded=(\d+)')
    resolution = re.compile(r'Fork mapped resolve sync=(\d+) source=(\d+) serial=(\d+) recorded=(\d+) exact=(\d+) fallback=(\d+)')
    attempts, resolved = {}, {}
    frames, presents, storage, borrowed, views = {}, {}, {}, {}, {}
    fences, draws, receipts, samples, ticks = {}, {}, {}, {}, {}
    records = (
        ('Fork replay ', FRAME, frames, 'serial'), ('Fork present ', PRESENT, presents, 'id'),
        ('Fork frame storage ', STORAGE, storage, 'serial'), ('Fork borrowed geometry ', BORROWED, borrowed, 'serial'),
        ('Fork view snapshot ', VIEW, views, 'serial'), ('Fork offscreen view ', dependency, fences, 'serial'),
        ('Fork mapped draws ', mapped, draws, 'serial'), ('Fork mapped view ', receipt, receipts, 'serial'),
        ('Fork view templates ', templates, attempts, 'serial'),
        ('Fork mapped resolve ', resolution, resolved, 'serial'),
        ('Fork resample ', RESAMPLE, samples, 'serial'),
    )
    previous, last = {}, None
    for line in log.splitlines():
        if match := TICK.fullmatch(line):
            sync, a, b = map(int, match.groups())
            require(0 < a <= b, f'Invalid tick interval {line}')
            ticks.setdefault(sync, []).append((a, b))
            continue
        for prefix, pattern, table, key in records:
            if not line.startswith(prefix):
                continue
            require(pattern.fullmatch(line), f'Malformed offscreen trace {line}')
            row = fields(line)
            require(row[key] not in table, f'Duplicate offscreen trace {line}')
            if table is frames:
                previous[row[key]], last = last, row[key]
            table[row[key]] = row
            break

    occluded = 141953144
    require(fences.keys() == {s for s, v in views.items() if frames.get(v['source'], {}).get('status') == occluded},
            'Missing or unexpected offscreen view fence')
    require(resolved.keys() == receipts.keys() <= views.keys() == borrowed.keys(),
            'Unmatched mapped resolution, view or borrowed geometry')
    total = moved = inside = 0
    require(attempts.keys() <= views.keys()
            and {serial for serial, row in attempts.items() if row['recorded']} == receipts.keys(),
            'Missing or unmatched mapped view receipt')
    for serial in fences.keys() | attempts.keys():
        view = views[serial]
        source, sync, pid = view['source'], view['sync'], view['present_id']
        first, second = frames.get(source), frames.get(serial)
        require(first and second and 0 < source == serial - 1 == previous[serial]
                and source not in storage and source not in views
                and source not in samples and serial not in samples and pid > 1 and not view['errors']
                and first['status'] in (0, occluded) and second['status'] == view['status'] in (0, occluded)
                and 0 < first.get('generation', 0) == second.get('generation')
                and first['producer'] == second['producer'] != second['consumer'] == first['consumer']
                and first['producer'] and first['consumer'], f'Invalid view dependency {serial}')
        for frame, display in ((first, pid - 1), (second, pid)):
            present = presents.get(display)
            require(present and frame.get('present_id') == display and frame['mode'] == 'worker'
                    and frame['sync'] == present['sync'] == sync and frame['status'] == present['status']
                    and not frame['errors'] and 0 < frame['draws'] <= frame['commands']
                    and 0 < frame['queued'] <= frame['start'] <= frame['first_draw'] <= frame['last_draw']
                    <= frame['end'] <= present['at'] and frame['inside'] <= frame['draws']
                    and bool(frame['sample']) == bool(frame['inside'])
                    and (not frame['sample'] or frame['first_draw'] <= frame['sample'] <= frame['last_draw']),
                    f'Invalid worker timeline {display}')
        arena, geometry = storage.get(serial), borrowed.get(serial)
        require(arena and geometry and geometry['source'] == source and presents[pid - 1]['at'] <= second['queued']
                and arena['own'] == second['bytes'] > 0 and arena['pinned'] == first['bytes'] > 0
                and all(geometry[key] == view[key] for key in ('uploads', 'bytes', 'quads'))
                and view['uploads'] <= second['commands'] and bool(view['uploads']) == bool(geometry['unique'])
                and geometry['unique'] <= first['bytes'] - first.get('optional', 0)
                and geometry['unique'] <= view['bytes'] <= min(0xffffffff, view['uploads'] * geometry['unique'])
                and view['quads'] <= min(second.get('quads', 0), view['uploads'] * first.get('quads', 0))
                and 96 * view['quads'] <= view['bytes'], f'Invalid borrowed geometry {serial}')
        require(view['inside'] <= view['points'] <= min(view['moved'], 2048)
                and view['moved'] <= view['poses'] <= view['meshes'] <= second.get('meshes', 0) <= second['draws']
                and view['poses'] <= second.get('worlds', 0) and bool(view['inside']) == bool(view['first']),
                f'Invalid translated mesh coverage {serial}')
        if view['inside']:
            stamp, sample = view['first'], second['sample']
            intervals = ticks.get((sync + 1) & 0xffffffff, ())
            require(second['first_draw'] <= stamp <= second['last_draw']
                    and sum(a < stamp < b and a < sample < b for a, b in intervals) == 1,
                    f'Unmatched translated draw on next tick {serial}')
        # Only admitted mapped poses produce a receipt. Several poses can use one source draw.
        attempt = attempts.get(serial)
        if attempt:
            require(attempt['sync'] == sync and attempt['source'] == source
                    and attempt['candidates'] == sum(attempt[k] for k in ('unmatched', 'rejected', 'capacity', 'recorded'))
                    and 0 < attempt['candidates'] <= second['meshes'], f'Incomplete translated template accounting {serial}')
        result = receipts.get(serial)
        if result:
            original = draws.get(source)
            proof = resolved[serial]
            require(proof['source'] == source and proof['sync'] == sync and not proof['fallback']
                    and proof['recorded'] == attempt['recorded'] == proof['exact'] == result['submitted'],
                    f'Incomplete worker reconstruction {serial}')
            require(original and original['sync'] == result['sync'] == sync and result['source'] == source
                    and 0 < original['expected'] == original['submitted'] <= first['draws']
                    and 0 < attempt['recorded'] == result['expected'] == result['submitted'] <= view['poses']
                    and result['moved'] <= min(result['submitted'], view['moved']),
                    f'Invalid mapped view receipt {serial}')
        if serial in fences:
            fence = fences[serial]
            require(fence['source'] == source and fence['generation'] == first['generation'] and fence['sync'] == sync,
                    f'Wrong fenced view {serial}')
            inside += bool(view['inside'])
            if result:
                total += result['submitted']
                moved += result['moved']
    if any(frame['status'] == occluded for frame in frames.values()):
        require(fences and moved, 'No mapped object motion in offscreen views')
    return dict(views=len(fences), mapped=total, moved=moved, overlapping_packets=inside)


def scene_reuse_coverage(log):
    """Join independent resample records to the exact stock replay and region traces."""
    from analyze_frame_overlap import FRAME, PRESENT, REGION

    def fields(line):
        return dict(token.split('=', 1) for token in line.split()[2:])

    presents, regions, replays, samples = {}, {}, {}, {}
    for line in log.splitlines():
        if line.startswith('Fork resample'):
            match = RESAMPLE.fullmatch(line)
            require(match, f'Malformed resample record {line}')
            sync, source, serial, pid, worlds, quads, status, errors = map(int, match.groups())
            require(0 < source < serial and serial not in samples and not status and not errors,
                    f'Invalid resample record {line}')
            samples[serial] = (sync, source, pid, worlds, quads)
        elif match := FRAME.fullmatch(line):
            serial = int(match[2])
            require(serial not in replays, f'Duplicate replay serial={serial}')
            replays[serial] = fields(line)
        elif match := PRESENT.fullmatch(line):
            pid = int(match[1])
            require(pid not in presents, f'Duplicate Present id={pid}')
            presents[pid] = fields(line)
        elif match := REGION.fullmatch(line):
            pid, tiles, changed, area = map(int, match.groups())
            require(pid not in regions and tiles <= 12 and tiles <= changed <= area
                    and area > 0 and tiles * ((area + 11999) // 12000) <= changed,
                    f'Invalid region record {line}')
            regions[pid] = tiles

    moving = visible = world_count = quad_count = 0
    example = None
    for serial, (sync, source, pid, worlds, quads) in samples.items():
        first, second = replays.get(source), replays.get(serial)
        require(first and second and source not in samples and pid > 1,
                f'Missing original or second replay for resample serial={serial}')
        require(int(first.get('generation', 0)) and
                all(first[k] == second.get(k) for k in ('generation', 'producer', 'consumer')),
                f'Changed generation or owner for resample serial={serial}')
        for replay, frame_id in ((first, pid - 1), (second, pid)):
            present = presents.get(frame_id)
            require(present and int(present['sync']) == sync and not int(present['status'])
                    and int(replay['sync']) == sync and replay['mode'] == 'worker'
                    and not int(replay['status']) and not int(replay['errors'])
                    and 0 < int(replay['producer']) != int(replay['consumer']) > 0
                    and int(replay.get('present_id', 0)) == frame_id,
                    f'Unmatched worker replay for resample serial={serial} Present id={frame_id}')
        require(int(presents[pid - 1]['at']) < int(presents[pid]['at']),
                f'Non-increasing resample Present times serial={serial}')
        require(worlds <= int(second.get('worlds', 0)) and quads <= int(second.get('quads', 0)),
                f'Retimed geometry exceeds second replay coverage serial={serial}')
        if worlds or quads:
            moving += 1
            world_count += worlds
            quad_count += quads
            if regions.get(pid, 0) >= 2:
                visible += 1
                if example is None:
                    example = dict(sync=sync, source=source, serial=serial, generation=int(first['generation']),
                                   present_ids=[pid - 1, pid], worlds=worlds, quads=quads, tiles=regions[pid])
    require(visible, f'No visible retimed second sample among {len(samples)} resamples ({moving} retimed)')
    return dict(samples=len(samples), retimed=moving, visible=visible,
                worlds=world_count, quads=quad_count, example=example)


def camera_contact(play):
    """Require sustained activity in the fixture target before untethering."""
    # Camera-only displacement is removed in motion_check::History. Ignore
    # every timing and overlap field when deciding when to send this input.
    rows = re.findall(r'^Fork object motion id=(\d+) tracked=(\d+) moved=(\d+) nearby=(\d+) lost=\d+$',
                      play[-512 * 1024:], re.M)[-24:]
    if len(rows) != 24:
        return False
    return all(int(b[0]) == int(a[0]) + 1 for a, b in zip(rows, rows[1:])) and sum(
        int(tracked) >= 4 and 0 < int(nearby) <= int(moved) for _, tracked, moved, nearby in rows) >= 12


def dxvk_failed(report, driver_log):
    return ('Vulkan unavailable' in report or 'Fork replay failure' in report or 'Fork vk failure ' in report
            or 'reason=gpu_drain' in report or 'reason=gpu_fence' in report
            or (driver_log.exists() and 'VK_ERROR_DEVICE_LOST' in driver_log.read_text(errors='replace')))


def verify_dxvk_replay(report, driver, *, campaign=False, galactic=False, campaign_cycle=False,
                       tactical_slot=False, fleet=False):
    """Verify the actual private device and require a single owner across the run."""
    require(sum(map(bool, (campaign, galactic, campaign_cycle, tactical_slot, fleet))) <= 1,
            'Select one Vulkan replay mode')
    lines = report.splitlines()
    target = 'Scene target: 1280x720 viewport=1280x720'
    if fleet:
        # Check the actual backbuffer as well as the device request.
        # All scene diagnostics must agree with the measured resolution.
        fidelity = [line for line in lines if line.startswith('Fidelity backbuffer:')]
        require(len(fidelity) == 1 and fidelity[0].startswith('Fidelity backbuffer: requested=4 actual=4 ')
                and sum(line.startswith('Development D3D CreateDevice:') for line in lines) == 1
                and all(line == target for line in lines if line.startswith('Scene target:')),
                'Unverified fleet backbuffer or scene dimensions')
    require('Graphics backend: Vulkan (DXVK)' in report and 'Vulkan unavailable' not in report
            and 'Graphics backend: Direct3D 9' not in report and target in lines
            and 'Vulkan: Found vkGetInstanceProcAddr' in driver and 'VK_FORMAT_' in driver
            and not any(x in driver for x in ('unhandled opcode:', 'err:', 'VK_ERROR_DEVICE_LOST')),
            'Unverified Vulkan swapchain, unexpected fallback or driver error')
    flags = re.findall(r'^Development D3D CreateDevice: status=0x00000000 .*? flags=0x([0-9a-fA-F]+) '
                       rf'window=\S+ size=1280x720 windowed=1 .*? multisample={4 if fleet else 0} ', report, re.M)
    devices = [line for line in lines if line.startswith('Fork frame device ')]
    require(len(flags) == len(devices) == 1 and int(flags[0], 16) & 0x804 == 0x804,
            'Missing multithreaded private windowed device')
    device = re.fullmatch(r'Fork frame device backend=dxvk owner=([1-9]\d*) worker=1 attached=1 mesh_worker=0',
                          devices[0])
    owners = re.findall(r'^Fork retirement .*? owner=(\d+)$', report, re.M)
    require(device and owners and set(owners) == {device[1]}, 'Unexpected DXVK device or retirement owner')
    require('Fork vk failure ' not in report, 'Vulkan presentation failure')

    from analyze_frame_overlap import FRAME, PRESENT
    # Engine IDs are process-wide. DXVK numbers frames per window context, so
    # only the presenter/frame pair can link an acquire to its async result.
    enqueue = re.compile(r'Fork vk enqueue id=([1-9][0-9]*) presenter=([1-9][0-9]*) frame=([1-9][0-9]*) status=0')
    result = re.compile(r'Fork vk result presenter=([1-9][0-9]*) frame=([1-9][0-9]*) status=0')
    acquired, presented, gameplay = {}, {}, {}
    offers, results, seen = set(), set(), set()
    # A completed drain separates the old mode's final replay from the next
    # generation. Async queue results can still arrive across either boundary.
    withdrawal = campaign or campaign_cycle
    boundary = 'Fork generation reason=battle_load phase=after ' if withdrawal else 'Skirmish battle ready:'
    if fleet:
        boundary = 'Fork campaign begin:'
    phase = 1 if galactic or tactical_slot else 0
    replay_phases = set()
    for line in lines:
        if line.startswith(boundary):
            if fleet:
                require(line.startswith('Fork campaign begin: name=CAMPAIGN_INSTANTACTION_EMPIREOFTHEHAND;'),
                        'Unexpected DXVK fleet campaign')
            require(phase == 0, 'Ambiguous DXVK gameplay boundary')
            phase = 1
        elif withdrawal and line.startswith('Fork generation reason=mode_pop phase=after '):
            require(phase == 1, 'Unmatched Vulkan campaign mode pop')
            phase = 2
        elif 'Fork vk' in line:
            if match := enqueue.fullmatch(line):
                pid, presenter, frame = match.groups()
                key = presenter, frame
                # The acquire record precedes EmitCs. A result already seen
                # for this pair cannot belong to this submission.
                require(pid not in acquired and key not in offers and key not in results,
                        f'Duplicate or stale Vulkan acquire {line}')
                acquired[pid] = key
                offers.add(key)
            else:
                match = result.fullmatch(line)
                require(match and match.groups() not in results, f'Invalid or duplicate Vulkan result {line}')
                results.add(match.groups())
        elif line.startswith('Fork replay'):
            row = FRAME.fullmatch(line)
            require(row and row[3] == 'worker' and row[15] == device[1] and row[16] != row[15]
                    and int(row[16]) and row[22] and int(row[22]) and row[22] not in seen,
                    f'Invalid DXVK worker or repeated replay ID {line}')
            seen.add(row[22])
            if campaign:
                require(phase == 1, 'Vulkan replay outside tactical generation')
            if campaign_cycle or phase:
                require(row[13] == row[14] == '0', f'Unsuccessful DXVK replay {line}')
                gameplay[row[22]] = row[1]
                replay_phases.add(phase)
        elif line.startswith('Fork present '):
            row = PRESENT.fullmatch(line)
            require(row and row[1] not in presented, f'Invalid or duplicate DXVK presentation {line}')
            presented[row[1]] = row[2], row[3]

    require(gameplay and (not withdrawal or phase == 2), 'Missing DXVK battle or mode exit')
    if campaign_cycle:
        require(replay_phases == {0, 1, 2}, 'Missing Vulkan replay before, during or after the campaign battle')
    # The queue can lag the final replay. Count only exact gameplay matches,
    # even if other swapchains or non-replayed frames also reported results.
    for pid, sync in gameplay.items():
        require(presented.get(pid) == (sync, '0') and pid in acquired,
                f'Missing matching DXVK presentation or acquire for replay {pid}')
        require(acquired[pid] in results, f'Missing Vulkan queue result for replay {pid} at {acquired[pid]}')
    matched = {acquired[pid] for pid in gameplay}
    return dict(replays=len(gameplay), acquired=len(matched), queued=len(matched & results))


def station_evidence(play, loops):
    # No changes to gameplay or the close/timeout policy. Observe the original
    # stock production event and successful progress beyond the faulting tick.
    before, marker, after = loops.partition('produced ES_LEVEL_TWO_STARBASE_UPGRADE at SKIRMISH_EMPIRE_STAR_BASE_1.')
    if not marker:
        return None
    earlier = re.findall(r'mode=space frame=\d+ sync=(\d+)', before)
    later = re.search(r'mode=space frame=\d+ sync=(\d+)', after)
    if not earlier or not later:
        return None
    ticks = set(map(int, re.findall(r'^Fork tick interval sync=(\d+) ', play, re.M)))
    for match in re.finditer(r'^Fork space victory query sync=(\d+) kind=22 player=(\d+) '
                             r'candidates=(\d+) survivors=(\d+) passed=([01])$', play, re.M):
        sync, player, candidates, survivors, passed = map(int, match.groups())
        if (int(earlier[-1]) < sync <= int(later[1]) + 3 and survivors <= candidates
                and all(t in ticks for t in range(sync, sync + 91))):
            return dict(sync=sync, through=sync + 90, player=player, candidates=candidates,
                        survivors=survivors, passed=passed)
    return None


def skirmish_header(data):
    """Read only the native TO recorder's local Geonosis header and event ticks."""
    def chunks(blob, fmt):
        offset = 0
        while offset < len(blob):
            size = struct.calcsize(fmt)
            require(len(blob) - offset >= size, 'Short recording header')
            tag, length = struct.unpack_from(fmt, blob, offset)
            offset += size
            end = offset + (length & 0x7fffffff)
            require(end <= len(blob), 'Short recording chunk')
            yield tag, blob[offset:end]
            offset = end

    outer = list(chunks(data, '<II'))
    require(len(outer) == 1 and outer[0][0] == 0, 'Unexpected recording')
    parts = list(chunks(outer[0][1], '<II'))
    require([tag for tag, _ in parts] == [0x32, 0x33, 0x34, 0x35], 'Unexpected recording chunks')
    fields = list(chunks(parts[0][1], '<BB'))
    require([tag for tag, _ in fields] == [100, 101, 116, 117, 118] +
            ([102, 103, 104, 105, 106, 107, 108, 109, 119, 110, 111, 112, 113, 114, 115] * 2)
            and fields[0][1] == b'.\\Data\\Art\\Maps\\_MP_SPACE_GEONOSIS.TED\0'
            and [len(value) for _, value in fields[1:5]] == [4, 1, 4, 36], 'Expected stock Geonosis pair')
    seed = int.from_bytes(fields[3][1], 'little')
    ticks = parts[3][1]
    require(len(ticks) >= 4 and len(ticks) == 4 + 4 * int.from_bytes(ticks[:4], 'little'), 'Bad event list')
    return seed, fields[:1] + fields[2:], [v for v, in struct.iter_unpack('<I', ticks[4:])]


def recorded_skirmish(folder):
    files = list((folder / 'EngineFork/FoC/writes').rglob('corruption/temp.rec'))
    require(len(files) == 1 and files[0].resolve().is_relative_to(folder.resolve())
            and files[0].stat().st_size <= 1048576, 'Expected one private recording')
    return skirmish_header(files[0].read_bytes())


def battle(exe, build, digest, mod, kind, *, bounty=False, vulkan=True, dxvk_replay=False, overlay=None, fixed_step=False, rigid_frames=False, particle_stream=None, aim=None, effect_frames=False, type_index=None, draw_clock=False, threat_terms=None, laser_frames=None, follow_combat=False, camera_frames=False, bindings=False, projection=None, catch_up=False, rays=None, authored_mips=None, draw_carry=False, pose_bank=None, frame_replay=None, scene_reuse=False, release_camera=False, verify_visibility=False, transparent_pass=None, wait_for_contact=False, rigid_runs=False, offscreen_worlds=False, offscreen_views=False, share_assets=False, independent_registers=False, tick_assets=False, station_upgrade=False, body_frames=False, match_skirmish=None, shadow_frames=None):
    if body_frames:
        require(independent_registers and dxvk_replay and tick_assets and share_assets and rigid_runs,
                'Body frames require independent registers, DXVK replay, paid shared assets and rigid runs')
    require(not wait_for_contact or release_camera, 'Contact check requires camera release')
    require(not offscreen_views or (offscreen_worlds and release_camera),
            'Offscreen views require offscreen worlds and camera release')
    if offscreen_worlds:
        require(rigid_runs and verify_visibility, 'Offscreen verification requires rigid runs and visibility checks')
    if verify_visibility:
        require(scene_reuse, 'Visibility verification requires the snapshot path')
    if release_camera:
        require(camera_frames and follow_combat and scene_reuse and rigid_frames,
                'Camera release requires translated stock camera and scene reuse')
    if dxvk_replay:
        require(vulkan and scene_reuse and verify_visibility and frame_replay == 'worker',
                'DXVK replay requires a verified stock worker scene')
    if scene_reuse:
        require(frame_replay == 'worker' and fixed_step and draw_clock and (not vulkan or dxvk_replay)
                and mod == 'base' and kind == 'space' and not overlay and not bounty,
                'Scene reuse requires worker replay in scheduled fixed-step stock space combat')
    case = "space" if kind == "space" else "battle"
    label = f"{mod}-{kind}" + ("-bounty" if bounty else "")
    if overlay:
        label += "-starting-units"
    folder = Path(tempfile.mkdtemp(dir=build, prefix=f"check-{label}-"))
    root = folder / "EngineFork/FoC"
    root.mkdir(parents=True)
    log = folder / "fight.log"
    print(label, folder, flush=True)
    (folder / "package.txt").write_text(f"{digest}\n{label}\n")
    settings = f"Enabled=1\nVerboseLogging=1\nVulkan={int(vulkan)}\n"
    if dxvk_replay:
        settings += "ExplicitMSAA=1\nSamples=0\n"
    (root / "enhancements.ini").write_text(settings)
    driver_log = root / 'StarWarsG_vulkan.log'
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND="1", EAW_FORK_MOUSE_INPUT="1",
               EAW_FORK_MENU_INPUT=case, EAW_FORK_COMBAT="1", EAW_FORK_CAPTURE_FRAME="600")
    if shadow_frames:
        require(shadow_frames in ('verify', 'worker') and independent_registers and scene_reuse
                and verify_visibility and tick_assets and camera_frames, 'Need translated, verified stock space')
        env['EAW_FORK_SHADOW_FRAMES'] = shadow_frames
    if match_skirmish is not None:
        require(scene_reuse and follow_combat and re.fullmatch(r'[a-z0-9_]{8}', match_skirmish),
                'Expected a private stock space fixture suffix')
        donor = build / ('check-base-space-' + match_skirmish)
        require(donor.resolve().parent == build.resolve(), 'Recording outside build tree')
        seed, header, donor_ticks = recorded_skirmish(donor)
        env['EAW_FORK_SKIRMISH_SEED'] = str(seed)
        print('Live skirmish seed', seed, 'donor', match_skirmish, 'event ticks', donor_ticks, flush=True)
    if authored_mips:
        env['EAW_FORK_AUTHORED_MIPS'] = authored_mips
    if rays:
        env['EAW_FORK_RAYS'] = rays
    if pose_bank:
        env['EAW_FORK_POSE_BANK'] = pose_bank
    if projection:
        env['EAW_FORK_PROJECTION'] = projection
    if bindings:
        env['EAW_FORK_BINDINGS'] = bindings
    if camera_frames:
        require(follow_combat and rigid_frames, 'Use the moving tactical camera fixture')
        env['EAW_FORK_CAMERA_FRAMES'] = '1'
    if follow_combat:
        env.update(EAW_FORK_FOLLOW_COMBAT="1", EAW_FORK_POPULATION="1", EAW_FORK_SCALE_TIMING="1")
    if laser_frames:
        require(rigid_frames, "Laser geometry requires rigid frames")
        env['EAW_FORK_LASER_FRAMES'] = laser_frames
    if effect_frames:
        require(rigid_frames, "Effect frames require rigid frames")
        env["EAW_FORK_EFFECT_FRAMES"] = "1"
    if threat_terms:
        env['EAW_FORK_THREAT_TERMS'] = threat_terms
    if type_index:
        env['EAW_FORK_TYPE_INDEX'] = type_index
    if draw_carry:
        require(draw_clock, 'Carry needs scheduled draws')
        env['EAW_FORK_DRAW_CARRY'] = '1'
    if catch_up:
        require(draw_clock, 'Recovery needs scheduled draws')
        env['EAW_FORK_CATCH_UP'] = '1'
    if draw_clock:
        require(fixed_step and kind == 'space', 'Draw clock requires fixed step space')
        env['EAW_FORK_DRAW_CLOCK'] = '1'
    if aim:
        env['EAW_FORK_AIM'] = aim
    if particle_stream:
        env.update(EAW_FORK_PARTICLE_STREAM=particle_stream, EAW_FORK_SCALE_TIMING="1")
    if rigid_frames:
        require(fixed_step, "Rigid frames require a fixed-step clock")
        env.update(EAW_FORK_RIGID_FRAMES="1", EAW_FORK_WORKERS="4", EAW_FORK_FRAME_METRICS="regions")
    if frame_replay:
        require(frame_replay in ('inline', 'worker') and (not vulkan or dxvk_replay)
                and kind == 'space' and fixed_step and draw_clock,
                'Frame replay requires scheduled fixed-step space combat')
        if dxvk_replay:
            env['EAW_FORK_DXVK_REPLAY'] = '1'
        env['EAW_FORK_FRAME_REPLAY'] = frame_replay
        env.setdefault('EAW_FORK_FRAME_METRICS', '1')
    if scene_reuse:
        env.update(EAW_FORK_SCENE_REUSE='1', EAW_FORK_FRAME_METRICS='regions')
        if share_assets:
            env['EAW_FORK_SHARE_ASSETS'] = '1'
            if tick_assets:
                env['EAW_FORK_TICK_ASSETS'] = '1'
                env['EAW_FORK_DUE_STEP'] = '1'
            if independent_registers:
                env['EAW_FORK_INDEPENDENT_REGISTERS'] = '1'
                if body_frames:
                    env['EAW_FORK_BODY_FRAMES'] = '1'
        if offscreen_worlds:
            env['EAW_FORK_OFFSCREEN_WORLDS'] = '1'
            if offscreen_views:
                env['EAW_FORK_OFFSCREEN_VIEWS'] = '1'
        if rigid_runs:
            env['EAW_FORK_RIGID_RUNS'] = '1'
        if transparent_pass:
            env['EAW_FORK_TRANSPARENT_PASS'] = transparent_pass
        if verify_visibility:
            env['EAW_FORK_TICK_CULL'] = 'verify'
            env['EAW_FORK_MESH_LIFETIME'] = '1'
    if fixed_step:
        env.update(EAW_FORK_FIXED_STEP="1", EAW_FORK_SCALE_TIMING="1")
    command = [exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"]
    if overlay:
        command.append("MODPATH=" + overlay + "\\")
    if mod in MODS:
        command.append("STEAMMOD=" + MODS[mod])
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    ordered = deployed = moved = accelerated = passed = False
    released_at = None
    report = ""
    hits = []
    start_move = 0
    with log.open("wb") as out:
        proc = subprocess.Popen(command, cwd=exe.parent, env=env, startupinfo=info,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=out, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 195
            while proc.poll() is None and time.monotonic() < deadline:
                time.sleep(.4)
                report = log.read_text(errors="replace")
                if "UNRESOLVED" in report or "probe failed" in report:
                    break
                if dxvk_replay and dxvk_failed(report, driver_log):
                    break
                # The menu itself simulates combat. Discard all pre-skirmish events.
                _, ready, play = report.partition("Skirmish battle ready:")
                if not ready:
                    continue
                verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
                players = {"base": 7, "rr": 15, "tr": 9}[mod]
                require(f" players={players} human=0 ai=1" in play.splitlines()[0], "Wrong skirmish roster")
                loops = verbose.rpartition("[battle] EventReturned")[2]
                frames = re.findall(rf"mode={kind} frame=(\d+)", loops)
                if not frames or int(frames[-1]) < (360 if rigid_frames else 90):
                    continue
                frame = int(frames[-1])
                # Frame replay is admitted only in normal-speed local space.
                if not accelerated and not follow_combat and not frame_replay:
                    click(proc, report, 168 if mod in MODS else 46, 510)
                    accelerated = True
                if mod in MODS and kind == "space" and not ordered and frame >= 450 and "Combat units selected" not in play:
                    for point in ((633, 411), (365, 629), (715, 365), (365, 629)):
                        click(proc, report, *point)
                    ordered = True
                if ordered and not deployed and re.search(r"GameScoring -- (?!Easy AI ).* produced .* at ", loops):
                    deploy_first_ship(proc, report)
                    deployed = True
                if not moved and "Combat units selected" in play:
                    if mod in MODS:
                        target = (82, 553) if kind == "space" else (157, 648)
                    else:
                        target = (156, 561) if kind == "space" else (142, 678)
                    if match_skirmish is None:
                        move(proc, report, *target)
                    elif 'Fork matched input step=4 ' not in play:
                        continue
                    if follow_combat:
                        # Read the active profile's own tether binding.
                        # Keep normal speed throughout combat.
                        match = re.search(r'Fork combat camera binding=(\d+)', play)
                        require(match, 'No native tether binding')
                        key = int(match[1])
                        if match_skirmish is None:
                            win, window = fixture_window(proc, report)
                            require(win.PostMessageW(window, 0x100, key, 1), 'Camera key down failed')
                            time.sleep(.1)
                            require(win.PostMessageW(window, 0x101, key, 0xc0000001), 'Camera key up failed')
                    moved = True
                    start_move = frame
                if mod in MODS and moved and start_move and frame >= start_move + 450:
                    move(proc, report, *target)
                    start_move = 0
                hits = [hit for hit in IMPACT.findall(play) if hit[1] != hit[2]]
                kills = sum(float(before) > 0 >= float(after) for *_, before, after in hits)
                if release_camera and moved and hits and released_at is None and frame >= int(hits[0][0]) + 360:
                    if match_skirmish is not None and frame < 1680:
                        continue
                    if wait_for_contact and not camera_contact(play):
                        continue
                    # Use the same profile binding to untether while combat is visible.
                    # Sample at least twelve seconds of combat on each side of the toggle.
                    win, window = fixture_window(proc, report)
                    require(win.PostMessageW(window, 0x100, key, 1), 'Untether key down failed')
                    time.sleep(.1)
                    require(win.PostMessageW(window, 0x101, key, 0xc0000001), 'Untether key up failed')
                    released_at = frame
                    print('Released combat camera at', frame, flush=True)
                if release_camera and (released_at is None or frame < released_at + 360):
                    continue
                if station_upgrade:
                    if not station_evidence(play, loops):
                        continue
                # Wait past the floating label's lifetime, including on a fast simulation.
                awards = re.search(r"\[bounty\] .*credits=[1-9]\d* .*label=1", loops)
                settled = awards and len(re.findall(r"mode=space frame=\d+", loops[awards.end():])) >= 3
                if ((len(hits) >= 20 or kills >= 5) and frame >= int(hits[0][0]) + 240
                        and (not bounty or (kills and settled))):
                    passed = True
                    break
                if frame > 12500:
                    break
            if proc.poll() is None and "UNRESOLVED" not in report and "probe failed" not in report:
                close_fixture(proc, report)
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
    require(proc.returncode == 0 and all(s in report for s in ("Steam enabled=1", "phase=ShutdownReturned",
            "background=1", "Skirmish battle ready:")) and "UNRESOLVED" not in report
            and "[exit] result=0 steam=1" in verbose and "missing=0" in verbose
            and not any(s in verbose for s in ("[guard]", "[crash]", "sync_error=1")), log)
    gameplay = report.partition("Skirmish battle ready:")[2]
    if match_skirmish is not None:
        actual, recorded, ticks = recorded_skirmish(folder)
        require(actual == seed and header == recorded and
                re.findall(r'Fork live skirmish seed=(\d+)', report) == [str(seed)], 'Live skirmish seed or roster mismatch')
        posted = re.findall(r'Fork matched input step=(\d+) sync=(\d+)', gameplay)
        require(posted == [(str(i), str(v)) for i, v in enumerate((360, 366, 374, 380, 383))]
                and len(ticks) == 2 and ticks == donor_ticks and 99 <= ticks[0] <= 103 and 372 <= ticks[1] <= 376,
                f'Unexpected scheduled orders {posted}, actual event ticks {ticks}')
        print('Verified live seed, map, options and roster. Event ticks', ticks, 'same as donor', ticks == donor_ticks, flush=True)
    if station_upgrade:
        proof = station_evidence(gameplay, verbose.rpartition('[battle] EventReturned')[2])
        require(proof, f'No verified station upgrade and subsequent victory query in {log}')
        print('Station replacement', proof, flush=True)
    if dxvk_replay:
        print('Vulkan gameplay presentations', verify_dxvk_replay(report, driver_log.read_text(errors='replace')),
              flush=True)
    if frame_replay:
        from analyze_frame_overlap import accepted, analyze
        require('Fork replay failure' not in report and not re.search(r'Fork fallback sync=\d+ reason=gpu_(?:fence|drain)', report),
                f'Invalid replay lifecycle in {log}')
        retirement = [tuple(map(int, row)) for row in re.findall(
            r'Fork retirement generation=\d+ submitted=(\d+) reclaimed=(\d+) cancelled=(\d+) peak=(\d+) unresolved=(\d+) owner=\d+', report)]
        require(retirement and all(total == retired and not cancelled and 1 <= peak <= 3 and not unresolved
                                   for total, retired, cancelled, peak, unresolved in retirement)
                and 'Fork graphics shutdown: registered=0 device_refs=0' in report, f'Unverified frame retirement in {log}')
        print('Retirement', retirement, flush=True)
        if share_assets:
            from tick_assets import gameplay_assets
            assets = gameplay_assets(report) if tick_assets else gameplay
            print('Translated assets', asset_coverage(assets), flush=True)
        if tick_assets:
            from tick_assets import batches, coverage
            print('Paid assets', coverage(assets), flush=True)
            if shadow_frames:
                from endpoint_assets import coverage as endpoint_coverage
                endpoint = endpoint_coverage(assets)
                print('Fresh endpoint assets', endpoint, flush=True)
                require(endpoint['phase_presented'], 'Missing fresh endpoint phase overlap')
                require(endpoint['rebound_presented'], 'Missing post-retirement endpoint overlap')
            print('Indexed tasks', batches(gameplay, check_dense=independent_registers), flush=True)
            if independent_registers:
                from tick_assets import opaque_coverage, register_coverage
                print('Opaque worker groups', opaque_coverage(gameplay), flush=True)
                print('Shader CPU replay', register_coverage(gameplay), flush=True)
                from phase_blocks import validate as validate_blocks, validate_programs, validate_slots, validate_order
                print('Opaque phase blocks', validate_blocks(gameplay), flush=True)
                print('Opaque section order', validate_order(gameplay), flush=True)
                if body_frames:
                    from body_frames import validate as validate_body
                    print('Resampled frame bodies', validate_body(gameplay), flush=True)
                if verify_visibility:
                    from camera_orders import validate as validate_camera
                    print('Worker camera orders', validate_camera(gameplay), flush=True)
                if shadow_frames:
                    from shadow_orders import validate as validate_shadow
                    print('Worker shadow orders', validate_shadow(gameplay, verify=shadow_frames == 'verify'), flush=True)
                    from tick_shadow_orders import validate as validate_primary
                    print('Primary shadow orders', validate_primary(gameplay, verify=shadow_frames == 'verify'), flush=True)
                print('Translated phase programs', validate_programs(gameplay), flush=True)
                print('Translated mesh slots', validate_slots(gameplay, require_projected=True, require_layouts=True), flush=True)
                from shader_channels import validate, validate_packed
                print('Variable shader layouts', validate(gameplay), flush=True)
                print('Packed alternate layouts', validate_packed(gameplay), flush=True)
                print('Projected view CPU replay', projected_coverage(gameplay, check_states=True), flush=True)
        if independent_registers:
            print('Independent packed registers', independent_coverage(gameplay), flush=True)
        if offscreen_views:
            print('Offscreen translated CPU replay', offscreen_view_coverage(gameplay), flush=True)
        if offscreen_worlds:
            print('Offscreen CPU replay', offscreen_coverage(gameplay), flush=True)
        if rigid_runs:
            runs = [tuple(map(int, row)) for row in re.findall(
                r'^Fork rigid runs serial=(\d+) groups=(\d+) tasks=(\d+) recorded=(\d+) inherited=(\d+) cut=(\d+)$',
                gameplay, re.M)]
            completed = set(map(int, re.findall(
                r'^Fork replay sync=\d+ serial=(\d+) mode=worker .*? status=0 errors=0 ', gameplay, re.M)))
            observed = [row for row in runs if row[0] in completed]
            registers = [tuple(map(int, row)) for row in re.findall(
                r'^Fork object registers sync=\d+ serial=(\d+) compiled=(\d+) draws=(\d+)$', gameplay, re.M)]
            grouped = {row[0] for row in observed}
            programs = [tuple(map(int, row)) for row in re.findall(
                r'^Fork rigid programs serial=(\d+) maps=(\d+) pairs=\d+ compatible=\d+ distinct=\d+ inherited=\d+ '
                r'invalid=\d+ state=\d+ registers=\d+ mismatch=(\d+) compact=(\d+) bytes=(\d+)$', gameplay, re.M)]
            mapped = [tuple(map(int, row)) for row in re.findall(
                r'^Fork mapped draws sync=\d+ serial=(\d+) expected=(\d+) submitted=(\d+)$', gameplay, re.M)]
            planned = {}
            for serial, maps, mismatch, compact, size in programs:
                require(not mismatch and (not compact or (maps and size >= 144*compact)),
                        f'Unverified rigid program for serial {serial} in {log}')
                if compact:
                    planned[serial] = planned.get(serial, 0) + compact
            require(planned and len(mapped) == len(planned)
                    and all(expected == submitted for _, expected, submitted in mapped)
                    and planned == {serial: expected for serial, expected, _ in mapped},
                    f'Missing or incomplete mapped draw in {log}')
            compacted = sum(draws for serial, _, draws in mapped if serial in grouped)
            print('Mapped draws submitted/presented', sum(planned.values()), compacted, flush=True)
            require(compacted, f'No successful presentation of mapped draws in {log}')
            materialized = sum(draws for serial, _, draws in registers if serial in grouped)
            require(materialized and all(compiled == draws for _, compiled, draws in registers),
                    f'Incomplete object registers or no successful presentation in {log}')
            print('Complete object uploads on presented worker frames', materialized, flush=True)
            require(any(row[4] for row in observed)
                    and all(groups > 0 and tasks >= 2*groups and tasks == recorded
                            and inherited <= tasks-groups and not cut
                            for _, groups, tasks, recorded, inherited, cut in runs),
                    f'Incomplete rigid runs in {log}')
            print('Rigid runs on completed worker frames', len(observed),
                  'groups/tasks/recorded/inherited/cuts', [sum(col) for col in list(zip(*observed))[1:]], flush=True)
        if transparent_pass:
            print('Transparent passes', transparent_coverage(gameplay, transparent_pass), flush=True)
            if (independent_registers and frame_replay == 'worker' and match_skirmish
                    and shadow_frames == 'verify' and not body_frames):
                from overlay_frames import validate as validate_overlay
                print('Worker overlay', validate_overlay(gameplay), flush=True)
        if verify_visibility:
            checked = re.findall(r'Fork visibility sync=(\d+) source=0 serial=(\d+) tree=([01]) entries=(\d+) '
                                 r'visible=(\d+) worker=(\d+) start=(\d+) end=(\d+) checked=1', gameplay)
            require(checked and 'Fork visibility mismatch' not in report, f'No verified tick visibility in {log}')
            consumed = {(int(a), int(b)): (int(c), int(d)) for a, b, c, d in re.findall(
                r'Fork replay sync=(\d+) serial=(\d+) mode=worker .*? queued=(\d+) .*? producer=(\d+)', gameplay)}
            for sync, serial, tree, entries, visible, worker, start, end in checked:
                queued, producer = consumed.get((int(sync), int(serial)), (0, 0))
                require(0 < int(start) <= int(end) <= queued and 0 < int(worker) != producer and
                        int(visible) <= int(entries), f'Unmatched visibility work on serial {serial}')
            require(any(row[2] == '0' and int(row[3]) > 1 and int(row[4]) for row in checked),
                    f'No visible entries on the populated tick tree in {log}')
            require(re.search(r'Fork visibility sync=\d+ source=0 serial=\d+ tree=0 entries=\d+ '
                              r'visible=[1-9]\d* .*? checked=1 .*? endpoint=1\b', gameplay),
                    f'No populated tick endpoint independent of GPU replay offers in {log}')
            if camera_frames:
                require(re.search(r'Fork visibility sync=\d+ source=0 serial=\d+ tree=0 entries=\d+ '
                                  r'visible=[1-9]\d* worker=\d+ start=\d+ end=\d+ checked=1 '
                                  r'reused=[1-9]\d* branches=\d+ updated=\d+ moved=1\b', gameplay),
                        f'No verified entry reuse with changed camera planes in {log}')
            print('Verified tick visibility', len(checked), 'trees', sum(int(row[4]) for row in checked),
                  'visible entries', flush=True)
            from analyze_pose_commands import verify as verify_commands
            receipts = verify_commands(gameplay)
            print('Fresh pose commands', receipts, flush=True)
            require(receipts['materialized'] and receipts['certified'], f'No graphics-built source registers in {log}')
            require(receipts['checked_packets'], f'No concurrent tick-derived endpoint on a verified list in {log}')
        replay_stats = analyze(gameplay, frame_replay)
        print('Frame replay', replay_stats, flush=True)
        require(accepted(replay_stats) and replay_stats['exact_matches'] == replay_stats['presented'],
                f'Replay validation failed in {log}')
        if scene_reuse:
            print('Scene reuse', scene_reuse_coverage(gameplay), flush=True)
            if release_camera:
                from analyze_view_snapshot import analyze as view_audit
                from analyze_scene_reuse import analyze as reuse_audit
                views, reused = view_audit(gameplay), reuse_audit(gameplay)
                print('Translated views', {k: v for k, v in views.items() if k != 'examples'}, flush=True)
                require(views['visible_inside'] and views['witnessed'],
                        f'No translated overlapping draw with its own local motion observation in {log}')
                require(reused['mesh_inside_visible_nearby'], f'No visible reused mesh overlap in {log}')
    if authored_mips:
        print('Authored mips', mip_coverage(report, authored_mips))
    if rays:
        from analyze_battle_frames import ray_summary
        coverage = ray_summary(gameplay)
        require(coverage['queries'], f'No projectile collision queries in {log}')
        if rays in ('grid', 'grid-verify'):
            from analyze_battle_frames import occupancy_summary
            print('Projectile field', occupancy_summary(gameplay, rays == 'grid-verify'))
        if rays in ('verify', 'grid-verify'):
            require(coverage['packed'] == coverage['verified'], 'Unverified collision candidates')
        print('Projectile collision', coverage)
    if pose_bank:
        print('Pose sampling', pose_coverage(gameplay, pose_bank))
    if projection == 'verify':
        require('Fork projection pd=0 verified=' in report, f'No verified hierarchy projections in {log}')
    if threat_terms and threat_terms != '1':
        threat_coverage(gameplay, threat_terms)
    if type_index:
        index_coverage(gameplay, type_index)
    if draw_carry:
        require(re.search(r'Fork draw clock sync=\d+ cap=\d+ rest=\d+ carry=1', gameplay), 'No carried draws')
    if draw_clock:
        require('Fork draw clock sync=' in gameplay, f'No scheduled draws in {log}')
    if follow_combat:
        require('Fork population sync=' in gameplay, 'No tactical population samples')
    if camera_frames:
        from analyze_battle_frames import paired_camera_views, pose_motion
        views = paired_camera_views(gameplay)
        print('Paired camera views', views, flush=True)
        require(views['translated'] and not views['missing'] and not views['inconsistent'],
                f'Unpaired or inconsistent tactical camera in {log}')
        evidence = pose_motion(gameplay)
        print('Camera and pose motion', evidence, flush=True)
        require(not evidence['mixed_views'], f'Inconsistent camera motion between scene passes in {log}')
        require(evidence['moving_extras'] and evidence['moving_multi_tile'],
                f'No repeated-sync scene motion in {log}')
    if laser_frames:
        lasers = laser_coverage(gameplay, laser_frames)
        if follow_combat:
            require(lasers['prepared'], f'No worker projectile geometry consumed in {log}')
    if effect_frames:
        play = report.partition("Skirmish battle ready:")[2]
        rows = re.findall(r"Fork effect history sync=\d+ draws=(\d+) matched=(\d+) changed=(\d+)", play)
        if frame_replay:
            require(rows and replay_stats['interpolated_quads'], f"No consumer effect motion in {log}")
        else:
            require(rows and sum(int(row[2]) for row in rows), f"No effect history used in {log}")
        print("Effect draws, matches and changes", list(map(sum, zip(*(map(int, row) for row in rows)))), flush=True)
    if particle_stream:
        play = report.partition("Skirmish battle ready:")[2]
        batches = [tuple(map(int, row)) for row in re.findall(
            r"Fork particle stream sync=\d+ batches=(\d+) survivors=(\d+) retired=(\d+) checked=(\d+)", play)]
        require(batches and sum(row[1] for row in batches), f"No particle stream work in {log}")
        if particle_stream == "verify":
            require(all(row[0] == row[3] for row in batches), f"Unchecked stream batches in {log}")
        print("Particle batches, survivors, retirements, checked", list(map(sum, zip(*batches))), flush=True)
    if rigid_frames:
        play = report.partition("Skirmish battle ready:")[2]
        counts = [(int(n), int(owner)) for n, owner in
                  re.findall(r"Fork rigid sync=\d+ .*? used=(\d+) .*? owner=(\d+)", play)]
        workers = sum(n - owner for n, owner in counts)
        require(workers > 0, f"No worker pose results consumed in {log}")
        print("Worker pose draws", workers, "scenes", len(counts), flush=True)
    if fixed_step:
        kind_id = 2 if kind == "space" else 1
        rates = re.findall(rf"Fork fixed step sync=\d+ hz=(\d+) credit=\d+ mode={kind_id}\b",
                           report.partition("Skirmish battle ready:")[2])
        require(rates, f"Scheduler did not engage in {kind}")
        print("Fixed clock rates", sorted(set(map(int, rates))), flush=True)
    require(passed, f"Insufficient combat evidence in {log} ({len(hits)} hits)")
    print("PASS", label, frame, len(hits), "hits", kills, "kills", sorted({hit[3] for hit in hits}), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("--mods", nargs="+", choices=MODS, default=[])
    parser.add_argument("--d3d9", action="store_true")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    with tempfile.TemporaryDirectory(dir=build, prefix="combat-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        for mod in ["base", *args.mods]:
            for kind in ("space", "land"):
                if mod == "rr" and kind == "land":
                    with starting_units(exe, args.game) as overlay:
                        battle(exe, build, digest, mod, kind, vulkan=not args.d3d9, overlay=overlay)
                else:
                    battle(exe, build, digest, mod, kind, vulkan=not args.d3d9)
            if mod == "base":
                with bounty_fleet(exe.parent / "Data"):
                    battle(exe, build, digest, mod, "space", bounty=True, vulkan=not args.d3d9)
    print("Combat checks passed", digest)


if __name__ == "__main__":
    main()
