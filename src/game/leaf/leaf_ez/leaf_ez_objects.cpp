#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group ez: object, record and timed-entry routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

namespace leaf_ez {
namespace {

// ---- 0x140371e30 -----------------------------------------------------------
// Original name unknown. Calls 0x140371be0 with its three arguments (the
// original leaves them untouched), then returns sqrt(x*x + y*y) of the two
// floats the pointers refer to after that call. The square root is a tail jump
// to 0x140776d48, so its float result is returned.
float Root_Of_Squares_After_Update(void* self, float* x, float* y) {
    leaf::Get_Type_Dimensions_YX(self, x, y);
    return foundation::Square_Root(*x * *x + *y * *y);
}

// ---- 0x140378cb0 / 0x140378d40 ---------------------------------------------
// Original names unknown. A vector of 24-byte timed entries (begin and end
// pointers). When it is not empty and 1.0 minus the fraction of its last entry
// is not greater than a random value from 0x1405324d0, the first entry of the
// position found by 0x140378b70 is removed through 0x1404c4770 and its qword
// at +8 is returned. Otherwise 0 is returned.
struct TimedEntry24 {
    std::uint64_t Unknown00;
    std::uint64_t Value_08;
    float Fraction_10;
    std::uint32_t Unknown14;
};
static_assert(sizeof(TimedEntry24) == 0x18);
static_assert(offsetof(TimedEntry24, Value_08) == 0x08);
static_assert(offsetof(TimedEntry24, Fraction_10) == 0x10);

struct TimedEntryVector {
    TimedEntry24* Begin_00;
    TimedEntry24* End_08;
};
static_assert(sizeof(TimedEntryVector) == 0x10);

std::uint64_t Take_Entry_If_Due(TimedEntryVector* vector) {
    TimedEntry24* begin = vector->Begin_00;
    const std::int64_t bytes = reinterpret_cast<std::intptr_t>(vector->End_08) - reinterpret_cast<std::intptr_t>(begin);
    const auto count = static_cast<std::int32_t>(bytes / 24);
    if (count == 0) {
        return 0;
    }
    const float last_fraction = begin[count - 1].Fraction_10;
    const float roll = leaf_h::Random_Unit();
    // "not greater than": a NaN in either value passes, as the original's
    // unordered jump does.
    if (1.0f - last_fraction > roll) {
        return 0;
    }
    alignas(8) std::uint8_t temp[0x20] = {};
    auto* entry = static_cast<TimedEntry24*>(static_cast<void*>(leaf::Select_Weighted_Record_QK(vector, temp)));
    const std::uint64_t value = entry->Value_08;
    leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(temp));
    return value;
}

struct TimedVectorOwner1D30 {
    std::uint8_t Unknown00[0x1d30];
    TimedEntryVector Vector_1D30;
};
static_assert(offsetof(TimedVectorOwner1D30, Vector_1D30) == 0x1d30);

struct TimedVectorOwner20B0 {
    std::uint8_t Unknown00[0x20b0];
    TimedEntryVector Vector_20B0;
};
static_assert(offsetof(TimedVectorOwner20B0, Vector_20B0) == 0x20b0);

std::uint64_t Take_Timed_Entry_1D30(void* self) {
    return Take_Entry_If_Due(&static_cast<TimedVectorOwner1D30*>(self)->Vector_1D30);
}

std::uint64_t Take_Timed_Entry_20B0(void* self) {
    return Take_Entry_If_Due(&static_cast<TimedVectorOwner20B0*>(self)->Vector_20B0);
}

// ---- 0x140379ae0 -----------------------------------------------------------
// Original name unknown. Copies the 24-byte records in [first, last) to dest,
// one record at a time from the front, and returns the end of the copied range.
// The record is six dwords; the original copies them as they are (no overlap
// handling).
struct Record24 {
    std::uint32_t Dword_00[6];
};
static_assert(sizeof(Record24) == 0x18);

Record24* Copy_Records_24(void*, const Record24* first, const Record24* last, Record24* dest) {
    Record24* out = dest;
    for (const Record24* it = first; it != last; ++it, ++out) {
        *out = *it;
    }
    return out;
}

// ---- 0x14037c980 -----------------------------------------------------------
// Original name unknown. For a non-null object argument: stores it at +0x10 of
// the owner when it differs, then stores the object's qword at +0x298 into the
// owner's +0x18. Does nothing for a null argument.
struct SelectedObjectOwner {
    std::uint8_t Unknown00[0x10];
    void* Object_10;
    void* Value_18;
};
static_assert(offsetof(SelectedObjectOwner, Object_10) == 0x10);
static_assert(offsetof(SelectedObjectOwner, Value_18) == 0x18);

struct ObjectWith298 {
    std::uint8_t Unknown00[0x298];
    void* Value_298;
};
static_assert(offsetof(ObjectWith298, Value_298) == 0x298);

void Set_Object_And_Value_298(void* self_void, void* object) {
    if (object == nullptr) {
        return;
    }
    auto* self = static_cast<SelectedObjectOwner*>(self_void);
    if (self->Object_10 != object) {
        self->Object_10 = object;
    }
    self->Value_18 = static_cast<ObjectWith298*>(object)->Value_298;
}

// ---- 0x14037cc10 / 0x14037cd80 / 0x14037cdc0 -------------------------------
// Original names unknown. Each returns whether 0x14037b580 (this, type, object,
// 0, 0, true) gives a positive result, for a non-null object when the owner's
// byte at +0x20 is not 1. Type 8 is 0x14037cc10; type 7 is 0x14037cd80. Type 7
// with 0x14037cdc0 also requires 0x14039a600(object) to be true.
struct FlaggedOwner {
    std::uint8_t Unknown00[0x20];
    std::uint8_t Flag_20;
};
static_assert(offsetof(FlaggedOwner, Flag_20) == 0x20);

// Forwards to 0x14037b580, whose six arguments are (this, int type, object,
// arg4, arg5 as a qword, arg6 as a byte flag); a positive int means yes.
std::int32_t Call_Typed_Object(void* self, std::int32_t type, void* object, void* arg4, std::uintptr_t arg5,
                               bool arg6) {
    return static_cast<std::int32_t>(leaf::Execute_Matching_Abilities_AAC(self, type, object, arg4, reinterpret_cast<std::uint8_t*>(arg5), arg6));
}

bool Object_Typed_Check_8(void* self_void, void* object) {
    if (object == nullptr || static_cast<FlaggedOwner*>(self_void)->Flag_20 == 1) {
        return false;
    }
    return Call_Typed_Object(self_void, 8, object, nullptr, 0, true) > 0;
}

bool Object_Typed_Check_7(void* self_void, void* object) {
    if (object == nullptr || static_cast<FlaggedOwner*>(self_void)->Flag_20 == 1) {
        return false;
    }
    return Call_Typed_Object(self_void, 7, object, nullptr, 0, true) > 0;
}

bool Object_Typed_Check_7_If_Kind(void* self_void, void* object) {
    if (object == nullptr || static_cast<FlaggedOwner*>(self_void)->Flag_20 == 1) {
        return false;
    }
    if (!gameobject::Has_Type_Flags_13_14(static_cast<GameObjectClass*>(object))) {
        return false;
    }
    return Call_Typed_Object(self_void, 7, object, nullptr, 0, true) > 0;
}

// ---- 0x14037d160 -----------------------------------------------------------
// Original name unknown. Returns false when the owner's byte at +0x20 is 1.
// Otherwise a local 0x20-byte temporary is built (0x14048c760), holds the
// qword argument at +0 and the bool argument at +0x12, is passed as arg4 of
// 0x14037b580 with type 10 (object, 0 as arg5, false as arg6), and is destroyed
// (0x14048c8b0). Returns whether that call is positive.
struct BoolTemp20 {
    void* Value_00;
    std::uint8_t Unknown08[0x0a];
    bool Flag_12;
    std::uint8_t Unknown13[0x0d];
};
static_assert(sizeof(BoolTemp20) == 0x20);
static_assert(offsetof(BoolTemp20, Flag_12) == 0x12);

bool Object_Typed_Check_10_With_Temp(void* self_void, void* object, std::uintptr_t value, bool flag) {
    if (static_cast<FlaggedOwner*>(self_void)->Flag_20 == 1) {
        return false;
    }
    // The record is zeroed first (0x14048c760 does this and returns its
    // argument; 0x14048c8b0 zeroes it again when it is destroyed, which is not
    // observable on a stack temporary, so it is not repeated here).
    BoolTemp20 temp{};
    temp.Value_00 = reinterpret_cast<void*>(value);
    temp.Flag_12 = flag;
    return Call_Typed_Object(self_void, 10, object, &temp, 0, false) > 0;
}

// ---- 0x14037d660 -----------------------------------------------------------
// Original name unknown. For a non-null object whose slot 3 (vtable +0x18)
// returns a positive count: reads the int32 at +0x10 of the global at
// 0x140b15418 (0 when that pointer is null) clamped to be non-negative, asks
// 0x1401ffb40 for a token over [start, start + count) against the global at
// 0x140a13e24, and passes that token to 0x14037dc10 with the owner and object.
struct Lookup10 {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(Lookup10, Value_10) == 0x10);

void Dispatch_By_Object_Count(void* self, void* object) {
    if (object == nullptr) {
        return;
    }
    void** vtable = *static_cast<void***>(object);
    const auto count = reinterpret_cast<std::int32_t (*)(void*)>(vtable[3])(object);
    if (count <= 0) {
        return;
    }
    std::int32_t start = 0;
    Lookup10* lookup = *engine::modes::Manager_Field<Lookup10*,0x38>();
    if (lookup != nullptr) {
        start = lookup->Value_10;
    }
    if (start < 0) {
        start = 0;
    }
    const auto end = static_cast<std::int32_t>(static_cast<std::uint32_t>(start) + static_cast<std::uint32_t>(count));
    // 0x1401ffb40 is recovered as foundation::random_integer; its state is the
    // global at 0x140a13e24.
    const auto token = static_cast<std::uint32_t>(
        foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), start, end));
    leaf::Set_Event_Value_UB(self, object, token);
}

