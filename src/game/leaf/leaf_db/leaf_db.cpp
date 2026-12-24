#include "game/ai/planet_target.hpp"
#include "game/ai/conflict_evaluation.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group db: small original routines called from one place each. Each
// struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"

namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace collision {
// 0x1402aca60, recovered in collision/object_lookup.cpp (no header declares it).
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision

namespace {

// Constants read from the image: 0x140805600 = 100.0 (double),
// 0x140854fb0 = 0.5 (double), 0x1408007c8 = 0.99 (float).
constexpr double kPercentScale = 100.0;
constexpr double kHalfStep = 0.5;
constexpr float kRatioScale = 0.99f;

// ---- 0x1406639a0 ------------------------------------------------------------
// Original name unknown. For index 0..5 (unsigned test) calls 0x140665160(self,
// index, 0), then returns the element count of the 3-pointer range at
// self + 0x18 + index * 0x18 (end minus begin, divided by 8, low 32 bits).
// Returns 0 for any other index.
struct Range3 {
    void** Begin_0;
    void** End_8;
    void** Cap_10;
};
static_assert(sizeof(Range3) == 0x18);

struct RangeTable6 {
    std::uint8_t Pad0[0x18];
    Range3 Ranges[6];
};
static_assert(offsetof(RangeTable6, Ranges) == 0x18);

std::uint32_t Range_Element_Count_At(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) < 6) {
        leaf::Refresh_Perception_Cache_YA(self, index, std::uint32_t{0});
        const Range3& range = static_cast<RangeTable6*>(self)->Ranges[index];
        const auto bytes = reinterpret_cast<std::intptr_t>(range.End_8) -
                           reinterpret_cast<std::intptr_t>(range.Begin_0);
        return static_cast<std::uint32_t>(bytes >> 3);
    }
    return 0;
}
REIMPL_REPLACE(0x1406639a0, Range_Element_Count_At);

// ---- 0x140665470 ------------------------------------------------------------
// Constructor of PlanetAITargetLocationClass (RTTI name). Primary vtable at
// +0, the argument at +0x10, a second vtable at +0x18 (secondary base), a
// zeroed dword at +0x8 and three zeroed qwords at +0x20..+0x30. Returns self.
struct PlanetAITargetLocation {
    void* Vptr_0;
    std::uint32_t Int_8;
    std::uint8_t Pad_c[4];
    std::uintptr_t Value_10;
    void* Vptr2_18;
    std::uintptr_t Zero_20;
    std::uintptr_t Zero_28;
    std::uintptr_t Zero_30;
};
static_assert(offsetof(PlanetAITargetLocation, Int_8) == 0x8);
static_assert(offsetof(PlanetAITargetLocation, Value_10) == 0x10);
static_assert(offsetof(PlanetAITargetLocation, Vptr2_18) == 0x18);
static_assert(offsetof(PlanetAITargetLocation, Zero_30) == 0x30);

void* Construct_PlanetAITargetLocationClass(void* self, std::uintptr_t value) {
    return engine::ai::Construct_Planet_Target_Header(self,reinterpret_cast<void*>(value));
}
REIMPL_REPLACE(0x140665470, Construct_PlanetAITargetLocationClass);

// ---- 0x140665ec0 ------------------------------------------------------------
// Constructor of VisiblePerceptualEvaluatorClass<GalacticPlayerPerceptualEvaluatorClass>.
// Runs the recovered base constructor, installs the two vtables, copies four
// dwords from `words` into +0x88, stores `flag` at +0x98, zeroes +0x9c, and
// builds a 0x80-byte tree head node (self-linked, isnil flag at +0x19) at +0xa0.
// The original has no null check on the head allocation (a failed allocation
// faults on the store), which is kept here.
struct HeadNode {
    void* Left_0;
    void* Parent_8;
    void* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
};
static_assert(offsetof(HeadNode, Parent_8) == 0x8);
static_assert(offsetof(HeadNode, Right_10) == 0x10);
static_assert(offsetof(HeadNode, IsNil_19) == 0x19);

