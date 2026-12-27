"""Run isolated visual fidelity checks on the verified package with Steam running."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile
import time

from test_hyper_jump import close_fixture
from test_models import expand, model
from test_vulkan import checked_package, probe, require, stage_install

AA = "ExplicitMSAA=1\nSamples=4\n"
AF = "WorldFiltering=1\nAnisotropy=8\n"
DETAIL = "UnitDetail=1\n"
WATER = "HDWater=1\n"
LIGHT = "EnhancedLighting=1\n"
ALL = AA + AF + DETAIL + WATER + LIGHT


def profile(directory, name, digest, settings):
    folder = Path(tempfile.mkdtemp(dir=directory, prefix=f"check-{name}-"))
    (folder / "package.txt").write_text(digest + "\n")
    root = folder / "EngineFork/FoC"
    root.mkdir(parents=True)
    (root / "enhancements.ini").write_text("Enabled=1\n" + settings)
    return folder


def surfaces(report, samples, width, height):
    size = f"{width}x{height} samples={samples}"
    require(f"Fidelity backbuffer: requested={samples} actual={samples} " in report and
            f"Capture surfaces: color={size} depth={size}" in report,
            f"Expected {samples} samples on both surfaces at {width}x{height}")


def region(path):
    # Opaque interior of the model stage at 1080p, excluding labels, controls,
    # FPS and animated menu background. Captures are top-down BGRA bitmaps.
    data = path.read_bytes()
    require(struct.unpack_from("<ii", data, 18) == (1920, -1080), path)
    offset = struct.unpack_from("<I", data, 10)[0]
    return b"".join(data[offset + 4*(y*1920+750):offset + 4*(y*1920+1580)] for y in range(315, 857))


def viewer(exe, folder, name, vk=True):
    probe(exe, folder, name, "fidelity", "Vulkan" if vk else "Direct3D 9", (1920, 1080))
    report = (folder / f"{name}.log").read_text(errors="replace")
    surfaces(report, 4, 1920, 1080)
    require("World filtering: 8x effect=MESHBUMPCOLORIZE" in report and
            "device_refs=0" in report and "Built-in " not in report, folder)
    labels = re.findall(r"Fidelity capture: (\S+).*?capture: frame=(\d+)", report, re.S)
    pixels = {label: region(folder / f"{name}-campaign-frame-{n}.bmp") for label, n in labels}
    for a, b in (("hull-material", "hull-studio"), ("hull-material", "hull-team"),
                 ("fighter-low", "fighter-high"), ("walker-start", "walker-animation"),
                 ("walker-bind", "walker-start"), ("capital-hull", "capital-assembled")):
        changes = sum(x != y for x, y in zip(pixels[a][::4], pixels[b][::4]))
        require(changes > 100, f"{a} and {b} changed only {changes} pixels in {folder}")
    return report, pixels


def mesh(archive, name, slot):
    data = model(archive, name)
    pos = 0
    while pos < len(data):
        kind, word = struct.unpack_from("<II", data, pos)
        end = pos + 8 + (word & 0x7fffffff)
        if kind == 0x400 and data.startswith(slot + b"\0", pos + 16):
            return expand(data[pos:end])
        pos = end
    raise ValueError(slot)


def packs(exe, directory, digest, baseline):
    # Only called on the temporary installation. Use one named, visibly
    # reshaped hull and one unmatched part landing on a hidden X-wing helper.
    root = exe.parent
    hd = root / "HD3D"
    hull = bytearray(mesh(root.parent / "GameData/Data/models.meg", "EV_TARTANCRUISER", b"EV_TartanCruiser01"))
    start = hull.index(struct.pack("<II", 0x10007, 144 * 65537)) + 8
    for at in range(start, start + 144 * 65537, 144):
        struct.pack_into("<f", hull, at, struct.unpack_from("<f", hull, at)[0] * 1.5)
    helper = mesh(root / "Data/models.meg", "RV_XWING", b"engines").replace(b"engines\0", b"unknown\0", 1)
    fixtures = {hd / "ev_tartancruiser/test.alo": hull, hd / "rv_xwing/test.alo": helper}
    settings = "ModelViewer=1\nFrameRate=1\nVulkan=1\n" + AA + AF
    for path, data in fixtures.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("xb") as out:
            out.write(data)
    try:
        folder = profile(directory, "pack", digest, settings + "HDArt=1\n")
        log, pixels = viewer(exe, folder, "pack")
        require("Viewer binding: ev_tartancruiser Slot: EV_TartanCruiser01" in log and
                "Viewer binding: rv_xwing Hidden at this LOD: Fallback: engines" in log and
                "Preview: rv_xwing LOD=-1 max=2 HD=0" in log, folder)
        require(pixels["hull-material"] != pixels["hull-stock"] == baseline["hull-material"]
                and pixels["fighter-high"] == baseline["fighter-high"], "HD visibility mismatch")
    finally:
        for path in fixtures:
            path.unlink()
    texture = root / "Data/Art/Textures/EV_TartanCruiser.TGA"
    texture.parent.mkdir(parents=True, exist_ok=True)
    with texture.open("xb") as out:
        out.write(struct.pack("<BBB9xHHBB", 0, 0, 2, 128, 128, 32, 40) + b"\xff\x00\xff\xff"*16384)
    try:
        folder = profile(directory, "loose", digest, settings)
        _, pixels = viewer(exe, folder, "loose")
        image = pixels["hull-material"]
        require(sum(r > 110 and g < 40 and b > 110 for b, g, r in zip(image[::4], image[1::4], image[2::4]))
                > 1000, "Loose TGA did not override archived DDS in preview")
    finally:
        texture.unlink()


def play(exe, folder, name, marker, **options):
    env = {k: v for k, v in os.environ.items() if not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(folder), EAW_DEV_BACKGROUND="1", **options)
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = folder / f"{name}.log"
    print(log, flush=True)
    with log.open("wb") as out:
        proc = subprocess.Popen([exe, "WINDOWED", "SCREENWIDTH=1280", "SCREENHEIGHT=720", "FPSCAP=60"],
                                cwd=exe.parent, env=env, startupinfo=info, stdout=out,
                                stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            until = time.monotonic() + 210
            while proc.poll() is None and time.monotonic() < until:
                time.sleep(.35)
                report = log.read_text(errors="replace")
                if re.search(marker, report, re.S) or "probe failed" in report:
                    close_fixture(proc, report)
                    break
            proc.wait(timeout=55)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors="replace")
    require(proc.returncode == 0 and re.search(marker, report, re.S) and
            all(item in report for item in ("Steam enabled=1", "phase=ShutdownReturned",
                "background=1", "Graphics backend: Vulkan", "device_refs=0")) and
            "UNRESOLVED ORIGINAL" not in report and "probe failed" not in report, log)
    driver = (folder / "EngineFork/FoC/StarWarsG_vulkan.log").read_text(errors="replace")
    require("err:" not in driver and "unhandled opcode:" not in driver, log)
    return report


def campaign(exe, directory, digest):
    folder = profile(directory, "campaign", digest, "Vulkan=1\n" + ALL)
    common = dict(EAW_FORK_CAMPAIGN="SANDBOX_ORIGIN_EMPIRE", EAW_FORK_CLICK_PLANETS="1",
                  EAW_FORK_STORY_UPDATES="1", EAW_FORK_CAMPAIGN_FRAMES="0", EAW_FORK_SELECT_PLANETS="1",
                  EAW_FORK_MOUSE_INPUT="1", EAW_FORK_SAVE_DIALOG="1", EAW_FORK_LOAD_GAME="1")
    play(exe, folder, "save", "Fork save dialog complete:", EAW_FORK_DRAG_FLEET="1",
         EAW_FORK_SAVE_GAME="1", **common)
    play(exe, folder, "restore", "Fork load state restored:.*Fork post-load controls complete:",
         EAW_FORK_RESTORE_EXISTING="1", **common)


def battle(exe, directory, digest, name, options):
    folder = profile(directory, name, digest, "Vulkan=1\nNative4K=1\nUIScaling=1\nUIScalePercent=110\n" + options)
    mode = "space" if name == "space" else "battle"
    extra = {"EAW_FORK_FIDELITY_MAP": "dagobah"} if name.startswith("water") else {}
    report = play(exe, folder, mode, f"Menu input complete: {mode} rendered.*capture: frame=600",
                  EAW_FORK_MENU_INPUT=mode, EAW_FORK_CAPTURE_FRAME="600", **extra)
    root = folder / "EngineFork/FoC"
    data = (root / "campaign-frame-600.bmp").read_bytes()
    require(struct.unpack_from("<ii", data, 18) == (3840, -2160) and len(set(data[54::124])) > 32 and
            "Skirmish battle ready:" in report and "HD UI scale: 110%" in report, folder)
    if AA in options:
        surfaces(report, 4, 3840, 2160)
    if name == "filter":
        require("World filtering: 16x effect=TERRAINRENDERBUMP" in report, folder)
    if LIGHT in options:
        require("Lighting: local=1 stencil=1 key=1.08" in report, folder)
    if name == "detail":
        require("Unit detail: promoted" in report, folder)
    if name == "original":
        require(all(token not in report for token in ("Unit detail: promoted", "World filtering:",
                "Lighting: local=")) and "Fidelity backbuffer: requested=-1" in report, folder)
    if extra:
        side = 1024 if WATER in options else 512
        data = (root / "reflection-frame-600.bmp").read_bytes()
        require("DAGOBAH.TED" in report and "Water reflection pass rendered" in report and
                f"Water targets: stock=512 selected={side} ready=1" in report and
                struct.unpack_from("<ii", data, 18) == (side, -side) and len(set(data[54::4])) > 32, folder)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock game directory containing corruption and GameData")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    directory = Path(tempfile.mkdtemp(dir=build, prefix="fidelity-"))
    print(directory, digest, flush=True)
    with tempfile.TemporaryDirectory(dir=build, prefix="visual-install-") as private:
        exe = stage_install(args.game, Path(private), package, digest)
        for vk in (False, True):
            for n in (0, 2, 4, 8):
                name = ("vk" if vk else "d3d") + str(n)
                options = f"ModelViewer=1\nVulkan={int(vk)}\nExplicitMSAA=1\nSamples={n}\n"
                if n == 4:
                    folder = profile(directory, name, digest, options + AF + "FrameRate=1\n")
                    _, baseline = viewer(exe, folder, name, vk)
                else:
                    folder = profile(directory, name, digest, options)
                    probe(exe, folder, name, "models", "Vulkan" if vk else "Direct3D 9", (1920, 1080))
                    report = (folder / f"{name}.log").read_text(errors="replace")
                    surfaces(report, n, 1920, 1080)
                    require("device_refs=0" in report, folder)
        packs(exe, directory, digest, baseline)
        for name, options in (("original", ""), ("aa", AA), ("filter", AF.replace("=8", "=16")),
                              ("detail", DETAIL), ("light", LIGHT), ("water-stock", ""),
                              ("water-high", WATER), ("space", ALL)):
            battle(exe, directory, digest, name, options)
        campaign(exe, directory, digest)
        require(hashlib.sha256(exe.read_bytes()).hexdigest() == digest, "Fixture executable changed")
    print("Fidelity checks passed.")


if __name__ == "__main__":
    main()
