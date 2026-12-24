#include "game/foundation/last_formation_order.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group p: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown; each function is
// named by what it does.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"

namespace collision {
// Recovered in game/collision/collision_queries.cpp (0x1403969f0).
float Collision_Object_Radius(void* object);
}  // namespace collision

namespace {

// Global floats and pointers are read at run time (they live in .data/.bss,
// or hold values the game writes at startup).

// ---- 0x140422040 ----------------------------------------------------------
// Owner with a vector of 0x68-byte elements (begin at +0xf8, end at +0x100)
// and a state int at +0x1d0. When the state is neither 0 nor 3, the last
// element (or the static sentinel at 0x140a28aa0 when the vector is empty) is
// passed to 0x140583670 with flag 0x10. When that check fails, the float at
// +0x21c becomes -1.0 and the state becomes 0.
struct OwnerWithItems68 {
    std::uint8_t Pad0[0xf8];
    std::uint8_t* Items_Begin_f8;
    std::uint8_t* Items_End_100;
    std::uint8_t Pad108[0x1d0 - 0x108];
    std::int32_t State_1d0;
    std::uint8_t Pad1d4[0x21c - 0x1d4];
    float Value_21c;
};
static_assert(offsetof(OwnerWithItems68, Items_Begin_f8) == 0xf8);
static_assert(offsetof(OwnerWithItems68, Items_End_100) == 0x100);
static_assert(offsetof(OwnerWithItems68, State_1d0) == 0x1d0);
static_assert(offsetof(OwnerWithItems68, Value_21c) == 0x21c);

constexpr std::ptrdiff_t kItem68Size = 0x68;

void Reset_State_If_Last_Item_Unready(void* self) {
    auto* owner = static_cast<OwnerWithItems68*>(self);
    if (owner->State_1d0 == 0 || owner->State_1d0 == 3) {
        return;
    }
    // Signed element count, truncated toward zero as the original's
    // magic-number division does. The address of an empty vector's item is
    // the static sentinel instead of the (absent) last element.
    const std::ptrdiff_t bytes = owner->Items_End_100 - owner->Items_Begin_f8;
    const std::ptrdiff_t count = bytes / kItem68Size;
    std::uint8_t* item = nullptr;
    if (count == 0) {
        item = static_cast<std::uint8_t*>(foundation::Last_Formation_Order_Fallback());
    } else {
        item = owner->Items_Begin_f8 + (count - 1) * kItem68Size;
    }
    if (!static_cast<bool>(leaf::Has_Mask_Bits_SD(static_cast<void*>(item), std::int32_t{0x10}))) {
        owner->Value_21c = -1.0f;
        owner->State_1d0 = 0;
    }
}
REIMPL_REPLACE(0x140422040, Reset_State_If_Last_Item_Unready);

// ---- 0x1404260d0 ----------------------------------------------------------
// Pointer vector (begin at +8, end at +0x10, 8-byte entries). Removes the
// entry equal to the second argument: the object is first passed to
// 0x1404f6c60, then its vtable slot 0 is called with flags 1 (deleting
// destructor), and finally the entry is erased by memmove and the end
// pointer drops by one. A null argument does nothing; an object that is not
// in the vector is still passed to 0x1404f6c60 and deleted.
struct PointerVectorRemove {
    std::uint8_t Pad0[8];
    void** Begin_8;
    void** End_10;
};
static_assert(offsetof(PointerVectorRemove, Begin_8) == 0x8);
static_assert(offsetof(PointerVectorRemove, End_10) == 0x10);

void Remove_Pointer_And_Delete(void* self, void* item) {
    if (item == nullptr) {
        return;
    }
    leaf::Clear_Formation_Orders_ZV(item);

    using Slot0Fn = void (*)(void* object, std::int32_t flags);
    auto slot0 = reinterpret_cast<Slot0Fn>((*static_cast<void***>(item))[0]);
    slot0(item, 1);

    auto* vector = static_cast<PointerVectorRemove*>(self);
    void** entry = vector->Begin_8;
    while (entry != vector->End_10) {
        if (*entry == item) {
            void** next = entry + 1;
            const std::size_t tail = static_cast<std::size_t>(
                reinterpret_cast<std::uintptr_t>(vector->End_10) -
                reinterpret_cast<std::uintptr_t>(next));
            std::memmove(entry, next, tail);
            vector->End_10 = reinterpret_cast<void**>(
                reinterpret_cast<std::uintptr_t>(vector->End_10) - sizeof(void*));
            return;
        }
        ++entry;
    }
}
REIMPL_REPLACE(0x1404260d0, Remove_Pointer_And_Delete);

// ---- 0x140440f30 ----------------------------------------------------------
// Returns max(v, w) where v = call_0x140371b10(obj+0x298) * 20 * 0.3 and
// w = call_0x1403969f0(obj) * 0.25. A null object gives 0.0. The first
// argument (rcx) is unused. MAXSS keeps the first operand when it is greater.
struct ObjectWith298 {
    std::uint8_t Pad0[0x298];
    void* Sub_298;
};
static_assert(offsetof(ObjectWith298, Sub_298) == 0x298);

float Scaled_Max_Of_Sub298_And_Self(void* /*unused rcx*/, void* self) {
    if (self == nullptr) {
        return 0.0f;
    }
    auto* object = static_cast<ObjectWith298*>(self);
    float v = static_cast<float>(tiny::Get_Float_Field<0x16d4>(object->Sub_298));
    v = v * (0x1.4p+4f);   // 20.0f
    v = v * (0x1.333334p-2f);   // 0.3f
    float w = collision::Collision_Object_Radius(self);
    w = w * (0x1p-2f);   // 0.25f
    return v > w ? v : w;
}
REIMPL_REPLACE(0x140440f30, Scaled_Max_Of_Sub298_And_Self);

// ---- 0x140443ce0 ----------------------------------------------------------
// Three floats (x, y, z). Computes x*x + y*y + z*z in that order and tail
// calls 0x140776d48 with it in xmm0. That helper is a CRT math stub that
// begins by storing its argument and tests against +inf; it is presumably
// sqrtf, but this routine does not depend on that and simply forwards.
struct Vec3F {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3F) == 12);

