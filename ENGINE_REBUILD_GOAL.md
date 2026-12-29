# Persistent goal | Rebuild the Forces of Corruption engine

## Mission

Build a modern Windows x64 Forces of Corruption engine in a **separate Git worktree**. Replace the internal execution model end to end. Preserve the interfaces used by the base game, mods, existing saves and the installed runtime. The player should be able to swap one StarWarsG.exe into corruption and play. No mod conversion, launcher, additional DLL, external service, development checkout, Python runtime or data edit should be required.

The user authorizes changes to internal algorithms, object storage, update order, scheduling, AI implementation, random-number consumption, rendering and threading. Historical instruction order, identical old AI choices, pixel hashes and old RNG traces are diagnostics, not acceptance gates for the replacement. Stock gameplay takes priority if a mod exposes a conflict. Investigate the generic interface and fix it for both. Preserve the game people play, including its rules, authored content, capabilities, visual quality, intended speed and mod controls.

This is a persistent implementation assignment. Start with the bootstrap and the first playable slice below. Continue building, measuring, testing and replacing subsystems without waiting for routine approvals. Do not end at a design document, job queue, successful link, isolated microbenchmark or demonstration available only in a test harness.

## 1. Isolate the work and recover the tested baseline

The original checkout is read-only for this assignment. The user explicitly overrides the main-checkout instruction in AGENTS.md for this worktree and permits different internal execution and historical random draw order. Retain its other instructions, including the local-source-only investigation rule, no Graphify or understand-anything, safe testing and release checks. Read the project instructions, README.md and ENGINE_DISTRIBUTION.md from the recovered baseline. Preserve each file's existing line endings. Use CRLF for new text.

| Local reference | Value |
| --- | --- |
| Original checkout, called ROOT below | `C:\Users\lckre\Documents\GitHubProjects\Forces of Corruption Engine Build` |
| Suggested new branch | `engine-rebuild` |
| Starting local commit on performance | `07d21d0b5a53b4877dc42e3bf3c774c31ac386d0` |
| Local source overlay, relative to ROOT | `build\goal-handoff\aff5414f-source-overlay.zip` |
| Overlay SHA-256 | `605d50677767ee6e77aadcda8660a0b6efe088bf8263a429839ed86ab89e3adc` |
| Original build record | `build\records\20261229T132326Z\result.json` |
| Input manifest in the same record directory | `inputs-after.json` |
| Manifest SHA-256 | `938d574a21cc477faa82024f10dbcab6888e3ebdcaaf7eb060e1c2c0349dc545` |
| Archived executable and PDB directory | `build\sim-scale\pkg-20261229T132326Z` |
| Tested executable SHA-256 | `aff5414f08e12a5f8aa03727ef9922d92a2a91e6199963d0c2fac5512214080e` |

1. Inspect the active worktree, branch, status, worktree list, running builds and game processes. Work only in the designated rebuild worktree. If launched in the original checkout, leave it untouched and obtain a separate worktree through the host. Verify the base by SHA. The local branch was ahead of its remote, and a plain checkout omits 71 modified and 43 untracked files. Never reset a dirty tree or assume a branch name identifies this revision.
2. On the **first run only**, verify both archive and manifest hashes. Inspect the ZIP entries. Expect 114 relative files under src/game and tools plus the audit at the root, 114 total. Reject absolute paths, traversal, links or unexpected content. Apply only to a clean new checkout at the pinned commit, checking the effective destination of every entry. The overlay intentionally replaces 71 tracked files. On resume, check the progress ledger and actual hashes before taking any action. Never reapply over implementation work.
3. The manifest contains 4,350 unchanged Git inputs, 95 overlaid build inputs and 17 ignored private inputs. Copy only the required missing private dependencies and fonts from ROOT into the corresponding ignored paths after checking their hashes. Keep them private and untracked. Verify all 4,462 bytestring hashes against the manifest before editing. Do not copy CMake caches, staged installations, personal profiles, game assets or the old build tree. If local artifacts have moved, recover from the pinned archive or verified sources and document any unresolved differences. Do not silently switch to an older base.
4. Preserve a local source checkpoint of the recovered baseline and a copy of this goal in the rebuild worktree. Keep generated packages, symbols and evidence under its own build directory. Keep a verified fallback per milestone and never overwrite the only known-good copy. Do not merge into performance, push, install or publish as part of this goal.
5. Run `.\Build-Engine.bat --no-pause` there. Validate the new build record, successful configure and compile, unchanged source inputs and artifact hashes, including the selected drop-in. A fresh local compile can have a different binary hash. Verify it independently. Serialize builds and package creation across worktrees. Use a fresh build directory after build-system changes. Keep GUI and batch builders in sync. For a compile-only iteration use `python -B tools/build_fork.py --jobs 4`.

