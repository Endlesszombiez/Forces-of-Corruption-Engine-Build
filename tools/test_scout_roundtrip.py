"""Run a private Equal Footing scout battle and reload the returned galaxy."""
import argparse
from pathlib import Path
import re
import tempfile

import scout_generations
import test_rebuild_checkpoint as t
from campaign_continuation import campaign_snapshot, slot
from test_vulkan import require


def one(report, pattern):
    matches = list(re.finditer('^Fork ' + pattern, report, re.M))
    require(len(matches) == 1, f'Expected one {pattern}, observed {len(matches)}')
    return matches[0]


def verify_journey(report, action):
    one(report, 'plan category mask: plan=HIDESURPRISEUNITS index=0 mask=10$')
    route = one(report, r'scout route: fleet=(\d+) ship=(\d+) owner=(\d+) origin=(\d+) destination=(\d+) '
                        r'defender=(\d+) own=1 hostile=1 path=2 valid=1 ')
    fleet, source, owner, origin, target, defender = map(int, route.groups())
    require(owner != defender and origin != target, 'Invalid campaign opponents or route')
    path = f'fleet={fleet} origin={origin} destination={target} '
    baseline = one(report, rf'retreat campaign cohort record: stage=baseline id={source} registered=1 same_object=1 '
                           rf'type=(\d+) expected_type=\1 owner={owner} expected_owner={owner} ')
    roster = one(report, rf'scout tactical roster: frame=(\d+) source={source} count=([1-9]\d*)$')
    team = one(report, rf'scout tactical: frame={roster[1]} source={source} role=team id=(\d+) parent=4194303 local={owner} ')
    members = re.findall(rf'^Fork scout tactical: frame={roster[1]} source={source} role=member id=(\d+) '
                         rf'parent={team[1]} local={owner} type=TIE_SCOUT ', report, re.M)
    require(len(members) == len(set(members)) == int(roster[2]), 'Scout deployment mismatch')
    battle = one(report, rf'space tactical complete: planet={target} native_mode=SpaceMode '
                         r'updates=(\d+) renders=(\d+) advanced_frames=(\d+) windowed=1 native_loop=1 ')
    cleanup = one(report, rf'battle cleanup: kind=2 winner=(\d+) loser=(\d+) planet={target}$')
    require(min(map(int, battle.groups())) >= 120 and set(map(int, cleanup.groups())) == {owner, defender},
            'Short battle or wrong opponents')
    result = one(report, rf'scout return: planet={target} elapsed=(\d+) count=1 absent=([01]) update=')
    require(int(result[1]) >= 180 and 'Fork space auto resolve' not in report, 'Unexpected result path')
    if action == 'withdraw':
        require(not int(result[2]) and int(cleanup[2]) == owner, 'Expected a surviving withdrawing squadron')
        one(report, 'space retreat widget: actual_hit=1 ')
        one(report, f'space retreat event accepted: player={owner} native_owner_match=1 ')
        one(report, rf'space retreat native complete: player={owner} state=3 live_retreat_members=[1-9]\d* '
                    'coordinator_match=1 completion_returned=1 cleanup_returned=1')
        require(re.search(rf'Fork retreat tactical source record: id=\d+ source={source} owner={owner} '
                          r'flags=\w+ tracked=1 native_parent_found=1 campaign_source_found=1 parent_matches_campaign=1',
                          report), 'Retreat lost original campaign source')
    else:
        require('Fork space retreat input' not in report, 'Unexpected retreat input')
    events = [route, one(report, 'scout survey: home=CORELLIA goal=BOTHAWUI routes=1 '),
              one(report, 'fleet move request: ' + path), one(report, rf'fleet move queued: events_added=[1-9]\d* fleet={fleet} '),
              one(report, 'fleet departure verified: ' + path), one(report, 'fleet arrival verified: ' + path + 'units=1 '),
              baseline, one(report, f'space tactical begin input issued: planet={target} widget=565 native_picker=1 '),
              one(report, 'space tactical begin consumed: native_battle_load=1 kind=2 object_present=1'),
              one(report, f'space tactical observed: planet={target} native_mode=SpaceMode '), team, roster, battle,
              one(report, f'battle results: kind=2 winner={cleanup[1]} player={owner} victory={int(int(cleanup[1]) == owner)} forced=0'),
              one(report, 'space tactical returned to campaign: '), one(report, 'battle result ready: '),
              one(report, 'battle continue released: '), one(report, 'postbattle planet selected: '),
              result, one(report, 'save file verified: native_result=1 metadata_match=1 '), one(report, 'save dialog complete: ')]
    require(all(a.end() <= b.start() for a, b in zip(events, events[1:])), 'Unexpected campaign event order')
    before, after = [one(report, f'retreat campaign cohort record: stage={stage} id={source} ')
                     for stage in ('before_finish', 'after_finish')]
    require(battle.end() < before.start() < cleanup.start() < after.start() < result.start(),
            'Missing ordered native battle cleanup')
    return source, int(baseline[1]), owner, target, int(result[2])


