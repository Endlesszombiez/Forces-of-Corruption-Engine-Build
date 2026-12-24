"""Double-click to build and open the WPF front end using Windows' .NET Framework."""
import ctypes
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / 'tools' / 'builder'
FRAMEWORK = Path(os.environ['SystemRoot']) / 'Microsoft.NET/Framework64/v4.0.30319'
EXE = ROOT / 'build' / 'EngineBuilder.exe'


def compile_gui():
    inputs = [SOURCE / 'EngineBuilder.cs', SOURCE / 'Console.xaml', Path(__file__)]
    if EXE.exists() and all(p.stat().st_mtime_ns <= EXE.stat().st_mtime_ns for p in inputs):
        return
    EXE.parent.mkdir(exist_ok=True)
    pending = EXE.with_name(f'EngineBuilder-{os.getpid()}.exe')
    try:
        result = subprocess.run([
            FRAMEWORK / 'csc.exe', '/nologo', '/target:winexe', '/platform:x64', '/optimize+',
            '/lib:' + str(FRAMEWORK / 'WPF'),
            '/reference:WindowsBase.dll,PresentationCore.dll,PresentationFramework.dll,System.Xaml.dll,System.Web.Extensions.dll,System.Windows.Forms.dll',
            '/resource:tools/builder/Console.xaml,Console.xaml', '/out:' + str(pending),
            inputs[0],
        ], cwd=ROOT, capture_output=True, creationflags=subprocess.CREATE_NO_WINDOW)
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors='replace'))
        pending.replace(EXE)
    finally:
        pending.unlink(missing_ok=True)


if __name__ == '__main__':
    try:
        compile_gui()
        subprocess.Popen([EXE], cwd=ROOT)
    except Exception as error:
        ctypes.windll.user32.MessageBoxW(None, f'Could not open Engine Builder.\n\n{error}\n\n'
                                        'You can still run Build-Engine.bat.', 'Engine Builder', 0x10)
        sys.exit(1)
