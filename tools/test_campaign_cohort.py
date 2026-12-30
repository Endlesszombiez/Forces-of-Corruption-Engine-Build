"""Verify a native galactic save through a real fleet, in two private processes."""
import argparse
from pathlib import Path
import re
import tempfile

import test_rebuild_checkpoint as t
from campaign_continuation import campaign_snapshot, slot
from test_vulkan import require


def sample(text, phase, units):
    summary = re.findall(rf'^Fork campaign cohort: phase={phase} fleet=(\d+) planet=(\d+) owner=(\d+) members=(\d+)$',
                         text, re.M)
    require(len(summary) == 1, f'Expected one {phase} fleet')
    group, home, owner, count = map(int, summary[0])
    require(0 < count <= 125 and len(units) == count + 2 and units[-2][0] == group and units[-1][0] == home,
            'Wrong fleet observation')
    parents = [group] * count + [home, 0x3fffff]
    expected = []
    for (identity, kind, planet, player), parent in zip(units, parents):
        require(player == owner and planet == home and identity < 0x3fffff and kind, 'Wrong home or owner')
        expected.append(f'id={identity} alive=1 type={kind} owner={owner} planet={home} parent={parent}')
    actual = re.findall(rf'^Fork postbattle roster: phase={phase} (.*)$', text, re.M)
    links = re.findall(rf'^Fork postbattle fleet: phase={phase} (.*)$', text, re.M)
    require(actual == expected and links == [
        f'unit={u[0]} fleet={group} owner={owner} orbit={home} registered=1 linked=1' for u in units[:-2]],
        f'{phase} fleet hierarchy differs')
    require(text.count(f'Fork postbattle queues: phase={phase} space=0 land=0 active=-1\n') == 1, 'Pending conflicts')
    return summary[0]


def merged(text, units, frame):
    """Tie every saved ship to the observed groups on either side of the native order."""
    group, home, owner = units[-2][0], units[-1][0], units[-1][3]
    ships = [u[0] for u in units[:-2]]
    require(len(ships) >= 2 and ships == sorted(set(ships)), 'Expected distinct merged members')
    def rows(pattern):
        return [tuple(map(int, row)) for row in re.findall('^Fork ' + pattern + '$', text, re.M)]

    start = rows(r'fleet merge start: planet=(\d+) from=(\d+) into=(\d+)')
    require(len(start) == 1 and start[0][0] == home and start[0][2] == group, 'Wrong merge target')
    source = start[0][1]
    before = rows(r'pre-merge ship: id=(\d+) fleet=(\d+) planet=(\d+) owner=(\d+)')
    require(source != group and {r[1] for r in before} == {source, group}
            and sorted(r[0] for r in before) == ships and all(r[2:] == (home, owner) for r in before),
            'Pre-merge ships changed')
    orders = rows(r'fleet slot order: action=(\d+) planet=(\d+) fleet=(\d+) unit=(\d+) slot=(\d+) update=(\d+)')
    done = rows(r'fleet merge complete: planet=(\d+) from=(\d+) into=(\d+) members=(\d+) update=(\d+)')
    settled = rows(r'cohort merge settled: from=(\d+) into=(\d+) members=(\d+) frame=(\d+) retired=1')
    require(len(orders) == len(done) == len(settled) == 1
            and orders[0][:-1] == (3, home, group, source, 0)
            and done[0][:-1] == (home, source, group, len(ships)) and done[0][-1] > orders[0][-1]
            and settled[0][:-1] == (source, group, len(ships)) and 0 < settled[0][-1] <= frame
            and rows(r'merged ship: id=(\d+) fleet=(\d+) planet=(\d+) owner=(\d+)')
            == [(ship, group, home, owner) for ship in ships], 'Missing or inconsistent native merge')


