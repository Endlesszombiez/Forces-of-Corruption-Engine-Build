"""Reject a damaged AI identity and load the intact save from the same native list."""
import argparse
from pathlib import Path
import re
import struct
import tempfile

from campaign_continuation import campaign_snapshot
import test_rebuild_checkpoint as t
from test_vulkan import require


GOOD = 'ForkCampaignProbe.PetroglyphFoC64Save'
BAD = 'ForkIncomplete.PetroglyphFoC64Save'
STATE = 'save-probe-state.bin'


def records(data, begin, end, micro=False):
    header = struct.Struct('<BB' if micro else '<II')
    while begin < end:
        require(begin + header.size <= end, 'Truncated header')
        tag, size = header.unpack_from(data, begin)
        begin += header.size
        stop = begin + (size & 0x7fffffff)
        require(stop <= end, 'Truncated data')
        yield tag, begin, stop
        begin = stop


def damaged(data):
    # Retag a four-byte state as a second, short saved identity in the
    # final AI owner. Keep every chunk length and the metadata unchanged.
    require(data[:4] == b'RGMH' and len(data) > 0x2028, 'Missing native header')
    start = 0x2028 + struct.unpack_from('<I', data, 20)[0]
    path = [(start, len(data))]
    for tag in (1002, 1, 1, 0):
        path = [(x, y) for a, b in path for i, x, y in records(data, a, b) if i == tag]
    require(len(path) > 1, 'Missing stock AI owners')
    fields = list(records(data, *path[-1], micro=True))
    require([(i, y-x) for i, x, y in fields[-2:]] == [(1, 8), (2, 4)], 'Unexpected AI layout')
    offset = fields[-1][1] - 2
    return data[:offset] + b'\x01' + data[offset+1:]


class Retry:
    snapshot = STATE

    def configure(self, env, saved):
        root = Path(env['LOCALAPPDATA']) / 'EngineFork/FoC'
        good = root / 'userdata/Save' / GOOD
        require(root.parents[2] == t.BUILD and root.parents[1].name.startswith('check-campaign-read-')
                and good.resolve() == good and good.stat().st_nlink == 1, 'Expected private reader')
        with good.with_name(BAD).open('xb') as output:
            output.write(damaged(good.read_bytes()))
        env['EAW_FORK_LOAD_RETRY'] = 'player'

    def finished(self, report):
        tail = report.partition('Fork load state restored:')[2]
        frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', tail)
        return 'Fork post-load controls complete:' in tail and frames and int(frames[-1]) >= int(frames[0])+20

    def verify(self, donor, root, report):
        data = (donor / 'userdata/Save' / GOOD).read_bytes()
        folder = root / 'userdata/Save'
        require((folder / GOOD).read_bytes() == data and (folder / BAD).read_bytes() == damaged(data)
                and (root / STATE).read_bytes() == (donor / STATE).read_bytes(), 'Retry inputs changed')
        saved, credits, _ = campaign_snapshot(root, STATE, 6)
        events = re.findall(r'^Fork retry Begin: dialog=(\d+) row=(\d+) slot=(\d+) name=(\w+) '
                            r'frame=(\d+) render=(\d+)$', report, re.M)
        require(len(events) == 2, 'Expected two attempts')
        (dialog, row, slot, bad, frame, before), (again, other, index, good, current, after) = events
        require(dialog == again and frame == current and int(after) > int(before) and row != other and slot != index
                and bad == Path(BAD).stem and good == Path(GOOD).stem, 'Unexpected retry selection')
        require(re.findall(r'^Fork save load returned: result=(\d+)$', report, re.M) == ['0', '1'], 'Incorrect results')
        rejection = f'Fork retry rejected: dialog={dialog} frame={frame} same_mode=1 same_registry=1 same_owner=1 same_credits=1 '
        require(rejection in report.split('Fork save load returned: result=0')[1].split('Fork save load returned: result=1')[0],
                'Lost the live campaign before retry')
        verbose = next((root / 'logs').glob('verbose-*.log')).read_text(errors='replace')
        phases = re.findall(r'\[load\] (.*)', verbose)
        require(phases == [f'begin slot={slot} dialog=1', 'rejected', f'begin slot={index} dialog=1',
                           f'snapshot validated bytes={len(data)}', 'reference fixups begin',
                           'reference fixups complete', 'result=1'], phases)
        require(re.search(rf'Fork load state restored: saved_frame={saved} restored_frame=\d+ '
                          rf'credits={re.escape(f"{credits:.2f}")} units=6$', report, re.M)
                and self.finished(report), 'Missing controls or wrong save')
        print('Verified player rejection', frame, 'intact reload', saved, 'damaged SHA', t.digest(folder / BAD), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    args = parser.parse_args()
    t.idle()
    package = t.archive()
    with tempfile.TemporaryDirectory(dir=t.BUILD, prefix='retry-install-') as private:
        exe = t.stage_install(args.game, Path(private), *package)
        writer = t.campaign(exe, package[1], fixed_step=True)
        root = writer / 'EngineFork/FoC'
        files = [root / 'userdata/Save' / GOOD, root / STATE]
        before = list(map(t.digest, files))
        print('Intact donor', before, flush=True)
        t.campaign(exe, package[1], writer, fixed_step=True, leg=Retry())
        require(before == list(map(t.digest, files)) and t.digest(exe) == package[1], 'Changed donor or EXE')
    t.idle()
    require(t.archive() == package, 'Changed package')


if __name__ == '__main__':
    main()