## 2. Define compatibility in terms of observable behavior

Maintain a living interface checklist with the consumer, contract, test fixture, expected behavior, actual result, build ID and outstanding risks. Cover all of the following.

- **Deployment and startup.** FoC only. Both installed Data trees, Steam authentication, Miles, Bink, original-image access protection and native dispatch guards stay active. Never execute or load the retail executable to implement missing behavior. Keep direct launch, command-line flags, settings, mod selection and restart, optional enhancements, existing renderer choices and the private profile under %LOCALAPPDATA%\EngineFork\FoC. Reverting the executable must remain sufficient.
- **Content.** Keep archive and loose-file precedence, Workshop and local mod paths, fallback chains, XML defaults and inheritance, names, case rules, localization, maps, models, animations, particles, textures, audio, shaders, UI definitions and error handling. Include heavily modded and uncommon inputs. Preserve author-controlled limits and overrides. No mod-name branches.
- **Scripts and gameplay.** Inventory Lua globals, object handles, queries, iterators, return values, errors, event timing, coroutines, isolated states, story triggers and immediate side effects. Preserve simulation time units, weapon and hardpoint behavior, movement, visibility, economy, tactical and galactic logic, build queues, reinforcements, hero behavior and victory conditions. An immediate spawn must be available to the next script instruction. Preserve public command identity and ordering promises.
- **Persistence and networking.** Preserve existing save readers, writers, IDs, references and serialized formats. Test old-to-new loads, new-to-new round trips and rollback loads using the previous compatible build. Preserve multiplayer protocol, lockstep requirements and replay semantics. Verify same-build determinism under worker and render timing changes. Test mixed versions where supported. A divergent legacy replay or peer requires compatible execution or an explicit unresolved compatibility finding. Never advertise mixed-version safety from a single-player trace.
- **Internal freedom.** Retain layouts, calling conventions, registration addresses and ownership rules wherever native callers still depend on them. Put adapters at these boundaries. New storage, algorithms and schedules behind them can be entirely different. Retire a legacy path only after tracing its callers and proving equivalent external behavior. Avoid running two authoritative simulations or persisting duplicate state.

Classify any divergence. An AI picking a different legal target among peers may be acceptable. A missing scripted event, ignored XML preference, lower fire rate, lost order, stale object reference, altered mission outcome caused by a broken rule or worker-dependent command outcome is a defect. Check event sequences and invariants directly. Where exact historical traces legitimately change, compare paired scenarios across seeds for targeting, damage, survival, resource curves, mission progression and time to completion. Record why differences are permissible. Keep exact checks on unchanged paths.

## 3. First implementation milestone

Start with one **real tactical space battle** that exercises a new simulation scheduler and an independent render consumer together. Build through the full chain from a simulation tick to actual presentation. Use a stock battle first, then the 36- and 72-order Thrawn's Revenge fixtures. Keep the current path selectable for controlled comparisons.

