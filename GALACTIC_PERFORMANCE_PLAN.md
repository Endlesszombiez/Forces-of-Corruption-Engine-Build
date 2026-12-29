# Galactic Conquest performance plan

**Decision.** Target 350 playable planets as the upper design bound. Start with AI player updates, repeated route work and fleet accounting. Validate 256 before stepping through 275, 320, 321 and 350. Keep the current serial implementation as the reference. No gameplay limit, scheduler, AI policy or save change is part of this plan.

## Story processing

Build 38b8aff1f921 keeps story work on the simulation thread. The earlier 30 ms estimate at 350 planets came from an inactive window. In that case the engine defers story messages. An active campaign delivers them immediately. Use `--story-updates` to exercise normal delivery in a private background campaign. It also requests a complete set of phase measurements, including updates shorter than 30 ms.

- [Story update](src/game/leaf/leaf_abc/leaf_abc.cpp) asks whether an immediate unit proximity event could have any listeners after scripts and inactive-event checks run. If no enabled plot has a category 42 entry, the reverse object walk has no observable callbacks and can be skipped. The decision is made again on every update. Any registered entry, delayed route or nested operation retains the original scan, player lookups, object order and filtering.
- [Delayed events](src/game/story/queued_events.cpp) keep the existing queue and payload layouts, log entries, callback order and consumption rules. Native proximity records share 256-entry blocks with stable addresses. Each block is freed after its last live event. Standalone events remain supported. Nothing is merged, capped or discarded. Memory usage still scales with the number of pending messages if delivery is suspended.
- Lua, timeouts, triggers, rewards, event dependencies, random draws, simulation cadence and save formats are unchanged. The optional detailed phase log in [the main loop](src/game/leaf/leaf_act/leaf_act.cpp) is gated by the hidden scale probe.

### Story measurements

Matched Equal Footing Empire runs used a private window, 1280 × 720 Direct3D 9, a 60 FPS cap, AI tracing, 350 planets, 2,402 directed links and 1,250 Star Destroyers at one new planet. Each pair uses the same delivery policy. Median elapsed milliseconds and main-thread cycles are for updates 2–60. Cycles cover the entire simulation update. Rendering is measured separately. Each row is one pair.

| Story routing | Story phase (ms) | Whole update (ms) | Million cycles | Render (ms) |
| --- | ---: | ---: | ---: | ---: |
| Immediate delivery | 1.644 → 0.014 | 40.80 → 41.46 | 154 → 159 | 162.42 → 160.61 |
| Queued while inactive | 29.312 → 5.687 | 78.03 → 54.95 | 302 → 213 | 164.58 → 164.59 |

The active reference 7b4b5ff1108d used the previous story code with full phase timing. The inactive reference a3df6b6ea493 used the previous drop-in. Both inactive runs reported all 60 phases. The whole active update showed no clear speedup. The opening story sequence on update 2 took 535 ms before and 525 ms after. Median time in the active-mode update remained about 29.5 ms. These samples do not establish sustained FPS. Large modded campaigns with proximity listeners retain the full scan.

### Story regression coverage

- [Standalone tests](tools/test_story_queue.cpp) exercised listener activation, a changed mode, nested delivery, deferred posts while draining, queue growth, two interleaved owners, mixed standalone and grouped records, failed allocation, log and listener exceptions and final cleanup. A 10,000-record mixed backlog matched individually allocated events, including the owned era and elapsed-time fields. Release and AddressSanitizer runs passed.
- In instrumented Origin runs, 15 listener calls, 16 triggers, both story summary records and 3,289 AI records matched through update 339. The script and reward sequence included technology changes, unlocks and hero spawns. Both fleet interaction probes completed. Temporary diagnostics are absent from the final executable.
- In a stock inactive probe, the per-update count and ordered object hash matched for 888 proximity posts on each of 14 updates. The first two timing probes counted queued messages at different points. The reference included four later events (46, 31, 32 and 52), while the candidate counted immediately after proximity. Accounting for those four posts reconciled every sample. At a common pre-update point the two scans matched counts, event kinds and order hashes at 770, 1,664 and 2,558 messages. That comparison used the same queue allocator. The independent mixed backlog test covers the allocation change.
- With a staged XML proximity listener, the opening event and proximity response both occurred at frame 2 in the same order. The response fired once and the 225 trace records through frame 12 matched the prior drop-in. The 350-planet runs matched 777 trace records with delivery enabled and 589 with delivery deferred through frame 60. Neither short test reached AI goal selection.
- The final build matched 6,555 records over 700 Equal Footing updates, including 30 goals, defense on IDs 30, 50, 23, 53 and 42 and Conquer_Pirate on ID 9. A fresh process reloaded the same Origin save as the prior drop-in and matched 3,800 records over frames 1,001–1,410, including six goals.
- Tactical missions, multiplayer and long-running mod campaigns have not been validated in this pass.

