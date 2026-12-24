#include "game/modes/land_search.hpp"
#include "game/modes/land_collisions.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/ai/build_task.hpp"
#include "game/ai/execution_path.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ability/laser_defense_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/ability/ability_runtime.hpp"
// Ready-retry group KN. Layouts and store widths come from the assigned disassembly.
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "core/hook.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/region_target.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

namespace {
// LocomotorCommonClass / SurfaceFXBehaviorClass: RTTI at 0x140869ea0 / 0x1408b3428; pointer vector at +0x40.
struct BehaviorStorageKN {
    void* Primary;
    void* RefCount;
    std::uint8_t Unwritten_10[0x8];
    void* Listener;
    std::uint8_t Unwritten_20[0x20];
    game_stl::Vector<void*> Pointers;
};
static_assert(offsetof(BehaviorStorageKN, Primary) == 0x0);
static_assert(offsetof(BehaviorStorageKN, RefCount) == 0x8);
static_assert(offsetof(BehaviorStorageKN, Listener) == 0x18);
static_assert(offsetof(BehaviorStorageKN, Pointers) == 0x40);

// Original name unknown: element has an intrusive membership subobject at +0x40 (0x1406477f0).
struct MembershipTargetKN {
    std::uint8_t Unwritten_0[0x40];
    std::uint8_t Membership;
};
static_assert(offsetof(MembershipTargetKN, Membership) == 0x40);

// Original name unknown: callback context allocated at 0x1406475b0, pointer vector and owner list.
struct MembershipOwnerKN {
    game_stl::Vector<MembershipTargetKN*> Targets;
    void* List;
};
static_assert(offsetof(MembershipOwnerKN, Targets) == 0x0);
static_assert(offsetof(MembershipOwnerKN, List) == 0x18);

// AIBuildTaskClass (RTTI 0x1408b3b90); FiniteStateMachineClass<BuildTaskStates> base and secondary interfaces.
struct BuildTaskKN {
    void* Primary;
    std::uint32_t State;
    std::uint8_t Unwritten_c[0x4];
    void* StateData;
    std::uint8_t Unwritten_18[0x10];
    std::uint8_t Active;
    std::uint8_t Unwritten_29[0x3];
    std::uint32_t StateFlags;
    void* RefCount;
    std::uint32_t References;
    std::uint8_t Unwritten_3c[0x4];
    void* Listener;
    void* ListenerData;
    std::uint8_t Generator[0x18];
    std::uint64_t Zero68;
    std::uint64_t Zero70;
    std::int32_t Index78;
    std::uint8_t Enabled;
    std::uint8_t Unwritten_7d[0x3];
    std::uint64_t Zero80;
    std::uint64_t Zero88;
    std::int32_t Index90;
    std::uint8_t Unwritten_94[0x4];
    std::uint64_t Zero98;
    std::uint64_t ZeroA0;
    std::uint8_t FlagA8;
    std::uint8_t Unwritten_a9[0x7];
    std::uint64_t ZeroB0;
    std::uint64_t ZeroB8;
    std::uint64_t ZeroC0;
    std::uint64_t ZeroC8;
    std::uint8_t FlagD0;
    std::uint8_t Unwritten_d1[0x3];
    std::uint32_t ZeroD4;
    std::uint16_t FlagsD8;
    std::uint8_t FlagDA;
    std::uint8_t Unwritten_db[0x1];
    std::uint32_t ZeroDC;
    float DefaultWeight;
};
static_assert(offsetof(BuildTaskKN, Primary) == 0x0);
static_assert(offsetof(BuildTaskKN, State) == 0x8);
static_assert(offsetof(BuildTaskKN, StateData) == 0x10);
static_assert(offsetof(BuildTaskKN, Active) == 0x28);
static_assert(offsetof(BuildTaskKN, StateFlags) == 0x2c);
static_assert(offsetof(BuildTaskKN, RefCount) == 0x30);
static_assert(offsetof(BuildTaskKN, References) == 0x38);
static_assert(offsetof(BuildTaskKN, Listener) == 0x40);
static_assert(offsetof(BuildTaskKN, ListenerData) == 0x48);
static_assert(offsetof(BuildTaskKN, Generator) == 0x50);
static_assert(offsetof(BuildTaskKN, Zero68) == 0x68);
static_assert(offsetof(BuildTaskKN, Zero70) == 0x70);
static_assert(offsetof(BuildTaskKN, Index78) == 0x78);
static_assert(offsetof(BuildTaskKN, Enabled) == 0x7c);
static_assert(offsetof(BuildTaskKN, Zero80) == 0x80);
static_assert(offsetof(BuildTaskKN, Zero88) == 0x88);
static_assert(offsetof(BuildTaskKN, Index90) == 0x90);
static_assert(offsetof(BuildTaskKN, Zero98) == 0x98);
static_assert(offsetof(BuildTaskKN, ZeroA0) == 0xa0);
static_assert(offsetof(BuildTaskKN, FlagA8) == 0xa8);
static_assert(offsetof(BuildTaskKN, ZeroB0) == 0xb0);
static_assert(offsetof(BuildTaskKN, ZeroB8) == 0xb8);
static_assert(offsetof(BuildTaskKN, ZeroC0) == 0xc0);
static_assert(offsetof(BuildTaskKN, ZeroC8) == 0xc8);
static_assert(offsetof(BuildTaskKN, FlagD0) == 0xd0);
static_assert(offsetof(BuildTaskKN, ZeroD4) == 0xd4);
static_assert(offsetof(BuildTaskKN, FlagsD8) == 0xd8);
static_assert(offsetof(BuildTaskKN, FlagDA) == 0xda);
static_assert(offsetof(BuildTaskKN, ZeroDC) == 0xdc);
static_assert(offsetof(BuildTaskKN, DefaultWeight) == 0xe0);

// Original name unknown: 0x18-byte elements destroyed by 0x14050c680.
struct Record18KN {
    std::uint8_t Storage[0x18];
};
static_assert(offsetof(Record18KN, Storage) == 0x0);

static_assert(sizeof(Record18KN) == 0x18);

// Original name unknown: 16-byte path records, as shown by the destructor's alignment mask.
struct PathRecordKN { std::uint64_t Words[2]; };
static_assert(offsetof(PathRecordKN, Words) == 0);
static_assert(sizeof(PathRecordKN) == 0x10);
struct PathBuffersKN {
    game_stl::Vector<std::uint64_t> Qwords;
    game_stl::Vector<std::uint32_t> Dwords;
};
static_assert(offsetof(PathBuffersKN, Qwords) == 0);
static_assert(offsetof(PathBuffersKN, Dwords) == 0x18);
static_assert(sizeof(PathBuffersKN) == 0x30);


// MSVC unordered-map node, qword key and payload at +0x18, from all four lookup routines.
struct HashNodeKN {
    HashNodeKN* Next;
    HashNodeKN* Previous;
    std::uint64_t Key;
    std::uint64_t Value;
};
static_assert(offsetof(HashNodeKN, Next) == 0x0);
static_assert(offsetof(HashNodeKN, Previous) == 0x8);
static_assert(offsetof(HashNodeKN, Key) == 0x10);
static_assert(offsetof(HashNodeKN, Value) == 0x18);

// MSVC unordered-map bucket range, lowest and highest key nodes.
struct HashBucketKN {
    HashNodeKN* First;
    HashNodeKN* Last;
};
static_assert(offsetof(HashBucketKN, First) == 0x0);
static_assert(offsetof(HashBucketKN, Last) == 0x8);

static_assert(sizeof(HashBucketKN) == 0x10);

// Original name unknown: hash map subobject located by sentinel, bucket vector and mask loads.
struct ByteMapKN {
    std::uint8_t Unwritten_0[0x30];
    HashNodeKN* Sentinel;
    std::uint8_t Unwritten_38[0x8];
    HashBucketKN* Buckets;
    std::uint8_t Unwritten_48[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(ByteMapKN, Sentinel) == 0x30);
static_assert(offsetof(ByteMapKN, Buckets) == 0x40);
static_assert(offsetof(ByteMapKN, Mask) == 0x58);

// Original name unknown: hash map subobject located by sentinel, bucket vector and mask loads.
struct PresenceMapKN {
    std::uint8_t Unwritten_0[0x58];
    HashNodeKN* Sentinel;
    std::uint8_t Unwritten_60[0x8];
    HashBucketKN* Buckets;
    std::uint8_t Unwritten_70[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(PresenceMapKN, Sentinel) == 0x58);
static_assert(offsetof(PresenceMapKN, Buckets) == 0x68);
static_assert(offsetof(PresenceMapKN, Mask) == 0x80);

// Original name unknown: hash map subobject located by sentinel, bucket vector and mask loads.
struct VectorMapKN {
    std::uint8_t Unwritten_0[0x48];
    HashNodeKN* Sentinel;
    std::uint8_t Unwritten_50[0x8];
    HashBucketKN* Buckets;
    std::uint8_t Unwritten_60[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(VectorMapKN, Sentinel) == 0x48);
static_assert(offsetof(VectorMapKN, Buckets) == 0x58);
static_assert(offsetof(VectorMapKN, Mask) == 0x70);

// Original name unknown: hash map subobject located by sentinel, bucket vector and mask loads.
struct NestedMapKN {
    std::uint8_t Unwritten_0[0x8];
    HashNodeKN* Sentinel;
    std::uint8_t Unwritten_10[0x8];
    HashBucketKN* Buckets;
    std::uint8_t Unwritten_20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(NestedMapKN, Sentinel) == 0x8);
static_assert(offsetof(NestedMapKN, Buckets) == 0x18);
static_assert(offsetof(NestedMapKN, Mask) == 0x30);

// DynamicLandPathFinderClass, RTTI 0x1408b5050. Zero fields preserve the explicit stores and gaps of 0x140673b10.
struct LandPathFinderKN {
    void* Primary;
    std::uint64_t Zero8;
    std::uint64_t Zero10;
    std::uint64_t Zero18;
    std::uint64_t Zero20;
    std::uint64_t Zero28;
    std::uint64_t Zero30;
    std::uint32_t Zero38;
    std::uint8_t Unwritten_3c[0x4];
    std::uint64_t Zero40;
    std::uint64_t Zero48;
    std::uint64_t Zero50;
    std::uint32_t Zero58;
    std::uint8_t Unwritten_5c[0x4];
    std::uint64_t Zero60;
    std::uint64_t Zero68;
    std::uint64_t Zero70;
    std::uint32_t Zero78;
    std::uint8_t Unwritten_7c[0x4];
    std::uint64_t Zero80;
    std::uint64_t Zero88;
    std::uint64_t Zero90;
    std::uint64_t Zero98;
    std::uint64_t ZeroA0;
    std::uint64_t ZeroA8;
    std::uint64_t ZeroB0;
    std::uint64_t ZeroB8;
    std::uint64_t ZeroC0;
    std::uint64_t ZeroC8;
    std::uint64_t ZeroD0;
    std::uint8_t DefaultRecord[0x48];
    std::uint64_t Zero120;
    std::uint64_t Zero128;
    std::uint64_t Zero130;
    std::uint64_t Zero138;
    std::uint32_t Zero140;
    std::uint8_t Unwritten_144[0x4];
    std::uint64_t Zero148;
    std::uint64_t Zero150;
    std::uint64_t Zero158;
    std::uint64_t Zero160;
    std::uint64_t Zero168;
    std::uint64_t Zero170;
    std::uint64_t Zero178;
    std::uint64_t Zero180;
    std::uint64_t Zero188;
    std::uint32_t InvalidCell;
    std::uint8_t Enabled;
};
static_assert(offsetof(LandPathFinderKN, Primary) == 0x0);
static_assert(offsetof(LandPathFinderKN, Zero8) == 0x8);
static_assert(offsetof(LandPathFinderKN, Zero10) == 0x10);
static_assert(offsetof(LandPathFinderKN, Zero18) == 0x18);
static_assert(offsetof(LandPathFinderKN, Zero20) == 0x20);
static_assert(offsetof(LandPathFinderKN, Zero28) == 0x28);
static_assert(offsetof(LandPathFinderKN, Zero30) == 0x30);
static_assert(offsetof(LandPathFinderKN, Zero38) == 0x38);
static_assert(offsetof(LandPathFinderKN, Zero40) == 0x40);
static_assert(offsetof(LandPathFinderKN, Zero48) == 0x48);
static_assert(offsetof(LandPathFinderKN, Zero50) == 0x50);
static_assert(offsetof(LandPathFinderKN, Zero58) == 0x58);
static_assert(offsetof(LandPathFinderKN, Zero60) == 0x60);
static_assert(offsetof(LandPathFinderKN, Zero68) == 0x68);
static_assert(offsetof(LandPathFinderKN, Zero70) == 0x70);
static_assert(offsetof(LandPathFinderKN, Zero78) == 0x78);
static_assert(offsetof(LandPathFinderKN, Zero80) == 0x80);
static_assert(offsetof(LandPathFinderKN, Zero88) == 0x88);
static_assert(offsetof(LandPathFinderKN, Zero90) == 0x90);
static_assert(offsetof(LandPathFinderKN, Zero98) == 0x98);
static_assert(offsetof(LandPathFinderKN, ZeroA0) == 0xa0);
static_assert(offsetof(LandPathFinderKN, ZeroA8) == 0xa8);
static_assert(offsetof(LandPathFinderKN, ZeroB0) == 0xb0);
static_assert(offsetof(LandPathFinderKN, ZeroB8) == 0xb8);
static_assert(offsetof(LandPathFinderKN, ZeroC0) == 0xc0);
static_assert(offsetof(LandPathFinderKN, ZeroC8) == 0xc8);
static_assert(offsetof(LandPathFinderKN, ZeroD0) == 0xd0);
static_assert(offsetof(LandPathFinderKN, DefaultRecord) == 0xd8);
static_assert(offsetof(LandPathFinderKN, Zero120) == 0x120);
static_assert(offsetof(LandPathFinderKN, Zero128) == 0x128);
static_assert(offsetof(LandPathFinderKN, Zero130) == 0x130);
static_assert(offsetof(LandPathFinderKN, Zero138) == 0x138);
static_assert(offsetof(LandPathFinderKN, Zero140) == 0x140);
static_assert(offsetof(LandPathFinderKN, Zero148) == 0x148);
static_assert(offsetof(LandPathFinderKN, Zero150) == 0x150);
static_assert(offsetof(LandPathFinderKN, Zero158) == 0x158);
static_assert(offsetof(LandPathFinderKN, Zero160) == 0x160);
static_assert(offsetof(LandPathFinderKN, Zero168) == 0x168);
static_assert(offsetof(LandPathFinderKN, Zero170) == 0x170);
static_assert(offsetof(LandPathFinderKN, Zero178) == 0x178);
static_assert(offsetof(LandPathFinderKN, Zero180) == 0x180);
static_assert(offsetof(LandPathFinderKN, Zero188) == 0x188);
static_assert(offsetof(LandPathFinderKN, InvalidCell) == 0x190);
static_assert(offsetof(LandPathFinderKN, Enabled) == 0x194);

// Original name unknown: two signed cell coordinates passed to 0x14067cd80.
struct CellKN {
    std::int32_t X;
    std::int32_t Y;
};
static_assert(offsetof(CellKN, X) == 0x0);
static_assert(offsetof(CellKN, Y) == 0x4);

// Current path-grid bounds in writable globals 0x140b3a190..19c.
struct BoundsKN {
    std::int32_t X;
    std::int32_t Y;
    std::int32_t Width;
    std::int32_t Height;
};
static_assert(offsetof(BoundsKN, X) == 0x0);
static_assert(offsetof(BoundsKN, Y) == 0x4);
static_assert(offsetof(BoundsKN, Width) == 0x8);
static_assert(offsetof(BoundsKN, Height) == 0xc);

// MSVC thread-local initialization epoch, accessed through GS:[0x58] and the executable TLS index.
struct ThreadStateKN {
    std::uint8_t Unwritten_0[0xd4];
    std::int32_t InitEpoch;
};
static_assert(offsetof(ThreadStateKN, InitEpoch) == 0xd4);

// MovingVsMovingCollisionClass, RTTI 0x1408b5090, 0xc0-byte allocation.
struct MovingCollisionKN {
    void* Primary;
    std::uint8_t Unwritten_8[0x8];
    void* Listener;
    std::uint8_t Unwritten_18[0x60];
    std::uint32_t Zero78;
    std::uint32_t Invalid7C;
    std::uint64_t Invalid80;
    std::uint64_t Zero88;
    std::uint64_t Zero90;
    std::uint64_t Zero98;
    std::uint64_t ZeroA0;
    std::uint32_t ZeroA8;
    std::uint32_t InvalidAC;
    std::uint64_t Limit;
    std::uint32_t ZeroB8;
    std::uint16_t FlagsBC;
    std::uint8_t FlagBE;
};
static_assert(offsetof(MovingCollisionKN, Primary) == 0x0);
static_assert(offsetof(MovingCollisionKN, Listener) == 0x10);
static_assert(offsetof(MovingCollisionKN, Zero78) == 0x78);
static_assert(offsetof(MovingCollisionKN, Invalid7C) == 0x7c);
static_assert(offsetof(MovingCollisionKN, Invalid80) == 0x80);
static_assert(offsetof(MovingCollisionKN, Zero88) == 0x88);
static_assert(offsetof(MovingCollisionKN, Zero90) == 0x90);
static_assert(offsetof(MovingCollisionKN, Zero98) == 0x98);
static_assert(offsetof(MovingCollisionKN, ZeroA0) == 0xa0);
static_assert(offsetof(MovingCollisionKN, ZeroA8) == 0xa8);
static_assert(offsetof(MovingCollisionKN, InvalidAC) == 0xac);
static_assert(offsetof(MovingCollisionKN, Limit) == 0xb0);
static_assert(offsetof(MovingCollisionKN, ZeroB8) == 0xb8);
static_assert(offsetof(MovingCollisionKN, FlagsBC) == 0xbc);
static_assert(offsetof(MovingCollisionKN, FlagBE) == 0xbe);

// AIExecutionPathFinderClass, RTTI 0x1408b6ca8; two scratch buffers and an unordered map.
struct ExecutionPathKN {
    void* Primary;
    game_stl::Vector<PathRecordKN> Records;
    std::uint64_t Count;
    void* ScratchA;
    void* ScratchB;
    PathBuffersKN Buffers;
    std::uint8_t HashFlag;
    std::uint8_t Unwritten_69[0x3];
    float MaximumLoad;
    HashNodeKN* Sentinel;
    std::uint64_t HashSize;
    game_stl::Vector<HashNodeKN*> BucketNodes;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
static_assert(offsetof(ExecutionPathKN, Primary) == 0x0);
static_assert(offsetof(ExecutionPathKN, Records) == 0x8);
static_assert(offsetof(ExecutionPathKN, Count) == 0x20);
static_assert(offsetof(ExecutionPathKN, ScratchA) == 0x28);
static_assert(offsetof(ExecutionPathKN, ScratchB) == 0x30);
static_assert(offsetof(ExecutionPathKN, Buffers) == 0x38);
static_assert(offsetof(ExecutionPathKN, HashFlag) == 0x68);
static_assert(offsetof(ExecutionPathKN, MaximumLoad) == 0x6c);
static_assert(offsetof(ExecutionPathKN, Sentinel) == 0x70);
static_assert(offsetof(ExecutionPathKN, HashSize) == 0x78);
static_assert(offsetof(ExecutionPathKN, BucketNodes) == 0x80);
static_assert(offsetof(ExecutionPathKN, Mask) == 0x98);
static_assert(offsetof(ExecutionPathKN, BucketCount) == 0xa0);

// SpaceShipPerceptualEvaluatorClass, RTTI 0x1408c09f0; zero qword members at +0xb8..1e8.
struct SpaceEvaluatorKN {
    void* Primary;
    std::uint8_t Unwritten_8[0x10];
    void* RefCount;
    std::uint8_t Unwritten_20[0x68];
    void* Listener;
    std::uint8_t Unwritten_90[0x28];
    std::uint64_t ZeroMembers[39];
};
static_assert(offsetof(SpaceEvaluatorKN, Primary) == 0x0);
static_assert(offsetof(SpaceEvaluatorKN, RefCount) == 0x18);
static_assert(offsetof(SpaceEvaluatorKN, Listener) == 0x88);
static_assert(offsetof(SpaceEvaluatorKN, ZeroMembers) == 0xb8);

// Original name unknown: 0x40-byte linked-list node with object-key record at +0x20.
struct KeyNodeKN {
    KeyNodeKN* Next;
    KeyNodeKN* Previous;
    std::uint8_t Unwritten_10[0x10];
    std::uint8_t Key[0x20];
};
static_assert(offsetof(KeyNodeKN, Next) == 0x0);
static_assert(offsetof(KeyNodeKN, Previous) == 0x8);
static_assert(offsetof(KeyNodeKN, Key) == 0x20);

static_assert(sizeof(KeyNodeKN) == 0x40);

// Original name unknown: object-key list head and size loaded at +0x270 and +0x278.
struct KeyListOwnerKN {
    std::uint8_t Unwritten_0[0x270];
    KeyNodeKN* Head;
    std::uint64_t Size;
};
static_assert(offsetof(KeyListOwnerKN, Head) == 0x270);
static_assert(offsetof(KeyListOwnerKN, Size) == 0x278);

// LaserDefenseAbilityClass, RTTI 0x1408cc410. The qword store at +0x1dc sets Mode and Zero1E0.
struct LaserDefenseKN {
    void* Primary;
    void* RefCount;
    std::uint8_t Unwritten_10[0x168];
    std::uint32_t Zero178;
    float Color[4];
    std::uint8_t Unwritten_18c[0x4];
    void* StringVectorVTable;
    std::uint64_t Zero198;
    std::uint64_t Zero1A0;
    std::uint64_t Zero1A8;
    std::uint64_t Zero1B0;
    std::uint64_t Zero1B8;
    std::uint64_t Zero1C0;
    std::uint64_t Zero1C8;
    std::uint64_t Zero1D0;
    std::uint32_t Zero1D8;
    std::uint32_t Mode;
    std::uint32_t Zero1E0;
    std::uint32_t Zero1E4;
    game_stl::String FirstName;
    game_stl::String SecondName;
    std::uint32_t Zero228;
    std::uint8_t Unwritten_22c[0x4];
    SFXEventReferenceClass Sound;
};
static_assert(offsetof(LaserDefenseKN, Primary) == 0x0);
static_assert(offsetof(LaserDefenseKN, RefCount) == 0x8);
static_assert(offsetof(LaserDefenseKN, Zero178) == 0x178);
static_assert(offsetof(LaserDefenseKN, Color) == 0x17c);
static_assert(offsetof(LaserDefenseKN, StringVectorVTable) == 0x190);
static_assert(offsetof(LaserDefenseKN, Zero198) == 0x198);
static_assert(offsetof(LaserDefenseKN, Zero1A0) == 0x1a0);
static_assert(offsetof(LaserDefenseKN, Zero1A8) == 0x1a8);
static_assert(offsetof(LaserDefenseKN, Zero1B0) == 0x1b0);
static_assert(offsetof(LaserDefenseKN, Zero1B8) == 0x1b8);
static_assert(offsetof(LaserDefenseKN, Zero1C0) == 0x1c0);
static_assert(offsetof(LaserDefenseKN, Zero1C8) == 0x1c8);
static_assert(offsetof(LaserDefenseKN, Zero1D0) == 0x1d0);
static_assert(offsetof(LaserDefenseKN, Zero1D8) == 0x1d8);
static_assert(offsetof(LaserDefenseKN, Mode) == 0x1dc);
static_assert(offsetof(LaserDefenseKN, Zero1E0) == 0x1e0);
static_assert(offsetof(LaserDefenseKN, Zero1E4) == 0x1e4);
static_assert(offsetof(LaserDefenseKN, FirstName) == 0x1e8);
static_assert(offsetof(LaserDefenseKN, SecondName) == 0x208);
static_assert(offsetof(LaserDefenseKN, Zero228) == 0x228);
static_assert(offsetof(LaserDefenseKN, Sound) == 0x230);

// DrainLifeAbilityClass, RTTI 0x1408cd0b0; base ability flags and three SSO strings.
struct DrainLifeKN {
    void* Primary;
    void* RefCount;
    std::uint8_t Unwritten_10[0x2c];
    std::uint32_t Type;
    std::uint16_t Flags;
    std::uint8_t Unwritten_42[0x136];
    std::uint64_t Zero178;
    std::uint32_t Zero180;
    std::uint8_t Unwritten_184[0x4];
    game_stl::String Effect;
    game_stl::String HandBone;
    game_stl::String PelvisBone;
    std::uint32_t Zero1E8;
    std::int32_t Index;
    std::uint8_t Enabled;
};
static_assert(offsetof(DrainLifeKN, Primary) == 0x0);
static_assert(offsetof(DrainLifeKN, RefCount) == 0x8);
static_assert(offsetof(DrainLifeKN, Type) == 0x3c);
static_assert(offsetof(DrainLifeKN, Flags) == 0x40);
static_assert(offsetof(DrainLifeKN, Zero178) == 0x178);
static_assert(offsetof(DrainLifeKN, Zero180) == 0x180);
static_assert(offsetof(DrainLifeKN, Effect) == 0x188);
static_assert(offsetof(DrainLifeKN, HandBone) == 0x1a8);
static_assert(offsetof(DrainLifeKN, PelvisBone) == 0x1c8);
static_assert(offsetof(DrainLifeKN, Zero1E8) == 0x1e8);
static_assert(offsetof(DrainLifeKN, Index) == 0x1ec);
static_assert(offsetof(DrainLifeKN, Enabled) == 0x1f0);

// TacticalRegionAITargetLocationClass, primary vtable 0x1408ce548, 0x38-byte allocation.
struct RegionTargetKN {
    void* Primary;
    std::uint32_t References;
    std::uint8_t Unwritten_c[0x4];
    void* Owner;
    std::int32_t Region;
    std::uint32_t Position[3];
    void* Zero28;
    void* Zero30;
};
static_assert(offsetof(RegionTargetKN, Primary) == 0x0);
static_assert(offsetof(RegionTargetKN, References) == 0x8);
static_assert(offsetof(RegionTargetKN, Owner) == 0x10);
static_assert(offsetof(RegionTargetKN, Region) == 0x18);
static_assert(offsetof(RegionTargetKN, Position) == 0x1c);
static_assert(offsetof(RegionTargetKN, Zero28) == 0x28);
static_assert(offsetof(RegionTargetKN, Zero30) == 0x30);

// The original hash uses 32-bit wrapping arithmetic followed by signed extension.
std::uint64_t Bucket_Hash_KN(std::uint64_t key) {
    const std::uint32_t seed = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefU) & 0x7fffffffU;
    std::uint32_t hash = (seed % 0x1f31dU) * 0x41a7U - (seed / 0x1f31dU) * 0xb14U;
    if (static_cast<std::int32_t>(hash) < 0) hash += 0x7fffffffU;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)));
}

HashNodeKN* Find_Qword_KN(HashNodeKN* sentinel, HashBucketKN* buckets, std::uint64_t mask,
                           std::uint64_t key) {
    const auto& bucket = buckets[Bucket_Hash_KN(key) & mask];
    auto* node = bucket.Last;
    if (node == sentinel) return sentinel;
    while (key < node->Key) {
        if (node == bucket.First) return sentinel;
        node = node->Previous;
    }
    if (node->Key < key) return sentinel;
    return node == nullptr ? sentinel : node;
}

std::int32_t Add_Cell_KN(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
} // namespace

namespace leaf {
void* Delete_Locomotor_Common_KN(void* object, std::uint32_t flags) {
    auto* self = static_cast<BehaviorStorageKN*>(object);
    if (self->Pointers.First) game_stl::Free_Storage(&self->Pointers);
    behaviors::Install_Locomotor_Dispatch(object,behaviors::LocomotorKind::Common);
    static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if (flags & 1) game_stl::Game_Delete(object, 0x58);
    return object;
}
REIMPL_REPLACE(0x14062f680, leaf::Delete_Locomotor_Common_KN);

void* Delete_Surface_FX_KN(void* object, std::uint32_t flags) {
    auto* self = static_cast<BehaviorStorageKN*>(object);
    reimpl::use_original_vtable(&self->Primary, 0x1408b3428);
    reimpl::use_original_vtable(&self->RefCount, 0x1408b3500);
    reimpl::use_original_vtable(&self->Listener, 0x1408b3528);
    if (self->Pointers.First) game_stl::Free_Storage(&self->Pointers);
    static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if (flags & 1) game_stl::Game_Delete(object, 0x60);
    return object;
}
REIMPL_REPLACE(0x140644e90, leaf::Delete_Surface_FX_KN);

// Cleanup callback installed by 0x1406475b0. Reload the vector bounds after each insertion.
void Delete_Membership_Context_KN(void* object) {
    auto* self = static_cast<MembershipOwnerKN*>(object);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->Targets.Last - self->Targets.First); ++i) {
        if (auto* target = self->Targets.First[i])
            Prepend_Intrusive_Membership_BS(self->List, &target->Membership, 1);
    }
    if (self->Targets.First) game_stl::Free_Storage(&self->Targets);
    game_stl::Game_Delete(self, 0x20);
}
REIMPL_REPLACE(0x1406477f0, leaf::Delete_Membership_Context_KN);

