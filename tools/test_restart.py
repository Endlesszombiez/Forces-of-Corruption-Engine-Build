"""Exercise the stock mod picker and two successive self-restarts with Steam running."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile
import time

from test_vulkan import checked_package, require, stage_install


def run(exe, profile, scenario, *args):
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_MENU_INPUT=scenario,
               EAW_FORK_CAPTURE_FRAME="0")
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / (scenario + ".log")
    print(log, flush=True)
    with log.open("wb") as output:
        result = subprocess.run([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60", *args],
                                cwd=exe.parent, env=env, startupinfo=info, timeout=180,
                                creationflags=subprocess.CREATE_NO_WINDOW, stdout=output, stderr=subprocess.STDOUT)
    report = log.read_text(errors="replace")
    require(result.returncode == 0 and "UNRESOLVED ORIGINAL" not in report and
            all(marker in report for marker in ("Steam enabled=1", "phase=ShutdownReturned", "background=1")),
            log)
    if scenario != "mods":
        require(f"Menu input complete: {scenario} " in report and "Restart launched:" not in report, log)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock game folder with corruption and GameData")
    parser.add_argument("--workshop", action="store_true", help="Also load the first installed FoC subscription")
    parser.add_argument("--selection-only", action="store_true",
                        help="Limit coverage to mod selection on fresh launches, no live renderer switch")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)

    def fresh():
        folder = Path(tempfile.mkdtemp(dir=build, prefix="check-restart-"))
        (folder / "package.txt").write_text(digest + "\n")
        return folder

    with tempfile.TemporaryDirectory(dir=build, prefix="restart-install-") as stage:
        exe = stage_install(args.game, Path(stage), package, digest)
        (exe.parent / "Mods/Local Test/Data").mkdir(parents=True)
        if args.workshop:
            folder = fresh()
            run(exe, folder, "mods_workshop")
            choice = folder / "EngineFork/FoC/next-mod.txt"
            saved = choice.read_text()
            require(saved.startswith("steam=") and saved[6:].isdigit(), choice)
            require("Mods startup: local= workshop=" + saved[6:] in run(exe, folder, "mods_base"), folder)
            require(choice.read_text() == "base", choice)
            require("Mods startup: local= workshop=0" in run(exe, folder, "enhancements"), folder)
            require(not choice.exists(), choice)
        folder = fresh()
        run(exe, folder, "mods_later")
        require("Mods startup: local=Local Test workshop=0" in run(exe, folder, "enhancements"), folder)
        require(not (folder / "EngineFork/FoC/next-mod.txt").exists(), folder)
        if args.selection_only:
            print("Fresh-launch mod selection passed.", digest)
            return
        require("Enhancements resumed:" in run(exe, fresh(), "restart_pause"), "Campaign did not resume")

        # The two children do not inherit test handles. Their startup log and the
        # final live toggle attest to a mod change followed by a renderer change.
        folder = fresh()
        root = folder / "EngineFork/FoC"
        require("Restart launched:" in run(exe, folder, "mods", "MODPATH=Mods/Previous"), folder)
        deadline = time.monotonic() + 150
        while time.monotonic() < deadline:
            startup = (root / "logs/startup.log").read_text(errors="replace")
            require("UNRESOLVED ORIGINAL" not in startup and "exception" not in startup, folder)
            if startup.count("Run_Game_ACT returned 0; Steam enabled=1") == 3:
                try:
                    with (root / "session.lock").open("rb"):
                        break
                except PermissionError:
                    pass
            time.sleep(.25)
        else:
            raise RuntimeError(f"Restart sequence did not finish in {folder}")
        settings = (root / "enhancements.ini").read_text()
        require("Vulkan=1" in settings and "FrameRate=1" in settings and not (root / "next-mod.txt").exists(), folder)
    print("Restart checks passed.", digest)


if __name__ == "__main__":
    main()