struct VisiblePerceptualGalactic {
    void* Vptr_0;
    std::uint8_t Pad8[0x10];
    void* Vptr2_18;
    std::uint8_t Pad20[0x88 - 0x20];
    std::uint32_t Words_88[4];
    std::uint32_t Int_98;
    std::uint32_t Int_9c;
    void* Head_a0;
    void* Zero_a8;
};
static_assert(offsetof(VisiblePerceptualGalactic, Vptr2_18) == 0x18);
static_assert(offsetof(VisiblePerceptualGalactic, Words_88) == 0x88);
static_assert(offsetof(VisiblePerceptualGalactic, Int_98) == 0x98);
static_assert(offsetof(VisiblePerceptualGalactic, Head_a0) == 0xa0);

void* Construct_Visible_Perceptual_Galactic(void* self, const std::uint32_t* words, std::uint32_t flag) {
    auto* obj = static_cast<VisiblePerceptualGalactic*>(self);
    game::Construct_Perceptual_Evaluator(self);
    reimpl::use_original_vtable(self, 0x1408b48d0);
    reimpl::use_original_vtable(&obj->Vptr2_18, 0x1408b4920);
    obj->Int_98 = flag;
    obj->Int_9c = 0;
    for (std::size_t i = 0; i < 4; ++i) {
        obj->Words_88[i] = words[i];
    }
    obj->Head_a0 = nullptr;
    obj->Zero_a8 = nullptr;
    auto* head = static_cast<HeadNode*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x80}));
    head->Left_0 = head;
    head->Parent_8 = head;
    head->Right_10 = head;
    head->Color_18 = 1;
    head->IsNil_19 = 1;
    obj->Head_a0 = head;
    return self;
}
REIMPL_REPLACE(0x140665ec0, Construct_Visible_Perceptual_Galactic);

// ---- 0x14066ee70 ------------------------------------------------------------
// Original name unknown. Looks up a value from the global at 0x140b31120
// (passed as the first argument to 0x140380990, with the second argument
// forwarded untouched from the caller's rdx) and appends the non-null result to
// the pointer vector at self + 0x10 (begin, last, end at +0x10, +0x18, +0x20).
// Full vector: reallocating insert 0x14001ded0.
struct PointerVector {
    std::uint8_t Pad0[0x10];
    void** Begin_10;
    void** Last_18;
    void** End_20;
};
static_assert(offsetof(PointerVector, Last_18) == 0x18);
static_assert(offsetof(PointerVector, End_20) == 0x20);

void Append_Global_Lookup(void* self, std::uintptr_t rdx_value) {
    auto* vec = static_cast<PointerVector*>(self);
    void* lookup = static_cast<void*>(leaf::Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()), reinterpret_cast<const void *>(rdx_value)));
    if (lookup == nullptr) {
        return;
    }
    if (vec->Last_18 != vec->End_20) {
        *vec->Last_18 = lookup;
        vec->Last_18 += 1;
    } else {
        void* holder = lookup;
        leaf::Insert_Qword_SV(&vec->Begin_10, vec->Last_18, &holder);
    }
}
REIMPL_REPLACE(0x14066ee70, Append_Global_Lookup);

// ---- 0x14066f570 ------------------------------------------------------------
// Original name unknown. Copies the std::string argument into the string at
// +0x40 (skipped when it is that same string), then stores the CRC-32 of that
// string (length as a dword, seed 0) at +0xd8.
struct NameCrcRecord {
    std::uint8_t Pad0[0x40];
    game_stl::String Text_40;
    std::uint8_t Pad60[0xd8 - 0x60];
    std::uint32_t Crc_d8;
};
static_assert(sizeof(std::string) == 0x20);
static_assert(offsetof(NameCrcRecord, Text_40) == 0x40);
static_assert(offsetof(NameCrcRecord, Crc_d8) == 0xd8);

