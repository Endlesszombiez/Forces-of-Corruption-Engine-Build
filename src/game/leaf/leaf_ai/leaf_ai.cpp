#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_ai/partner_limit.hpp"
#include "game/players/credit_queues.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group ai: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <limits>

#include "core/hook.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"

namespace collision {
// Recovered at 0x14039a5b0 (speed_services.cpp); declared here to call it directly.
bool Object_Component_State_Is_Seven(void* object);
}  // namespace collision

namespace {

// Truncates like cvttss2si with a 64-bit destination: NaN and values outside
// the int64 range give the "integer indefinite" value 0x8000000000000000.
std::int64_t Truncate_Float_To_Int64(float value) {
    constexpr float kTwo63 = 9223372036854775808.0f;
    if (value >= -kTwo63 && value < kTwo63) {
        return static_cast<std::int64_t>(value);
    }
    return std::numeric_limits<std::int64_t>::min();
}

// ---- 0x140268f80 ------------------------------------------------------------
// Original name unknown. Copies the int32 pair at +0x60 to *first and the pair
// at +0x68 to *second; each output is skipped when its pointer is null.
struct PairsAt60 {
    std::uint8_t Pad0[0x60];
    std::int32_t First_60;
    std::int32_t Second_64;
    std::int32_t Third_68;
    std::int32_t Fourth_6c;
};
static_assert(offsetof(PairsAt60, First_60) == 0x60);
static_assert(offsetof(PairsAt60, Third_68) == 0x68);
static_assert(offsetof(PairsAt60, Fourth_6c) == 0x6c);

void Copy_Pairs_60_And_68(void* self, std::int32_t* first, std::int32_t* second) {
    auto* obj = static_cast<PairsAt60*>(self);
    if (first != nullptr) {
        first[0] = obj->First_60;
        first[1] = obj->Second_64;
    }
    if (second != nullptr) {
        second[0] = obj->Third_68;
        second[1] = obj->Fourth_6c;
    }
}
REIMPL_REPLACE(0x140268f80, Copy_Pairs_60_And_68);

// ---- 0x140271700 ------------------------------------------------------------
// Original name unknown. Clears the byte at +0x1d, then calls 0x140265560 with
// the pointer at +0x10 as the object, rdx and r8 zero, r9 the low byte of the
// third argument, and the float arguments and a zero int on the stack. Returns
// the callee's rax.
struct Obj1d {
    std::uint8_t Pad0[0x10];
    void* Target_10;
    std::uint8_t Pad18[5];
    std::uint8_t Flag_1d;
};
static_assert(offsetof(Obj1d, Target_10) == 0x10);
static_assert(offsetof(Obj1d, Flag_1d) == 0x1d);

std::uint64_t Clear_Flag_1d_And_Call_265560(void* self, float arg2, std::uint8_t arg3,
                                            float arg4, float arg5) {
    auto* obj = static_cast<Obj1d*>(self);
    obj->Flag_1d = 0;
    return static_cast<std::uint64_t>(leaf::Set_Model_Animation_State_RO(obj->Target_10, std::int32_t{0},
                                       std::uint32_t{0}, static_cast<std::uint32_t>(arg3),
                                       arg4, arg5, arg2, std::int32_t{0}));
}
REIMPL_REPLACE(0x140271700, Clear_Flag_1d_And_Call_265560);

// ---- 0x140285dc0 (leaf::) ---------------------------------------------------
// Original name unknown. Clears the list whose head pointer is at self->+0.
// Cuts the last node's link, destroys each node's element at +0x20 through
// 0x1404ad530 and frees the 0x40-byte node, then makes the head self-linked
// and sets the size at +8 to zero. The same walk appears as statics::Destroy_List.
struct ListNode {
    ListNode* Next_0;
    ListNode* Prev_8;
    std::uint8_t Pad10[0x10];
    std::uint8_t Element_20[0x20];
};
static_assert(sizeof(ListNode) == 0x40);
static_assert(offsetof(ListNode, Element_20) == 0x20);

struct ListOwner {
    ListNode* Head_0;
    std::uint64_t Size_8;
};
static_assert(offsetof(ListOwner, Size_8) == 0x8);

// ---- 0x1405b0110 (leaf::) ---------------------------------------------------
// Original name unknown. Returns true when `value` is one of the int32 entries
// of the array at +0x80, which holds +0x88 entries.
struct IntList {
    std::uint8_t Pad0[0x80];
    std::int32_t* Items_80;
    std::int32_t Count_88;
};
static_assert(offsetof(IntList, Items_80) == 0x80);
static_assert(offsetof(IntList, Count_88) == 0x88);

// ---- 0x1404b7260 (leaf::) ---------------------------------------------------
// Original name unknown. Arms a timer when neither flag at +0x2e2 / +0x2e3 is
// set and the id at +0x2f4 is not -1. Takes `scale` (0 becomes 0.1f), stores
// the global base value (int at +0x10 of the object at 0x140b15418, or 0) at
// +0x2e8, and stores base + (int)(float(*0x140b0a340) * scale) at +0x2ec.
struct TimerState {
    std::uint8_t Pad0[0x2e2];
    std::uint8_t Armed_2e2;
    std::uint8_t Busy_2e3;
    std::uint8_t Pad2e4[4];
    std::int32_t Base_2e8;
    std::int32_t Due_2ec;
    std::uint8_t Pad2f0[4];
    std::int32_t Id_2f4;
    std::int32_t Stamp_2f8;
};
static_assert(offsetof(TimerState, Armed_2e2) == 0x2e2);
static_assert(offsetof(TimerState, Base_2e8) == 0x2e8);
static_assert(offsetof(TimerState, Due_2ec) == 0x2ec);
static_assert(offsetof(TimerState, Id_2f4) == 0x2f4);
static_assert(offsetof(TimerState, Stamp_2f8) == 0x2f8);

struct TimerGlobal {
    std::uint8_t Pad0[0x10];
    std::int32_t Int_10;
};
static_assert(offsetof(TimerGlobal, Int_10) == 0x10);

// ---- 0x140496730 (leaf::) ---------------------------------------------------
// Original name unknown. Sets the float at +0 to zero, the pointer at +0x8 and
// the qword at +0x10 to zero, then allocates a 0x38-byte node that links to
// itself and stores it at +0x8. Zeroes the block at +0x18 to +0x30, sets the
// qwords at +0x30 and +0x38 to 7 and 8, sets +0 to 1.0f and calls
// 0x140048250(block, 0x10, node). Returns self.
struct RingObject {
    float Scale_0;
    std::uint8_t Pad4[4];
    void* Node_8;
    std::uint64_t Zero_10;
    std::uint8_t Block_18[0x18];
    std::uint64_t Seven_30;
    std::uint64_t Eight_38;
};
static_assert(sizeof(RingObject) == 0x40);
static_assert(offsetof(RingObject, Node_8) == 0x8);
static_assert(offsetof(RingObject, Block_18) == 0x18);
static_assert(offsetof(RingObject, Seven_30) == 0x30);

struct RingNode {
    void* Next_0;
    void* Prev_8;
};

// ---- 0x1405ca430 ------------------------------------------------------------
// Original name unknown. Takes the owner at this->+0x28 and returns the float
// from 0x1403728f0(owner->+0x298, owner) as the limit. When the subobject at
// owner->+0x2b0->+0xa8 (or owner->+0xa8 when +0x2b0 is null) has a pointer at
// +0x1f0 whose flags object (0x14041af10) has bit 1 of +0x48 set and a
// non-null +0x28, returns min(0x14041b440(pointer) * 0.5, limit) with the
// x86 minss operand order. Otherwise returns the limit.
struct Holder28 {
    std::uint8_t Pad0[0x28];
    struct Owner28* Owner_28;
};
static_assert(offsetof(Holder28, Owner_28) == 0x28);

struct SubA8 {
    std::uint8_t Pad0[0x1f0];
    void* Ptr_1f0;
};
static_assert(offsetof(SubA8, Ptr_1f0) == 0x1f0);

struct Owner28 {
    std::uint8_t Pad0[0xa8];
    SubA8* Sub_a8;
    std::uint8_t Pad_b0[0x298 - 0xb0];
    void* Ptr_298;
    std::uint8_t Pad_2a0[0x2b0 - 0x2a0];
    Owner28* Other_2b0;
};
static_assert(offsetof(Owner28, Sub_a8) == 0xa8);
static_assert(offsetof(Owner28, Ptr_298) == 0x298);
static_assert(offsetof(Owner28, Other_2b0) == 0x2b0);

struct FlagsObject {
    std::uint8_t Pad0[0x28];
    void* Ptr_28;
    std::uint8_t Pad_30[0x48 - 0x30];
    std::uint32_t Flags_48;
};
static_assert(offsetof(FlagsObject, Ptr_28) == 0x28);
static_assert(offsetof(FlagsObject, Flags_48) == 0x48);

// ---- 0x14061df80 -----------------------------------------------------------
// Original name unknown. True for the kinds 3, 4, 0x15, 0x16, 0x17 and 0x18.
// The first argument is unused.
bool Is_Kind_3_4_Or_15_To_18(void*, std::int32_t kind) {
    switch (kind) {
        case 3:
        case 4:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            return true;
        default:
            return false;
    }
}
REIMPL_REPLACE(0x14061df80, Is_Kind_3_4_Or_15_To_18);

// ---- 0x14062c3d0 ------------------------------------------------------------
// Original name unknown. Returns 0x140372560(owner->+0x298) and multiplies it
// by the float global at 0x140b16d0c when 0x14039a5b0(owner) is nonzero, where
// owner is this->+0x28.
float Scale_By_Global_When_Flagged(void* self) {
    auto* holder = static_cast<Holder28*>(self);
    Owner28* owner = holder->Owner_28;
    float value = leaf::Scaled_Field_38C_By_Mode(owner->Ptr_298);
    if (collision::Object_Component_State_Is_Seven(owner)) {
        value = value * *engine::config::Game_Constants_Field<float,0x150c>();
    }
    return value;
}
REIMPL_REPLACE(0x14062c3d0, Scale_By_Global_When_Flagged);

// ---- 0x1406490d0 ------------------------------------------------------------
// Original name unknown. Calls 0x1403711c0(this->+0x88, 0), converts its eax
// to float and tail-calls 0x140692cc0 with the pointer at
// this->+0xa0->+0xf0->+0x88 as first argument and that float as second.
// Returns the callee's rax.
struct Holder2 {
    std::uint8_t Pad0[0x88];
    void* Target_88;
    std::uint8_t Pad90[0xa0 - 0x90];
    struct Mid2* Mid_a0;
};
static_assert(offsetof(Holder2, Target_88) == 0x88);
static_assert(offsetof(Holder2, Mid_a0) == 0xa0);

struct Mid2 {
    std::uint8_t Pad0[0xf0];
    struct Node2* Node_f0;
};
static_assert(offsetof(Mid2, Node_f0) == 0xf0);

struct Node2 {
    std::uint8_t Pad0[0x88];
    void* Value_88;
};
static_assert(offsetof(Node2, Value_88) == 0x88);

std::uint64_t Forward_Counter_To_Node(void* self) {
    auto* obj = static_cast<Holder2*>(self);
    const auto counter = static_cast<std::int32_t>(
        static_cast<std::uint64_t>(leaf::Get_Type_Cost_VS(obj->Target_88, nullptr)));
    const float value = static_cast<float>(counter);
    return static_cast<std::uint64_t>(leaf::Clamped_Quotient_Or_Default(obj->Mid_a0->Node_f0->Value_88, value));
}
REIMPL_REPLACE(0x1406490d0, Forward_Counter_To_Node);

}  // namespace

