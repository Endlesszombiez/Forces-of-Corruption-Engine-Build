"""Check the stock scout ability checkpoint and its native cold restore."""
import math
from pathlib import Path
import re
import struct

from campaign_continuation import campaign_snapshot, slot
from test_vulkan import require


TITLE = 'ForkTacticalProbe'
STATE = 'save-probe-state.bin'
SNAPSHOT = struct.Struct('<IIIIi3f')
POSITION = r'x=(-?\d+\.\d+) y=(-?\d+\.\d+) z=(-?\d+\.\d+)'


def report(profile):
    log = profile / 'campaign.log'
    require(log.resolve() == log, log)
    text = log.read_text(errors='replace')
    require('Fork campaign begin: name=SANDBOX_EQUAL_FOOTING_EMPIRE;' in text
            and 'probe failed' not in text and 'UNRESOLVED' not in text, log)
    return text


def one(text, pattern):
    hits = list(re.finditer('^Fork ' + pattern + '$', text, re.M))
    require(len(hits) == 1, f'Expected one {pattern}, got {len(hits)}')
    return hits[0]


def ordered(*events):
    require(all(x.end() <= y.start() for x, y in zip(events, events[1:])), 'Unexpected tactical event order')


def battle(text, planet):
    start = one(text, rf'space tactical observed: planet={planet} native_mode=SpaceMode registry_present=1 '
                      r'frame=(\d+) update=\d+ render=\d+ windowed=1')
    done = one(text, rf'space tactical complete: planet={planet} native_mode=SpaceMode updates=(\d+) '
                     r'renders=(\d+) advanced_frames=(\d+) windowed=1 native_loop=1 update=\d+')
    require(min(map(int, done.groups())) >= 120, 'Insufficient tactical advancement')
    ordered(start, done)
    return start, done


def checkpoint(writer):
    text = report(writer)
    root = writer / 'EngineFork/FoC'
    saved, _, units = campaign_snapshot(root, STATE, 2)
    digest = slot(root, TITLE)
    source, support = (row[0] for row in units)
    snap = one(text, r'tactical snapshot: planet=(\d+) frame=(\d+) id=(\d+) type=(\d+) owner=(-?\d+) ' + POSITION)
    planet, frame, team, kind, owner = map(int, snap.groups()[:5])
    xyz = tuple(map(float, snap.groups()[5:]))
    require(frame == saved and owner == 1 and 0 < kind <= 0xffffffff and all(map(math.isfinite, xyz))
            and all(0 < i < 0x3fffff for i in (team, planet, source, support))
            and all(row[1] and row[2:] == (planet, owner) for row in units), 'Invalid tactical identity or position')
    merge = one(text, rf'scout merge: origin=\d+ fleet=(\d+) scout={source} from=\d+ support={support} owner=1 update=\d+')
    fleet = int(merge[1])
    start, done = battle(text, planet)
    escort = one(text, rf'scout support: frame=\d+ source={support} actor=\d+ type=ACCLAMATOR_ASSAULT_SHIP owner=1')
    squad = one(text, rf'scout tactical: frame=\d+ source={source} role=team id={team} parent=4194303 local=1 .*')
    members = re.findall(rf'^Fork scout tactical: frame=\d+ source={source} role=member id=(\d+) '
                         rf'parent={team} local=1 type=TIE_SCOUT ', text, re.M)
    require(len(members) == len(set(members)) == 3, 'Missing scout fighters')
    request = one(text, rf'scout save request: frame=(\d+) team={team} source={source} left=([1-9]\d*)')
    retry = one(text, rf'ping retry: frame=\d+ stage=observed team={team} mask=15 ability=28 pixel=\d+,\d+ '
                      r'remaining=[1-9]\d* delta=0 targeting=0')
    typed = one(text, rf'save name typed: name={TITLE} update=\d+')
    marker = one(text, rf'scout checkpoint: frame={frame} team={team} source={source} support={support} fleet={fleet}')
    verified = one(text, r'save file verified: native_result=1 metadata_match=1 bytes=(\d+) path=(.+)')
    path = root / 'userdata/Save' / (TITLE + '.PetroglyphFoC64Save')
    require(Path(verified[2]) == path and int(verified[1]) == path.stat().st_size >= 256
            and 'Fork save file write returned: result=1' in text[snap.end():verified.start()], 'Wrong native save')
    resumed = one(text, rf'tactical save complete: saved={frame} resumed=(\d+) id={team}')
    closed = one(text, r'save dialog complete: ui_open=1 populated_list=1 escape_close=1 resumed=1 update=\d+')
    ordered(merge, start, escort, squad, done, retry, request, typed, marker, snap, verified, resumed, closed)
    require(int(request[1]) == frame and int(resumed[1]) >= frame + 30, 'Tactical save did not resume')
    sample = one(text, rf'ping sample: frame={request[1]} station=\d+ hidden=1 dark=1 outside=1 '
                       r'tracked=(\d+),(\d+),(\d+) present=\d+ clocks=(\d+),(\d+),(\d+) '
                       r'totals=(\d+),(\d+),(\d+) rate=\d+')
    left, total = int(request[2]), int(sample[7])
    require(len(set(sample.groups()[:3])) == 3 and tuple(map(int, sample.groups()[3:])) == (left,) * 3 + (total,) * 3
            and 0 < left <= total and sample.end() <= request.start(), 'Inactive or inconsistent ability cooldown')
    return SNAPSHOT.pack(planet, frame, team, kind, owner, *xyz), digest, units, fleet, set(members), left, total


