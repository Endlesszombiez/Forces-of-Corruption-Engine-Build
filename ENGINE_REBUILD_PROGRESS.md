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

### Tactical gate correction, commit 03de82b

Rebuilt with batch command, 20261229T144046Z, exit 0. Native, symbols and drop-in verified against record with 4,463 inputs by checkpoint script. Archived 232dd86df501c76941efe674ad140aaf0992a0f148c538a5192afab0af07e0cb. Stock with --fixed-step passed. Space check-base-space-op419kpe 2334 sampled frames, 23 hits and 3 kills. Land check-base-land-5kwpfibk 1867, 46 hits, zero kills. Campaign check-campaign-write-3ni5uva_ and check-campaign-read-it4ix3xo fresh process restored 980 to 1008. Same two tier commands plus --fixed-step running serially. Early sync 45 and 46 in check-battle-4-lup9fec7 show clock engaged at 30 Hz. No change to eligibility.

36 orders with --fixed-step, check-battle-4-lup9fec7, all 851 samples at 30 Hz requested, 20.484 steps/s, 27.931 successful presents/s, 20.629 center changes/s, lows 7.364 and 3.322. 394 whole ticks overdue at 1350 (13.15 seconds including remainder), 717 samples in debt. Mean update 32.786 ms, render 10.428 ms. Peak update 44.335 ms, render 14.955 ms. Hitches 941.41, 262.61, 137.60, 123.00 ms. The clock makes the shortfall measurable. This single readback pair does not establish higher throughput.

### Failed 72-order candidate and device loss

20261229T144046Z, check-battle-4-4je7is2d, 72 --fixed-step --probe pixels. Raw 500–1350 interval in failed-interval.json is diagnostic only. 12.805 steps/s, debt 140 to 1280 ticks, 851 of 851 in debt. Present 2508 at sync 1353 reported status 0 but 12513.46 ms draw, last UpdateReturned 1354, no clean shutdown, proc.wait timed out at 55 s and fixture terminated its own process. DXVK logged VK_ERROR_DEVICE_LOST repeatedly. Windows Application log reported five LiveKernelEvent 141 records around the same incident on 2026-12-29 14:47 UTC. No evidence establishing root cause. Preserve logs, build, PDB and failed run. Avoid further heavy GPU stress while device stability is uncertain. Do not change global driver settings or relax the guard or exit checks.

### Rigid pose experiment

--fixed-step --rigid-frames --d3d9 via test_rebuild_checkpoint.py. First candidate 20261229T144908Z (9f1d5979) verified 4,465 unchanged inputs and matching artifacts. check-base-space-3fna5cen failed because 1,379 ready packets led to zero sampled draws. Exact fixed-basis translation excluded the turning meshes. Rebuilt 20261229T145100Z (0df731242a144b35dcfc56f7effe0784ec802543c61482d29e2d81e935e2882a) with short rotation arcs using normalized quaternions and fresh instrumentation. Both batches exited 0 with verified native, PDB and package hashes. Eight Python analyzer tests passed. Same MSVC standalone flags as test_fixed_step for test_rigid_snapshot verified 2,809,856 records including saturation, early release, reset, invalid coordinates, angular motion, shear and cut rejection.

ACT supplies the fraction. scene_frame owns a lease. mesh_render captures 3x4 rows and tracks numeric keys only on owner. Worker receives dense ID and two copied transforms per pose, tick, fraction, epoch and count. Queue has two leases, up to 8,192 entries each. Publish before dynamic geometry preparation. Poll once before pass traversal. Mesh owner checks generation, serial, original transform, no skinning and shader mode, stages only the sampled world and restores the original. Reset drains jobs and expires generations. No worker holds shader state, callbacks or borrowed geometry. This is within-frame work only. GPU commands, cull, collision, camera, UI and effects remain on the original owner.

