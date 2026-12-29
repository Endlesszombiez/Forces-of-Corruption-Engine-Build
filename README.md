# Forces of Corruption engine

Build the standalone Windows x64 replacement for `corruption\StarWarsG.exe` from this repository root. The build does not launch the game or change the installation.

See the [feature roadmap](POST_TRANSLATION_ROADMAP.md) for remaining graphics validation and planned enhancements.

## Mods and restarts

Open **Options → Mods** from the main menu. Select **Forces of Corruption** to play the base game, a folder from **corruption\Mods**, or an installed FoC Steam Workshop subscription. Select a row and choose **Select**, or double-click it. Steam still handles authentication and Workshop downloads.

At **Restart now?**, choose **Restart now** to close the game and reopen the same executable with your selection. **Later** saves the choice for one launch in the FoC profile. **Esc** cancels the mod change. Explicit mod, fallback path or save arguments take precedence over a queued selection. An automatic restart for enhancements keeps the current mod unless you have queued another one.

## Enhancements

Open **Options → Enhancements** from the main menu or the in-game Options screen. Turn on **Enable enhancements**, choose individual features and select **Apply**. **Cancel** or **Esc** discards pending changes. Switching the master control off keeps your choices. **Restore defaults** followed by **Apply** clears them. New profiles start with everything off.

Applying a change to Vulkan, Native 4K, HD UI scaling, HD units, anti-aliasing, HD water or lighting offers **Restart now** or **Later**. **Later** or **Esc** keeps your settings and lets you continue playing. Save your progress before restarting during a game. Restart returns to the main menu.

The frame rate counter shows FPS as small text in the upper left corner. Rows marked **Planned** are unavailable in this build. Use the mouse or move between controls with Tab or the arrow keys and press Space or Enter to select. The game stores the applied choices in `%LOCALAPPDATA%\EngineFork\FoC\enhancements.ini` separately from saves.

### Imperial Unrest

This optional rule starts **off**. In single-player Galactic Conquest, enable **Imperial Unrest** and apply the change. Select one of your Imperial worlds to see its unrest, daily change, income loss and suppression. Planet markers turn from green to red as unrest rises. The AI Empire is affected too. Story campaigns, tutorials and multiplayer are excluded.

Each fiscal day starts with 4 points of pressure. An empty surface adds 2, recent conquest adds 4 for five days, and neighboring Rebel worlds add up to 3. Corruption, blockades, mines and local sympathies also matter. Ground companies, military buildings and heroes reduce the daily total and can bring unrest back down.

Station an Acclamator or a standard frigate in orbit to halve incoming pressure. A Victory cuts it by 75%. Multiple ships multiply the remaining pressure. A Star Destroyer stops new growth and holds the uprising countdown while in orbit. Heroes on the surface or in orbit also suppress unrest. **Palpatine immediately clears local unrest, strikes and the countdown** and maintains order while present.

At 40, 60 and 80 unrest, income falls by 10%, 25% and 50%. Crossing 60, 70, 80 or 90 can trigger a strike, theft, sabotage or destruction of ground buildings. Each threshold gets one chance until the score drops below 40. At 100, you have two fiscal days to get below 90 or stop the countdown. A revolt can destroy buildings, force an Imperial withdrawal, transfer the planet and raise pressure on nearby worlds for three days.

The campaign save retains each world's progress. Switching off the enhancement suspends its effects. Lost buildings and changes of ownership persist. Enabling it creates an optional `ImperialUnrest.ini` beside `StarWarsG.exe` if writable. Edit it and select **Apply** again to reload. Under `[General]`, set `EnableBuildingDestruction=0` to protect buildings, `EnablePlanetaryDefection=0` to replace defections with strikes, or `AIAffected=0` to exempt AI worlds. Mod authors can override suppression percentages by XML name under `[Ships]` and `[HeroTypes]`, adjust local pressure under `[Planets]`, and opt ordinary structures into destruction under `[Buildings]` with a value of 1.

Run `python -B tools/test_imperial_unrest.py "<Steam game directory>"` with Steam running to check the toggle, occupation, uprising and save reload in an isolated copy. The standalone rule tests are in `tools/test_imperial_unrest.cpp`.

### Hyper Jumping 1.o [Experimental]

In a single-player campaign, drag an orbital fleet to a planet that has no normal route, or to an empty orange orbital slot beside it. Review the destination and odds, then choose **Attempt jump** or **Cancel**. Esc cancels. Reachable planets still use the usual lanes.

