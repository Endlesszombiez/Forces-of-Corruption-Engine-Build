# Forces of Corruption engine

## Compatibility contract

- This repository root is the complete source root for the Windows x64 Forces of Corruption (FoC) engine. Work in the main checkout. Use local source and compiler dependencies for investigation. Do not use Graphify or understand-anything.
- Keep the engine interchangeable with the installed game. A rebuild must produce one `StarWarsG.exe` that starts directly from `corruption` beside the existing runtime and data. Switching back must require only the backed-up executable. Treat any new requirement for a launcher, helper DLL, source checkout, Python at runtime or modified game assets as a regression.
- Support FoC only. Both installed Data trees are required. Keep Steam authentication, Miles and Bink, the native dispatch and original-image access guards. Never load the original executable to supply missing engine behavior or disable a guard to make a test pass.
- Preserve existing saves, mod and loose-file precedence, Lua state isolation, command identities and serialized data formats. Keep the direct-play profile under `%LOCALAPPDATA%\EngineFork\FoC`. New features must keep existing content playable with default settings.

## Where to work

- `app/main.cpp` handles installed startup, profile selection and the game entry point. `app/image_guard.cpp` and `src/core/` handle image protection, dispatch and imports.
- `src/game/` contains engine implementations. Check named subsystems and the corresponding callers and registrations under `src/game/leaf/`. Preserve ABI layout, ownership, calling conventions, registration addresses and save identifiers where the code depends on them.
- `CMakeLists.txt` builds the production executable. It gathers game C++ and MASM recursively and lists app, core and resource inputs explicitly. Keep unrelated tools and test mains outside `src/game/`.
- `Engine Builder.pyw` compiles the WPF front end from `tools/builder/EngineBuilder.cs` and `Console.xaml`. Both GUI and batch builds use `tools/build_fork.py`. Keep their flags, progress messages, output names and verification records in sync.
- See [README.md](README.md) for local prerequisites. Keep runtime files and embedded fonts private. Never commit game data, saves, credentials, build output or caches. Preserve each file's line endings and use CRLF for new text.

## Build and verify

1. Inspect local edits before changing files. Keep generated output under `build/`. Never reuse a CMake cache from another path. Serialize builds and packaging. Keep inputs unchanged during validation.
2. For engine changes run `.\Build-Engine.bat --no-pause` from the root. For an incremental compile without updating the drop-in, run `python -B tools/build_fork.py --jobs 4`. The native target also links the executable. Use a fresh build directory after build-system changes.
3. Check the exit code and the new `build/records/<UTC>/result.json`. Require successful configure and compile steps, unchanged source inputs and a matching SHA-256 for the selected output. An old drop-in can survive a failed or native-only build. Retain matching symbols when investigating failures.
4. For builder changes verify both front ends, including WPF resource loading. For performance changes compare the same workload and save, isolate timed runs and distinguish CPU work, elapsed time and rendering. Preserve simulation cadence, AI rules and random draw order.
5. Before declaring a drop-in playable, verify direct launch from a private FoC installation layout with the replacement executable, original runtime files and both Data trees. Check Steam startup, guard logs, clean exit and a fresh-process campaign reload with advancing frames. Exercise affected gameplay and mods. A successful link alone establishes buildability only.

## Safe testing

- Never overwrite the installed game, original data, player profile or shared saves. Stage disposable copies of writable inputs. Keep the last working package and record the build hash, scenario and first failure.
- Automated game runs must be hidden, non-activating and explicitly `WINDOWED` with `EAW_DEV_BACKGROUND=1`. For direct-launch tests set `LOCALAPPDATA` to a private absolute directory with a unique `check-*` leaf. Run installed-mode probes one at a time. Capture only fixture render targets. Never use desktop capture or force readiness, focus or gameplay eligibility.
- This checkout contains rebuild inputs only. Historical test suites, private donors and previous evidence remain in the original development workspace. Never assume they are present here or that results on another executable validate this one. Report missing coverage explicitly.
