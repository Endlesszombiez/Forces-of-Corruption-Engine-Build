"""Exercise Underworld planet tooltips, information and mission dialogs on stock Gateways."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile
import time

from test_hyper_jump import close_fixture
from test_vulkan import checked_package, require, stage_install


def check(exe, build, digest, case, settings, backend):
    profile = Path(tempfile.mkdtemp(dir=build, prefix=f"check-corruption-{case}-"))
    (profile / "package.txt").write_text(digest + "\n")
    root = profile / "EngineFork/FoC"
    root.mkdir(parents=True)
    if settings:
        (root / "enhancements.ini").write_text(settings, encoding="ascii")
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    # Story startup supplies Silri for the first mission. The second must remain locked.
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_CAMPAIGN_FRAMES="0",
               EAW_FORK_CAMPAIGN="SANDBOX_GATEWAYS_UNDERWORLD", EAW_FORK_STORY_UPDATES="1",
               EAW_FORK_SELECT_PLANETS="1", EAW_FORK_CORRUPTION_INFO="1", EAW_FORK_REQUIREMENT_TEXT="1")
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / "campaign.log"
    print(log, flush=True)
    marker = "stage=UpdateReturned updates=190 "
    with log.open("wb") as output:
        proc = subprocess.Popen([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"],
                                cwd=exe.parent, env=env, startupinfo=info, creationflags=subprocess.CREATE_NO_WINDOW,
                                stdout=output, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 180
            while proc.poll() is None:
                require(time.monotonic() < deadline, f"Timeout in {log}")
                report = log.read_text(errors="replace")
                if marker in report:
                    close_fixture(proc, report)
                    break
                time.sleep(.25)
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    expected = ("background=1", "ambiguous=0", f"Graphics backend: {backend}",
                "Fork planet selection complete: selections=2 verified=2", "Fork corruption badge verified: choices=2",
                "Fork corruption closed:", "available=1 locked=1 events_added=0", "Fork Defiler closed:",
                marker, "device_refs=0", "phase=ShutdownReturned", "Steam enabled=1")
    require(proc.returncode == 0 and "UNRESOLVED ORIGINAL" not in report and "probe failed" not in report
            and report.count("Fork requirement text:") == 3 and all(s in report for s in expected), log)
    if settings:
        driver = (root / "StarWarsG_vulkan.log").read_text(errors="replace")
        require("HD UI scale: 110%" in report and "err:" not in driver and "unhandled opcode:" not in driver, log)
        verbose, = (root / "logs").glob("verbose-*.log")
        require("missing=0" in verbose.read_text(errors="replace"), verbose)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock directory containing corruption and GameData")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    with tempfile.TemporaryDirectory(dir=build, prefix="corruption-install-") as private:
        exe = stage_install(args.game, Path(private), package, digest)
        check(exe, build, digest, "default", "", "Direct3D 9")
        check(exe, build, digest, "enhanced",
              "Enabled=1\nFrameRate=1\nVulkan=1\nUIScaling=1\nUIScalePercent=110\n"
              "ModelViewer=1\nHDArt=1\nVerboseLogging=1\nHyperJumping=1\n", "Vulkan")
    print("Planet corruption checks passed.")


if __name__ == "__main__":
    main()