check-base-space-296v_ini recorded 28,288 sampled rigid draws, 86 hits and four kills at 1264. But zero of 383 repeated-sync presents with samples changed at least two center tiles. These could be auxiliary scenes. Need restrict to ACQ active mode before making any motion claim. Land check-base-land-5ocf8ygf passed with 82 hits at 1869. No claim of independent scene rendering.

20261229T145100Z stock campaign check-campaign-write-gzf1_6jz to check-campaign-read-9y3e16jz passed fresh-process reload 980 to 1005. Full checkpoint script exit 0.

### Active-mode boundary 20261229T145423Z

Added an ACQ scope around Render_Active_Mode_LZ only. Direct3D 9 test command `python -B tools/test_rebuild_checkpoint.py "$game" --d3d9 --fixed-step --rigid-frames`. Build command as above, exit 0 and both record statuses 0. All 4,465 unchanged inputs rehashed. build/milestones/20261229T145423Z/StarWarsG.exe cfcb8d6a17ed84dbaec4d2eb37e4a9fcb7879493e98c71b334eaeb3264845fab with starwars_engine.pdb 89df659c37aecbec5a80376f6cebfda80719a75eee860ccf6234379336cc3167. Stock space check-base-space-u6l2gkts 26,455 sampled draws in the active mode, 20 hits, 1 kill at 1291. Among 343 covered extra presentations with those draws, 342 changed RGB, 34 had any channel difference of 12 or more and the maximum was four pixels. None met the two-tile criterion. Stock land check-base-land-fby8zzmx 71 hits and zero kills at 1783. Land and campaign use legacy execution. Next D3D9 campaign reload, capped light mod diagnostic, then establish ownership of the main tactical render path.

20261229T145423Z stock checkpoint exit 0. Campaign writer check-campaign-write-x69cr0q1 and fresh reader check-campaign-read-2pp4qroe restored 980 to 1008. D3D9 8 orders check-battle-4-j2c_yktb ran `python -B tools/test_battle_distribution.py "$game" "$root\build\distribution\fleet.txt" --count 8 --workers 4 --stop 850 --probe regions --cap 60 --fixed-step --rigid-frames --d3d9`. The program exited cleanly and recorded 59.87 presents/s, 29.98 steps/s and no debt at 850. But **all 690 submissions in 500–850 missed the poll**. Reject this as a worker result despite the old script returning 0. 29.98 center changes/s and 8.137 regional changes/s. No visual improvement proved.

### Late consumption candidate 20261229T145907Z

Replaced the early one-shot poll with acquisition at the dependent draw. If unavailable, sample the frozen input directly with the same function and keep counting worker and owner draws separately. No blocking, retry of a device call or duplicate draw. Publication via release/acquire. Only inputs and the buffer address are read concurrent with a job. Output, count of changed poses and timing fields are read only after publication. Strengthened both probes to require actual worker results, and added per-present sample to region joins. Nine Python tests and standalone snapshot stress passed. Batch build exit 0, unchanged 4,465 inputs. Rehashed build/milestones/20261229T145907Z/StarWarsG.exe 9c01c76a7682ca72bbc906aa6016a6d5e2ed39acb2a32ef189e386960a9f9a67 and starwars_engine.pdb ed8d792b7d6ed142206e8460e28ce6b735420b8362aae56ba48596a16b23b70e. Repeat the preceding stock and light D3D9 commands in sequence.

20261229T145907Z both D3D9 commands exited 0. Space check-base-space-q2u07yxw 21 hits and 3 kills at sample 1532. Of 26,564 sampled draws, 26,523 were from workers. None of 345 extra presentations changed two tiles, maximum four threshold pixels. Land check-base-land-_dgz5zqh 60 hits no kills at 1805. Campaign check-campaign-write-p2eshan4 to check-campaign-read-kg_oah43 passed reload 980 to 1008. TR check-battle-4-fl406l1t 500–850, 59.47 presents/s with lows 19.85 and 10.23, 29.95 steps/s, peak debt 1, final 0. Mean draw 3.97 ms and update 3.46 ms, hitches 142.96, 70.28, 22.12, 6.68 ms. Worker draws 209,752 and owner draws 6,782, mean worker time 0.033 ms, mean start to scene end 0.655 ms for consumed jobs. All 339 extra presents with sampled draws changed center RGB, maximum 26 threshold pixels and **zero** changed multiple tiles. Overall regional rate 3.94/s. No claim of smooth frames or simulation overlap. Keep optional only. Next address hot object/effect processing and test backward and rollback load in both directions.

