# Engine rebuild progress

## Recovery, 2026-12-29 UTC

Only work in branch engine-rebuild-isolated. Original checkout occupied engine-rebuild at bb8a09b. Host created a fresh linked worktree from 07d21d0b5a53b4877dc42e3bf3c774c31ac386d0 without fetching. No existing build or game was running. Follow ENGINE_REBUILD_GOAL.md here. On resume check git status, worktree list, running processes, current hashes and latest record before any writes. Never reapply the overlay here.

Local checkpoint b170f81 restores all 114 source entries, 71 tracked replacements and 43 additions. Checked ZIP and manifest hashes against the goal, rejected unsafe destinations and non-files, checked payloads before writing and again on disk. All 4,462 hashes matched record 20261229T132326Z, including 4,350 base, 95 overlay and 17 ignored private inputs. Remaining 19 ZIP entries matched byte for byte. Original aff5414f executable verified at ROOT per goal. Keep it and its PDB untouched. No installation changes. Rollback in a disposable fixture by restoring only the preceding verified executable with all processes stopped.

## Milestone 1

Next run `.\Build-Engine.bat --no-pause` with pinned local dependency archives in a new build tree, validate records and preserve symbols. No replacement path enabled. All gameplay, performance and compatibility checks on this checkout remain open. The goal control reported paused after host handoff. Continue the same objective and never create a duplicate.

### Baseline ownership map

```text
ACT main pump -> input, network, dispatch, Lua services, sound, cursor
   -> SL admission -> Sample_Simulation_Frame -> scheduled events -> refresh cull trees
   -> AAY mode slot 22 -> ACD game mode -> ACC primary and secondary lists
      -> ABT per object -> locomotor, signals, damage, behaviors, immediate list changes
      -> collision list, formations, victory, bombing and timers
      -> scene updates -> Advance_Scene -> update ring slot 7 -> YZ particle groups
   -> tracked models, players, script, story, camera, mode counter, checksum
   -> elapsed mode, effect, GUI and targeting clocks -> ACQ live mode and camera
      -> LZ active mode -> scene_frame Frame -> lighting and camera, submit slot 8
      -> Queue_Hierarchy -> pose/visibility -> mesh tasks -> Render_Queued_Passes
      -> Prepare_Queued_Geometry -> primitive buffer ranges -> sorted/opaque buckets
      -> material callbacks, shadows, distortion, bloom -> UI, movies and overlays
      -> End_Scene -> AAK/AAF -> Complete_Render_Frame -> Present_Render_Window
      -> recovery, invalidate bindings, drain texture reloads, deferred release
   -> frame cap, Sample_Render_Frame, next pump
```

| Data | Writer, time source | Last reader and lifetime |
| --- | --- | --- |
| Clock, events and commands | ACT, SL, integer wall milliseconds and sync frame | ACT commits once at tick start, event handlers and checksum run on owner. Peer counts, checksums and replay waits remain admission gates. |
| Registry, signals, Lua and collision | ACC/ABT update with synchronous side effects | Revalidate at each call. A callback may destroy an object before returning. Keep external IDs and native layouts. |
| Skeleton, attachment flags, world rows | hierarchy_pose evaluates dirty poses, clears 0x20, publishes child matrices and visibility via slot 11 | Collision, targeting and live mesh draws read them. Do not write interpolation into these fields. |
| Scene update ring, wind, group bounds and emitters | scene.cpp and YZ on elapsed mode time | ZF submits, ZE/YY prepare 24-byte vertices. Emission can create slots and detach groups. No borrowed ring or vertex range may survive pass cleanup. |
| Camera, lighting, mesh tasks, material and palettes | scene_frame and queued_passes, render clock and scene time | Stack context expires at Clear_Render_Tasks. Pass 6 changes near bias. Buckets 8 and 11 sort by depth. Pass 8 captures for postprocessing. Renderer slots 7 through 11 and synchronous HRESULTs stay on graphics owner. |
| Device, window, input, Steam, audio, Bink, callback queues | bound owner, wall and render clocks | Before/after callbacks drain on owner, including destruction. Reset and release drain mesh, depth and shader jobs, release frame queries. CPU completion count also advances on failed presents. DXVK has its own command stream and presentation queue. This alone does not prove independent scene rendering. |