void Assign_Text_And_Store_Crc(void* self, const game_stl::String* source) {
    auto* record = static_cast<NameCrcRecord*>(self);
    if (&record->Text_40 != source) {
        leaf::Assign_String_TA(&record->Text_40,source->c_str(),source->Size);
    }
    record->Crc_d8 = game::crc32_bytes(record->Text_40.c_str(),
                                       static_cast<std::uint32_t>(record->Text_40.Size), 0U);
}
REIMPL_REPLACE(0x14066f570, Assign_Text_And_Store_Crc);

// ---- 0x14066fc50 ------------------------------------------------------------
// Original name unknown. Sums the int32 at +0x18 of every element of the
// pointer vector at +0x10 (count is the low dword of the byte size / 8, and
// nothing is summed when it is not positive).
struct IntAt18 {
    std::uint8_t Pad0[0x18];
    std::int32_t Int_18;
};
static_assert(offsetof(IntAt18, Int_18) == 0x18);

struct PointerRange {
    std::uint8_t Pad0[0x10];
    IntAt18** Begin_10;
    IntAt18** Last_18;
};
static_assert(offsetof(PointerRange, Last_18) == 0x18);

std::int32_t Sum_Int_18_Of_Pointer_Range(void* self) {
    auto* range = static_cast<PointerRange*>(self);
    const auto bytes = reinterpret_cast<std::intptr_t>(range->Last_18) -
                       reinterpret_cast<std::intptr_t>(range->Begin_10);
    const auto count = static_cast<std::int32_t>(bytes >> 3);
    std::uint32_t sum = 0;
    if (count > 0) {
        for (std::uint32_t i = 0; i < static_cast<std::uint32_t>(count); ++i) {
            sum += static_cast<std::uint32_t>(range->Begin_10[i]->Int_18);
        }
    }
    return static_cast<std::int32_t>(sum);
}
REIMPL_REPLACE(0x14066fc50, Sum_Int_18_Of_Pointer_Range);

// ---- 0x140670630 ------------------------------------------------------------
// Original name unknown. For a non-zero divisor, rewrites the int32 at +0x18
// of every element of the pointer vector at +0x10 as
// (int)((float)value / (float)divisor * 100.0 + 0.5), computed in float for
// the division and double for the scale and rounding.
void Scale_Int_18_Percent(void* self, std::int32_t divisor) {
    if (divisor == 0) {
        return;
    }
    auto* range = static_cast<PointerRange*>(self);
    const auto bytes = reinterpret_cast<std::intptr_t>(range->Last_18) -
                       reinterpret_cast<std::intptr_t>(range->Begin_10);
    const auto count = static_cast<std::int32_t>(bytes >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        IntAt18* element = range->Begin_10[i];
        const float ratio = static_cast<float>(element->Int_18) / static_cast<float>(divisor);
        const double scaled = static_cast<double>(ratio) * kPercentScale + kHalfStep;
        element->Int_18 = static_cast<std::int32_t>(scaled);
    }
}
REIMPL_REPLACE(0x140670630, Scale_Int_18_Percent);

// ---- 0x14067cef0 ------------------------------------------------------------
// Original name unknown. Clears the dword at +0x13c when the period global at
// 0x140b16cf8 is 1 or less, or when the counter at 0x140b0a320 is a multiple
// of it (both unsigned).
struct Period13c {
    std::uint8_t Pad0[0x13c];
    std::uint32_t Int_13c;
};
static_assert(offsetof(Period13c, Int_13c) == 0x13c);

void Clear_13c_On_Period_Boundary(void* self) {
    const std::uint32_t period = *engine::config::Game_Constants_Field<std::uint32_t,0x14f8>();
    if (period <= 1 || *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>() % period == 0) {
        static_cast<Period13c*>(self)->Int_13c = 0;
    }
}
REIMPL_REPLACE(0x14067cef0, Clear_13c_On_Period_Boundary);

// ---- 0x140680c00 ------------------------------------------------------------
// Original name unknown. Sets the int at +0x78 to 10, draws a random integer in
// [0, 15] from the state at 0x140a13e24 (recovered random_integer), then
// increments +0xb8 and stores roll + (global 0x140b0a320 + 0x1e) at +0xb4.
struct StampFields {
    std::uint8_t Pad0[0x78];
    std::int32_t Int_78;
    std::uint8_t Pad_7c[0xb4 - 0x7c];
    std::int32_t Int_b4;
    std::int32_t Int_b8;
};
static_assert(offsetof(StampFields, Int_78) == 0x78);
static_assert(offsetof(StampFields, Int_b4) == 0xb4);
static_assert(offsetof(StampFields, Int_b8) == 0xb8);

