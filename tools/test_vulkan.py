"""Check the verified drop-in in an isolated copy of the stock FoC layout."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile


def require(ok, detail):
    if not ok:
        raise RuntimeError(detail)


def checked_package(build):
    latest = max((build / "records").glob("*/result.json"))
    record = json.loads(latest.read_bytes())
    package = build / "drop-in" / "StarWarsG.exe"
    digest = hashlib.sha256(package.read_bytes()).hexdigest()
    require(record["steps"] == [dict(name=name, exit_code=0) for name in ("configure", "compile")]
            and record["source_unchanged"] and record["artifacts"]["starwars_engine.exe"] == digest,
            f"Stale or unverified drop-in, check {latest}")
    return package, digest


def stage_install(game, directory, package, digest):
    for name in ("GameData", "corruption"):
        shutil.copytree(game / name / "Data", directory / name / "Data")
    stage = directory / "corruption"
    shutil.copytree(game / "corruption" / "MSS64", stage / "MSS64")
    for name in ("mss64.dll", "bink2w64.dll", "steam_api64.dll", "steam_appid.txt", "swfoc.exe",
                 "tbbR.dll", "PerceptionFunctionG.dll", "libcrypto-1_1-x64.dll", "libcurl-x64.dll",
                 "libssl-1_1-x64.dll"):
        source = game / "corruption" / name
        if source.is_file():
            shutil.copyfile(source, stage / name)
    exe = stage / "StarWarsG.exe"
    shutil.copyfile(package, exe)
    require(hashlib.sha256(exe.read_bytes()).hexdigest() == digest, "Staged executable mismatch")
    return exe


def probe(exe, profile, name, scenario, expected, size, *, no_gpu=False, scale=None, monitor_bounds=False, restart=False):
    env = {key: value for key, value in os.environ.items()
           if not key.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND="1", EAW_FORK_MENU_INPUT=scenario,
               EAW_FORK_CAPTURE_FRAME="0")
    if monitor_bounds:
        env["EAW_FORK_USE_MONITOR_BOUNDS"] = "1"
    if no_gpu:
        env["DXVK_FILTER_DEVICE_NAME"] = "__no_such_adapter__"
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / f"{name}.log"
    print(f"{name}   {log}", flush=True)
    width, height = size if size[0] != 3840 else (1280, 720)
    with log.open("wb") as output:
        result = subprocess.run([exe, "WINDOWED", f"SCREENWIDTH={width}", f"SCREENHEIGHT={height}", "FPSCAP=60"],
                                cwd=exe.parent, env=env, startupinfo=info, timeout=180,
                                creationflags=subprocess.CREATE_NO_WINDOW,
                                stdout=output, stderr=subprocess.STDOUT)
    report = log.read_text(errors="replace")
    require(result.returncode == 0 and "UNRESOLVED ORIGINAL" not in report
            and all(item in report for item in ("Steam enabled=1", "phase=ShutdownReturned",
                "background=1", f"Graphics backend: {expected}", f"Menu input complete: {scenario} ")),
            f"Startup, guards, input or shutdown failed in {log}")
    if no_gpu:
        require("Vulkan unavailable" in report, "No fallback observed")
    status = "restart" if restart else "vulkan-unavailable" if no_gpu else "active"
    if monitor_bounds and "Vulkan 4K unavailable" in report:
        status = "4k-unavailable"
    elif monitor_bounds:
        size = (3840, 2160)
    require(f"Enhancements display: {status}" in report, f"Incorrect display status in {log}")
    if scale is None:
        require("HD UI scale:" not in report, "Unexpected UI scaling")
    else:
        require(f"HD UI scale: {scale}%" in report, "Missing scale setting")
    root = profile / "EngineFork" / "FoC"
    vk_log = root / "StarWarsG_vulkan.log"
    if vk_log.exists():
        vk_log = vk_log.rename(profile / f"{name}-driver.log")
    if expected == "Vulkan":
        driver = vk_log.read_text(errors="replace")
        require("unhandled opcode:" not in driver and "err:" not in driver,
                f"Vulkan shader translation or driver error in {vk_log}")
        extent = f"{size[0]}x{size[1]}"
        require("Vulkan: Found vkGetInstanceProcAddr" in driver and "VK_FORMAT_" in driver
                and f"Scene target: {extent} viewport={extent}" in report,
                "Missing Vulkan swapchain or native scene dimensions")
    captures = list(root.glob("campaign-frame-*.bmp"))
    require(len(captures) >= 2, "Missing menu captures")
    for bitmap in captures:
        data = bitmap.read_bytes()
        width, height = struct.unpack_from("<ii", data, 18)
        require((width, -height) == size and len(set(data[54::124])) > 32,
                f"Wrong or blank render target {bitmap}")
        bitmap.rename(profile / f"{name}-{bitmap.name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock game directory containing corruption and GameData")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-render-"))
    (profile / "package.txt").write_text(digest + "\n")
    print(f"{profile}   {digest}", flush=True)
    with tempfile.TemporaryDirectory(dir=build, prefix="render-install-") as private:
        exe = stage_install(args.game, Path(private), package, digest)
        hd, uhd = (1280, 720), (3840, 2160)
        probe(exe, profile, "select", "renderer", "Direct3D 9", hd, restart=True)
        probe(exe, profile, "fallback", "enhancements_pause", "Direct3D 9", hd, no_gpu=True)
        probe(exe, profile, "monitor", "enhancements_pause", "Vulkan", hd, scale=110, monitor_bounds=True)
        probe(exe, profile, "campaign", "enhancements_pause", "Vulkan", uhd, scale=110)
        probe(exe, profile, "reset", "enhancements_reload", "Vulkan", uhd, scale=110)
        probe(exe, profile, "restored", "enhancements", "Direct3D 9", hd)
        settings = profile / "EngineFork" / "FoC" / "enhancements.ini"
        settings.write_text("Enabled=1\nFrameRate=1\nVulkan=1\nNative4K=0\nUIScaling=1\nUIScalePercent=90\n")
        probe(exe, profile, "smaller", "enhancements_reload", "Vulkan", (1920, 1080), scale=90)
    print("Renderer checks passed.")


if __name__ == "__main__":
    main()
