"""Attribute timed object callbacks using the matching verified local package."""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import re
import subprocess


def summarize(log, start, stop):
    rows = collections.defaultdict(lambda: [0, 0])
    ticks = set()
    for line in log.splitlines():
        if not line.startswith('Fork behavior sync='):
            continue
        match = re.fullmatch(r'Fork behavior sync=(\d+) rva=([0-9a-f]+) calls=(\d+) ns=(\d+)', line)
        if not match:
            raise ValueError('Incomplete behavior profile')
        tick = int(match[1])
        if start <= tick <= stop:
            ticks.add(tick)
            entry = rows[int(match[2], 16)]
            entry[0] += int(match[3])
            entry[1] += int(match[4])
    if len(ticks) != stop-start+1 or not rows:
        raise ValueError(f'Missing callback samples, found {len(ticks)} ticks')
    return sorted(rows.items(), key=lambda entry: -entry[1][1])


OWNER = re.compile(r'Fork depth owner sync=([0-9]+) draw=([0-9]+) rva=([0-9a-f]+) calls=([0-9]+) ns=([0-9]+)')
SUMMARY = re.compile(r'Fork depth owners sync=([0-9]+) draw=([0-9]+) calls=([0-9]+) missed=([0-9]+)')


def summarize_depth_owners(log, start, stop):
    """Pair each draw with its preceding callback rows and one complete summary."""
    from analyze_battle_frames import _profile_row

    rows = collections.defaultdict(lambda: [0, 0])
    draws = 0
    low, high = stop, start
    previous = pending = None
    callbacks = {}
    complete = False
    for line in log.splitlines():
        if line.startswith('Fork draw work'):
            work = _profile_row(line, 'Fork draw work ', start, stop)
            if work is None and pending is None:
                continue
            if not complete or work is None or work['sync'] != pending[0]:
                raise ValueError(f'Missing or mismatched depth owner summary for {line[:48]}')
            sync, previous = pending
            draws += 1
            low, high = min(low, sync), max(high, sync)
            for offset, (calls, ns) in callbacks.items():
                rows[offset][0] += calls
                rows[offset][1] += ns
            pending = None
            callbacks.clear()
            complete = False
            continue
        if not line.startswith('Fork depth owner'):
            continue
        owner = OWNER.fullmatch(line)
        match = owner or SUMMARY.fullmatch(line)
        if not match:
            raise ValueError(f'Malformed depth owner record: {line[:100]}')
        sync, draw = int(match[1]), int(match[2])
        if not start <= sync <= stop and pending is None:
            continue

        # Sync can repeat or skip. Only the owner draw counter identifies
        # successive draws, including empty ones without callback rows.
        if complete or (pending is not None and pending != (sync, draw)):
            raise ValueError(f'Incomplete or duplicate depth owner group before draw {draw}')
        if not draw or (previous is not None and draw != previous + 1):
            raise ValueError(f'Invalid depth owner draw sequence {previous} -> {draw}')
        pending = sync, draw
        if owner:
            offset, calls = int(owner[3], 16), int(owner[4])
            if not offset or not calls or offset in callbacks:
                raise ValueError(f'Invalid or duplicate depth owner at draw {draw}')
            callbacks[offset] = calls, int(owner[5])
        else:
            if int(match[4]) or sum(calls for calls, _ in callbacks.values()) != int(match[3]):
                raise ValueError(f'Missed or inconsistent depth owner calls at draw {draw}')
            complete = True
    if pending is not None:
        raise ValueError(f'Incomplete depth owner group at draw {pending[1]}')
    if not rows:
        raise ValueError(f'No depth owner callbacks across {draws} draws')
    return sorted(rows.items(), key=lambda entry: -entry[1][1]), draws, low, high


def linked_functions(image, offsets):
    # MSVC incremental links use five-byte near jump slots. Resolve only
    # in-image destinations in the same build's executable code sections.
    import struct
    pe = struct.unpack_from('<I', image, 60)[0]
    if image[pe:pe+4] != b'PE\0\0':
        raise ValueError('Expected PE')
    count, = struct.unpack_from('<H', image, pe+6)
    optional, = struct.unpack_from('<H', image, pe+20)
    layout = []
    for index in range(count):
        pos = pe+24+optional+40*index
        flags, = struct.unpack_from('<I', image, pos+36)
        if flags & 0x20000000:
            layout.append(struct.unpack_from('<III', image, pos+12))

    def location(rva):
        for base, size, raw in layout:
            if 0 <= rva-base <= size-5:
                return raw+rva-base
        raise ValueError(f'Invalid callback offset {rva:x}')

    for offset in offsets:
        pos = location(offset)
        if image[pos] == 0xe9:
            delta, = struct.unpack_from('<i', image, pos+1)
            offset += 5+delta
            location(offset)
        yield offset


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('build_id')
    parser.add_argument('--start', type=int, default=500)
    parser.add_argument('--stop', type=int, default=1100)
    parser.add_argument('--depth-owners', action='store_true',
                        help='attribute sorted draw callbacks and deletion per draw in a --behaviors run')
    parser.add_argument('--symbolizer', type=Path, default=Path(
        r'C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\Llvm\x64\bin\llvm-symbolizer.exe'))
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1] / 'build'
    artifacts = json.loads((root / 'records' / args.build_id / 'result.json').read_bytes())['artifacts']
    package = root / 'milestones' / args.build_id
    exe = package / 'StarWarsG.exe'
    case = json.loads((args.folder / 'case.json').read_bytes())
    if not (case['exe'] == hashlib.sha256(exe.read_bytes()).hexdigest() == artifacts['starwars_engine.exe']
            and hashlib.sha256((package / 'starwars_engine.pdb').read_bytes()).hexdigest() == artifacts['starwars_engine.pdb']):
        raise ValueError('Mismatched package, symbols or scenario')
    log = (args.folder / 'run.log').read_text(errors='replace')
    if args.depth_owners:
        rows, n, low, high = summarize_depth_owners(log, args.start, args.stop)
        title = f'Inclusive sorted callback and deletion time per draw across {n} draws (sync {low}..{high}).'
    else:
        rows = summarize(log, args.start, args.stop)
        n = args.stop - args.start + 1
        title = f'Inclusive callback time per tick across {n} ticks.'
    output = subprocess.check_output([args.symbolizer, '--relative-address', '--no-inlines', '--obj=' + str(exe),
                                      *(hex(rva) for rva in linked_functions(exe.read_bytes(), (row[0] for row in rows)))], text=True)
    print(title, 'Includes profiling overhead.')
    for (offset, (calls, ns)), symbol in zip(rows, output.strip().split('\n\n'), strict=True):
        print(f'{ns/n/1e6:8.4f} ms {calls/n:8.2f} calls 0x{offset:x} {symbol.splitlines()[0]}')


if __name__ == '__main__':
    main()
