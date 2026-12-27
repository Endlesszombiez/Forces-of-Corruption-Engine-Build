"""Test Hyper Jumping in a disposable stock FoC installation with Steam running."""
import argparse
import ctypes
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import time

from test_vulkan import checked_package, probe, require, stage_install


def stock_xml(archive, name):
    with archive.open("rb") as stream:
        names, entries = struct.unpack("<II", stream.read(8))
        paths = [stream.read(int.from_bytes(stream.read(2), "little")) for _ in range(names)]
        for _, _, size, offset, index in struct.iter_unpack("<5I", stream.read(entries * 20)):
            if paths[index].upper() == f"DATA\\XML\\{name}".upper().encode():
                stream.seek(offset)
                return stream.read(size)
    raise ValueError(f"Missing stock {name}")


def hero_fixture(data, delay=14, retry=False):
    # The ordinary campaign starts with six ships in the Coruscant badge.
    # Replace one with Piett and schedule a real story ownership change.
    xml = data / "XML"
    xml.mkdir(exist_ok=True)
    campaign = xml / "CAMPAIGNS_UNDERWORLD_GC.XML"
    story = xml / "Story_Sandbox_21U_Empire.XML"
    original = stock_xml(data / "config.meg", campaign.name)
    pos = original.index(b"Empire, Coruscant, Broadside_Class_Cruiser",
                         original.index(b'Name="Sandbox_Origin_Empire"'))
    campaign.write_bytes(original[:pos] + original[pos:].replace(
        b"Broadside_Class_Cruiser", b"Accuser_Star_Destroyer", 1))
    event = (b'<Event Name="Test_Conquest"><Event_Type>STORY_ELAPSED</Event_Type>'
             b'<Event_Param1>%d</Event_Param1><Reward_Type>CHANGE_OWNER</Reward_Type>'
             b'<Reward_Param1>Bothawui</Reward_Param1><Reward_Param2>Empire</Reward_Param2>'
             b'</Event>\r\n') % delay
    if retry:
        event += (event.replace(b"Test_Conquest", b"Test_Second_Conquest")
                  .replace(b"Bothawui", b"Ryloth")
                  .replace(b"<Event_Param1>%d" % delay, b"<Event_Param1>%d" % (delay + 3)))
    story.write_bytes(stock_xml(data / "config.meg", story.name).replace(b"</Story>", event + b"</Story>"))


def close_fixture(proc, report):
    line = next(line for line in report.splitlines() if "Development D3D CreateDevice:" in line)
    handle = ctypes.c_void_p(int(line.split("window=")[1].split()[0], 16))
    win = ctypes.windll.user32
    pid = ctypes.c_ulong()
    win.GetWindowThreadProcessId(handle, ctypes.byref(pid))
    require(pid.value == proc.pid and not win.IsWindowVisible(handle)
            and win.GetWindowLongW(handle, -20) & 0x08000000, "Expected hidden, non-activating fixture")
    require(win.PostMessageW(handle, 0x10, 0, 0), "WM_CLOSE failed")