Use an x64 Visual Studio developer shell. Set `$game` to the installed game's root. Run one private probe at a time. The proximity check adds one event only in the temporary Data copy.

~~~powershell
New-Item -ItemType Directory -Force build\story-obj | Out-Null
cl /nologo /O2 /EHsc /Gy /MT /std:c++20 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DREIMPL_ALLOCATION_FAULT_TESTING /I src /Fobuild\story-obj\ /Fe:build\test-story.exe tools\test_story_queue.cpp src\game\foundation\memory.cpp src\game\story\queued_events.cpp /link /OPT:REF
.\build\test-story.exe
python -B tools/test_galactic_campaign.py $game --frames 12 --trace --proximity-check
python -B tools/test_galactic_campaign.py $game --planets 350 --large 1 --frames 60 --trace --story-updates
python -B tools/test_galactic_campaign.py $game --planets 350 --large 1 --frames 60 --trace
~~~

## Spatial tree rebuilds

The only runtime change in build a3df6b6ea493 is in [Rebuild_Cull_Tree](src/game/render/cull_tree.cpp) and its new helpers. The reference is the previous AI build 203da272188f. Temporary timing instrumentation on stock Equal Footing measured 351 ms in recursive splitting during a 354 ms culling phase. The five trees contained 6,369 entries in total. The final executable omits those timers.

The new splitter reuses the two pointer lists already needed at the root. It uses stable insertion sort below 16 entries. For larger ranges it counts the existing 16 buckets, computes their starting offsets and writes entries in their original order. The split remains at the midpoint even within one bucket. Each child receives a disjoint slice, with input and scratch exchanging roles at the next level. Only leaves allocate permanent member lists during splitting. Oversized entries still go back on the root in order.

The rebuild stays synchronous. It keeps the original parent-axis rule, tie handling, arithmetic order including the first self-union, maximum depth and 1.1 bounds scaling. The existing bank publication preserves the root address and restores back-links. Failed allocation restores the old node pointers and indices. Diagnostics, alternate dispatch tables and mixed owners use the registered splitter. Refresh eligibility, traversal, callbacks, serialization, simulation scheduling and AI are unchanged.

### Matched runs

Each row compares update 31 on the same scenario in private 1280 × 720 Direct3D 9 runs with a 60 FPS cap. Times are elapsed milliseconds. Cycles cover the whole simulation update on its main thread. Rendering is timed separately. The two expanded scenarios used the same generated data and AI trace settings in both builds.

| Planets | Culling before → after | Whole update before → after | Million cycles before → after |
| ---: | ---: | ---: | ---: |
| 55 | 348.57 → 18.11 | 372.00 → 40.96 | 1,439 → 158 |
| 256 | 1,101.18 → 37.87 | 1,152.86 → 89.06 | 4,460 → 344 |
| 350 | 2,080.84 → 86.14 | 2,182.57 → 186.53 | 8,435 → 721 |

The stock pair ran 360 updates with verbose logging and AI tracing disabled. A second rebuild at update 230 took 324.91 ms before and 28.12 ms after, with the whole update falling from 412.15 to 112.28 ms. The largest remaining delay after initialization came at update 229, with player processing taking 276.83 of 283.45 ms.

The 350-planet case included 1,250 Star Destroyers at one new world. Across updates 2–60, the simulation median changed from 77.37 to 78.03 ms and p95 from 139.67 to 146.72 ms. Median render time changed from 162.68 to 164.58 ms. The 256-planet simulation median changed from 43.54 to 42.46 ms and median rendering from 75.10 to 73.20 ms. These single pairs show a large reduction in the rebuild stall. They do not establish a change to sustained FPS. The campaign harness reports the largest recorded culling phase within the requested window. In these earlier runs phase records only exist for updates of at least 30 ms.