void* Construct_AI_Build_Task_KN(void* object) {
    auto* self = static_cast<BuildTaskKN*>(object);
    self->StateData = nullptr;
    self->State = 0; self->Active = 0; self->StateFlags = 0; self->References = 0;
    self->ListenerData = nullptr;
    game::Construct_Signal_Generator(self->Generator);
    self->Zero68 = 0; self->Zero70 = 0; self->Zero80 = 0; self->Zero88 = 0;
    self->Zero98 = 0; self->ZeroA0 = 0; self->FlagA8 = 0;
    self->Index78 = -1; self->Enabled = 1; self->Index90 = -1;
    self->ZeroB0 = 0; self->ZeroB8 = 0; self->ZeroC0 = 0; self->ZeroC8 = 0;
    self->FlagD0 = 0; self->ZeroD4 = 0; self->FlagsD8 = 0; self->FlagDA = 0;
    self->ZeroDC = 0; self->DefaultWeight = -1.0f;
    engine::ai::Install_Build_Task_Tables(self);
    return object;
}
REIMPL_REPLACE(0x1406478c0, leaf::Construct_AI_Build_Task_KN);

// Original name unknown: vector storage replacement; RAX is the capacity count's 3x product.
std::uint64_t Reset_Record18_Vector_KN(void* object, void* buffer, std::uint64_t count, std::uint64_t capacity) {
    auto* self = static_cast<game_stl::Vector<Record18KN>*>(object);
    if (self->First) {
        Destroy_Span18_Range_Entry(self->First, self->Last);
        game_stl::Deallocate_Bytes(self->First, static_cast<std::uint64_t>(self->End - self->First) * 0x18);
    }
    self->First = static_cast<Record18KN*>(buffer);
    self->Last = self->First + count;
    self->End = self->First + capacity;
    return capacity * 3;
}
REIMPL_REPLACE(0x1406597f0, leaf::Reset_Record18_Vector_KN);