void Set_78_And_Stamp(void* self) {
    auto* obj = static_cast<StampFields*>(self);
    obj->Int_78 = 10;
    const std::int32_t roll =
        foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, 15);
    const std::uint32_t base =
        static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()) + 0x1eU;
    obj->Int_b8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(obj->Int_b8) + 1U);
    obj->Int_b4 = static_cast<std::int32_t>(static_cast<std::uint32_t>(roll) + base);
}
REIMPL_REPLACE(0x140680c00, Set_78_And_Stamp);

// Shared layout of the selector objects used by the four routines below.
// The record passed as `other` has the key at +0x50.
struct SelectorFields {
    std::uint8_t Pad0[0x78];
    std::int32_t Int_78;
    std::int32_t Int_7c;
    std::int32_t Int_80;
    float Float_84;
    float Float_88;
};
static_assert(offsetof(SelectorFields, Int_7c) == 0x7c);
static_assert(offsetof(SelectorFields, Float_84) == 0x84);
static_assert(offsetof(SelectorFields, Float_88) == 0x88);

struct KeyedRecord {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(KeyedRecord, Int_50) == 0x50);

// Owner of the lookup table at global 0x140b15418 (pointer), child at +0x18.
struct GlobalRoot {
    std::uint8_t Pad0[0x18];
    void* Child_18;
};
static_assert(offsetof(GlobalRoot, Child_18) == 0x18);

// Object returned by 0x1402aca60, with its scale function input at +0x298.
struct FoundObject {
    std::uint8_t Pad0[0x298];
    void* Ptr_298;
};
static_assert(offsetof(FoundObject, Ptr_298) == 0x298);

// Original name unknown. When `other` is non-null, picks a candidate object
// from the table at the global root: via key == +0x7c (lookup with +0x80,
// threshold +0x88) or key == +0x80 (lookup with +0x7c, threshold +0x84).
// Returns whether 0.99 * ratio(candidate) > threshold, where ratio comes from
// 0x140370f00(candidate->+0x298, candidate).
bool Candidate_Ratio_Exceeds_Threshold(void* self, void* other) {
    if (other == nullptr) {
        return false;
    }
    auto* fields = static_cast<SelectorFields*>(self);
    const std::int32_t key = static_cast<KeyedRecord*>(other)->Int_50;
    void* child = static_cast<GlobalRoot*>(*engine::modes::Manager_Field<void*,0x38>())->Child_18;
    void* found = nullptr;
    float threshold = 0.0f;
    if (key == fields->Int_7c) {
        found = collision::Find_Object_By_Id(child, static_cast<std::uint32_t>(fields->Int_80));
        threshold = fields->Float_88;
    } else {
        if (key != fields->Int_80) {
            return false;
        }
        found = collision::Find_Object_By_Id(child, static_cast<std::uint32_t>(fields->Int_7c));
        threshold = fields->Float_84;
    }
    if (found == nullptr) {
        return false;
    }
    const float ratio = collision::Collision_Type_Speed(static_cast<FoundObject*>(found)->Ptr_298, found);
    const float scaled = ratio * kRatioScale;
    return scaled > threshold;
}
REIMPL_REPLACE(0x140680de0, Candidate_Ratio_Exceeds_Threshold);

// ---- 0x140680e80 ------------------------------------------------------------
// Original name unknown. True when other is non-null, +0x78 == 15, and the
// key at other+0x50 equals +0x7c.
bool Int_78_Is_15_And_7c_Matches_Key(void* self, void* other) {
    auto* fields = static_cast<SelectorFields*>(self);
    if (other == nullptr || fields->Int_78 != 0xf) {
        return false;
    }
    return fields->Int_7c == static_cast<KeyedRecord*>(other)->Int_50;
}
REIMPL_REPLACE(0x140680e80, Int_78_Is_15_And_7c_Matches_Key);