### Equivalence checks

- [The standalone test](tools/test_cull_tree.cpp) uses the original diagnostic split as its reference. It passed 120 size and geometry combinations, including ties, identical positions, signed zero, and objects on both sides of the size threshold. It checks preorder and node bounds bitwise, identity order, indices, embedded children, stable roots, existing query links, relinking after layout restore, relocation, removal and reinsertion. A separate 524,288-entry case reached depth 17. The refresh boundary and all 71 allocation-failure points in a mixed tree passed. The standalone suite also passed under AddressSanitizer.
- A local differential harness compiled the previous rebuild and the current implementation together and compared 4,800 ordered ray and frustum result chains using the engine query routines. All matched.
- The 700-frame Equal Footing run matched all 6,555 trace records, including 30 retained goals. A fresh process reloaded the same Origin save and matched 3,800 records through frame 1,410. Both expanded runs matched 589 startup records apiece through frame 60. Neither short run reached goal selection.
- In Origin, the planet selection and click checks passed on worlds 8 and 5. The badge popup showed three live members. Fleet 58 merged into 780 on update 339, preserving ships 59 and 778. Relocation completed on update 350.
- Tactical battle saves, multiplayer synchronization and long modded campaigns remain unverified. The layout round trip uses the in-memory restore format. No save encoding changed.

Run the standalone test from an x64 Visual Studio developer shell at the project root. The campaign and trace commands below also apply.

~~~powershell
New-Item -ItemType Directory -Force build\cull-obj | Out-Null
cl /nologo /O2 /EHsc /Gy /MT /std:c++20 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /DREIMPL_ALLOCATION_FAULT_TESTING /I src /Fobuild\cull-obj\ /Fe:build\test-cull.exe tools\test_cull_tree.cpp src\game\foundation\memory.cpp src\game\foundation\array_storage.cpp src\game\render\cull_tree.cpp /link /OPT:REF
.\build\test-cull.exe
~~~


## First implementation

The simulation thread still owns player updates, AI decisions, scoring, random draws, Lua, commands and game objects. This pass makes no changes to difficulty, aggression, target weights, population rules, tick intervals or saves.

- **AI goals.** [Perception](src/game/ai/perception_function.cpp) uses per-call operand storage with a dynamic fallback. [Plan choice](src/game/leaf/leaf_zy/leaf_zy.cpp) keeps space for 16 weights inline and grows for larger lists. [Rejecting candidates](src/game/leaf/leaf_lb/leaf_lb.cpp) shifts consecutive records in one operation and clears the transferred vector owners in the vacated row. Criteria see the same indices, surviving order and cumulative scores.
- **Routes.** [Capture](src/game/ai/travel_pairs.hpp) stores each ordered pair cost for one rebuild. It retains both endpoints of every eligible pair in source order and preserves the original triangle for symmetric reverse costs. The [path cache](src/game/ai/travel_paths.hpp) compares every input bit at 50–350 nodes, with eight slots and up to 22.43 MiB of numeric storage per simulation thread. The player/policy cache now starts at 50. Audit hits use the original two-pass collection and serial usage counts.
- **Threading.** At 256–350 retained nodes, [hop counting](src/game/ai/travel_usage.hpp) submits two Windows pool jobs and processes the remaining range on the caller. Workers read immutable hop indices and write private integer counters. The caller runs any unsubmitted range inline, joins and merges in range order before normalization. No work survives the call. Other sizes run inline. Floating-point relaxation stays serial.
- **Fleets and UI.** Each size query snapshots members in one allocation. Separate valuation passes preserve callbacks and addition order. Production and population skip unused ancestor walks. Popups reserve space, reuse child lists inside one call and avoid a duplicate lookup.
- **Startup and loading.** Initial plan discovery reuses checked Lua chunks and definite loose-file misses within that pass. Closures remain private to each VM. Archive search filters unrelated names before copying. Growing RAM files stage directly into final storage and publish after a complete read. Verbose logging adds AI service, statistics, UI and load timings.

### Verification for build 203da272188f

