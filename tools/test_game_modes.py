"""Smoke-test stock FoC and Revan's Revenge with Steam running in a private installation."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

from test_hyper_jump import close_fixture
from test_story_rewards import click, fixture_window, survival
from test_vulkan import checked_package, require, stage_install


ONSLAUGHT = "SANDBOX_MANDALORIANONSLAUGHT_REPUBLIC"
# The 1280x720 historical campaign picker appears when initialization pauses.
CHOICES = {"full": (526, 360), "no_intro": (664, 360), "sandbox": (526, 404)}
OUTER_RIM = "SANDBOX_OUTERRIMWARS_MANDALORIAN"
HISTORICAL = (
    OUTER_RIM,
    "SANDBOX_MANDALORIANTRIUMPH_REPUBLIC",
    "SANDBOX_MANDALORIANTRIUMPH_MANDALORIAN",
    "SANDBOX_COREASSAULT_MANDALORIAN",
    "SANDBOX_MANDALORIANONSLAUGHT_MANDALORIAN",
)
PROGRESSIVE = {
    "KNOWN_GALAXY_MEDIUM_REPUBLIC": ("EMPIRE", 1),
    "KNOWN_GALAXY_MEDIUM_SITH": ("REBEL", 0),
    "KNOWN_GALAXY_MEDIUM_MANDALORIANS": ("UNDERWORLD", 2),
}
CONQUEST = (
    "SANDBOX_CUSTOM_EMPIRE", "SANDBOX_CUSTOM_REBEL", "SANDBOX_CUSTOM_UNDERWORLD",
    "SANDBOX_FTGU_SITH", "SANDBOX_FTGU_REPUBLIC", "SANDBOX_FTGU_MANDALORIAN",
    *PROGRESSIVE,
)
INSTANT_ACTION = "SANDBOX_BATTLETEST"
STOCK_TUTORIALS = (
    "TUTORIAL_TWO", "TUTORIAL_THREE", "TUTORIAL_FOUR", "TUTORIAL_FIVE",
    "TUTORIAL_SIX", "TUTORIAL_SEVEN", "TUTORIAL_UNDERWORLD",
)
TACTICAL_STARTS = {"TUTORIAL_SIX": "land", "TUTORIAL_SEVEN": "space", INSTANT_ACTION: "space"}
STOCK_GALAXIES = tuple(
    f"SANDBOX_{galaxy}_{faction}"
    for galaxy in ("ORIGIN", "GATEWAYS", "EQUAL_FOOTING", "HEART_OF_THE_MAW", "RIM_WORLDS", "CLUSTERS")
    for faction in ("EMPIRE", "REBEL", "UNDERWORLD")
)
BATTLES = {"battle": "land", "control_battle": "land", "space": "space"}
# Stock skirmishes at 1280x720. Wait for the scoring event from each order
# before using the new building. The first barracks click pans the minimap.
STOCK_PRODUCTION = {
    "battle": (
        (((1224, 344), (1177, 416)), "produced REBEL_ANTI_VEHICLE_TURRET at REBEL_BUILD_PAD."),
        (((51, 552), (710, 283), (654, 269)), "produced R_GROUND_BARRACKS at R_GROUND_BARRACKS_BUILD_PAD."),
        (((725, 168), (414, 632)), "produced REBEL_INFANTRY_SQUAD at R_GROUND_BARRACKS."),
    ),
    "space": (
        (((845, 220), (360, 630)), "produced REBEL_X-WING_SQUADRON at SKIRMISH_REBEL_STAR_BASE_1."),
    ),
}


def select_zoomed_ship(proc, report, mod):
    # At 1280x720 the Ordo minimap marker centers its system. Stock starts
    # directly over Coruscant. Let the camera finish before clicking Fleet 1.
    if mod:
        click(proc, report, 200, 571)
        time.sleep(1.6)
        x, y = 650, 367
    else:
        x, y = 694, 361
        click(proc, report, x, y)
    win, window = fixture_window(proc, report)
    point = x + (y << 16)
    require(win.PostMessageW(window, 0x200, 0, point), "Planet hover failed")
    time.sleep(.25)
    require(win.PostMessageW(window, 0x20A, 120 << 16, point), "Planet zoom failed")
    time.sleep(2.2)
    # Release over the occupied icon. A continuous drag skips the selection callback.
    click(proc, report, 235, 84)


def check(exe, build, digest, mod, case, vulkan=False):
    folder = Path(tempfile.mkdtemp(dir=build, prefix="check-mode-"))
    root = folder / "EngineFork/FoC"
    root.mkdir(parents=True)
    label = ("RR" if mod else "FoC") + " " + case
    print(label, folder, flush=True)
    (folder / "package.txt").write_text(f"{digest}\n{label}\n")
    (root / "enhancements.ini").write_text(f"Enabled=1\nVerboseLogging=1\nVulkan={int(vulkan)}\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND="1", EAW_FORK_CAPTURE_FRAME="0")
    production = None if mod else STOCK_PRODUCTION.get(case)
    if production:
        env["EAW_FORK_MOUSE_INPUT"] = "1"
    choice = "no_intro" if case in HISTORICAL else case
    if case == "outer_rim_tutorial":
        campaign = OUTER_RIM
    elif case in CHOICES:
        campaign = ONSLAUGHT
    elif case in HISTORICAL + CONQUEST + STOCK_GALAXIES + STOCK_TUTORIALS or case == INSTANT_ACTION:
        campaign = case
    else:
        campaign = None
    if campaign:
        env.update(EAW_FORK_CAMPAIGN=campaign, EAW_FORK_CAMPAIGN_FRAMES="0",
                   EAW_FORK_MOUSE_INPUT="1", EAW_FORK_STORY_UPDATES="1")
    else:
        env["EAW_FORK_MENU_INPUT"] = case
    if case == "full":
        env["EAW_FORK_CAPTURE_CRAWL"] = "1"
    command = [exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"]
    if mod:
        command.append("STEAMMOD=3417277973")
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = folder / "mode.log"
    report = ""
    reached = selected = started = False
    zoom_clicked = False
    order = 0
    camera_frame = 0
    ordered = False
    with log.open("wb") as output:
        proc = subprocess.Popen(command, env=env, cwd=exe.parent, startupinfo=info,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=output, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 180
            while proc.poll() is None and time.monotonic() < deadline:
                time.sleep(.3)
                report = log.read_text(errors="replace")
                if "UNRESOLVED" in report or "probe failed" in report:
                    break
                logs = list((root / "logs").glob("verbose-*.log"))
                if not logs:
                    continue
                verbose = logs[0].read_text(errors="replace")
                if case in TACTICAL_STARTS:
                    kind = TACTICAL_STARTS[case]
                    _, event, loops = verbose.rpartition("[battle] EventReturned")
                    if not started and event and f"mode={kind} frame=0 " in loops:
                        time.sleep(.8)
                        click(proc, report, 798, 663)
                        started = True
                    frame = max(map(int, re.findall(rf"mode={kind} frame=(\d+)", loops)), default=0)
                    if case == INSTANT_ACTION:
                        # The target marker offers fighter and gunship targets.
                        # The mod uses the cinematic camera button to begin combat.
                        if started and not ordered and frame >= 180:
                            click(proc, report, 183, 124)
                            time.sleep(.5)
                            click(proc, report, 366, 626)
                            time.sleep(1)
                            click(proc, report, 415, 630)
                            ordered = True
                        if ordered and not selected and all(
                            f"produced IA_TEMPLATE_{unit}_TARGET at INSTANTACTION_MARKER_TARGET." in loops
                            for unit in ("FIGHTER", "GUNSHIP")
                        ):
                            click(proc, report, 104, 510)
                            selected = True
                            camera_frame = frame
                        reached = (selected and "Start_Interesting_Object_Cinematic" in loops and
                                   frame >= camera_frame + 120)
                    else:
                        reached = started and frame >= 90
                elif case in STOCK_GALAXIES or case in STOCK_TUTORIALS:
                    reached = "mode_frame=180 " in report
                elif case in CONQUEST:
                    # Progressive starts on a loader map. Validate the new
                    # campaign rather than counting the loader's own frames.
                    playing = verbose.rsplit("[campaign] initialized", 1)[-1]
                    reached = any(int(n) >= 330 for n in re.findall(r"mode=galactic frame=(\d+)", playing))
                    if case in PROGRESSIVE:
                        faction, index = PROGRESSIVE[case]
                        transition = rf"LOAD_CAMPAIGN selected=KNOWN_GALAXY_MEDIUM_ERA_[2-5]_{faction} faction={index}\b"
                        reached = (reached and verbose.count("[campaign] initialized") >= 2 and
                                   re.search(transition, verbose) is not None)
                elif choice in CHOICES or case == "outer_rim_tutorial":
                    if not selected and re.search(r"mode=galactic frame=214 .*mode_paused=1", verbose):
                        time.sleep(1)
                        point = (664, 404) if case == "outer_rim_tutorial" else CHOICES[choice]
                        click(proc, report, *point)
                        selected = True
                    if not selected:
                        continue
                    if case == "outer_rim_tutorial":
                        playing = verbose.rsplit("[campaign] initialized", 1)[-1]
                        reached = (f"LOAD_CAMPAIGN selected={OUTER_RIM}_TUTORIAL faction=2" in verbose and
                                   verbose.count("[campaign] initialized") >= 2 and any(
                                   int(n) >= 90 for n in re.findall(r"mode=galactic frame=(\d+)", playing)))
                    elif case == "full":
                        if not started and "[battle] EventReturned" in verbose and "mode=space frame=0 " in verbose:
                            time.sleep(.8)
                            click(proc, report, 798, 663)
                            started = True
                        reached = started and "Movie crawl: name=MANDALORIAN_ONSLAUGHT_CRAWL" in report and any(
                            int(n) >= 180 for n in re.findall(r"mode=space frame=(\d+)", verbose))
                    else:
                        reached = "mode_frame=360 " in report
                elif f"Menu input complete: {case} " in report:
                    # The menu background is also a space battle. Require the
                    # actual selected map to load before counting tactical ticks.
                    reached = True
                    if case in BATTLES:
                        _, event, loops = verbose.rpartition("[battle] EventReturned")
                        reached = event and "Skirmish battle ready:" in report and any(
                            int(n) >= 90 for n in re.findall(rf"mode={BATTLES[case]} frame=(\d+)", loops))
                        if reached and production:
                            points, completion = production[order]
                            if not ordered:
                                for point in points:
                                    click(proc, report, *point)
                                    time.sleep(.5)
                                ordered = True
                                continue
                            if completion in loops:
                                order += 1
                                ordered = False
                            reached = order == len(production)
                    elif case in ("story", "conquest", "tutorial_play"):
                        _, initialized, loops = verbose.rpartition("[campaign] initialized")
                        reached = initialized and any(
                            int(n) >= 90 for n in re.findall(r"mode=galactic frame=(\d+)", loops))
                if reached and case in ("SANDBOX_ORIGIN_EMPIRE", "SANDBOX_MANDALORIANONSLAUGHT_MANDALORIAN"):
                    if not zoom_clicked:
                        select_zoomed_ship(proc, report, mod)
                        zoom_clicked = True
                        deadline = min(deadline, time.monotonic() + 15)
                        continue
                    after = verbose.partition("Selected %s for drag")[2]
                    frames = re.findall(r"mode=galactic frame=(\d+)", after)
                    reached = bool(frames) and int(frames[-1]) > int(frames[0])
                if reached:
                    break
            if proc.poll() is None and "UNRESOLVED" not in report and "probe failed" not in report:
                close_fixture(proc, report)
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(reached and proc.returncode == 0 and all(marker in report for marker in
            ("Steam enabled=1", "phase=ShutdownReturned", "background=1"))
            and "UNRESOLVED" not in report and "probe failed" not in report, log)
    verbose = next((root / "logs").glob("verbose-*.log")).read_text(errors="replace")
    require("Galactic_Spawn_Unit -- Create returned NULL" not in verbose,
            f"Galactic unit creation failed in {label} ({folder})")
    require("EvaluateInGalacticContext | Evaluate_Perception: Error evaluating perception function" not in verbose,
            f"Galactic AI evaluation failed in {label} ({folder})")
    require("[exit] result=0 steam=1" in verbose and "missing=0" in verbose and
            not any(marker in verbose for marker in ("[guard]", "[crash]", "sync_error=1")), log)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("--revans-revenge", action="store_true", help="Include installed Workshop mod 3417277973")
    parser.add_argument("--vulkan", action="store_true")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    with tempfile.TemporaryDirectory(dir=build, prefix="modes-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        if args.revans_revenge:
            for case in (*CHOICES, *BATTLES, INSTANT_ACTION, "multiplayer", *HISTORICAL,
                         "outer_rim_tutorial", *CONQUEST):
                check(exe, build, digest, True, case, args.vulkan)
            for x, faction, name in ((423, 2, "MANDOLORIAN"), (346, 0, "REBEL"), (385, 1, "EMPIRE")):
                survival(exe, build, digest, x, faction, name, args.vulkan)
        for case in ("story", "conquest", "tutorial_play", *BATTLES, "multiplayer", *STOCK_GALAXIES, *STOCK_TUTORIALS):
            check(exe, build, digest, False, case, args.vulkan)
    print("Game modes passed", digest)


if __name__ == "__main__":
    main()