float Vec3_Squared_Sum_Forward(void* v) {
    auto* vec = static_cast<Vec3F*>(v);
    float sum = vec->X * vec->X;
    sum = sum + vec->Y * vec->Y;
    sum = sum + vec->Z * vec->Z;
    return foundation::Square_Root(sum);
}
REIMPL_REPLACE(0x140443ce0, Vec3_Squared_Sum_Forward);

// ---- 0x1404ad310 and 0x1404ad380 ------------------------------------------
// The global pointer at 0x140b15418 is an object whose int32 at +0x10 is the
// base value (0 while the pointer is null).
struct GlobalBase10 {
    std::uint8_t Pad0[0x10];
    std::int32_t Base_10;
};
static_assert(offsetof(GlobalBase10, Base_10) == 0x10);

std::int32_t Global_Base_Value() {
    GlobalBase10* global = *engine::modes::Manager_Field<GlobalBase10*,0x38>();
    return global == nullptr ? 0 : global->Base_10;
}

struct Int32Pair {
    std::int32_t First_0;
    std::int32_t Second_4;
};
static_assert(offsetof(Int32Pair, Second_4) == 0x4);

// Returns (first + second - base) as a float divided by the int32 at
// 0x140b0a340 (converted to float), or 0.0 when the difference is negative.
// The 32-bit sum wraps.
float Pair_Span_Over_Global_Divisor(void* pair) {
    auto* p = static_cast<Int32Pair*>(pair);
    const std::uint32_t sum = static_cast<std::uint32_t>(p->Second_4) -
                              static_cast<std::uint32_t>(Global_Base_Value()) +
                              static_cast<std::uint32_t>(p->First_0);
    const auto value = static_cast<std::int32_t>(sum);
    if (value < 0) {
        return 0.0f;
    }
    return static_cast<float>(value) /
           static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
}
REIMPL_REPLACE(0x1404ad310, Pair_Span_Over_Global_Divisor);

// Stores the global base value into the pair's first int32 and the second
// argument into its second int32.
void Store_Pair_With_Global_Base(void* out, std::int32_t value) {
    auto* p = static_cast<Int32Pair*>(out);
    p->First_0 = Global_Base_Value();
    p->Second_4 = value;
}
REIMPL_REPLACE(0x1404ad380, Store_Pair_With_Global_Base);

// ---- 0x1405fcc10 ----------------------------------------------------------
// Pointer vector (begin at +0x78, end at +0x80, 8-byte entries). Stores
// entry[index] into *out (index compared unsigned against the count) or null
// when the index is out of range. A non-null entry then gets its vtable slot 0
// called with no arguments besides the entry itself. Returns out.
struct PointerVectorGet {
    std::uint8_t Pad0[0x78];
    void** Begin_78;
    void** End_80;
};
static_assert(offsetof(PointerVectorGet, Begin_78) == 0x78);
static_assert(offsetof(PointerVectorGet, End_80) == 0x80);

void** Get_Entry_To_Out_Then_Slot0(void* self, void** out, std::uint32_t index) {
    auto* vector = static_cast<PointerVectorGet*>(self);
    const auto bytes = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(vector->End_80) -
        reinterpret_cast<std::uintptr_t>(vector->Begin_78));
    const auto count = static_cast<std::uint64_t>(bytes >> 3);
    if (static_cast<std::uint64_t>(index) < count) {
        void* entry = vector->Begin_78[index];
        *out = entry;
        if (entry != nullptr) {
            using Slot0Fn = void (*)(void* object);
            auto slot0 = reinterpret_cast<Slot0Fn>((*static_cast<void***>(entry))[0]);
            slot0(entry);
        }
    } else {
        *out = nullptr;
    }
    return out;
}
REIMPL_REPLACE(0x1405fcc10, Get_Entry_To_Out_Then_Slot0);

}  // namespace