### Save compatibility, a920c0a

Added an isolated two-way reload to test_rebuild_checkpoint.py. Ran `python -B tools/test_rebuild_checkpoint.py "$game" --cross-load 20261229T142119Z check-campaign-write-0bpid9bn check-campaign-write-p2eshan4` after rehashing the packages and symbols. Exit 0. Candidate 145907Z loaded baseline save (check-campaign-read-b1dk_ilq, 980 to 1002) and baseline 142119Z loaded candidate save (check-campaign-read-cdr63bo2, 980 to 1003). Both had clean exit. Covers stock galactic fixture saves from these two local builds only.

### Fused particle traversal 20261229T150744Z

VR now offers a single pass for ordinary world-space emitters. For each live slot in ascending order, process age, retirement, gravity, acceleration, inherited motion, velocity, previous and current positions, curve sampling and bounds. The VR call owns all writes. No temporary survivor vector or separate passes. The only retirement side effects in this subset are appending to the free list, clearing lifetime state, decrementing the active count and updating slot bits. Child emitters, physics, custom integrators, local coordinates and radial model forces fall back to the original traversal. Continuous KV untouched. YY/SP consume the updated particle records while preparing live geometry. No asynchronous simulation. Select via --particle-stream 1, verify, reference or profile only in a private session. Verify independently processes a scratch copy before executing the original live operation, then compares all record bytes, active count, retired indices in order and both bounds. Metrics attributed to the preceding sync interval, including elapsed-mode work.

Batch command exit 0, configure and compile 0, all 4,466 unchanged inputs and all outputs rehashed. Retained build/milestones/20261229T150744Z/StarWarsG.exe cf951a86d029f1b4470f210a7cba99f2fdf0e06a37179c260f8a02fa13c29253 with starwars_engine.pdb 3e7d35bd770acd62647b6ec4a409312a1dc57b831b2e6d47244f723b4cd606ab. Nine analyzer tests passed. Ran `python -B tools/test_rebuild_checkpoint.py "$game" --d3d9 --fixed-step --rigid-frames --particle-stream verify` exit 0. Space check-base-space-acv7q6yr 83 hits at 1646, 26,905 worker draws, 3,539 checked batches, 570,378 survivors and 5,618 retirements. Land check-base-land-865yey2g 81 hits at 1894, 136 checked batches, 35,585 survivors and 1,434 retirements. Neither sampled a kill. Writer check-campaign-write-q8_602u2 and reader check-campaign-read-nctfo5jt passed reload 980 to 1007. Campaign checks use normal defaults.

Next run `python -B tools/test_battle_distribution.py "$game" "$root\build\distribution\fleet.txt" --count 12 --workers 4 --stop 1100 --probe time --cap 60 --fixed-step --d3d9 --impacts --particle-stream $mode` sequentially for verify, reference and profile. Compare ordered traces via `python -B tools/compare_ai_trace.py $first $second --through 1100` and require identical impact digests. Profile measures eligible kernel wall time, including timer costs, separately from whole-call rendering.

