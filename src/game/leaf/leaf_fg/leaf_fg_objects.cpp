#include "leaf_api_fg.hpp"
#include "game/config/game_constants.hpp"
// Leaf group fg: object, record and vector routines. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"

namespace leaf_fg {
namespace {

// ---- 0x1402d07b0 -----------------------------------------------------------
// Original name unknown. Does nothing unless the three int slots at +0x9c, +0xa0
// and +0xa4 are all zero. Then one slot is set to 2: +0x9c when the int at +0x88
// is 0, +0xa0 when it is 1, otherwise +0xa4. After that 0x14025fb10(2) runs and
// the routine tail-calls 0x14013eba0 with 0.25f (the constant at 0x1408054d0).
struct SlotModeOwner {
    std::uint8_t Unknown00[0x88];
    std::int32_t Mode_88;
    std::uint8_t Unknown8c[0x10];
    std::int32_t Slot_9c;
    std::int32_t Slot_a0;
    std::int32_t Slot_a4;
};
static_assert(offsetof(SlotModeOwner, Mode_88) == 0x88);
static_assert(offsetof(SlotModeOwner, Slot_9c) == 0x9c);
static_assert(offsetof(SlotModeOwner, Slot_a0) == 0xa0);
static_assert(offsetof(SlotModeOwner, Slot_a4) == 0xa4);

void Set_Slot_Mode_Once_And_Signal(void* self) {
    auto* owner = static_cast<SlotModeOwner*>(self);
    if (owner->Slot_9c != 0 || owner->Slot_a4 != 0 || owner->Slot_a0 != 0) {
        return;
    }
    if (owner->Mode_88 == 0) {
        owner->Slot_9c = 2;
    } else if (owner->Mode_88 == 1) {
        owner->Slot_a0 = 2;
    } else {
        owner->Slot_a4 = 2;
    }
    leaf::Set_Global_Mode_RV(std::int32_t{2});
    leaf::Set_Object_Float34_TF(0.25f);
}
REIMPL_REPLACE(0x1402d07b0, leaf_fg::Set_Slot_Mode_Once_And_Signal);

// ---- 0x1402d2830 ----------------------------------------------------------
// Original name unknown. When the byte at +0 is set, the signed counter at +4 is
// incremented and then clamped to 0 if it is not positive. The increment wraps
// as the original's 32-bit inc does.
struct EnabledCounter {
    std::uint8_t Enabled_00;
    std::uint8_t Unknown01[3];
    std::int32_t Count_04;
};
static_assert(sizeof(EnabledCounter) == 8);
static_assert(offsetof(EnabledCounter, Count_04) == 0x04);

void Enabled_Counter_Increment_Clamped(void* self) {
    auto* counter = static_cast<EnabledCounter*>(self);
    if (counter->Enabled_00 == 0) {
        return;
    }
    auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(counter->Count_04) + 1U);
    if (next <= 0) {
        next = 0;
    }
    counter->Count_04 = next;
}
REIMPL_REPLACE(0x1402d2830, leaf_fg::Enabled_Counter_Increment_Clamped);

// ---- 0x1402dd5a0 ----------------------------------------------------------
// Original name unknown. Appends a copy of a 40-byte record to a
// DynamicVectorClass of such records and returns true. When the vector is full
// (count >= 31-bit capacity) it first grows through 0x140303cf0(self, new_cap,
// 0, 1), where new_cap = capacity + max(capacity / 10, 10). capacity / 10 is
// computed from the 0x66666667 multiply (the signed high half, shifted right 2,
// plus 1 when negative), as the original does.
struct Record40 {
    std::uint8_t Bytes[0x28];
};
static_assert(sizeof(Record40) == 0x28);

bool Dynamic_Vector_Add_Record40(void* self, const Record40* item) {
    auto* vector = static_cast<DynamicVectorClass<Record40>*>(self);
    const std::int32_t capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        const std::int64_t product = static_cast<std::int64_t>(std::int32_t{0x66666667}) * capacity;
        auto tenth = static_cast<std::int32_t>(product >> 32);
        tenth >>= 2;
        tenth += static_cast<std::int32_t>(static_cast<std::uint32_t>(tenth) >> 31);
        if (tenth < 10) {
            tenth = 10;
        }
        const auto new_capacity = static_cast<std::uint32_t>(tenth) + static_cast<std::uint32_t>(capacity);
        leaf::Resize_Record40_PC(self, new_capacity, false, true);
    }
    vector->Vector[vector->ActiveCount] = *item;
    ++vector->ActiveCount;
    return true;
}
REIMPL_REPLACE(0x1402dd5a0, leaf_fg::Dynamic_Vector_Add_Record40);

// ---- 0x1402f6280 ----------------------------------------------------------
// Original name unknown. Returns 0 unless the byte at +0x20b3 is 1. Otherwise
// asks 0x1402fbc70(self, position copy, &result) about the two-float position
// the argument points to. When that returns 1, result is non-null and the int at
// +0xa8 of the result is 0xf1, the routine returns 4. Otherwise 0.
struct PointQueryOwner {
    std::uint8_t Unknown00[0x20b3];
    std::uint8_t Enabled_20b3;
};
static_assert(offsetof(PointQueryOwner, Enabled_20b3) == 0x20b3);

struct PointQueryObject {
    std::uint8_t Unknown00[0xa8];
    std::int32_t Kind_a8;
};
static_assert(offsetof(PointQueryObject, Kind_a8) == 0xa8);

struct FloatPair {
    float X;
    float Y;
};
static_assert(sizeof(FloatPair) == 8);

