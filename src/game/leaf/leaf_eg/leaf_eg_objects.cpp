#include "game/foundation/memory.hpp"
#include "game/modes/manager.hpp"
// Leaf group eg: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"

namespace game {
// Recovered in game/crc32.cpp (0x140215a30); no header exists for it.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_eg {
namespace {

// Object whose vtable slots 1 and 3 are called by two routines below. The
// class of those objects is not identified; each call passes only `this` and
// ignores the result. Slots are declared in order (no destructor, so the
// indices match the original vtable).
struct UnidentifiedSlotObject {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
};

// 0x1404ace40. Original name unknown. Looks up an int32 code for `index` in a
// table chosen by `kind`: kinds 1 uses 0x140875d58, kinds 2 and 4 use
// 0x140875d70, kind 3 uses 0x140875d80. A code of -1 never matches. Kind 1
// matches any code; kind 2 matches codes 0x12..0x14; kind 3 matches codes
// 0x12 and 0x16; kind 4 matches code 0x15. Other kinds return false.
bool Table_Kind_Matches(std::int32_t index, std::uint32_t kind) {
    const std::int32_t* table = nullptr;
    switch (kind) {
    case 1:
        table = reimpl::at<std::int32_t>(0x140875d58);
        break;
    case 2:
    case 4:
        table = reimpl::at<std::int32_t>(0x140875d70);
        break;
    case 3:
        table = reimpl::at<std::int32_t>(0x140875d80);
        break;
    default:
        return false;
    }
    const std::int32_t code = table[index];
    if (code == -1) {
        return false;
    }
    switch (kind) {
    case 1:
        return true;
    case 2:
        return static_cast<std::uint32_t>(code - 0x12) < 3u;
    case 3:
        return (static_cast<std::uint32_t>(code - 0x12) & 0xfffffffbu) == 0;
    default:
        return code == 0x15;
    }
}

// Object carrying a cycling state word at +0x14.
struct CycleStateOwner {
    std::uint8_t Unknown00[0x14];
    std::int32_t State14;
};
static_assert(offsetof(CycleStateOwner, State14) == 0x14);

// 0x1404ad000. Original name unknown. Kind 1 changes nothing. Otherwise the
// state at +0x14 is tested and advanced (state + 1, or 0 once it reaches 0x18)
// for 26 passes (counter 0x18 down to -1). The first state that matches the
// kind stops the walk (kind 2: 0x12..0x14; kind 3: 0x12 or 0x16; kind 4:
// 0x15; other kinds never match). The final state is stored.
void Advance_Cycle_State_To_Kind(void* self, std::int32_t kind) {
    if (kind == 1) {
        return;
    }
    auto* owner = static_cast<CycleStateOwner*>(self);
    std::int32_t state = owner->State14;
    // The original loop tests the counter before decrementing it, so the
    // body runs for counter values 0x18..0 and once more for -1.
    std::int32_t counter = 0x18;
    for (;;) {
        bool matched = false;
        switch (kind) {
        case 2:
            matched = static_cast<std::uint32_t>(state - 0x12) < 3u;
            break;
        case 3:
            matched = (static_cast<std::uint32_t>(state - 0x12) & 0xfffffffbu) == 0;
            break;
        case 4:
            matched = state == 0x15;
            break;
        default:
            break;
        }
        if (matched) {
            break;
        }
        const std::int32_t next = state + 1;
        state = next < 0x18 ? next : 0;
        const bool again = counter >= 0;
        --counter;
        if (!again) {
            break;
        }
    }
    owner->State14 = state;
}

// Sentinel node of a list allocated by the routine below (0x40 bytes): the
// two links point at the node itself, then two flag bytes (0x101).
struct SentinelNode {
    SentinelNode* Next00;
    SentinelNode* Prev08;
    SentinelNode* Self10;
    std::uint8_t Flag18;
    std::uint8_t Flag19;
};
static_assert(offsetof(SentinelNode, Flag18) == 0x18);

// Object built by 0x1404ad800: a float pair, an int pair, a list pointer, a
// zero qword, a float threshold of 0.01 (0x3c23d70a) and a flag byte.
struct FloatPairWithList {
    float First00;
    std::int32_t Second04;
    float First08;
    std::int32_t Second0c;
    SentinelNode* List10;
    std::uint64_t Zero18;
    float Threshold20;
    std::uint32_t Zero24;
    std::uint8_t Flag28;
    std::uint8_t Flag29;
};
static_assert(offsetof(FloatPairWithList, List10) == 0x10);
static_assert(offsetof(FloatPairWithList, Threshold20) == 0x20);
static_assert(offsetof(FloatPairWithList, Flag28) == 0x28);

// 0x1404ad800. Original name unknown. Initializes the object at `self` from a
// float (stored twice) and an int32 (stored twice), allocates a sentinel list
// node through operator new (0x140769c58), and sets the threshold and flags.
// Returns self.
}  // namespace

void* Init_Float_Pair_With_Sentinel_List(void* self, float first, std::int32_t second) {
    auto* record = static_cast<FloatPairWithList*>(self);
    record->First00 = first;
    record->Second04 = second;
    record->First08 = first;
    record->Second0c = second;
    record->List10 = nullptr;
    record->Zero18 = 0;
    auto* node = static_cast<SentinelNode*>(foundation::Allocate(0x40));
    node->Next00 = node;
    node->Prev08 = node;
    node->Self10 = node;
    node->Flag18 = 1;
    node->Flag19 = 1;
    record->List10 = node;
    record->Threshold20 = 0.01f;  // bit pattern 0x3c23d70a
    record->Zero24 = 0;
    record->Flag28 = 1;
    record->Flag29 = 0;
    return record;
}

namespace {

// Pair of a float and the raw bits of an int32 (read by 0x1402824d0 as its
// index argument).
struct FlagFloatPair {
    float Value00;
    std::uint32_t Bits04;
};
static_assert(offsetof(FlagFloatPair, Bits04) == 0x4);

// 0x1404ada30. Original name unknown. True when leaf_f::Get_Flag_Is_One(key,
// bits at +4) holds (0x1402824d0 with the key as its owner) and the float at
// +0 is greater than zero.
bool Flag_Test_And_Positive_First_Float(void* self, void* key) {
    auto* pair = static_cast<FlagFloatPair*>(self);
    const bool flagged = leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(key),
                                                 static_cast<std::int32_t>(pair->Bits04));
    return flagged && pair->Value00 > 0.0f;
}

// Record whose kind word at +0x138 is set by the three routines below. Its
// other fields are the copied source (+0x58, +0x60, +0x64) and the owner id.
struct KindRecord {
    std::uint8_t Unknown00[0x58];
    std::uint64_t Handle58;
    std::int32_t Index60;
    std::uint8_t Flag64;
    std::uint8_t Unknown65[0x138 - 0x65];
    std::int32_t Kind138;
    std::int32_t Value13c;
    std::int32_t Value140;
    float Float144;
    std::int32_t Value148;
    float Float14c;
    std::uint8_t Flag150;
};
static_assert(offsetof(KindRecord, Handle58) == 0x58);
static_assert(offsetof(KindRecord, Index60) == 0x60);
static_assert(offsetof(KindRecord, Flag64) == 0x64);
static_assert(offsetof(KindRecord, Kind138) == 0x138);
static_assert(offsetof(KindRecord, Value13c) == 0x13c);
static_assert(offsetof(KindRecord, Value140) == 0x140);
static_assert(offsetof(KindRecord, Float144) == 0x144);
static_assert(offsetof(KindRecord, Value148) == 0x148);
static_assert(offsetof(KindRecord, Float14c) == 0x14c);
static_assert(offsetof(KindRecord, Flag150) == 0x150);

// Source record copied by 0x1404b5350: a handle, an int32 and a flag byte.
struct SourceRecord {
    std::uint64_t Handle00;
    std::int32_t Index08;
    std::uint8_t Flag0c;
};
static_assert(offsetof(SourceRecord, Flag0c) == 0xc);

// Owner whose int32 id at +0x50 is copied into the kind record.
struct OwnerWithId50 {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id50;
};
static_assert(offsetof(OwnerWithId50, Id50) == 0x50);

// 0x1404b5350. Original name unknown. Does nothing when the owner is null or
// the source handle is zero. Otherwise sets kind 4 and copies the owner's id,
// the int argument, the source record, the float and the flag byte.
void Fill_Kind4_Record_From_Source(void* self, const SourceRecord* source, std::uint8_t flag,
                                   std::int32_t value, float scale, const OwnerWithId50* owner) {
    if (owner == nullptr || source->Handle00 == 0) {
        return;
    }
    auto* record = static_cast<KindRecord*>(self);
    record->Kind138 = 4;
    record->Value13c = owner->Id50;
    record->Value140 = value;
    record->Handle58 = source->Handle00;
    record->Index60 = source->Index08;
    record->Flag64 = source->Flag0c;
    record->Float144 = scale;
    record->Flag150 = flag;
}

// 0x1404b53b0. Original name unknown. When the owner is non-null, sets kind 5
// and stores the two ints (edx to +0x148, r8d to +0x140), the float in xmm3
// (+0x144), the float on the stack (+0x14c) and the owner's id (+0x13c).
void Fill_Kind5_Record(void* self, std::int32_t first, std::int32_t second, float third,
                       float fourth, const OwnerWithId50* owner) {
    if (owner == nullptr) {
        return;
    }
    auto* record = static_cast<KindRecord*>(self);
    record->Kind138 = 5;
    record->Float144 = third;
    record->Float14c = fourth;
    record->Value13c = owner->Id50;
    record->Value140 = second;
    record->Value148 = first;
}

// 0x1404b5400. Original name unknown. Sets kind 7 and stores the int arguments
// (edx to +0x140, r8d to +0x13c) and the float in xmm3 (+0x14c).
void Fill_Kind7_Record(void* self, std::int32_t first, std::int32_t second, float third) {
    auto* record = static_cast<KindRecord*>(self);
    record->Float14c = third;
    record->Kind138 = 7;
    record->Value13c = second;
    record->Value140 = first;
}

// 0x1404b6db0. Original name unknown. Returns 0 when the source is null.
// Otherwise returns 0x1404b6e80(self, source, self+0x150, param3) and, when
// that result is non-zero, calls 0x1404bdaa0(self).
std::uintptr_t Set_Source_Slot150(void* self, void* source, std::uintptr_t param3) {
    if (source == nullptr) {
        return 0;
    }
    auto* base = static_cast<std::uint8_t*>(self);
    const std::uintptr_t result =
        reinterpret_cast<std::uintptr_t>(leaf::Spawn_Unteamed_Unit_ZU(self, source, base + 0x150, reinterpret_cast<void*>(param3)));
    if (result != 0) {
        leaf::Update_Building_Level_PH(self);
    }
    return result;
}

// 0x1404b6e60. Original name unknown. Returns 0 when the source is null;
// otherwise returns 0x1404b6e80(self, source, self+0x168, param3).
std::uintptr_t Set_Source_Slot168(void* self, void* source, std::uintptr_t param3) {
    if (source == nullptr) {
        return 0;
    }
    auto* base = static_cast<std::uint8_t*>(self);
    return reinterpret_cast<std::uintptr_t>(leaf::Spawn_Unteamed_Unit_ZU(self, source, base + 0x168, reinterpret_cast<void*>(param3)));
}

// 0x1404b6e00. Original name unknown. Measures the NUL-terminated name, takes
// game::crc32_bytes of it (32-bit length, seed 0), finds the entry for that
// CRC through 0x1404b6a10 in the object at +0x2d0 and stores the float there.
void Store_Float_By_Name_Crc(void* self, const char* name, float value) {
    std::size_t length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    const std::uint32_t crc = game::crc32_bytes(name, static_cast<std::uint32_t>(length), 0);
    auto* base = static_cast<std::uint8_t*>(self);
    float* entry = reinterpret_cast<float*>(leaf::Get_Or_Insert_Uint_SU(base + 0x2d0, &crc));
    *entry = value;
}

// Object whose pointer list lives at +0x38 (begin) and +0x40 (end).
struct PointerListOwner {
    std::uint8_t Unknown00[0x38];
    void** Begin38;
    void** End40;
};
static_assert(offsetof(PointerListOwner, End40) == 0x40);

// 0x1404b0ca0. Original name unknown. When the global at 0x140b15418 is set,
// finds the first list element whose 0x1405f55e0 value equals it, and calls
// virtual slot 3 of that element when it is non-null.
void Call_Slot3_Of_Matching_Element(void* self) {
    auto* owner = static_cast<PointerListOwner*>(self);
    const std::uintptr_t global = *engine::modes::Manager_Field<std::uintptr_t,0x38>();
    if (global == 0) {
        return;
    }
    void** element = owner->Begin38;
    if (element == owner->End40) {
        return;
    }
    for (;;) {
        if (reinterpret_cast<std::uintptr_t>(leaf::Find_Global_Child_SF(*element)) == global) {
            break;
        }
        ++element;
        if (element == owner->End40) {
            return;
        }
    }
    if (element != owner->End40 && *element != nullptr) {
        static_cast<UnidentifiedSlotObject*>(*element)->Slot3();
    }
}

// 0x140499c40. Original name unknown. When the second argument is non-null,
// tail-calls 0x1407d92c0 with this+0x278 and the same remaining arguments
// (rdx, r8 and r9 pass through untouched in the original).
// The tail call's rax is the result; the null path leaves rax untouched in the
// original (0 here).
std::uint64_t Forward_Sub278_If_Second_Set(void* self, void* second, std::uintptr_t third,
                                           std::uintptr_t fourth) {
    if (second == nullptr) {
        return 0;
    }
    return static_cast<std::uint64_t>(leaf::Create_Camera_Effect_Tracker(static_cast<std::uint8_t*>(self) + 0x278,
                                       second, static_cast<std::uint32_t>(third), static_cast<std::uint32_t>(fourth)));
}

// 0x14049b670. Original name unknown. Calls 0x1404a7a90 on the same object
// (rcx passes through untouched) and returns true.
bool Call_Helper_Then_True(void* self) {
    leaf::Reset_Camera_Track_PU(self);
    return true;
}

// Object with a count at +0x10, used by 0x1404b7530.
struct CountOwner10 {
    std::uint8_t Unknown00[0x10];
    std::int32_t Count10;
};
static_assert(offsetof(CountOwner10, Count10) == 0x10);

// 0x1404b7530. Original name unknown. When index is in [0, count), calls
// 0x1404bad70(self, index, index + 1, count - index - 1) to shift the entries
// down, decrements the count and returns true. Otherwise returns false.
bool Remove_At_Index_Shift(void* self, std::int32_t index) {
    auto* owner = static_cast<CountOwner10*>(self);
    if (index < 0 || index >= owner->Count10) {
        return false;
    }
    leaf::Move_Records24_OL(self, index, index + 1, owner->Count10 - index - 1);
    --owner->Count10;
    return true;
}

// ---- Added in review (callees now have leaf:: entry points) ----------------

// Object with a pair at +0x14 and the pair's span ratio cached at +0x1c.
struct PairSpanHolder {
    std::uint8_t Unknown00[0x14];
    std::uint8_t Pair14[8];
    float Span1c;
};
static_assert(offsetof(PairSpanHolder, Pair14) == 0x14);
static_assert(offsetof(PairSpanHolder, Span1c) == 0x1c);

// 0x140498f30. Original name unknown. Stores 1 into the pair at +0x14
// (0x1404ad380), then caches the pair's span over the global divisor
// (0x1404ad310) at +0x1c.
void Reset_Pair_And_Cache_Span(void* self) {
    auto* holder = static_cast<PairSpanHolder*>(self);
    leaf::Store_Pair_With_Global_Base(holder->Pair14, 1);
    holder->Span1c = leaf::Pair_Span_Over_Global_Divisor(holder->Pair14);
}

// Two pointer vectors (begin, end, capacity), 0x18 bytes each.
struct PointerVector18 {
    void** Begin;
    void** End;
    void** Capacity;
};
static_assert(sizeof(PointerVector18) == 0x18);

// 0x140497410. Original name unknown. Takes the first element of the first
// non-empty vector of the two at self (+0x00, +0x18) and, when it is non-null,
// calls 0x140498f30 on it (a tail jump). The original's rax on return is
// scratch (a loop pointer or index); no caller uses it.
void Reset_First_Pair_Span(void* self) {
    auto* vectors = static_cast<PointerVector18*>(self);
    for (int i = 0; i < 2; ++i) {
        // test rdx, -8: the byte span holds at least one 8-byte element.
        const auto bytes = reinterpret_cast<std::uintptr_t>(vectors[i].End) -
                           reinterpret_cast<std::uintptr_t>(vectors[i].Begin);
        if ((bytes & ~std::uintptr_t{7}) != 0) {
            void* first = vectors[i].Begin[0];
            if (first != nullptr) {
                Reset_Pair_And_Cache_Span(first);
            }
            return;
        }
    }
}

// 0x1404aff50. Original name unknown. Allocates 0x60 bytes (game allocator)
// and constructs them through 0x1404af810(new, self, 0). Returns null when
// self is null, the allocation fails or the constructor returns null.
void* Create_AIPlayer_Tail(void* self) {
    if (self == nullptr) {
        return nullptr;
    }
    void* memory = foundation::Allocate(0x60);
    if (memory == nullptr) {
        return nullptr;
    }
    return leaf::Construct_AIPlayer_Tail(memory, reinterpret_cast<std::uint64_t>(self), 0);
}

// 0x1404b0660. Original name unknown. When the global at 0x140b15418 is set,
// finds the first list element whose 0x1405f55e0 value equals it and returns
// 0x1405f55c0 of that element (a tail jump). Returns null otherwise.
void* Lookup_Matching_Element_Owner(void* self) {
    auto* owner = static_cast<PointerListOwner*>(self);
    const std::uintptr_t global = *engine::modes::Manager_Field<std::uintptr_t,0x38>();
    if (global == 0) {
        return nullptr;
    }
    for (void** element = owner->Begin38; element != owner->End40; ++element) {
        if (reinterpret_cast<std::uintptr_t>(leaf::Find_Global_Child_SF(*element)) == global) {
            return leaf::Owner_Index_Lookup_Field30(*element);
        }
    }
    return nullptr;
}

// Record of kind 6: the kind at +0x138, two dwords after it, the copied
// record at +0xd0.
struct Kind6Record {
    std::uint8_t Unknown00[0xd0];
    std::uint8_t Record_d0[0x138 - 0xd0];
    std::int32_t Kind_138;
    std::int32_t Value_13c;
    std::int32_t Value_140;
};
static_assert(offsetof(Kind6Record, Record_d0) == 0xd0);
static_assert(offsetof(Kind6Record, Kind_138) == 0x138);
static_assert(offsetof(Kind6Record, Value_140) == 0x140);

struct SourceWith50 {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(SourceWith50, Value_50) == 0x50);

// 0x1404b5450. Original name unknown (sibling of 0x1404b5420, kind 3). When
// the fourth argument is set: kind 6, +0x13c from its +0x50, +0x140 from the
// third argument, then copies `source` into +0xd0 (0x140522f90, tail jump with
// rdx passed through). The null path returns the caller's rax (unused).
void* Fill_Kind6_Record(void* self, void* source, std::int32_t value, void* info) {
    if (info == nullptr) {
        return nullptr;
    }
    auto* record = static_cast<Kind6Record*>(self);
    record->Kind_138 = 6;
    record->Value_13c = static_cast<SourceWith50*>(info)->Value_50;
    record->Value_140 = value;
    return leaf::Copy_Record_522(record->Record_d0, source);
}

}  // namespace
}  // namespace leaf_eg

