"""Verify a stock Origin fleet saved in flight and resumed in a fresh process."""
from dataclasses import dataclass
import math
import re

from campaign_continuation import control, slot, state
from test_vulkan import require


DETACHED = 0x3fffff
BASE = 'save-probe-state.bin'
TRANSIT = 'origin-transit-probe-state.bin'
ORIGINAL = 'ForkContinuation'
IN_FLIGHT = 'ForkCampaignProbe'
COMPLETE = 'Fork load game complete: state_match=1 resumed=1'
DOCKED = 'Fork Origin transit: phase=docked '


def _log(root):
    return (root.parent.parent / 'campaign.log').read_text(errors='replace')


def _one(report, label, pattern):
    prefix = 'Fork ' + label + ': '
    rows = list(re.finditer('^' + re.escape(prefix) + pattern + '$', report, re.M))
    require(len(rows) == 1 and report.count(prefix) == 1, f'Missing, duplicate or invalid {label}')
    return rows[0]


def _ordered(*events):
    require(all(a.end() <= b.start() for a, b in zip(events, events[1:])), 'Unordered transit events')


@dataclass(frozen=True)
class Observation:
    identity: tuple
    frame: int
    position: tuple

    def compare(self, other):
        require(self.identity == other.identity and abs(self.frame - other.frame) <= 5
                and math.dist(self.position, other.position) <= 5, 'Original and resumed fleets diverged')


def _course(report, phase, home, away, ships):
    """Check one uninterrupted course segment, independently of the other process."""
    marker = 'Fork Origin transit: '
    rows = list(re.finditer(
        '^' + marker + rf'phase=(\w+) fleet=(\d+) type=(\d+) owner=(\d+) home={home} target={away} '
        r'frame=(\d+) x=(-?\d+\.\d+) y=(-?\d+\.\d+) z=(-?\d+\.\d+) members=6$', report, re.M))
    require(report.count(marker) == 3 and [m[1] for m in rows] == [phase, 'moving', 'docked'],
            'Expected a single matching outbound transit, movement and docking')
    observations = []
    for row in rows:
        identity = tuple(map(int, row.group(2, 3, 4)))
        position = tuple(map(float, row.group(6, 7, 8)))
        require(all(map(math.isfinite, position)), 'Nonfinite fleet position')
        observations.append(Observation(identity, int(row[5]), position))
    start, moving, docked = observations
    fleet, kind, owner = start.identity
    require(start.identity == moving.identity == docked.identity and 0 < fleet < DETACHED
            and fleet not in (home, away) and 0 < kind <= 0xffffffff
            and all(0 < unit < DETACHED and unit not in (home, away, fleet) and ship_type and player == owner
                    for unit, ship_type, player in ships), 'Invalid fleet identity or membership')
    require(0 < start.frame < moving.frame < docked.frame and math.dist(start.position, moving.position) > 5,
            'No paid movement before docking')
    return rows, start, docked


def _drag(report, fleet, origin, target, controls):
    route = f'origin={origin} destination={target} '
    request = _one(report, 'fleet drag request', f'fleet={fleet} ' + route + r'update=(\d+) application_active=0')
    queued = _one(report, 'fleet drag queued', r'events_added=[1-9]\d* update=(\d+)')
    departed = _one(report, 'fleet drag departure verified', route + r'update=(\d+)')
    _ordered(controls, request, queued, departed)
    require(int(controls[1]) <= int(request[1]) <= int(queued[1]) <= int(departed[1]), 'Invalid order timing')
    return request, departed