1. Trace the loop through leaf_act, leaf_acq, mode and object updates, scene advance, hierarchy pose publication, queued geometry, callbacks and presentation. Draw the actual read/write dependency graph. Identify the owner, mutation sites, minimum lifetime, timing source and last consumer of every field used across a thread boundary. Reuse existing profiling and tests.
2. Separate simulation time, render time and wall time. Establish an authoritative fixed-step clock with normal, pause, fast-forward, replay and network pacing. Timestamp input and apply it at deterministic boundaries. Track backlog explicitly. Never discard required ticks or slow game time to make frame statistics look good.
3. Publish a bounded sequence of immutable scene snapshots containing stable object identities, transforms, current and previous poses, visibility, camera and lighting, material state, projectile paths, effects and owned dynamic geometry. Include frame and asset generations. Handle spawn, destruction, teleport, attachment changes and camera cuts. Retain resources until all consumers and GPU submissions finish. No live model, object, Lua, transient buffer or borrowed callback pointer may leak across this boundary.
4. Establish one graphics owner with a legal device lifecycle. Keep window messages, input, Steam, audio, synchronous graphics results and thread-affine callbacks on their required owners. Resolve callbacks before publication or provide an explicit ordered response. Account for device reset, resize, map unload, mod restart, shutdown, worker error and backpressure. Never let an old generation draw into a new scene.
5. Consume the snapshots independently. Interpolate visual transforms on a consistent timeline, sample camera input responsively, and preserve animation, particle, projectile and audio timing. Include UI, shadows, transparency, overlays and postprocessing in the ownership plan. Keep unsupported scenes on a whole, tested fallback until ready. Count every fallback and identify its reason.
6. Prove actual overlap on a timeline. Show simulation tick N+1 running while snapshot N is drawn, successful unique moving-camera frames between ticks, and safe reclamation during destruction. Exercise artificial delays in isolated tests for producer and consumer stalls. Report queue depth, age, latency, CPU time, waits and overlap. A queue that immediately waits after every submission fails this milestone.

When the owner is late, bound memory and visual latency. Coalesce superseded presentation data only where no gameplay event, resource release or effect transition is lost. Count coalescing separately. Repeated pictures, UI counter changes and camera-only motion cannot establish full-speed combat.

## 4. Replace the rest of the execution model

Pursue these workstreams as one architecture. Reorder work according to measured critical paths. Maintain a playable build throughout and integrate each replacement into real stock and mod gameplay.

### Object processing and simulation

- Trace object creation, destruction, registration, signals, multiplayer IDs and save references. Introduce generation-checked internal handles and contiguous component storage for hot data. Keep stable external identities and synchronous script semantics. Start with transforms, spatial membership, affiliation, weapon state and relevant collision geometry. Avoid rebuilding a full copy of the world for each query.
- Give every phase explicit inputs, outputs, write ownership and publication rules. Use a persistent job pool with bounded work, cache-friendly chunks, thread-local scratch, priority for deadline-critical tasks and a serial path. Reuse existing worker infrastructure where suitable. Measure scheduling overhead, worker idle time, contention and imbalance.
- Replace repeated global scans with maintained spatial indices and reverse references. Batch target acquisition, perception, threat evaluation, collision broad phase, fighter avoidance and pathfinding. Use deterministic reductions and stable tie handling. Revalidate candidates after earlier damage or movement. Apply authoritative hits, commands, Lua, ownership changes and lifecycle transitions in a defined order.
- Separate deterministic gameplay randomness from visual randomness where the save, replay and network contracts permit. Never make gameplay depend on worker completion order, frame rate or hardware concurrency. Test serial and parallel modes with different partition sizes and injected scheduling jitter.
- Extend the new scheduler beyond space combat to land, galactic strategy, campaign AI, production, transitions, story execution and saves. Track remaining old execution paths explicitly. A tactical-only prototype is intermediate work.

### Rendering, animation and effects

