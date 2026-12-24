#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/render/draw_text.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/device_state.hpp"
// Tiny leaf group sc. Original names are unknown unless a class is identified below.
#include "core/hook.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Local layouts, established by the field loads/stores in the assigned disassembly.
struct Record32 { std::uint8_t Data[32]; };
static_assert(sizeof(Record32) == 32);
struct Quad16 { std::uint8_t Data[16]; };
static_assert(sizeof(Quad16) == 16);
using CallbackFn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
struct FloatRange {
    std::uint8_t Unknown_0[0x34];
    float First;
    float Second;
};
static_assert(offsetof(FloatRange, First) == 0x34);
static_assert(offsetof(FloatRange, Second) == 0x38);
struct Record32Owner {
    std::uint8_t Unknown_0[0x10];
    Record32* Records;
};
static_assert(offsetof(Record32Owner, Records) == 0x10);
struct CallbackOwner {
    std::uint8_t Unknown_0[0x28];
    CallbackFn Callback;
    void* Context;
};
static_assert(offsetof(CallbackOwner, Callback) == 0x28);
static_assert(offsetof(CallbackOwner, Context) == 0x30);
struct QuadOwner {
    std::uint8_t Unknown_0[0xa0];
    Quad16 Value;
};
static_assert(offsetof(QuadOwner, Value) == 0xa0);
struct DwordArrayOwner {
    std::uint8_t Unknown_0[0x370];
    std::uint32_t* Values;
};
static_assert(offsetof(DwordArrayOwner, Values) == 0x370);
struct FlagsC0 {
    std::uint8_t Unknown_0[0xc0];
    std::uint8_t Flags;
};
static_assert(offsetof(FlagsC0, Flags) == 0xc0);
struct Flags285 {
    std::uint8_t Unknown_0[0x285];
    std::uint8_t Flags;
};
static_assert(offsetof(Flags285, Flags) == 0x285);
struct ThresholdOwner {
    std::uint8_t Unknown_0[0x1814];
    std::int32_t Threshold;
};
static_assert(offsetof(ThresholdOwner, Threshold) == 0x1814);
struct IndexOwner {
    std::uint8_t Unknown_0[0x10c];
    std::int32_t Index;
};
static_assert(offsetof(IndexOwner, Index) == 0x10c);
struct ObjectOwner {
    std::uint8_t Unknown_0[0x28];
    void* Object;
};
static_assert(offsetof(ObjectOwner, Object) == 0x28);
struct IdOwner {
    std::uint8_t Unknown_0[0x50];
    std::int32_t Id;
};
static_assert(offsetof(IdOwner, Id) == 0x50);
struct PointerTarget {
    std::uint8_t Unknown_0[0x48];
    void* Value;
};
static_assert(offsetof(PointerTarget, Value) == 0x48);
struct IndirectOwner {
    std::uint8_t Unknown_0[0xc8];
    PointerTarget* Target;
};
static_assert(offsetof(IndirectOwner, Target) == 0xc8);
struct StateOwner {
    std::uint8_t Unknown_0[0x14];
    std::int32_t State;
};
static_assert(offsetof(StateOwner, State) == 0x14);
struct FlagOwner {
    std::uint8_t Unknown_0[0x10];
    std::uint32_t Flags;
};
static_assert(offsetof(FlagOwner, Flags) == 0x10);
struct ByteObject {
    std::uint8_t Unknown_0[0x3a5];
    std::uint8_t Value;
};
static_assert(offsetof(ByteObject, Value) == 0x3a5);
struct ByteObjectOwner {
    std::uint8_t Unknown_0[0x28];
    ByteObject* Object;
};
static_assert(offsetof(ByteObjectOwner, Object) == 0x28);
struct RecordHolder {
    std::uint8_t Unknown_0[0x88];
    void* Record;
};
static_assert(offsetof(RecordHolder, Record) == 0x88);
struct RecordOwner {
    std::uint8_t Unknown_0[0x28];
    RecordHolder* Object;
};
static_assert(offsetof(RecordOwner, Object) == 0x28);
struct PointerOwner {
    std::uint8_t Unknown_0[0x10];
    void* Pointer;
};
static_assert(offsetof(PointerOwner, Pointer) == 0x10);
} // namespace

