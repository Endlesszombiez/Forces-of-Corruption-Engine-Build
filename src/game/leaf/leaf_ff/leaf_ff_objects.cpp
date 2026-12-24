#include "game/camera/tactical_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group ff: state-flag and pointer-slot routines on three game objects.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"

namespace leaf_ff {
namespace {

// Object whose state is a byte flag pair at +0x34a/+0x34b, a mode dword at
// +0x37c and three pointer slots (+0x318, +0x358, +0x388).
struct ModeOwner {
    std::uint8_t Unknown000[0x318];
    void* Pending_318;
    std::uint8_t Unknown320[0x34a - 0x320];
    std::uint8_t Flag_34A;
    std::uint8_t Flag_34B;
    std::uint8_t Unknown34C[0x358 - 0x34c];
    void* Target_358;
    std::uint8_t Unknown360[0x37c - 0x360];
    std::int32_t Mode_37C;
    std::uint8_t Unknown380[0x388 - 0x380];
    void* Pending_388;
};
static_assert(offsetof(ModeOwner, Pending_318) == 0x318);
static_assert(offsetof(ModeOwner, Flag_34A) == 0x34a);
static_assert(offsetof(ModeOwner, Flag_34B) == 0x34b);
static_assert(offsetof(ModeOwner, Target_358) == 0x358);
static_assert(offsetof(ModeOwner, Mode_37C) == 0x37c);
static_assert(offsetof(ModeOwner, Pending_388) == 0x388);

// ---- 0x1402c42d0 -----------------------------------------------------------
// Original name unknown (constructor-like initialiser, returns its argument).
// Sets a zero byte and count, allocates a self-linked 0x20-byte sentinel node
// and a 16-entry pointer table (0x80 bytes) whose entries all point at the
// sentinel. Field roles are inferred from the initialisation only.
struct SentinelTable {
    std::uint8_t Flag_00;
    std::uint8_t Unknown01[3];
    float Unit_04;
    void** Sentinel_08;
    std::uint64_t Count_10;
    void** Slots_Begin_18;
    void** Slots_End_20;
    void** Slots_Cap_28;
    std::uint64_t Limit_30;
    std::uint64_t Growth_38;
};
static_assert(sizeof(SentinelTable) == 0x40);
static_assert(offsetof(SentinelTable, Unit_04) == 0x04);
static_assert(offsetof(SentinelTable, Sentinel_08) == 0x08);
static_assert(offsetof(SentinelTable, Count_10) == 0x10);
static_assert(offsetof(SentinelTable, Slots_Begin_18) == 0x18);
static_assert(offsetof(SentinelTable, Limit_30) == 0x30);
static_assert(offsetof(SentinelTable, Growth_38) == 0x38);

SentinelTable* Init_Sentinel_Table(SentinelTable* self) {
    self->Flag_00 = 0;
    self->Unit_04 = 0.0f;
    self->Sentinel_08 = nullptr;
    self->Count_10 = 0;
    self->Slots_Begin_18 = nullptr;
    self->Slots_End_20 = nullptr;
    self->Slots_Cap_28 = nullptr;

    void** sentinel = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::size_t{0x20}));
    sentinel[0] = sentinel;
    sentinel[1] = sentinel;
    self->Sentinel_08 = sentinel;
    self->Limit_30 = 7;
    self->Growth_38 = 8;
    self->Unit_04 = 1.0f;

    void** slots = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::size_t{0x80}));
    self->Slots_Begin_18 = slots;
    self->Slots_End_20 = slots + 16;
    self->Slots_Cap_28 = slots + 16;
    for (void** entry = slots; entry != slots + 16; ++entry) {
        *entry = sentinel;
    }
    return self;
}

// ---- 0x1402cb780 -----------------------------------------------------------
// Original name unknown. True when the flag at +0x34a is exactly 1 and the
// mode at +0x37c is 3.
bool Flag_34A_Is_One_And_Mode_Is_Three(ModeOwner* self) {
    return self->Flag_34A == 1 && self->Mode_37C == 3;
}