def campaign(exe, profile, case, settings, marker, odds):
    exe.with_name("HyperJumping.ini").write_text(settings, encoding="ascii")
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_CAMPAIGN="SANDBOX_ORIGIN_EMPIRE",
               EAW_FORK_CLICK_PLANETS="1", EAW_FORK_STORY_UPDATES="1", EAW_FORK_CAMPAIGN_FRAMES="0",
               EAW_FORK_SELECT_PLANETS="1", EAW_FORK_DRAG_FLEET="1", EAW_FORK_MOUSE_INPUT="1")
    if case == "retry":
        env["EAW_FORK_HYPER_JUMP"] = "loss"
    elif case == "save":
        env.update(EAW_FORK_HYPER_JUMP="loss", EAW_FORK_SAVE_DIALOG="1", EAW_FORK_SAVE_GAME="1")
    elif case == "restore":
        del env["EAW_FORK_DRAG_FLEET"]
        env.update(EAW_FORK_HYPER_JUMP="restore", EAW_FORK_SAVE_DIALOG="1",
                   EAW_FORK_LOAD_GAME="1", EAW_FORK_RESTORE_EXISTING="1")
    elif case != "normal":
        env["EAW_FORK_HYPER_JUMP"] = case
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / f"{case}.log"
    print(log, flush=True)
    with log.open("wb") as output:
        proc = subprocess.Popen([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"],
                                cwd=exe.parent, env=env, startupinfo=info, stdout=output,
                                stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            until = time.monotonic() + 180
            while proc.poll() is None and time.monotonic() < until:
                report = log.read_text(errors="replace")
                if marker in report or "drag unavailable" in report or "probe failed" in report:
                    close_fixture(proc, report)
                    break
                time.sleep(.35)
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(proc.returncode == 0 and "UNRESOLVED ORIGINAL" not in report and "probe failed" not in report
            and all(s in report for s in (marker, "Steam enabled=1", "phase=ShutdownReturned", "background=1")), log)
    if odds:
        require(f"Fork jump prompt {odds}" in report and report.count("Fork jump prompt") == 1, log)
    else:
        require("Fork jump prompt" not in report, log)
    require(report.count("Hyper jump fleet=") == int(case in ("loss", "success", "hero", "save", "retry")), log)
    if case == "retry":
        require("pending hero=ACCUSER_STAR_DESTROYER" in report and "Fork jump loss verified" in report
                and "hero return scheduled" not in report
                and report.count("Hyper jump hero roll planet=BOTHAWUI chance=0 returned=0") == 1
                and report.count("Hyper jump hero roll planet=RYLOTH chance=0 returned=0") == 1, log)
    if case == "save":
        require("pending hero=ACCUSER_STAR_DESTROYER" in report and "hero return scheduled" not in report
                and "Fork save file verified" in report and "Fork jump loss verified" in report, log)
    if case == "restore":
        require("Fork jump restored pending hero" in report
                and report.count("Hyper jump hero return scheduled") == 1, log)
    if case == "hero":
        require("pending hero=ACCUSER_STAR_DESTROYER" in report
                and report.count("Hyper jump hero return scheduled") == 1, log)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock directory containing corruption and GameData")
    build = Path(__file__).resolve().parents[1] / "build"
    game = parser.parse_args().game
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-jump-"))
    (profile / "package.txt").write_text(digest + "\n")
    with tempfile.TemporaryDirectory(dir=build, prefix="jump-install-") as private:
        exe = stage_install(game, Path(private), package, digest)
        campaign(exe, profile, "disabled", "LossPercent=100", "Fork jump disabled verified", None)
        exe.with_name("HyperJumping.ini").unlink()
        probe(exe, profile, "menu", "hyper_jump", "Direct3D 9", (1280, 720))
        require("LossPercent=75" in exe.with_name("HyperJumping.ini").read_text(), "Missing defaults")
        campaign(exe, profile, "cancel", "LossPercent=101\nHeroReturnPercent=bad",
                 "Fork jump cancel verified", "loss=75 arrival=25 hero=5")
        campaign(exe, profile, "loss", "LossPercent=100\nHeroReturnPercent=100",
                 "Fork jump loss verified", "loss=100 arrival=0 hero=100")
        campaign(exe, profile, "success", "ArrivalPercent=100\nHeroReturnPercent=0",
                 "Fork fleet drag arrival verified", "loss=0 arrival=100 hero=0")
        campaign(exe, profile, "normal", "LossPercent=100", "Fork fleet drag arrival verified", None)
        hero_fixture(exe.parent / "Data")
        campaign(exe, profile, "hero", "LossPercent=100\nHeroReturnPercent=100",
                 "Fork jump hero returned planet=BOTHAWUI", "loss=100 arrival=0 hero=100")
        # Guarantee misses on both captures. The first must leave Piett eligible.
        hero_fixture(exe.parent / "Data", retry=True)
        campaign(exe, profile, "retry", "LossPercent=100\nHeroReturnPercent=0",
                 "Hyper jump hero roll planet=RYLOTH", "loss=100 arrival=0 hero=0")
        # Save before the capture. The next process must honor the original rate
        # even with the return rate changed to zero before loading.
        hero_fixture(exe.parent / "Data", delay=50)
        campaign(exe, profile, "save", "LossPercent=100\nHeroReturnPercent=100",
                 "Fork save dialog complete:", "loss=100 arrival=0 hero=100")
        campaign(exe, profile, "restore", "HeroReturnPercent=0",
                 "Fork jump restored hero returned planet=BOTHAWUI", None)


if __name__ == "__main__":
    main()