def observation(writer):
    """Reader-only observation of the three coordinates and five fields from the native writer."""
    return checkpoint(writer)[0]


def verify_resume(writer):
    """Check every authoritative step between the native save and resumed combat."""
    text = report(writer)
    request = one(text, r'scout save request: frame=(\d+) team=\d+ source=\d+ left=(\d+)')
    saved, left = map(int, request.groups())
    verified = one(text, r'save file verified: native_result=1 metadata_match=1 .*')
    resumed = one(text, rf'tactical save complete: saved={saved} resumed=(\d+) id=\d+')
    ordered(request, verified, resumed)
    require('stage=UpdateReturned' not in text[request.end():verified.start()], 'Tactical save advanced a frame')
    play = text[verified.end():resumed.start()]
    steps = re.findall(r'^Fork fixed step sync=(\d+) hz=30 credit=\d+ mode=2$', play, re.M)
    updates = re.findall(r'^Fork campaign loop: stage=UpdateReturned .*? sync_frame=(\d+) mode_frame=(\d+) ', play, re.M)
    expected = range(saved + 1, int(resumed[1]) + 1)
    require(len(expected) >= 30 and steps == [sync for sync, _ in updates]
            and len(updates) == len(expected) and [int(frame) for _, frame in updates] == list(expected)
            and list(map(int, steps)) == list(range(int(steps[0]), int(steps[0]) + len(expected))),
            'Lost or repeated fixed step after tactical save')
    samples = re.findall(r'^Fork ping sample: frame=(\d+) .*? tracked=(\d+,\d+,\d+) present=\d+ '
                         r'clocks=(\d+,\d+,\d+) totals=(\d+,\d+,\d+) rate=30$',
                         text[:resumed.start()], re.M)
    tail = [(int(f), ids, clocks, totals) for f, ids, clocks, totals in samples if int(f) >= saved]
    require([frame for frame, *_ in tail] == [saved, *expected], 'Missing tactical cooldown samples')
    for frame, ids, clocks, totals in tail:
        require(ids == tail[0][1] and totals == tail[0][3] and
                list(map(int, clocks.split(','))) == [left - (frame - saved)] * 3,
                f'Changed scout cooldown or tracking at {frame}')
    print('Tactical save resumed', len(expected), 'fixed steps, cooldown', left, 'to', left-len(expected), flush=True)