REIMPL_REPLACE(0x1404ace40, leaf_eg::Table_Kind_Matches);
REIMPL_REPLACE(0x1404ad000, leaf_eg::Advance_Cycle_State_To_Kind);
REIMPL_REPLACE(0x1404ad800, leaf_eg::Init_Float_Pair_With_Sentinel_List);
REIMPL_REPLACE(0x1404ada30, leaf_eg::Flag_Test_And_Positive_First_Float);
REIMPL_REPLACE(0x1404b5350, leaf_eg::Fill_Kind4_Record_From_Source);
REIMPL_REPLACE(0x1404b53b0, leaf_eg::Fill_Kind5_Record);
REIMPL_REPLACE(0x1404b5400, leaf_eg::Fill_Kind7_Record);
REIMPL_REPLACE(0x1404b6db0, leaf_eg::Set_Source_Slot150);
REIMPL_REPLACE(0x1404b6e60, leaf_eg::Set_Source_Slot168);
REIMPL_REPLACE(0x1404b6e00, leaf_eg::Store_Float_By_Name_Crc);
REIMPL_REPLACE(0x1404b0ca0, leaf_eg::Call_Slot3_Of_Matching_Element);
REIMPL_REPLACE(0x140499c40, leaf_eg::Forward_Sub278_If_Second_Set);
REIMPL_REPLACE(0x14049b670, leaf_eg::Call_Helper_Then_True);
REIMPL_REPLACE(0x140498f30, leaf_eg::Reset_Pair_And_Cache_Span);
REIMPL_REPLACE(0x140497410, leaf_eg::Reset_First_Pair_Span);
REIMPL_REPLACE(0x1404aff50, leaf_eg::Create_AIPlayer_Tail);
REIMPL_REPLACE(0x1404b0660, leaf_eg::Lookup_Matching_Element_Owner);
REIMPL_REPLACE(0x1404b5450, leaf_eg::Fill_Kind6_Record);