def phase(report, name, units):
    one(report, f'postbattle queues: phase={name} space=0 land=0 active=-1$')
    control = one(report, rf'scout destination: phase={name} id=(\d+) owner=(-?\d+) controller=(-?\d+) frame=(\d+)$')
    require(int(control[1]) == units[-1][0] and int(control[2]) == units[-1][3], 'Planet identity changed')
    rows = re.findall(rf'^Fork postbattle roster: phase={name} id=(\d+) alive=(\d+) type=(\d+) owner=(-?\d+) '
                      r'planet=(\d+) parent=(\d+)$', report, re.M)
    require(len(rows) == len(units), f'Unexpected {name} roster')
    for row, (identity, kind, planet, owner) in zip(rows, units):
        obj, alive, crc, actual_owner, orbit, parent = map(int, row)
        require((obj, alive, crc, actual_owner, orbit) == (identity, int(bool(kind)), kind, owner, planet), row)
        if identity != units[0][0]:
            require(alive and identity == orbit and parent == 0x3fffff, 'Unexpected planet links')
        elif alive:
            require(planet < 0x3fffff and parent < 0x3fffff, 'Missing survivor links')
            one(report, f'postbattle fleet: phase={name} unit={identity} fleet={parent} owner={owner} '
                        f'orbit={planet} registered=1 linked=1$')
    return int(control[3]), int(control[4]), rows


def native_restore(root, title):
    logs = list((root / 'logs').glob('verbose-*.log'))
    require(len(logs) == 1, 'Expected one private reader log')
    data = logs[0].read_text(errors='replace')
    phases = re.findall(r'\[load\] (.*)', data)
    size = (root / 'userdata/Save' / (title + '.PetroglyphFoC64Save')).stat().st_size
    require(size and len(phases) == 5 and re.fullmatch(r'begin slot=\d+ dialog=1', phases[0])
            and phases[1:] == [f'snapshot validated bytes={size}', 'reference fixups begin',
                               'reference fixups complete', 'result=1'], f'Wrong native load sequence {phases}')


def save_set(profile):
    root = profile / 'EngineFork/FoC'
    suffix = '.PetroglyphFoC64Save'
    return {p.stem: slot(root, p.stem) for p in (root / 'userdata/Save').glob('*' + suffix)}


def postbattle_rollback(exe, digest, writer):
    # Open the original withdrawal slot before the retained reader sees
    # any save produced by the onward journey.
    t.idle()
    expected = save_set(writer)
    require(set(expected) == {'[AutoSave]', 'ForkPostbattle'}, 'Unexpected postbattle saves')
    reader = t.campaign(exe, digest, writer, fixed_step=True, scout='withdraw')
    verify(writer, reader, 'withdraw')
    require('Fork save file begin:' not in (reader / 'campaign.log').read_text(errors='replace')
            and save_set(writer) == expected == save_set(reader), 'Rollback modified the original saves')
    require(t.digest(exe) == digest and (reader / 'package.txt').read_text().strip() == digest,
            'Wrong postbattle reader')
    t.idle()


def verify(writer, reader, action):
    report, fresh = [(path / 'campaign.log').read_text(errors='replace') for path in (writer, reader)]
    source, kind, owner, target, absent = verify_journey(report, action)
    root, copy = [path / 'EngineFork/FoC' for path in (writer, reader)]
    sha = slot(root, 'ForkPostbattle')
    require(sha == slot(copy, 'ForkPostbattle'), 'Original slot changed')
    frame, credits, units = campaign_snapshot(root, 'save-probe-state.bin', 2)
    require((root / 'save-probe-state.bin').read_bytes() == (copy / 'save-probe-state.bin').read_bytes(),
            'Invalid probe record')
    require(units[0][0] == source and units[1][0] == units[1][2] == target and units[1][1] > 0, 'Wrong IDs')
    if absent:
        require(units[0][1:] == (0, 0x3fffff, -1), 'Absent source persisted')
    else:
        require(units[0][1] == kind and units[0][3] == owner, 'Survivor mismatch')
    native_restore(copy, 'ForkPostbattle')
    verify_restore(report, fresh, 'ForkPostbattle', frame, credits, units, sha)
    print('Graphics', scout_generations.verify(report), flush=True)
    print('Movie uploads', scout_generations.uploads(report), flush=True)