namespace leaf {

// Steam callback thunk now uses the owned SDK module binding.
void Run_Steam_Callbacks_SC() {
    engine::steam::Callbacks().Run();
}
REIMPL_REPLACE(0x14006bdd0, leaf::Run_Steam_Callbacks_SC);

// Private recovered target has no header; its caller ignores RAX.

// Signature from call site 0x140177ddd: RCX global receiver, RDX incoming RCX, R8/R9 forwarded. Callers 14018145c, 140183b2e, 140185cfb, 140187c8c are integer-only and ignore the result (rule 5).
std::uintptr_t Forward_Global_Render_Object_SC(void* object, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    (void)pass_rdx;
    void* renderer = *engine::graphics::Device_Field<void*>();
    using Call = std::uintptr_t (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(renderer))[87](renderer, object, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140177dd0, leaf::Forward_Global_Render_Object_SC);

// alD3dTexture2D secondary-interface destructor adjustment.
void* Delete_Texture_From_Interface_SC(void* self, std::uint32_t flags) {
    return alD3dTexture2D_Delete_MN(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x14018df68, leaf::Delete_Texture_From_Interface_SC);

// Original name unknown; sets the global dirty byte.
void Mark_Render_State_Dirty_SC() {
    *engine::graphics::Basis_Dirty_Storage() = 1;
}
REIMPL_REPLACE(0x140195bb0, leaf::Mark_Render_State_Dirty_SC);

// COMISS / SETBE includes unordered (NaN) comparisons.

// GUIGadgetFrameClass slot 10, implementation 1401f91d0: RCX and DL; integer residual RAX, no XMM return. Signature from call site 1401dfff5: EDX=0 and R8/R9 pass through.
std::uintptr_t Hide_Gadget_Frame_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    (void)pass_rdx;
    using Call = std::uintptr_t (*)(void*, std::uint32_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[10](self, 0, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1401dfff0, leaf::Hide_Gadget_Frame_SC);

// Original name unknown; unsigned 32-bit index, 32-byte stride.
void* Get_Record32_SC(void* self, std::uint32_t index) {
    return static_cast<Record32Owner*>(self)->Records + index;
}
REIMPL_REPLACE(0x1401faa30, leaf::Get_Record32_SC);

// Signature from call site 14024a567: RCX context, integer RDX/R8/R9 unchanged. Lua callback wrapper (e.g. vtable 140856150), callback stored at +28, context +30; integer Lua callback ABI shown by registration 1402546d7 and target 140255e40.
std::uintptr_t Invoke_Owned_Callback_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* callback = static_cast<CallbackOwner*>(self);
    return callback->Callback(callback->Context, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14024a560, leaf::Invoke_Owned_Callback_SC);

// Original name unknown; unsigned pointer ordering.
bool Pointer_Precedes_SC(std::uintptr_t left, std::uintptr_t right) {
    return left < right;
}
REIMPL_REPLACE(0x14024a880, leaf::Pointer_Precedes_SC);

// LuaCreateThread slot 22: 140255e40 reads RCX/RDX/R8 and returns integer zero. Callback registered at 1402546cd; all four integer positions preserved.
std::uintptr_t Invoke_Lua_Thread_Slot_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[22](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140254a40, leaf::Invoke_Lua_Thread_Slot_SC);

// Original name unknown; load all 16 bytes before the store (overlap allowed).
void Set_Quad16_SC(void* self, const void* value) {
    engine::graphics::Set_Draw_Text_Top_Color(self,value);
}
REIMPL_REPLACE(0x14025be40, leaf::Set_Quad16_SC);

// Original name unknown; signed index; RAX retains the array pointer.
void* Set_Indexed_Dword_SC(void* self, std::int32_t index, std::uint32_t value) {
    auto* values = static_cast<DwordArrayOwner*>(self)->Values;
    values[index] = value;
    return values;
}
REIMPL_REPLACE(0x140288800, leaf::Set_Indexed_Dword_SC);

// Original name unknown; input is doubled without masking it to one bit.
void Set_Shifted_Flag_SC(void* self, std::uint8_t value) {
    auto* flags = static_cast<FlagsC0*>(self);
    flags->Flags &= 0xfd;
    flags->Flags |= static_cast<std::uint8_t>(value + value);
}
REIMPL_REPLACE(0x14034cda0, leaf::Set_Shifted_Flag_SC);

// Original name unknown; OR the byte flag with eight.
void Set_Flag_Eight_SC(void* self) {
    static_cast<Flags285*>(self)->Flags |= 8;
}
REIMPL_REPLACE(0x140355180, leaf::Set_Flag_Eight_SC);

// Original name unknown; SETGE AL preserves the upper 24 bits loaded into EAX.
std::uint32_t Compare_Global_Threshold_SC(void* self) {
    const auto value = static_cast<ThresholdOwner*>(self)->Threshold;
    return (static_cast<std::uint32_t>(value) & 0xffffff00u) | static_cast<std::uint32_t>(*player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail) >= value);
}
REIMPL_REPLACE(0x140375260, leaf::Compare_Global_Threshold_SC);

// Original name unknown; signed dword predicate.
bool Has_Nonnegative_Index_SC(void* self) {
    return static_cast<IndexOwner*>(self)->Index >= 0;
}
REIMPL_REPLACE(0x140380b60, leaf::Has_Nonnegative_Index_SC);

// Nonreturning length_error thunk; original has INT3 after the call.
void Throw_Length_Error_SC() {
    reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408683e8));
    __assume(0);
}
REIMPL_REPLACE(0x1403f2db0, leaf::Throw_Length_Error_SC);

// The recovered garrison helper returns void.
void Increment_Owned_Garrison_SC(void* self) {
    gameobject::Add_To_Garrison_Field34(static_cast<GameObjectClass*>(static_cast<ObjectOwner*>(self)->Object), 1);
}
REIMPL_REPLACE(0x140444aa0, leaf::Increment_Owned_Garrison_SC);

// Private recovered ModeOwner helper has no header declaration.
bool Reset_Global_Mode_SC() {
    return leaf_ff::Reset_Mode_And_Set_Global_State_Entry(engine::camera::Motion_Field<void,0x0>());
}
REIMPL_REPLACE(0x14044b120, leaf::Reset_Global_Mode_SC);

// Forward to the declared recovered lookup.
std::uint64_t Find_Global_Named_Value_SC(const void* key) {
    return Find_Global_Named_Value_LT(key);
}
REIMPL_REPLACE(0x140474c40, leaf::Find_Global_Named_Value_SC);

// Original name unknown; sign-extend the ID before XOR with the zero-extended constant.
std::uint64_t Get_Obfuscated_Id_SC(void*, const void* object) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<const IdOwner*>(object)->Id)) ^ 0xdeadbeefULL;
}
REIMPL_REPLACE(0x1404d2930, leaf::Get_Obfuscated_Id_SC);