def verify_spatial(reader):
    """Re-encode the observed preorder and compare it to the actual saved FSTR payload."""
    text = report(reader)
    one(text, r'space trees: layout=restored')
    start = one(text, r'ion tree sample: phase=load_return frame=\d+ sync=\d+')
    rows = iter(re.findall(r'^Fork ion tree (.+)$', text[start.end():], re.M))

    def read(pattern):
        line = next(rows, '')
        match = re.fullmatch(pattern, line)
        require(match, f'Unexpected tree observation {line}')
        return match.groups()

    def box(value):
        result = tuple(map(float, value.split(',')))
        require(len(result) == 6 and all(map(math.isfinite, result)), 'Invalid live bounds')
        return result

    output = bytearray(struct.pack('<2I', 1, 2))
    actors = set()
    for owner in (0, 1):
        count, depth, dirty, moves, threshold, time = read(
            rf'start: player={owner} count=(\d+) depth=(\d+) dirty=([01]) moves=(\d+) threshold=(\S+) time=(\S+)')
        output.extend(struct.pack('<5I2f', owner, int(count), int(depth), int(dirty), int(moves),
                                  float(threshold), float(time)))
        prior = len(actors)

        def walk(path):
            require(path < 1 << 18, 'Excessive tree depth')
            children, size, bounds = read(rf'node: path={path} children=([01]) size=(\d+) box=(\S+)')
            output.extend(struct.pack('<2I6f', int(children), int(size), *box(bounds)))
            for index in range(int(size)):
                actor, extent = read(rf'entry: path={path} index={index} actor=(\d+) owner={owner} box=(\S+)')
                require(int(actor) not in actors, 'Duplicate spatial member')
                actors.add(int(actor))
                output.extend(struct.pack('<I6f', int(actor), *box(extent)))
            return 1 if children == '0' else 1 + walk(path * 2) + walk(path * 2 + 1)

        nodes = walk(1)
        read(rf'end: player={owner} nodes={nodes} entries={count} valid=1')
        require(len(actors) - prior == int(count), 'Lost spatial member')
    require(next(rows, None) is None, 'Unexpected additional tree')
    native = (reader / 'EngineFork/FoC/userdata/Save' / (TITLE + '.PetroglyphFoC64Save')).read_bytes()
    require(native.count(struct.pack('<4sI', b'FSTR', len(output)) + output) == 1, 'Spatial snapshot mismatch')
    print('Verified native spatial preorder', len(actors), 'actors', len(output), 'bytes', flush=True)


def verify(writer, reader):
    require(writer != reader, 'A tactical restore needs a separate profile')
    expected, digest, units, fleet, members, left, total = checkpoint(writer)
    planet, frame, team, _, owner, *xyz = SNAPSHOT.unpack(expected)
    source, support = (row[0] for row in units)
    text = report(reader)
    root = reader / 'EngineFork/FoC'
    sidecar = root / 'tactical-expected.bin'
    require(slot(root, TITLE) == digest and (root / STATE).read_bytes() == (writer / 'EngineFork/FoC' / STATE).read_bytes()
            and sidecar.resolve() == sidecar and sidecar.read_bytes() == expected
            and 'Fork save file begin:' not in text and 'Fork save file verified:' not in text,
            'Reader changed the imported slot or observations')
    imported = one(text, rf'imported save snapshot: tactical_frame={frame} id={team} planet={planet} ships=2')
    dialog = one(text, rf'load dialog opened: rows=\d+ row=\d+ title={TITLE} title_match=1 update=\d+')
    loaded = one(text, r'save load returned: result=1')
    boundary = one(text, rf'movement load boundary: frame={frame} id={team} ' + POSITION)
    require(all(abs(float(v) - ref) <= .01 for v, ref in zip(boundary.groups(), xyz)), 'Changed scout position')
    stamp = one(text, rf'scout restored: frame=(\d+) team={team} source={source} support={support} fleet={fleet}')
    restored = int(stamp[1])
    state = one(text, rf'tactical state restored: planet={planet} frame={restored} actor={team} ships=2')
    start, done = battle(text, planet)
    tree = one(text, r'space trees: layout=(restored|fallback)')
    fog = one(text, r'space visibility: result=restored sources=([1-9]\d*)')
    random = one(text, r'space random restore: previous=\d+ saved=(\d+)')
    ordered(imported, dialog, tree, fog, random, loaded, boundary, stamp, state, start, done)
    require(frame <= restored <= frame + 5 and int(start[1]) >= restored, 'Unexpected tactical frame on restore')
    children = re.findall(rf'^Fork scout boundary: frame={frame} team={team} member=(\d+) owner={owner} '
                          rf'source={source} left=(\d+) total={total}$', text[boundary.end():stamp.start()], re.M)
    require(text.count('Fork scout boundary:') == len(children) == 3 and {i for i, _ in children} == members
            and len({v for _, v in children}) == 1 and int(children[0][1]) == left,
            'Missing scout member or inactive ability at native load return')
    ships = re.findall(r'^Fork tactical campaign ship: id=(\d+) type=(\d+) owner=(\d+) planet=(\d+)$',
                       text[stamp.end():state.start()], re.M)
    require([(int(i), int(t), int(p), int(o)) for i, t, o, p in ships] == units, 'Changed campaign roster')
    print('Verified tactical save', digest, 'team', team, 'fleet', fleet, 'frames', frame, restored,
          'advanced', done[3], 'cooldown', children[0][1], 'of', total, 'visibility sources', fog[1], 'trees', tree[1], flush=True)