The whole fleet gets one roll. By default it has a 25% chance to travel directly to the target and a 75% chance to be lost. Arrival can still start a battle. On failure, regular units are gone permanently. Each lost hero has an independent 5% chance to return at every planet your faction conquers. A failed roll leaves that hero eligible for the next conquest. Each hero keeps the percentage shown at confirmation across saves and reloads until they return.

Enabling this option creates `HyperJumping.ini` beside `StarWarsG.exe` if the directory is writable. Edit the file before the next drop. For example, these are the defaults.

```ini
LossPercent=75
HeroReturnPercent=5
```

Use whole percentages from 0 to 100. Arrival is the remainder. You can use `ArrivalPercent` in place of `LossPercent`. If both are present they must total 100. Missing or invalid settings use the defaults above.

Run `python -B tools/test_hyper_jump.py "<Steam game directory>"` with Steam running to test the toggle, cancellation, both jump outcomes, normal travel and a hero return. The test uses a private copy of both Data trees. It also saves a lost hero before a scripted capture, restarts with the return chance set to zero, and checks that the saved chance still applies. A separate test checks repeated attempts at different planets.

### Verbose logging

Scroll below **HD units**, turn on **Verbose logging** and select **Apply**. Logging starts immediately. Restart the game to capture startup. With both switches on, each launch creates a new file under `%LOCALAPPDATA%\EngineFork\FoC\logs\verbose-*.log`. Turning logging off stops recording immediately. Turning it back on in the same process resumes that file. The setting defaults to off.

For a bug report, reproduce the issue and keep the file whose UTC timestamp matches the session. Review it for private information before sharing. The log includes settings, initialization, graphics, game modes, script and engine diagnostics, saves, loads, slow updates, crashes when caught, and shutdown. During play it samples frame counters about once a second and on state changes. A repeated debug message may show a count. Legacy diagnostic templates can retain placeholders such as `%s` because some original arguments are unsafe to dereference. Long records are truncated and high-volume debug messages are rate limited. Logs stay local until you remove them.

### Visual fidelity

Open **Options → Enhancements** and enable the master switch. Each of these five choices starts off. Use the minus and plus buttons or the left and right arrows on a selected row, then choose **Apply**.

- **Anisotropic filtering** applies 4×, 8× or 16× filtering to eligible wrapped, trilinear world materials. The device limit caps the request. Try 8× first.
- **Anti-aliasing** overrides the video slider after restart. Choose Off, 2×, 4× or 8×. The engine checks supported sample counts and shows the effective mode on the Active line. Disable the override and restart to return to the saved video slider.
- **Enhanced unit detail** keeps higher mesh detail visible farther away as render height increases. The bias is capped and respects the game’s detail setting.
- **HD water** requests 1024 × 1024 reflection and refraction targets after restart. It falls back to the map’s normal setting if the targets cannot be allocated.
- **Lighting and soft shadows** requests local lights and soft stencil shadows after restart. It lifts the key light slightly and scales the blur at high resolutions.

The panel reports estimated texture and HD mesh payloads in MiB. Texture estimates include mip levels and block compression. Driver overhead and extra copies are outside these estimates.

With Steam running, run `python -B tools/test_fidelity.py "<Steam game directory>"` after a build. It requires both renderers, 8× MSAA support, 16× anisotropy and a 4K render target. It uses disposable copies, keeps private captures under `build` and checks model pixels, individual land options, reflection resolution, space combat and a fresh-process campaign reload.

### Model Viewer

Enable **Model Viewer**, apply the change, then reopen **Options → Enhancements** and select **Open** on its row. The lightbox shows the selected model in its bind pose. Type part of a filename to search. Use the mouse or ↑ and ↓ to select a result. Delete clears the search.

Drag to turn the model in any direction, right-drag or middle-drag to move it, and use the wheel over the preview to zoom. Double-click or choose **Reset view** to fit it again. Esc returns to Enhancements. The viewer lists model files, including scenery and effects. The viewer skips hidden collision boxes, shadow volumes and disabled parts. Some files contain only collision geometry, emitters or external attachments. For example, the Star Destroyer’s rear hardpoint `ev_stardestroyer_hp00_b-l` has a visible hull section, while `ev_stardestroyer_hp00_e` contains only a collision box and shows **No visible mesh in this file**.

