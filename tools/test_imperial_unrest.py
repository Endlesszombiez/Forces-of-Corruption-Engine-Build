"""Exercise Imperial Unrest against a private copy of the Steam FoC installation."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

from test_hyper_jump import close_fixture, stock_xml
from test_vulkan import checked_package, probe, require, stage_install


def fixture(data):
    xml = data / "XML"
    xml.mkdir(exist_ok=True)
    constants = xml / "GAMECONSTANTS.XML"
    values = stock_xml(data / "Patch2.meg", constants.name)
    fiscal = b"<Fiscal_Cycle_Time_In_Secs>45.0"
    require(fiscal in values, "Missing stock fiscal cycle")
    constants.write_bytes(values.replace(fiscal, fiscal[:-4] + b"2.0"))
    campaign = xml / "CAMPAIGNS_UNDERWORLD_GC.XML"
    original = stock_xml(data / "config.meg", campaign.name)
    pos = original.index(b"<Starting_Forces> Empire, Coruscant,", original.index(b'Name="Sandbox_Origin_Empire"'))
    additions = b""
    for world, unit in (("Kuat", "Acclamator_Assault_Ship"), ("Anaxes", "Victory_Destroyer"),
                        ("Fresia", "Star_Destroyer"), ("Felucia", "Emperor_Palpatine_Team"),
                        ("Myrkr", "General_Veers_Team"), ("Corellia", "E_Ground_Light_Vehicle_Factory")):
        for name in ("E_Ground_Barracks", unit):
            additions += f"<Starting_Forces> Empire, {world}, {name} </Starting_Forces>\r\n".encode()
    campaign.write_bytes(original[:pos] + additions + original[pos:])
    return campaign


def campaign_run(exe, profile, case, marker):
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_CAMPAIGN="SANDBOX_ORIGIN_EMPIRE",
               EAW_FORK_CLICK_PLANETS="1", EAW_FORK_STORY_UPDATES="1", EAW_FORK_CAMPAIGN_FRAMES="0",
               EAW_FORK_SELECT_PLANETS="1", EAW_FORK_MOUSE_INPUT="1", EAW_FORK_UNREST="1")
    if case in ("save", "disabled"):
        env["EAW_FORK_DRAG_FLEET"] = "1"
    if case == "save":
        env.update(EAW_FORK_SAVE_DIALOG="1", EAW_FORK_SAVE_GAME="1", EAW_FORK_LOAD_GAME="1")
    elif case == "restore":
        env.update(EAW_FORK_SAVE_DIALOG="1", EAW_FORK_LOAD_GAME="1", EAW_FORK_RESTORE_EXISTING="1")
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
            until = time.monotonic() + 120
            while proc.poll() is None and time.monotonic() < until:
                report = log.read_text(errors="replace")
                # The generic load probe also tries a return journey. Its destination
                # is optional here. We need the next fiscal tick after the reload.
                if re.search(marker, report) or "probe failed" in report or (case != "restore" and "drag unavailable" in report):
                    close_fixture(proc, report)
                    break
                time.sleep(.35)
            proc.wait(timeout=30)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(proc.returncode == 0 and "UNRESOLVED ORIGINAL" not in report and "probe failed" not in report
            and re.search(marker, report) and all(s in report for s in
            ("Steam enabled=1", "phase=ShutdownReturned", "background=1")), log)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    build = Path(__file__).resolve().parents[1] / "build"
    game = parser.parse_args().game
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-unrest-"))
    (profile / "package.txt").write_text(digest + "\n")
    with tempfile.TemporaryDirectory(dir=build, prefix="unrest-install-") as private:
        exe = stage_install(game, Path(private), package, digest)
        ini = exe.with_name("ImperialUnrest.ini")
        report = campaign_run(exe, profile, "disabled", "Fork fleet drag arrival verified")
        require("Unrest day=" not in report and not ini.exists(), "Unrest active by default")
        probe(exe, profile, "menu", "unrest", "Direct3D 9", (1280, 720))
        require("BaseUnrest=4" in ini.read_text(), "Missing defaults")
        mod = fixture(exe.parent / "Data")
        ini.write_text("[General]\nBaseUnrest=20\n[Planets]\nCorellia=20\n")
        report = campaign_run(exe, profile, "occupation", "Unrest revolt planet=CORELLIA")
        require("Unrest selected planet report rendered" in report, "Missing selection overlay")
        require(re.search(r"Unrest transfer planet=CORELLIA destroyed=[12] ", report),
                "Uprising did not destroy a ground building")
        require(re.findall(r"planet=CORELLIA .*deadline=(\d+)", report)[-2:] == ["2", "1"],
                "Missing two-day warning")
        for world, match in (("KUAT", "orbit=0.500"), ("ANAXES", "orbit=0.250"),
                             ("FRESIA", "orbit=0.000"), ("FELUCIA", "emperor=1"),
                             ("MYRKR", "heroes=3"), ("CORUSCANT", "ground=10")):
            require(re.search("planet=" + world + " .*" + match, report), world)
        # Preserve the ordinary six-ship journey. Add one planet with a
        # nonzero score since the stock starting world has Palpatine present.
        original = stock_xml(exe.parent / "Data" / "config.meg", mod.name)
        pos = original.index(b"Empire, Coruscant, E_Ground_Barracks", original.index(b'Name="Sandbox_Origin_Empire"'))
        pos = original.index(b"</Starting_Forces>", pos) + len(b"</Starting_Forces>")
        mod.write_bytes(original[:pos] + b"<Starting_Forces> Empire, Myrkr, E_Ground_Barracks </Starting_Forces>" + original[pos:])
        ini.write_text("[General]\nBaseUnrest=1\nEnableSabotage=0\nEnablePlanetaryDefection=0\n")
        saved = campaign_run(exe, profile, "save", "Fork save dialog complete:")
        require("Fork save file verified" in saved, "Missing save")
        loaded = campaign_run(exe, profile, "restore", r"(?s)Fork load state restored:.*Unrest day=")
        require("Fork imported save snapshot" in loaded, "Missing imported slot")
        row = r"Unrest day=(\d+) planet=MYRKR before=(\d+) after=(\d+)"
        day, _, score = re.findall(row, saved.split("Fork save state snapshot:")[0])[-1]
        resumed, before, _ = re.findall(row, loaded.split("Fork load state restored:")[1])[0]
        require(int(resumed) == int(day) + 1 and int(score) > 0 and before == score,
                f"Unrest did not resume at day {day}, score {score}")


if __name__ == "__main__":
    main()
