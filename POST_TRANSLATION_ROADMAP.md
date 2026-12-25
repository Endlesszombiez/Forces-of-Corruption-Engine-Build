# Forces of Corruption feature roadmap

**Goal.** A player who has FoC and both Data trees installed can launch the enhanced executable against the files they already own, choose native 3840 × 2160 with readable controls, inspect any installed unit model from the main menu, and opt into HD unit meshes. The base installation remains the source of game data. Steam, Miles and Bink retain their existing roles.

**Status.** Proposed milestones from the original EngineFork roadmap. Translation sign-off and feature acceptance are still to be verified for this checkout. Preserve the single drop-in `corruption\StarWarsG.exe` and default stock behavior. Keep optional packs separate from installed data. Follow [the engine compatibility and testing rules](AGENTS.md).

## 0. Sign off the 1:1 translation

- Record the exact retail edition, executable and data revisions covered by the 1:1 claim. Inventory shipped modes, content readers and runtime entry points. Give each a reference, a verification method and a result. Track unresolved behavior, original-engine fallbacks and fixture-only coverage explicitly.
- Verify a clean build from recorded inputs. Exercise ordinary startup through the main menu, campaign and skirmish, galactic travel, space and land battles, return to campaign, old-save loading, fresh-process restoration and normal exit. Include every other mode in the declared scope. Compare behavior against preserved reference evidence. A battle should preserve participant identity, losses, ownership and persistent state across its return and reload.
- Archive the accepted executable, reproducible source snapshot including local edits, runtime identities, content hashes, reference captures and test results together. Obtain explicit translation sign-off before opening milestone 1.

## 1. Establish the enhanced executable's compatibility tests

Run this repository’s unenhanced FoC build against the signed-off reference suite and reconcile divergences before adopting it. Reuse the existing install discovery, archive search, profile, model and render paths. Consider a new renderer or engine only if a measured requirement is still out of reach. Evaluate such a prototype on the same stock data and tests before selecting it.

Build a repeatable test set from a clean stock install, representative older supported profiles and saves, and a loose-file mod that overrides a stock unit. Record which asset wins in each case. Stage writable profiles, save copies, caches and add-ons separately from shipped content. Carry this set through every later milestone.

**Exit test.** A clean enhanced executable boots directly from stock archives with zero HD downloads or data conversion, loads the selected old saves, plays the reference scenarios and reproduces the recorded mod lookup order. Hash the base data before and after. Record compatibility by edition and data revision tested.

## 2. Ship native 4K and independent UI scaling on stock art

- Trace the selected display mode from video options and profile through device creation, scene targets, final composition and input. Offer 3840 × 2160 on supported displays. Retain existing resolutions and provide a timed revert for an unusable mode.
- Give the UI a logical coordinate system with a user-selectable scale. Share the transform across layout, text, clipping and pointer hit tests. Account for the minimap, selection rectangles, tooltips, modal dialogs and screen-to-world picking. Rasterize fonts at the selected scale where supported.
- Test the legacy resolution, 1080p and 4K with small and large UI settings. Inspect the scene target dimensions and final composite. Check text bounds and click actual control edges, minimap positions and world targets. Restart with the saved settings. Measure frame times and peak graphics memory in the same large fleet battle on recorded hardware.

**Exit test.** A player can set 4K, resize the HUD independently, restart, and complete a galactic-to-tactical round trip using stock art. Render-target captures demonstrate native scene resolution and readable composition. Automated probes follow this repository's hidden, non-activating, windowed Background policy.

## 3. Model Viewer

Open the 3D lightbox from Options → Enhancements. Browse installed ALO names, search, rotate, pan, zoom and reset the view. The current viewer shows local mesh geometry in the bind pose with base textures and studio lighting.

**Validation.** Check ground and space models, search and model switching, full rotation, pan, zoom and reset. Reopen the viewer and return to the menu. Check that device resources are released on exit.

## 4. HD units

Use the per-model HD3D folders described in [the player guide](README.md#hd-units). The extension uses 32-bit triangle indices while keeping existing CPU geometry and gameplay state intact. Direct3D 9 and the optional Vulkan backend share the index-buffer path.

**Validation.** Exercise missing, truncated, out-of-range, 16-bit-only and valid high-index replacements. Check both enabled and disabled profiles after restart. Compare the viewer and live scene with the same replacement. Verify loose-file mods, saves, battle transitions and device reset before release.

## 5. Enhanced Enemy AI

Planned only. The entry is unavailable and the current AI behavior is unchanged.

## Implementation landmarks

- `src/game/application/launch_display.hpp` separates startup/profile overrides from renderer mode selection. Trace both when implementing video options.
- `src/game/io/archive_manager.hpp` and `src/game/io/archive_search.cpp` are starting points for stock archive discovery and catalog enumeration.
- `src/game/render/model_asset_names.hpp` records model paths and named variants. `src/game/model/` holds vertex-format and mesh code. Trace a real gameplay model through these paths before choosing the viewer integration point.
- Historical references in the original Star Wars Empire at War workspace include `Decompiled/EngineFork/POST_TRANSLATION_ROADMAP.md`, `Decompiled/EngineFork/ENGINE_FIDELITY_CONVERSATION_2026-12-17.md` and the `NEXT.md` checkpoints under `Decompiled/EngineFork` and `Decompiled/Reimpl`. Use the signed-off snapshot from milestone 0 for comparisons and verify each new build independently.