The trace-only reference was c7cf0dd93f24. Stock Equal Footing matched 6,555 ordered records through frame 700, including 30 retained goals, 17 scheduled events, defense on planet IDs 30, 50, 23, 53 and 42 and Conquer_Pirate on ID 9. A fresh Origin reload matched 3,800 records across frames 1,001–1,410, including six goals and 104 statistics records. Both processes shut down cleanly with Steam enabled. A separate UI save on this build created a 4,495,233-byte Origin slot. A new process loaded a private copy and advanced from frame 1,001 to 1,029. The verbose startup trace recorded 2,053 compiled chunk hits and 9,439 repeated loose-file misses served from the scope.

The stock Equal Footing fleet-merge probe timed out before badge hover on both the reference and candidate. Origin Empire with story updates and planet clicks enabled exercised the expected two side slots. It passed two selections and two click checks, verified three live members in the badge popup at update 329, then merged fleet 58 into 780 on planet 5 at update 339 with both ship identities preserved.

Local differential tests used the original and new function bodies with test allocators. Across 869 shifts of production records, the output and displaced buffer release order matched. Across 1,024 RAM-file cases the bytes, length, cursor, access mode, capacity and short-read outcomes matched. The trace comparison rejected deliberate changes to a planet ID, score bit, frame sequence and shutdown marker.

One paired Equal Footing trial with verbose logging and AI tracing off measured 16.55 s versus 8.67 s between initialization markers 48 and 49. This includes more than Lua. Over 360 updates the median was 20.00 versus 19.80 ms and p95 was 59.08 versus 54.00 ms. Render medians were 21.92 versus 21.45 ms. Single runs do not establish a sustained simulation or FPS gain.

The [standalone route test](tools/test_galactic_routes.cpp) checks 49, 50, 55, 128, 255, 256, 257, 275, 320, 321, 350 and 351 nodes. It compares cached distances bitwise and hops exactly with the existing relaxation. It checks usage against the original walk for both policies and 0, 1, 2 and 4 requested workers. At 256 and 350 it adds chain, hub, disconnected and dense cases. At 350 the sparse warm resolve took 46 µs median. Two workers reduced directed sparse counts from 542 to 328 µs and chain counts from 24.18 to 9.07 ms. Scheduling can cost more on short, dense symmetric walks. These are isolated operations.

### Large live campaigns

Both expanded Equal Footing scenarios ran in a private 1280 × 720 window with the same 60 FPS cap. The graph diagnostic validated every link index. Each extra location had an Empire ground squad and an Acclamator, except for the heavy case where one location instead requested 1,250 Star Destroyers. The game registry confirmed all requested ships and every generated world. The opening player statistics summed to 256 and 350 fleets respectively. The registry counts more raw GALACTIC_FLEET objects than these player totals. We did not verify individual orbital groups via the UI.

| Campaign | Directed links | First update | Median update 2–60 | p95 update 2–60 | Median render 2–60 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 256, ordinary ships | 1,686 | 9.28 s | 43.54 ms | 78.90 ms | 75.10 ms |
| 350, one world with 5,000 nominal ship population | 2,402 | 15.64 s | 77.37 ms | 139.67 ms | 162.68 ms |

