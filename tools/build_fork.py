"""Build the standalone FoC engine. Never launches or deploys to the original game."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OVERRIDES = ('CL', '_CL_', 'LINK', '_LINK_', 'CXXFLAGS', 'CFLAGS', 'LDFLAGS',
             'INCLUDE', 'LIB', 'LIBPATH', 'CMAKE_TOOLCHAIN_FILE', 'CMAKE_GENERATOR',
             'CMAKE_GENERATOR_PLATFORM', 'CMAKE_GENERATOR_TOOLSET', 'CC', 'CXX',
             'RC', 'ASM', 'ASM_MASM', 'CMAKE_CXX_COMPILER_LAUNCHER',
             'CMAKE_CXX_LINKER_LAUNCHER')


def write_json(path, data):
    path.write_bytes((json.dumps(data, indent=2) + '\n').replace('\n', '\r\n').encode())


class Progress:
    """One line per phase in a console, with fewer updates in redirected logs."""
    def __init__(self):
        self.live = sys.stdout.isatty()
        self.last = None

    def show(self, label, done=0, total=0, *, complete=False):
        percent = min(99, done * 100 // total) if total else 0
        if complete:
            percent = 100
        key = (label, percent if self.live else percent // 10)
        if self.last == key:
            return
        self.last = key
        filled = percent * 24 // 100
        counts = f'{done}/{total}' if total else ''
        line = f'{label:<18} [{"#" * filled}{"-" * (24 - filled)}] {percent:3}%  {counts:<15}'
        print(('\r' if self.live else '') + line, end='\n' if complete or not self.live else '', flush=True)


def run_step(command, environment, output, name, progress):
    options = dict(cwd=ROOT, env=environment, stderr=subprocess.STDOUT,
                   creationflags=subprocess.CREATE_NO_WINDOW | subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    if not progress:
        return subprocess.run(command, stdout=output, **options).returncode

    # Read the tool's actual status while preserving the complete binary log.
    configure = name == 'configure'
    label = 'Configure CMake' if configure else 'Build with Ninja'
    progress.show(label)
    with subprocess.Popen(command, stdout=subprocess.PIPE, **options) as child:
        for line in child.stdout:
            output.write(line)
            output.flush()
            if configure:
                if line.startswith(b'-- Configuring done'):
                    progress.show(label, 1, 3)
                elif line.startswith(b'-- Generating done'):
                    progress.show(label, 2, 3)
            elif match := re.match(rb'^\[(\d+)/(\d+)\]', line):
                progress.show(label, int(match[1]), int(match[2]))
        status = child.wait()
    # Ninja can omit its final status for phony targets. Only exit 0 confirms success.
    if not status:
        progress.show(label, complete=True)
    elif progress.live:
        print()
    return status


def snapshot(progress=None, label='Hash inputs'):
    files = [ROOT / 'CMakeLists.txt', Path(__file__).resolve()]
    for folder in ('src', 'app', 'cmake', 'resources', 'dependencies'):
        files.extend(p for p in (ROOT / folder).rglob('*') if p.is_file())
    if progress:
        progress.show(label)
    hashes = {}
    for index, path in enumerate(sorted(files), 1):
        hashes[path.relative_to(ROOT).as_posix()] = hashlib.sha256(path.read_bytes()).hexdigest()
        if progress:
            progress.show(label, index, len(files), complete=index == len(files))
    return hashes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, choices=(1, 2, 4), default=2)
    parser.add_argument('--vs-root', type=Path,
                        default=Path(r'C:\Program Files\Microsoft Visual Studio\18\Community'))
    parser.add_argument('--progress', action='store_true', help='Show progress bars for the native build')
    parser.add_argument('--drop-in', action='store_true', help='Publish a verified FoC StarWarsG.exe under build/drop-in')
    args = parser.parse_args()
    build = ROOT / 'build' / ('release-native' if os.environ.get('FOC_RELEASE_TAG') else 'native')
    build.mkdir(parents=True, exist_ok=True)
    # Lock one byte in a repository-local file; Windows releases the lock on process exit.
    import msvcrt
    with (ROOT / 'build' / 'build.lock').open('a+b') as lock:
        lock.seek(0); lock.write(b'0'); lock.flush(); lock.seek(0)
        try:
            msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        except OSError:
            raise SystemExit('Another engine build holds the build lock')
        return build_locked(args, build)


def build_locked(args, build):
    vs = args.vs_root.resolve()
    vcvars = vs / 'VC/Auxiliary/Build/vcvars64.bat'
    cmake = vs / 'Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe'
    ninja = vs / 'Common7/IDE/CommonExtensions/Microsoft/CMake/Ninja/ninja.exe'
    for tool in (vcvars, cmake, ninja):
        if not tool.is_file():
            raise SystemExit(f'Missing build tool: {tool}')
    progress = Progress() if args.progress else None
    if progress:
        print('Preparing the Visual Studio x64 toolchain...', flush=True)
    environment = os.environ.copy()
    for name in OVERRIDES:
        environment.pop(name, None)
    setup = subprocess.run(f'cmd.exe /d /s /c ""{vcvars}" >nul && set"',
                           env=environment, capture_output=True, text=True,
                           creationflags=subprocess.CREATE_NO_WINDOW | subprocess.BELOW_NORMAL_PRIORITY_CLASS, check=True)
    for line in setup.stdout.splitlines():
        if '=' in line and not line.startswith('='):
            name, value = line.split('=', 1)
            environment[name] = value
    if progress:
        environment['NINJA_STATUS'] = '[%f/%t] '
    cache = build / 'CMakeCache.txt'
    if cache.exists():
        expected = f'CMAKE_HOME_DIRECTORY:INTERNAL={ROOT.as_posix()}'
        if expected.lower() not in cache.read_text().replace('\\', '/').lower().splitlines():
            raise SystemExit('Build cache belongs to a different source directory')
    stamp = datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%SZ')
    evidence = ROOT / 'build' / 'records' / stamp
    evidence.mkdir(parents=True, exist_ok=False)
    before = snapshot(progress)
    write_json(evidence / 'inputs-before.json', before)
    commands = [
        [str(cmake), '-S', str(ROOT), '-B', str(build), '-G', 'Ninja',
         f'-DCMAKE_MAKE_PROGRAM={ninja}', '-DCMAKE_BUILD_TYPE=RelWithDebInfo',
         '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON', '-DREIMPL_EXCLUDE:STRING=',
         '-DFOC_RELEASE_TAG:STRING=' + os.environ.get('FOC_RELEASE_TAG', '')],
        [str(cmake), '--build', str(build), '--target', 'starwars_engine', '-j', str(args.jobs)],
    ]
    result = {'started_utc': datetime.now(timezone.utc).isoformat(), 'source': str(ROOT),
              'build': str(build), 'commands': commands, 'steps': [], 'engine_launched': False, 'process_priority': 'below_normal'}
    write_json(evidence / 'result.json', result)
    for name, command in zip(('configure', 'compile'), commands):
        print(f'{name}: {evidence / (name + ".log")}', flush=True)
        with (evidence / (name + '.log')).open('wb') as output:
            status = run_step(command, environment, output, name, progress)
        result['steps'].append({'name': name, 'exit_code': status})
        write_json(evidence / 'result.json', result)
        if status:
            print((evidence / (name + '.log')).read_text(errors='replace')[-7000:])
            return status
    after = snapshot(progress, 'Recheck inputs')
    write_json(evidence / 'inputs-after.json', after)
    result['source_unchanged'] = before == after
    result['completed_utc'] = datetime.now(timezone.utc).isoformat()
    if progress:
        print('Hashing the executable, symbols and runtimes...', flush=True)
    result['artifacts'] = {p.relative_to(build).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
                           for p in build.rglob('*') if p.is_file() and 'CMakeFiles' not in p.parts
                           and (p.suffix.lower() in ('.exe', '.pdb', '.dll', '.asi', '.flt', '.m3d')
                                or p.name == 'steam_appid.txt')}
    write_json(evidence / 'result.json', result)
    if not result['source_unchanged']:
        raise SystemExit('Sources changed during build; artifacts are not validated')
    if args.drop_in:
        # Keep the native target and its PDB intact for the regression tools.
        # Publish only after validating the completed build, under the same lock.
        folder = build.parent / 'drop-in'
        folder.mkdir(exist_ok=True)
        if folder.resolve() != folder:
            raise SystemExit('Refusing to publish through a redirected drop-in folder')
        target = folder / 'StarWarsG.exe'
        pending = evidence / 'StarWarsG.pending'
        if progress:
            progress.show('Package FoC')
        shutil.copyfile(build / 'starwars_engine.exe', pending)
        if progress:
            progress.show('Package FoC', 1, 2)
        if hashlib.sha256(pending.read_bytes()).hexdigest() != result['artifacts']['starwars_engine.exe']:
            raise SystemExit('Drop-in copy failed verification')
        os.replace(pending, target)
        if progress:
            progress.show('Package FoC', 2, 2, complete=True)
        print(f'FoC drop-in: {target}', flush=True)
    print(f'Built: {build / "starwars_engine.exe"}\nRecord: {evidence / "result.json"}', flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