// Success zero-extends the stored byte; absence clears only AL of the last node pointer.
std::uint64_t Find_Byte_KN(void* object, std::uint64_t key) {
    auto* self = static_cast<ByteMapKN*>(object);
    const auto& bucket = self->Buckets[Bucket_Hash_KN(key) & self->Mask];
    auto* node = bucket.Last;
    if (node != self->Sentinel) {
        while (key < node->Key) {
            if (node == bucket.First) return reinterpret_cast<std::uintptr_t>(node) & ~std::uint64_t{0xff};
            node = node->Previous;
        }
        if (node->Key >= key) {
            if (!node) node = self->Sentinel;
            if (node != self->Sentinel) return *reinterpret_cast<const std::uint8_t*>(&node->Value);
        }
    }
    return reinterpret_cast<std::uintptr_t>(node) & ~std::uint64_t{0xff};
}
REIMPL_REPLACE(0x140671c90, leaf::Find_Byte_KN);

void* Construct_Land_Path_Finder_KN(void* object) {
    auto* self = static_cast<LandPathFinderKN*>(object);
    engine::modes::Install_Dynamic_Land_Pathfinder_Table(&self->Primary);
    self->Zero8 = 0;
    self->Zero10 = 0;
    self->Zero18 = 0;
    self->Zero20 = 0;
    self->Zero28 = 0;
    self->Zero30 = 0;
    self->Zero38 = 0;
    self->Zero40 = 0;
    self->Zero48 = 0;
    self->Zero50 = 0;
    self->Zero58 = 0;
    self->Zero60 = 0;
    self->Zero68 = 0;
    self->Zero70 = 0;
    self->Zero78 = 0;
    self->Zero80 = 0;
    self->Zero88 = 0;
    self->Zero90 = 0;
    self->Zero98 = 0;
    self->ZeroA0 = 0;
    self->ZeroA8 = 0;
    self->ZeroB0 = 0;
    self->ZeroB8 = 0;
    self->ZeroC0 = 0;
    self->ZeroC8 = 0;
    self->ZeroD0 = 0;
    Init_Default_Record(self->DefaultRecord);
    self->Zero120 = 0;
    self->Zero128 = 0;
    self->Zero130 = 0;
    self->Zero138 = 0;
    self->Zero140 = 0;
    self->Zero148 = 0;
    self->Zero150 = 0;
    self->Zero158 = 0;
    self->Zero160 = 0;
    self->Zero168 = 0;
    self->Zero170 = 0;
    self->Zero178 = 0;
    self->Zero180 = 0;
    self->Zero188 = 0;
    self->InvalidCell = 0x3fffff; self->Enabled = 1;
    return object;
}
REIMPL_REPLACE(0x140673b10, leaf::Construct_Land_Path_Finder_KN);

