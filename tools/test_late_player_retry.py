"""Recover at the main menu after the seventh stock player fails during restore."""
import argparse
from pathlib import Path
import re
import struct
import tempfile

from campaign_continuation import campaign_snapshot
from test_player_retry import BAD, GOOD, STATE, Retry, records
import test_rebuild_checkpoint as t
from test_vulkan import require


def damaged(data):
    require(data[:4] == b'RGMH' and len(data) > 0x2028, 'Missing native header')
    start = 0x2028 + struct.unpack_from('<I', data, 20)[0]
    require(start < len(data), 'Missing slot payload')

    def children(span, tag):
        return [(x, y) for i, x, y in records(data, *span) if i == tag]

    groups = children((start, len(data)), 1002)
    require(len(groups) == 1, 'Expected one player list')
    players = children(groups[0], 1)
    require(len(players) == 8, 'Expected eight stock players')
    span = players[6]
    for tag in (23, 0, 1, 1, 0):
        matches = children(span, tag)
        require(len(matches) == 1, f'Expected one object-key chunk {tag}')
        span = matches[0]
    fields = list(records(data, *span, micro=True))
    require([(i, y-x) for i, x, y in fields] == [(0, 4), (1, 4), (2, 8), (3, 4)],
            'Unexpected player object-key layout')
    # The object type reader needs a dword. Split its six-byte field into
    # a short type and an empty extension, preserving every parent extent.
    _, begin, end = fields[1]
    return data[:begin-2] + bytes.fromhex('01 02 00 00 FE 00') + data[end:]


class LateRetry(Retry):
    def configure(self, env, saved):
        root = Path(env['LOCALAPPDATA']) / 'EngineFork/FoC'
        good = root / 'userdata/Save' / GOOD
        donor = saved / 'EngineFork/FoC/userdata/Save' / GOOD
        require(env.get('EAW_DEV_BACKGROUND') == '1' and root.parents[2] == t.BUILD
                and root.parents[1].name.startswith('check-campaign-read-')
                and saved.parent == t.BUILD and saved.name.startswith('check-campaign-write-')
                and all(p.resolve() == p and p.is_file() and p.stat().st_nlink == 1 for p in (good, donor))
                and not good.samefile(donor), 'Expected private writer and reader')
        data = good.read_bytes()
        require(data == donor.read_bytes(), 'Reader differs from donor')
        bad = damaged(data)
        require(len(bad) == len(data) and bad != data, 'Invalid staged object-key change')
        with good.with_name(BAD).open('xb') as output:
            output.write(bad)
        env['EAW_FORK_LOAD_RETRY'] = 'late_player'

    def verify(self, donor, root, report):
        data = (donor / 'userdata/Save' / GOOD).read_bytes()
        folder = root / 'userdata/Save'
        require((folder / GOOD).read_bytes() == data and (folder / BAD).read_bytes() == damaged(data)
                and (root / STATE).read_bytes() == (donor / STATE).read_bytes(), 'Retry inputs changed')
        saved, credits, _ = campaign_snapshot(root, STATE, 6)
        lines = [line for line in report.splitlines()
                 if line.startswith(('Fork late ', 'Fork retry Begin:', 'Fork save load returned:'))]
        require(len(lines) == 8, f'Unexpected late retry events {lines}')
        begin, first, teardown, rejected, menu, second, loaded, restored = lines
        initial = re.fullmatch(r'Fork late begin: sequence=(\d+)', begin)
        require(initial, begin)
        seq = int(initial[1])
        attempt = re.compile(r'Fork retry Begin: dialog=\d+ row=\d+ slot=(\d+) name=(\w+) frame=\d+ render=(\d+)')
        bad, good = attempt.fullmatch(first), attempt.fullmatch(second)
        require(bad and good and bad[2] == Path(BAD).stem and good[2] == Path(GOOD).stem,
                f'Unexpected late retry selection {first} / {second}')
        require(teardown == f'Fork late teardown: sequence={seq+1} players_empty=1 modes_empty=1 closed=1 drained=1'
                and rejected == 'Fork save load returned: result=0', lines)
        ready = re.fullmatch(rf'Fork late menu: sequence={seq+1} ready=1 audio_paused=0 render=(\d+)', menu)
        require(ready and int(bad[3]) < int(ready[1]) < int(good[3]), 'Missing advancing menu recovery')
        require(loaded == 'Fork save load returned: result=1'
                and restored == f'Fork late restored: sequence={seq+2}', lines)

        verbose = next((root / 'logs').glob('verbose-*.log')).read_text(errors='replace')
        phases = re.findall(r'\[load\] (.*)', verbose)
        snapshot = f'snapshot validated bytes={len(data)}'
        require(phases == [f'begin slot={bad[1]} dialog=1', snapshot, 'player restore failed',
                           'discarded partial players remaining=0', 'rejected',
                           f'begin slot={good[1]} dialog=1', snapshot, 'reference fixups begin',
                           'reference fixups complete', 'result=1'], phases)
        tail = report.partition(loaded)[2]
        require(re.search(rf'^Fork load state restored: saved_frame={saved} restored_frame=\d+ '
                          rf'credits={re.escape(f"{credits:.2f}")} units=6$', tail, re.M)
                and self.finished(tail), 'Missing post-recovery controls or wrong save')
        print('Verified late player rejection and menu recovery', seq, 'to', seq+2,
              'intact reload', saved, 'damaged SHA', t.digest(folder / BAD), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    args = parser.parse_args()
    t.idle()
    package = t.archive()
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='late-retry-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], fixed_step=True)
        root = writer / 'EngineFork/FoC'
        files = [root / 'userdata/Save' / GOOD, root / STATE]
        before = list(map(t.digest, files))
        print('Intact donor', before, flush=True)
        t.campaign(exe, package[1], writer, fixed_step=True, leg=LateRetry())
        require(before == list(map(t.digest, files)) and t.digest(exe) == package[1], 'Changed donor or EXE')
    t.idle()
    require(t.archive() == package, 'Changed package')


if __name__ == '__main__':
    main()