All three 12-order commands above exited 0. 500–1100 inclusive. Check folders check-battle-4-ftdbh2oo, check-battle-4-69so6xtk and check-battle-4-7n2bvva6 respectively. 59.82, 58.68 and 60.57 successful presents/s, about 29.99 updates/s each. All 25,362 AI records matched through 1100, 5,548 impacts including ten HP crossings, digest 071a66534fec5d33739ecc618bad1148b14f41c72da631734672d916852c7ee8. Verified 24,556 batches against the live path, 180,897 survivors and 80,680 retirements. Reference and profile both measured 24,556 eligible calls, 16.9385 vs 11.2639 ms total, about 9.4 microseconds saved per tick. Visual particle counts differ slightly (180,893 vs 180,811 survivors), and this one instrumented pair establishes no whole-frame win. About 8,770 other calls used fallback in each run. Ten analyzer tests pass. Next verify a conservative firing arc classifier against the exact Euler checks and preserve live bone callbacks.

### First arc candidate 20261229T151511Z

Batch exit 0. Rehashed 4,467 inputs, artifacts, retained StarWarsG.exe 7160bc393b4f400e45dd065ef8eeb0de5e6cfadddff5645e3b2ae8c5c2003f54 and starwars_engine.pdb 4054331c3022119f614441e8a1783acc84dcccbff6b0036de1f09ee78375039c in build/milestones/20261229T151511Z. MSVC test_firing_arc.cpp with prior standalone flags passed 4 million cases, 2,785,624 resolved conservatively and 1,214,376 exact fallbacks. Use --aim verify for direct comparisons with the Euler implementation. Stock D3D9 checkpoint command as above with --particle-stream 1 --aim verify passed. check-base-space-nuokoi9n 74 hits and one kill at 1632, 27,023 worker draws. check-base-land-j66hb3xn 81 hits at 1868. check-campaign-write-hfbtw3_d to check-campaign-read-9xparm83 passed reload 980 to 1005. TR command above with --particle-stream 1 --aim verify check-battle-4-6wgcvmq3 matched 25,362 AI records and the same 5,548 impacts through 1100, but the separate arc coverage check failed with zero samples. Clean_Root prevents attached weapons from reaching the new path. Do not count this as a validated arc candidate. Next put the check after live matrix resolution, preserving parent updates.

### Live arc verification and stable expiry compaction 20261229T152055Z

Batch exit 0. All 4,468 inputs and outputs verified. Retained build/milestones/20261229T152055Z/StarWarsG.exe 2d98794fa6dd8d21b22d75fdb5e1e08c36f326f87a30fb2f62da09cbd843b3f4 and starwars_engine.pdb 21b0dcc8b9055c11a1099b51d7402603f516285dc1904d1b1cc22db343d3354d. UC now tests the transformed direction against conservative half-degree thresholds even for attached weapons. Coincident axes, near-boundary, nonfinite and unsupported inputs keep the Euler calculation. No query outlives its caller. Verification compares answers directly and reports cumulative powers of two. New --aim arc is opt-in. KS now compacts expired records in linear time across the eleven ABT tactical trees and other callers. Clear_Object_Key_Record only writes key fields. Duplicating the last cleared record into the vacated suffix preserves old tail bytes. Standalone test_expiry.cpp with same MSVC flags passed 50,000 arrays, including spare storage. No timing claim for expiry.

Same stock command as 151511Z passed. Space check-base-space-vbpe_k7j 41 hits, one kill at 1395, 27,382 worker draws, at least 16,352 classified and 32 exact. Land check-base-land-ro1zw3ck 72 hits at 1778, at least 8,165 classified and 27 exact. No mismatches. Campaign check-campaign-write-ue0bx6me to check-campaign-read-r7lnzw81 passed 980 to 1003. Next collect check-battle-4-oj08z9o3 (same 12-order verify command) then `python -B tools/test_production_queue.py "$game" --d3d9 --tr`.

check-battle-4-oj08z9o3 exited 0. At least 1,048,563 classifications and 13 exact fallbacks, no mismatches, zero measured inverse reuse. All 25,362 AI records through 1100 and 5,548 damage events matched check-battle-4-69so6xtk, same ten HP crossings. 60.78 presents/s and 29.99 steps/s. Intrusive verification, no readback, no distinct FPS claim. Accepted for further experiments only.