std::uint32_t Blocked_Neighbor_Mask_KN(const std::int32_t* origin) {
    // Row-major neighbors, skipping the origin. Each index is a mask bit.
    constexpr CellKN offsets[]{{-1,-1},{0,-1},{1,-1},{-1,0},{1,0},{-1,1},{0,1},{1,1}};
    std::uint32_t result = 0, bit = 1;
    const auto* bounds = reinterpret_cast<BoundsKN*>(engine::pathfinding::Search().Bounds);
    for (std::uint32_t i = 0; i != 8; ++i) {
        std::int32_t cell[2] = {Add_Cell_KN(offsets[i].X, origin[0]), Add_Cell_KN(offsets[i].Y, origin[1])};
        if (cell[0] < bounds->X || cell[0] >= Add_Cell_KN(bounds->X, bounds->Width) ||
            cell[1] < bounds->Y || cell[1] >= Add_Cell_KN(bounds->Y, bounds->Height) ||
            !Current_Path_Cell_Is_Passable_CP(cell)) result |= bit;
        bit = (bit << 1) | (bit >> 31);
    }
    return result;
}
REIMPL_REPLACE(0x14067a2d0, leaf::Blocked_Neighbor_Mask_KN);

void* Create_Moving_Collision_KN(void* first, void* second, std::int32_t value) {
    auto* self = static_cast<MovingCollisionKN*>(game_stl::Game_New(0xc0));
    if (self) {
        Construct_Collision_Listener_Object(self, value);
        self->Invalid7C = 0x3fffff;
        engine::modes::Install_Collision_Tables(self,engine::modes::Collision_Kind::Moving_Pair);
        self->Invalid80 = 0x3fffff;
        self->InvalidAC = 0x3fffff; self->Zero78 = 0;
        self->Zero88 = 0; self->Zero90 = 0; self->Zero98 = 0; self->ZeroA0 = 0;
        self->ZeroA8 = 0; self->ZeroB8 = 0; self->FlagsBC = 0; self->FlagBE = 0;
        self->Limit = 0x1e;
        Signal_Add_Item_And_Connect(self, first);
        Signal_Add_Item_And_Connect(self, second);
    }
    return self;
}
REIMPL_REPLACE(0x140680420, leaf::Create_Moving_Collision_KN);