def verify_restore(report, fresh, title, frame, credits, units, sha):
    saved = phase(report, 'saved', units)
    loaded = phase(fresh, 'loaded', units)
    resumed = phase(fresh, 'resumed', units)
    restored = one(fresh, rf'load state restored: saved_frame={frame} restored_frame=(\d+) credits=([\d.]+) units={len(units)}$')
    finished = one(fresh, r'postbattle reload complete: fresh=1 frame=(\d+) planet=(\d+) update=(\d+)$')
    dialog = one(fresh, rf'load dialog opened: rows=\d+ row=\d+ title={title} title_match=1 ')
    native = one(fresh, 'save load returned: result=1$')
    click = one(fresh, rf'post-load controls complete: options_roundtrip=1 planet_click=1 planet={finished[2]} ')
    require(dialog.end() <= native.start() < restored.start() < click.start() < finished.start(),
            'Wrong load slot or missing post-load input')
    for name, start, end in (('loaded', native.end(), restored.start()), ('resumed', click.end(), finished.start())):
        evidence = list(re.finditer(rf'^Fork (?:scout destination|postbattle (?:queues|roster|fleet)): phase={name} ',
                                    fresh, re.M))
        require(evidence and all(start < row.start() < end for row in evidence), f'Misplaced {name} evidence')
    require(saved[0] == loaded[0] == resumed[0] and saved[2] == loaded[2] == resumed[2], 'Control or links changed')
    require(frame == saved[1] and int(restored[1]) == loaded[1] and 0 <= loaded[1] - frame <= 5
            and int(finished[1]) == resumed[1] >= loaded[1] + 180 and restored.end() < finished.start()
            and abs(float(restored[2]) - credits) <= .005, 'Frame or balance mismatch')
    print('Verified campaign', units, 'frames', frame, loaded[1], resumed[1], 'controller', saved[0],
          'credits', credits, 'sha256', sha, flush=True)
    return saved[0]


def verify_order(report, before, after):
    source, kind, origin, owner = before[0]
    target, planet_type, orbit, friendly = after[-1]
    require(after[0] == (source, kind, target, owner) and before[1] == after[1]
            and origin != target and 0 < target < 0x3fffff and planet_type and friendly == owner and orbit == target,
            'Order changed the survivor, battlefield or destination')
    resumed = one(report, r'postbattle reload complete: fresh=1 frame=(\d+) ')
    fleet = one(report, rf'postbattle fleet: phase=resumed unit={source} fleet=(\d+) owner={owner} '
                        rf'orbit={origin} registered=1 linked=1$')[1]
    path = f'origin={origin} destination={target} '
    route = one(report, rf'onward route: fleet={fleet} {path}owner={owner} roots=([1-9]\d*) update=\d+$')
    units = re.findall(r'^Fork onward orbital unit: id=(\d+) fleet=(\d+)$', report, re.M)
    require(len(units) == len({u for u, _ in units}) == int(route[1]) and (str(source), fleet) in units,
            'Restored scout missing from orbital group')
    request = one(report, rf'fleet drag request: fleet=\d+ {path}update=(\d+) ')
    queue = one(report, r'fleet drag queued: events_added=([1-9]\d*) update=(\d+)$')
    commands = re.findall(r'^Fork fleet drag command: type=(\d+) player=(\d+)$',
                          report[request.end():queue.start()], re.M)
    require(len(commands) == int(queue[1]) and all(int(p) == owner for _, p in commands)
            and ('5', str(owner)) in commands, 'Missing player movement event')
    departure = one(report, rf'fleet drag departure verified: {path}update=(\d+)$')
    # The native logger labels the UI drag start as queued_update. The actual
    # outgoing event update is reported separately by fleet drag queued.
    arrival = one(report, rf'fleet drag arrival verified: {path}units={route[1]} queued_update={request[1]} update=(\d+)$')
    member = one(report, rf'onward member: id={source} alive=1 type={kind} owner={owner} planet={target} parent=(\d+)$')
    docked = one(report, rf'onward arrived: fleet={fleet} {path}roots={route[1]} update={arrival[1]}$')
    writing = one(report, rf'arrival save started: destination={target} units=3 update=(\d+)$')
    checked = one(report, r'save file verified: native_result=1 metadata_match=1 bytes=\d+ path=.*\\ForkArrival\.PetroglyphFoC64Save$')
    events = [resumed, route, request, queue, departure, arrival, member, docked, writing,
              one(report, rf'postbattle fleet: phase=saved unit={source} fleet={member[1]} owner={owner} '
                          rf'orbit={target} registered=1 linked=1$'), checked, one(report, 'save dialog complete: ')]
    require(all(a.end() <= b.start() for a, b in zip(events, events[1:]))
            and int(request[1]) <= int(queue[2]) <= int(departure[1]) < int(arrival[1]) < int(writing[1]),
            'Out-of-order travel or save')
    return int(resumed[1])


