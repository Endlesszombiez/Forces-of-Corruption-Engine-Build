"""Validate 4K/8K uploads and pixels, then optionally a private installed game."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import tempfile

from build_fork import OVERRIDES
from test_vulkan import checked_package, probe, require, stage_install


def gpu_checks(root, evidence, vs, authored_only=False):
    env = {k: v for k, v in os.environ.items() if k not in OVERRIDES
           and not k.startswith(("EAW_FORK_", "EAW_DEV_", "DXVK_"))}
    vcvars = vs / "VC/Auxiliary/Build/vcvars64.bat"
    setup = subprocess.run(f'cmd.exe /d /s /c ""{vcvars}" >nul && set"',
                           env=env, capture_output=True, text=True, check=True,
                           creationflags=subprocess.CREATE_NO_WINDOW)
    for line in setup.stdout.splitlines():
        if "=" in line and not line.startswith("="):
            key, value = line.split("=", 1)
            env[key] = value
    env.update(LOCALAPPDATA=str(evidence), EAW_DEV_BACKGROUND="1", DXVK_LOG_PATH=str(evidence))
    native = root / "build/native"
    compiler = Path(env["VCToolsInstallDir"]) / "bin/Hostx64/x64/cl.exe"
    command = [str(compiler), "/nologo", "/std:c++20", "/EHsc", "/MT", "/O2",
               "/DWIN32_LEAN_AND_MEAN", "/DNOMINMAX", f"/I{root / 'src'}",
               str(root / "tools/test_textures.cpp"), str(root / "src/game/render/texture_decode.cpp"),
               str(root / "src/game/render/texture_conversion.cpp"),
               str(native / "foc_vulkan.lib"), str(native / "foc_display.lib"), "d3d9.lib",
               "setupapi.lib", "user32.lib", "gdi32.lib", "ole32.lib", "advapi32.lib", "shell32.lib", "version.lib"]
    with (evidence / "compile.log").open("wb") as log:
        subprocess.run(command, cwd=evidence, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
    for backend in (("d3d9",) if authored_only else ("d3d9", "vulkan")):
        path = evidence / f"{backend}.log"
        with path.open("wb") as log:
            subprocess.run([evidence / "test_textures.exe", backend, *(["authored"] if authored_only else [])], cwd=evidence, env=env,
                           stdout=log, stderr=subprocess.STDOUT, timeout=120, check=True,
                           creationflags=subprocess.CREATE_NO_WINDOW)
        report = path.read_text(errors="replace")
        require("PASS 72 authored chains" in report, f"Incomplete mip checks: {path}")
        if authored_only:
            return
        require("PASS 36 texture cases; device_refs=0" in report and report.count("PASS DX10 format=") == 12,
                f"Incomplete GPU checks: {path}")
        print(f"{backend}: 36 legacy and 12 DX10 texture cases passed", flush=True)
    driver = (evidence / "test_textures_vulkan.log").read_text(errors="replace")
    require("err:" not in driver and "unhandled opcode:" not in driver, "Vulkan driver errors")


def white_tga(path, extent):
    header = bytearray(18)
    header[2] = 2
    struct.pack_into("<HHBB", header, 12, extent, extent, 32, 0x28)
    with path.open("wb") as stream:
        stream.write(header)
        row = b"\xff" * (extent * 4)
        for _ in range(extent):
            stream.write(row)


def installed_checks(root, evidence, game):
    package, digest = checked_package(root / "build")
    (evidence / "package.txt").write_text(digest + "\n")
    with tempfile.TemporaryDirectory(dir=root / "build", prefix="texture-install-") as private:
        exe = stage_install(game, Path(private), package, digest)
        folder = exe.parent / "Data/Art/Textures"
        folder.mkdir(parents=True, exist_ok=True)
        texture = folder / "W_Generic_White.tga"
        require(not texture.exists(), "Fixture would overwrite an existing loose texture")
        for extent in (4096, 8192):
            white_tga(texture, extent)
            for backend in ("d3d9", "vulkan"):
                profile = Path(tempfile.mkdtemp(dir=evidence, prefix=f"check-{extent}-{backend}-"))
                settings = profile / "EngineFork/FoC/enhancements.ini"
                settings.parent.mkdir(parents=True)
                settings.write_text(f"Enabled=1\nVulkan={int(backend == 'vulkan')}\n")
                expected = "Vulkan" if backend == "vulkan" else "Direct3D 9"
                probe(exe, profile, "campaign", "enhancements_pause", expected, (1280, 720))
                report = (profile / "campaign.log").read_text(errors="replace")
                require(f"HD texture uploaded: source={extent}x{extent} actual={extent}x{extent}" in report,
                        f"Loose texture did not reach GPU at native resolution: {profile}")
                require("Enhancements resumed:" in report, "No advancing campaign frames")
        texture.unlink()
        profile = Path(tempfile.mkdtemp(dir=evidence, prefix="check-stock-"))
        probe(exe, profile, "stock", "enhancements", "Direct3D 9", (1280, 720))
        require(hashlib.sha256(exe.read_bytes()).hexdigest() == digest, "Executable changed during checks")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, nargs="?", help="Stock directory with corruption and GameData")
    parser.add_argument("--vs-root", type=Path, default=Path(r"C:\Program Files\Microsoft Visual Studio\18\Community"))
    parser.add_argument("--authored-only", action="store_true", help="Only the small D3D9 authored mip validation")
    args = parser.parse_args()
    if args.game and args.authored_only:
        parser.error("--authored-only runs without a game path")
    root = Path(__file__).resolve().parents[1]
    evidence = Path(tempfile.mkdtemp(dir=root / "build", prefix="check-textures-"))
    print(evidence, flush=True)
    gpu_checks(root, evidence, args.vs_root, args.authored_only)
    if args.game:
        installed_checks(root, evidence, args.game)
    result = dict(gpu_cases_per_backend=72 if args.authored_only else 120, authored_only=args.authored_only, installed_checks=bool(args.game),
                  sources={str(p.relative_to(root)): hashlib.sha256(p.read_bytes()).hexdigest()
                           for p in (root / "src/game/render/texture_decode.cpp", root / "src/game/render/texture_conversion.cpp",
                                     root / "src/game/render/texture_conversion.hpp", root / "src/game/render/modern_dds.hpp", root / "src/game/render/authored_mips.hpp",
                                     root / "src/game/render/shader_source.hpp", root / "src/game/render/texture_budget.hpp",
                                     root / "tools/test_textures.cpp")})
    (evidence / "result.json").write_text(json.dumps(result, indent=2) + "\n")
    print("Texture checks passed.", flush=True)


if __name__ == "__main__":
    main()