void* Construct_Execution_Path_Finder_KN(void* object) {
    auto* self = static_cast<ExecutionPathKN*>(object);
    engine::ai::Install_Execution_Path_Base_Table(object);
    self->Records = {}; self->Count = 0; self->ScratchA = nullptr; self->ScratchB = nullptr;
    // All six buffer pointers are zeroed; no bytes in the gap +0x69..6b are written.
    self->Buffers.Qwords = {}; self->Buffers.Dwords = {};
    self->HashFlag = 0; self->MaximumLoad = 0.0f; self->Sentinel = nullptr; self->HashSize = 0;
    auto* sentinel = static_cast<HashNodeKN*>(game_stl::Game_New(0x20));
    sentinel->Next = sentinel; sentinel->Previous = sentinel; self->Sentinel = sentinel;
    self->BucketNodes = {}; self->Mask = 7; self->BucketCount = 8; self->MaximumLoad = 1.0f;
    self->BucketNodes.First = static_cast<HashNodeKN**>(game_stl::Game_New(0x80));
    self->BucketNodes.Last = self->BucketNodes.First + 16;
    self->BucketNodes.End = self->BucketNodes.Last;
    for (auto** node = self->BucketNodes.First; node != self->BucketNodes.Last; ++node) *node = sentinel;
    return object;
}
REIMPL_REPLACE(0x140690bf0, leaf::Construct_Execution_Path_Finder_KN);