- Move pose evaluation, visibility, culling, lighting, render-list formation, animation sampling, particle preparation and sorting onto owned parallel inputs as their dependencies permit. Keep collision and targeting on authoritative simulation poses. Preserve per-effect ordering and authored behavior.
- Batch geometry and compatible state transitions. Evaluate instancing, persistent buffers, pooled allocations, command recording and GPU particle work where justified. Preserve blending, depth order, unsupported materials and mod shaders. Measure each change on both supported graphics paths. Consider a new backend only with evidence of a net benefit and a complete deployment and compatibility strategy.
- Prioritize whole passes and scene ownership. Earlier tiny worker draw batches stalled on device dependencies. Earlier shader and depth experiments did not deliver sustained independent rendering. Use the archived measurements to avoid repeating those designs unchanged.

### Resource lifetime and spawning

- Separate asset resolution, I/O, decompression, parsing, decoding, upload and publication. Key caches by content identity, mod chain and generation. Deduplicate concurrent loads, bound memory, and support cancellation and unloading.
- Prepare declared reinforcements before their arrival when the game actually knows what is coming. Use pools and batched placement searches for waves. Keep a correct synchronous path for unexpected Lua spawns. Measure cold and warm launches separately. No benchmark-specific preloading or invisible postponement of gameplay.
- Stress save/load during asynchronous work, mod switching, shutdown, repeated battles and cold resource misses. Do not let pending work survive its owning mode.

## 5. Measure the result honestly

The prior tested 72-order case reached **13.25 changed center samples/s**, with 4.76 and 2.60 lows. During steps 1100–1250 the GPU-timed run averaged **50.77 ms per simulation update**, **35.92 ms per CPU render call** and **11.25 ms of overlapping GPU time**. The main thread used about 0.985 CPU seconds per wall second. A reinforcement update took about 349 ms. The 36-order case reached 20.71 changes/s despite 30.00 presentations/s. These are reference observations from the prior hardware and executable. Re-establish them locally.

The normal simulation budget is 33.33 ms per update. The frame budgets are 16.67 ms at 60 FPS and 13.33 ms at 75 FPS. Independent scheduling alone cannot meet all three from these starting costs. Prioritize reducing total work and overlapping it. Do not add overlapping GPU and CPU timings.

Use tools/test_battle_distribution.py, tools/analyze_battle_frames.py, tools/test_combat.py, tools/test_production_queue.py and the other relevant local tests. Confirm their current arguments and safety before running them. Keep the original inputs private. Useful local fixtures relative to ROOT are:

- 32 orders from build/distribution/live.log as previously selected.
- 36 orders from build/distribution/fleet.txt, SHA-256 a11089fd2fe70d49e29eb9c9a4fad596ca6bb748aaa800a1ed9380282c498b45.
- 72 orders from build/sim-scale/tier72.txt, SHA-256 73cca134a39fca121616cef8ad2de5628b68502d425728982fb19ecf7db21c33.

For the primary comparison use the same 22-player Thrawn's Revenge Instant Action formation, fixed camera, 1280×720 Vulkan, 4× MSAA, existing enhancements, cap 144, normal speed and steps 500–1350. Record steps 1100–1250 separately and include spawn 126 and waves 746, 777 and 808 in the hitch report. Orders are spawn requests, not live unit counts. Log actual active units, hardpoints, fighters, projectiles and effects. If outcomes shift, match workload and elapsed simulation time as well as tick numbers. Add moving-camera and ordinary player-resolution runs. Recheck base defaults and Direct3D 9.

