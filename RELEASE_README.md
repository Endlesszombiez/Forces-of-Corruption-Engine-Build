# Forces of Corruption engine

This is a Windows x64 replacement for **`corruption\StarWarsG.exe`** in the Steam edition of *Star Wars: Empire at War – Forces of Corruption*. You need the installed base game, the expansion and a signed-in Steam account. This download contains no game data, runtime DLLs or private game fonts. The release uses Windows fonts, so text may look different from the original.

## Choose the right download

| Release asset | What to do with it |
| --- | --- |
| `StarWarsG.exe` | The only file to copy into the game folder. |
| `StarWarsG.exe.sha256` | Keep beside the download until you verify it. |
| `README.md` | Save these instructions with your backup. |

GitHub also shows source archives. You can skip those to play. The executable needs no separate launcher, Python, compiler or Vulkan SDK.

## Before replacing anything

1. Exit the game. In Steam, open the game's **Manage → Browse local files** menu. Find `corruption` and `GameData` in the same installation.
2. Copy the original `corruption\StarWarsG.exe` to a clearly named folder **outside** the Steam library. Keep this original even when upgrading from an earlier engine release. Save a separate copy of the last working replacement.
3. Back up your saves. For an existing engine profile, copy `%LOCALAPPDATA%\EngineFork\FoC` to a safe location. Keep your original game saves and any mod files intact.
4. Download both the executable and checksum from the **same** [GitHub release](https://github.com/Endlesszombiez/Forces-of-Corruption-Engine-Build/releases). Avoid third-party mirrors.

Open PowerShell in the download folder and run the following. A mismatch means you should discard the download and try again. The checksum checks file integrity. It does not establish publisher identity.

```powershell
$expected = ((Get-Content -LiteralPath .\StarWarsG.exe.sha256 -Raw).Trim() -split '\s+')[0]
$actual = (Get-FileHash -LiteralPath .\StarWarsG.exe -Algorithm SHA256).Hash
if ($expected -ne $actual) { throw 'Checksum mismatch. Do not install.' }
"Verified SHA-256 $actual"
```

## Install and launch

Copy the verified `StarWarsG.exe` into `corruption`, replacing only the executable you backed up. Leave `swfoc.exe`, the Steam, Miles and Bink files, both Data trees and all mod folders in place. The installed layout should still include the following.

```text
Star Wars Empire at War\
  GameData\Data\megafiles.xml
  corruption\
    StarWarsG.exe
    swfoc.exe
    steam_api64.dll
    bink2w64.dll
    mss64.dll
    MSS64\
    Data\megafiles.xml
```

Sign in to Steam and run **`corruption\StarWarsG.exe` directly**. Launching from Downloads or the base game folder will fail. The engine starts windowed by default. Try the main menu and a new campaign before opening a valued save. Save to a new slot, close the game completely and load that slot after restarting. Keep backups until you have confirmed the campaigns and mods you use.

## Settings, saves and mods

- The engine profile is `%LOCALAPPDATA%\EngineFork\FoC`. Its `userdata\Save` folder is separate from the stock game's saves. The engine does not automatically import them.
- Open **Options → Enhancements** to change optional features. Enable the master switch, choose features and select **Apply**. New profiles start with enhancements off. **Cancel** or **Esc** discards pending edits.
- Direct3D 9 is the default. Optional Vulkan rendering requires a suitable Vulkan 1.3 driver and a restart. If display settings prevent you from reaching the menu, exit and set `Vulkan=0` in the profile's `enhancements.ini`.
- Keep existing mod versions and launch arguments with their matching saves. For troubleshooting, start once without mods or loose replacements and use a new save slot. Avoid overwriting a modded campaign during that test.

## How updates work

On each launch the engine sends an anonymous HTTPS request to [GitHub's latest release](https://github.com/Endlesszombiez/Forces-of-Corruption-Engine-Build/releases/latest). The request carries no saves, Steam account details or profile files. GitHub receives normal connection information such as your IP address.

Only a newer stable engine version shows a notice in the main menu. **View on GitHub** opens that release in your default browser. **Not now** dismisses the notice until the next launch. You can also enter a game immediately. A late result waits until you return to the main menu. There is no automatic download, installation or restart.

If the network is unavailable, GitHub cannot be reached or the repository is private, the menu stays quiet. You can always check the releases page manually. To see your installed engine version, right-click the executable and open **Properties → Details → Product version**. Use the same backup, verification and installation steps for upgrades.

## Roll back or recover

Close the game and copy your backed-up original `StarWarsG.exe` back into `corruption`. To return to an earlier engine release, restore its verified executable instead. Keep the separate engine profile and backed-up saves. Steam updates and file verification may restore the stock executable. Check its version before reinstalling a replacement.

| Symptom | First checks |
| --- | --- |
| The game closes before the menu | Check both `megafiles.xml` paths, Steam sign-in and the original runtime files. Confirm you launched the expansion executable. |
| A DLL is missing | Back up mods and custom files, then use Steam's **Installed Files → Verify integrity of game files** to restore the installation. Avoid downloading individual DLLs. |
| My saves are missing | Check which executable you launched, the Windows user profile, the active mod and the engine's separate save directory. |
| A release link returns 404 | Check repository access in the browser. Private releases require a GitHub account with access. |
| A new build causes a crash | Restore the previous executable, keep the affected save and note the first failing action. |

## Report a problem

If the menu opens, enable **Options → Enhancements → Verbose logging** with the master switch on, apply, then restart and reproduce the problem. Review the matching `%LOCALAPPDATA%\EngineFork\FoC\logs\verbose-*.log` locally and remove private information before sharing excerpts. Disable logging afterward.

Include the release tag, executable SHA-256, Windows version, graphics backend and driver, mod names and versions, steps to reproduce, expected result and what happened. Mention whether the previous version works with the same save. Use the [project issue tracker](https://github.com/Endlesszombiez/Forces-of-Corruption-Engine-Build/issues) if available. Keep game files, credentials and personal data out of public reports.
