"""Check opt-in logging using real Options clicks in a disposable FoC install."""
import argparse
import tempfile
from pathlib import Path

from test_vulkan import checked_package, probe, require, stage_install


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    args = parser.parse_args()
    build = Path(__file__).resolve().parents[1] / "build"
    package, digest = checked_package(build)
    profile = Path(tempfile.mkdtemp(dir=build, prefix="check-verbose-"))
    (profile / "package.txt").write_text(digest + "\n")
    root = profile / "EngineFork" / "FoC"
    settings = root / "enhancements.ini"

    def logs():
        return {file: file.read_bytes() for file in (root / "logs").glob("verbose-*.log")}

    with tempfile.TemporaryDirectory(dir=build, prefix="verbose-install-") as private:
        exe = stage_install(args.game, Path(private), package, digest)

        def run(name, scenario):
            probe(exe, profile, name, scenario, "Direct3D 9", (1280, 720))

        run("default", "enhancements")
        require(not logs(), "Default settings created a verbose log")
        run("enable", "verbose")
        first = logs()
        require(len(first) == 1 and b"[exit] result=0" in next(iter(first.values()))
                and "VerboseLogging=1" in settings.read_text(), "Live enable failed")
        run("restart", "enhancements_pause")
        second = logs()
        require(len(second) == 2 and all(second.get(k) == v for k, v in first.items()),
                "Restart did not preserve the first log")
        new, = second.keys() - first.keys()
        require(all(tag in second[new] for tag in (b"[phase] RunGameEntered", b"SteamIdentity.Returned",
                b"[graphics] backend=", b"[engine]", b"mode=galactic", b"ShutdownReturned", b"[exit] result=0")),
                f"Missing game events in {new}")
        run("disable", "verbose")
        third = logs()
        last, = third.keys() - second.keys()
        require(third[last].rstrip().endswith(b"logging disabled") and "VerboseLogging=0" in settings.read_text(),
                "Live disable failed")
        run("disabled", "enhancements_reload")
        require(logs() == third, "Disabled feature wrote a log")
        settings.write_text("Enabled=0\nVerboseLogging=1\n")
        run("master-off", "enhancements_pause")
        require(logs() == third, "Disabled master wrote a log")
    print("Verbose logging checks passed.")


if __name__ == "__main__":
    main()
