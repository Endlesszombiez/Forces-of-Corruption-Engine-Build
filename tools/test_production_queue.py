"""Check tactical queue selection and cancellation in stock FoC and optional TR Instant Action."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

from test_story_rewards import click, close_fixture, fixture_window
from test_vulkan import checked_package, require, stage_install


def cancel(proc, report, x, y):
    win, window = fixture_window(proc, report)
    for message, buttons in ((0x200, 0), (0x204, 2), (0x205, 0)):
        require(win.PostMessageW(window, message, buttons, x + (y << 16)), "Right click failed")
        time.sleep(.1)


def check(exe, build, digest, tr=False, control=False, d3d9=False):
    running = subprocess.check_output(["tasklist", "/FI", "IMAGENAME eq StarWarsG.exe", "/NH"])
    require(b"starwarsg.exe" not in running.lower(), "Another game is active")
    label = ("tr" if tr else "base") + ("-queue-control" if control else "-queue-cancel")
    folder = Path(tempfile.mkdtemp(dir=build, prefix=f"check-{label}-"))
    print(label, folder, flush=True)
    root = folder / "EngineFork/FoC"
    root.mkdir(parents=True)
    (folder / "package.txt").write_text(f"{digest}\n{label}\n")
    (root / "enhancements.ini").write_text(f"Enabled=1\nVerboseLogging=1\nVulkan={int(not d3d9)}\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND="1", EAW_FORK_MOUSE_INPUT="1",
               EAW_FORK_CAPTURE_FRAME="0")
    command = [exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"]
    if tr:
        env.update(EAW_FORK_CAMPAIGN="CAMPAIGN_INSTANTACTION_EMPIREOFTHEHAND",
                   EAW_FORK_CAMPAIGN_FRAMES="0", EAW_FORK_STORY_UPDATES="1")
        command.append("STEAMMOD=1125571106")
        producer = (648, 417)
        buttons = [(366, 626), (415, 630)] * 2
        expected = ["FIGHTER", "GUNSHIP"] * 2
        pattern = r"produced IA_TEMPLATE_(\w+)_TARGET at INSTANTACTION_MARKER_TARGET\."
    else:
        env.update(EAW_FORK_MENU_INPUT="space", EAW_FORK_COMBAT="1")
        producer = (845, 220)
        buttons = [(360, 630)] * 3
        expected = ["REBEL_X-WING_SQUADRON"] * 3
        pattern = r"GameScoring -- (?!Easy AI ).*? produced (\S+) at SKIRMISH_REBEL_STAR_BASE_1\."
    if not control:
        del expected[1]
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = folder / "queue.log"
    report = ""
    begun = ordered = settled = False
    with log.open("wb") as out:
        proc = subprocess.Popen(command, cwd=exe.parent, env=env, startupinfo=info,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=out, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 145
            while proc.poll() is None and time.monotonic() < deadline:
                time.sleep(.25)
                report = log.read_text(errors="replace")
                if "UNRESOLVED" in report or "probe failed" in report:
                    break
                logs = list((root / "logs").glob("verbose-*.log"))
                if not logs or (not tr and "Skirmish battle ready:" not in report):
                    continue
                play = logs[0].read_text(errors="replace").rpartition("[battle] EventReturned")[2]
                ticks = re.findall(r"mode=space frame=(\d+)", play)
                if not ticks:
                    continue
                frame = int(ticks[-1])
                if tr and not begun:
                    time.sleep(.9)
                    click(proc, report, 798, 663)
                    begun = True
                # The stock combat probe selects all units once after startup.
                # Let it finish before picking the station or it can steal selection.
                if not tr and "Combat units selected" not in report.partition("Skirmish battle ready:")[2]:
                    continue
                if not ordered and frame >= (20 if tr else 120):
                    click(proc, report, *producer)
                    time.sleep(.4)
                    for point in buttons:
                        click(proc, report, *point)
                    # Select the active order's producer before cancelling the next order.
                    # TR targets use the blue upgrade row. Stock fighters use the orange unit row.
                    click(proc, report, 317 if tr else 654, 552)
                    if not control:
                        cancel(proc, report, 380 if tr else 716, 551)
                    if not tr:
                        click(proc, report, 46, 510)
                    ordered = True
                    start = frame
                # Run past the completion time of the entire uncancelled queue.
                if ordered and frame >= start + (500 if tr else 1550):
                    settled = True
                    break
            if proc.poll() is None and "UNRESOLVED" not in report and "probe failed" not in report:
                close_fixture(proc, report)
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
    backend = "Direct3D 9" if d3d9 else "Vulkan"
    require(f"Graphics backend: {backend}" in report, log)
    require(proc.returncode == 0 and settled and "phase=ShutdownReturned" in report
            and "background=1" in report and "Steam enabled=1" in report and "UNRESOLVED" not in report
            and "[exit] result=0 steam=1" in verbose and "missing=0" in verbose and not any(
                tag in verbose for tag in ("[guard]", "[crash]", "sync_error=1", "[lua error]")), log)
    produced = re.findall(pattern, verbose.rpartition("[battle] EventReturned")[2])
    require(produced == expected, f"{log} expected {expected}, got {produced}")
    print("PASS", label, frame, produced, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("--tr", action="store_true", help="also check Thrawn's Revenge")
    parser.add_argument("--d3d9", action="store_true")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    with tempfile.TemporaryDirectory(dir=build, prefix="queue-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        for tr in ([False, True] if args.tr else [False]):
            for control in (True, False):
                check(exe, build, digest, tr, control, args.d3d9)