// ---- 0x140380170 -----------------------------------------------------------
// Original name unknown. Replaces the object at +0x140 of the owner with the
// argument: nothing happens for a null argument or the same object. Otherwise
// the old object (if any) gets its slot 1, the new one is stored, and the new
// object gets its slot 0. Both slots take the object as their only argument.
struct ReferenceOwner {
    std::uint8_t Unknown00[0x140];
    void* Object_140;
};
static_assert(offsetof(ReferenceOwner, Object_140) == 0x140);

void Replace_Object_140(void* self_void, void* object) {
    if (object == nullptr) {
        return;
    }
    auto* self = static_cast<ReferenceOwner*>(self_void);
    void* old = self->Object_140;
    if (old == object) {
        return;
    }
    if (old != nullptr) {
        void** old_vtable = *static_cast<void***>(old);
        reinterpret_cast<void (*)(void*)>(old_vtable[1])(old);
    }
    self->Object_140 = object;
    void** new_vtable = *static_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(new_vtable[0])(object);
}

}  // namespace
}  // namespace leaf_ez

REIMPL_REPLACE(0x140371e30, leaf_ez::Root_Of_Squares_After_Update);
REIMPL_REPLACE(0x140378cb0, leaf_ez::Take_Timed_Entry_1D30);
REIMPL_REPLACE(0x140378d40, leaf_ez::Take_Timed_Entry_20B0);
REIMPL_REPLACE(0x140379ae0, leaf_ez::Copy_Records_24);
REIMPL_REPLACE(0x14037c980, leaf_ez::Set_Object_And_Value_298);
REIMPL_REPLACE(0x14037cc10, leaf_ez::Object_Typed_Check_8);
REIMPL_REPLACE(0x14037cd80, leaf_ez::Object_Typed_Check_7);
REIMPL_REPLACE(0x14037cdc0, leaf_ez::Object_Typed_Check_7_If_Kind);
REIMPL_REPLACE(0x14037d160, leaf_ez::Object_Typed_Check_10_With_Temp);
REIMPL_REPLACE(0x14037d660, leaf_ez::Dispatch_By_Object_Count);
REIMPL_REPLACE(0x140380170, leaf_ez::Replace_Object_140);

namespace leaf {
bool Object_Typed_Check_8(void* self, void* object) { return leaf_ez::Object_Typed_Check_8(self, object); }  // 0x14037cc10
bool Object_Typed_Check_7(void* self, void* object) { return leaf_ez::Object_Typed_Check_7(self, object); }  // 0x14037cd80
bool Object_Typed_Check_7_If_Kind(void* self, void* object) { return leaf_ez::Object_Typed_Check_7_If_Kind(self, object); }  // 0x14037cdc0
}  // namespace leaf
