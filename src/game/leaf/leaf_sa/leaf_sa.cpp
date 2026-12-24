#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/input/keyboard_state.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/fill_rect.hpp"
#include "game/input/ime_state_access.hpp"
#include "game/render/scene_object_lists.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown. Layouts follow the field accesses in the assigned disassembly.
struct EffectOwner {
    std::uint8_t Padding_0[0x68];
    void* Effect;
};
static_assert(offsetof(EffectOwner, Effect) == 0x68);
struct FloatAccumulator {
    std::uint8_t Padding_0[0x2c];
    float Value;
};
static_assert(offsetof(FloatAccumulator, Value) == 0x2c);
struct Link {
    Link* Next;
};
static_assert(offsetof(Link, Next) == 0x0);
struct LinkOwner {
    std::uint8_t Padding_0[0x18];
    Link* Current;
};
static_assert(offsetof(LinkOwner, Current) == 0x18);
struct FlagRecord {
    std::uint8_t Padding_0[0x8];
    std::uint8_t Enabled;
};
static_assert(offsetof(FlagRecord, Enabled) == 0x8);
struct FlagOwner {
    std::uint8_t Padding_0[0x58];
    FlagRecord* Record;
};
static_assert(offsetof(FlagOwner, Record) == 0x58);
struct FlagProxy {
    void* Target;
    std::uint8_t Padding_8[0x514];
    std::uint8_t Enabled;
};
static_assert(offsetof(FlagProxy, Target) == 0x0);
static_assert(offsetof(FlagProxy, Enabled) == 0x51c);
struct MovementType {
    std::uint8_t Padding_0[0x380];
    float Speed;
};
static_assert(offsetof(MovementType, Speed) == 0x380);
struct AttachmentOwner {
    std::uint8_t Padding_0[0x2a0];
    void* Attachment;
    std::uint8_t Padding_680[0xf7];
    std::uint8_t NeedsUpdate;
};
static_assert(offsetof(AttachmentOwner, Attachment) == 0x2a0);
static_assert(offsetof(AttachmentOwner, NeedsUpdate) == 0x39f);
struct DwordPairOwner {
    std::uint8_t Padding_0[0x48];
    std::uint32_t First;
    std::uint32_t Second;
};
static_assert(offsetof(DwordPairOwner, First) == 0x48);
static_assert(offsetof(DwordPairOwner, Second) == 0x4c);
struct BehaviorFlag {
    std::uint8_t Padding_0[0x7d];
    std::uint8_t Enabled;
};
static_assert(offsetof(BehaviorFlag, Enabled) == 0x7d);
struct BehaviorOwner {
    std::uint8_t Padding_0[0xc0];
    BehaviorFlag* Behavior;
};
static_assert(offsetof(BehaviorOwner, Behavior) == 0xc0);
struct RegistryOwner {
    std::uint8_t Padding_0[0x14];
    std::uint32_t Value;
    float Scaled;
    float Scale;
};
static_assert(offsetof(RegistryOwner, Value) == 0x14);
static_assert(offsetof(RegistryOwner, Scaled) == 0x18);
static_assert(offsetof(RegistryOwner, Scale) == 0x1c);
struct SpeedOwner {
    std::uint8_t Padding_0[0x28];
    void* Object;
};
static_assert(offsetof(SpeedOwner, Object) == 0x28);
struct IndexOwner {
    std::uint8_t Padding_0[0x78];
    std::int32_t Index;
};
static_assert(offsetof(IndexOwner, Index) == 0x78);
struct EpochOwner {
    std::uint8_t Padding_0[0x30];
    std::uint32_t Epoch;
};
static_assert(offsetof(EpochOwner, Epoch) == 0x30);
struct ResetRecord {
    std::uint8_t Padding_0[0x28];
    void* Object;
    std::uint8_t Padding_48[0x10];
    std::uint32_t Sentinel;
};
static_assert(offsetof(ResetRecord, Object) == 0x28);
static_assert(offsetof(ResetRecord, Sentinel) == 0x40);
struct CallbackPair {
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(offsetof(CallbackPair, First) == 0x0);
static_assert(offsetof(CallbackPair, Second) == 0x8);
struct CallbackOwner {
    std::uint8_t Padding_0[0x98];
    CallbackPair Callback;
    std::uint64_t State;
};
static_assert(offsetof(CallbackOwner, Callback) == 0x98);
static_assert(offsetof(CallbackOwner, State) == 0xa8);

} // namespace

