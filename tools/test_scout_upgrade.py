"""Upgrade a stock Equal Footing withdrawal, move the survivor and roll back the new save."""
import argparse
from pathlib import Path
import tempfile

from campaign_continuation import slot
import test_rebuild_checkpoint as t
import test_scout_roundtrip as scout
from test_vulkan import require


PREVIOUS = '20261230T033110Z'
EXE = '7463a5e58bd95e04fa41bc536919d74d08dd12fa70d56744cc560924e6c0fe49'
WRITER = t.BUILD / 'check-campaign-write-3yytji1a'
COLD = t.BUILD / 'check-campaign-read-zg_igavs'
POSTBATTLE = '559d8968a40c3aba4800c61d889552c1569734cf317d6acea19dda985c48973d'
AUTOSAVE = 'cfa417b5cc00bd5bc8cc13aa44f34e4825f7c415fa144a6a6a4035b0d61eed0b'
OBSERVATION = '5d61ad51f50e20283acbb681d7d3c50cd3e614a4958029af68cea5c91fa42237'
WITHDRAWAL_LOG = 'e482a9d3296fa773c7626b651a4f1a19f69b6fbe4a1b1996fa89578a69727a71'
# Native slot, independent observation and travel log in the retained second process.
COLD_ARRIVAL = ('243a547c032f9b538701623b5dc3cdc010255ef43d00e684953c7b692dbcaede',
                'e771d0821e11d26ab7dbed0b51fbf2a099739a23481ac2cba85e37402d69121a',
                'e6dcfa3e2a8b0df8a03d46ef57c15e3d767cf59717421eee2d31e74e733ed945')


def check_donor(profile, sha, arrival=None, *,
                withdrawal=(POSTBATTLE, AUTOSAVE, OBSERVATION, WITHDRAWAL_LOG)):
    """Pin everything the campaign harness copies, including the native autosave."""
    postbattle, autosave, observation, log = withdrawal
    evidence = ['package.txt', 'campaign.log', 'EngineFork/FoC/save-probe-state.bin']
    if arrival:
        evidence.append('EngineFork/FoC/arrival-probe-state.bin')
    require(profile.parent == t.BUILD and profile.resolve() == profile
            and all((profile / name).resolve() == profile / name for name in evidence)
            and (profile / 'package.txt').read_text().strip() == sha, profile)
    root = profile / 'EngineFork/FoC'
    data = root / 'userdata'
    names = {'[AutoSave]', 'ForkPostbattle'}
    if arrival:
        names.add('ForkArrival')
    expected = {data / 'Recordings', data / 'Save'}
    expected.update(data / 'Save' / (name + '.PetroglyphFoC64Save') for name in names)
    require(data.resolve() == data and all(path.resolve() == path for path in expected)
            and (data / 'Recordings').is_dir() and set(data.rglob('*')) == expected,
            f'Unexpected campaign files in {profile}')
    require(slot(root, 'ForkPostbattle') == postbattle and slot(root, '[AutoSave]') == autosave
            and t.digest(root / 'save-probe-state.bin') == observation, 'Changed withdrawal save or observation')
    if arrival:
        require(arrival[0] != postbattle and arrival_hashes(profile) == arrival, 'Changed arrival evidence')
    else:
        require(t.digest(profile / 'campaign.log') == log, 'Changed withdrawal log')


def arrival_hashes(profile):
    root = profile / 'EngineFork/FoC'
    return slot(root, 'ForkArrival'), t.digest(root / 'arrival-probe-state.bin'), t.digest(profile / 'campaign.log')


def run(game, package, donor, action, *, galactic=False):
    t.idle()
    print(action, donor.name, 'on', package[1], flush=True)
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='rebuild-install-') as private:
        exe = t.stage_install(game, Path(private), *package)
        profile = t.campaign(exe, package[1], donor, fixed_step=True, scout=action, galactic_replay=galactic)
        require(t.digest(exe) == package[1] == (profile / 'package.txt').read_text().strip(),
                'Staged package changed')
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--cold-only', action='store_true',
                        help='Only load the retained arrival on the current build, without travel or rollback')
    parser.add_argument('--galactic-replay', action='store_true',
                        help='Exercise worker-rendered stock galaxy on Vulkan for the current reader and writer')
    args = parser.parse_args()
    t.idle()
    previous = t.retained(PREVIOUS)
    require(previous[1] == EXE, 'Wrong retained scout build')
    check_donor(WRITER, EXE)
    current = t.archive()
    require(current[1] != EXE, 'Identical executables cannot demonstrate an upgrade')

    if args.cold_only:
        travel, sha, arrival = COLD, EXE, COLD_ARRIVAL
        readers = [current]
    else:
        travel = run(args.game, current, WRITER, 'travel', galactic=args.galactic_replay)
        sha, arrival = current[1], arrival_hashes(travel)
        readers = [current, previous]
    check_donor(travel, sha, arrival)
    print('Withdrawal graphics evidence belongs to retained writer', PREVIOUS, flush=True)
    scout.verify(WRITER, travel, 'withdraw')
    for reader in readers:
        final = run(args.game, reader, travel, 'arrival', galactic=args.galactic_replay and reader == current)
        scout.verify_arrival(WRITER, travel, final)
        check_donor(travel, sha, arrival)
    t.idle()
    check_donor(WRITER, EXE)
    require(t.retained(PREVIOUS) == previous and t.archive() == current, 'Packages changed during scout suite')
    print('PASS', 'cold arrival only' if args.cold_only else 'upgrade, travel, arrival and rollback',
          arrival[0], flush=True)


if __name__ == '__main__':
    main()
