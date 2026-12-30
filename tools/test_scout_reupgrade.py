"""Replay the same withdrawal on an older engine, then upgrade its new arrival save."""
import argparse
from pathlib import Path

from campaign_continuation import campaign_snapshot
import test_rebuild_checkpoint as t
import test_scout_roundtrip as scout
from test_scout_upgrade import arrival_hashes, check_donor, run
from test_vulkan import require


WRITER = t.BUILD / 'check-campaign-write-pwhz44xh'
REFERENCE = t.BUILD / 'check-campaign-read-2ii77lpu'
WRITER_BUILD = '20261230T172600Z'
WRITER_SHA = 'ad5ee45a95ea6761e83a4cee50214b6fe5c3785a802d1774da6b3feda91c9b07'
ROLLBACK = '20261230T164049Z'
ROLLBACK_SHA = 'e61ad5efa5d3bb93345b75b7900d4f23cabafdb4700fdb3e68ac2c175a61adc2'
WITHDRAWAL = ('8ceb279bbe9352b760b185b9d80e1555d83cfe6db298eb3fd0660e71cd284db0',
              '472960097de465da591df8cf456bfea08bfd12a094e437d4eaf2490ab5e96e88',
              'b5646b8a881fe1cc746f30544ba716c04a44adf26d4c5bc61279f331cab6724d',
              '1471057a4a1154edab284460a75353e33e18eb2c316083af81cc4f24a06cf3fc')
ARRIVAL = ('7db14751439907fe3d7efdd1069ebcddfe8827c51dc5f668b019a3b64e996b55',
           '3439056bd0b5591966226122c47cc0fb61e10c19a1f7907f7c7b412209870272',
           '1a32239679ac21135e5adc44ba7a4467ea41e8c05e3b880a89b8c45547dc8ba3')


def check_inputs():
    require(t.retained(WRITER_BUILD)[1] == WRITER_SHA and t.retained(ROLLBACK)[1] == ROLLBACK_SHA,
            'Unexpected scout package')
    check_donor(WRITER, WRITER_SHA, withdrawal=WITHDRAWAL)
    check_donor(REFERENCE, WRITER_SHA, ARRIVAL, withdrawal=WITHDRAWAL)


def destination(profile):
    _, _, before = campaign_snapshot(WRITER / 'EngineFork/FoC', 'save-probe-state.bin', 2)
    frame, credits, units = campaign_snapshot(profile / 'EngineFork/FoC', 'arrival-probe-state.bin', 3)
    report = (profile / 'campaign.log').read_text(errors='replace')
    controller, saved_frame, links = scout.phase(report, 'saved', units)
    require(frame == saved_frame > scout.verify_order(report, before, units)
            and controller == units[0][3], 'Invalid arrival or controller')
    print('Saved on', profile.name, frame, credits, units, 'controller', controller, flush=True)
    # Frame timing can vary between processes. Require the same registered chain of parents.
    return credits, units, controller, links


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    args = parser.parse_args()
    t.idle()
    current = t.archive()
    check_inputs()
    old = t.retained(ROLLBACK)
    require(current[1] != old[1], 'Identical executables cannot demonstrate an upgrade')
    scout.verify(WRITER, REFERENCE, 'withdraw')
    expected = destination(REFERENCE)

    travel = run(args.game, old, WRITER, 'travel')
    hashes = arrival_hashes(travel)
    check_donor(travel, old[1], hashes, withdrawal=WITHDRAWAL)
    scout.verify(WRITER, travel, 'withdraw')
    require(destination(travel) == expected, 'Rollback changed campaign state')
    check_inputs()
    final = run(args.game, current, travel, 'arrival', galactic=True)
    scout.verify_arrival(WRITER, travel, final)
    require(scout.save_set(final) == scout.save_set(travel), 'Upgrade changed saves')
    check_donor(travel, old[1], hashes, withdrawal=WITHDRAWAL)
    check_inputs()
    t.idle()
    require(t.archive() == current, 'Upgrade package changed')
    print('PASS rollback movement, new native save and fresh upgrade', *hashes, flush=True)


if __name__ == '__main__':
    main()