namespace leaf {

// CRT initializer table: preserve the atexit result and relocated callback.
std::int32_t Register_Exit_Callback_SA() {
    return reimpl::original<std::int32_t (*)(void (*)())>(0x140769ee4)(reimpl::original<void (*)()>(0x1407eb660));
}
REIMPL_REPLACE(0x140013a00, leaf::Register_Exit_Callback_SA);

// AL-only false result; callers 1400dcfd0, 1400dd6d0, 1400de420.
bool Return_False_SA() {
    return false;
}
REIMPL_REPLACE(0x1400563f0, leaf::Return_False_SA);

// Noreturn length_error helper: deque<T> too long.
void Throw_Deque_Too_Long_SA() {
    reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140804268));
    __assume(0);
}
REIMPL_REPLACE(0x14007cc60, leaf::Throw_Deque_Too_Long_SA);

// Exact recovered forward signature (140178d40).
std::uintptr_t Save_Back_Buffer_SA(void* filename) {
    return Save_Back_Buffer_MO(filename);
}
REIMPL_REPLACE(0x14013e7f0, leaf::Save_Back_Buffer_SA);

// Only register home-space stores, no observable operation.
void No_Op_SA(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t) {
}
REIMPL_REPLACE(0x1401a8270, leaf::No_Op_SA);

// signature from call site 1401b0267: rcx loaded effect, rdx name and r8 matrix; callers 140192ffe, 140193327, 1401939e7, 140193c37 define those pointers, no xmm/stack arguments. Tail RAX preserved.
std::uintptr_t Set_Effect_Matrix_SA(void* self, const char* name, const void* matrix) {
    void* effect = static_cast<EffectOwner*>(self)->Effect;
    using Call = std::uintptr_t (*)(void*, const char*, const void*);
    auto call = (*static_cast<Call**>(effect))[38];
    return call(effect, name, matrix);
}
REIMPL_REPLACE(0x1401b0260, leaf::Set_Effect_Matrix_SA);

// ADDSS keeps delta as the first operand.

// RAX retains the previous link.
void* Advance_Link_SA(void* self) {return static_cast<engine::graphics::Scene_Object_Iterator*>(self)->Previous();}

// MOVZX EAX returns a zero-extended word.
std::uint32_t Get_Global_Word_SA() {
    return engine::ime::Shared_Language();
}
REIMPL_REPLACE(0x1401d3300, leaf::Get_Global_Word_SA);

// Tail memset returns its destination.
void* Clear_Global_Byte_Table_SA() {
    return std::memset(engine::input::Keyboard_State(), 0, 0x100);
}
REIMPL_REPLACE(0x14020e010, leaf::Clear_Global_Byte_Table_SA);

// The loaded record stays in RAX.
void* Enable_Owned_Record_SA(void* self) {
    auto* record = static_cast<FlagOwner*>(self)->Record;
    record->Enabled = 1;
    return record;
}
REIMPL_REPLACE(0x140240600, leaf::Enable_Owned_Record_SA);

// Preserve the original EAX count at return.
std::uint32_t Snapshot_And_Reset_Global_Count_SA() {
    const auto count = *engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>();
    *reimpl::at<std::uint32_t>(0x140b09e84) = count;
    *engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>() = 0;
    return count;
}
REIMPL_REPLACE(0x140252a40, leaf::Snapshot_And_Reset_Global_Count_SA);