std::int32_t Point_Query_Object_Kind_F1(void* self, const FloatPair* position) {
    auto* owner = static_cast<PointQueryOwner*>(self);
    if (owner->Enabled_20b3 != 1) {
        return 0;
    }
    FloatPair pair = *position;
    std::uint64_t result = 0;
    if (static_cast<std::uint8_t>(leaf::Select_Mouse_Widget_XP(self, reinterpret_cast<const float*>(&pair), reinterpret_cast<void**>(&result))) != 1) {
        return 0;
    }
    if (result == 0) {
        return 0;
    }
    auto* object = reinterpret_cast<PointQueryObject*>(result);
    if (object->Kind_a8 != 0xf1) {
        return 0;
    }
    return 4;
}
REIMPL_REPLACE(0x1402f6280, leaf_fg::Point_Query_Object_Kind_F1);

// ---- 0x1402f8c90 ----------------------------------------------------------
// Original name unknown. Ten 0x68-byte records start at +0x2288. Each holds an
// object pointer at +0, an active byte at +8, an int at +0xc and a byte at
// +0x28. For every active record, unless the argument is 0 and the int at +0xc
// is 1, the object is passed to Set_Flag_Pair(object, true) and the record's
// active byte and +0x28 byte are cleared. The original also tests the address of
// the record (never null), so that test has no effect and is not repeated.
struct Record68 {
    void* Object_00;
    std::uint8_t Active_08;
    std::uint8_t Unknown09[3];
    std::int32_t Kind_0c;
    std::uint8_t Unknown10[0x18];
    std::uint8_t Flag_28;
    std::uint8_t Unknown29[0x3f];
};
static_assert(sizeof(Record68) == 0x68);
static_assert(offsetof(Record68, Kind_0c) == 0x0c);
static_assert(offsetof(Record68, Flag_28) == 0x28);

struct RecordTableOwner {
    std::uint8_t Unknown00[0x2288];
    Record68 Records_2288[10];
};
static_assert(offsetof(RecordTableOwner, Records_2288) == 0x2288);

void Deactivate_Records_Notify_Owners(void* self, std::uint8_t all) {
    auto* owner = static_cast<RecordTableOwner*>(self);
    for (auto& record : owner->Records_2288) {
        if (record.Active_08 == 0) {
            continue;
        }
        if (all == 0 && record.Kind_0c == 1) {
            continue;
        }
        leaf::Set_Flag_Pair(record.Object_00, true);
        record.Active_08 = 0;
        record.Flag_28 = 0;
    }
}
REIMPL_REPLACE(0x1402f8c90, leaf_fg::Deactivate_Records_Notify_Owners);

// ---- 0x140300dc0 ----------------------------------------------------------
// Original name unknown. When the byte at +0x2699 is 0 and the int at +0x26a0 is
// not positive, the pointer at +0xff0 is passed to 0x14025c8c0 (tail call) if it
// is non-null. Otherwise nothing happens.
struct ReleasePointerOwner {
    std::uint8_t Unknown00[0xff0];
    void* Pointer_ff0;
    std::uint8_t Unknown_ff8[0x2699 - 0xff8];
    std::uint8_t Flag_2699;
    std::uint8_t Unknown269a[0x26a0 - 0x269a];
    std::int32_t Count_26a0;
};
static_assert(offsetof(ReleasePointerOwner, Pointer_ff0) == 0xff0);
static_assert(offsetof(ReleasePointerOwner, Flag_2699) == 0x2699);
static_assert(offsetof(ReleasePointerOwner, Count_26a0) == 0x26a0);

void Release_Pointer_If_Idle(void* self) {
    auto* owner = static_cast<ReleasePointerOwner*>(self);
    if (owner->Flag_2699 != 0) {
        return;
    }
    if (owner->Count_26a0 > 0) {
        return;
    }
    void* object = owner->Pointer_ff0;
    if (object == nullptr) {
        return;
    }
    leaf::Draw_All_Group_Members_UB(object);
}
REIMPL_REPLACE(0x140300dc0, leaf_fg::Release_Pointer_If_Idle);

// ---- 0x1402dccf0 ----------------------------------------------------------
// Original name unknown; rcx is not read. Let G be the int at 0x140b279f0. When
// G + 0x1a4 is below 0x1a5 nothing happens. Otherwise every id from 0x1a5 to
// G + 0x1a4 (the bound is read again on each step) is looked up with
// Global_Table72_Value (0x140347b50). When the object is non-null and the low 32
// bits of Root_Slot(object, 0) (0x14034c770) equal the argument, 0x140346ea0 is
// called with the object.
void Apply_To_Ids_Matching_Value(void* /*rcx: not read by the original*/, std::int32_t value) {
    auto bound = [] {
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::config::Game_Constants_Field<std::int32_t,0x121f0>()) +
                                         0x1a4U);
    };
    if (bound() < 0x1a5) {
        return;
    }
    for (std::int32_t id = 0x1a5; id <= bound(); ++id) {
        const std::uint64_t raw = leaf_c::Global_Table72_Value(id);
        if (raw == 0) {
            continue;
        }
        auto* object = reinterpret_cast<leaf_c::ParentSlotNode*>(raw);
        if (static_cast<std::int32_t>(leaf_c::Root_Slot(object, 0)) == value) {
            leaf::Dispatch_Ability_Control_ZD(object);
        }
    }
}
REIMPL_REPLACE(0x1402dccf0, leaf_fg::Apply_To_Ids_Matching_Value);

}  // namespace
void Draw_Idle_Group(void* self){Release_Pointer_If_Idle(self);}
}  // namespace leaf_fg

namespace leaf_fg {void Increment_Enabled_Counter_Clamped(void* self){Enabled_Counter_Increment_Clamped(self);}}
