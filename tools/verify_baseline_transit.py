"""Round-trip the recovered stock Origin save through a current in-flight resave."""
import argparse
from pathlib import Path
import re
import tempfile

from campaign_continuation import outbound, slot, state
from campaign_transit import BASE, IN_FLIGHT, ORIGINAL, TRANSIT, Transit
from test_origin_transit import Rollback
import test_rebuild_checkpoint as t
from test_scout_roundtrip import native_restore
from test_vulkan import require


BASELINE = '20261229T142119Z'
EXE = '2fbc59fc873540ee8f01f85ef8c9a4bdfac204020fa3b6c8e71550aaaa4e29cd'
DONOR = t.BUILD / 'check-campaign-write-0bpid9bn'
ROOT = Path('EngineFork/FoC')
LANDED = 'continuation-probe-state.bin'
SUFFIX = '.PetroglyphFoC64Save'


def baseline():
    package = t.retained(BASELINE)
    folder = package[0].parent
    require(package[1] == EXE and t.digest(folder / 'starwars_engine.pdb') ==
            '09170601be01f84444e46a5751fa1f9d64364bbe7afda681873402f67698dfc0'
            and t.digest(folder / 'inputs-after.json') ==
            '938d574a21cc477faa82024f10dbcab6888e3ebdcaaf7eb060e1c2c0349dc545', 'Wrong recovery build')
    return package


def pin(profile, sha, titles, snapshot=BASE):
    root = profile / ROOT
    data = root / 'userdata'
    paths = [profile / 'package.txt', profile / 'campaign.log', root / BASE, root / snapshot]
    slots = {data / 'Save' / (title + SUFFIX) for title in titles}
    require(profile.parent == t.BUILD and profile.name.startswith('check-campaign-')
            and all(p.resolve() == p for p in [profile, data, *paths, *slots])
            and paths[0].read_text().strip() == sha
            and set(data.rglob('*')) == slots | {data / 'Recordings', data / 'Save'}
            and (data / 'Recordings').resolve() == data / 'Recordings' and (data / 'Recordings').is_dir(), f'Unexpected private inputs {profile.name}')
    return {p: t.digest(p) for p in [*paths, *slots]}


def check_reader(profile, source, leg, saved_title):
    root = profile / ROOT
    title = IN_FLIGHT if isinstance(leg, Rollback) else leg.title
    native_restore(root, title)
    report = (profile / 'campaign.log').read_text(errors='replace')
    verbose = next((root / 'logs').glob('verbose-*.log')).read_text(errors='replace')
    require(t.digest(root / BASE) == t.digest(source / ROOT / leg.snapshot)
            and slot(root, title) == slot(source / ROOT, title), 'Changed observation or loaded save')
    dialog = re.search(rf'^Fork load dialog opened: rows=(\d+) row=(\d+) title={title} title_match=1 ', report, re.M)
    require(dialog and int(dialog[2]) < int(dialog[1]) and 'Fork save load returned: result=1\n' in report
            and 'Fork post-load controls complete: options_roundtrip=1 planet_click=1 ' in report,
            'Missing native dialog selection, load or controls')
    events = ['load dialog opened', 'save load returned', 'load state restored', 'post-load controls complete']
    if saved_title:
        events += ['save file begin', 'save file write returned', 'save file verified', 'save dialog complete']
        path = root / 'userdata/Save' / (saved_title + SUFFIX)
        require(f'Fork save file verified: native_result=1 metadata_match=1 bytes={path.stat().st_size} path={path}\n'
                in report and 'Fork save file write returned: result=1\n' in report
                and 'Fork save dialog complete: ui_open=1 populated_list=1 escape_close=1 resumed=1 ' in report,
                'Wrong native save result, size or slot')
    else:
        require(not re.search(r'^Fork save (?:file|dialog) ', report, re.M), 'Reader attempted a save')
    markers = ['Fork ' + label + ':' for label in events]
    require(all(report.count(m) == 1 for m in markers)
            and [report.index(m) for m in markers] == sorted(report.index(m) for m in markers)
            and re.findall(r'\[save\] (.*)', verbose) == (['begin', 'committed=1'] if saved_title else [])
            and len(re.findall(r'\[exit\] result=0 steam=1 resolved=[1-9]\d* missing=0$', verbose, re.M)) == 1,
            f'Missing, duplicate or unordered native evidence {profile.name}')


def run(game, package, source, leg, saved_title=None):
    # The recovered executable has no fixed-step instrumentation. Its stock
    # reader checks the actual detached roster and subsequent docked widget.
    old = isinstance(leg, Rollback)
    require((package[1] == EXE) == old, 'Unexpected reader build')
    t.idle()
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='origin-install-') as private:
        exe = t.stage_install(game, Path(private), *package)
        profile = t.campaign(exe, package[1], source, fixed_step=not old, leg=leg)
        require(t.digest(exe) == package[1], 'Staged executable changed')
    t.idle()
    check_reader(profile, source, leg, saved_title)
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    game = parser.parse_args().game
    t.idle()
    previous, current = baseline(), t.archive()
    require(current[1] != EXE, 'Need a different current executable')
    donor = pin(DONOR, EXE, {IN_FLIGHT})
    require(slot(DONOR / ROOT, IN_FLIGHT) == 'c499d35c19f1f737bd4dfeebeb723cec43363a0e2825a6a827038a4b1b0844f9'
            and donor[DONOR / ROOT / BASE] == 'c3fd01ea195cf3ad3949c462f4fbb7f93fee28f7ce5082e2621ddd9fc2c854de'
            and donor[DONOR / 'campaign.log'] == 'c3eda53c011e934ea9e44b11ad5076f9c5fbeee0087c48c2d8a20f0ac6e792b2',
            'Changed recovered Origin writer')
    homeward, outward = outbound(DONOR)
    home, away = homeward.destination, outward.destination
    require((home, away) == (5, 8), 'Unexpected Origin route')
    both = {ORIGINAL, IN_FLIGHT}
    landed = run(game, current, DONOR, homeward, ORIGINAL)
    kept = pin(landed, current[1], both, LANDED)
    # Transit imports only ForkContinuation. The original title is newly
    # written by the native save dialog while the six ships are detached.
    flight = run(game, current, landed, Transit(True, home, away, 88), IN_FLIGHT)
    written = pin(flight, current[1], both, TRANSIT)
    digest = slot(flight / ROOT, IN_FLIGHT)
    require(digest != slot(DONOR / ROOT, IN_FLIGHT)
            and state(flight / ROOT, TRANSIT)[3] == state(DONOR / ROOT, BASE)[3], 'Wrong fleet or stale slot')
    for package, leg in ((current, Transit(False, home, away)), (previous, Rollback())):
        require(written == pin(flight, current[1], both, TRANSIT), 'Changed flight writer')
        result = run(game, package, flight, leg)
        pin(result, package[1], both)
        require(all(slot(result / ROOT, name) == slot(flight / ROOT, name) for name in both), 'Changed reader saves')
    require(donor == pin(DONOR, EXE, {IN_FLIGHT}) and kept == pin(landed, current[1], both, LANDED)
            and written == pin(flight, current[1], both, TRANSIT)
            and previous == baseline() and current == t.archive(), 'Campaign suite inputs changed')
    print('PASS recovered Origin upgrade, current return journey and baseline docked fleet observation', digest)


if __name__ == '__main__':
    main()
