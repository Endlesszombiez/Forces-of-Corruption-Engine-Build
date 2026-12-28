"""Exercise the model viewer and HD index loading with disposable local game data."""
import argparse
from pathlib import Path
import struct
import tempfile

from test_vulkan import checked_package, probe, require, stage_install


def model(archive, name):
    with archive.open("rb") as stream:
        names, entries = struct.unpack("<II", stream.read(8))
        paths = [stream.read(int.from_bytes(stream.read(2), "little")) for _ in range(names)]
        for _, _, size, offset, index in struct.iter_unpack("<5I", stream.read(entries * 20)):
            if paths[index].upper() == f"DATA\\ART\\MODELS\\{name}.ALO".encode():
                stream.seek(offset)
                return stream.read(size)
    raise ValueError(f"Missing stock {name}")


def expand(data, bad=False):
    # Preserve stock materials and hierarchy. Reference the duplicate of vertex
    # zero at index 65536 in every surface to exercise the full index width.
    output = bytearray()
    pos = 0
    while pos < len(data):
        kind, word = struct.unpack_from("<II", data, pos)
        pos += 8
        length = word & 0x7fffffff
        payload = data[pos:pos+length]
        pos += length
        if kind in (0x400, 0x10000):
            payload = expand(payload, bad)
        elif kind == 0x10001:
            payload = struct.pack("<I", 65537) + payload[4:]
        elif kind == 0x10007:
            payload += payload[:144] * (65537 - len(payload)//144)
        elif kind == 0x10004:
            values = [v or (65537 if bad else 65536) for v, in struct.iter_unpack("<H", payload)]
            payload = struct.pack(f"<{len(values)}I", *values)
        output.extend(struct.pack("<II", kind, len(payload) | (word & 0x80000000)))
        output.extend(payload)
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Stock directory with corruption and GameData")
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-models-"))
    (profile / "package.txt").write_text(digest + "\n")

    with tempfile.TemporaryDirectory(dir=build, prefix="model-install-") as private:
        exe = stage_install(args.game, Path(private), package, digest)
        root = exe.parent / "HD3D"
        settings = profile / "EngineFork" / "FoC" / "enhancements.ini"

        def verify(case, hd, *, restart=False):
            probe(exe, profile, case, "models", "Direct3D 9", (1280, 720), restart=restart)
            log = (profile / f"{case}.log").read_text(errors="replace")
            # The rear hardpoint has 78 hull and 4 light triangles plus a
            # hidden 16-triangle collider. The engine file has only a collider.
            require("ev_stardestroyer_hp00_b-l HD=0 triangles=82\n" in log and
                    "ev_stardestroyer_hp00_e HD=0 triangles=0\n" in log,
                    f"Wrong hardpoint visibility in {case}")
            require("Viewer rendered: ev_at-at HD=0" in log and
                    f"Viewer rendered: ev_tartancruiser HD={int(hd)}" in log and
                    "device_refs=0" in log, f"Unexpected model selection or resource leak in {case}")

        require(not root.exists(), "Fixture is not clean")
        verify("missing", False, restart=True)
        require((root / "EV_AT-AT").is_dir() and (root / "EV_TARTANCRUISER").is_dir(),
                "Missing model folders")
        folder = root / "Tartan_cruiser"
        stock = model(Path(private) / "GameData" / "Data" / "models.meg", "EV_TARTANCRUISER")
        (folder / "notes.txt").write_text("Not a model")
        (folder / "a.alo").write_bytes(expand(stock, bad=True))
        (folder / "b.alo").write_bytes(stock)
        (folder / "c.alo").write_bytes(stock[:123])
        verify("invalid", False)
        (folder / "some other name.ALO").write_bytes(expand(stock))
        xwing = model(Path(private) / "corruption" / "Data" / "models.meg", "RV_XWING")
        (root / "rv_xwing" / "wide.alo").write_bytes(expand(xwing))
        verify("wide", True)
        require("HD3D drawn: rv_xwing INDEX32 vertices=65537" in
                (profile / "wide.log").read_text(errors="replace"), "No 32-bit scene draw")
        settings.write_text("Enabled=1\nHDArt=0\nModelViewer=1\n")
        verify("disabled", False)
        require("HD3D" not in (profile / "disabled.log").read_text(errors="replace"),
                "HD loader still active after disabling")
    print("Model checks passed.")


if __name__ == "__main__":
    main()
