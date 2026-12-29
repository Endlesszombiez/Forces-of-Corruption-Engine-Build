"""Run an isolated, hidden Equal Footing test with optional extra planets."""
import argparse
import ctypes
import os
from pathlib import Path
import re
import statistics
import struct
import subprocess
import tempfile
import time

from test_vulkan import checked_package, require, stage_install


def member(archive, filename):
    # Classic stock MEG index. Only read the needed XML from the staged copy.
    with archive.open("rb") as stream:
        names, records = struct.unpack("<II", stream.read(8))
        paths = [stream.read(int.from_bytes(stream.read(2), "little")).upper() for _ in range(names)]
        wanted = ("DATA\\XML\\" + filename + ".XML").encode()
        for _, _, size, start, index in struct.iter_unpack("<5I", stream.read(20 * records)):
            if paths[index] == wanted:
                stream.seek(start)
                return stream.read(size).decode("latin1").replace("\r", "")
    raise ValueError(f"Missing stock member {filename} in {archive}")


def expand(data, count, large):
    # Refuse to overwrite even a staged mod. Keep all stock locations, routes
    # and forces. Give each additional Empire world a garrison and a ship.
    xml = data / "XML"
    xml.mkdir()
    planets = member(data / "Patch2.meg", "PLANETS")
    campaign = member(data / "Config.meg", "CAMPAIGNS_UNDERWORLD_GC")
    start = campaign.index('<Campaign Name="Sandbox_Equal_Footing_Empire">')
    end = campaign.index("</Campaign>", start)
    template = re.search(r'<Planet Name="Abregado_Rae">.*?</Planet>', planets, re.S)[0]
    positions = [(float(x), float(y)) for x, y in re.findall(
        r"<Galactic_Position>\s*([-\d.]+),\s*([-\d.]+),", planets)]
    grid = [(x, y) for y in range(-480, 481, 60) for x in range(-660, 661, 60)
            if all((x - a)**2 + (y - b)**2 >= 45**2 for a, b in positions)]
    grid.sort(key=lambda xy: xy[0]**2 + xy[1]**2)
    require(len(grid) >= count - 55, "Not enough distinct positions")
    names, clones, forces = [], [], []
    if large:
        units = member(data / "Config.meg", "SPACEUNITSCAPITAL")
        ship = re.search(r'<SpaceUnit\s+Name\s*=\s*"Star_Destroyer".*?</SpaceUnit>', units, re.S | re.I)
        require(ship and "<Population_Value>4</Population_Value>" in ship[0], "Unexpected population")
    for i, (x, y) in enumerate(grid[:count - 55]):
        name = f"ScalePlanet{i:03d}"
        names.append(name)
        copy = template.replace('Name="Abregado_Rae"', f'Name="{name}"', 1)
        clones.append(re.sub(r"<Galactic_Position>.*?</Galactic_Position>",
                             f"<Galactic_Position>{x}, {y}, 10</Galactic_Position>", copy))
        forces.append(f"<Starting_Forces> Empire, {name}, Imperial_Stormtrooper_Squad </Starting_Forces>")
        heavy = i < large
        unit = "Star_Destroyer" if heavy else "Acclamator_Assault_Ship"
        forces.extend([f"<Starting_Forces> Empire, {name}, {unit} </Starting_Forces>"] *
                      (1250 if heavy else 1))
    section = campaign[start:end].replace("</Locations>", ", " + ", ".join(names) + "</Locations>", 1)
    require(names[-1] in section, "Missing Equal Footing locations")
    campaign = campaign[:start] + section + "\n".join(forces) + "\n" + campaign[end:]
    planets = planets.replace("</Planets>", "\n".join(clones) + "\n</Planets>", 1)
    (xml / "PLANETS.XML").write_text(planets, encoding="latin1")
    (xml / "CAMPAIGNS_UNDERWORLD_GC.XML").write_text(campaign, encoding="latin1")


