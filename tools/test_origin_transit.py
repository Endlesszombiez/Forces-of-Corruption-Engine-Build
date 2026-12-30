"""Exercise a retained Origin fleet through a native in-flight save and cold restore."""
import argparse
from pathlib import Path
import re
import tempfile

from campaign_continuation import state, slot
from campaign_transit import Transit, DETACHED, TRANSIT, IN_FLIGHT, ORIGINAL
import test_rebuild_checkpoint as t
from test_vulkan import require


def donor():
    profile = t.BUILD / 'check-campaign-read-uc1gvbrx'
    root = profile / 'EngineFork/FoC'
    require(profile.resolve() == profile and (profile / 'package.txt').read_text().strip()
            == t.retained('20261230T024429Z')[1], 'Wrong Origin writer')
    require(slot(root, ORIGINAL) == 'ec40ea9a0ee1bb38e51fcf0d2c699dc8d5ca127935806e204a088ed046f8facf'
            and t.digest(root / 'continuation-probe-state.bin')
            == 'e3e60f95335d297bdb810cc0b2253331c0216422e7a258e4c6822c3e194dcacf',
            'Unexpected retained continuation')
    return profile


class Rollback:
    """The previous reader can observe detached units and a later stationary fleet widget."""
    snapshot = TRANSIT

    def configure(self, env, donor):
        require(state(donor / 'EngineFork/FoC', TRANSIT)[2] == DETACHED, 'Expected a detached fleet')

    def finished(self, report):
        _, restored, tail = report.partition('Fork load state restored:')
        frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', tail)
        return (restored and frames and int(frames[-1]) >= int(frames[0]) + 30
                and 'Fork post-load controls complete:' in tail)

    def verify(self, source, root, report):
        observation = state(source, TRANSIT)
        frame, credits, _, _ = observation
        require(self.finished(report) and observation == state(root, 'save-probe-state.bin')
                and all(slot(root, title) == slot(source, title) for title in (ORIGINAL, IN_FLIGHT))
                and 'Fork save file verified:' not in report, 'Changed slot or incomplete rollback')
        prefix, _, after = report.partition('Fork load state restored:')
        require(f'title={IN_FLIGHT} title_match=1' in prefix and 'Fork save load returned: result=1' in prefix
                and re.match(rf' saved_frame={frame} restored_frame=\d+ credits={re.escape(f"{credits:.2f}")} units=6\b', after),
                'Wrong rollback load')
        writer = (source.parent.parent / 'campaign.log').read_text(errors='replace')
        fleet = re.search(r'Fork Origin transit: phase=saved fleet=(\d+) .* target=(\d+) ', writer)
        require(fleet and f'Fork fleet drag candidate: fleet={fleet[1]} planet={fleet[2]} ' in
                after.partition('Fork post-load controls complete:')[2], 'No stationary rollback fleet after load')
        print('Verified previous reader loaded detached roster, then saw fleet', fleet[1], 'at', fleet[2], flush=True)


def run(game, package, source, leg):
    t.idle()
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(game, Path(private), *package)
        require(t.digest(exe) == package[1], 'Wrong staged executable')
        return t.campaign(exe, package[1], source, fixed_step=True, leg=leg)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--delay', type=int, default=25, choices=range(10, 96), metavar='10..95')
    parser.add_argument('--previous', help='Also test a retained build on the in-flight slot')
    parser.add_argument('--full-rollback', action='store_true',
                        help='Require the previous build to verify docking, return travel and 300 advancing frames')
    args = parser.parse_args()
    if args.full_rollback and not args.previous:
        parser.error('--full-rollback requires --previous')
    t.idle()
    current = t.archive()
    original = donor()
    old = t.retained(args.previous) if args.previous else None
    require(old != current, 'Identical executables cannot demonstrate rollback')
    writer = run(args.game, current, original, Transit(True, 5, 8, args.delay))
    flight = slot(writer / 'EngineFork/FoC', IN_FLIGHT)
    run(args.game, current, writer, Transit(False, 5, 8))
    if old:
        print('Rollback reader', old[1], flush=True)
        run(args.game, old, writer, Transit(False, 5, 8) if args.full_rollback else Rollback())
    t.idle()
    require(donor() == original and flight == slot(writer / 'EngineFork/FoC', IN_FLIGHT)
            and t.archive() == current and (not old or t.retained(args.previous) == old),
            'Inputs changed during campaign suite')


if __name__ == '__main__':
    main()