namespace leaf {

// Entry point for other groups (0x1404b7530 is registered as this function).
bool Remove_At_Index_Shift(void* self, std::int32_t index) {
    return leaf_eg::Remove_At_Index_Shift(self, index);
}

}  // namespace leaf

REIMPL_REPLACE(0x1404b7530, leaf::Remove_At_Index_Shift);

namespace leaf { bool Call_Helper_Then_True(void* self) { return leaf_eg::Call_Helper_Then_True(self); } }  // 0x14049b670

namespace leaf_eg {
namespace {
// ---- 0x1406ef950 (added in review; callee in this file) --------------------
// Original name unknown (rcx is unused). True when both objects are set, the
// target's byte at +0x335 is not 0xff, its per-thread flag/float pair
// (0x1403956c0) has non-negative bits and 0x1404ada30 holds for that pair
// with the owner found by the source's index at +0x58 (collision::
// Find_Owner_By_Index over the manager at 0x140a16fd0).
struct FlagSource {
    std::uint8_t Unknown00[0x58];
    std::int32_t OwnerIndex58;
};
static_assert(offsetof(FlagSource, OwnerIndex58) == 0x58);

struct FlagTarget {
    std::uint8_t Unknown000[0x335];
    std::uint8_t Slot335;
};
static_assert(offsetof(FlagTarget, Slot335) == 0x335);

bool Target_Flag_Positive_For_Source(void* /*unused*/, void* source, void* target) {
    if (source == nullptr || target == nullptr) {
        return false;
    }
    if (static_cast<FlagTarget*>(target)->Slot335 == 0xff) {
        return false;
    }
    auto* pair = static_cast<FlagFloatPair*>(leaf::Get_Cached_Owner_Value_KR(target));
    if (static_cast<std::int32_t>(pair->Bits04) < 0) {
        return false;
    }
    void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(),
                                                 static_cast<FlagSource*>(source)->OwnerIndex58);
    return Flag_Test_And_Positive_First_Float(pair, owner);
}
}  // namespace
}  // namespace leaf_eg

REIMPL_REPLACE(0x1406ef950, leaf_eg::Target_Flag_Positive_For_Source);
namespace leaf { void* Lookup_Matching_Element_Owner_Entry(void* self) { return leaf_eg::Lookup_Matching_Element_Owner(self); } }  // 0x1404b0660

namespace leaf {void* Create_AIPlayer_Tail(void* self){return leaf_eg::Create_AIPlayer_Tail(self);}}
namespace leaf { void* Create_Ground_Structure_EG(void* owner,void* type,void* planet) {
    return reinterpret_cast<void*>(leaf_eg::Set_Source_Slot150(owner,type,reinterpret_cast<std::uintptr_t>(planet)));
} }
namespace leaf { void Call_Slot3_Of_Matching_Element_EG(void* self) { leaf_eg::Call_Slot3_Of_Matching_Element(self); } } // 0x1404b0ca0