The buttons across the bottom also respond to F2 through F7.

| Key | Action |
| --- | --- |
| F2 | Compare a compatible HD pack with stock geometry at the same camera pose. The badge counts only visible replacements. |
| F3 | Cycle authored detail levels. Auto uses the highest visible level. |
| F4 | Switch between studio lighting and a preview of normal maps, gloss and team color. The preview approximates gameplay materials. |
| F5 | Cycle neutral, red, blue and green on supported materials. |
| F6 | Cycle installed animation clips and return to the bind pose. |
| F7 | Attach rigid `_hp00_` sibling models to matching hull bones. Effects and scripted attachments are excluded. |

The viewer tries the requested texture first, then DDS, and shares textures within a preview. Files over 320 MiB are skipped. The model preview can show missing textures, incompatible clips and hidden or fallback HD matches.

### HD units

Select **Readme** on the HD units row for the in-game guide. Enable **HD units** and select **Apply** to create `HD3D` beside `corruption\StarWarsG.exe`. The game needs write access there. Each installed ALO gets a folder named after its file without the extension. Put one compatible replacement in the folder for the model you want to change, then restart the game. No changes to game archives are needed.

For example, `HD3D\Tartan_cruiser\my ship.alo` replaces the Tartan. Its normal model folder, `HD3D\ev_tartancruiser`, takes priority if both contain replacements. The game tries regular `.alo` files in filename order and skips unrelated files, nested folders and malformed candidates. Removing the replacement or disabling HD units restores normal game and mod lookup. Neither control deletes user files.

For artists, keep the original ALO structure, units, local pivots, material slots and bone palettes. In at least one submesh, write three **little-endian unsigned 32-bit indices** per triangle in chunk `0x10004` (12 bytes per triangle). The triangle count in `0x10001` determines the width. Other surfaces may still use 16-bit indices. Files are limited to 256 MiB each. Match surface names for partial upgrades. Full replacements can also match by surface order. A single unmatched surface uses the legacy name-based fallback, which can select a hidden helper. Use exact names for reliable results.

Gameplay reuses the original materials, skeleton, attachments, collision, targeting and shadow snapshots. The replacement supplies visual geometry. Missing files, invalid indices, incompatible meshes and failed uploads leave the original geometry available. Direct3D 9 supports 32-bit indices directly. Vulkan remains optional.

Run `python -B tools/test_models.py "<Steam game directory>"` to exercise the controls and model selection against a temporary copy of both Data trees. The test creates its own mesh with an index above 65,535 from local content.

### 4K and 8K textures

The normal texture loader supports 4096 × 4096 and 8192 × 8192 TGA and DDS textures on both Direct3D 9 and Vulkan. No enhancement switch is required. Supply replacements through the existing loose-file or mod texture paths, using the names referenced by the original materials. The HD3D folders replace geometry; textures continue to use normal asset lookup and precedence.

Use the highest texture quality for full resolution. Lower quality selects smaller mips. Large TGA images follow the same reduction as DDS. If a texture exceeds the device's reported limit, the loader halves both dimensions together until it fits. Uploads verify the actual GPU dimensions and report the source size, selected size and mip count in diagnostics. Existing smaller textures retain their decoder behavior.

Prefer DDS with authored mipmaps and DXT1, DXT3 or DXT5 compression. An uncompressed 8K RGBA texture with a full mip chain takes about 341 MiB of GPU storage; compressed textures reduce that cost. Stock artwork keeps its original resolution. Single 2D DX10 DDS files support RGBA8, BGRA8, BC1, BC2, BC3 and BC7 in UNORM and sRGB variants up to 8192 × 8192. The loader preserves encoded color values. BC7 expands to four bytes per pixel using Windows D3D11 WARP. Arrays, volumes and DX10 cube maps are unsupported.

Run `python -B tools/test_textures.py` after building to check exact dimensions, mip selection and rendered pixels with generated 4K/8K TGA and DDS fixtures on both renderers. Add the stock game directory argument to also check loose texture replacements in a disposable installation with private profiles, Steam startup, advancing campaign frames and clean shutdown. The GPU checks require a device reporting at least 8192 × 8192 support.

### Renderer and UI scale

Direct3D 9 is the default. Enable **Vulkan renderer** to unlock **Native 4K** and **HD UI scaling**. Select **Apply**, then restart the game. The renderer, resolution and interface scale are selected together at startup. Switching Vulkan off preserves the two choices for the next time Vulkan is enabled.