Prior narrow mesh and shader submissions did not establish sustained overlap. Do not enable them as a substitute for whole scenes. The old RGB metric includes effects and is not proof of correct motion.

### Interface and regression matrix

All rows require a local build ID and an actual outcome. Pending initially for every row.

| Consumer | Fixture and observable contract | Evidence and remaining risks |
| --- | --- | --- |
| Direct launch | Both Data trees, installed Miles/Bink, Steam, native dispatch, image guards, hidden window, clean exit | Pending stock, D3D9, Vulkan, reset, restart, fallback, flags and private profile |
| Mod and content authors | Workshop TR/RR, local overlay, XML inheritance, asset lookup, localization, loose-file order, HD models, textures, shaders, UI and audio | Pending normal, uncommon, missing inputs and mod switching |
| Tactical player | Stock space/land, movement, hit and death, fog, targeting, reinforcements, hardpoints, retreat, win/loss, transitions and camera | Pending combat, production control/cancel, wave and motion tests |
| Scripts and strategy | Lua globals, handles, iterators, isolated states, errors, immediate spawn queries, coroutines, story, heroes, AI, economy, production | Pending inventory, invariants, scenario comparisons and campaign soak |
| Save readers | Stock writer then fresh reader, IDs, object references, metadata, credits, advancing frames | Pending old/new and rollback pairs, both mods |
| Multiplayer and replay | Worker counts and jitter, commands, checksums, network pacing, legacy peers and replay | Pending, no mixed-version safety claim |
| Engine and renderer | Stale handles, queue pressure, delayed workers, generation changes, failures, shutdown, device loss, cold/warm load, allocs and memory | Pending stress, race checks, watchdog, lifetime and long runs |

### Build in progress

Reused only SHA-256 checked archive.tar files from the two local FetchContent source downloads at the matching relative paths under build/native/_deps. No cache reuse. Started `.\Build-Engine.bat --no-pause` with output in build/baseline.log, record 20261229T142119Z. Verified archived PDB against the original record and both fleet text hashes against the goal. Six tests passed with `python -B tools/test_battle_frames.py`. Compiler inputs remain untouched during the baseline build. Candidate fixed-step header staged under build until validation. Test game root is `C:\Program Files (x86)\Steam\steamapps\common\Star Wars Empire at War` ($game below).

### Verified baseline 20261229T142119Z

Exit 0, configure and compile both 0, source_unchanged true. Inputs before and after both hash to the pinned manifest 938d574a…dc545. Independently rehashed 4,462 files, every native artifact and the selected drop-in. Retained build/milestones/20261229T142119Z/StarWarsG.exe (2fbc59fc873540ee8f01f85ef8c9a4bdfac204020fa3b6c8e71550aaaa4e29cd), starwars_engine.pdb (09170601be01f84444e46a5751fa1f9d64364bbe7afda681873402f67698dfc0), result.json and inputs-after.json. Seven analyzer tests now pass, including incomplete regional samples. Baseline stock checks started via `python -B tools/test_rebuild_checkpoint.py "$game"`. Next complete stock checks then benchmark both fixtures. Candidate edits pending in build/scheduler-edits.json and build/fixed_step.hpp. Leave the local source checkpoint and original archive intact.

### Stock outcome for 20261229T142119Z

`python -B tools/test_rebuild_checkpoint.py "$game"` exited 0. Hidden non-activating WINDOWED processes ran in sequence. Each used a new check-* absolute LOCALAPPDATA, Steam, the native engine and copied runtime and Data trees. All four launches passed the recorded guard, dispatch and shutdown checks. Vulkan skirmish check-base-space-cohj5707 passed at sampled frame 1152 with 26 hits and one kill. check-base-land-bslcbmam passed at 1865 with 45 hits and no kills observed. Combat results are end-of-probe samples rather than victory checks. Stock D3D9 campaign check-campaign-write-0bpid9bn verified native save metadata and 4,711,593 bytes, check-campaign-read-5u7j4_yl restored at 980 and advanced to 1008 in a fresh process. No production or multiplayer claim. Baseline space fight.log was 12,388,360 bytes, including repeated mouse polls while fast-forward skipped draws. Candidate to sleep on non-drawing waits only.