Production test exit 0 on 152055Z. Base check-base-queue-control-8_l8wx_o completed three Rebel X-wing squadrons at 1718, check-base-queue-cancel-eo9fd597 completed two at 1792. TR check-tr-queue-control-lvv9xnb2 completed fighter, gunship, fighter, gunship by 523. check-tr-queue-cancel-nrdcqir_ completed fighter, fighter, gunship by 525. All four used isolated D3D9 launches. Next publish copied effect centers across frames.

### Particle visual history 20261229T152902Z

Build command exit 0, both steps 0, 4,470 inputs unchanged and rehashed. Retained build/milestones/20261229T152902Z/StarWarsG.exe d3cdd09edc5c00f3e155a6f714b55741cf10be5fd62e6a8195966aabeeb2a521 and starwars_engine.pdb 215905b4d94435fea1306df7eec0d42abd8a6ae3b09854a54cfe1c67d9c9b26c. Standalone test_effect_history.cpp passed tick wrap, generations, cuts, collisions, stale observations, saturation and asynchronous reset. Ten Python tests passed.

ACT owns three slots, each up to 32,768 centers. TF marks particle births. SP captures resolved world centers with opaque IDs, after material preparation and before expansion to the 24-byte vertices. A worker builds a lookup over copied positions after the presentation. Only a fully published packet for the preceding tick in the same epoch is eligible. Late, superseded, inconsistent duplicate IDs and oversized packets revert to current positions. Reset retires the timeline. No effects worker has a particle, resource, device or task pointer. This does not transfer ownership of the draw, nor does it cover local-coordinate, continuous or immediate emitters. Still opt-in.

Ran `python -B tools/test_rebuild_checkpoint.py "$game" --d3d9 --fixed-step --rigid-frames --effect-frames --particle-stream 1 --aim arc` exit 0. Space check-base-space-uj6txemz 20 hits, no kills at 2016. 26,869 worker rigid draws, 335 submitted center packets, 777,751 matches from 813,150 potential samples and 72,142 changed centers. No overflow. Zero of 354 same-tick extras with poses met the two-tile criterion. At most two threshold pixels changed. Land check-base-land-eiflfiu1 53 hits at 1868. Campaign check-campaign-write-4w_tyymr to check-campaign-read-blb0_v09 passed 980 to 1005. Next 8-order D3D9 command as in 145423Z plus --effect-frames --particle-stream 1 --aim arc.

First combined TR failure check-battle-4-_2qonxbl. Clean shutdown but harness exit 1. See failed-interval.json. Across 500–850, 59.79 presents/s and 29.98 updates/s. All 1,398 rigid scenes rejected, with zero of 220,783 captured poses submitted. Effect history found 376 draws and zero matches. The auxiliary and main scene alternated with every invocation rejected. Their direct-mapped camera history could evict the other camera every frame. Replace the 16-bucket address hash with exact identity lookup and test adversarial collisions. Preserve this failed sample.

### Camera identity and local clock coverage 20261229T153433Z

Batch command exit 0, both build steps passed. Confirmed all 4,470 inputs unchanged, retained package build/milestones/20261229T153433Z/StarWarsG.exe f65c1c46736d6193fe8a4af5183e28265ec75e8e1f01389b572780dc351e6544 with starwars_engine.pdb 1256ee840a6dd597ed1b8e2c60690888be18bbb8a94caec475172a8e9639c259. Exact scene lookup in 16 retained camera entries, least recently observed evicted. Check first appearance, birth, missed tick, cut and same-tick holds. Standalone rigid stress passed 16 adversarially aligned scenes, 32 ticks, birth, discontinuity and movement. Fixed step now uses the native mode table to opt in to land, space and galactic, preserving recorded and peer gates. Land shares space pause byte, galactic uses slot 9. A paused synchronizer advance moves the expected sync counter without paying a tick. Standalone test_fixed_step now also checks 50 advances during pause with fractional credit and ten overdue ticks. Recompiled both standalone tests with the existing MSVC flags and reran. Eleven Python tests passed.

