"""Cross-check fresh graphics draw receipts against ACT tick and event boundaries."""
import re
from analyze_frame_overlap import FRAME, TICK

SOURCE = re.compile(r'Fork source commands sync=(\d+) serial=(\d+) outputs=(\d+) cached=(\d+) draws=(\d+)')
POSE = re.compile(r'Fork pose commands sync=(\d+) serial=(\d+) draws=(\d+) endpoints=(\d+) '
                  r'inside=(\d+) sourced=(\d+) id=(\d+) at=(\d+)')
LIFE = re.compile(r'Fork mesh lifetime sync=(\d+) serial=(\d+) generation=(\d+) id=(\d+) '
                  r'producer=(\d+) consumer=(\d+) ordinal=(\d+) draw=(\d+) tick=(\d+) '
                  r'start=(\d+) end=(\d+) destroyed=(\d+) issue=(\d+) retired=(\d+) after=([01])')
CHECKED = re.compile(r'Fork visibility sync=(\d+) source=0 serial=(\d+) tree=0 entries=\d+ '
                     r'visible=[1-9]\d* .*? checked=1 .*? endpoint=1\b')


def verify(log):
    sources = {}
    frames, ticks, poses, deaths, checked = {}, {}, {}, {}, set()

    def check(condition, detail):
        if not condition:
            raise ValueError(detail)

    for line in log.splitlines():
        if match := FRAME.fullmatch(line):
            serial = int(match[2])
            check(serial not in frames, line)
            frames[serial] = match
        elif match := TICK.fullmatch(line):
            sync, begin, end = map(int, match.groups())
            ticks.setdefault(sync, []).append((begin, end))
        elif match := CHECKED.match(line):
            checked.add(tuple(map(int, match.groups())))
        elif line.startswith('Fork source commands '):
            match = SOURCE.fullmatch(line)
            check(match and int(match[2]) not in sources, line)
            sources[int(match[2])] = tuple(map(int, match.groups()))
        elif line.startswith(('Fork pose commands ', 'Fork mesh lifetime ')):
            record, pattern = (poses, POSE) if line.startswith('Fork pose') else (deaths, LIFE)
            match = pattern.fullmatch(line)
            check(match and int(match[2]) not in record, line)
            record[int(match[2])] = tuple(map(int, match.groups()))

    def frame(sync, serial):
        f = frames.get(serial)
        check(f and int(f[1]) == sync and f[3] == 'worker' and f[14] == '0'
              and int(f[15]) != int(f[16]) and min(int(f[15]), int(f[16])) > 0, serial)
        return f

    total = endpoints = concurrent = sourced = matched = visible = 0
    for sync, serial, count, current, inside, paid, identity, at in poses.values():
        f = frame(sync, serial)
        check(0 <= paid <= inside <= current <= count <= int(f[29]) and count > 0
              and inside <= int(f[17]) and paid <= int(f[31]) + int(f[33]), serial)
        if paid:
            check(identity >> 62 in (1, 2) and int(f[9]) <= at <= int(f[10])
                  and any(a < at < b for a, b in ticks.get(sync + 1, [])), serial)
            if (sync, serial) in checked:
                matched += 1
                visible += f[13] == '0'
        else:
            check(not at and not identity, serial)
        total += count
        endpoints += current
        concurrent += inside
        sourced += paid

    materialized = certified = 0
    for sync, serial, count, cached, draws in sources.values():
        f = frame(sync, serial)
        check(0 < count == draws <= int(f[29]) and cached <= count, serial)
        materialized += draws
        certified += cached

    after = 0
    for sync, serial, gen, token, owner, worker, ordinal, draw, tick, start, end, death, issue, retired, late in deaths.values():
        f = frame(sync, serial)
        check(token and (gen, owner, worker) == tuple(int(f[i]) for i in (20, 15, 16))
              and ordinal < int(f[4]) and int(f[9]) <= draw <= int(f[10]) <= int(f[11]) <= issue
              and tick == sync + 1 and (start, end) in ticks.get(tick, [])
              and int(f[7]) < start < death < end <= issue < retired and late == (draw > death), serial)
        after += late
    return dict(materialized=materialized, certified=certified, draws=total, endpoints=endpoints,
                inside=concurrent, sourced=sourced,
                checked_packets=matched, presented_packets=visible, lifetimes=len(deaths), after=after)
