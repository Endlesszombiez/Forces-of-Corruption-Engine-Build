# Battle workload audit

## Latest measurements

The [ordered collision index](#ordered-collision-queries-for-fighters-and-projectiles)
raised the 72-order central RGB change rate from 12.60 to 13.25/s
in a same-build comparison. Mean simulation work fell by 7.1–8.4%
across two pairs. The 36-order run reached 20.71 changes/s. Neither
workload met the full-speed target. Earlier sections refer to the
builds current at the time.

## Initial result in brief

With 36 Thrawn's Revenge orders at normal speed, the engine advanced
19.55 steps/s against the reference's 16.83. Separate fixed-view tests
measured 18.75 versus 17.20 changed images/s. The 1% and 0.1% lows on the
new build were 6.83 and 3.06 changed images/s. No tier sustained 60 with
full simulation speed, including during camera motion. The main limit is
serial simulation work. At peak load it costs 50.85 ms per step before
drawing, against a 33.33 ms budget. See the paired runs, direct damage
checks, package audit and remaining limits below.

## Reference before scheduling changes

The 20261228T114234Z build and its PDB are archived in build/distribution/baseline.
The executable SHA-256 is 91ec3bb4fe82850a2b109d21a0ac7b163a64047b2bbd7f33b580eb52442854b5.
The private installation runs the game directly with Steam, both installed data trees,
a hidden 1280 × 720 window, DXVK, 4× MSAA, enhanced lighting and unit detail.
The Thrawn's Revenge Instant Action fixture replays the first 36 production orders
as a scripted formation with 22 players, hostilities at 7.5 game seconds and
fast-forward requested after step 320. The 32-order fixture is a separate fleet.
Neither reproduces all user inputs or camera movements. Audio updates are enabled.
The counter run used a Ryzen 5 9600X (6 cores, 12 logical) and RX 9060 XT.

The prior paired 36-order runs averaged 19.66 steps/s and about 5.76 draws/s
during sync steps 500–1350. Update time alone averaged 44.66 ms (34.37 in
battle mode, 10.16 updating players). Draws cost 15.51 ms including pacing.
At steps 1100–1250, updates averaged 64.00 ms. Even eliminating rendering would
leave under 16 steps/s there. Normal play needs about 30 and fast-forward requests
120. The separate 32-order normal run reached about 41.83 draws and 25.34 steps/s.
These old loop counts do not prove successful presentation or changing imagery.

The 36-order system run (check-old-system-audio-fast-fixed-trace-pdtwkam_)
covered 39.96 s across 43 combat samples. Process time consumed 1.023 CPU seconds
per wall second and the main thread alone 0.987. Mean system-wide utilization
by logical processor 0 through 11 was 35.5, 32.2, 49.2, 28.0, 9.6, 10.3, 14.1,
14.2, 31.3, 28.3, 8.5 and 9.4 percent. Those values include other processes and
thread migration. Peak sampled private commit was 4.06 GiB and working set 2.57 GiB.
All process GPU Engine counters returned zero despite the active Vulkan backend.
Treat GPU utilization as unavailable. Measure submitted command spans with optional
nonblocking timestamps separately. CPU and GPU spans can overlap.

## Ownership and scheduling

* The ACT pump polls input, network, audio, dialogs and the GUI before the SL
  advancement decision. Local advancement uses elapsed integer milliseconds, rate,
  pause, single-step and command availability. Multiplayer additionally checks peer
  progress, checksum and command counts. Keep these decisions and all clocks on
  the owner. Missed deadlines do not create independent catch-up jobs.
* An accepted step processes frame events, refreshes spatial trees, updates the
  active mode, tracked models, players, global scripts, story and camera, then
  publishes the mode counter and checksum. Spawns, deaths and hardpoint changes
  affect later queries in the same step. Keep IDs, lists, callbacks, RNG, saves
  and Lua VMs ordered. The per-pass Lua caches in AAY and ABC cannot span VMs.
* ACQ reads live mode, camera, fog and selection state. It also mutates GUI,
  movie, postprocess and effect state. Camera transitions in AAF and fog in MI
  are visible to subsequent calls. Renderable meshes update bounds and shared
  queues. Model poses are also collision inputs. An asynchronous replay of these
  callbacks or interpolation written into the model would race the next update.
  Isolate value-only outputs first. Keep camera, animation, effects, audio and
  cursor advancement on their original clocks and device calls on the render owner.
* Present precedes Frame_Pacer::Wait, which stores the timestamp before sleeping.
  ACT also sleeps if the next step is closer than the last draw cost. Fast-forward
  usually draws every fourth step and may draw a local midpoint. A skipped draw
  can still sample the render clock. The completion counter advances on failed
  presents too. Count successful presents directly and cross-check changed center
  pixels separately to avoid readback in timed runs. Do not extrapolate scanout.
* The native thread registry handles joins and cancellation. Packet and NAT work
  already has owners. Battle loading needs the render owner. AI travel usage
  splits integer rows above 255 nodes into private counts and joins on Windows
  pool work. This misses a 171-planet campaign and ordinary tactical work.
  Use bounded disjoint ranges with caller participation, serial fallback and
  mandatory join before owner publication. Never have jobs wait on render callbacks.

## Scaling and resources

* Threat scoring traverses general and faction lists with virtual eligibility,
  visibility and speed reads. Choice ties in RT consume RNG immediately. Path
  searches and target validation use live occupancy. Parallel reductions that
  change float order or speculate on later choices are unsafe. Look for repeated
  immutable inputs within one evaluation. Keep object and player modifiers ordered.
* Ray broad phase builds a list before intersection callbacks. Mesh BVH traversal
  allocates a vector, decodes relative bounds on each descent and computes unused
  hit records. Retain exact plane tests, closest-hit tie order and quantization.
  Box placement tests repeatedly traverse the same tree and overwrite intrusive
  links before invoking model callbacks. Batching must preserve even failed
  candidates' link writes. A mutation can occur without a tree statistics change.
* Initial 36-order spawning cost about one second. Prior 32-order traces show
  seven 4096-square uploads. Later 36-order spikes at steps 746, 777 and 808
  cost roughly 382, 195 and 185 ms. Separate disk, decode, upload and placement
  before attributing them. The 171-planet opening story step cost 3.79 s.
* Model loading already retains a RAM file and generation ticket and publishes
  via a locked FIFO drained outside the lock. Archive cursors and catalog lookups
  are shared. Preserve loose overrides, negative results, file lifetimes and
  cancellation. D3DX decoding creates managed device textures. Only independent
  CPU preparation of retained bytes is a worker candidate. Do not send COM
  objects, engine allocators, script callbacks or device creation to pool jobs.
* An earlier intermediate sample found 373 particle/emitter symbol hits in
  18,293 combat samples. This excludes callees and GPU cost. Measure collision,
  placement and threat work first. No changes to effects, detail or backend
  are justified by these counts alone.

## Validation boundaries

Use separate runs for sampling, pixel readback and timing. Compare the same
fixture and sync interval, preserve serial reference output, and compare ordered
AI and RNG records. Report worst-tail sample counts and simulation throughput.
Test stock gameplay, campaign save/reload and mods in isolated processes.
Single-player traces cannot demonstrate multiplayer synchronization.

## 28 December 2026 experiments

A separate main-thread sample of the reference build covered 18,006 combat
locations. Of those, 1,018 fell in Query_Box_Candidate, 911 in threat scoring,
533 in object updates, 492 in mesh traversal, 378 in reachable-target search,
351 in particle/emitter symbols, 333 in stealth reveal, 318 in attachment
matrix copies and 300 in Query_Ray_Box. At step 746, 47 of 163 samples fell
in box traversal alone. At 249, 29 of 77 were in threat scoring. At 126, 287
of 381 were outside resolved engine symbols. These are exclusive samples,
not cumulative costs. See build/distribution/sampling.json.

### Method

Use tools/test_battle_distribution.py with a local game root, private order log,
--count 36 --fast --workers 0 1 4 for the main worker comparison. Use a separate
32-order log, --count 32 and omit --fast for normal play. The script makes
a temporary game copy. The private test overlay calls Spawn_Unit in log order
on a grid. The first 36 are requests, which can create multiple fighters and
hardpoints. The configuration uses 1280 × 720 Vulkan, 4× MSAA, audio updates
and a 144 cap except where stated. Script hashes for the two fixtures were
5676f28efec05cf61707de013bbf6f909d38a23a951a233f15b2e90490103406 and
02d31a51cc6bc0574ca041b9512a8c61d2cac8fb730e61c6c43e5a10e497955f.
Both used story XML 8d29c3ae2d70504340fd5dcc331c5f5e5d17afdb5a0dfa08601018ef7bfe22b6.
Runs used the private build/distribution harness with the same overlays.
No Workshop asset, original executable or personal profile was edited.

The opt-in render probe records successful Present return timestamps in the
ACQ loop. It distinguishes draw submission after BeginScene, time inside
Present and post-present work including cap sleep. Timings include diagnostic
logging. The probe leaves the engine's existing completion and pacing counters
alone. Capture sync steps 500–1350 and compute throughput from the first and
last accepted timestamps and corresponding sync IDs. Only full intervals
count. Low FPS is the reciprocal of the mean duration of the slowest 1% or
0.1% of gaps, rounded up to whole intervals. Percentiles use nearest rank.
A 36-order fast run has only about 230 gaps, so the 0.1% estimate represents
one gap and the 1% estimate three. Treat these as descriptive tails only.
At rate 30 one simulation second takes 30 steps. Fast-forward requests 120
steps per wall second. A high present count alone cannot demonstrate either.

Separate --probe pixels runs resolve and read only the test game's backbuffer
before presentation and hash RGB across the central half width and 3/8 height.
A different signature establishes that some sampled pixels changed. It does
not measure motion smoothness or display scanout. Readback runs are excluded
from throughput comparisons. The instrumentation-only 36-order fast probe
observed 242 distinct signatures in 242 successful presentations. A separate
--probe gpu run measured 242 valid disjoint-checked timestamps, averaging
4.77 ms, p95 7.22 ms and worst 15.14 ms. This measures the GPU command span
between scene start and presentation, including possible queue starvation,
not percent utilization. One brief test compilation overlapped that diagnostic
run. No synchronous GPU wait or pixel readback is used in the timing mode.

### Changes and independent checks

1. Ray broad phase now tests the three coordinates together and omits discarded
   normal and point output. The mesh walker descends left and stacks only right
   siblings, with 32 inline slots and dynamic spill. The full output API stays
   available. The reference comparison covered 1,644,204 boxes and 64,000 meshes,
   including depth 100, invalid inputs, signed zeros, NaNs and denormal modes.
   Mean step time dropped from 45.22 to 40.69 ms with this change alone.
2. After the initial two radii, space placement can query four positions together.
   Reuse directions only within the same search. Replay all consumed link writes
   and callbacks in order. Invalidate on mutations including movement within
   a node, changed input or control mode. Fall back to scalar on overflow.
   The cull suite checked 7,468 batched queries, 143 fallback cases, 120 layouts
   and 71 allocation failures. A separate synthetic comparison checked 480
   placements and 77,943 attempts. The first three placement hitches dropped
   from 384/190/176 ms to 307/148/146 ms. Worst presentation gap still varied.
3. Mesh loading stages up to 8,192 converted records per block. The owner reads
   and validates files. Windows pool jobs share immutable input and a copied
   descriptor, write nonoverlapping vertex ranges and restore floating-point
   controls. The caller also consumes ranges, can cancel unstarted callbacks
   and joins before buffer reuse, upload or return. Small chunks, unmasked FP
   exceptions, unavailable pool work and failed staging allocations have scalar
   paths. The standalone test compared 3,800,160 vertices across 1,680 cases.
   At step 126 all worker settings processed 1,616,598 batched vertices. Zero,
   one and four workers spent 53.85, 43.71 and 39.07 ms in this path, moving
   0%, 44% and 64% of the vertices to pool threads. This does not establish a
   proportional reduction in full spawn time. Full steps took 937, 961 and
   1,063 ms respectively. Each matched all 31,120 reference trace records.
4. Within one threat traversal retain the nonaggregate speed weight after the
   first speed clamp. The maximum is stable in that pass. Aggregate reads still
   walk their members. Keep the general and faction loops, float operand order,
   tie decisions and immediate random draws. Player time fell from 10.27 to
   8.41 ms per step, and the isolated player burst at 249 fell to 101 ms.
5. In eligible local space play, split an existing frame-cap sleep at the next
   step deadline. A due simulation update can consume the remainder. Honor any
   leftover time before the next draw. SL remains the only advancement gate.
   Exclude paused, command-wait, special speed, movie, capture, transition and
   network paths. A 60-cap comparison on the same executable measured 25.97
   versus 27.79 steps/s and 43.75 versus 47.51 presents/s. The 1% lows were
   12.56 and 12.27 FPS. The change improved throughput, with no demonstrated
   improvement to the worst tail. Use --reference-pacing for the control.
6. In the 36-order spawn 120 texture reads totaled 675.9 MiB. Four single-level
   2048-square DXT5 sources cost 162.5 ms in the original decode path alone.
   Cache exact D3DX-generated levels for eligible full-quality power-of-two
   DXT3/5 sources in 32 replaceable profile slots (at most about 171 MiB plus
   one temporary file). Validate resolved input and payload digests, dimensions,
   format, usage and every mip. A bounded single consumer writes owned copies
   asynchronously. It takes no graphics resources or archive handles. A full
   queue drops the optional write. The first cold/warm pair measured 414/293 ms
   in decode/upload and 1,005/864 ms overall at step 126. Cold cost rose over
   the preceding run. The cache helps later loads, with misses on slot collisions.
   Both D3D9 and Vulkan passed 36 legacy and 12 DX10 cases plus byte checks on
   generated mip chains, changed inputs and truncated files.

### Build ledger

Each package passed configure, compile, stable input and SHA-256 checks.
The private archives in build/distribution retain the matching executable,
PDB and build record. The instrumentation-only version is the timed control.

| Increment | Executable SHA-256 |
|---|---|
| Metrics | 75ef40dc6fa0cfffa9e9fbd7b33592e6c87178ad82676a7b51bf75bdc71377d9 |
| Collision | ac4bbd3488e8b3d7712b86126491ddcb1985fbbbbf468cfec61f6c64d5d31e0f |
| Placement | 55a7b640478d5ba114ec24ad516cd52ee5a1eb25eb536cc5abc0c93799cba090 |
| Vertex jobs | 365eeb8404ffd099ab289c9e2bad2fcf5a4945eb0db25ea2fe4be59b7de8fd6b |
| Threat weights and texture probe | 1082f2343fa41afe843cd9abfc736cc9cbb5c478a8fe73887d888621d830b370 |
| Local deadlines | e951cb02a7229e26de8af79c4cf983a4944d1c4e3b17d03aaa91344a19037960 |
| Generated mip cache | be2140c6e8b2073ef685311d09e541b8b06a67d3d173cfbc8f3ae780a34d7f68 |

| Four-ring placement experiment, rejected | c53a580e052dc8215b18d360675ae80277c4af243622d88fd14e7e3572d2e1cc |
| Per-record alliance lookup | de5f133cac841e155d1aaf2041b8c1620d0220131fe4e60a5eb0d9bc18203361 |
| Per-item score cache, rejected | 1424a3165ebc169468379d452bf03a00009b672bb215c46145e8f305fbb0bedc |
| Diagnostic motion snapshots | 1d204f1b50d789ae062eeb8534b47cba5d6a756d5345ba4886fc5194541a2698 |

### What the counters missed

Before the restart, the normal 32-order timing run measured 81.60 presents/s
with 27.52 steps/s. In a separate readback run 2,181 successful presentations
produced 862 distinct center images. The rate of adjacent changes was 27.83/s,
with lows of 9.47 and 4.32. The 36-order normal timing run reached 26.18
presents/s and 17.94 steps/s. At steps 1100–1250 one update averaged 55.02 ms,
including 38.74 ms in mode and 16.15 ms in players. Draw submission averaged
another 10.05 ms. A fully overlapped renderer would still miss the 33.33 ms
normal update budget here. In fast-forward all 219 sampled images changed
in the 36-order probe, averaging 5.72/s. These are separate observations.

With the generated-mip build, process CPU and main CPU in combat were 1.014
and 0.981 seconds per second respectively over 36.16 s. Peak sampled private
commit was 4.07 GiB and working set 2.57 GiB. Of 15,697 new combat samples,
862 were in threat scoring, 522 in object update, 492 in mesh traversal,
386 in reachable targeting, 355 in particle/emitter symbols, 338 in stealth
reveal and 306 in attachment matrix copies. Of 1,340 player-heavy samples,
307 were in scoring. The GPU utilization counters continued to read zero.

### Follow-up experiments

A system restart cut off an eight-order run at sync 627. The run is excluded.
Post-restart tests used a new paired comparison with the archived executable.
Four-ring lookahead ran simultaneous broad phases on the same owner-frozen
tree and applied links and all model callbacks in order after a join. In
1,440 synthetic placements, all 253,767 attempted positions matched, including
callback order and links. The 36-order runs with zero, one and four workers
matched all 31,120 trace records. Step 746 took 298/396/595 ms respectively.
On repeat, the earlier executable took 461/178/151 ms at steps 746/777/808
and the four-worker build took 381/214/162 ms. Initial spawning took 861
versus 1,535 ms. With no consistent end-to-end benefit, the additional
worker dispatch and lookahead were removed.

The influence grid now looks up the ordered recipient list once for each
record publication or removal. No cached answer crosses a record or an unlink
observer. Unusual rosters over 64 use live lookups. Tests covered 2,048 cells,
including callbacks and roster changes. Mean updates measured 35.85 ms versus
36.00 for the preceding control. This difference is inconclusive. An extra
per-item contribution cache reduced the player burst at step 249 from 99.78
to 89.19 ms but increased mean player time from 8.28 to 8.46 ms and player
p99 from 38.51 to 42.41 ms. That extra cache was removed.

### Compatibility evidence before the restart

The generated-mip build passed direct Steam startup, stock story and sandbox,
stock space and land combat, both mods' space combat and three fresh-process
campaign reloads. Mode frames advanced from 987 to 1020 in stock, 989 to
1021 in Thrawn's Revenge and 991 to 1024 in Revan's Revenge. Private copies
of earlier stock and Thrawn saves matched 3,899 and 10,130 trace records
respectively. A 171-planet Hutt campaign reached frame 490 with a 4.38 s
early story spike. Pause and resume passed. Revan's Revenge land combat used
private starting units and a second movement route. The first Thrawn land
run recorded no hits through 12,500 frames. A reference retry recorded 137
enemy hits and 11 kills. The candidate retry recorded 292 hits and 30 kills.

The first stock queue probe lost selection to the combat probe's automatic
select-all. Waiting for selection and frame 120 produced two X-wing squadrons
in each cancellation run and three in the control. Thrawn's Revenge produced
three versus four orders, and the Vengeance cancellation completed seven of
eight. No completion assertion was relaxed. All test profiles are disposable.

The AI comparison checks ordered player, goal, stat, frame and RNG records.
Even repeated runs of the original reference package logged different
sequences of fighter kills despite matching traces. The scoring text
is rate limited. See the later direct damage comparison. The fixture
uses ordinary asynchronous input and fixed story timing and lacks a
complete deterministic replay. Multiplayer equivalence, unattended
multi-hour stability and full campaign coverage remain unverified.

### Further isolation after the restart

The 32-order motion diagnostic used two observed translations of each visible
rigid mesh and sampled only the draw matrix. It kept 1,497 unique center
samples in 2,192 presentations and 47.37 changes/s. The control had 862 in
2,259 and 26.71 changes/s. Simulation rates were 26.90 and 26.37 steps/s.
The probe still had a 450 ms gap and a 7.58 FPS 1% low. In the eight-order
fixture only 426 of 5,834 presentations interpolated a mesh. The changed
image rate rose from 27.46 to 30.06/s with a 635 ms gap. Both eight-order
runs contained combat and matched 31,118 AI records. Coverage depends on
the camera and the visible meshes. Rotation, skeletal poses, particles,
shadows and overlays can disagree visually. Keep this behind the private
background --motion-probe flag. The shader restoration guard now copies the
input matrix before callbacks, so it never retains live storage past the draw.

A vectorized quantized mesh-bound decoder passed the full differential test.
In two 36-order runs per version mean update time moved from 36.89/37.03 ms
to 36.53/35.82 ms. One worst gap rose to 494 ms. In the isolated valid-tree
test, the new path took 346/324/321/319 ms for 640,000 queries, versus
312/312/310/318 ms with scalar decoding. Both produced 237,816 hits each
time. The vector decoder was removed. The earlier segment test is retained.

A model lookup now borrows the name until an uncached variant requires
mutable text. Its previous 272-byte stack copy could overflow on a long
mod path. The isolated lookup test covered 8,193 lengths, mixed case,
terminators, cached indices and misses. Two 36-order runs measured
35.47/35.81 ms per update, 24.61/24.42 steps/s and 6.44/6.45 presents/s.
The four decoder runs and both lookup runs each matched the original
31,120 records. The names build's hardware sampling pass was separate.

Module attribution in that pass placed 84 of 363 samples from step 126 in
D3DX, 70 in NtReadFile and 18 in NtFreeVirtualMemory. At 746 the D3DX
count was 25/123 and Box_Batch::Visit was 23/123. At 777 the latter was
18/62 with no particle or emitter samples. Across combat, threat scoring
remained the largest individual resolved engine function at 780/13,913.
These are sampled locations. The nearest Windows export can include other
internal code. Source read, decode and upload timings are taken separately.

The first multiple-slot cache run retained only two of four 2K textures.
An alternate slot held the second file with primary slot zero, but three
other expected entries were absent from the cold profile. The next run
repopulated them. Direct measurement gave 377.61/271.89 ms for cold/warm
decode and upload at step 126. The four probes remain within the same 32
files. The test corrupts an entry and verifies every block after recovery
with both Windows D3D9 and the bundled Vulkan backend.

| Experiment | Executable SHA-256 |
|---|---|
| Vector decoder, rejected | f93b1677560c4b0873e2edee7513b5648bcd466f775b8c6363877c126726c0c3 |
| Hierarchy names and probe guard | 2f2abfa7deee7cb08d8888e1d5d2addc8a8e923717146921f30101b3f1c766ca |
| Alternate cache slots | 0966b8be163b96a2b384cfd7d063cda4d4c6126fadaa0efedb62bcd782c0eb01 |
| Scoped texture storage | 356e76ca846907b17855fdd4327908184b6460ebde9267a7af69b1db3db79bb8 |

| Slot recheck and bounded writer | 3fa2231319de57967f68c6c2c740445443f34a68414896aea280fbb90dc2aa35 |

### Texture staging and queued writes

Staging temporarily retains one released allocation in each of two size
classes within a mode or story pass. Each reuse needs the exact same
size. No cache suppresses an input open, read or close. Active buffers
remain owned by their original textures. The two retained allocations
total at most 32 MiB per active scope and the owner frees them at return.
The fault-injection test checks separate threads, nested scopes, outstanding
reads and allocation failure. The initial integrated build failed on a
Windows header macro named small. Renaming the field resolved the build.

| Step 126 comparison | Original read ms | Reused read ms | Original full ms | Reused full ms |
|---|---:|---:|---:|---:|
| Empty profiles | 137.97 | 120.24 | 877.48 | 938.96 |
| Same ten-file seed | 144.35 | 117.11 | 796.1 | 810.81 |
| Same seed, reversed order through 285 | 137.40 | 107.66 | 752.91 | 716.28 |

The read phase improved in all pairs. Full spawn variation was larger.
The reverse-order step consumed 2,571 versus 2,437 million thread cycles.
The final writer rechecks the four possible slots just before publication
and can hold eight pending copies. Even including the active write the
queued pixel data stays below 49 MiB. A synthetic race test puts a different
source in the original slot after lookup and checks the second chain even
after the first entry disappears. Both backends passed 36 legacy cases,
12 DX10 cases, mip comparisons and resource release.

The 20261228T172242Z build passed configuration, compilation, input and
package validation. The archive under build/distribution/pkg-drain includes
symbols. A cold private profile retained 14 files, including all four large
chains. For step 126, the 120 source reads still covered 675.9 MiB. The
four 2K DXT5 single-level decodes cost 172.17 ms cold and 22.30 ms warm.
All decodes and uploads took 375.48/174.89 ms and the complete step took
831.3/627.3 ms. Step 746 took 295.4/240.6 ms. Cold and warm matched the
original trace. No memory or disk cache can hide the first cost for a new
asset or the cost of a synchronous device upload.

### Current build, same hardware

A second warm profile seeded from the cold run gave 636.3 ms for the full
step, with 107.2 ms reading and 178.6 ms decoding. Neither run copied
previous textures over installed content. The repeat used only the validated
cache entries from the isolated profile.

The benchmark harness in tools ran from a separately staged
installation, with the same order and XML digests as the original fixture.
All three worker counts matched each other and the 31,120-record control.
These are separate cold runs with resource timing enabled. The pool column
measures completed work by pool threads. It does not count the owner's work.

| Additional workers | Converted on pool / 1,616,598 | Conversion ms | Step 126 ms | Read ms | Decode ms |
|---|---:|---:|---:|---:|---:|
| 0 | 0 | 59.61 | 908.9 | 114.0 | 407.2 |
| 1 | 712,386 | 42.87 | 846.8 | 108.2 | 373.1 |
| 4 | 1,038,766 | 35.52 | 820.5 | 104.2 | 366.2 |

A 495.13 ms outlier in the four-worker run was between sync 1068 and 1072.
In 1072 alone the player phase measured 289.46 ms elapsed. Thread cycles for
the whole step were 181.16 million, within the preceding three steps' range
of 175.33–190.82 million. That is consistent with waiting or preemption.
The cause has not been isolated. There is no evidence that changing the
number of vertex workers sped up the sustained combat simulation.

The new isolated counter run covered 32.35 s and 35 samples. Process time
was 1.028 CPU seconds per second, including 0.994 on the main thread.
CPU usage on logical processors 0 through 11 averaged 27.6, 25.3, 55.5,
23.9, 7.9, 4.7, 9.6, 4.0, 15.3, 10.1, 4.4 and 3.2 percent system-wide.
Peak sampled private commit was 4.06 GiB and working set 2.57 GiB.
One process 3D counter showed 1.46% average and 3.5% maximum, but other
runs gave zero. Do not infer total GPU utilization from these counters.
The separate GPU probe resolved 217/225 spans, 4.40 ms mean, 6.39 p95,
6.70 p99 and 16.87 worst. Unresolved timestamps were excluded.

In the 36-order fast-forward control, steps 500–1348 took 43.77 seconds.
The same span took 34.54 seconds on the monitored candidate, advancing
28.27 game seconds. That is 0.82 game seconds per wall second, only 20.5%
of requested 4× speed. Mean update cost fell from 45.22 to 35.57 ms.
Mode work fell from 34.87 to 27.63 and player work from 10.21 to 7.82 ms.
Mean update cycles fell from 172.40 to 137.52 million. Mean draw preparation
and submission fell from 10.29 to 9.56 ms. Present took 0.011 ms and the
measured tail after it 0.003 ms in both cases. The latter excludes time
deferred to a subsequent loop iteration. The independent frame readback
showed 217 different central images in 217 presentations.

Stock story, sandbox, space and land passed on this build. Space recorded
43 hostile hits and land recorded 73 with one kill. The stock Origin save
reloaded in a fresh process, advancing from 988 to 1021. Pause/resume
passed. The earlier queue crash reproduced on the old executable during
producer selection when assigning an original-image vector table. The
native vector path now passes two versus three stock completions, three
versus four in Thrawn's Revenge and seven of eight Vengeance orders in the
private producer fixture. The Vengeance run reached frame 1379, zero errors.
No player save was used as a write target.

## Timing and frame verification

The following measurements use the 20261228T172242Z candidate unless marked
reference. The reference is the metrics-only package. Use sync 500–1350 for
all rows. The successful presentation counts and tails include identical
frames. The next table reports what actually changed. Gap columns, mean
update, late update (1100–1250) and mean CPU draw time are milliseconds.
The 144 argument is the requested cap. The original pacer timestamps before
sleeping and can alternate short and long gaps, exceeding that nominal cap.
No cap adjustment was made to convert these counters to simulated FPS.
The cap argument and ACQ completion do not establish physical scanout.

### Present timing without pixel readback

| Fleet / pace | Count | FPS | 1% | 0.1% | p50 | p95 | p99 | Worst | Steps/s | Update | Late | Draw |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 32 ref | 2380 | 76.42 | 13.55 | 6.60 | 5.10 | 41.14 | 51.54 | 226.99 | 27.30 | 21.58 | 33.11 | 1.83 |
| 8 | 6794 | 235.60 | 38.21 | 22.95 | 3.17 | 13.52 | 20.71 | 82.12 | 29.48 | 4.66 | 4.75 | 0.72 |
| 16 | 4665 | 159.02 | 20.99 | 10.09 | 4.09 | 21.37 | 33.11 | 152.77 | 28.98 | 10.22 | 8.52 | 1.63 |
| 24 | 1694 | 42.99 | 8.24 | 3.39 | 12.80 | 64.90 | 85.30 | 390.35 | 21.59 | 29.61 | 31.64 | 4.79 |
| 32 separate | 2882 | 96.10 | 17.04 | 7.89 | 4.70 | 36.28 | 44.58 | 192.10 | 28.35 | 18.79 | 29.76 | 1.59 |
| 36 | 1270 | 29.19 | 7.93 | 4.18 | 38.01 | 76.99 | 86.82 | 320.75 | 19.55 | 36.07 | 50.85 | 5.78 |
| 40 | 1223 | 26.14 | 7.03 | 3.77 | 42.86 | 79.71 | 93.90 | 334.23 | 18.18 | 37.64 | 51.34 | 7.41 |
| 36 fast ref | 252 | 5.73 | 2.30 | 1.85 | 178.64 | 308.48 | 358.39 | 540.21 | 19.37 | 45.22 | 63.68 | 10.29 |
| 36 fast | 223 | 6.43 | 3.35 | 3.25 | 157.50 | 279.31 | 292.75 | 307.41 | 24.55 | 35.57 | 50.68 | 9.56 |
| 36 fast cold | 223 | 6.40 | 3.30 | 3.19 | 161.29 | 281.70 | 296.35 | 313.90 | 24.44 | 35.79 | 51.22 | 9.51 |
| 36 fast warm | 222 | 6.31 | 3.21 | 3.07 | 161.47 | 277.90 | 302.79 | 325.61 | 24.23 | 36.09 | 51.59 | 9.53 |
| 36 fast warm repeat | 222 | 6.45 | 3.38 | 3.34 | 160.95 | 283.86 | 292.08 | 299.41 | 24.76 | 35.29 | 50.67 | 9.44 |
| 36 fast serial | 221 | 6.38 | 3.32 | 3.18 | 162.47 | 280.68 | 292.73 | 314.47 | 24.59 | 35.54 | 51.75 | 9.63 |
| 36 fast one worker | 222 | 6.49 | 3.31 | 3.19 | 159.48 | 277.69 | 294.86 | 313.09 | 24.90 | 35.04 | 50.23 | 9.57 |
| 36 fast four workers | 219 | 6.29 | 2.43 | 2.02 | 160.00 | 291.77 | 346.16 | 495.13 | 24.45 | 35.72 | 52.38 | 9.76 |

### Separate frame readbacks

Every reported presentation in these runs had a valid sample. Unique counts
include the first sample. The rate uses adjacent changes over wall time.
The last static gap is reported separately. These are tests of view changes
with the benchmark camera. A moving cursor or animation could change the
hash without showing a new simulation position. Still imagery can also hide
movement elsewhere. Readback has overhead and is excluded from timed runs.

| Fleet | Presents | Unique | Changes/s | 1% | 0.1% | p50 | p95 | p99 | Worst | End gap | Steps/s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 8 | 5899 | 851 | 29.50 | 17.09 | 9.48 | 33.73 | 36.35 | 46.28 | 105.52 | 10.87 | 29.50 |
| 16 | 3929 | 877 | 30.23 | 14.25 | 6.29 | 33.51 | 38.44 | 49.92 | 158.97 | 11.95 | 29.33 |
| 24 | 1599 | 851 | 21.45 | 6.58 | 2.46 | 44.89 | 78.22 | 89.00 | 407.06 | 0.00 | 21.45 |
| 32 separate | 2543 | 861 | 28.57 | 11.27 | 4.65 | 34.13 | 43.75 | 58.05 | 214.99 | 9.52 | 28.24 |
| 36 | 1220 | 857 | 18.75 | 6.83 | 3.06 | 52.00 | 84.32 | 99.98 | 327.01 | 0.00 | 18.62 |
| 40 | 1115 | 856 | 18.09 | 6.24 | 2.86 | 53.87 | 82.65 | 100.64 | 349.14 | 0.00 | 17.99 |
| 36 fast | 217 | 217 | 6.17 | 3.28 | 3.19 | 163.01 | 289.68 | 299.25 | 313.86 | 0.00 | 24.23 |

The 8, 16, 24 and 36 cases take prefixes of one production sequence. For
40 append the first four orders a second time. The 32 case uses the other
order log. Timing and readback matched through 1,350 at each size, with
31,118 / 31,114 / 31,115 / 31,122 / 31,120 / 31,119 ordered AI records
respectively. This comparison includes all recorded RNG frames. No test
shows 60 distinct frames/s at full speed. Even the lightest measured tier
had only 29.50 changes/s. There is no verified qualifying fleet size.

In the normal 36 case, the late average of 50.85 ms includes 36.37 ms in
mode updates and 14.35 ms in player updates. At 40 these were 33.95 and
17.25 ms. A perfect elimination of all player time in the 36-order late
interval would still miss a 33.33 ms simulation budget. Overlapping all
rendering alone would allow at most 19.67 updates/s in that interval.
This is a bound on the current scheduling design, not a hardware ceiling.
The unchanged game advances most visible animation on simulation ticks.
Full motion between them requires synchronized snapshots for skinning,
attached weapons, effects, camera and overlays as well as ships. The
diagnostic for rigid models does not provide this coverage.

### Where a presentation gap goes

The interval_work field in tools/analyze_battle_frames.py accounts from
the first successful Present return to the last. Each interval charges
the previous post-present work and the next submission and Present to the
render column. That includes any sleep in the previous post-present work.
The update column includes only steps after the first return through the
last return, so the first sync's update is excluded. Other includes input,
logging, pre-scene work, deferred waits and uninstrumented time. These are
elapsed seconds on the owner thread. GPU measurements overlap these spans.
The two budget columns count updates exceeding 33.33 and 8.33 ms, evaluated
against the exact 30 and 120 Hz periods. The final column divides the
number of steps by update time alone. It estimates the throughput ceiling
with the same update costs if all remaining time disappeared.

| Orders | Steps | Over 30 Hz | Over 120 Hz | Wall s | Update s | Render s | Other s | Update-only steps/s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 8 | 850 | 2 | 85 | 28.833 | 3.963 | 20.217 | 4.654 | 214.48 |
| 16 | 850 | 14 | 442 | 29.331 | 8.683 | 15.952 | 4.695 | 97.89 |
| 24 | 850 | 261 | 755 | 39.378 | 25.173 | 9.846 | 4.359 | 33.77 |
| 32 separate | 850 | 76 | 707 | 29.980 | 15.965 | 9.300 | 4.715 | 53.24 |
| 36 | 850 | 486 | 847 | 43.472 | 30.680 | 8.030 | 4.761 | 27.70 |
| 40 | 850 | 514 | 844 | 46.743 | 32.023 | 9.598 | 5.122 | 26.54 |
| 36 fast ref | 848 | 673 | 847 | 43.768 | 38.384 | 2.591 | 2.793 | 22.09 |
| 36 fast | 848 | 469 | 795 | 34.537 | 30.192 | 2.129 | 2.215 | 28.09 |

All six normal runs had their largest presentation gap from step 745 to
746. In ascending order, measured updates accounted for 75.69, 143.49,
376.03, 182.48, 304.42 and 319.12 ms of those gaps. In the 36-order
case that leaves 11.44 ms of measured render work and 4.89 ms elsewhere.
At fast-forward the candidate's worst gap ran from 744 to 746 and spent
297.57 of 307.41 ms updating. The control's worst 540.21 ms included
372.06 ms outside the timers at steps 1324–1328. Its cause is unknown.
Do not attribute that entire difference to faster computation.

Run tools/test_battle_frames.py to check repeated images, multiple steps
per draw, timing boundaries, static tails, failed presents and partial
traces. Reports omit interval accounting for incomplete update coverage,
unsuccessful presents or discontinuous presentation IDs. The parser was
also checked against the saved measurements for all 26 battle traces.

### Stock and mod comparison

Normal space skirmishes used the original game menus, a private profile, Vulkan,
1280 × 720 and the requested 144 cap. Only post-ready samples are counted,
starting 100 steps after the first scene sample. No speed clicks were sent.
The end condition requires hostile impacts and at least 240 more frames.
AI paths and encounter lengths vary between runs. These are coverage checks
and are not paired improvement claims. This is a different fixture from the
22-player Instant Action formation. The timing rows include the normal
skirmish capture at step 600. The RGB rows include readback overhead.

| Game / test | Step range | Count | Unique | Presents/s | 1% | 0.1% | p50 | p95 | p99 | Worst | Steps/s | Changes/s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| FoC timing | 133–2118 | 19056 | - | 283.22 | 62.48 | 29.40 | 3.03 | 8.67 | 13.27 | 332.74 | 29.50 | - |
| FoC RGB | 133–1416 | 11216 | 1306 | 257.28 | 68.41 | 32.58 | 3.52 | 10.15 | 12.26 | 189.23 | 29.43 | 29.94 |
| Thrawn timing | 133–2208 | 17284 | - | 245.07 | 54.45 | 20.76 | 3.53 | 10.91 | 12.87 | 275.94 | 29.42 | - |
| Thrawn RGB | 133–1873 | 13750 | 1753 | 234.15 | 66.96 | 37.13 | 3.99 | 9.06 | 11.46 | 39.47 | 29.63 | 29.84 |
| Revan timing | 134–3518 | 27599 | - | 241.22 | 72.39 | 40.55 | 3.74 | 9.72 | 11.52 | 61.48 | 29.58 | - |
| Revan RGB | 134–3363 | 24770 | 3528 | 227.16 | 66.75 | 38.48 | 4.12 | 8.02 | 12.67 | 54.31 | 29.61 | 32.35 |

Revan's and Thrawn's space combat also passed the existing accelerated
tests, with 16 hits and six kills and 28 hits and two kills respectively.
Thrawn land registered 98 hits with three kills. Revan default battle
startup and the disposable land starting-unit overlay with a second
movement route passed, with 294 hits and 25 kills in the latter.

The 93-node Thrawn and 99-node Revan campaigns saved and reloaded in
independent processes. Mode frame advanced 990 to 1022 and 990 to 1023.
Earlier stock and Thrawn campaign saves were copied into disposable
profiles and compared against the archived engine. Through 420 updates
they matched 3,899 and 10,130 records, including 38 Thrawn Lua fleet
events. The 171-planet Hutt scenario reached 495. Its slowest opening
update was step four at 3.961 seconds, including 3.958 in story processing.

### Fighter, projectile and destruction coverage

The 20-carrier test used five repetitions of the four carrier orders from
the separate log, alternating Foreas, Impellor, Batil and Imperial I carrier
types with original owners. Its overlay SHA-256 was
c593b089e40e0f1931bf704d7bf62881363146f7bc881afdf066fd1c2aa27a17.
It was run through step 1650. The 36-order mixed formation used the exact
original overlay through step 2100. The damage observer counted only events
after campaign start with mode frame at least 249 and differing owners.
These events include shield, health and hardpoint changes. Each does not
necessarily indicate a unique projectile, ship or explosion. A zero crossing
is counted when a positive health value reaches zero or less. Multiple
events on one object cannot be distinguished by this log. Event counts
extend to the last observed step of each process, including shutdown input
latency. The timings below include the extra cost of impact logging and
use the common 500–1350 window.

| Orders | Events | Unit types hit | Zero crossings | Peak in step | Presents/s | 1% | 0.1% | p50 | p95 | p99 | Worst | Steps/s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Carriers | 54490 | 18 | 208 | 3 | 14.91 | 5.17 | 4.48 | 65.11 | 130.28 | 178.99 | 223.04 | 36.30 |
| Mixed | 104598 | 46 | 204 | 34 | 6.42 | 3.28 | 3.17 | 158.64 | 281.14 | 294.92 | 315.31 | 24.10 |

The 34 crossings at mode frame 1184 consisted of 32 gunships and two
Crimson Victory II Star Destroyers. Three crossings occurred in each of
frames 1295, 1454 and 1565 of the carrier scenario. The mixed scenario
also matched all 31,120 AI records through step 1350.

### Additional reference pairs

A fresh run of the metrics-only executable with the same 36 orders, normal
speed and 144 cap took 50.50 s for 850 updates. The candidate took 43.47 s,
a 16.2% increase in steps per second. This covered 28.33 game seconds,
or 0.56× and 0.65× real time. Update time in the interval fell by 6.89 s,
accounting for most of the 7.03 s saved. The slowest frame in each run was
at step 746. It cost 381.10 and 320.75 ms respectively. The first row for
each version uses successful presents. The second uses changed images only
from separate readbacks. All four logs agreed on 31,120 ordered AI and
random-number records.

| 36 normal | Count | Rate/s | 1% | 0.1% | p50 ms | p95 | p99 | Worst | Steps/s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Reference timing | 1214 | 24.02 | 6.07 | 3.38 | 48.31 | 92.72 | 120.22 | 381.10 | 16.83 |
| Reference unique / sampled | 857 / 1173 | 17.20 | 5.86 | 2.54 | 56.98 | 93.88 | 111.23 | 393.62 | 17.08 |
| Candidate timing | 1270 | 29.19 | 7.93 | 4.18 | 38.01 | 76.99 | 86.82 | 320.75 | 19.55 |
| Candidate unique / sampled | 857 / 1220 | 18.75 | 6.83 | 3.06 | 52.00 | 84.32 | 99.98 | 327.01 | 18.62 |

The 36-order fast-forward comparison also ran through sync 6,000, with
a cold private profile for each build. Both processes shut down cleanly
and all 138,228 records matched through the requested boundary. These
included 132,000 player records, 44 stats, 6,000 frame RNG values and
184 goals. The interval from 500 to 6,000 covers 183.33 game seconds.
Present results include repeated images. No pixel readback was used here.

| Long fast | Wall s | Count | FPS | 1% | 0.1% | p50 ms | p95 | p99 | Worst | Steps/s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Reference | 193.72 | 1419 | 7.32 | 2.88 | 2.41 | 128.67 | 244.14 | 314.55 | 434.04 | 28.39 |
| Candidate | 165.03 | 1384 | 8.38 | 3.03 | 2.24 | 112.62 | 212.92 | 287.21 | 528.23 | 33.33 |

Throughput rose 17.4% but the longest gap and worst two-interval tail
regressed in this pair. The 528.23 ms pause between 1080 and 1084 spent
491.68 ms in simulation. Over the whole interval, 5,455 of 5,500 candidate
updates exceeded the 8.33 ms fast-forward budget. Later steps cost less as
combat thinned out. The long average masks the initial saturation.

The reference and candidate logged 882 and 868 Lua warnings through
shutdown. Both logged 38 rejected BusyTacticalFreeStore attack orders and
69 missing ability warnings from AreaSweep. BurnUnits accounted for 759
and 751 missing ability warnings and EscortPlan for 16 and 10. The last
observed loop frames were 6042 and 6006. Neither process reported Lua
errors. The verbose logger suppresses debug output after 200 messages
per second and samples repeated text at powers of two. It hit the cap 128
and 122 times after battle entry. Its 900 and 762 kill lines are incomplete
and cannot be used to infer a change in combat or total casualties.

### Campaign results and menus

The first stock Heart of the Maw run reached cycle 37 before the harness
closed it at 420 seconds. Shutdown passed and the result assertion failed.
With the timeout extended, the same unmodified Rebel scenario completed
in 679.44 seconds. Player 1 won on the 60-cycle rule at cycle 61, frame
81,030. The local player 0 received defeat. The score screen appeared at
render 41,774. The normal Quit control, opening Single Player and navigating
back to the main menu all worked, ending at render 42,059.

A separate disposable XML overlay selected Galactic_Cycles_Elapsed for
the human and set its limit to two. AI rules and durations stayed intact.
The overlay SHA-256 was
98a2fbc411b31a8854917f8b11d9aa1afcfb2a35f7dd2a3ec24994bfe944aeb4.
Player 0 won at cycle 3, frame 2,730. The same menu sequence succeeded.
This exercises a modded win condition. Stock conquest of the five named
planets was not played to completion.

### Direct damage and worker determinism

Use tools/test_battle_distribution.py with --count 36 --fast --workers 0 1 4
--impacts --stop 6000 --timeout 500. The impact flag measures direct health,
shield and hardpoint writes that meet the combat observer's criteria. It
adds logging overhead. Each record includes the mode frame, player IDs,
target type and before/after values. The tool hashes the raw ordered lines
through the requested AI frame marker, excluding the menu and subsequent
updates. Counting through the printed mode frame instead can include the
first damage of the next update. Mode and sync counters advance separately.

Through sync 6,000 the metrics-only reference and all three worker settings
matched on 212,853 impact records, including 540 positive health values
crossing zero, and 138,228 AI and RNG records. The damage SHA-256 was
a6977ee4707bb345f343c7bd961341a2584913defef098e56ac564210a81ef34.
This includes same-owner hits. For a separate run through sync 2,100,
103,738 impacts and 48,381 AI and RNG records matched the control.
These checks give much stronger evidence than the verbose kill lines.
They cover the recorded fields and do not replace a complete state checksum.

| Impact logging, sync 500–6000 | Steps/s | Presents/s | 1% | 0.1% | p50 ms | p95 | p99 | Worst | Mean update ms | Mean cycles M |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Reference | 27.25 | 7.04 | 2.86 | 2.24 | 133.11 | 254.36 | 316.58 | 481.80 | 31.77 | 121.95 |
| Serial | 32.48 | 8.21 | 3.28 | 2.75 | 115.24 | 217.91 | 283.63 | 392.45 | 26.05 | 100.11 |
| One worker | 32.83 | 8.29 | 2.87 | 1.57 | 113.31 | 220.88 | 286.16 | 714.19 | 25.75 | 98.52 |
| Four workers | 32.98 | 8.30 | 3.30 | 2.77 | 114.20 | 217.39 | 283.67 | 373.12 | 25.58 | 98.46 |

The one-worker run in check-battle-1-pi_1eb28 was interrupted. Its log
ended with zeroed data after step 1,572, without an exit marker. The
machine had restarted before testing resumed. The report was restored
from recorded sections and the earlier audit. The engine input and binary
hashes still matched. Only the fresh check-battle-1-f7e4ud2u profile is
used in the row above. Its timings were collected after the restart, so
small differences between worker configurations are inconclusive.

The longest pause in that row covered steps 3785–3788. Simulation took
695.53 ms of the 714.19 ms, including 555.48 ms elapsed in player 6 AI at
step 3787. That update consumed 138.53 million thread cycles and took
589.86 ms. The serial run consumed 139.27 million cycles at the same
step and took 36.70 ms. Four workers took 29.97 ms. A wait or preemption
is consistent with those observations. The initiating cause is unknown.
The pause is included in the tail measurements.

### Camera motion and Direct3D 9

The original tier tests used the benchmark view without panning. Two more
Vulkan runs posted alternating left and right arrow key presses to the hidden
fixture during normal play. The harness requested direction changes every
80 steps after the first turn and released the final key. Input polling
can shift the actual turn by several steps. Both runs used the same
1280 × 720 settings, 4× MSAA and center RGB reads as the original tiers.
All 31,118 and 31,120 AI/RNG records matched their fixed-view counterparts.

| Panning, steps 500–1350 | Changes/s | 1% | 0.1% | p50 ms | p95 | p99 | Worst | Unique / sampled | Steps/s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 8 orders | 207.71 | 37.18 | 21.56 | 3.96 | 13.57 | 22.44 | 85.06 | 5984 / 5984 | 29.51 |
| 36 orders | 29.81 | 8.20 | 4.28 | 38.25 | 71.74 | 86.34 | 305.07 | 1233 / 1233 | 20.56 |

With 36 orders, the view changed 382 times between presentations sharing
a sync ID, compared with six in the original fixed-view run. Camera
movement can generate new imagery between steps, even when ship motion
remains bound to simulation. The light case exceeded 60 changes/s on
average but missed both low targets. Its unusually high average reflects
the existing cap behavior described above. It does not measure monitor
refresh or establish smoothness. Both worst gaps again spanned 745–746,
with 69.99 and 287.56 ms in simulation.

A 36-order normal-speed run on Direct3D 9 with 4× MSAA completed 1,256
presents in 44.52 s, without readback. It matched all 31,120 ordered
records. It measured 19.09 steps/s, 28.19 presents/s, lows 7.39 and 3.77,
and gaps of 40.20, 77.97, 93.26 and 306.56 ms at p50, p95, p99 and worst.
Mean update time was 36.43 ms and draw time 6.27 ms. This run and the
Vulkan timing run were on different sides of the machine restart. Both
missed full speed by a similar margin.

## Package and regression audit

Revan's Revenge Survival used the original campaign loader and the three
faction buttons in separate profiles. Each initialized the selected
campaign and transitioned to space. Ship production completed and dragging
the reinforcement was logged in each case. The final observed space frames
were 529, 530 and 531. The check verifies initiation of the drag, without
asserting a final deployment position.

The candidate audit covered 63 private profiles and 66 completed launches,
including 47 on Vulkan and 19 on Direct3D 9. All 66 reported Steam active,
zero missing native targets, result zero and ShutdownReturned. The scan
found no crash dumps, guard reports, unresolved original targets, script
errors or sync errors in those profiles. One interrupted one-worker run is
listed separately. The initial Heart timeout is included as a clean exit
but failed its outcome assertion. A clean exit alone is not a gameplay pass.

The completed profiles emitted 7,675 Lua warnings, including 3,625 from
BurnUnits and 1,682 from BusyTacticalFreeStore. Both also occur in the
long reference run. The entire warning set has not been individually
classified. No AI or script behavior was changed to suppress this output.

The final check compared all 4,450 recorded input hashes with the checkout.
The drop-in, private stage, native executable and archived copy matched the
20261228T172242Z record. Native and archived PDBs also matched. The
executable SHA-256 is
3fa2231319de57967f68c6c2c740445443f34a68414896aea280fbb90dc2aa35
and the PDB SHA-256 is
0d96afc1c62eedb368a7da1706b5937311aba68c370b5038bd3b68fe1ee9deb3.
Local evidence is in build/distribution/release-audit.json, the verify
logs, the measured JSON files and the per-profile logs. The game installation
and personal profiles were left untouched.

## Remaining limits

No tested workload met all three frame targets and full simulation speed.
Even the light cases update most of the view at roughly the 30 Hz tick
rate. A test that counted every successful Present would incorrectly pass
some of them on average. The changing-image results include readback overhead
and do not measure physical display refresh. There is no measured 60 FPS
formation to recommend. There is also no basis for extrapolating an
untested fleet size from the order counts, particularly for carriers.

The 36-order late interval needs a 34.4% reduction in serial update cost
just to fit 30 Hz with free rendering. On a single thread, 60 draws/s at
the measured mean 5.78 ms each would leave 21.77 ms per simulation step
before any input, synchronization or idle time. Late frames can be more
expensive than that mean. The fast-forward update budget is only 8.33 ms.
The measured 50.68 ms late fast-forward cost would need to fall by about
84% to fit it. These limits apply to the measured implementation and
workload. They do not establish a maximum for this hardware.

The post-change sample of 13,913 combat locations contained 780 in threat
scoring, 520 in triangle queries, 450 in object updates, 342 in particle
and emitter symbols and 325 in reachable-target search. The 1,048 samples
in player-heavy steps included 258 in scoring. Exclusive samples omit
callees, worker work and GPU cost. Particles could cost more at other
camera positions, but the measured GPU spans and the time spent in updates
do not support cutting effects to tackle this slowdown.

The existing renderer still updates mode state, camera, effects, UI and
resources as it submits frames. Render queue entries and model attachments
borrow live objects. Running those callbacks concurrently with movement
or destruction would invalidate lifetimes. General interpolation needs
coherent previous and current poses for attachments, skinned models,
weapons, particles, camera, selection, fog and shadows, plus lifetime
management through submission. Reordering draws by material or instancing
would also need to preserve transparent ordering, pass state and callback
order. No backend or draw ordering change was justified by these timings.

AI queries also observe mutations from earlier units in each step.
A safe wider split requires separating pure candidate discovery from
ordered validation against current positions, ownership, occupancy and
visibility. The rejected placement and score caches illustrate why
measuring full step latency matters. Neither executing Lua concurrently
nor deferring required collisions, spawns or device uploads to later
simulation steps preserves the existing contract. No such change is enabled.

These findings are specific to the fixture and hardware. They do not
verify the player's exact instant-action session, every Workshop combination,
every save, camera smoothness, full replay state, multiplayer lockstep,
absence of races or multi-hour stability. No suitable multiplayer peer
was available. The retained executable uses the existing single-file
deployment model. The reference and symbols are preserved separately.

## Asynchronous rendering experiment

The first independent stage prepares the draw order for transparent passes 8
and 11. Direct play remains serial. This is an opt-in development experiment.
It overlaps preparation with earlier scene passes. A whole scene still
requires the simulation owner. No additional frame is presented.

### Ownership boundary

* Once dynamic geometry has been filled and shader quality sampled, the
  owner copies the camera inputs and XYZ points in current list order.
  It keeps all intrusive links, draw tasks and graphics resources. A worker
  receives only the copied values and packet-owned arrays.
* Two reusable slots accept at most one submission per scene. A slot stays
  unavailable until its scene has released it and its callback has published
  completion. A late worker can finish while the owner proceeds. Nested
  scenes, exceptions and saturation cannot recycle in-flight storage.
  Device reset and release drain outstanding work and discard the results.
* The worker inherits the owner's SSE controls, computes depth and sorts
  private key records with the existing sorter. The owner still writes live
  distances at the original point. Only an identical count and bitwise equal
  sequence of current keys can use the permutation. This preserves the
  recovered ordering of ties even if tasks have been replaced. The output
  addresses current tasks by ordinal. No reference to an old task survives.
* Unavailable workers, unmasked FP exceptions, allocation failure, a missed
  deadline, changed keys or counts and nonfinite keys use the serial path.
  The size gate of 256 through 65,536 entries bounds speculative work only.
  Content and unit limits are unchanged. Device submission, material callbacks,
  camera bias, UI, destruction, asset releases, Present and recovery still run
  on the original thread in their original order.

### Reproduction

Only a private background fixture can opt in. Use `--async-depth verify`
with `tools/test_battle_distribution.py` to sort the current pointers again
on the owner, compare the entire order and retain the serial result if it
differs. Use `--async-depth 1` to consume validated worker results directly.
Omit the option for ordinary rendering. `--workers 0` also disables the
experiment. The worker count also controls mesh conversion. The depth job
itself uses a single pool callback per eligible scene.

Run from the source root with the Steam game root and a private Instant
Action production order log. For example, use the following arguments after
the two input paths.

```text
--count 36 --workers 0 1 4 --fast --impacts --stop 1350 --async-depth verify
--count 36 --workers 4 --stop 1350 --probe time
--count 36 --workers 4 --stop 1350 --probe time --async-depth 1
--count 36 --workers 4 --stop 1350 --probe pixels --async-depth 1
```

The standalone test links `tools/test_depth_packet.cpp` with
`src/game/render/task_sort.cpp` under MSVC x64, C++20, /O2 /Ob1 /EHsc
/MT /DNOMINMAX /Isrc. It matched 1,339,880 entries across 220 batches,
both camera formulas, repeated and tied keys and five SSE settings.
It exercised changed inputs, invalid sizes, nonfinite keys, 1,000 early
exits, 2,000 reuses, nested leases, late completion and reset invalidation.

### Build and play evidence

The original verified executable and matching symbols remain in the
private `build/distribution/pkg-drain` archive. Its executable SHA-256 is
`3fa2231319de57967f68c6c2c740445443f34a68414896aea280fbb90dc2aa35`.
Both experimental records passed configure, compile, source stability and
artifact checks. Each was staged only in a private installation with
both Data trees, original runtime files, Steam, WINDOWED, hidden background
mode and a unique absolute check profile. No assets or player saves in the
installed game were changed.

* First pass, record `20261229T010455Z`, executable
  `c18304a831322486b27381ccb3340a14d263175d8cd4f5eede22966eaed277b3`.
  The original 64-entry threshold produced 33 late batches among 854
  eligible calls in the fast 36-order fixture. The late batches averaged
  82 entries. The 821 consumed batches matched serial order exactly.
  This version also exercised worker results in stock land combat, stock
  campaign reload and Revan's Revenge space combat. The private harness
  initially lacked a Python Path import. A separate launch failed the
  private profile name length guard before game startup. Both harness
  issues were corrected and the affected checks completed in fresh profiles.
* Revised queue, record `20261229T011210Z`, executable
  `3c12067590caf0460a11f7b50b33fc4fc6b4e7315914d695b79223fd4d2bee66`,
  PDB `c21bf8d147b9ad43e0d20f271aca8e98d7753ed7b478426e19642d4aff4c4264`.
  Only six renderer and threading inputs differ from the prior verified
  build. The revised tests covered stock space and land combat, stock
  campaign save and fresh-process reload (988 to 1,021), Revan's Revenge
  space combat and Thrawn's Revenge Instant Action. The smaller stock and
  Revan's Revenge scenes took the serial path at the new threshold.
  Pass 8 ran on a worker in the large fixture. There was no confirmed
  live pass 11 dispatch at this threshold. Both batches are covered in
  the standalone differential test.

The 22-player Thrawn's Revenge case used the same 36 logged orders,
7.5-second story trigger, fixed camera, audio, Vulkan, 1280 by 720,
4x MSAA and requested 144 cap as the previous audit. Every run matched
31,120 AI/RNG records through step 1,350 against the previous build.
Zero-worker and one-worker fast-forward tests matched 65,273 ordered direct
damage events including 110 health zero crossings. The trace digest was
`bf0489a552c68701dda6795197a0216cffba366ebf55622d7473d09009b25323`.

Verification with one worker compared 726 complete orders containing
483,918 entries, with no misses or differences. Across 224 batches in
steps 500 through 1,350, mean capture including submission took 19.91 us,
validation and remapping took 2.57 us, worker execution took 41.23 us
and serial sorting took 37.59 us. The worker finished within the mean
1.51 ms window before consumption. These intervals are elapsed time.
They exclude some overhead such as final copying, scratch destruction and
diagnostic logging. Verification runs include both sorts and impact logging.

Normal speed, four mesh workers, steps 500 through 1,350. The switch
controls only the depth job. Lows use the mean of the slowest fraction
of completed presentation intervals. Durations are in milliseconds.

| Run in order | Presents/s | 1% low | 0.1% low | Steps/s | Draw mean | Step mean | Gap p99 | Worst gap |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Worker 1 | 30.87 | 8.33 | 4.40 | 20.05 | 5.53 | 34.94 | 86.09 | 303.45 |
| Serial 1 | 30.48 | 7.59 | 3.93 | 19.93 | 5.59 | 35.24 | 86.48 | 312.74 |
| Serial 2 | 29.13 | 5.94 | 3.33 | 19.24 | 5.80 | 36.78 | 113.68 | 358.34 |
| Worker 2 | 31.96 | 7.80 | 3.57 | 20.29 | 5.31 | 34.44 | 83.66 | 409.46 |

The two worker timing launches resolved 4,824 of 4,825 eligible batches.
One late result used serial fallback. The change in simulation cost across
runs exceeds the measured sorting cost. These timings cannot isolate a
repeatable whole-game gain. Updates account for 286 to 391 ms of the
worst gaps. Even perfect draw overlap would leave those updates far beyond
the 33.33 ms budget. The separate readback run saw 855 changes across
1,247 center RGB samples, 20.05 changes/s with 7.22 and 3.08 lows.
Readback has its own cost and does not measure physical display refresh.
The separate GPU probe returned 1,329 spans for 1,331 successful
presentations, averaging 2.76 ms with a 5.45 ms p99 and 7.03 ms maximum.
This measures GPU timestamps within the frame. The two missing samples
were not imputed. No worker activity was counted as a presentation.

All 13 final launches passed shutdown and dispatch checks. The case
records, logs, timing distributions, fixture hashes and archives are local
under `build/async-render`. The consolidated file is `evidence.json`.
This pass did not test multiplayer, physical device loss, multi-hour
stability, every mod or complete visual equivalence.

### Remaining work for independent frames

The next boundary is scene submission. Capture the object and material
inputs of each eligible draw after owner callbacks resolve them. Assign a
lifetime to each referenced resource through its last consumer and retain
a serial boundary for unsupported callbacks. A useful first comparison
is a scene with rigid geometry, skinned attachments, trails and particles
moving together. Compare ordered draws and actual render targets before
using any packet after a simulation advance.

In particular, mesh tasks currently borrow their transforms and materials.
Particle preparation can update detail, mutate cached particle order,
consume transient indices and write directly into locked vertex ranges.
The draw queue still invokes UI and text callbacks. Those inputs cannot
simply be submitted to the two-slot queue. A complete implementation also
needs coherent sample times for shadows, camera and postprocessing, device
ownership across reset and recovery, and a separate solution for the long
simulation steps. The measured depth job alone does not justify enabling
a new default or claiming independent rendering at 60 FPS.

## Shader snapshots and mesh submission, 28 December

### Current-scene and previous-frame shader inputs

The first shader experiment, `02ed40493f6274621933b59894d19e8645e4df4be8ebc53b26ade38e9607e7ab`,
prepared copies of previous-frame shader inputs during simulation. It passed
stock and Revan's Revenge space combat and a four-worker Thrawn's Revenge
fast-forward trace. The second build,
`9aeb131fdf05f8863d7fb6345709f2ddc0bbfb4fd4301b307ac9dfe02d2cb590`,
added current-scene transforms and camera matrices. The owner copies inputs
after the geometry callback. Results require matching operand bytes and
floating-point controls. Singular inverses, misses and late packets use the
original calculation. The background-only switch is
`EAW_FORK_SHADER_PACKETS=verify` for duplicate calculation or `1` for use.
Neither setting is enabled for normal play.

During steps 500 through 1350 of the 36-order Thrawn's Revenge fixture,
the one-worker verification run used 173,285 of 183,214 inverse requests,
668,928 of 793,406 products, 379,591 of 379,592 lighting conversions and
26,629 of 26,629 combined lighting operations. All 1,248,433 outputs
matched the serial bytes. Depth verification covered 239,270 entries. All
31,120 AI records and 65,273 damage events matched the reference through
1350, including 110 HP crossings. Stock space and land, Revan's Revenge
space and a stock campaign save and separate reload passed. Reload
advanced from 987 to 1020.

Normal speed, four configured range workers, same fixture, depth jobs off.
All timing columns are milliseconds. Lows are computed from slowest intervals.

| Shader mode in run order | Presents/s | 1% low | 0.1% low | Steps/s | Draw mean | Update mean | Gap p99 | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Off | 31.18 | 7.91 | 4.28 | 19.85 | 5.43 | 35.24 | 91.90 | 312.01 |
| Worker | 30.91 | 8.12 | 4.33 | 19.67 | 5.61 | 35.55 | 91.39 | 308.18 |
| Worker | 30.56 | 6.97 | 3.82 | 19.75 | 5.66 | 35.47 | 90.01 | 339.44 |
| Off | 30.79 | 7.03 | 4.24 | 19.84 | 5.45 | 35.44 | 105.43 | 305.90 |

The shader jobs increased average tracked draw time by about 0.20 ms.
With depth and shaders together, a separate readback run measured 861
distinct central RGB samples across 1,235 presentations and 19.59 changes/s
with 6.18 and 3.11 lows. The GPU probe measured 1,237 spans averaging
2.96 ms with 5.89 ms p99. Both probes matched all AI records. The evidence
and archived symbols are under `build/async-shaders`. The jobs remain
diagnostic only.

### First ordered draw queue

Build `028a0eac7f4c3cedca22b1e6d37a22b11a38e52117a8a15193a442d31fe5047e`
used an eight-draw worker batch. In the same normal-speed interval it
recorded 1,051,020 eligible draws. The worker executed 92,216, with
957,085 drains. Worker wall time was 31.90 ms including 12.27 ms before
the owner reached the fence. Owner wait was 62.82 ms. The full interval
had 29.68 presentations/s, 7.49 and 4.14 lows, 19.43 steps/s and a mean
draw time of 5.96 ms. All 31,120 AI records matched. Stock and Revan's
Revenge space skirmishes used the queue, respectively submitting 19,368
and 135,048 draws from a worker without a reported device call error.
The stock D3D9 land battle stayed on the immediate path.

A stock campaign save and fresh-process reload on the default path
advanced from 989 to 1022. All six launches completed cleanly. Logs and
the first summary are archived under `build/async-submit`.

### Pass selection and control for recording costs

Build `dc2a636ba3af3747d18e9a5f890718de7001895d388c4c63f01ef8cab34f4882`
abandoned recording for the rest of a pass after four single-draw drains
and executed a full batch locally when no subsequent item remained.
The inline control used the same multithreaded device and recording code,
with no worker. The off control retained the regular device flags.

| Mode | Presents/s | 1% low | 0.1% low | Steps/s | Draw mean | Update mean | Gap p99 | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Worker | 29.46 | 7.53 | 4.30 | 19.34 | 5.99 | 36.12 | 93.99 | 308.45 |
| Off | 30.12 | 7.85 | 4.27 | 19.54 | 5.64 | 35.88 | 91.81 | 306.33 |
| Inline | 29.40 | 7.22 | 3.62 | 19.55 | 5.99 | 35.69 | 93.87 | 320.46 |

Across 1,296 measured worker presentations there were 108,924 captured
draws including 91,320 on the worker. The reduced number of recorded
draws reflects serial fallback. All remaining tasks still ran. Of 15,131
drains, 8,704 came from pixel constant calls, 2,425 from general device
access, seven from binding access and 3,995 from pass or task boundaries.
Owner wait was 67.58 ms, worker wall time 31.91 ms and estimated overlap
11.50 ms. At roughly one process sample per second the main thread used
0.967 CPU seconds per second and the process used 1.039. Peak sampled
private memory was 4,153 MiB. This change removed most single-draw
recording work without a meaningful gain in wall-clock performance.

Fast-forward checks with one and zero configured workers matched each
other and the reference through 1350. Both had all 31,120 AI records,
65,273 damage events, 110 HP crossings, and damage SHA-256
`bf0489a552c68701dda6795197a0216cffba366ebf55622d7473d09009b25323`.
The zero-worker process issued no mesh jobs.

### Reclaiming unstarted work

Build `68b92425b13e161eedd669a24340a4c1117b18fd587ac3b38a00d26220a823b9`
let the owner claim an offered batch at a synchronization point. If the
worker already claimed it, the owner waits for publication. A late pool
callback can only consume work by atomically claiming an offer. Neither
thread reads mutable payloads before winning. Shutdown and reset drain
all callbacks before freeing packet storage. A worker never traverses a
live object, accesses Lua, mutates the engine cache or touches the window.

The separate verification probe compared each eligible pixel constant
upload against acknowledged writes still known in that pass. It issued
all original calls. There were zero known redundant writes in 17,785
stock, 74,485 Thrawn's Revenge and 89,895 Revan's Revenge requests. This
only covers the recorded prefixes and runs. There was no evidence for
skipping those calls, so the register cache was removed. A change that
requires a synchronous result still drains prior commands.

With one configured worker in the fast-forward trace, all AI records and
damage matched the reference. The owner reclaimed 5,212 batches across
the launch and the worker submitted 57,984 draws. Time spent inside waits
fell from 73.67 ms to 33.86 ms over the launch. The new counter excludes
the atomic claim, ready checks and any reclaimed local execution. Compare
full draw time and completed intervals before inferring throughput.

The stock space and land tests, Revan's Revenge space battle and default
campaign save and reload also passed on that build.

### Final mesh submission experiment

Package `70debfa4b2439a554c8ee0a127af1e8917753e3752701264e7f25d4271389256`
is recorded under `build/records/20261229T021608Z`. The production build
verified unchanged inputs, configure and compile status, the packaged
executable and the native symbol hash. Each experimental package and its
matching symbols are archived privately. No installation changes are needed
for these tests.

The default device creation flags and immediate rendering path remain in use
for regular play. To reproduce the worker test with the same private order
log, use `tools/test_battle_distribution.py` with the existing game root
and order file arguments and `--mesh-submit 1 --workers 4 --count 36 --stop 1350`.
Omit `--mesh-submit` for the normal control. Use `--mesh-submit inline`
for recording on a multithreaded device with owner execution. Zero workers
force the immediate path. Use separate `--probe pixels` and `--probe gpu`
runs to separate readback and query cost from the timing control.
Worker counts configure the engine's range jobs. The mesh stream permits
one batch in flight regardless of that count and uses the Windows pool.

The only allowed worker path is a private background DXVK launch with a
multithreaded device, no HD replacement units, a sorted programmable effect
and a known mesh task. The owner runs callbacks, chooses geometry and LOD,
updates cache counters and copies the vertex constants. The stream retains
COM references for changed index and stream bindings and the declaration.
Unchanged bindings rely on the preceding command or the device's existing
binding, protected by ordered execution. Two fixed batches of eight draws
bound storage. The owner retires references after consumption. Unsupported
tasks, immediate device accesses, effect pass endings, reset and shutdown
are synchronization points. Public draws with observable return values
remain immediate. A failed recorded call is counted, never retried and
disables further experimentation at the frame boundary.

The standalone test compares an immediate and a queued offscreen render of
35 overlapping translucent triangles. It releases the input vertex buffer
references before handoff. All 16,384 pixels matched, with 11,113 colored.
This fixture uses native D3D9 with an explicitly multithreaded test device.
It does not enable native D3D9 worker submission in the game. The fake
device also checks ordered bindings, exact constant ranges, reuse after
close, forced failures and 40,000 rapid submissions with owner reclamation.
A callback that starts late may claim the current offer only. It cannot
read or repeat a retired draw.

### Timings on the final build

These runs replayed the same 36 orders at normal speed with a fixed
camera, 4x MSAA, the 144 cap and four configured range workers. The
interval covers steps 500 through 1350, including the large spawn spike.
Shader packets and asynchronous depth were off. Each timing value is in ms.

| Run | Completed | Presents/s | 1% low | 0.1% low | Steps/s | Draw | Update | Gap p50 | p95 | p99 | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Immediate A | 1292 | 30.42 | 8.00 | 4.02 | 20.03 | 5.62 | 34.87 | 36.67 | 73.69 | 85.36 | 331.56 |
| Worker A | 1339 | 31.98 | 8.20 | 4.24 | 20.32 | 5.56 | 34.15 | 34.31 | 72.75 | 84.27 | 318.98 |
| Worker B | 1323 | 31.42 | 8.45 | 4.42 | 20.20 | 5.62 | 34.38 | 34.99 | 73.29 | 85.29 | 300.03 |
| Immediate B | 1349 | 32.57 | 8.58 | 4.40 | 20.54 | 5.20 | 33.97 | 33.47 | 72.68 | 82.85 | 298.74 |
| Readback | 1231 | 28.78 | 7.86 | 4.32 | 19.89 | 7.00 | 34.46 | 39.17 | 75.71 | 90.35 | 304.81 |
| GPU probe | 1310 | 31.39 | 8.43 | 4.45 | 20.38 | 5.64 | 34.09 | 35.13 | 73.76 | 86.64 | 295.39 |

| Run | CPU s/s process | CPU s/s main | Private MiB peak | Worker draws | Reclaimed batches | Worker ms | Overlap ms | Wait ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Immediate A | 1.030 | 0.965 | 4158 | 0 | 0 | 0 | 0 | 0 |
| Worker A | 1.038 | 0.959 | 4190 | 58792 | 4453 | 19.82 | 10.97 | 34.78 |
| Worker B | 1.026 | 0.962 | 4190 | 57224 | 4505 | 18.64 | 10.37 | 32.49 |
| Immediate B | 1.025 | 0.953 | 4164 | 0 | 0 | 0 | 0 | 0 |

The two immediate runs averaged 31.50 presentations/s and 5.41 ms of
draw time. Worker runs averaged 31.70 presentations/s and 5.59 ms of draw
time. Process and thread CPU and private memory use approximately one
sample per second during the interval. Worker, overlap and wait are
cumulative wall times in this table. Overlap is the portion of worker
execution before the owner checked completion. It is an upper bound on
hidden work. No worker job counts as a presentation.

The independent readback probe sampled 1,231 successful presentations and
found 854 distinct central RGB signatures. The change rate was 19.96/s
with 6.92 and 3.13 lows. This partial render target does not establish
whole-frame equivalence or monitor refresh. GPU timestamps covered
1,310 spans out of 1,310 presentations, averaging 2.92 ms with p99
5.37 ms and a maximum of 8.69 ms.

### What still blocks an independent renderer

The worker won the first timing pair and lost the reversed pair. The worker runs had
1% lows of 8.20 and 8.45 FPS. Mean CPU draw time
increased by 0.18 ms. With 116,016 worker draws across 2,662 measured
presentations, only 21.34 ms of worker time overlapped the owner before
the wait check. The owner reclaimed 8,958 batches. It spent 67.28 ms
inside waits. The evidence rules out enabling this implementation by
default. The hidden opt-in exists for testing command ownership and order.

The slowest update in all four runs was step 746. Of 284.26 to 319.26 ms
in that update, 282.29 to 317.28 ms was in the mode phase, with about
1.9 ms in player processing. In each run 412 to 460 of the 850 timed
update intervals exceeded 33.33 ms on update work alone. The GPU span,
command queue and simulation costs cannot simply be added, as portions
can overlap. Removing all draw submission work would still leave this
spike and insufficient simulation throughput for sustained 30 Hz. No new
workload has been verified at 60 distinct FPS at full simulation speed.

This is within-pass concurrency. Neither a whole scene nor presentation
can cross a simulation advance yet. In particular, the material callback
requires the current pixel constant result. The queue does not predict
the HRESULT. Moving that boundary requires a complete pass description
with explicit ordered state and resource lifetimes. Dynamic effects need
owned vertex and index ranges, and the camera, shadows, animations, UI
and postprocessing need a consistent render time before independent frames
can be safely sampled. Earlier sampling at 746 found D3DX and box traversal work.
The current timings do not distinguish their individual costs. Neither repeated frames
nor a reduced simulation rate would address that workload.

### Compatibility on the final executable

All 17 private launches across 16 cases completed with Steam enabled, no
missing dispatch entries, no logged guard, sync, Lua or crash failures and
clean shutdown. Tests used separate profiles, hidden windowed mode and
the private copy of both Data trees. The detailed record is
`build/async-submit/evidence.json`. Each preceding summary is alongside
its archived package.

- Stock and Revan's Revenge space combat submitted 1,832 and 49,400 draws
  from workers respectively. Stock land combat on native D3D9 registered
  236 hits and nine kills with no worker submissions.
- The default stock campaign saved and reloaded in a new process. Its
  frame advanced from 989 to 1022.
- All eight Thrawn's Revenge runs matched the 31,120 reference AI and RNG
  records through 1350. Fast-forward with one and zero configured workers
  matched the 65,273 damage records and 110 HP crossings above. The rates
  were 25.20 and 25.77 steps/s. A zero setting submitted no mesh jobs.
- On the default path stock produced three X-wing squadrons in the control
  and two after cancellation. Thrawn's Revenge Instant Action produced
  fighter, gunship, fighter, gunship in the control and fighter, fighter,
  gunship after removing the second order. Neither cancellation crashed.

The tested executable has no new runtime dependencies. These cases do
not cover multiplayer, every mod or save, physical device loss, multi-hour
stability, exact full-scene image equality, a new 32-order comparison or
a new sweep for the maximum sustained workload. The queue remains disabled
for regular play. The installation and existing profiles were left alone.

## Fleet simulation and reinforcement search

### Why the focus moved upstream

The preceding mesh submission trials left more than 400 of 850 update
intervals over the 33.33 ms game tick budget, before drawing. A separate
main-thread stack sample on the archived 70debfa4 build replayed the same
36 orders in fast-forward. It matched 31,120 AI and random-state records.
The profiler briefly suspended only its own private test process. Its
times are excluded from performance comparisons. Sample attribution used
the most recent logged sync number every six samples, so boundaries are
approximate. Inclusive rows overlap.

| Call path | Samples in steps 500–1350 | Share of 15,984 |
| --- | ---: | ---: |
| Active mode | 10,750 | 67.3% |
| Object update | 9,650 | 60.4% |
| Hardpoint update | 3,046 | 19.1% |
| Nearby weapon target selection | 1,950 | 12.2% |
| Reachable target point, all callers | 1,736 | 10.9% |
| Projectile update | 1,934 | 12.1% |
| Model intersection, all callers | 1,557 | 9.7% |
| Perception evaluation, all callers | 2,760 | 17.3% |
| Player state updates | 2,246 | 14.1% |

At steps 745–746, 118 of 138 observations included the Lua spawn command.
Of 116 in creation at the source, 53 included type and model loading
(36 with texture loading), 45 involved finding a free position and 18
involved object creation. A warm asset cache cannot remove placement work.
Particle count alone does not explain this event. The sampling data and
per-build measurements are under `build/sim-scale`.

### Isolated experiments

The serial controls here turn off the new simulation paths. They retain
the previous engine's box batches, existing worker jobs and immediate
graphics submission. Worker settings for separate determinism checks
control range jobs independently. All timing comparisons use the same
private formation, camera, audio, 1280 × 720 Vulkan, 4× MSAA and cap 144.
Normal and fast-forward rates cannot be pooled. Each observation below
covers steps 500–1350.

* The first targeting experiment changed fast-forward throughput from
  23.20 to 23.34 steps/s. The gain is inconclusive. An experimental cache
  of final threat scores had no hits in 2,696,551 cell reads from 32,375
  rectangle requests. Its 22.79 steps/s did not justify retaining it.
* A second build reused the membership order instead. Its verification
  pass compared 181,599,299 reused records against the original lists.
  83,122 lists took the bounded overflow fallback. Player work dropped
  from 8.45 to 7.44 ms, but total updates rose from 37.96 to 38.82 ms.
  This form was superseded. The verification run had a 904 ms update
  at 822. It was excluded from timing pairs, as were all verification runs.
* The third build stored consecutive owner groups separately from item
  pointers. The verification pass built 15,344,529 entries and checked
  193,155,918 reused entries, with no capacity fallback. All three
  verification runs matched the complete ordered AI and damage reference.

| Third build, normal | Presents/s | Steps/s | M cycles/update | Mode ms | Players ms | Update ms | p99 ms | Step 746 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Serial control | 27.32 | 18.91 | 143.73 | 29.02 | 8.29 | 37.42 | 94.96 | 306.75 |
| Shared cells only | 27.65 | 18.70 | 143.27 | 30.52 | 6.81 | 37.44 | 97.22 | 325.59 |
| Collision walk only | 28.11 | 19.07 | 140.57 | 28.41 | 8.11 | 36.64 | 85.86 | 320.18 |
| Cells, collision and targeting | 29.77 | 19.78 | 133.43 | 27.95 | 6.77 | 34.82 | 77.02 | 390.90 |

These single passes guide selection. There was substantial variability
outside the changed code. For example, mean host CPU load was 19.8% for
the serial control and 28.1% for the shared-cell test. The player p99
fell from 39.68 to 29.54 ms in that comparison.

### Ownership and safety

* Targeting prepares firing position, range and a lazy inverse transform
  within a single weapon and target evaluation. Clean root poses allow
  direct translation reads. Parent updates, missing bones and alternate
  angle bones retain live resolution. Randomized attachment selection,
  the pointer-derived fallback, point order and angle math stay in place.
  Even a losing candidate can advance RNG or refresh a dirty pose.
* Player updates share a bounded, thread-local view of the general cell
  lists. It contains item addresses in original order grouped only by
  consecutive owners. It is valid within one update. Inserts, unlinks
  and member destruction invalidate the affected list. Nested updates
  invalidate the outer view. Allocation or capacity failure uses the
  intrusive list. Faction lists stay live. The engine still evaluates
  each player's visibility, eligibility and every contributing term,
  adding in original order. Aggregate speed is reused within one query
  after its first clamping read. Verification recomputes it bit for bit.
* Mesh collision decodes hot immutable geometry into a left-first array
  whose skip indices jump over rejected subtrees. The CPU reads the live
  word, index and vertex buffers only for reached leaves. Deep or invalid
  trees, unmasked exceptions and allocation failure use the previous
  traversal. Clearing or replacing records invalidates the address slot.
  Floating-point controls are part of the key. Storage is limited to
  16 MiB of decoded nodes per querying thread. No mesh ABI changes.
* After eight unsuccessful batches, space placement can build a
  conservative local view. Work outside the selected region, changes
  to tree membership or bounds, or exhausted scratch fall back to the
  original tree. A possibly contained node keeps its entire subtree.
  Every attempted location still publishes the ordered intrusive links
  before any model callbacks. Land placement is unchanged.

The CPU tests covered 1,644,204 box and 64,000 mesh comparisons, including
14,793 matching exceptions. A valid-tree replay returned 232,461 hits
per 640,000 queries. Packed traversal took 299.8 and 295.1 ms versus
254.0 and 258.8 ms decoded. The placement comparison matched positions,
attempt counts, links and callback order for 1,440 searches and 234,067
attempts. The synthetic placement totals varied from 46.6 to 55.7 ms
with the region and 53.4 to 54.9 ms without it. The tree tests covered
14,305 staged queries, 284 overflow fallbacks, 120 layouts and 71
allocation failures. The cell test exercises reentry, membership change,
different exclusions, capacity fallback and the next update.

| Build | SHA-256 of selected engine |
| --- | --- |
| Targeting and discarded score cache | c3a4ba4333b12e52ae06384fe3cf0811c7716709de0d1937f1cc63218c450647 |
| First cell layout | 05c43536618016f470e08f81707555913c92242866a5114cb343a166c723bbb5 |
| Packed cells and collision walk | 89f44e52d1a8dd3e9205dc70b1d3e90cb2f50c7911b3fefd37dfcd6fd36fbf49 |
| Placement region | 4e099b713dd4d4111e16381d6e91ecee551f675529f4e7106567359d6d3f27cf |

The first placement integration build stopped in the compiler because
of a Windows macro named `near`. Renaming the local allowed a new
successful build. No tests were run against the stale drop-in.

### Results on the placement build

The control comparison replayed the archived 70debfa4 executable and the
candidate directly in separate private installations. The run sequence
was candidate 1, serial, region, archived 1, candidate 2, archived 2.
A later repeat is also shown. Only the original four default runs
enter the paired averages. Serial and region are additional switches
on this same candidate build. All seven used
four configured workers. The region run enabled only the placement change.
Times below are milliseconds. Lows use mean intervals from the slowest
1% and 0.1%. Counts are successful presentations.

| Timing run | Count | FPS | 1% | 0.1% | Steps/s | p50 | p95 | p99 | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Archived 1 | 1245 | 28.52 | 7.30 | 3.91 | 19.49 | 39.14 | 76.53 | 95.64 | 334.96 |
| Archived 2 | 1286 | 29.91 | 7.84 | 4.09 | 19.78 | 37.11 | 76.45 | 91.64 | 319.72 |
| Candidate 1 | 1265 | 30.12 | 8.60 | 4.71 | 20.26 | 35.40 | 70.53 | 83.52 | 276.98 |
| Candidate 2 | 1310 | 31.55 | 9.15 | 4.85 | 20.49 | 33.93 | 69.50 | 77.79 | 275.54 |
| Serial | 1251 | 27.81 | 7.09 | 4.23 | 18.91 | 40.14 | 79.84 | 106.80 | 314.50 |
| Region | 1277 | 29.31 | 8.19 | 4.85 | 19.52 | 37.59 | 77.46 | 88.45 | 270.07 |
| Repeat | 1252 | 28.29 | 6.27 | 3.46 | 19.22 | 38.22 | 73.80 | 110.61 | 291.00 |

| Run | CPU draw | Update | Update p99 | Over 33.33 ms / 851 | Main CPU s/s | Process CPU s/s | Private MiB | Step 126 | Step 746 | Step 777 | Step 808 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Archived 1 | 6.04 | 36.06 | 82.80 | 475 | 0.96 | 1.04 | 4156 | 1009.23 | 320.69 | 143.17 | 140.82 |
| Archived 2 | 5.71 | 35.41 | 80.46 | 460 | 0.96 | 1.03 | 4192 | 829.19 | 300.77 | 151.17 | 132.30 |
| Candidate 1 | 6.02 | 33.76 | 73.67 | 427 | 0.96 | 1.04 | 4162 | 848.19 | 261.06 | 131.64 | 122.70 |
| Candidate 2 | 5.72 | 33.30 | 71.08 | 435 | 0.96 | 1.04 | 4197 | 846.75 | 259.03 | 124.71 | 120.54 |
| Serial | 6.10 | 37.38 | 94.60 | 520 | 0.96 | 1.03 | 4158 | 866.93 | 300.10 | 145.66 | 136.39 |
| Region | 5.76 | 36.05 | 77.95 | 484 | 0.96 | 1.03 | 4198 | 866.74 | 253.24 | 126.65 | 123.45 |
| Repeat | 6.49 | 35.84 | 93.84 | 462 | 0.94 | 1.03 | 4200 | 857.52 | 273.16 | 163.84 | 131.07 |

The first spawn at step 126 predates the timing window. Its 847–848 ms
candidate results still represent a visible interruption. Later waves
at 746, 777 and 808 were faster in both candidate runs. Main-thread and
process CPU and peak private memory are sampled during the interval,
about once per second. The difference includes driver and audio threads
and cannot isolate range worker utilization. No new worker waits were
introduced. The independent GPU probe covered 1,271 presentations and
averaged 3.14 ms with p95 5.82, p99 8.72 and worst 20.16 ms.

| Separate center RGB probe | Completed | Unique signatures | Changes/s | 1% | 0.1% | p50 | p95 | p99 | Worst | Steps/s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Archived 36 fixed | 1208 | 855 | 19.67 | 6.74 | 2.78 | 49.44 | 77.55 | 91.84 | 359.67 | 19.58 |
| 36 fixed | 1227 | 859 | 19.88 | 7.20 | 3.44 | 49.59 | 75.18 | 91.95 | 290.61 | 19.69 |
| 32 fixed | 2426 | 863 | 28.26 | 10.04 | 3.23 | 34.30 | 46.31 | 58.58 | 309.87 | 27.87 |
| 8 fixed | 5609 | 851 | 29.49 | 17.41 | 9.51 | 33.78 | 36.42 | 45.64 | 105.11 | 29.49 |
| 40 fixed | 1116 | 857 | 18.56 | 6.03 | 3.19 | 53.55 | 77.46 | 115.75 | 313.29 | 18.43 |
| 8 moving | 5630 | 5625 | 195.29 | 37.28 | 22.52 | 4.08 | 14.83 | 22.34 | 79.88 | 29.50 |
| 36 moving | 1229 | 1229 | 29.67 | 8.52 | 4.48 | 36.48 | 69.08 | 83.11 | 295.54 | 20.54 |

Signatures measure only the sampled central area. Camera motion can
change it between simulation advances. These probes cannot establish
monitor refresh, full-frame identity or smooth ship animation. The
32-order case uses the independent earlier order log. The 40-order
stress case appends the first four orders to the 36. Even with eight
orders, no tested tier demonstrated the required sustained 60 FPS,
lows and full simulation. The existing high cap can be exceeded in light
scenes. No duplicated presentation was credited as a changed sample.

### Remaining constraints and the next architectural boundary

In the two default timing pairs, average presentations increased from
29.22 to 30.84/s and simulation from 19.64 to 20.37 steps/s. Updates
fell from 35.74 to 33.53 ms, with 6.0% fewer main-thread cycles and
an 11.3% reduction in the mean of the two update p99s. The largest
consistent improvement was in player updates, from 8.00 to 6.43 ms.
At step 746 elapsed update time fell from 310.73 to 260.05 ms. The
center RGB rate in the separate fixed-view comparison improved only
from 19.67 to 19.88 changes/s. Its p99 gap did not improve.

During 1100–1250 the two candidate runs averaged 46.46 ms of update
work. At that cost the main thread can run at most 21.53 ticks/s
before rendering, audio, mouse and UI work. The active mode alone took
35.17 ms and player processing took another 11.16 ms. Saving all player
work still misses a 33.33 ms budget. A renderer running entirely on
another core could improve camera responsiveness, but cannot by itself
restore the intended rate of ship movement and weapon fire.

A second instrumented run on 4e099b71 sampled 14,790 stacks in combat.
9,147 contained an object update, 2,934 a hardpoint update, 1,849 a
nearby target search, 1,741 a projectile update and 1,588 player updates.
The 1,584 reachable-point samples included 514 hierarchy matrix copies
and 319 ordinary angle checks. Clean-root preparation has limited reach.
During 745–746 there were 94 observations of creation at source. Of these,
51 included model resolution, 36 texture loading and 32 placement.
Neither stack run measures precise per-call elapsed time.

The registry reads its next list link after a behavior returns. A behavior
can publish damage, change targeting, release an object, spawn a replacement
or call Lua before the next object is visited. Even a rejected weapon
candidate can consume RNG and update its parent pose. Dispatching those
callbacks concurrently would allow a later object to observe the wrong
state. A larger redesign needs an ordered boundary at these reads and
writes. A viable experiment is to copy contiguous target geometry after
pose publication, tag it with source and ancestor revisions, and compute
range and cone tests against those immutable records. The owner must
recheck the revisions at the original search point, consume random draws
in order and fall back for callbacks or changed membership. Test against
actual attack decisions and damage, including cases where evaluating an
earlier candidate changes a later one. No independent object simulation
or full asynchronous scene renderer is enabled by this change.

Moving the initial resource cost off that path also needs a reliable
advance signal. The sampled Lua spawn creates and returns the actual
ship synchronously. Deferring that creation would change what subsequent
script instructions see. Resource preparation can use already resolved
pending reinforcement types, preserving overlay identity and keeping
device creation and publication on their owner. Unannounced scripted
spawns still need synchronous fallback. The previous experimental draw
and interpolation paths remain private and off by default.

### Compatibility and reproduction

The selected package and matching PDB are archived under
`build/sim-scale/pkg-20261229T120508Z`. Audit data is in that folder's
`audit.json` and the comparison is in `build/sim-scale/previous-audit.json`.
The candidate audit covers 25 cases and 26 successful private launches,
including the second campaign process. The independent stack sampling
launch is excluded from the timing audit. All 4,460 input hashes matched
the build record after testing.
The prior executable and symbols remain in
`build/async-submit/pkg-20261229T021608Z`. The staged and drop-in engine
digests match the selected engine artifact. No installation, player save
or personal profile was replaced.

* Stock space recorded 20 opposing hits and a kill. Stock land recorded
  241 hits and 12 kills. Revan's Revenge space recorded nine hits and
  seven kills. The stock campaign saved 4,728,345 bytes and reloaded
  into a new process, advancing from 988 to 1021.
* Stock production yielded three X-wing squadrons in the control and
  two after cancellation. The mod produced fighter, gunship, fighter,
  gunship in the control and fighter, fighter, gunship with cancellation.
* Thrawn's Revenge matched 31,120 ordered AI and RNG records in each
  36-order replay through step 1350, including camera input and the
  verification mode. The 8, 32 and 40 cases matched their own 31,118,
  31,122 and 31,119 records. Verification checked 196,106,395 reused
  threat entries with no capacity fallback. Fast-forward with 0, 1 and
  4 configured workers matched 65,273 impacts and 110 positive-to-nonpositive
  health crossings. The ordered damage SHA-256 is
  `bf0489a552c68701dda6795197a0216cffba366ebf55622d7473d09009b25323`.
* Fast-forward throughput was 23.06, 25.88 and 22.78 steps/s respectively,
  with 24.58 on the four-worker repeat. The first four-worker run had
  a 537.36 ms step at 746 and a 605.61 ms worst presentation interval.
  That update consumed 1,744 million main-thread cycles versus about
  965–980 million in the two normal timing runs. Its repeat took 258.36 ms
  at that step. The outlier is unresolved. The runs had different host
  loads and cannot rank worker counts. The verification run adds duplicate
  calculations and is excluded from these figures.

To reproduce the simulation control, pass `--aim 0 --threat-cells 0
--collision-walk 0 --placement-region 0` to the private battle harness
with `--count 36 --stop 1350 --workers 4 --cap 144` and the same
order file. Omit the four overrides for defaults. Use `--aim verify
--threat-cells verify --fast --impacts --workers 0 1 4` to check the
ordered trace and damage across worker counts. Collect `--probe pixels`
and `--probe gpu` separately. These switches apply to private background
launches. None is needed for ordinary play.

The tests do not establish multiplayer synchronization, all mods and saves,
long-duration stability, arbitrary pause and replay sequences, device
loss, campaign victory or defeat, all tactical transitions, or equivalence
of every rendered pixel. The candidate remains below the performance
targets. No maximum workload meeting all of them has been established.

## Doubling the fleet and indexing particle slots

### A larger combat workload

The 72-order trial concatenated two copies of the same 36-order log
and used the existing grid placement script. The second half occupied
the next grid locations. This is a synthetic Thrawn's Revenge workload,
not a replay of a specific player's camera or an exact count of units.
The mod still chooses reinforcements, launches fighters, fires weapons
and destroys objects normally. The formation, 22 players, hidden window,
Vulkan, 4x MSAA, fixed camera, audio and normal speed were held constant.
Each run used a fresh, isolated profile. Timings cover steps 500-1350.
Impact tracing and readback were on in the pixel runs and off for GPU
probes. Neither GPU spans nor sampling costs are added to CPU time.

On 4e099b71 the 72-order pixel test presented 851 frames. All 851 had
distinct central RGB signatures. The mean was 12.10 changes/s with 4.07
and 1.86 lows. The worst presentation gap included a 476.74 ms update
during the wave at 746. A separate GPU run averaged 12.14 presentations/s.
The GPU span was 10.16 ms on average, 14.87 at p95, 18.70 at p99 and
37.65 at worst. These timestamps can include starvation between submissions.
The main thread used 0.98 CPU seconds per second and the whole process
1.10 in that run. Peak sampled private bytes reached 4,790 MiB.

The old timing breakdown included scene advancement in the unassigned
interval. The new analyzer subtracts the measured draw, present and tail
from the outer render call only when a matching record exists. The
remainder includes camera, scene and particle updates, UI, render setup,
any pending pacing and instrumentation. It is not exclusively particles.
For steps 1100-1250 in the GPU probe the mean time between presents was
97.83 ms. The update alone averaged 58.27 ms, draw took 26.92 ms and
another 11.33 ms was inside the outer render call. Even a renderer with
zero cost could deliver at most 17.16 simulation steps/s in that interval.

### Where particles enter the frame

A separate instrumented fast-forward replay sampled 23,796 main-thread
stacks in this interval of combat (500-1350). Its wall times are excluded.
It matched the 31,119 ordered AI and random-state entries and 97,127 damage
records from the original 72-order normal run. Inclusion counts overlap,
and fast-forward updates the scene less often than normal play.

| Path | Samples |
| --- | ---: |
| Active mode update | 14,854 |
| Object update | 13,077 |
| Hardpoint damage update | 3,535 |
| Projectile update | 3,344 |
| Hierarchy intersection, including fighter avoidance | 2,460 |
| Player updates | 2,377 |
| Scene advancement within mode elapsed | 1,651 |
| Particle group updates within scene advancement | 1,533 |
| Particle group submission within scene queue | 445 |
| Particle task preparation within geometry commit | 554 |
| Filtered primitive drawing within depth bucket | 689 |

The scene update tested ages at a stride of 112 bytes. Drawing visited
those records again before distance sorting and vertex emission. In
particular the update's age predicate alone was the top frame for 325
particle group samples. All three traversals have different eligibility
rules, including handling of NaNs, negative zero and detail flags.
The change shares only knowledge that a slot still holds the inactive
age written by reset or retirement.

### Index lifetime and safeguards

A fixed table covers pools with 64-2048 particles. Each set bit marks a
candidate for the original predicate. Reset clears all bits, initialization
sets the bit before the age write, and retirement clears it before a
possible child burst. Active slots are visited in ascending index order.
Both render paths still perform their original tests and distance sorting.
The update uses the original scan when a death child is configured.
Continuous updates, resize and release invalidate the entry. A colliding
allocation uses the original scan. No pointer is serialized. Index use stays on the same thread as
the pool read or write. The pool still requires exclusive ownership. The table reserves
about 8.5 MiB. It does not alter the particle limit or particle detail.

The standalone test compared 5,500 ordered traversals including partial
words, births while walking, retirement, reset, reuse and colliding pools.
The 72-order verification run inspected at least 111,654,697 skipped update
slots and 58,345,462 skipped draw slots. None differed from the inactive
age. Counters are emitted every ten million skips, so totals are lower
bounds. Use `--particle-slots verify` for that check or `--particle-slots 0`
for the scan control. The control keeps the other simulation changes.

### Timings with the index on and off

The selected build is `618071d13d2d9379c1d5271f9f817a40b44cd261274eb42d1595f3351b28b4bd`.
The two pixel runs came first and the two GPU runs reversed the order.
All used four configured workers. Each row covers 851 successful presents,
850 gaps and one new simulation step per gap. All 851 signatures in each
pixel run were unique. The 0.1% low is one interval per row. The GPU
runs provide presentation timing only. Times are milliseconds.

| Probe and index | FPS | 1% | 0.1% | p50 | p95 | p99 | Worst | Update | Draw | Outside draw | GPU |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Pixels, on | 12.58 | 4.56 | 2.59 | 80.97 | 105.39 | 147.07 | 386.28 | 45.88 | 22.83 | 9.56 | - |
| Pixels, off | 12.51 | 4.34 | 2.59 | 81.96 | 104.56 | 156.02 | 386.13 | 45.36 | 23.21 | 10.12 | - |
| GPU, off | 12.65 | 4.38 | 2.54 | 80.94 | 104.03 | 145.56 | 392.96 | 45.35 | 22.24 | 10.24 | 9.81 |
| GPU, on | 12.92 | 3.98 | 2.00 | 78.47 | 99.18 | 137.14 | 500.19 | 45.21 | 21.45 | 9.50 | 9.70 |

| Probe and index | Main CPU s/s | Process CPU s/s | Host % | Peak private MiB | Over 33.33 ms / 850 updates | Over 16.67 ms / 851 draws | Spawn 126 | Wave 746 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Pixels, on | 0.98 | 1.08 | 21.40 | 4793 | 715 | 648 | 947.74 | 341.23 |
| Pixels, off | 0.98 | 1.08 | 19.80 | 4801 | 707 | 646 | 946.57 | 337.46 |
| GPU, off | 0.99 | 1.08 | 18.80 | 4810 | 707 | 646 | 1016.23 | 346.36 |
| GPU, on | 0.98 | 1.08 | 19.10 | 4795 | 722 | 653 | 952.28 | 339.74 |

### What a larger change has to accomplish

Both comparisons reduced time inside the outer render call. The two
means fell from 33.35 to 32.41 ms and from 32.50 to 30.96 ms. The draw
timer and the rest of the render call both improved in each pair. The
default path retains the index for this reason. The effect on the whole
frame was small. The timing pairs do not establish a reduction in
simulation cost or a consistent improvement to the worst frames.

The last GPU row includes the 500.19 ms interval ending at 1052.
The update took 461.74 ms, of which 416.62 ms was attributed to the
player phase. That update consumed only 186.77 million main-thread cycles,
compared with 206.09 million for the same 53.98 ms step in the control.
The external monitor also had a 1.36 s sampling interval instead of the
usual 0.95 s, during which the main thread consumed 0.94 CPU seconds.
The evidence indicates missing wall time, without identifying the reason.
No samples have been dropped. The pixel run's worst frame was at 746.

The repeat of that same GPU run took 48.22 ms at 1052 with 2.38 ms
in players and 187.39 million cycles. It averaged 13.14 presentations/s
with 4.74 and 2.63 lows. The median, p95, p99 and worst intervals were
77.95, 97.63, 135.01 and 380.62 ms. The GPU mean was 9.62 ms. The worst
update was back at 746 with 338.58 ms. The outlier at 1052 remains
unexplained. This extra observation is outside the timing pairs.

The most useful test for architecture is sustained load away from the
three reinforcement waves. Over steps 1100-1250 the indexed GPU run
recorded 53.33 ms per update, including 40.07 ms in mode logic and
13.08 ms in player processing. All 150 timed updates exceeded 33.33 ms.
All 151 CPU draw intervals exceeded 16.67 ms and averaged 24.20 ms.
The other work inside the render call averaged 9.97 ms. GPU timestamp
spans averaged 10.78 ms, with a maximum of 13.04 ms for these steps.
The indexed readback run also missed both budgets on every interval.

At the measured costs, two completely independent owners would still
have to remove about 20 ms per simulation step and 7.53 ms per draw
even if all preparation were free. To meet 75 FPS the draw budget
would shrink further to 13.33 ms. A single simulation thread with
unchanged work would top out near 18.75 steps/s in this interval. These
are work budgets, not estimates of achieved asynchronous throughput.

Three constraints determine where to split the engine.

1. The current model pose is shared between collision, targeting,
   transform propagation and rendering. A scene snapshot must capture
   final matrices, visibility and attachment generations on the owner.
   A worker must never call back into a live hierarchy to resolve an
   older snapshot. The collision path needs the current simulation pose
   even while a previous scene is still rendering.
2. Particle emitter births, free-list changes, child bursts and RNG are
   ordered. Camera-dependent distances, sorted indices and vertex ranges
   can only move to the renderer with owned inputs. Dynamic buffer space
   and texture references have to survive until submission completes.
   A new camera sample must reorder translucent geometry consistently
   across the scene, including trails and effects. Moving only meshes
   would leave most of the measured scene work on the owner.
3. The simulation also needs independent work. Both fighter avoidance
   and projectiles spend time walking the same hierarchy. A useful shared
   boundary is a per-model list of collision-capable children with
   pose-dependent bounds. Track changes from Add_Child, Remove_Child,
   Attach_Indexed_Object_UA and the loader's child-vector swap. A
   replacement must retain the original child order, the fallback box
   when no child is marked, parent pose publication, equal-distance hits
   and the handling of unknown virtual methods. Compare ordered contact
   and damage outputs before trusting this as input to worker jobs.

These are remaining design constraints. This build does not enable a
full independent renderer or concurrent game-object callbacks. The
particle index reduces owner work without changing which effects exist.

### Current package and compatibility

The final audit covered 14 cases and 15 clean launches. Steam was
enabled and the logs showed no guard, missing dispatch, sync, Lua or
crash failures. All 4,461 engine input hashes matched the build manifest.

The package, matching symbols, input manifest and timing audits are in
`build/sim-scale/pkg-20261229T125249Z`. The previous package is retained
under `build/sim-scale/pkg-20261229T120508Z`. Both archives still match
their recorded SHA-256 digests. The isolated 72-order runs use
`build/sim-scale/tier72.txt` with `--count 72 --stop 1350 --cap 144`.
For the pairs above, select `--workers 4` and either `--probe pixels --impacts`
or `--probe gpu`. The independent stack trace is from the previous package.
No installed files, player profile or shared saves were changed.

* Stock space combat reached frame 1135 with 20 hits. Stock land reached
  1951 with 24 hits. Neither run reached a kill before the test stopped.
  Revan's Revenge space reached 3767 with ten hits and eight kills.
  The stock campaign wrote 4,728,355 bytes and a fresh process reloaded
  it and advanced from 988 to 1021.
* The 36-order normal run presented 1,223 frames at 29.00/s, with 859
  distinct central signatures and 858 changes over 42.14 s. The simulation
  advanced at 20.17 steps/s. Changes averaged 20.36/s with 6.94 and 3.24
  lows. Gaps were 47.72 ms at p50, 73.37 at p95, 108.36 at p99 and
  308.28 at worst. Compared with the prior 19.88 changes/s, the new
  sample had a higher average and worse lows. This single comparison
  cannot attribute differences to the index.
* The four 36-order runs each matched 31,120 ordered AI and RNG records.
  At 0, 1 and 4 configured workers the fast-forward runs matched the
  prior 65,273 damage events and 110 health crossings, including their
  ordered digest. They ran at 25.90, 26.37 and 27.24 steps/s with
  mean host CPU utilization of 20.3%, 17.6% and 15.9% respectively.
  This does not isolate the effect of worker count.
* Each new 72-order replay matched 31,119 AI and RNG records. Both
  readback passes and the verification run matched the reference's
  97,127 impacts and 273 health crossings. Their damage SHA-256 was
  `74683906d97d12a4e7090e66cb09389e7dc29fb50990ad7fc669c6a9b1b4e35e`.

The checks do not establish multiplayer safety, full-image equivalence,
every mod, long-duration stability, pause and replay equivalence or every
campaign and queue transition on this build. Production cancellation
was last tested on the prior build. No tested tier has established a
sustained 60 distinct FPS with full simulation speed and the specified
lows. The maximum qualifying workload remains unknown.

## Ordered collision queries for fighters and projectiles

### Work selection

In the archived 72-order fast-forward profile on 4e099b71, 2,460
of 23,796 combat samples were in hierarchy intersection. Of those,
494 landed in the base no-hit function. Both projectile hits and fighter
avoidance use this path. The caller consumes the same hit record in
attachment order. Parallelizing impact callbacks or resolving them from
a prior rendered frame would change the state available to later objects.

The new index tracks which child positions can have an intersection
effect. It does not retain child pointers, poses, masks, visibility,
health, bounds or hit results. It omits only dispatch to the base
no-hit function. Other entries run in ascending attachment order, with
a live rejection test for the exact native mesh table under a clean
hierarchy and an empty ancestor update chain. A dirty pose still runs
the original update, and a dirty bounding box still reaches the original
bounds routine for an eligible mesh. Possible hits use the original mesh
walk including its distance ties. Nonzero query flags, including the
unmarked-model box fallback, retain the ordinary traversal.

The table holds up to 4,096 entries per thread, each with up to 512
positions. Other sizes outside 4–512 take the ordinary path. Construction,
release, erase, indexed append and loader swaps use the existing model
layout. Both native and indexed attachment changes invalidate cached
positions via a generation. Unknown dispatch stays ordered. After such
a call, a changed ray, flag, list or cache entry resumes ordinary
traversal at the next position. Hash collisions cost a rebuild. No worker
reads a live model and no new field enters a save or renderable.

### First failure and controls

The retained fallback is 618071d1 with matching symbols. Verification
stopped after step 233 on 410504bf. The diagnostic rebuild a3588831
reproduced this at the same step, with return value 0xc3bc4800 from the
base no-hit dispatch. Neither the query nor its hit data changed. The
function returned a byte while the C++ caller accumulated 32 bits. The
replacement now accepts both arguments and returns a full zero, which
also preserves the low-byte result. The test build records and symbols
are in build/sim-scale/pkg-20261229T132116Z and pkg-20261229T132238Z.

The CPU test exercised 24,000 ordered masks with mutation, address
reuse, count, allocation and nested cache eviction checks. To reproduce
the live comparison, use the same 72-order fixture. In private background
runs only, EAW_FORK_COLLISION_CHILDREN=0 selects the original traversal,
and verify runs omitted calls at their original positions and checks
the full result and query for changes. The serial control includes the
full-width return fix. The last complete reporting block covered 6,815,744
indexed queries, 1,171,812,443 no-hit calls and 252,458,057 live mesh
rejections without a mismatch. The verification run is excluded from
timing. Every 72-order run below and the verifier matched all 31,119
ordered AI and random-state records. The two pixel runs and verifier
also matched the prior 97,127 damage events and 273 health crossings,
including their ordered digest.

### Timings with the index on and off

The selected build is `aff5414f08e12a5f8aa03727ef9922d92a2a91e6199963d0c2fac5512214080e`.
The two pixel runs came first and the two GPU runs reversed the order.
All used four configured workers. Each row covers 851 successful presents,
850 gaps and one new simulation step per gap. All 851 signatures in each
pixel run were unique. The 0.1% low is one interval per row. The GPU
runs provide presentation timing only. Times are milliseconds.

| Probe and index | FPS | 1% | 0.1% | p50 | p95 | p99 | Worst | Update | Draw | Outside draw | GPU |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Pixels, on | 13.25 | 4.76 | 2.60 | 76.43 | 98.86 | 135.11 | 384.00 | 42.00 | 22.44 | 9.86 | - |
| Pixels, off | 12.60 | 4.60 | 2.60 | 81.43 | 103.04 | 134.31 | 384.50 | 45.85 | 22.46 | 9.85 | - |
| GPU, off | 12.47 | 4.11 | 2.45 | 80.35 | 110.95 | 157.98 | 407.99 | 46.61 | 22.30 | 10.00 | 10.12 |
| GPU, on | 12.98 | 4.32 | 2.52 | 78.06 | 101.71 | 140.09 | 396.97 | 43.30 | 22.47 | 10.09 | 10.26 |

| Probe and index | Main CPU s/s | Process CPU s/s | Host % | Peak private MiB | Over 33.33 ms / 850 updates | Over 16.67 ms / 851 draws | Spawn 126 | Wave 746 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Pixels, on | 0.98 | 1.08 | 18.30 | 4821 | 659 | 652 | 942.32 | 340.28 |
| Pixels, off | 0.98 | 1.08 | 18.40 | 4821 | 723 | 649 | 940.70 | 340.36 |
| GPU, off | 0.98 | 1.09 | 20.40 | 4832 | 710 | 648 | 953.43 | 359.00 |
| GPU, on | 0.98 | 1.08 | 22.00 | 4822 | 672 | 650 | 1042.49 | 348.77 |

Across steps 500–1350, the mean simulation reduction was 8.4% with
readback and 7.1% with GPU timestamps. Cycles per update fell from
176.77 to 161.96 million and from 178.99 to 166.43 million respectively.
757 and 677 of the 851 matched updates improved. The pixel rates describe
changes in the sampled central RGB region only. The two runs had no
identical hashes at corresponding steps. The preceding build's paired
captures also had none. A different rate of render-clock effects can
change these samples. These checks do not establish visual equivalence.

During steps 1100–1250 the mean simulation cost fell from 55.38 to
50.35 ms with pixels and from 56.17 to 50.77 ms with GPU timing. In the
latter pair, the active mode fell from 42.10 to 37.02 ms. Players took
13.90 and 13.58 ms. With indexing enabled 149 of 150 timed updates
still exceeded 33.33 ms. CPU drawing took 25.27 ms, exceeding 16.67 ms
on all 151 draws, with another 10.63 ms inside the render call. Overlapping
GPU timestamps averaged 11.25 ms. The update alone limits throughput to
19.70 steps/s even with perfect overlap. Actual throughput was 11.38
steps/s, 38% of the intended cadence. Splitting the two owners would
still require saving 17.44 ms per update and 19.25 ms per render call
to sustain 30 simulation updates and 60 distinct frames per second.

The hit traversal change did not fix the reinforcement stall. Step 746
was essentially unchanged in the pixel pair. The GPU pair improved there
but slowed at 126 and 777. The GPU run's update p99 also grew from
99.60 to 101.43 ms. This is a repeatable improvement in mean simulation
work with limited effect on the worst frames.

### Compatibility checks on aff5414f

The build record at build/records/20261229T132326Z and the archived
engine and matching symbols at build/sim-scale/pkg-20261229T132326Z
agree with the drop-in. All 4,462 input hashes were unchanged. The
timing and compatibility audits in that archive cover 18 successful
private launches, excluding a separate sampling run. Tests checked Steam
startup, native dispatch, guard and Lua diagnostics and clean shutdown.
No shared profile, save or installation was replaced.

* Stock space recorded 67 hits and two kills in 1,538 frames. Land
  recorded 72 hits in 1,856 frames. The stock campaign wrote a 4,728,357
  byte save, verified its metadata and advanced from 988 to 1021 in a
  fresh process. Revan's Revenge recorded 12 hits and 12 kills over
  3,841 space frames.
* Stock cancellation completed two X-wing orders instead of the control's
  three. Thrawn's Revenge completed fighter, fighter, gunship after
  cancellation and fighter, gunship, fighter, gunship without it. This
  covers those queue actions only.
* At 36 orders, 857 unique central signatures occurred in 1,241 presents.
  The change rate was 20.71/s against 30.00 presentations/s and 20.57
  simulation steps/s. Changed-frame 1% and 0.1% lows were 7.42 and 3.14.
  Median, p95, p99 and worst gaps were 47.58, 71.55, 87.36 and 318.81 ms.
  The prior build's worst gap was shorter at 308.28 ms.
* The 36-order fast-forward runs with 0, 1 and 4 workers reached
  26.80, 26.95 and 26.80 updates/s. All matched the 31,120 ordered
  AI and RNG records, 65,273 impact records and 110 health crossings.
  Their identical damage digest was
  bf0489a552c68701dda6795197a0216cffba366ebf55622d7473d09009b25323.
  Worker count had little effect on this mostly serial workload.

The tests do not cover multiplayer, all mod assets or saves, extended
play, every transition, pause and replay, or a fully independent renderer.
No tested tier has established the requested sustained 60 distinct FPS
at full simulation speed. This build does not change the renderer's
threading defaults or lower detail.

### Normal-speed profile after indexing

A separate normal-speed run with damage tracing sampled the main thread
of the private 72-order process, with the same ordered AI, RNG and
damage results. Stack collection perturbs timing and uses the most recent
sync marker every six samples. These counts identify paths, not durations.
There were 27,672 samples at steps 500–1350, including incomplete stacks.
The earlier hierarchy profile used fast-forward and cannot be compared
as a controlled timing pair.

| Inclusive path | Samples |
| --- | ---: |
| Object update | 10,903 |
| Render loop | 8,125 |
| Particle group update under scene advance | 3,061 |
| Mesh render task | 1,749 |
| Queue hierarchy | 1,664 |
| Reachable target point | 1,643 |
| Hierarchy intersection | 1,155 |
| Prepare particle vertices | 975 |
| Submit particle group | 702 |
| Base no-hit dispatch | 0 |

5,573 samples contained at least one particle symbol, about 20.1%.
The sample includes effect work at multiple stages. Only 454 samples
included the particle integrator batch below the group update. A worker
split restricted to that calculation has limited reach. 3,059 of the
3,061 particle group update samples sit under the elapsed mode update.
That path advances a mutable list of scene members and invokes their
update methods. The later cull, sort, vertex preparation and primitive
submission stages use that state. The CPU renderer therefore needs a
consistent publication point after the scene advance, including camera,
effect inputs and retained resources. An independent device queue alone
would leave the update and list walk in place.

The GPU run with indexing used 0.985 main-thread and 1.082 process CPU
seconds per wall second. Host utilization averaged 22.0%. The individual
logical processor means in OS order were 39.6, 35.5, 56.3, 31.3, 13.0,
12.9, 20.7, 16.1, 9.2, 12.5, 9.9 and 7.6 percent. They include other
processes and thread migration. The main thread is close to saturated.

At steps 745–746, 136 of 198 samples included a spawn symbol, 57 a
model symbol, 34 a box symbol and 31 a texture symbol. At steps 124–127
there were 232 texture samples out of 690. Counts overlap. A resource
preparation experiment needs to distinguish preannounced reinforcements
from immediate Lua spawns. The latter must still return the created
unit synchronously. No Lua call or device creation was moved to a worker.
