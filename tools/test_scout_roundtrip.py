"""Run a private Equal Footing scout battle and reload the returned galaxy."""
import argparse
import math
from pathlib import Path
import re
import struct
import tempfile

import scout_generations
import test_rebuild_checkpoint as t
from campaign_continuation import slot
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
        if identity != units[-1][0] and alive:
            require(planet < 0x3fffff and parent < 0x3fffff, 'Missing survivor links')
            one(report, f'postbattle fleet: phase={name} unit={identity} fleet={parent} owner={owner} '
                        f'orbit={planet} registered=1 linked=1$')
    return int(control[3]), int(control[4]), rows


def verify(writer, reader, action):
    report, fresh = [(path / 'campaign.log').read_text(errors='replace') for path in (writer, reader)]
    source, kind, owner, target, absent = verify_journey(report, action)
    root, copy = [path / 'EngineFork/FoC' for path in (writer, reader)]
    sha = slot(root, 'ForkPostbattle')
    require(sha == slot(copy, 'ForkPostbattle'), 'Original slot changed')
    data = (root / 'save-probe-state.bin').read_bytes()
    require(data == (copy / 'save-probe-state.bin').read_bytes() and len(data) == 48, 'Invalid probe record')
    magic, frame, credits, count = struct.unpack_from('<IIfI', data)
    units = list(struct.iter_unpack('<IIIi', data[16:]))
    require(magic == 0x46534e31 and frame and count == 2 and math.isfinite(credits), 'Invalid snapshot')
    require(units[0][0] == source and units[1][0] == units[1][2] == target and units[1][1] > 0, 'Wrong IDs')
    if absent:
        require(units[0][1:] == (0, 0x3fffff, -1), 'Absent source persisted')
    else:
        require(units[0][1] == kind and units[0][3] == owner, 'Survivor mismatch')
    saved = phase(report, 'saved', units)
    loaded = phase(fresh, 'loaded', units)
    resumed = phase(fresh, 'resumed', units)
    restored = one(fresh, rf'load state restored: saved_frame={frame} restored_frame=(\d+) credits=([\d.]+) units=2$')
    finished = one(fresh, r'postbattle reload complete: fresh=1 frame=(\d+) planet=(\d+) update=(\d+)$')
    require(saved[0] == loaded[0] == resumed[0] and saved[2] == loaded[2] == resumed[2], 'Control or links changed')
    require(frame == saved[1] and int(restored[1]) == loaded[1] and 0 <= loaded[1] - frame <= 5
            and int(finished[1]) == resumed[1] >= loaded[1] + 180 and restored.end() < finished.start()
            and abs(float(restored[2]) - credits) <= .005, 'Frame or balance mismatch')
    print('Verified campaign', units, 'frames', frame, loaded[1], resumed[1], 'controller', saved[0],
          'credits', credits, 'sha256', sha, flush=True)
    print('Graphics', scout_generations.verify(report), flush=True)
    print('Movie uploads', scout_generations.uploads(report), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--action', choices=('idle', 'withdraw'), default='withdraw')
    args = parser.parse_args()
    t.idle()
    package = t.archive()
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], fixed_step=True, scout=args.action)
        reader = t.campaign(exe, package[1], writer, fixed_step=True, scout=args.action)
        verify(writer, reader, args.action)


if __name__ == '__main__':
    main()