namespace leaf {

// Ability recharge countdown table reached through the object at +0x28 and
// its pointer at +0x1e8. Index 1..0x4b is valid. Returns 1 - countdown/total
// with the countdown from +8 and the total from +0x13c. Returns 1.0 when either
// is zero and 0.0 when the index or the object or table is missing.
struct RechargeTableP {
    std::uint8_t Pad0[8];
    std::uint32_t Countdown_8[0x4d];
    std::uint32_t Total_13c[0x4d];
};
static_assert(offsetof(RechargeTableP, Countdown_8) == 0x8);
static_assert(offsetof(RechargeTableP, Total_13c) == 0x13c);

struct AbilityOwnerP {
    std::uint8_t Pad0[0x28];
    void* Object_28;
};
static_assert(offsetof(AbilityOwnerP, Object_28) == 0x28);

struct ObjectWithTableP {
    std::uint8_t Pad0[0x1e8];
    RechargeTableP* Table_1e8;
};
static_assert(offsetof(ObjectWithTableP, Table_1e8) == 0x1e8);

float Ability_Recharge_Fraction_Remaining(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) - 1u > 0x4bu) {
        return 0.0f;
    }
    auto* owner = static_cast<AbilityOwnerP*>(self);
    if (owner->Object_28 == nullptr) {
        return 0.0f;
    }
    RechargeTableP* table = static_cast<ObjectWithTableP*>(owner->Object_28)->Table_1e8;
    if (table == nullptr) {
        return 0.0f;
    }
    const auto numer = static_cast<std::int32_t>(table->Countdown_8[index]);
    if (numer == 0) {
        return 1.0f;
    }
    const auto denom = static_cast<std::int32_t>(table->Total_13c[index]);
    if (denom == 0) {
        return 1.0f;
    }
    return 1.0f - static_cast<float>(numer) / static_cast<float>(denom);
}

// Reads the int32 at +0x34 of the object from its vtable slot 5 (called with
// the object only) and stores the returned int32 into +0x34.
struct CacheOwnerP {
    std::uint8_t Pad0[0x34];
    std::int32_t Value_34;
};
static_assert(offsetof(CacheOwnerP, Value_34) == 0x34);

void Refresh_Int34_From_Slot5(void* self) {
    using Slot5Fn = std::int32_t (*)(void* object);
    void** vtable = *static_cast<void***>(self);
    auto slot5 = reinterpret_cast<Slot5Fn>(vtable[5]);
    static_cast<CacheOwnerP*>(self)->Value_34 = slot5(self);
}

// Pointer-pair list: count (int32) at +0x10 and an array of 16-byte entries
// at +8 whose key pointer is at +8 of each entry. True when some key matches.
struct PairListEntry {
    std::uint8_t Pad0[8];
    void* Key_8;
};
static_assert(sizeof(PairListEntry) == 0x10);
static_assert(offsetof(PairListEntry, Key_8) == 0x8);

struct PairListOwner {
    std::uint8_t Pad0[8];
    PairListEntry* Entries_8;
    std::int32_t Count_10;
};
static_assert(offsetof(PairListOwner, Entries_8) == 0x8);
static_assert(offsetof(PairListOwner, Count_10) == 0x10);

bool Pair_List_Contains_Key(void* list, void* key) {
    auto* owner = static_cast<PairListOwner*>(list);
    const auto count = static_cast<std::int64_t>(owner->Count_10);
    for (std::int64_t i = 0; i < count; ++i) {
        if (owner->Entries_8[i].Key_8 == key) {
            return true;
        }
    }
    return false;
}

}  // namespace leaf

REIMPL_REPLACE(0x14042f6a0, leaf::Ability_Recharge_Fraction_Remaining);
REIMPL_REPLACE(0x1404c3710, leaf::Refresh_Int34_From_Slot5);
REIMPL_REPLACE(0x1404c4e00, leaf::Pair_List_Contains_Key);

namespace leaf {

// Entry point for other groups (0x1404ad310 is registered above).
float Pair_Span_Over_Global_Divisor(void* pair) {
    return ::Pair_Span_Over_Global_Divisor(pair);
}

void Reset_State_If_Last_Item_Unready(void* self) {  // 0x140422040
    ::Reset_State_If_Last_Item_Unready(self);
}

}  // namespace leaf

namespace leaf { void Store_Pair_With_Global_Base(void* out, std::int32_t value) { ::Store_Pair_With_Global_Base(out, value); } }  // 0x1404ad380
namespace leaf { void Remove_Pointer_And_Delete_Entry(void* self, void* item) { ::Remove_Pointer_And_Delete(self, item); } }  // 0x1404260d0

namespace leaf { void* Get_Entry_To_Out_Then_Slot0_Entry(void* self, void* out, std::uint32_t index) { return ::Get_Entry_To_Out_Then_Slot0(self, static_cast<void**>(out), index); } }  // 0x1405fcc10

float foundation::Vector_Length3(const float* value){return ::Vec3_Squared_Sum_Forward(const_cast<float*>(value));}