- Repeat baseline and candidate in alternating order under comparable load. Use at least three independent runs per final primary configuration and longer runs for meaningful tail statistics. Report all runs, observed variance and outliers. Separate intrusive profiling, GPU timing, readback and normal timing.
- Report successful presents, distinct gameplay frames, average FPS, frame-time median, p95, p99, p99.9, worst, 1% and 0.1% lows and sample counts. Use a documented slowest-tail mean convention. The prior central RGB hash is a useful continuity check. Add image-region and motion checks that exclude counters, UI and noise, plus actual camera and object movement. Do not equate a changed pixel with a correct frame.
- Report steps per second, intended versus actual simulation time, accumulated debt, fast-forward ratio, end-to-end input latency, snapshot age, CPU time by thread and core, GPU timestamps and utilization, memory peaks, allocation and upload spikes, job occupancy, synchronization and queue waits. State when a metric is unavailable. Correlate long frames to owning work.
- Compare serial, 1, 4 and appropriate hardware-scaled worker counts. Include heavy capital ships, fighters, projectiles, simultaneous explosions, large waves, long campaigns, stock and both major mods. Scale down and up around the 60 FPS threshold. Report the highest repeatedly passing workload and the first failing one at each setting. Keep the 72-order stress case even if a smaller tier passes.

## 6. Validation and safe operation

Never overwrite the user's installation, original game data, Workshop files, personal profile or shared saves. Keep tests hidden and non-activating, explicitly WINDOWED with EAW_DEV_BACKGROUND=1 and an absolute private LOCALAPPDATA ending in a unique check-* directory. Launch directly from an isolated FoC layout with original runtimes and both Data trees. Use disposable writable copies. Only capture fixture render targets. Never force focus, readiness or gameplay eligibility. Run one game probe at a time. Leave any user game alone and continue independent work while it is active.

For every candidate check the actual executable SHA-256 and matching symbols, Steam startup, native dispatch, guards, clean shutdown and a fresh-process campaign reload with advancing frames. Exercise stock before mod promotion. Maintain a regression matrix for:

- Stock land and space, galactic conquest, Thrawn's Revenge, Revan's Revenge, local mods, Workshop, loose-file precedence, mod restart and existing enhancements.
- Lua state isolation, commands, mission triggers, fog of war, hit detection, target choices, movement, AI activity, damage, spawns, deaths, production cancellation versus control, retreat, victory and defeat, tactical transitions and campaign progression.
- Cold and warm resources, pause, normal speed, fast-forward, replay, network synchronization when peers are available, map unload, missing assets, repeated restarts and long-duration soak runs.
- Stale handles, partial initialization, exceptions, cancellation, queue saturation, generation rollover, race detection, deadlock watchdogs, memory growth and device loss. Use deterministic standalone stress tests alongside actual play.

Keep the first failing case, logs, configuration, symbols and reproduction steps. Fix regressions before enabling affected paths by default. Missing coverage remains unverified. Do not treat a crash-free smoke test as proof of universal compatibility.

## 7. Persistence and completion

Maintain ENGINE_REBUILD_PROGRESS.md in the new worktree. Update it after each meaningful checkpoint with the current milestone, actual architecture and ownership, replaced and remaining paths, build and fallback IDs, exact commands, test matrix, measurements, rejected approaches, unresolved risks and the next executable action. Keep large or private evidence under build. On every resume, read the ledger, inspect status and active processes, and verify outputs before repeating any state-changing command. Continue autonomously without creating duplicate goals.

The release target is a single directly playable StarWarsG.exe running the replacement architecture by default, with no known base-game or mod regressions. Demonstrate **75+ average distinct FPS, 60+ FPS 1% low, 50+ FPS 0.1% low**, full intended simulation speed without accumulating debt, responsive camera movement and removal of recurring severe stalls in the primary massive battle. Keep detailed results for progressively larger tiers and the maximum verified sustained 60 FPS workload.

Treat a target miss as an engineering finding. Quantify what remains on the critical path, try other safe designs and preserve the fastest verified compatible build. If a genuine technical limit remains after pursuing the alternatives, document measured bounds, what was tried, why it failed, and exactly what would be needed to proceed. Do not mark unmet targets complete. Deliver the architecture map, migration and compatibility ledger, reproducible benchmarks, build record, tested drop-in location, rollback steps and outstanding limitations.