void Destroy_Execution_Path_Finder_KN(void* object) {
    auto* self = static_cast<ExecutionPathKN*>(object);
    engine::ai::Install_Execution_Path_Base_Table(object);
    self->Records.Last = self->Records.First; self->Count = 0;
    game_stl::Game_Delete(self->ScratchB, 4); self->ScratchB = nullptr;
    game_stl::Game_Delete(self->ScratchA, 4); self->ScratchA = nullptr;
    statics::Destroy_Hash_Map_Trivial<0x20>(&self->HashFlag);
    Tidy_Two_Byte_Vectors_Masked_KN_Entry(&self->Buffers);
    if (self->Records.First) {
        const auto bytes = (reinterpret_cast<std::uintptr_t>(self->Records.End) -
                            reinterpret_cast<std::uintptr_t>(self->Records.First)) & ~std::uint64_t{0xf};
        game_stl::Deallocate_Bytes(self->Records.First, bytes);
        self->Records = {};
    }
}
REIMPL_REPLACE(0x140690d90, leaf::Destroy_Execution_Path_Finder_KN);

bool Contains_Qword_KN(void* object, std::uint64_t key) {
    auto* self = static_cast<PresenceMapKN*>(object);
    return Find_Qword_KN(self->Sentinel, self->Buckets, self->Mask, key) != self->Sentinel;
}
REIMPL_REPLACE(0x1406b83c0, leaf::Contains_Qword_KN);