// ---- 0x1405b0110 (leaf::) ---------------------------------------------------
bool leaf::Int_Array_Contains(void* self, std::int32_t value) {
    auto* list = static_cast<IntList*>(self);
    for (std::int32_t i = 0; i < list->Count_88; ++i) {
        if (list->Items_80[i] == value) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1405b0110, leaf::Int_Array_Contains);

// ---- 0x1404b7260 (leaf::) ---------------------------------------------------
bool leaf::Start_Scaled_Timer(void* self, float scale) {
    auto* timer = static_cast<TimerState*>(self);
    if (timer->Armed_2e2 == 1 || timer->Busy_2e3 == 1 || timer->Id_2f4 == -1) {
        return false;
    }
    timer->Busy_2e3 = 1;
    timer->Stamp_2f8 = -1;
    if (scale == 0.0f) {
        scale = 0.1f;  // 0x3dcccccd at 0x1408007b4
    }
    std::int32_t base = 0;
    auto* global = *engine::modes::Manager_Field<TimerGlobal*,0x38>();
    if (global != nullptr) {
        base = global->Int_10;
    }
    timer->Base_2e8 = base;
    const float product = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * scale;
    // The sum is taken modulo 2^32 (add eax, edx).
    const auto truncated = static_cast<std::uint32_t>(Truncate_Float_To_Int64(product));
    timer->Due_2ec = static_cast<std::int32_t>(truncated + static_cast<std::uint32_t>(base));
    return true;
}
REIMPL_REPLACE(0x1404b7260, leaf::Start_Scaled_Timer);

// ---- 0x140496730 (leaf::) ---------------------------------------------------
void* leaf::Init_Ring_Object(void* self) {return engine::players::credits::Construct_Ring(self);}
REIMPL_REPLACE(0x140496730, leaf::Init_Ring_Object);

// ---- 0x140285dc0 (leaf::) ---------------------------------------------------

// ---- 0x1405ca430 ------------------------------------------------------------
namespace {

float Clamp_To_Half_Of_Partner_Limit(void* self) {
    auto* holder = static_cast<Holder28*>(self);
    Owner28* owner = holder->Owner_28;
    SubA8* sub = owner->Other_2b0 != nullptr ? owner->Other_2b0->Sub_a8 : owner->Sub_a8;
    const float limit = static_cast<float>(leaf::Object_Type_Mode_Scale_OQ(owner->Ptr_298, owner));
    if (sub->Ptr_1f0 != nullptr) {
        auto* flags = static_cast<FlagsObject*>(
            foundation::Last_Movement_Command(static_cast<std::uint8_t*>(sub->Ptr_1f0)));
        if (((flags->Flags_48 >> 1) & 1) != 0 && flags->Ptr_28 != nullptr) {
            const float half = static_cast<float>(tiny::Get_Float_Field<0x21c>(sub->Ptr_1f0)) * 0.5f;
            // minss xmm0, xmm6: the first operand wins only when it is smaller.
            return half < limit ? half : limit;
        }
    }
    return limit;
}
REIMPL_REPLACE(0x1405ca430, Clamp_To_Half_Of_Partner_Limit);

}  // namespace
namespace leaf { std::uint64_t Clear_Target_Flag_LK_Entry(void* self, float value, std::uint8_t enabled, float zero, float scale) { return ::Clear_Flag_1d_And_Call_265560(self, value, enabled, zero, scale); } }  // 0x140271700

namespace leaf {
float Clamp_To_Half_Of_Partner_Limit(void* self) { return ::Clamp_To_Half_Of_Partner_Limit(self); }
}
