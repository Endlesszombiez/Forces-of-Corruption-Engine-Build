"""Cross-load a stock mid-battle scout save in private installations."""
import argparse
import re
from pathlib import Path
import tempfile

import test_rebuild_checkpoint as t
from scout_tactical import verify_spatial
from test_vulkan import require


def signature(profile):
    root = profile / 'EngineFork/FoC'
    paths = (profile / 'package.txt', profile / 'campaign.log', root / 'save-probe-state.bin',
             root / 'userdata/Save/ForkTacticalProbe.PetroglyphFoC64Save')
    require(profile.parent == t.BUILD and all(path.resolve() == path for path in paths), profile)
    return tuple(map(t.digest, paths))


def run(game, package, source=None, *, snapshots=False):
    t.idle()
    before = signature(source) if source else None
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='tactical-install-') as private:
        exe = t.stage_install(game, Path(private), *package)
        print('Tactical package', package[1], flush=True)
        profile = t.campaign(exe, package[1], source, fixed_step=True, scout='tactical', snapshot_scene=snapshots)
        require(t.digest(exe) == package[1], 'Changed staged executable')
    t.idle()
    if source:
        require(before == signature(source), 'Changed tactical donor')
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--previous', required=True, help='Verified retained package for upgrade and rollback')
    parser.add_argument('--snapshot-reader', metavar='SUFFIX', help='Only restore a retained tactical writer on Vulkan')
    parser.add_argument('--save-sha256', help='Required native save digest for --snapshot-reader')
    parser.add_argument('--snapshot-cycle', action='store_true',
                        help='Write during stock worker combat, then cold-load on this and the previous build')
    args = parser.parse_args()
    if args.snapshot_cycle and args.snapshot_reader is not None:
        parser.error('Select one tactical run')
    if (args.snapshot_reader is None) != (args.save_sha256 is None):
        parser.error('Supply both --snapshot-reader and --save-sha256')
    t.idle()
    current, old = t.archive(), t.retained(args.previous)
    require(old[1] != current[1], 'Cross-load requires different builds')
    if args.snapshot_reader is not None:
        require(re.fullmatch(r'[a-z0-9_]{8}', args.snapshot_reader), 'Invalid private writer suffix')
        donor = t.BUILD / ('check-campaign-write-' + args.snapshot_reader)
        require(signature(donor)[-1] == args.save_sha256 and (donor / 'package.txt').read_text().strip() == old[1],
                'Unexpected tactical donor')
        run(args.game, current, donor, snapshots=True)
        require(current == t.archive() and old == t.retained(args.previous), 'Package changed during restore')
        return
    if args.snapshot_cycle:
        writer = run(args.game, current, snapshots=True)
        print('Tactical save', writer.name, signature(writer)[-1], flush=True)
        run(args.game, current, writer, snapshots=True)
        run(args.game, old, writer, snapshots=True)
        require(current == t.archive() and old == t.retained(args.previous), 'Package changed during cycle')
        return
    writer = run(args.game, current)
    verify_spatial(run(args.game, current, writer))
    run(args.game, old, writer)
    previous = run(args.game, old)
    verify_spatial(run(args.game, current, previous))
    require(current == t.archive() and old == t.retained(args.previous), 'Package changed during run')


if __name__ == '__main__':
    main()