def verify(writer, reader, *, merge=False):
    root, copy = [p / 'EngineFork/FoC' for p in (writer, reader)]
    sha = slot(root, 'ForkPostbattle')
    require(slot(copy, 'ForkPostbattle') == sha, 'Imported game changed')
    saved, loaded = [(p / 'campaign.log').read_text(errors='replace') for p in (writer, reader)]
    count = re.findall(r'^Fork campaign cohort: phase=saved .* members=(\d+)$', saved, re.M)
    require(len(count) == 1 and 1 <= int(count[0]) <= 125, 'Invalid number of fleet members')
    state = campaign_snapshot(root, 'save-probe-state.bin', int(count[0]) + 2)
    frame, credits, units = state
    require(state == campaign_snapshot(copy, 'save-probe-state.bin', len(units)), 'Imported observation changed')
    cohort = sample(saved, 'saved', units)
    if merge:
        merged(saved, units, frame)
    require(cohort == sample(loaded, 'loaded', units) == sample(loaded, 'resumed', units), 'Different fleet')
    events = [r'load dialog opened: rows=\d+ row=\d+ title=ForkPostbattle title_match=1 ',
              r'save load returned: result=1$',
              rf'load state restored: saved_frame={frame} restored_frame=(\d+) credits={re.escape(f"{credits:.2f}")} units={len(units)}$',
              r'post-load controls complete: options_roundtrip=1 planet_click=1 planet=(\d+) ',
              r'postbattle reload complete: fresh=1 frame=(\d+) planet=(\d+) ']
    hits = [list(re.finditer('^Fork ' + e, loaded, re.M)) for e in events]
    require(all(len(rows) == 1 for rows in hits) and all(a[0].end() <= b[0].start() for a, b in zip(hits, hits[1:])),
            'Missing or unordered load and control checks')
    start, click, end = [row[0] for row in hits[2:]]
    require(frame <= int(start[1]) <= frame + 5 and click[1] == end[2] and int(end[1]) >= int(start[1]) + 180,
            'Restored time or map selection mismatch')
    print('Verified', sha, 'frames', frame, start[1], end[1], 'credits', credits,
          'fleet/planet/owner/count', cohort, flush=True)


def compatibility(game, previous, current, options, *, merge=False):
    """Use native writers on both builds. Check every reader on disposable copies."""
    require(previous[1] != current[1], 'Identical builds cannot demonstrate rollback')
    def stage(package, donor=None, *, merged_source=False):
        t.idle()
        with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
            exe = t.stage_install(game, Path(private), *package)
            profile = t.campaign(exe, package[1], donor, merge=merge and not donor and package == current, **options)
        require((profile / 'package.txt').read_text().strip() == package[1], 'Unexpected package')
        if donor:
            verify(donor, profile, merge=merged_source)
        return profile

    old = stage(previous)
    new = stage(current)
    for direction, package, donor in [('upgrade', current, old), ('roundtrip', current, new),
                                      ('rollback', previous, new)]:
        print(direction, donor.name, 'on', package[1], flush=True)
        stage(package, donor, merged_source=merge and donor == new)
    t.idle()
    require(t.archive() == current, 'Build changed during campaign runs')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('campaign')
    parser.add_argument('--mod', choices=tuple(t.MODS))
    parser.add_argument('--merge', action='store_true', help='Merge two stock Origin fleets on the candidate writer')
    parser.add_argument('--previous', help='Compare a retained cohort-capable build in both directions')
    args = parser.parse_args()
    t.idle()
    package = t.archive()
    options = dict(fixed_step=True, cohort=args.campaign, mod=args.mod)
    if args.merge:
        require(not args.mod and args.campaign == 'SANDBOX_ORIGIN_EMPIRE', 'Expected stock Origin')
    if args.previous:
        compatibility(args.game, t.retained(args.previous), package, options, merge=args.merge)
        return
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], merge=args.merge, **options)
        reader = t.campaign(exe, package[1], writer, **options)
        verify(writer, reader, merge=args.merge)


if __name__ == '__main__':
    main()