// Three iterator arguments point one dword past each element being compared.
void Sort_Three_Goal_Keys_KN(std::uint32_t* first_end, std::uint32_t* middle_end,
                              std::uint32_t* last_end, void* weights) {
    auto* first = first_end - 1;
    auto* middle = middle_end - 1;
    auto* last = last_end - 1;
    const auto first_key = *first;
    const float middle_weight = Query_Goal_Record_Weight_CX(weights, *middle);
    const float first_weight = Query_Goal_Record_Weight_CX(weights, first_key);
    if (first_weight > middle_weight) {
        const auto key = *middle; *middle = *first; *first = key;
    }
    const auto middle_key = *middle;
    const float last_weight = Query_Goal_Record_Weight_CX(weights, *last);
    const float current_middle_weight = Query_Goal_Record_Weight_CX(weights, middle_key);
    if (current_middle_weight > last_weight) {
        const auto key = *last; *last = *middle; *middle = key;
        const auto current_first = *first;
        const float new_middle_weight = Query_Goal_Record_Weight_CX(weights, key);
        const float new_first_weight = Query_Goal_Record_Weight_CX(weights, current_first);
        if (new_first_weight > new_middle_weight) {
            const auto swap = *middle; *middle = *first; *first = swap;
        }
    }
}
REIMPL_REPLACE(0x1406c7190, leaf::Sort_Three_Goal_Keys_KN);

void* Construct_Space_Ship_Evaluator_KN(void* object, void* owner, std::uint64_t third, std::uint64_t fourth) {
    engine::ai::Construct_Tactical_Unit_Evaluator(object,owner,third,fourth);
    auto* self = static_cast<SpaceEvaluatorKN*>(object);
    engine::ai::Install_Space_Ship_Evaluator_Tables(self);
    for (auto& member : self->ZeroMembers) member = 0;
    return object;
}
REIMPL_REPLACE(0x1406d1d70, leaf::Construct_Space_Ship_Evaluator_KN);

