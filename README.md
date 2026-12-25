# Forces of Corruption engine

Build the standalone Windows x64 replacement for `corruption\StarWarsG.exe` from this repository root. The build does not launch the game or change the installation.

See the [feature roadmap](POST_TRANSLATION_ROADMAP.md) for planned 4K and UI scaling, the Model Viewer, model imports and optional HD art.

## Enhancements

Open **Options → Enhancements** from the main menu or the in-game Options screen. Turn on **Enable enhancements**, choose individual features and select **Apply**. **Cancel** or **Esc** discards pending changes. Switching the master control off keeps your choices. **Restore defaults** followed by **Apply** clears them. New profiles start with everything off.

The frame rate counter displays FPS in the upper right. Rows marked **Planned** are unavailable in this build. Use the mouse or move between controls with Tab or the arrow keys and press Space or Enter to select. The game stores the applied choices in `%LOCALAPPDATA%\EngineFork\FoC\enhancements.ini` separately from saves.

### Adding an engine feature

Give each new enhancement its own stable key and entry in [the feature catalog](src/game/profile/enhancements.hpp). The catalog supplies the panel, defaults and persistence. Keep the entry unavailable until its implementation is ready. Use `engine::enhancements::Enabled(Feature::…)` at the point where the behavior changes so the master switch and the individual choice both apply. Keep the existing path when disabled. Verify both settings, a fresh launch, and the return to stock behavior before shipping.

## Prerequisites

- Windows x64, Python 3.14 and .NET Framework 4.8 with WPF.
- Visual Studio 18 Community with the x64 C++ tools, MASM, Windows SDK, CMake and Ninja. The GUI can select another Visual Studio installation containing `VC` and `Common7`.
- Private local inputs listed below. They are present in the migrated working folder and ignored by Git. Restore them locally after a fresh clone.

| Folder | Required local files |
| --- | --- |
| `dependencies/` | `steam_api64.dll`, `steam_appid.txt`, `mss64.dll`, `bink2w64.dll` from the supported FoC runtime |
| `dependencies/MSS64/` | `mss64.dll`, `mss64dolby.flt`, `mss64ds3d.flt`, `mss64dsp.flt`, `mss64eax.flt`, `mss64midi.dll`, `mss64mp3.asi`, `mss64srs.flt` |
| `resources/fonts/` | The four private `EmpireAtWar-*.ttf` files listed with hashes in [provenance.json](resources/fonts/provenance.json) |

Keep these local files in a private backup. The resource compiler embeds the fonts. [RuntimeDeployment.cmake](cmake/RuntimeDeployment.cmake) checks and stages the runtime dependencies for the native build.

## Build

Double-click [Engine Builder.pyw](Engine%20Builder.pyw), select **FoC drop-in** and press **F5**. If the file opens in an editor, run `python -B "Engine Builder.pyw"`. The launcher compiles the GUI locally on first use. Wait for **Build verified** before opening the output folder.

For the same build from PowerShell, run

```powershell
.\Build-Engine.bat --no-pause
```

For a custom toolchain or lower parallelism, run

```powershell
python -B tools/build_fork.py --vs-root "C:\Program Files\Microsoft Visual Studio\18\Community" --jobs 2 --progress --drop-in
```

The build uses C++20 and RelWithDebInfo. Choose 1, 2 or 4 jobs. Omitting `--drop-in` builds the native executable and symbols only. Start with a fresh `build/` after relocating the repository.

| Output | Purpose |
| --- | --- |
| `build/drop-in/StarWarsG.exe` | Verified single-file replacement |
| `build/native/starwars_engine.exe` and `.pdb` | Native build and matching debug symbols |
| `build/records/<UTC>/` | Configure and compile logs, input hashes and result record |
| `build/EngineBuilder.exe` | Locally compiled GUI |

A failed or native-only build can leave an older drop-in in place. Compare `Get-FileHash .\build\drop-in\StarWarsG.exe` with the latest successful drop-in record's `artifacts["starwars_engine.exe"]`.

## Use and rollback

Close the game. Back up the original `corruption\StarWarsG.exe` outside the installation. Copy only the verified replacement into `corruption`. Keep the existing `swfoc.exe`, runtime files, `corruption\Data` and `GameData\Data`. Sign in to Steam and launch the replacement directly. Restore the original executable to switch back.

Direct play uses a separate profile at `%LOCALAPPDATA%\EngineFork\FoC`, with saves under `userdata\Save`. Existing original-game saves are not imported automatically. Historical diagnostics, test suites, game assets and previous builds are outside this source repository.
