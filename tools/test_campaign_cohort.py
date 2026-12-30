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


def verify(writer, reader):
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


def compatibility(game, previous, current, options):
    """Use native writers on both builds. Check every reader on disposable copies."""
    require(previous[1] != current[1], 'Identical builds cannot demonstrate rollback')
    def stage(package, donor=None):
        t.idle()
        with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
            exe = t.stage_install(game, Path(private), *package)
            profile = t.campaign(exe, package[1], donor, **options)
        require((profile / 'package.txt').read_text().strip() == package[1], 'Unexpected package')
        if donor:
            verify(donor, profile)
        return profile

    old = stage(previous)
    new = stage(current)
    for direction, package, donor in [('upgrade', current, old), ('roundtrip', current, new),
                                      ('rollback', previous, new)]:
        print(direction, donor.name, 'on', package[1], flush=True)
        stage(package, donor)
    t.idle()
    require(t.archive() == current, 'Build changed during campaign runs')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('campaign')
    parser.add_argument('--mod', choices=tuple(t.MODS))
    parser.add_argument('--previous', help='Compare a retained cohort-capable build in both directions')
    args = parser.parse_args()
    t.idle()
    package = t.archive()
    options = dict(fixed_step=True, cohort=args.campaign, mod=args.mod)
    if args.previous:
        compatibility(args.game, t.retained(args.previous), package, options)
        return
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], **options)
        reader = t.campaign(exe, package[1], writer, **options)
        verify(writer, reader)


if __name__ == '__main__':
    main()
