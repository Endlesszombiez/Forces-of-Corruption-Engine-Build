"""Exercise LOAD_CAMPAIGN and LINK_TACTICAL with an installed Revan's Revenge subscription."""
import argparse
import ctypes
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

from test_hyper_jump import close_fixture
from test_vulkan import checked_package, require, stage_install


def fixture_window(proc, report):
    line = next(line for line in report.splitlines() if "Development D3D CreateDevice:" in line)
    window = ctypes.c_void_p(int(line.split("window=")[1].split()[0], 16))
    win = ctypes.windll.user32
    pid = ctypes.c_ulong()
    win.GetWindowThreadProcessId(window, ctypes.byref(pid))
    require(pid.value == proc.pid and not win.IsWindowVisible(window)
            and win.GetWindowLongW(window, -20) & 0x08000000, "Expected hidden fixture")
    return win, window


def click(proc, report, x, y):
    win, window = fixture_window(proc, report)
    for message, buttons in ((0x200, 0), (0x201, 1), (0x202, 0)):
        require(win.PostMessageW(window, message, buttons, x + (y << 16)), "Mouse input failed")
        time.sleep(.1)


def deploy_first_ship(proc, report):
    # Drag the first reinforcement into open space beside the station at 1280x720.
    click(proc, report, 235, 595)
    time.sleep(.6)
    win, window = fixture_window(proc, report)

    def post(message, buttons, x, y):
        require(win.PostMessageW(window, message, buttons, x + (y << 16)), "Reinforcement drag failed")
        time.sleep(.06)

    post(0x200, 0, 32, 139)
    post(0x201, 1, 32, 139)
    for step in range(1, 14):
        post(0x200, 1, 32 + 698 * step // 13, 139 + 191 * step // 13)
    time.sleep(.2)
    post(0x202, 0, 730, 330)


def survival(exe, build, digest, x, faction, scenario, vulkan=False):
    ship, base = {0: ("DRESHDAE_CORVETTE", "SITH"), 1: ("CORUSCANT_COURIER", "REPUBLIC"),
                  2: ("VERGEBUIR", "MANDOLORIANS")}[faction]
    built = f"produced {ship} at SURVIVAL_{base}_STARBASE."
    folder = Path(tempfile.mkdtemp(dir=build, prefix="check-survival-"))
    root = folder / "EngineFork/FoC"
    root.mkdir(parents=True)
    (folder / "package.txt").write_text(f"{digest}\n{scenario} faction={faction}\n")
    (root / "enhancements.ini").write_text(f"Enabled=1\nVerboseLogging=1\nVulkan={int(vulkan)}\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND="1", EAW_FORK_CAMPAIGN="SANDBOX_SURVIVAL_LOADER",
               EAW_FORK_CAMPAIGN_FRAMES="0", EAW_FORK_CAPTURE_FRAME="0", EAW_FORK_MOUSE_INPUT="1", EAW_FORK_STORY_UPDATES="1")
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = folder / "survival.log"
    print(scenario, log, flush=True)
    with log.open("wb") as output:
        proc = subprocess.Popen([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60",
                                 "STEAMMOD=3417277973"], cwd=exe.parent, env=env, startupinfo=info,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=output, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 100
            selected = started = ordered = deployed = False
            while proc.poll() is None and time.monotonic() < deadline:
                time.sleep(.2)
                report = log.read_text(errors="replace")
                if "probe failed" in report or "UNRESOLVED" in report:
                    break
                if not selected:
                    if "Fork story map resumed:" in report and "mode_frame=45 " in report:
                        click(proc, report, x, 631)
                        selected = True
                    continue
                verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
                if not started:
                    if "[battle] EventReturned" in verbose and "[loop] mode=space frame=0 " in verbose:
                        time.sleep(.8)
                        click(proc, report, 798, 663)  # Begin
                        started = True
                    continue
                frame = max(map(int, re.findall(r"mode=space frame=(\d+)", verbose)), default=0)
                if not ordered and frame >= 45:
                    click(proc, report, 560, 280)  # Primary starbase
                    time.sleep(.5)
                    click(proc, report, 367, 620)  # First ship
                    ordered = True
                elif ordered and not deployed and built in verbose:
                    time.sleep(.6)
                    deploy_first_ship(proc, report)
                    deployed = True
                elif deployed and "Initiating drag of reinforcement item" in verbose:
                    time.sleep(3)
                    break
                elif frame >= 1500:
                    break
            if proc.poll() is None:
                close_fixture(proc, log.read_text(errors="replace"))
                proc.wait(timeout=40)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(proc.returncode == 0 and started and "UNRESOLVED" not in report and "probe failed" not in report
            and all(m in report for m in ("Steam enabled=1", "phase=ShutdownReturned", "background=1")), log)
    verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
    expected = f"[story] LOAD_CAMPAIGN selected=SANDBOX_SURVIVAL_{scenario} faction={faction}"
    require(deployed and built in verbose and "Initiating drag of reinforcement item" in verbose,
            f"Survival production or reinforcements failed for {ship} in {log}")
    require(expected in verbose and verbose.count("[campaign] initialized") == 2
            and "[guard]" not in verbose and "[crash]" not in verbose and "sync_error=1" not in verbose
            and "[exit] result=0 steam=1" in verbose and "missing=0" in verbose
            and any(int(f) >= 180 for f in re.findall(r"mode=space frame=(\d+)", verbose)), log)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Steam game folder with corruption and GameData")
    parser.add_argument("--vulkan", action="store_true")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    with tempfile.TemporaryDirectory(dir=build, prefix="survival-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        for x, faction, scenario in ((423, 2, "MANDOLORIAN"), (346, 0, "REBEL"), (385, 1, "EMPIRE")):
            survival(exe, build, digest, x, faction, scenario, args.vulkan)
    print("Survival transitions passed", digest)


if __name__ == "__main__":
    main()