These short samples include AI tracing. The maps differ in both size and fleet composition. They establish that 350 worlds can initialize and advance, with substantial latency still present. The player stage dominated the first update at 9.04 and 15.22 s. For the larger case the medians after the first update were 14.51 ms in player processing, 30.17 ms in mode updates and 29.98 ms in the story stage. At update 31 the [cull tree refresh](src/game/render/cull_tree.cpp) consumed 1.10 and 2.08 s respectively. See [Spatial tree rebuilds](#spatial-tree-rebuilds) for the subsequent optimization and comparisons. The [story processing tests](#story-processing) separate active delivery from queueing in an inactive window. Inspect active-mode scans and rendering separately. These timings measure elapsed work. They cannot isolate GPU time or predict sustained FPS.

The paired 350-world reference matched 589 records over 60 updates, including player state, RNG, scheduled events and fleet statistics. No goals were selected during this startup window. The reference update median after the first sample was 77.51 ms and p95 was 133.96 ms. The optimized run shows no clear net improvement at this scale. The longer stock scenario provides the attack and defense coverage.

### Reproducing checks

Use an x64 Visual Studio developer shell at the root. Set $game to the stock installation root. The [campaign test](tools/test_galactic_campaign.py) verifies the package, stages both Data trees and creates a private profile. It generates optional XML only inside the disposable copy. The large case requests 1,250 four-population Star Destroyers per selected extra world and checks the live ship count. Ship count alone cannot establish grouping or displayed population.

~~~powershell
.\Build-Engine.bat --no-pause
cl /nologo /O2 /DNDEBUG /EHsc /MT /std:c++20 /I src /Fo:build\test-routes.obj /Fe:build\test-routes.exe tools\test_galactic_routes.cpp
.\build\test-routes.exe
python -B tools/test_galactic_campaign.py $game --planets 55 --frames 700 --trace
python -B tools/test_galactic_campaign.py $game --planets 256 --frames 60 --trace
python -B tools/test_galactic_campaign.py $game --planets 350 --large 1 --frames 60 --trace
python -B tools/compare_ai_trace.py $reference $candidate --through 700
python -B tools/compare_ai_trace.py $largeReference $largeCandidate --through 60 --startup-only
python -B tools/compare_ai_trace.py $savedReference $savedCandidate --restored --through 1410
~~~

The background-only EAW_FORK_AI_TRACE=1 probe records retained goals and score bits, planet IDs where available, player credits, RNG state, fleet statistics and scheduled events. The [comparator](tools/compare_ai_trace.py) includes synchronous Lua fleet events within the selected interval, stops at the first difference and requires advancing frames and goals. The explicit --startup-only mode accepts an interval before the first goal and requires fleet statistics. Use identical data, commands, cloned saves and frame windows. Omit tracing for performance runs.

### Remaining work

Measure actual miss rates and worker waits on large maps before increasing concurrency. Test eviction pressure and symmetric load balance. Keep pivot barriers and simultaneous policy calculations experimental. Validate longer play, battles, player inputs, mods, multiplayer checksums and large saves. Shared fleet snapshots and persistent summaries need proven invalidation across callbacks and ownership changes. Battle prefetch and separate save validation need profiling and lifetime tests.

## Original investigation and proposed follow-ups

### What we know

A planet count alone cannot predict responsiveness. A map with many short links stresses AI differently from a line of choke points. A fleet using 5,000 population can mean 500 ten-point ships, 5,000 one-point ships, or more objects still when squadrons and transports are expanded. Measure both the population charge and the live object count.

- The installed FoC conquest definitions in `CAMPAIGNS_UNDERWORLD_GC.XML` list 56 distinct locations for Equal Footing, including `Galaxy_Core_Art_Model`. The stock Empire campaign produced **55 live planets and 222 directed links** in both the campaign loader and its pathfinder diagnostic.
- [The scale checkpoint](src/game/application/scale_campaign.inl) expects 275 live planets, a private Equal Footing overlay and a development session. The overlay is absent here. The check itself establishes neither current playability nor speed.
- [Graph construction](src/game/leaf/leaf_uh/leaf_uh.cpp) uses dynamic vectors and 32-bit indices. The byte checked against 0xff in [the registry filter](src/game/leaf/leaf_kx/leaf_kx.cpp) marks category membership. It does not establish a 255-planet limit. Audit every ID conversion through map controls, scripts, commands, save chunks and restore. Verify indices 254, 255, 256 and 349 separately from object IDs.
- [The save reader](src/game/saves/slot_layout.hpp) copies the slot into memory and rejects sizes above INT_MAX. [The writer](src/game/leaf/leaf_abh/leaf_abh.cpp) also checks signed size. Test peak commit during restore and leave headroom well before 2 GiB per save. Preserve the file format.

## Stock campaign observations

These are diagnostic samples from the December 25 build, SHA-256 prefix `9134a84e3d92`, in a hidden 1280 × 720 Direct3D 9 window with a 60 FPS cap. Background mode and logging change the workload. Timings below are elapsed intervals. They include scheduling and diagnostic overhead, and do not measure GPU time or establish a gameplay frame rate.

On Origin as the Empire, the live graph contained 21 planets and 70 directed edges. The save test reached frame 1,013. The first update took 497 ms, including 462 ms in player processing. The log caught 42 updates at or above 30 ms, 28 of them after frame 60. At frame 118, 114.5 ms of a 116.2 ms update was inside [player processing](src/game/leaf/leaf_abv/leaf_abv.cpp). Slow per-player samples implicated AI work. The save operation took about 378 ms from entry to commit. A fresh process loaded it and advanced from frame 1,001 to 1,029. Inspect AI separately from production queues, statistics and population accounting.

The [Lua plan directory pass](src/game/leaf/leaf_aad/leaf_aad.cpp) took 13.67 seconds between adjacent startup markers on that run. Each [plan load](src/game/leaf/leaf_zw/leaf_zw.cpp) acquires a script, registers builtins and commands, invokes a callback, extracts fields and shuts the script down. Time these operations separately. The [player pass](src/game/leaf/leaf_abv/leaf_abv.cpp) already scopes file-miss and compiled-chunk reuse. Test an equivalent bounded startup scope for repeated includes only after measuring reuse. Retain the [byte, hook and locale checks](src/game/lua/script/files.cpp), create closures per VM, invalidate on content changes and preserve script load order.

One concrete bug lead was 85 `GalacticFreeStore` warnings during the opening update. [Evaluate_Perception](src/game/leaf/leaf_ww/leaf_ww.cpp) reported an uninitialized AI child. Check whether the affected plans retry and recover on the next eligible tick. This may be expected during setup. Do not bypass initialization or change decision order to suppress the warning.

### Equal Footing

I also ran the stock Empire campaign with verbose logging disabled and the existing background scale timer enabled. I used the first 180 completed updates and renders, beginning at campaign start. The game reported eight players. The first simulation update took 1,321 ms, including 1,165 ms in player processing and 154 ms in mode updates. Across those 180 updates, 54 reached the 30 ms phase-reporting threshold and player processing was the largest stage in 53 of them. Those 54 updates had a median of 151 million main-thread cycles. The timer records cycles only on slow updates.

| Elapsed work | Median ms | p95 ms | Worst ms |
| --- | ---: | ---: | ---: |
| Simulation, first 180 | 16.21 | 52.02 | 1,321.26 |
| Simulation, updates 61 through 180 | 18.25 | 52.02 | 61.44 |
| Render branch, samples 61 through 180 | 18.85 | 21.99 | 23.23 |

This short trace makes recurring player work the first profiling target. It does not establish the cost of AI pathfinding within that stage. Trace the [per-player update](src/game/leaf/leaf_abq/leaf_abq.cpp) by player ID and split planner, perception, Lua startup, production, statistics and population costs. Correlate outliers with cache misses, payment cycles and fleet valuation frames. Do not sum the two medians into a frame-time estimate. [Run_Game_ACT](src/game/leaf/leaf_act/leaf_act.cpp) schedules updates and rendering separately. The render interval includes UI and presentation. The scale probe also writes diagnostics outside these intervals.

## Isolated measurement before implementation

One local test used the unchanged [travel path kernel](src/game/ai/travel_paths.hpp) on a Ryzen 5 9600X with MSVC x64 /O2. For each size, connect node i to (i + g) modulo N for g in {1, 7, 23}, in both directions, with cost 1 + ((i + 3g) modulo 13). Initialize diagonal costs to zero, missing edges to -1 and direct hops to their destination. Restore identical inputs outside each timed interval. Time the raw relaxation and a separate series through the same warm cache. Discard two warmups per series and take 31 samples. Check every distance bit and hop against the serial result after each sample.

| Nodes | Direct median ms | Repeated median ms | Repeated p95 ms | Repeated median M thread cycles |
| ---: | ---: | ---: | ---: | ---: |
| 50 | 0.056 | 0.035 | 0.066 | 0.138 |
| 55 | 0.073 | 0.042 | 0.078 | 0.165 |
| 256 | 5.736 | 0.021 | 0.021 | 0.083 |
| 275 | 6.963 | 0.026 | 0.028 | 0.101 |
| 320 | 10.509 | 0.035 | 0.040 | 0.139 |
| 321 | 10.540 | 5.796 | 8.399 | 22.474 |
| 350 | 13.457 | 7.731 | 11.225 | 30.057 |

The original cache bypassed below 64 and above 320. Separate call sites and warmup can affect the direct and repeated timings even with caching bypassed. The interesting comparison is **320 versus 321 in the same repeated series**. Both elapsed time and thread cycles jump. These are single matrix operations on synthetic inputs. No game frame, rendering, AI decision, fleet, setup cost or worker speedup is included. The outer travel-weight cache can prevent the call entirely. Count actual misses before projecting savings.

## Original work in priority order

1. **Profile player updates and remove redundant route work.** [Rebuild_Planet_Travel_Weights_TT](src/game/leaf/leaf_tt/leaf_tt.cpp) checks a [player and policy cache](src/game/ai/travel_weight_cache.hpp) for 64–512 objects, then on a miss [collects eligible pairs](src/game/leaf/leaf_to/leaf_to.cpp) and computes distances again while building matrices. Count requests, both cache hit rates, pair tests, matrix dimensions after filtering, time rebuilding maps on hits, and hop-chain length. Reuse exact ordered pair costs within a rebuild if equivalent. Preserve asymmetric eligibility, explicitly connected long routes, zero costs, original planet order and first-hop ties. For the inner [path cache](src/game/leaf/leaf_ol/leaf_ol.cpp), test 350 with a fixed byte budget. Eight entries at 350 require about 22.4 MiB of numeric payload versus 18.75 MiB at 320. Keep cache ownership on the simulation thread. Compare six entries against eight for eviction churn. A full 350-node relaxation has up to 42,875,000 candidate triples, 343 times the 50-node count, before skips and SIMD.
2. **Remove predictable fleet spikes.** [Player statistics](src/game/leaf/leaf_abq/leaf_abq.cpp) walk a player list in the first three frames and every 30 frames. They call [Get_Fleet_Size_VO](src/game/leaf/leaf_vo/leaf_vo.cpp) with both policies. Each qualifying call snapshots members before querying behavior. Measure frame modulo 30, copies, allocations and children visited. First try reserving exact scratch capacity and deriving both results from one ordered snapshot where there are no intervening mutations. Preserve nested squadrons, transport definitions, rounding and the two addition orders. Avoid persistent caches until ownership, transfer, death, production, split, merge, upgrades and load can invalidate them reliably.
3. **Separate fleet totals from presentation.** [Production usage](src/game/leaf/leaf_pc/leaf_pc.cpp) and [population capacity](src/game/leaf/leaf_ow/leaf_ow.cpp) traverse player lists with different queue, parent and alliance rules. Measure repeated calls within a stable update. Test generation-keyed summaries against full scans. [Fleet icons](src/game/leaf/leaf_zv/leaf_zv.cpp) collect children, group by type and clone controls. Rebuild only changed visible groups, retaining hit tests, selection, fog of war and ordering. Compare many identical ships with equally expensive mixed fleets. Profile [campaign UI](src/game/leaf/leaf_act/leaf_act.cpp) separately because it runs outside the timed simulation update.
4. **Reduce startup and transition latency.** The hidden Origin launch spent roughly 17 seconds between the difficulty and AI initialization markers. This is elapsed time for a group of operations. Start with the Lua plan stage in [perception initialization](src/game/leaf/leaf_aai/leaf_aai.cpp). Measure repeated [archive enumeration](src/game/io/archive_search.cpp), XML parsing, Lua plan loading and registration separately. Consider indexing the archive member list by directory while preserving enumeration and loose-file priority. For battle transitions, prefetch immutable asset bytes in bounded batches and leave resource creation on the renderer. Benchmark cold and warm starts independently.
5. **Isolate save and battle costs.** Time serialization, storage commit, snapshot read, validation, pointer fixups, path reconstruction and first responding frame separately. Consider background validation of immutable bytes with an independent cursor. Keep world mutation and final commit ordered. Profile tactical deployment, reinforcements and auto-resolve separately from orbiting fleets. Preserve current deployment and population rules.

## Worker scaffold

| Boundary | Owner thread | Worker input and output |
| --- | --- | --- |
| Capture | Resolve live objects, owner flags, route links, game constants and policies in the existing order | Compact read-only numeric arrays plus request sequence and world generation |
| Compute | Submit only sufficiently expensive cache misses. Run small work inline | Contiguous fixed ranges with exclusive output rows and per-job scratch |
| Join | Wait at the original consumer in the same tick. Merge in source order and update caches | Completed numeric results or failure, with no live object pointers |
| Invalidate | Drain before save, load, mode change, mod reload and shutdown. Reject stale generations | Cooperative cancellation between ranges, followed by join before any buffer is freed |

- Start with serial capture and shadow verification. [Filter_Objects_KX](src/game/leaf/leaf_kx/leaf_kx.cpp) overwrites a shared result vector. [Planet_Travel_Distance_PG](src/game/leaf/leaf_pg/leaf_pg.cpp) invokes live behavior queries. [Execution edge costs](src/game/leaf/leaf_nc/leaf_nc.cpp) can also call flag helpers. Keep those operations on their owner until their data dependencies have been extracted and verified.
- Use persistent workers with a bounded queue and preallocated scratch. Reuse [thread lifecycle and join conventions](src/game/threading/thread.cpp). Benchmark zero, one, two and four workers with the game thread participating. Avoid one thread per planet. A full queue, missing memory or worker failure must allow deterministic serial computation from unchanged inputs.
- For the first parallel experiment, partition the ordered source-destination hop walks after path resolution. Give each range a private integer usage array and sum in range order before the existing normalization. This needs one join and no shared increments. Next try independent policy matrices only where requests already share a snapshot. Never replicate the thread-local path cache on every worker.
- For a single expensive matrix, test contiguous row blocks inside each ordered pivot of [travel](src/game/ai/travel_paths.hpp) or [execution paths](src/game/ai/execution_path_matrix.hpp). Leave the pivot row read-only. Finish all rows before advancing k. Preserve SSE2, strict comparisons, packed unsigned overflow, sentinels, predecessor ties and floating-point control state. At 350 pivots, synchronization may cost more than the savings. Keep the serial path below a measured crossover.
- Keep Lua VMs, random draws, event queues, player and story updates, checksum publication, native registries, object lifetime, UI, device calls and Steam on their current owners. [Battle loading](src/game/threading/battle_load_thread.cpp) explicitly requires the render thread. Never move the entire loader or the outer game loop into the pool.

## Validation ladder

| Sweep | Cases | Failure to look for |
| --- | --- | --- |
| Topology | Stock, 50, 128, 255, 256, 257, 275, 320, 321, 350. Sparse, hub, long chain, disconnected and dense variants | Missing or aliased planets, invalid routes, slow rebuilds, save growth |
| Occupancy | Empty orbit, ordinary fleet everywhere, then one, ten and 10% of planets with 5,000-pop fleets | Tick spikes, large allocations, UI stalls and memory growth |
| Composition | Same population in capitals, fighters, mixed transports and nested squadrons. Then vary population at fixed object count | Counting errors and mistaken attribution to population |
| Activity | Idle, simultaneous orders, mass split and merge, payments, AI offensives, queue churn, fast-forward, battle and return | Stale summaries, missed ticks, different commands and random draws |
| Persistence | Cold start, save under load, fresh-process reload, resume through payments and a battle. Repeat with mods | Broken IDs, changed precedence, divergent state or unbounded memory |

Use a private scenario generator and cloned saves. Preserve the existing 275 regression. Author separate cases with validated live planet, link, fleet, member and population counts. At 350 fleets of 5,000 population each, the theoretical extreme is 1.75 million population before child objects. Ramp toward that case only while memory and save headroom permit. Never truncate a campaign to satisfy the target.

For each case, run paired serial and candidate trials from the same save, seed, command sequence, resolution, renderer and speed. Keep verbose logging off for performance runs. Sample at least five repetitions after warmup. Cover at least ten payment cycles and separate CPU cycles, wall time, worker wait, rendering, present and pacing. Record p50/p95/p99, worst-frame stage, missed simulation deadlines, click-to-command and click-to-present latency, peak commit and save bytes. The existing scale timer covers part of the loop and writes to stderr, so use in-memory counters for final comparisons.

The proposed gates require no change in ordered commands, AI decisions, random state, frame checksums, route outputs, population, save compatibility or advancing reload. Require sustained intended simulation cadence, p99 simulation work within its configured tick interval and no material small-map regression. Use a provisional 100 ms p95 click-to-visible-response budget at normal speed. Promote a worker path only when paired measurements improve the limiting workload after scheduling and copying. Publish the largest passing combination of topology, occupancy and ship mix, up to 350.