Same D3D9 commands as 152902Z. Space check-base-space-ockjsp73 53 hits one kill by 1651, 27,261 worker draws, 73,048 changed effect positions, 812,050 matched from 833,856. Land check-base-land-535i5bu7 66 hits by 1862. Both confirmed 30 and 120 Hz requests. Campaign writer check-campaign-write-ytuyckjq logged 30 Hz for mode 0. Await reader check-campaign-read-3tksmng3 and TR. Verify the actual post-load rate, camera and packet counters. Do not promote without distinct motion or performance evidence.

153433Z campaign reader advanced 980 to 1007 after restore with mode 0 at 30 Hz. Both commands exited 0. TR check-battle-4-qypo1jks 500–850 at 59.88 presents and 29.98 steps/s, one overdue tick at peak, zero at end. Rigid worker draws 221,177, local draws 2,272, zero rejected. Effect centers 366 draws, 334 matches, 86 changed, 23 submissions, no overflow. 349 of 349 same-tick extra presents changed center RGB, 348 changed at least one pixel by 12, maximum 24 pixels, none changed two tiles, overall 4.03 multi-tile changes/s. This fixes the observed rejection failure but is not sufficient visual evidence. Next run the 12-order fixed-step instrumentation with workers 0 1 4, --probe time --impacts --particle-stream 1 --aim arc --cpu. Renderer experiments remain off for this worker comparison.

### Worker comparison on 20261229T153433Z

Ran `python -B tools/test_battle_distribution.py "$game" "$root\build\distribution\fleet.txt" --count 12 --workers 0 1 4 --stop 1100 --probe time --cap 60 --fixed-step --d3d9 --impacts --particle-stream 1 --aim arc --cpu`. Exit 0. Same 25,362 ordered AI records through 1100, 5,548 impacts, ten HP crossings and digest 071a66534fec5d33739ecc618bad1148b14f41c72da631734672d916852c7ee8. Each measured 29.99 steps/s with zero whole ticks due at end. No interpolation, pixel capture or distinct FPS claim.

| Requested workers, check-battle- suffix | Presents/s and 1%, 0.1% lows | Peak steps due | CPU samples, mode frames and seconds | Window and process CPU seconds/s | Observed peak private and RSS MiB |
|---|---|---|---|---|---|
| 0-3vlrdvux | 60.63, 19.18, 10.52 | 2 | 78, 501–1071, 19.835 | .298, .350 | 1978.01, 1678.00 |
| 1-0rxgu6_2 | 63.13, 18.80, 10.09 | 2 | 79, 500–1100, 20.078 | .295, .348 | 1978.39, 1680.79 |
| 4-nsqhc_dh | 60.68, 16.22, 6.76 | 3 | 78, 506–1077, 19.816 | .293, .335 | 1968.82, 1680.13 |

New optional battle_cpu.py samples the fixture window thread and its process about every 250 ms. Mode frames at log observation approximate coverage, separately from sync 500–1100. No suspension, per-core measurement, worker occupancy or multiplayer inference. Present pace exceeded requested cap in all three samples, p95 over 34 ms each despite idle CPU. Investigate limiter and synchronization. Next examine registry traversal and its lifecycle.

### Registry and draw deadlines 20261229T154608Z

Batch build exit 0. Verified both steps, all 4,472 unchanged inputs and outputs, including retained build/milestones/20261229T154608Z/StarWarsG.exe 07c8d8b41338ac27eb9495b3fcc2de3c06af394a9a3c96f4830086138691f860 and starwars_engine.pdb 4a254a22c9d3bbea09c55a9ecc0421eea564a103da51c2fdfc3d8759eb5d892b. Same MSVC flags for test_type_index and test_draw_clock. Both passed, including 645,427 ordered occurrences, hash collisions, invalidation, overflow, phase nesting, 120 s of virtual time each at 30/60/75/144/200, stalls and unsigned wrap. 11 analyzer tests passed.

