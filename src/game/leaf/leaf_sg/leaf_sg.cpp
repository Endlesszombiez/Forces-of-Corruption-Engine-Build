#include "game/maps/catalog.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/ability/callbacks.hpp"
#include "game/story/event_runtime.hpp"
#include "game/render/primitive_technique_gate.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/render/texture_loading.hpp"
#include "leaf_api_sg.hpp"
#include <cstddef>
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"

namespace {
// Original names unknown unless stated. Layout evidence: the assigned instructions.
struct Virtual_Object_SG { std::uintptr_t* Vtable; };
static_assert(offsetof(Virtual_Object_SG, Vtable) == 0);
struct Named_Owner_SG { std::uint8_t Pad[0x1d0]; std::uint8_t Name[1]; };
static_assert(offsetof(Named_Owner_SG, Name) == 0x1d0);
// alD3dEffectInstance owns its alD3dEffect at +0x30 (14018c7a0 releases it).
struct Effect_Instance_SG { std::uint8_t Pad[0x30]; Virtual_Object_SG* Effect; };
static_assert(offsetof(Effect_Instance_SG, Effect) == 0x30);
struct Object_Holder_SG { Virtual_Object_SG* Object; };
static_assert(offsetof(Object_Holder_SG, Object) == 0);
struct Span_Owner_SG { std::uint8_t Pad[0x80]; void* First; void* Last; };
static_assert(offsetof(Span_Owner_SG, First) == 0x80);
static_assert(offsetof(Span_Owner_SG, Last) == 0x88);
struct Float_Table_SG { std::uint8_t Pad[0x220]; float Values[1]; };
static_assert(offsetof(Float_Table_SG, Values) == 0x220);
struct Linked_Owner_SG { std::uint8_t Pad[8]; void* Head; };
static_assert(offsetof(Linked_Owner_SG, Head) == 8);
struct Linked_Node_SG { std::uint8_t Pad[0x10]; void* Next; };
static_assert(offsetof(Linked_Node_SG, Next) == 0x10);
struct Pair_SG { std::uint32_t First; std::uint32_t Second; };
static_assert(offsetof(Pair_SG, First) == 0);
static_assert(offsetof(Pair_SG, Second) == 4);
struct Record_Owner_SG { std::uint8_t Pad[0xe8]; std::uint8_t Record[1]; };
static_assert(offsetof(Record_Owner_SG, Record) == 0xe8);
struct Scale_Owner_SG { std::uint8_t Pad[0x20]; std::int32_t Count; };
static_assert(offsetof(Scale_Owner_SG, Count) == 0x20);
struct State_Owner_SG { std::uint8_t Pad[0x618]; std::uint32_t State; std::uint8_t Gap[0x18]; std::uint8_t Active; };
static_assert(offsetof(State_Owner_SG, State) == 0x618);
static_assert(offsetof(State_Owner_SG, Active) == 0x634);
struct Threshold_Record_SG { std::uint8_t Pad[0x18]; float Value; };
static_assert(offsetof(Threshold_Record_SG, Value) == 0x18);
struct Flag_Record_SG { std::uint8_t Pad[0x7d]; std::uint8_t Flag; };
static_assert(offsetof(Flag_Record_SG, Flag) == 0x7d);
struct Flag_Owner_SG { std::uint8_t Pad[0xc0]; Flag_Record_SG* Record; };
static_assert(offsetof(Flag_Owner_SG, Record) == 0xc0);
struct Progress_Owner_SG { std::uint8_t Pad[0x60]; std::uint32_t Count; std::uint32_t Current; std::uint8_t Gap[4]; std::uint8_t Active; };
static_assert(offsetof(Progress_Owner_SG, Count) == 0x60);
static_assert(offsetof(Progress_Owner_SG, Current) == 0x64);
static_assert(offsetof(Progress_Owner_SG, Active) == 0x6c);
struct Count_Owner_SG { std::uint8_t Pad[0x74]; std::int32_t Count; };
static_assert(offsetof(Count_Owner_SG, Count) == 0x74);
struct Value_Source_SG { std::uint8_t Pad[0x1ac]; std::uint32_t Value; };
static_assert(offsetof(Value_Source_SG, Value) == 0x1ac);
struct Value_Destination_SG { std::uint8_t Pad[8]; std::uint32_t Value; };
static_assert(offsetof(Value_Destination_SG, Value) == 8);
struct Enabled_Owner_SG { std::uint8_t Pad[0x40]; std::uint8_t Enabled; };
static_assert(offsetof(Enabled_Owner_SG, Enabled) == 0x40);
struct Pointer_Record_SG { std::uint8_t Pad[0x48]; void* Value; };
static_assert(offsetof(Pointer_Record_SG, Value) == 0x48);
struct Pointer_Owner_SG { std::uint8_t Pad[0x48]; Pointer_Record_SG* Record; };
static_assert(offsetof(Pointer_Owner_SG, Record) == 0x48);
struct Evaluator_Owner_SG { std::uint8_t Pad[0x10]; void* Map; std::uint8_t Gap[0x1c]; std::uint32_t Key; };
static_assert(offsetof(Evaluator_Owner_SG, Map) == 0x10);
static_assert(offsetof(Evaluator_Owner_SG, Key) == 0x34);
}