// LuaCreateThread slot 20, 140255aa0 reads rcx/rdx/r8 and returns a Lua value pointer; callback registered by 1402545a0.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
void* Lua_Thread_Get_Name_SA(void* self, void* script, void* arguments, std::uintptr_t pass_r9) {
    using Call = void* (*)(void*, void*, void*, std::uintptr_t);
    return (*static_cast<Call**>(self))[20](self, script, arguments, pass_r9);
}
REIMPL_REPLACE(0x140254a28, leaf::Lua_Thread_Get_Name_SA);

// FillRectClass slot 9 is 14001fa90 (ret); preserve tail RAX per rule 5; signature from call site 14026835d passes rcx and unchanged xmm1/xmm2 after stores.
std::uintptr_t Set_Fill_Rectangle_Size_SA(void* self, float width, float height) {
    return engine::graphics::Set_Fill_Rect_Extent(self,width,height);
}
REIMPL_REPLACE(0x140268350, leaf::Set_Fill_Rectangle_Size_SA);

// Forward with global receiver and constant active flag.
void Activate_Selected_Object_SA(void* selection) {
    Dispatch_Selected_Object_RI(engine::ui::Command_Bar_At<void,0x140b27f60>(), selection, 1);
}
REIMPL_REPLACE(0x1403468f0, leaf::Activate_Selected_Object_SA);
extern "C" void* Owned_Named_Method_1403468f0() noexcept {return reinterpret_cast<void*>(&leaf::Activate_Selected_Object_SA);}

// Recovered tiny::Set_Byte_Field<0x4c0> has no public declaration; preserve DL in the tail forward.
void Set_Proxy_Enabled_SA(void* self, std::uint8_t enabled) {
    auto* proxy = static_cast<FlagProxy*>(self);
    proxy->Enabled = enabled;
    ::tiny::Set_Byte_Field<0x4c0>(proxy->Target, enabled);
}
REIMPL_REPLACE(0x140356ba0, leaf::Set_Proxy_Enabled_SA);

// Use the type speed as third (xmm2) argument.
float Get_Adjusted_Movement_Speed_SA(void* self, void* object) {
    return Adjust_Movement_Speed_PO(self, object, static_cast<MovementType*>(self)->Speed);
}
REIMPL_REPLACE(0x140371060, leaf::Get_Adjusted_Movement_Speed_SA);

// Void: all callers 14029f18a, 1402a730b and 1404cec07 ignore RAX; no vtable/callback registration. Compare precedes the byte store.
void Mark_Attachment_For_Update_SA(void* self) {
    auto* owner = static_cast<AttachmentOwner*>(self);
    const bool attached = owner->Attachment != nullptr;
    owner->NeedsUpdate = 1;
    if (attached) leaf::Attach_Object_Render_Model_UQ(self);
}
REIMPL_REPLACE(0x14039f280, leaf::Mark_Attachment_For_Update_SA);

// Two consecutive dword stores.
void Set_Dword_Pair_SA(void* self, std::uint32_t first, std::uint32_t second) {
    auto* owner = static_cast<DwordPairOwner*>(self);
    owner->First = first;
    owner->Second = second;
}
REIMPL_REPLACE(0x1403b01e0, leaf::Set_Dword_Pair_SA);

// The behavior pointer stays in RAX; RCX is unused.
void* Set_Behavior_Enabled_SA(void*, void* object, std::uint8_t enabled) {
    auto* behavior = static_cast<BehaviorOwner*>(object)->Behavior;
    behavior->Enabled = enabled;
    return behavior;
}
REIMPL_REPLACE(0x140435680, leaf::Set_Behavior_Enabled_SA);

