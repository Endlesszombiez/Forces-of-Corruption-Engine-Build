"""Cross-load a stock mid-battle scout save in isolated Direct3D 9 installations."""
import argparse
from pathlib import Path
import tempfile

import test_rebuild_checkpoint as t
from scout_tactical import verify_spatial
from test_vulkan import require


def signature(profile):
    root = profile / 'EngineFork/FoC'
    return tuple(map(t.digest, (profile / 'package.txt', profile / 'campaign.log', root / 'save-probe-state.bin',
                                root / 'userdata/Save/ForkTacticalProbe.PetroglyphFoC64Save')))


def run(game, package, source=None):
    t.idle()
    before = signature(source) if source else None
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='tactical-install-') as private:
        exe = t.stage_install(game, Path(private), *package)
        print('Tactical package', package[1], flush=True)
        profile = t.campaign(exe, package[1], source, fixed_step=True, scout='tactical')
        require(t.digest(exe) == package[1], 'Changed staged executable')
    t.idle()
    if source:
        require(before == signature(source), 'Changed tactical donor')
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--previous', required=True, help='Verified retained package for upgrade and rollback')
    args = parser.parse_args()
    t.idle()
    current, old = t.archive(), t.retained(args.previous)
    require(old[1] != current[1], 'Cross-load requires different builds')
    writer = run(args.game, current)
    verify_spatial(run(args.game, current, writer))
    run(args.game, old, writer)
    previous = run(args.game, old)
    verify_spatial(run(args.game, current, previous))
    require(current == t.archive() and old == t.retained(args.previous), 'Package changed during run')


if __name__ == '__main__':
    main()