// ---- 0x140680ea0 ------------------------------------------------------------
// Original name unknown. True when +0x78 == 4, +0x7c == the second argument
// and +0x80 == the third argument.
bool Int_78_Is_4_And_Matches_7c_80(void* self, std::int32_t key_7c, std::int32_t key_80) {
    auto* fields = static_cast<SelectorFields*>(self);
    return fields->Int_78 == 4 && fields->Int_7c == key_7c && fields->Int_80 == key_80;
}
REIMPL_REPLACE(0x140680ea0, Int_78_Is_4_And_Matches_7c_80);

// ---- 0x140685480 -----------------------------------------------------------
// Original name unknown. Copies the key at other+0x50 into +0x7c when other is
// non-null.
void Copy_Key_To_7c(void* self, void* other) {
    if (other != nullptr) {
        static_cast<SelectorFields*>(self)->Int_7c = static_cast<KeyedRecord*>(other)->Int_50;
    }
}
REIMPL_REPLACE(0x140685480, Copy_Key_To_7c);

// ---- 0x140685920 ------------------------------------------------------------
// Original name unknown. Calls 0x1405c80e0(a, b, c, 0, 4, flags); when that
// returns false, calls it again with flags | 4 and returns that result.
bool Test_Or_Retry_With_Flag4(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c,
                              std::uint32_t flags) {
    if (static_cast<bool>(leaf::Commit_Target_Path_AAI(reinterpret_cast<void*>(a), reinterpret_cast<void*>(b), reinterpret_cast<void*>(c), std::uint8_t{0}, std::int32_t{4}, flags))) {
        return true;
    }
    return static_cast<bool>(leaf::Commit_Target_Path_AAI(reinterpret_cast<void*>(a), reinterpret_cast<void*>(b), reinterpret_cast<void*>(c), std::uint8_t{0}, std::int32_t{4},
                              flags | 4U));
}
REIMPL_REPLACE(0x140685920, Test_Or_Retry_With_Flag4);

// ---- 0x14068e8a0 ------------------------------------------------------------
// Original name unknown. Initialises `count` consecutive 0x28-byte slots from
// `first`: zeroes the qwords at +0 and +8, runs 0x1404c3df0 on the sub-object
// at +0x10 (it zeroes its two qwords), zeroes +0x20. Returns the slot after the
// last one (first when count is 0). The first argument is not read.
struct Slot28 {
    void* Ptr_0;
    void* Ptr_8;
    std::uint8_t Sub_10[0x10];
    void* Ptr_20;
};
static_assert(sizeof(Slot28) == 0x28);
static_assert(offsetof(Slot28, Ptr_20) == 0x20);

Slot28* Init_Slot28_Range(void* /*unused rcx*/, Slot28* first, std::uintptr_t count) {
    Slot28* slot = first;
    for (; count != 0; --count) {
        slot->Ptr_0 = nullptr;
        slot->Ptr_8 = nullptr;
        leaf::Clear_Pair16_Base(static_cast<void*>(slot->Sub_10));
        slot->Ptr_20 = nullptr;
        ++slot;
    }
    return slot;
}
REIMPL_REPLACE(0x14068e8a0, Init_Slot28_Range);

}  // namespace

namespace engine::ai {
void Append_Plan_Goal(void* p,const void* key){Append_Global_Lookup(p,reinterpret_cast<std::uintptr_t>(key));}
void Assign_Plan_Name(void* p,const game_stl::String* name){Assign_Text_And_Store_Crc(p,name);}
std::int32_t Sum_Task_Sizes(void* p){return Sum_Int_18_Of_Pointer_Range(p);}
void Normalize_Task_Sizes(void* p,std::int32_t sum){Scale_Int_18_Percent(p,sum);}
}

namespace engine::ai {std::uint32_t Conflict_Element_Count(void* cache,std::int32_t index){return ::Range_Element_Count_At(cache,index);}}