def verify_arrival(writer, reader, final):
    roots = [p / 'EngineFork/FoC' for p in (writer, reader, final)]
    report, fresh = [(p / 'campaign.log').read_text(errors='replace') for p in (reader, final)]
    require(len({slot(root, 'ForkPostbattle') for root in roots}) == 1, 'Original save changed')
    sha = slot(roots[1], 'ForkArrival')
    require(sha == slot(roots[2], 'ForkArrival') != slot(roots[2], 'ForkPostbattle'), 'Arrival save changed')
    _, _, before = campaign_snapshot(roots[0], 'save-probe-state.bin', 2)
    frame, credits, units = campaign_snapshot(roots[1], 'arrival-probe-state.bin', 3)
    require((roots[1] / 'arrival-probe-state.bin').read_bytes() == (roots[2] / 'save-probe-state.bin').read_bytes(),
            'Imported arrival observation changed')
    require(frame > verify_order(report, before, units), 'Second save did not advance')
    native_restore(roots[2], 'ForkArrival')
    controller = verify_restore(report, fresh, 'ForkArrival', frame, credits, units, sha)
    require(controller == units[0][3], 'Wrong destination controller')
    require('Fork save file begin:' not in fresh, 'Unexpected write on last load')
    one(fresh, 'arrival reload complete: fresh=1 ')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--action', choices=('idle', 'withdraw'), default='withdraw')
    parser.add_argument('--continue-campaign', action='store_true',
                        help='Order the surviving scout to a friendly planet and reload the second save')
    workers = parser.add_mutually_exclusive_group()
    workers.add_argument('--campaign-cycle', action='store_true',
                         help='Use Vulkan workers across both mode transitions and both current save readers')
    workers.add_argument('--dxvk-replay', action='store_true',
                        help='Verify Vulkan queue results for the stock withdrawal, then load saves on D3D9')
    parser.add_argument('--snapshot-scene', action='store_true',
                        help='Verify paid snapshot consumption inside the stock tactical writer')
    parser.add_argument('--rollback', help='Restore both postbattle and arrival saves in this retained build')
    args = parser.parse_args()
    if args.snapshot_scene and not args.campaign_cycle:
        parser.error('--snapshot-scene requires --campaign-cycle')
    if args.campaign_cycle and not args.rollback:
        parser.error('--campaign-cycle requires a retained --rollback build')
    if (args.dxvk_replay or args.campaign_cycle or args.rollback) and not args.continue_campaign:
        parser.error('Vulkan withdrawal and rollback require --continue-campaign')
    if args.continue_campaign and args.action != 'withdraw':
        parser.error('Continuing requires a surviving scout after withdrawal')
    t.idle()
    package = t.archive()
    old = t.retained(args.rollback) if args.rollback else None
    require(old is None or old[1] != package[1], 'Identical executable cannot prove rollback')
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], fixed_step=True, scout=args.action,
                            dxvk_replay=args.dxvk_replay, campaign_cycle=args.campaign_cycle,
                            snapshot_scene=args.snapshot_scene)
        if args.continue_campaign:
            counts = scout_generations.dispatch((writer / 'campaign.log').read_text(errors='replace'))
            require(counts['modal', True] and counts['scheduled', True], 'Missing cinematic or ordinary worker frames')
            print('Frame dispatch', counts, flush=True)
        role = 'travel' if args.continue_campaign else args.action
        reader = t.campaign(exe, package[1], writer, fixed_step=True, scout=role,
                            galactic_replay=args.campaign_cycle)
        verify(writer, reader, args.action)
        if args.continue_campaign:
            final = t.campaign(exe, package[1], reader, fixed_step=True, scout='arrival',
                               galactic_replay=args.campaign_cycle)
            verify_arrival(writer, reader, final)
        require(t.digest(exe) == package[1], 'Changed staged package')
    if old:
        t.idle()
        with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rollback-install-') as private:
            exe = t.stage_install(args.game, Path(private), *old)
            print('Postbattle rollback', old[1], flush=True)
            postbattle_rollback(exe, old[1], writer)
            print('Arrival rollback', old[1], flush=True)
            rollback = t.campaign(exe, old[1], reader, fixed_step=True, scout='arrival')
            verify_arrival(writer, reader, rollback)
            require(t.digest(exe) == old[1], 'Changed rollback package')
    t.idle()
    require(t.archive() == package and (not old or t.retained(args.rollback) == old), 'Changed packages')
    # Run after all four fresh reads. A coverage miss cannot suppress a
    # rollback check and must still fail this probe.
    if args.snapshot_scene:
        print('Tactical snapshots', scout_generations.tactical_snapshots(
            (writer / 'campaign.log').read_text(errors='replace'), require_admission=True), flush=True)


if __name__ == '__main__':
    main()