ACT optional --type-index verify creates a 65,536-entry owner-only registry view on first BQ query per update. Dense slots preserve order and duplicates with generation-checked handles. Invalidate on matching member insertion/unlink, type change in AAK or restore in ZY, registry switch, nested update and phase exit. QK and ZM set initial type before ZI publishes via membership and integer map. AAA and RI remove membership. The 0x38 full object list is distinct from ACC update lists. Caller-provided lists, out-of-phase calls and exhausted capacity scan normally. No worker or persistent game ID changes. Compare every ordered match directly in verify mode. Counters describe potential node traversals avoided outside verification, not measured time saved.

The old limiter records its timestamp before sleeping and subtracts the previous sleep from the next frame. It uses 15 ms for 60 FPS. Optional --draw-clock in normal local fixed-step space runs ACT on fractional presentation deadlines, wakes for earlier simulation deadlines and rebases after late draws without reducing simulation debt. ACQ uses the original limiter on other paths. Requires cap >= tick rate. ACQ still runs on the original thread. The new post-render sleep is outside the render timer, so compare present intervals and draw cost separately.

Ran `python -B tools/test_rebuild_checkpoint.py "$game" --d3d9 --fixed-step --rigid-frames --effect-frames --particle-stream 1 --aim arc --type-index verify --draw-clock` exit 0. Space check-base-space-36m_dc6v reached 1653, 62 hits, one kill, 26,125 worker pose draws, 68,361 effect center changes, one empty registry result. Land check-base-land-tjcvh5dw reached 2226, 20 hits with zero kills, 447 queries with 296 reused, 65,070 potential visits avoided, all empty. Both ran 30 and 120 Hz. Writer check-campaign-write-b0_qic0h verified nine queries and seven matches without reuse. Reader check-campaign-read-qholx9r3 restored 980 and advanced to 1004 with no queries after restore. No stock evidence of nonempty reuse yet. Next same 12-order command as 153433Z with --workers 4 --type-index verify --draw-clock.

154608Z check-battle-4-r0u0iclu exited 0, same 25,362 AI records through 1100 per compare_ai_trace.py against check-battle-4-nsqhc_dh, same damage SHA and ten crossings. No timed BQ calls. 1,123 successful presents, 56.05/s, 21.14 and 11.65 lows, 16.79 ms median, p95 30.31, p99 36.13, p99.9 58.34, worst 113.27. 29.98 steps/s, two peak debt and zero final. Approximate mode frames 506–1076 main .314 process .353 CPU s/s, 1969.48 MiB private peak. 65 intervals over 26 ms versus 558 in the preceding four-worker run, 59 of those 65 at 900–999. Player phase mean 2.97 ms at 890–899, 16.95 at 900–909, 11.50 at 950–959, .58 at 970–979. Draw cost near 1.5 ms in this stretch. At 905 and 906 players took 35.68 and 49.99 ms. Hitches remain. Draw clock improves regularity in the light portions while lowering mean present rate. No distinct FPS or speedup claim. Do not promote BQ on these data.

Added checkpoint --skirmish selection using existing combat fixtures. Ran `python -B tools/test_rebuild_checkpoint.py "$game" --d3d9 --fixed-step --aim arc --type-index verify --draw-clock --skirmish rr --only space` then the same without --draw-clock and with --only land. Revan's Revenge check-rr-space-ydewxbl9 15 hits, 12 kills at 4039, 56 queries and 54 reused. Land with disposable starting-units overlay check-rr-land-starting-units-716nqfgf 128 hits and 12 kills at 6899, 1,424 queries and 962 reused. Both passed, 30 and 120 Hz. Again all results empty. Next measure per-query AI threat work in the player interval.
