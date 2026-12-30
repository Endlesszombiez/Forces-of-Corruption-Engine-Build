"""Semantic checks for the disposable stock fleet journey, outside the game save format."""
from dataclasses import dataclass
import hashlib
import math
import re
import struct

from test_vulkan import require


def slot(root, name):
    path = root / 'userdata' / 'Save' / (name + '.PetroglyphFoC64Save')
    require(path.resolve() == path and path.stat().st_size > 0, path)
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def campaign_snapshot(root, name, count):
    path = root / name
    require(path.resolve() == path and path.stat().st_size == 16 * (count + 1), path)
    data = path.read_bytes()
    magic, frame, credits, size = struct.unpack_from('<IIfI', data)
    units = list(struct.iter_unpack('<IIIi', data[16:]))
    require(magic == 0x46534e31 and frame and size == count and math.isfinite(credits)
            and len({row[0] for row in units}) == count, 'Invalid campaign snapshot')
    return frame, credits, units


def scout_survivor(root):
    _, _, units = campaign_snapshot(root, 'save-probe-state.bin', 2)
    source, kind, home, owner = units[0]
    require(0 < source < 0x3fffff and kind and home < 0x3fffff and owner >= 0 and home != units[1][0],
            'Expected a surviving scout away from the battlefield')
    require(not (root / 'userdata/Save/ForkArrival.PetroglyphFoC64Save').exists(), 'Arrival slot already exists')
    return source


def state(root, name):
    # This metadata is an independent observation written by the private probe.
    # The game must read the actual save and independently check the live registry.
    path = root / name
    require(path.resolve() == path and path.stat().st_size == 16 + 6 * 16, path)
    data = path.read_bytes()
    magic, frame, credits, count = struct.unpack_from('<IIfI', data)
    require(magic == 0x46534E31 and count == 6 and frame and math.isfinite(credits), path)
    units = sorted(struct.iter_unpack('<IIIi', data[16:]))
    require(len({u[0] for u in units}) == count and len({u[2] for u in units}) == 1, path)
    return frame, credits, units[0][2], [(i, kind, owner) for i, kind, _, owner in units]


def journey(report, origin, target):
    def event(pattern):
        rows = list(re.finditer(pattern, report))
        require(len(rows) == 1, f'Expected one travel event {pattern}')
        return rows[0]
    route = f'origin={origin} destination={target} '
    request = event(r'Fork fleet drag request: fleet=\d+ ' + route)
    queued = event(r'Fork fleet drag queued: events_added=[1-9]\d* update=(\d+)')
    departed = event('Fork fleet drag departure verified: ' + route + r'update=(\d+)')
    arrived = event('Fork fleet drag arrival verified: ' + route + r'units=6 queued_update=\d+ update=(\d+)')
    require(request.start() < queued.start() < departed.start() < arrived.start()
            and int(queued[1]) <= int(departed[1]) < int(arrived[1]), 'Unordered travel')
    return arrived.end()


def control(report, phase, home, away):
    rows = re.findall(rf'^Fork continuation planets: {phase}=(\d+,-?\d+,-?\d+/\d+,-?\d+,-?\d+)$',
                      report, re.M)
    require(len(rows) == 1 and [int(p.split(',')[0]) for p in rows[0].split('/')] == [home, away],
            'Missing or inconsistent campaign control evidence')
    return rows[0]


@dataclass(frozen=True)
class Leg:
    save: bool
    destination: int

    @property
    def snapshot(self):
        return 'save-probe-state.bin' if self.save else 'continuation-probe-state.bin'

    @property
    def title(self):
        return 'ForkCampaignProbe' if self.save else 'ForkContinuation'

    def configure(self, env, donor=None):
        require(0 < self.destination < 0x3fffff, self.destination)
        env.update(EAW_FORK_CAMPAIGN_RETURN=str(self.destination),
                   EAW_FORK_CAMPAIGN_CONTINUATION='save' if self.save else 'load')
        if self.save:
            env['EAW_FORK_SAVE_GAME'] = '1'
        else:
            _, _, home, _ = state(donor / 'EngineFork/FoC', self.snapshot)
            env['EAW_FORK_CAMPAIGN_CONTROL'] = control((donor / 'campaign.log').read_text(errors='replace'),
                                                      'saved', home, self.destination)

    def finished(self, report):
        if 'Fork load game complete: state_match=1 resumed=1' not in report:
            return False
        if self.save:
            _, sep, tail = report.partition('Fork save dialog complete:')
            if not sep or 'Fork continuation save complete:' not in tail:
                return False
        else:
            tail = report.partition('Fork load state restored:')[2]
        frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', tail)
        return bool(frames) and int(frames[-1]) >= int(frames[0]) + (20 if self.save else 300)

    def verify(self, donor, root, report):
        require(self.finished(report), f'Incomplete campaign leg in {root}')
        before = state(donor, self.snapshot)
        frame, credits, source, ships = before
        require(source != self.destination and state(root, 'save-probe-state.bin') == before,
                'Invalid or changed control snapshot')
        require(slot(root, self.title) == slot(donor, self.title), 'Imported slot changed')
        dialog = f'title={self.title} title_match=1'
        prefix, sep, tail = report.partition('Fork load state restored:')
        require(dialog in prefix and 'Fork save load returned: result=1' in prefix and sep,
                'Missing native load or slot')
        restored = re.match(r' saved_frame=(\d+) restored_frame=(\d+) credits=(\S+) units=6\b', tail)
        require(restored and int(restored[1]) == frame and restored[3] == f'{credits:.2f}',
                'Unexpected restored frame, credits or ship count')
        _, sep, following = tail.partition('Fork post-load controls complete: options_roundtrip=1 planet_click=1')
        require(sep, 'Missing post-load input')
        remainder = following[journey(following, source, self.destination):]
        complete = f'Fork post-load fleet travel complete: origin={source} destination={self.destination} units=6 '
        require(complete in remainder and 'Fork load game complete: state_match=1 resumed=1' in remainder,
                'Restored journey did not finish')
        if self.save:
            later, _, location, roster = state(root, 'continuation-probe-state.bin')
            require(later >= int(restored[2]) + 300 and location == self.destination and roster == ships,
                    'Progressed save lost time, location or ship identity')
            require('Fork save file verified: native_result=1 metadata_match=1' in remainder
                    and 'ForkContinuation.PetroglyphFoC64Save' in remainder
                    and slot(root, 'ForkContinuation') != slot(root, self.title), 'Missing second slot')
            control(remainder, 'saved', location, source)
            marker = (f'Fork continuation save complete: restored_frame={restored[2]} '
                      f'saved_frame={later} planet={location} units=6 ')
            require(marker in remainder, 'Second slot metadata differs from the campaign checkpoint')
        else:
            control(prefix, 'restored', source, self.destination)
            require('Fork save file verified:' not in report, 'Unexpected write on final read')
        print('Verified journey', source, 'to', self.destination, 'ships', len(ships), 'slot', self.title,
              slot(root, self.title), flush=True)


def outbound(profile):
    root = profile / 'EngineFork/FoC'
    report = (profile / 'campaign.log').read_text(errors='replace')
    _, _, location, _ = state(root, 'save-probe-state.bin')
    request = re.search(r'Fork fleet drag request: fleet=\d+ origin=(\d+) destination=(\d+) ', report)
    require(request and int(request[2]) == location and int(request[1]) != location, profile)
    origin = int(request[1])
    end = journey(report, origin, location)
    require('Fork save file verified: native_result=1 metadata_match=1' in report[end:], profile)
    slot(root, 'ForkCampaignProbe')
    return Leg(True, origin), Leg(False, location)