// Forward to the declared recovered registry helper.
void Update_Registry_From_Scale_SA(void* self) {
    auto* owner = static_cast<RegistryOwner*>(self);
    Set_Registry_Value_And_Scaled(&owner->Value, owner->Scale);
}
REIMPL_REPLACE(0x140499090, leaf::Update_Registry_From_Scale_SA);

// COMISS/SETA is false for equal or unordered values.
bool Compare_Float_Descending_SA(void*, const float* left, const float* right) {
    return *right > *left;
}
REIMPL_REPLACE(0x1404ad980, leaf::Compare_Float_Descending_SA);

// TaskForceClass and Galactic/Space/Land subclasses slot 37 all use 1405fc010: rcx only, returns zero in EAX. Callback registered by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Clear_Task_Force_Unit_List_SA(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[37](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f95d4, leaf::Clear_Task_Force_Unit_List_SA);

// TaskForceClass and Galactic/Space/Land subclasses slot 27 all use 1405fc040: rcx/rdx/r8, integer zero return. Callback registered by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Collect_Task_Force_Free_Units_SA(void* self, void* script, void* arguments, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
    return (*static_cast<Call**>(self))[27](self, script, arguments, pass_r9);
}
REIMPL_REPLACE(0x1405f9664, leaf::Collect_Task_Force_Free_Units_SA);

// Preserve the recovered float return in XMM0.
float Get_Owned_Speed_Fraction_SA(void* self) {
    return Get_Speed_Fraction_RN(static_cast<SpeedOwner*>(self)->Object);
}
REIMPL_REPLACE(0x140638790, leaf::Get_Owned_Speed_Fraction_SA);

// SETNE AL after dword comparison.
bool Has_Valid_Index_SA(void* self) {
    return static_cast<IndexOwner*>(self)->Index != -1;
}
REIMPL_REPLACE(0x1406492e0, leaf::Has_Valid_Index_SA);

// Unsigned SETAE; all calls in 1405f5ab0 read AL only (1405f5cb4 through 1405f5d48).
bool Is_Epoch_Current_SA(void* self) {
    return *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>() >= static_cast<EpochOwner*>(self)->Epoch;
}
REIMPL_REPLACE(0x14064c530, leaf::Is_Epoch_Current_SA);

// Clear the pointer and install the exact sentinel dword.
void Reset_Record_Sentinel_SA(void* self) {
    auto* record = static_cast<ResetRecord*>(self);
    record->Object = nullptr;
    record->Sentinel = 0x5d5e0b6b;
}
REIMPL_REPLACE(0x140695a30, leaf::Reset_Record_Sentinel_SA);

// RepairAbilityClass secondary-interface destructor adjustment.
void* Delete_Repair_Ability_From_Interface_SA(void* self, std::uint32_t flags) {
    return RepairAbilityClass_Deleting_Destroy(static_cast<std::uint8_t*>(self) - 8, flags);
}
REIMPL_REPLACE(0x14070c3d8, leaf::Delete_Repair_Ability_From_Interface_SA);

// Space/Land/TacticalLocationPerceptualEvaluatorClass slot 12 all use 14072e0f0: rcx, rdx context, r8 double output; integer result. Callback registered by 14072ef80.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Evaluate_Location_SA(void* self, void* context, double* output, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, void*, double*, std::uintptr_t);
    return (*static_cast<Call**>(self))[12](self, context, output, pass_r9);
}
REIMPL_REPLACE(0x14072c664, leaf::Evaluate_Location_SA);

// Load the complete 16 bytes before clearing state, preserving overlap behavior.
void Set_Callback_And_Reset_State_SA(void* self, const void* callback) {
    CallbackPair saved;
    std::memcpy(&saved, callback, sizeof saved);
    auto* owner = static_cast<CallbackOwner*>(self);
    owner->State = 0;
    std::memcpy(&owner->Callback, &saved, sizeof saved);
}
REIMPL_REPLACE(0x140730560, leaf::Set_Callback_And_Reset_State_SA);

} // namespace leaf