// ---- 0x1402cbb00 -----------------------------------------------------------
// Original name unknown. Clears pending pointer +0x388 when it equals the
// argument. A non-null argument equal to pending pointer +0x318 is torn down
// through 0x1403a7bb0 (second argument 0) and that slot is cleared.
void Clear_Pending_Pointers_If_Equal(ModeOwner* self, void* pointer) {
    if (pointer == self->Pending_388) {
        self->Pending_388 = nullptr;
    }
    if (pointer != nullptr && pointer == self->Pending_318) {
        leaf::Update_Cinematic_Movement_Sounds(self->Pending_318, static_cast<std::uint8_t>(0));
        self->Pending_318 = nullptr;
    }
}

// ---- 0x1402cbc40 -----------------------------------------------------------
// Original name unknown. When the argument equals the target at +0x358, the
// mode is 3 and the flag at +0x34a is set, and 0x1402cda20 reports false, the
// target is cleared and the reset routine 0x1402cbb80 is tail-jumped to.
void Clear_Target_If_Mode_Three(ModeOwner* self, void* pointer) {
    if (pointer == self->Target_358 && self->Mode_37C == 3 && self->Flag_34A != 0) {
        // 0x1402cda20 takes only rcx (round 128); rdx is not read.
        if (!static_cast<bool>(leaf::Start_Next_Selected_Cinematic_AAY(self))) {
            self->Target_358 = nullptr;
            leaf::Reset_State_Block(self);
        }
    }
}

// ---- 0x1402cbc90 -----------------------------------------------------------
// Original name unknown. Clears the mode and flag, runs two helpers (the second
// is passed the boolean true in dl), sets the global byte at 0x140b27ee0 to 1
// and the global dword at 0x140b27ee4 to 5, and returns true.
bool Reset_Mode_And_Set_Global_State(ModeOwner* self) {
    self->Mode_37C = 0;
    self->Flag_34A = 0;
    static_cast<void>(leaf::Call_Helper_Then_True(self));
    leaf::Set_Tactical_Modal_Pause_XL(self, static_cast<char>(1));
    *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>() = 1;
    *audio::Primary_Sound_Manager_Field<std::int32_t,0x84>() = 5;
    return true;
}

// ---- 0x1402cbce0 -----------------------------------------------------------
// Original name unknown. True when both byte flags at +0x34a and +0x34b are
// non-zero.
bool Flags_34A_And_34B_Both_Set(ModeOwner* self) {
    return self->Flag_34A != 0 && self->Flag_34B != 0;
}

// ---- 0x1402cf880 -----------------------------------------------------------
// Original name unknown. Object with a value pair at +0x10/+0x14, a byte flag
// at +0x8c that forces mode 2 and tail-jumps, and a second byte flag at +0x10e
// choosing between a table at +0x148 and the global at 0x140a2a6f0. For a zero
// selector the pair is loaded from the chosen table (entry 7 into +0x14, entry
// 0 into +0x10). Every path ends by tail-jumping to 0x1402d0df0.
struct TableSelectOwner {
    std::uint8_t Unknown00[0x10];
    std::uint32_t Value_10;
    std::uint32_t Value_14;
    std::uint8_t Unknown18[0x8c - 0x18];
    std::uint8_t Flag_8C;
    std::uint8_t Unknown8D[0xa4 - 0x8d];
    std::int32_t Mode_A4;
    std::uint8_t UnknownA8[0x10e - 0xa8];
    std::uint8_t Flag_10E;
    std::uint8_t Unknown10F[0x148 - 0x10f];
    std::uint32_t* Table_148;
};
static_assert(offsetof(TableSelectOwner, Value_10) == 0x10);
static_assert(offsetof(TableSelectOwner, Value_14) == 0x14);
static_assert(offsetof(TableSelectOwner, Flag_8C) == 0x8c);
static_assert(offsetof(TableSelectOwner, Mode_A4) == 0xa4);
static_assert(offsetof(TableSelectOwner, Flag_10E) == 0x10e);
static_assert(offsetof(TableSelectOwner, Table_148) == 0x148);