bool Remove_Matching_Object_Keys_KN(void* holder, void* object, void* list_owner) {
    if (!object || !list_owner) return false;
    alignas(8) std::uint8_t temporary[0x20];
    void* key = Init_Object_Key_From_Name(holder, temporary, object, 0);
    auto* self = static_cast<KeyListOwnerKN*>(list_owner);
    std::int32_t removed = 0;
    for (auto* node = self->Head->Next; node != self->Head;) {
        const bool equal = leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(node->Key),
                                                   static_cast<const leaf_h::RecordKey*>(key));
        auto* next = node->Next;
        if (equal) {
            node->Previous->Next = next;
            node->Next->Previous = node->Previous;
            --self->Size;
            Clear_Object_Key_Record(node->Key);
            game_stl::Game_Delete(node, 0x40);
            removed = static_cast<std::int32_t>(static_cast<std::uint32_t>(removed) + 1);
        }
        node = next;
    }
    Clear_Object_Key_Record(temporary);
    return removed > 0;
}
REIMPL_REPLACE(0x14070c180, leaf::Remove_Matching_Object_Keys_KN);

void* Construct_Laser_Defense_KN(void* object) {
    game::Construct_Special_Ability(object);
    auto* self = static_cast<LaserDefenseKN*>(object);
    engine::abilities::Install_Laser_Defense_Table(self);
    self->Zero178 = 0;
    ::Float4_Set_One(self->Color);
    self->Zero198 = 0;
    engine::modes::Install_Vector_Table(&self->StringVectorVTable,engine::modes::Vector_Kind::Strings);
    self->Zero1A0 = 0;
    self->Zero1A8 = 0;
    self->Zero1B0 = 0;
    self->Zero1B8 = 0;
    self->Zero1C0 = 0;
    self->Zero1C8 = 0;
    self->Zero1D0 = 0;
    self->Zero1D8 = 0;
    self->Mode = 5; self->Zero1E0 = 0; self->Zero1E4 = 0;
    // The original clears the first qword of each SSO buffer, not just its first byte.
    self->FirstName.Pointer = nullptr; self->FirstName.Size = 0; self->FirstName.Capacity = 15;
    self->SecondName.Pointer = nullptr; self->SecondName.Size = 0; self->SecondName.Capacity = 15;
    self->Zero228 = 0;
    try {new (&self->Sound) SFXEventReferenceClass;}
    catch(...) {game_stl::Tidy(&self->SecondName);game_stl::Tidy(&self->FirstName);String_DynamicVector_Destroy_Body(&self->StringVectorVTable);game::Destroy_Special_Ability(object);throw;}
    return object;
}
REIMPL_REPLACE(0x140715eb0, leaf::Construct_Laser_Defense_KN);

void* Construct_Drain_Life_KN(void* object) {
    game::Construct_Special_Ability(object);
    auto* self = static_cast<DrainLifeKN*>(object);
    engine::abilities::Install_Drain_Table(object);
    self->Zero178 = 0;
    self->Zero180 = 0; self->Effect.Pointer = nullptr;
    self->Effect.Capacity = 15; self->Effect.Size = 15;
    std::memmove(self->Effect.Buffer, "Force_Lightning", 15);
    self->Effect.Buffer[15] = 0;
    self->HandBone.Capacity = 15; self->HandBone.Size = 8;
    const std::uint64_t hand = 0x4c5f444e41485f42ULL;
    std::memcpy(self->HandBone.Buffer, &hand, 8); self->HandBone.Buffer[8] = 0;
    self->PelvisBone.Capacity = 15; self->PelvisBone.Size = 8;
    const std::uint64_t pelvis = 0x5349564c45505f42ULL;
    std::memcpy(self->PelvisBone.Buffer, &pelvis, 8); self->PelvisBone.Buffer[8] = 0;
    self->Zero1E8 = 0; self->Index = -1; self->Enabled = 1; self->Flags = 1; self->Type = 9;
    return object;
}
REIMPL_REPLACE(0x14071aac0, leaf::Construct_Drain_Life_KN);

std::uint64_t Find_Nested_Identity_Value_KN(void* object, std::uint64_t key, std::uint64_t nested_key) {
    auto* self = static_cast<NestedMapKN*>(object);
    auto* node = Find_Qword_KN(self->Sentinel, self->Buckets, self->Mask, key);
    if (node == self->Sentinel) return 0;
    auto* map = reinterpret_cast<foundation::IdentityMap*>(node->Value);
    foundation::IdentityNode* found;
    foundation::find_identity(map, &found, &nested_key);
    return found != map->sentinel ? found->value : 0;
}
REIMPL_REPLACE(0x140721e90, leaf::Find_Nested_Identity_Value_KN);

std::int64_t Find_Key_Vector_Size_KN(void* object, std::int32_t key) {
    auto* self = static_cast<VectorMapKN*>(object);
    const auto& bucket = self->Buckets[Bucket_Hash_KN(static_cast<std::uint32_t>(key)) & self->Mask];
    auto* node = bucket.Last;
    if (node != self->Sentinel) {
        while (key < static_cast<std::int32_t>(node->Key)) {
            if (node == bucket.First) return 0;
            node = node->Previous;
        }
        if (static_cast<std::int32_t>(node->Key) >= key) {
            if (!node) node = self->Sentinel;
            if (node != self->Sentinel) {
                auto* vector = reinterpret_cast<game_stl::Vector<void*>*>(node->Value);
                return (static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->Last) -
                                                  reinterpret_cast<std::uintptr_t>(vector->First))) >> 3;
            }
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140721f70, leaf::Find_Key_Vector_Size_KN);

void* Create_Region_Target_KN(void* owner, const std::uint32_t* position, std::int32_t region) {
    return engine::ai::New_Region_Target(owner,position,region);
}
} // namespace leaf