The **Active** line shows the renderer, viewport size and UI scale in use now. The switches show your choices for the next launch. If only Native 4K is unavailable, Vulkan and UI scaling still work. On a smaller desktop, turn off **Native 4K** and select **Apply** to clear that notice. A window can be shorter than the desktop because its borders and the taskbar take space.

- Vulkan uses [DXVK 2.7.1](https://github.com/doitsujin/dxvk/tree/v2.7.1), statically linked into the executable. It translates the engine’s existing graphics calls and shaders to Vulkan. Use a Vulkan 1.3 capable graphics driver. The SDK is only needed for building. The driver log is stored in the profile as `StarWarsG_vulkan.log`. If the Vulkan API cannot initialize, startup falls back to Direct3D 9 with both dependent features inactive.
- Native 4K requests 3840 × 2160. In the default windowed mode it uses a borderless window on a desktop at least that size. A smaller desktop keeps the previous resolution. The 4K setting takes precedence over launch dimensions on supported displays.
- HD UI scaling works independently of 4K. Use **−** and **+** or the left and right arrows on the selected row to adjust the scale from 80% to 115% in steps of five percentage points. It starts at 110%. The scene keeps its original resolution.
- To recover from an unusable display setting, close the game and set `Vulkan=0` in the profile’s `enhancements.ini`.

### Adding an engine feature

Give each new enhancement its own stable key and entry in [the feature catalog](src/game/profile/enhancements.hpp). The catalog supplies the panel, defaults and persistence. Keep the entry unavailable until its implementation is ready. Use `engine::enhancements::Enabled(Feature::…)` at the point where the behavior changes so the master switch and the individual choice both apply. Keep the existing path when disabled. Verify both settings, a fresh launch, and the return to stock behavior before shipping.

## Prerequisites

- Windows x64, Python 3.14 and .NET Framework 4.8 with WPF.
- Visual Studio 18 Community with the x64 C++ tools, MASM, Windows SDK, CMake and Ninja. The GUI can select another Visual Studio installation containing `VC` and `Common7`.
- The x64 Vulkan SDK with Vulkan and SPIR-V headers and glslangValidator. The first CMake configure downloads SHA-256 pinned DXVK and libdisplay-info source archives into the build tree. CMake also accepts local source directories through FETCHCONTENT_SOURCE_DIR_DXVK and FETCHCONTENT_SOURCE_DIR_DISPLAY. Third-party license notices are embedded in the executable.
- Private local inputs listed below. They are present in the migrated working folder and ignored by Git. Restore them locally after a fresh clone.

| Folder | Required local files |
| --- | --- |
| `dependencies/` | `steam_api64.dll`, `steam_appid.txt`, `mss64.dll`, `bink2w64.dll` from the supported FoC runtime |
| `dependencies/MSS64/` | `mss64.dll`, `mss64dolby.flt`, `mss64ds3d.flt`, `mss64dsp.flt`, `mss64eax.flt`, `mss64midi.dll`, `mss64mp3.asi`, `mss64srs.flt` |
| `resources/fonts/` | The four private `EmpireAtWar-*.ttf` files listed with hashes in [provenance.json](resources/fonts/provenance.json) |

Local and tagged builds embed the original FoC icon from `dependencies/StarWarsG.ico` for Explorer and the game window. Keep this file out of Git. Local builds without it use the [Engine Builder insignia](resources/EngineFork.ico). Tagged builds require the icon. No separate icon file is needed at runtime.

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

## Modded menu loading

At full texture quality, the engine saves converted copies of large, non-power-of-two DXT3 and DXT5 command bar textures in `%LOCALAPPDATA%\EngineFork\FoC\cache\command-textures`. The first launch after a mod update can take longer. Each load checks the selected source file and the saved pixels. Changed, missing or damaged entries use the normal DirectX conversion.

The cache has 16 slots (up to 171 MiB in total). You can delete the `command-textures` folder while the game is closed. The engine rebuilds it as needed. Saves and mod files stay in their original locations.

## Main menu responsiveness and Windows Page Heap

Keep **Page Heap off for normal play and performance tests**. Use it only when diagnosing heap corruption. The menu runs a live tactical battle. Full Page Heap makes Windows check every heap allocation, which can slow both startup and the battle even with stock assets. This setting follows the executable name across installations and survives a rebuild or reboot.

Close the game first. In an administrator terminal with [GFlags from Debugging Tools for Windows](https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/gflags-commands), run the command for the action you want. Launch the game again after a change.

| Action | Command |
| --- | --- |
| Check which programs have Page Heap enabled | `gflags /p` |
| Restore normal menu performance after debugging | `gflags /p /disable StarWarsG.exe` |
| Turn on full Page Heap for a memory investigation | `gflags /p /enable StarWarsG.exe /full` |

The toggle affects every copy named `StarWarsG.exe` on this PC. The engine's native dispatch and original-image guards stay active in either mode.

## GitHub releases

See the [player release guide](RELEASE_README.md) for downloads, verification, installation, updates and rollback. The [release workflow](.github/workflows/release.yml) runs on a pushed stable tag such as `v1.2.3`. Tag the reviewed commit after testing it. The following commands publish a real release when pushed.

```powershell
git tag -a v1.2.3 -m "Forces of Corruption engine v1.2.3"
git push origin refs/tags/v1.2.3
```

Use increasing versions with three decimal components from 0 to 65535 and no leading zeros. Reserve `v0.0.0` for local builds without a release tag. The tag supplies the Windows product version and the in-game update comparison. Ordinary local builds use the nearest matching Git tag and keep the private fonts and runtime staging described above.

The Windows runner restores the original 16, 32 and 48 pixel FoC icon from the repository Actions secret `FOC_ICON_BASE64`. The workflow verifies its SHA-256 before building. The icon is part of the downloadable executable and can be extracted from it. The workflow does not publish a standalone icon file.

To provision the secret for a new repository, run this once from the repository root in PowerShell with GitHub CLI signed in to the target repository.

```powershell
[Convert]::ToBase64String([IO.File]::ReadAllBytes((Resolve-Path .\dependencies\StarWarsG.ico).Path)) | gh secret set FOC_ICON_BASE64 --app actions
```

The hosted Windows job builds from source with the Windows font fallback and skips private runtime staging. It checks the build record, version, SHA-256 and absence of private font resources. A separate job checks the tag still points to the built commit and publishes the executable, checksum and versioned guide with GitHub's change notes. The build does not run Steam or validate gameplay. Test on a disposable installation before tagging. Do not upload the ordinary local build, private inputs, symbols or build tree.

For a local rehearsal in PowerShell 7, set `$env:FOC_RELEASE_TAG = 'v1.2.3'`, run `.\Build-Engine.bat --no-pause`, then run `.\tools\prepare_release.ps1 -Tag $env:FOC_RELEASE_TAG` after success. Clear the variable with `Remove-Item Env:FOC_RELEASE_TAG` when done. Tagged builds use `build/release-native` and replace the usual verified drop-in. Packaging writes `build/release` without publishing. The workflow also compiles [the release checks](tools/test_updates.cpp) with MSVC and runs them against the drop-in.

The engine requests the latest release from this repository once per launch. The request is anonymous, so private repositories produce no in-game notice. The release link is pinned to this repository. Update both the request path and the allowed release URL in the update checker if the project moves.

## Verbose logging checks

Run the following with Steam signed in and a verified drop-in. The test uses a private copy of both Data trees and checks the defaults, live toggles, a new process, a paused campaign and the master switch.

~~~powershell
python -B tools/test_verbose.py "C:\Program Files (x86)\Steam\steamapps\common\Star Wars Empire at War"
~~~

## Renderer checks

With Steam signed in and a verified drop-in, run the following from the source root. Supply the stock installation containing both Data trees. The runner copies them under the build directory, so allow several GB of free space. It uses only hidden windows and a new test profile. Logs and backbuffer captures stay in the check-render-* folder.

~~~powershell
python -B tools/test_vulkan.py "C:\Program Files (x86)\Steam\steamapps\common\Star Wars Empire at War"
~~~

## Use and rollback

Close the game. Back up the original `corruption\StarWarsG.exe` outside the installation. Copy only the verified replacement into `corruption`. Keep the existing `swfoc.exe`, runtime files, `corruption\Data` and `GameData\Data`. Sign in to Steam and launch the replacement directly. Restore the original executable to switch back.

Direct play uses a separate profile at `%LOCALAPPDATA%\EngineFork\FoC`, with saves under `userdata\Save`. Existing original-game saves are not imported automatically. Historical diagnostics, test suites, game assets and previous builds are outside this source repository.