// Original name unknown; RAX retains the indirect target.
void* Set_Indirect_Pointer_SC(void*, void* object, void* value) {
    auto* target = static_cast<IndirectOwner*>(object)->Target;
    target->Value = value;
    return target;
}
REIMPL_REPLACE(0x1404f45c0, leaf::Set_Indirect_Pointer_SC);

// Original name unknown; XOR EAX before SETE defines a full dword result.
std::uint32_t Is_State_One_SC(void* self) {
    return static_cast<StateOwner*>(self)->State == 1 ? 1u : 0u;
}
REIMPL_REPLACE(0x1405823d0, leaf::Is_State_One_SC);

// Conditional tail forward; no-call path has incoming, unusable RAX (rule 5).
std::uint32_t Set_Owner_Flags_SC(void* self, std::uint32_t flags, std::uint8_t recompute) {
    static_cast<FlagOwner*>(self)->Flags = flags;
    if (recompute != 0) return Recompute_Owner_Flags_Plain_Entry(self);
    return 0;
}
REIMPL_REPLACE(0x14059f4b0, leaf::Set_Owner_Flags_SC);

// TaskForceClass slot 39; 1405f9890 and Galactic override 1406cd180 read integer RCX/RDX/R8, return RAX. Callback registered at 1405f906d.
std::uintptr_t Activate_Task_Force_Ability_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[39](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f95ec, leaf::Activate_Task_Force_Ability_SC);

// TaskForceClass slot 29; all subclasses use 140600a50 (RCX, integer zero return). Callback registered at 1405f8cb0; preserve all integer positions.
std::uintptr_t Release_Task_Force_Movement_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[29](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f967c, leaf::Release_Task_Force_Movement_SC);

// Original name unknown; RAX retains the owned object.
void* Set_Owned_Byte_SC(void* self, std::uint8_t value) {
    auto* object = static_cast<ByteObjectOwner*>(self)->Object;
    object->Value = value;
    return object;
}
REIMPL_REPLACE(0x140638420, leaf::Set_Owned_Byte_SC);

// Same recovered 140693170 template, with the receiver followed through +28 then +88; XMM1 passes through.
void Set_Owned_Record_Float_SC(void* self, float value) {
    auto* record = static_cast<RecordOwner*>(self)->Object->Record;
    void* table=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(record)+0x80);
    if(table)Add_Float_40_To_Holder(table,record,value);
}
REIMPL_REPLACE(0x1406bd600, leaf::Set_Owned_Record_Float_SC);

// Forward with R9B = 1.
bool Evaluate_Land_Visible_SC(void* self, void* context, double* output) {
    return LandLocationPerceptualEvaluatorClass_Visible_OQ(self, context, output, 1);
}
REIMPL_REPLACE(0x1406d5750, leaf::Evaluate_Land_Visible_SC);

// Forward with R9D = 0.
bool Evaluate_Target_Radius_Clear_SC(void* self, void* context, double* output) {
    return Evaluate_Target_Radius_PJ(self, context, output, 0);
}
REIMPL_REPLACE(0x1406d71f0, leaf::Evaluate_Target_Radius_Clear_SC);

// Original name unknown; clear the qword at +10.
void Clear_Record_Pointer_SC(void* self) {
    static_cast<PointerOwner*>(self)->Pointer = nullptr;
}
REIMPL_REPLACE(0x1407246d0, leaf::Clear_Record_Pointer_SC);

// TacticalPlayerPerceptualEvaluatorClass slot 15 (including Visible specialization): 14013b7d0 returns AL=0, no XMM result. Callback registered at 140736cbd; integer context/output ABI, all four integer positions preserved (rule 5).
std::uintptr_t Evaluate_Tactical_Player_Slot_SC(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Call = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Call**>(self))[15](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1407347c4, leaf::Evaluate_Tactical_Player_Slot_SC);

} // namespace leaf