namespace leaf {
// CCallbackImpl/CCallback slot 1: 14006c630 forwards to the stored member callback;
// 14076af38 is purecall. Both integer-only. Preserve every integer argument position.
std::uintptr_t Steam_Callback_Run_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[1])(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14006c640, leaf::Steam_Callback_Run_SG);

void* Find_Owner_Named_Record_SG(void* self) {
    return Find_Named_Record_KL(engine::maps::Get(), static_cast<Named_Owner_SG*>(self)->Name);
}
REIMPL_REPLACE(0x14006e1f0, leaf::Find_Owner_Named_Record_SG);

// Signature from call site 14013e779: rcx receiver, edx global, r8/r9 forwarded.
// Callers 140142bd0, 140143f90, 140144080 define no xmm or stack arguments;
// their calls ignore the return. Rule 5 preserves the slot's rax.
std::uintptr_t Invoke_Global_Resource_Index_SG(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uint32_t, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[5])(self, *engine::graphics::Texture_Quality_Field(), pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14013e770, leaf::Invoke_Global_Resource_Index_SG);

void Sample_Optional_Mesh_Triangle_SG(void* self, float* position, float* normal, std::uint8_t alternate) {
    if (self) Sample_Mesh_Triangle_KW(self, position, normal, alternate);
}
REIMPL_REPLACE(0x14013e920, leaf::Sample_Optional_Mesh_Triangle_SG);

bool Check_Global_Kind_SG(std::int32_t kind) {
    return engine::graphics::Primitive_Technique_Gate(kind);
}
REIMPL_REPLACE(0x14013f440, leaf::Check_Global_Kind_SG);

// alD3dEffect slot 7, 1401b15b0: compares its state with 1, returning AL.
// All integer positions are retained on this virtual tail forward.
bool Effect_Is_State_One_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* effect = static_cast<Effect_Instance_SG*>(self)->Effect;
    using Fn = bool (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(effect->Vtable[7])(effect, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14018cef0, leaf::Effect_Is_State_One_SG);

// Signature from call site 1401acee6: loaded rcx receiver and integer pass-throughs.
// Callers 14017fc70, 14017fdb0, 14017ff60, 1401800a0, 140183e80 have no
// xmm or stack arguments to this call and ignore its result. Preserve rax per rule 5.
// The holder is the native index-buffer wrapper created by1acd60. Slot12 of
// its primary IDirect3DIndexBuffer9 resource is Unlock;extra registers unused.
std::uintptr_t Invoke_Held_Object_Slot12_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    return engine::graphics::Unlock_Dynamic_Index_Entry(self,pass_rdx,pass_r8,pass_r9);
}



float Get_Table_Float_SG(void* self, std::int32_t index) {
    return static_cast<Float_Table_SG*>(self)->Values[index];
}
REIMPL_REPLACE(0x140203aa0, leaf::Get_Table_Float_SG);

// The old head stays in RAX after the two link stores.
void* Prepend_Node_SG(void* self, void* node) {
    auto* owner = static_cast<Linked_Owner_SG*>(self);
    void* old = owner->Head;
    static_cast<Linked_Node_SG*>(node)->Next = old;
    owner->Head = node; return old;
}
REIMPL_REPLACE(0x14023e080, leaf::Prepend_Node_SG);

void* Set_Dword_Pair_SG(void* self, std::uint32_t first, std::uint32_t second) {
    auto* pair = static_cast<Pair_SG*>(self); pair->First = first; pair->Second = second; return self;
}
REIMPL_REPLACE(0x140241820, leaf::Set_Dword_Pair_SG);

void* Copy_Owner_Referenced_Record_SG(void* self, void* destination) {
    return Assign_Referenced_Record_CU(destination, static_cast<Record_Owner_SG*>(self)->Record);
}
REIMPL_REPLACE(0x140264870, leaf::Copy_Owner_Referenced_Record_SG);

std::int32_t Round_Scaled_Count_SG(void* self, float scale) {
    return Round_Float_To_Int(static_cast<float>(static_cast<Scale_Owner_SG*>(self)->Count) * scale);
}
REIMPL_REPLACE(0x14027c9a0, leaf::Round_Scaled_Count_SG);

// MOVZX EAX clears the upper bytes before AND AL.

void Activate_State_Six_SG(void* self) {
    auto* owner = static_cast<State_Owner_SG*>(self); owner->State = 6; owner->Active = 1;
}
REIMPL_REPLACE(0x14029c020, leaf::Activate_State_Six_SG);

std::uint32_t Destroy_Nested_String_Vector_SG(void* self) {
    // RTTI: DynamicVectorClass<DynamicVectorClass<std::string>>, 14085ddb8.
    engine::story::Install_Event_Nested_Vector(self,false);
    return Destroy_Nested_String_Vector_OZ(self);
}
REIMPL_REPLACE(0x140325ea0, leaf::Destroy_Nested_String_Vector_SG);