// rdx at the tail jump is the entry rdx (flag path) or the table pointer;
// both are passed on, and the tail call's rax is returned (review fix).
std::uint64_t Select_Value_Table(TableSelectOwner* self, std::uintptr_t selector) {
    if (self->Flag_8C != 0) {
        self->Mode_A4 = 2;
        // 0x1402d0df0 reads only rcx and leaves residual rax.
        leaf::TacticalCameraControllerClass_Update_Transform_NX(self);
        return 0;
    }
    std::uint32_t* table = self->Flag_10E == 0 ? engine::camera::Tactical_Settings_As<std::uint32_t>(engine::camera::Tactical_Kind::Unlocked)
                                               : self->Table_148;
    if (static_cast<std::uint32_t>(selector) == 0) {
        self->Value_14 = table[7];
        self->Value_10 = table[0];
    }
    leaf::TacticalCameraControllerClass_Update_Transform_NX(self);
    return 0;
}

// ---- 0x1402bec70 -----------------------------------------------------------
// Original name unknown. When the child pointer at +0x40 is non-null, stores
// the two float arguments into the child at +0x30 and +0x34, calls 0x140141260
// on the child and tail-jumps to 0x1401417c0 with the child.
struct ChildValueObject {
    std::uint8_t Unknown00[0x30];
    float Value_30;
    float Value_34;
};
static_assert(offsetof(ChildValueObject, Value_34) == 0x34);

struct ChildHolder {
    std::uint8_t Unknown00[0x40];
    ChildValueObject* Child_40;
};
static_assert(offsetof(ChildHolder, Child_40) == 0x40);

void Set_Child_Values_And_Refresh(ChildHolder* self, float first, float second) {
    ChildValueObject* child = self->Child_40;
    if (child == nullptr) {
        return;
    }
    child->Value_30 = first;
    child->Value_34 = second;
    leaf::Dispatch_Box_Layout_By_Mode(child);
    leaf::Update_Camera_Frusta_QP(child);
}

}  // namespace
void Set_Child_Values_And_Refresh_Entry(void* self,float first,float second){Set_Child_Values_And_Refresh(static_cast<ChildHolder*>(self),first,second);}
bool Is_Cinematic_Mode_Three_Active(void* self){return Flag_34A_Is_One_And_Mode_Is_Three(static_cast<ModeOwner*>(self));}
void Clear_Pending_Pointers_If_Equal_Entry(void* self,void* pointer) { Clear_Pending_Pointers_If_Equal(static_cast<ModeOwner*>(self),pointer); }
bool Reset_Mode_And_Set_Global_State_Entry(void* self){return Reset_Mode_And_Set_Global_State(static_cast<ModeOwner*>(self));}
}  // namespace leaf_ff

REIMPL_REPLACE(0x1402c42d0, leaf_ff::Init_Sentinel_Table);
REIMPL_REPLACE(0x1402cb780, leaf_ff::Flag_34A_Is_One_And_Mode_Is_Three);
REIMPL_REPLACE(0x1402cbb00, leaf_ff::Clear_Pending_Pointers_If_Equal);
REIMPL_REPLACE(0x1402cbc40, leaf_ff::Clear_Target_If_Mode_Three);
REIMPL_REPLACE(0x1402cbc90, leaf_ff::Reset_Mode_And_Set_Global_State);
REIMPL_REPLACE(0x1402cbce0, leaf_ff::Flags_34A_And_34B_Both_Set);
REIMPL_REPLACE(0x1402cf880, leaf_ff::Select_Value_Table);
REIMPL_REPLACE(0x1402bec70, leaf_ff::Set_Child_Values_And_Refresh);