Reproduction for both normal-speed private tiers, sequentially from worktree root. Set $root to the read-only ROOT from ENGINE_REBUILD_GOAL.md.

```powershell
python -B tools/test_battle_distribution.py "$game" "$root\build\distribution\fleet.txt" --count 36 --workers 4 --stop 1350 --probe pixels
python -B tools/test_battle_distribution.py "$game" "$root\build\sim-scale\tier72.txt" --count 72 --workers 4 --stop 1350 --probe pixels
```

### First baseline sample

36 orders, check-battle-4-1lat3z59, normal 500–1350 with pixel readback, local 2fbc59fc. 29.856 successful presents/s, 20.416 steps/s, 20.488 adjacent center RGB changes/s. Changed-sample lows 7.518 and 3.316/s using reciprocal slowest 1% and 0.1% mean gaps rounded up. Mean update 32.483 ms and render call 9.973 ms. Peak 1100–1250 update 44.623 ms, render 15.097 ms. Update hitches at 126, 746, 777, 808 respectively 961.97, 267.55, 131.55, 132.88 ms. Readback affects throughput. No claim about distinct gameplay frames. Raw timings, player count, switches, hashes and full percentiles under the check folder. Next evaluate 72.

### Scheduler candidate 20261229T143602Z

Baseline 72 normal pixels, check-battle-4-t37e8iy4, 13.544 presents/s, 13.544 steps/s and 13.544 center changes/s. Changed lows 4.767 and 2.641. Simulation mean 41.056 ms and render 31.625 ms. At 1100–1250 simulation 48.514 ms and render 35.127 ms, 11.786 steps/s. Hitches 1082.59, 335.50, 182.84, 193.53 ms in the same order. Even perfect overlap would leave this peak update 15.18 ms over 30 Hz. No GPU time inferred.

Implemented owner-local Fixed_Step in ACT with a separate SL admission entry for opt-in hidden local space, including space mode in the live menu. Other modes and the registered Can_Advance_Frame_SL ABI retain existing timing. Charge one step per actual update. Increment 64-bit credit by unsigned elapsed milliseconds times prior rate. Each step costs 1000. Keep whole debt and remainder across speed changes, freeze accrual on pause, rebase on mode or sync discontinuity. No new input ordering, simulation workers or graphics owner yet. Fast-forward without a possible draw sleeps to the next deadline. `EAW_FORK_FIXED_STEP=1` via --fixed-step. Added --probe regions, a separate readback check with 4 by 3 central tiles. A tile qualifies at 0.1% pixels with at least 12 levels of channel change. Require two tiles, all consecutive successful captures. No camera/object correlation yet.

Standalone MSVC x64 `cl /nologo /std:c++20 /O2 /EHsc /MT /DNOMINMAX /Isrc /Fo:build\test_fixed_step.obj /Fe:build\test_fixed_step.exe tools\test_fixed_step.cpp` and `.\build\test_fixed_step.exe` passed 120 s simulated per rate, wrap, stalls, switch, pause, reset, delayed admission. Batch build exit 0, configure/compile 0, 4,463 unchanged inputs, archived and rehashed 52fff5ecdddfa9284fbf63c297be5c28e20db0d3ff9d74fbb15bfd52a32ea734 and PDB under build/milestones/20261229T143602Z. `python -B tools/test_rebuild_checkpoint.py "$game" --fixed-step` underway. Next finish stock checks then benchmark scheduler. Candidate remains experimental.

20261229T143602Z stock exit 0. check-base-space-zs4jcof4 recorded 89 hits and two kills by frame 1624. Both 30 and 120 Hz engaged. Post-readiness mouse updates 2,956 versus baseline 203,815 despite a longer battle. This measures polling, not frame improvement. Land check-base-land-rb_z4uiq 81 hits by 1864. Writer check-campaign-write-gv7vmhvh and reader check-campaign-read-sgk6xp_z passed 979 to 1006.

First failure check-battle-4-g8tax2i7, 36 command above plus --fixed-step. Runtime finished with zero scheduler samples, harness exited 1. Manager 0x2c was nonzero even as the 22-player tactical frame advanced. LY increments the tactical counter via mode slot 9 at 0x1403b8940 reading byte 0x99. Changed the clock to consult that same tactical flag. Keep all admission checks intact. Repeat stock then rerun this case before interpreting debt.