@dataclass(frozen=True)
class Transit:
    save: bool
    home: int
    away: int
    delay: int = 25

    @property
    def snapshot(self):
        return 'continuation-probe-state.bin' if self.save else TRANSIT

    @property
    def title(self):
        return ORIGINAL if self.save else IN_FLIGHT

    def configure(self, env, donor=None):
        require(0 < self.home < DETACHED and 0 < self.away < DETACHED and self.home != self.away
                and 10 <= self.delay <= 95, 'Invalid transit route or delay')
        for key in ('CAMPAIGN_CONTINUATION', 'CAMPAIGN_CONTROL', 'SAVE_GAME', 'TRANSIT_DELAY', 'DRAG_FLEET'):
            env.pop('EAW_FORK_' + key, None)
        env.update(EAW_FORK_CAMPAIGN_TRANSIT='save' if self.save else 'load',
                   EAW_FORK_CAMPAIGN_RETURN=str(self.away if self.save else self.home))
        if self.save:
            root = donor / 'EngineFork/FoC'
            require(state(root, self.snapshot)[2] == self.home, 'Continuation starts on a different planet')
            env.update(EAW_FORK_CAMPAIGN_CONTINUATION='load', EAW_FORK_SAVE_GAME='1',
                       EAW_FORK_TRANSIT_DELAY=str(self.delay),
                       EAW_FORK_CAMPAIGN_CONTROL=control(_log(root), 'saved', self.home, self.away))

    def finished(self, report):
        if DOCKED not in report or ('Fork save dialog complete:' if self.save else COMPLETE) not in report:
            return False
        restored = re.search(r'Fork load state restored: saved_frame=\d+ restored_frame=(\d+)', report)
        if not restored:
            return False
        frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', report[restored.end():])
        return bool(frames) and int(frames[-1]) >= int(restored[1]) + 300

    def verify(self, donor, root, report):
        require(self.finished(report), f'Incomplete transit in {root}')
        before = state(donor, self.snapshot)
        frame, credits, planet, ships = before
        require(planet == (self.home if self.save else DETACHED) and state(root, BASE) == before,
                'Control snapshot changed or wrong starting location')
        original = slot(root, ORIGINAL)
        flight = slot(root, IN_FLIGHT)
        require(original == slot(donor, ORIGINAL) and flight != original, 'Continuation changed or no new save')
        dialog = _one(report, 'load dialog opened',
                      rf'rows=(\d+) row=(\d+) title={self.title} title_match=1 update=\d+')
        require(int(dialog[2]) < int(dialog[1]) and int(dialog[1]) >= (1 if self.save else 2),
                'Expected a visible native save row')
        loaded = _one(report, 'save load returned', 'result=1')
        restored = _one(report, 'load state restored',
                        rf'saved_frame={frame} restored_frame=(\d+) credits={re.escape(f"{credits:.2f}")} units=6')
        require(frame <= int(restored[1]) <= frame + 5, 'Unexpected restored frame')
        controls = _one(report, 'post-load controls complete',
                        r'options_roundtrip=1 planet_click=1 planet=\d+ update=(\d+)')
        _ordered(dialog, loaded, restored, controls)
        phase = 'saved' if self.save else 'restored'
        rows, start, docked = _course(report, phase, self.home, self.away, ships)
        transit_control = _one(report, 'transit control', rf'phase={phase} route=(\S+)')
        route = control(report if self.save else _log(donor), 'restored', self.home, self.away)
        require(transit_control[1] == route, 'Planet control changed during transit')
        origin, target = (self.home, self.away) if self.save else (self.away, self.home)
        request, departed = _drag(report, start.identity[0], origin, target, controls)
        if self.save:
            require(control(_log(donor), 'saved', self.home, self.away) ==
                    control(report[:restored.start()], 'restored', self.home, self.away), 'Changed planet control')
            saved, balance, location, roster = state(root, TRANSIT)
            snapshot = _one(report, 'save state snapshot',
                            rf'mode_frame={saved} credits={re.escape(f"{balance:.2f}")} units=6')
            require(saved == start.frame > int(restored[1]) and location == DETACHED and roster == ships,
                    'Wrong in-flight frame, location or ship identity')
            path = root / 'userdata/Save' / (IN_FLIGHT + '.PetroglyphFoC64Save')
            verified = _one(report, 'save file verified',
                            rf'native_result=1 metadata_match=1 bytes={path.stat().st_size} path={re.escape(str(path))}')
            closed = _one(report, 'save dialog complete',
                          r'ui_open=1 populated_list=1 escape_close=1 resumed=1 update=(\d+)')
            _ordered(departed, transit_control, snapshot, rows[0], verified, closed, rows[1])
            require(int(closed[1]) >= int(request[1]) + self.delay
                    and not any(s in report for s in ('Fork fleet drag arrival verified:',
                            'Fork post-load fleet travel complete:', 'Fork load game complete:')),
                    'Premature save or unexpected second journey')
        else:
            require(flight == slot(donor, IN_FLIGHT) and not any(s in report for s in (
                'Fork save file verified:', 'Fork save dialog complete:', 'Fork continuation planets:')),
                'Reader wrote a save or selected continuation mode')
            _ordered(loaded, rows[0], restored, rows[1], rows[2], controls)
            _ordered(loaded, transit_control, controls)
            require(start.frame == int(restored[1]), 'Unexpected detached restore frame')
            writer = _log(donor)
            _, saved, landed = _course(writer, 'saved', self.home, self.away, ships)
            require(saved.frame == frame and _one(writer, 'transit control', r'phase=saved route=(\S+)')[1] == route,
                    'Inconsistent writer checkpoint')
            saved.compare(start)
            landed.compare(docked)
            back = f'origin={origin} destination={target} units=6 '
            arrived = _one(report, 'fleet drag arrival verified',
                           back + rf'queued_update={request[1]} update=(\d+)')
            travel = _one(report, 'post-load fleet travel complete', back + r'update=(\d+)')
            done = _one(report, 'load game complete', r'state_match=1 resumed=1 update=(\d+)')
            _ordered(departed, arrived, travel, done)
            require(int(departed[1]) < int(arrived[1]) <= int(travel[1]) <= int(done[1]),
                    'Invalid resumed return timing')
        print('Verified', phase, 'fleet', start.identity[0], 'frame', start.frame, 'docked', docked.frame,
              'slot', IN_FLIGHT, flight, flush=True)
