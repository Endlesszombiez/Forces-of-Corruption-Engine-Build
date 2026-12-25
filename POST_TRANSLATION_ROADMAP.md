# Forces of Corruption feature roadmap

**Goal.** A player who has FoC and both Data trees installed can launch the enhanced executable against the files they already own, choose native 3840 × 2160 with readable controls, inspect any installed unit model from the main menu, and opt into imported or HD art. The base installation remains the source of game data. Steam, Miles and Bink retain their existing roles.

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

## 3. Build the main-menu Model Viewer on stock content

Add **Model Viewer** to the main menu. Enumerate unit definitions using the active game's content search order, follow variants and model dependencies, and offer a secondary browse-by-model list for installed unit art without a direct unit entry. Show which archive or loose file supplied each selection. Reuse gameplay's model, material, animation and level-of-detail (LOD) loading so the viewer can diagnose the models the game actually selects.

Start with orbit, pan, zoom and frame-to-fit. Add solid, wireframe and solid-with-wireframe modes, animation selection and manual LOD selection. Display triangles for the selected LOD and visible meshes, with a per-mesh breakdown. Count geometry once, independently of repeated material or wireframe draw passes.

**Exit test.** Batch-enumerate the installed catalog, resolve every shipped unit model and record any failures by unit and path. Check counts against a known mesh at each LOD. Visually inspect an animated ground unit and a multi-part space unit. Repeat entry, model switching and return to menu, then launch a battle to catch leaked resources or render state.

## 4. Import a model and use it in-game

Start with native ALO import and its referenced textures and animations. From the viewer, select a model, preview it in staging, list missing or unsupported dependencies and validate scale, skeleton, material bindings, LODs and named attachments. Save valid imports to a separate user pack. Allow a preview-only model to stay in the library, or explicitly bind it as the visual replacement for a named unit from a named content source. Apply the binding after normal asset lookup so a same-name mod override keeps its own art unless selected. Commit a pack only after validation succeeds. A failed import leaves the last working pack available.

**Exit test.** Import a model through the menu, restart, inspect it in the viewer, and field its assigned unit in a real battle. Try a missing texture, unsupported mesh and competing mod override. Disable the pack and verify that the original resolved art returns. A modern interchange format such as GLB can follow once this route is proven.

## 5. Produce and qualify HD unit art

Pilot one animated ground unit and one space unit with hardpoints. Author higher-detail meshes, textures and distance LODs. Preserve the original pivot, scale, skeleton, animation names, attachment points and damage states used by each unit. Keep selection, collision, targeting, projectile origins and gameplay state tied to their established contracts. Package the art through the same viewer/import pipeline players use. Supply stock fallback per unit so partial packs are usable.

**Exit test.** Review stock and HD captures side by side in the viewer and at normal tactical zoom. Replay the same command sequence and compare movement, targeting, firing origins, casualties and save/load with HD on and off. Measure frame times, load times and memory at 4K in a representative large battle. Set budgets against a named hardware target before committing to fleet-wide asset production.

## Release sequence

First release candidate: compatible executable with stock art, 4K and scalable UI. Second: stock viewer, native import and one reversible in-game replacement. Third: optional HD pilot pack. Expand the HD catalog only after the pilot meets its visual, gameplay and performance criteria. Run the stock-only compatibility set for every candidate, including after removing all optional packs.

## Longer-term graphics proposals

The December 17 fidelity discussion also proposed backward-compatible 32-bit mesh indices for high-detail models. Test legacy meshes and large meshes together in the viewer and in battle, including fallback when an enhanced asset cannot load.

Keep Direct3D 9 as the baseline. Benchmark optional DXVK separately before considering a native Vulkan backend. Neither experiment may introduce a required runtime DLL. Compare the same scenes for visual differences, frame times and memory use. Consider independent controls for HD models, textures, lighting, shadows, reflections and original color grading. Verify that disabling every enhancement restores the stock presentation.

## Implementation landmarks

- `src/game/application/launch_display.hpp` separates startup/profile overrides from renderer mode selection. Trace both when implementing video options.
- `src/game/io/archive_manager.hpp` and `src/game/io/archive_search.cpp` are starting points for stock archive discovery and catalog enumeration.
- `src/game/render/model_asset_names.hpp` records model paths and named variants. `src/game/model/` holds vertex-format and mesh code. Trace a real gameplay model through these paths before choosing the viewer integration point.
- Historical references in the original Star Wars Empire at War workspace include `Decompiled/EngineFork/POST_TRANSLATION_ROADMAP.md`, `Decompiled/EngineFork/ENGINE_FIDELITY_CONVERSATION_2026-12-17.md` and the `NEXT.md` checkpoints under `Decompiled/EngineFork` and `Decompiled/Reimpl`. Use the signed-off snapshot from milestone 0 for comparisons and verify each new build independently.