def proximity_check(data):
    """Add a listener to the staged Empire story, after its normal start event."""
    xml = data / "XML"
    xml.mkdir(exist_ok=True)
    story = member(data / "Config.meg", "STORY_SANDBOX_56_EMPIRE")
    require(story.count("</Story>") == 1, "Unexpected stock Empire plot")
    event = """<Event Name="Check_Unit_Proximity">
        <Event_Type>STORY_UNIT_PROXIMITY</Event_Type>
        <Event_Param1>Acclamator_Assault_Ship</Event_Param1>
        <Event_Param2>Coruscant</Event_Param2>
        <Event_Param3>1000000</Event_Param3>
        <Story_Dialog>Dialog_Expansion_GC_Solo</Story_Dialog>
        <Story_Chapter>12</Story_Chapter>
        <Story_Tag>Check_Proximity_Tag</Story_Tag>
        <Prereq>Universal_Story_Start</Prereq>
    </Event>
    </Story>"""
    with (xml / "STORY_SANDBOX_56_EMPIRE.XML").open("x", encoding="latin1") as output:
        output.write(story.replace("</Story>", event))


def summarize(report, frames, all_phases=False):
    if all_phases:
        story = [int(x) / 1e6 for x in re.findall(r"Fork scale phases: .* story=(\d+) ", report)[:frames]]
        require(len(story) == frames, "Incomplete story timing sample")
        if frames >= 2:
            print(f"story ms, samples 2-{frames} median {statistics.median(story[1:]):.3f} "
                  f"worst {max(story[1:]):.3f}")
    # By default the engine reports phases only on updates taking at least 30 ms.
    # Pair each sample with its actual update number, not its ordinal here.
    phases = (r"Fork scale phases: cycles=(\d+) events=\d+ cull=(\d+) .*\n"
              r"Fork scale update: ns=(\d+)\nFork campaign loop: stage=UpdateReturned updates=(\d+) ")
    slow = [(int(cull), int(frame), int(total), int(cycles))
            for cycles, cull, total, frame in re.findall(phases, report) if int(frame) <= frames]
    if slow:
        cull, frame, total, cycles = max(slow)
        print(f"Largest reported cull phase {cull / 1e6:.2f} ms at update {frame}, "
              f"whole update {total / 1e6:.2f} ms and {cycles / 1e6:.2f} M main-thread cycles")
    for stage in ("update", "render"):
        values = [int(x) / 1e6 for x in re.findall(rf"Fork scale {stage}: ns=(\d+)", report)[:frames]]
        if stage == "update":
            require(len(values) == frames, "Incomplete update sample")
        if len(values) < 2:
            continue
        rest = sorted(values[1:])
        p95 = rest[(95 * len(rest) - 1) // 100]
        print(f"{stage} ms, first {values[0]:.2f}, samples 2-{len(values)} "
              f"median {statistics.median(rest):.2f} p95 {p95:.2f} worst {rest[-1]:.2f}")


def run(exe, profile, args):
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_SCALE_TIMING="1",
               EAW_FORK_CAMPAIGN="SANDBOX_EQUAL_FOOTING_EMPIRE", EAW_FORK_CAMPAIGN_FRAMES="0")
    if args.story_updates:
        env["EAW_FORK_STORY_UPDATES"] = "1"
        env["EAW_FORK_SCALE_ALL_PHASES"] = "1"
    if args.trace:
        env["EAW_FORK_AI_TRACE"] = "1"
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / "campaign.log"
    marker = f"stage=UpdateReturned updates={args.frames} "
    with log.open("wb") as output:
        proc = subprocess.Popen([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"],
                                cwd=exe.parent, env=env, startupinfo=info, stdout=output,
                                stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            deadline = time.monotonic() + args.timeout
            with log.open("r", errors="replace") as reader:
                window = None
                pending = ""
                while proc.poll() is None:
                    require(time.monotonic() < deadline, f"Timed out, see {log}")
                    lines = (pending + reader.read()).split("\n")
                    pending = lines.pop()
                    for line in lines:
                        if "Development D3D CreateDevice:" in line:
                            window = int(line.split("window=")[1].split()[0], 16)
                        if "Fork campaign initialized:" in line:
                            print(line, flush=True)
                            require(f" nodes={args.planets} " in line, "Unexpected planet count")
                    if any(marker in line for line in lines):
                        win = ctypes.windll.user32
                        hwnd, pid = ctypes.c_void_p(window), ctypes.c_ulong()
                        win.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
                        require(proc.pid == pid.value and not win.IsWindowVisible(hwnd) and
                                win.GetWindowLongW(hwnd, -20) & 0x08000000, "Unexpected game window")
                        require(win.PostMessageW(hwnd, 0x10, 0, 0), "Failed to request close")
                        break
                    time.sleep(0.25)
            proc.wait(timeout=90)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(proc.returncode == 0 and "UNRESOLVED ORIGINAL" not in report and "probe failed" not in report
            and all(token in report for token in (marker, "Steam enabled=1", "background=1",
                    "phase=ShutdownReturned", f" nodes={args.planets} ")), log)
    if args.proximity_check:
        events = re.findall(r"Fork story summary begin: event=(\S+)", report)
        delivered = re.findall(r"Fork story summary delivered: count=(\d+) frame=(\d+)", report)
        require(events[:2] == ["Universal_Story_Start", "Check_Unit_Proximity"]
                and events.count("Check_Unit_Proximity") == 1
                and delivered[:2] == [("1", "2"), ("2", "2")], "Unexpected story order or frame")
    summarize(report, args.frames, args.story_updates)
    counts = dict(re.findall(r"Fork scale type: name=(\S+) count=(\d+)", report))
    require(all(counts.get(f"SCALEPLANET{i:03d}") == "1" for i in range(args.planets - 55)),
            "Missing generated worlds in the live registry")
    require(int(counts["ACCLAMATOR_ASSAULT_SHIP"]) == 19 + args.planets - 55 - args.large,
            "Unexpected number of Acclamators")
    require(int(counts.get("STAR_DESTROYER", 0)) == 1250 * args.large, "Unexpected Star Destroyer count")
    if args.trace:
        fleets = re.findall(r"AI trace stats frame=0 fleets=(\d+) ", report)
        require(len(fleets) == 8 and sum(map(int, fleets)) == args.planets, "Opening player fleet count")
        require(f"AI trace frame={args.frames} " in report, "Incomplete AI trace")
    print(f"Passed {args.frames} updates, {counts['GALACTIC_FLEET']} fleet objects, "
          f"{1250 * args.large} added Star Destroyers")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock FoC installation containing both Data trees")
    parser.add_argument("--planets", type=int, default=55)
    parser.add_argument("--large", type=int, default=0, help="New planets with 5,000 population of ships")
    parser.add_argument("--frames", type=int, default=180)
    parser.add_argument("--trace", action="store_true")
    parser.add_argument("--story-updates", action="store_true",
                        help="Deliver story events in the hidden campaign and time every update")
    parser.add_argument("--proximity-check", action="store_true",
                        help="Enable story updates and test a disposable unit proximity trigger")
    parser.add_argument("--timeout", type=int, default=360)
    args = parser.parse_args()
    if args.proximity_check:
        require(args.frames >= 2, "The proximity check needs at least two updates")
        args.story_updates = True
    require(55 <= args.planets <= 350 and 0 <= args.large <= args.planets - 55, "Invalid fixture size")
    require(args.frames > 0 and args.timeout > 0, "Need positive frames and timeout")
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-galaxy-"))
    print(profile, digest, flush=True)
    (profile / "package.txt").write_text(f"{digest}\n{args!r}\n")
    with tempfile.TemporaryDirectory(dir=build, prefix="galaxy-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        if args.planets > 55:
            expand(exe.parent / "Data", args.planets, args.large)
        if args.proximity_check:
            proximity_check(exe.parent / "Data")
        run(exe, profile, args)


if __name__ == "__main__":
    main()
