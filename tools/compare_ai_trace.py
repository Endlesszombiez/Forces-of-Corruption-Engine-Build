"""Compare ordered FoC background AI trace records up to an inclusive frame."""
import argparse
from collections import Counter
from itertools import zip_longest
from pathlib import Path
import re


def records(path, stop, restored):
    lines = path.read_bytes().splitlines()
    if (not any(b"phase=ShutdownReturned" in line for line in lines)
            or any(b"probe failed" in line or b"UNRESOLVED ORIGINAL" in line for line in lines)):
        raise ValueError(f"{path} did not shut down cleanly")
    started = False
    frame = None if restored else 0
    marker = b"Fork galactic random restore:" if restored else b"Fork campaign begin:"
    for line in lines:
        if line.startswith(marker):
            started = True
            continue
        if not started or not line.startswith((b"AI trace ", b"Fork Lua fleet event complete:")):
            continue
        yield line
        match = re.fullmatch(rb"AI trace frame=(\d+) rng=\d+", line)
        if match:
            current = int(match[1])
            if frame is not None and current != frame + 1:
                raise ValueError(f"{path} jumped from {frame} to {current}")
            if current == stop:
                return
            frame = current
    raise ValueError(f"{path} never reached requested frame {stop}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--through", type=int, required=True)
    parser.add_argument("--restored", action="store_true")
    parser.add_argument("--startup-only", action="store_true",
                        help="Compare early player, fleet and RNG records before the first goal")
    args = parser.parse_args()
    counts = Counter()
    frame = None
    streams = (records(p, args.through, args.restored) for p in (args.reference, args.candidate))
    for i, (old, new) in enumerate(zip_longest(*streams), 1):
        if old != new:
            raise SystemExit(f"Mismatch at record {i} after frame {frame}\n{old!r}\n{new!r}")
        kind = "lua_fleet" if old.startswith(b"Fork Lua ") else old.split()[2].split(b"=")[0].decode("ascii")
        counts[kind] += 1
        if kind == "frame":
            frame = int(old.split()[2].split(b"=")[1])
    if not counts["player"] or not counts["frame"] or (args.startup_only and not counts["stats"]):
        raise SystemExit("Insufficient activity for this comparison")
    if not counts["goal"]:
        if not args.startup_only:
            raise SystemExit("No AI goals observed in this window")
        print("Startup comparison only. No AI goals observed.")
    print(f"Matched {sum(counts.values())} records through frame {frame} {dict(counts)}")


if __name__ == "__main__":
    main()
