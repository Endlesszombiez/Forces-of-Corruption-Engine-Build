@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "python_exe=python.exe"
if exist "C:\Python314\python.exe" set "python_exe=C:\Python314\python.exe"

echo Building the 64-bit Forces of Corruption engine...
"%python_exe%" -B "%~dp0tools\build_fork.py" --jobs 4 --progress --drop-in
set "result=%errorlevel%"
if not "%result%"=="0" (
    echo Build failed. Check the error and build logs above.
    goto finish
)
if not exist "%~dp0build\drop-in\StarWarsG.exe" (
    echo Build failed. The engine executable is missing.
    set "result=1"
    goto finish
)
echo.
echo FoC build complete.
echo Copy "%~dp0build\drop-in\StarWarsG.exe" to your FoC corruption folder.
echo Back up the original StarWarsG.exe first. The build leaves your game untouched.

:finish
if /i not "%~1"=="--no-pause" pause
exit /b %result%