bool Value_At_Least_52_SG(void*, const void* record) {
    // COMISS/SETAE rejects NaN; constant at 14085d690 is 52.0f.
    return static_cast<const Threshold_Record_SG*>(record)->Value >= 52.0f;
}
REIMPL_REPLACE(0x1403d4180, leaf::Value_At_Least_52_SG);

std::uint32_t Get_Owned_Flag_SG(void*, const void* self) { return static_cast<const Flag_Owner_SG*>(self)->Record->Flag; }
REIMPL_REPLACE(0x140432c80, leaf::Get_Owned_Flag_SG);

void Clear_Global_Object_SG() { engine::abilities::Callbacks().Slice = nullptr; }
REIMPL_REPLACE(0x14048f1d0, leaf::Clear_Global_Object_SG);

// The target is void; callers 1405c9ca0/1405cb830/1405cc220/1405ce4f0 ignore RAX.
void Detach_Cell_Element_SG(void* self, void* owner) { Detach_Cell_Element_JM(self, owner); }
REIMPL_REPLACE(0x1404f9d30, leaf::Detach_Cell_Element_SG);

void Advance_Progress_SG(void* self) {
    auto* owner = static_cast<Progress_Owner_SG*>(self); ++owner->Count; owner->Current = 0; owner->Active = 0;
}
REIMPL_REPLACE(0x1405c4920, leaf::Advance_Progress_SG);

// CollisionClass slot 3: 14001fa90 empty base, 140687570 stopped collision
// update. Integer-only implementations; mixed residual RAX is forwarded per rule 5.
std::uintptr_t Collision_Update_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[3])(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405c80d0, leaf::Collision_Update_SG);

// TaskForceClass slot 43, 1405fcda0: self, script, params -> LuaTable* in RAX.
// Member pointer registered by 1405f8760; retain the fourth integer position too.
std::uintptr_t TaskForce_Get_Self_Threat_Max_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[43])(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f961c, leaf::TaskForce_Get_Self_Threat_Max_SG);

void* BlackMarketAbility_Delete_Adjusted_SG(void* self, std::uint32_t flags) {
    return BlackMarketAbilityClass_Delete_MX(static_cast<std::uint8_t*>(self) - 8, flags);
}
REIMPL_REPLACE(0x14061a2bc, leaf::BlackMarketAbility_Delete_Adjusted_SG);

bool Has_Positive_Count_SG(void* self) { return static_cast<Count_Owner_SG*>(self)->Count >= 1; }
REIMPL_REPLACE(0x140692d10, leaf::Has_Positive_Count_SG);

std::uint32_t Copy_Record_Value_SG(void* self, const void* source) {
    auto value = static_cast<const Value_Source_SG*>(source)->Value;
    static_cast<Value_Destination_SG*>(self)->Value = value; return value;
}
REIMPL_REPLACE(0x1406bdbe0, leaf::Copy_Record_Value_SG);

bool Is_Disabled_SG(void* self) { return static_cast<Enabled_Owner_SG*>(self)->Enabled == 0; }
REIMPL_REPLACE(0x1406cb8a0, leaf::Is_Disabled_SG);

void* Get_Nested_Pointer_SG(void* self) { return static_cast<Pointer_Owner_SG*>(self)->Record->Value; }
REIMPL_REPLACE(0x1406cc0b0, leaf::Get_Nested_Pointer_SG);

// Evaluator slot 10: 140661890, 1406ddca0, 14001fa90 all void, only self read.
// Deferred callback registered by 1406d8120 through 1401ff040; result ignored.
// Preserve all integer positions as required for a virtual tail forward.
void Evaluator_Gather_Nearby_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = void (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[10])(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1406d7e40, leaf::Evaluator_Gather_Nearby_SG);

void* PlayerEvaluator_Delete_Adjusted_SG(void* self, std::uint32_t flags) {
    return PlayerPerceptualEvaluatorClass_Delete(static_cast<std::uint8_t*>(self) - 0x18, flags);
}
REIMPL_REPLACE(0x1406dfbcc, leaf::PlayerEvaluator_Delete_Adjusted_SG);

std::uint64_t Find_Owner_Evaluator_SG(void* self) {
    auto* owner = static_cast<Evaluator_Owner_SG*>(self);
    return engine::ai::Lookup_Perception_Value(owner->Map, owner->Key);
}
REIMPL_REPLACE(0x140724cd0, leaf::Find_Owner_Evaluator_SG);

// TacticalLocationPerceptualEvaluatorClass slot 16, 14072ea70: integer
// self/context/out/byte flag; callback registered by 14072ef80. R9D is zeroed.
std::uintptr_t TacticalLocation_Evaluate_Default_SG(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uint32_t);
    return reinterpret_cast<Fn>(static_cast<Virtual_Object_SG*>(self)->Vtable[16])(self, pass_rdx, pass_r8, 0);
}
REIMPL_REPLACE(0x14072d600, leaf::TacticalLocation_Evaluate_Default_SG);
} // namespace leaf
