#include "game/render/cull_queries.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/render_features.hpp"
#include "game/render/transform_state.hpp"
#include "leaf_api_rw.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include <cstddef>
#include <intrin.h>
#include <xmmintrin.h>

namespace {
// Original names unknown; layouts are the fields read/written by the assigned instructions.
struct Word_RW { std::uint64_t Value; };
static_assert(offsetof(Word_RW, Value) == 0);
struct String_Table_Owner_RW { std::uint8_t Pad[0xe8]; void* Table; };
static_assert(offsetof(String_Table_Owner_RW, Table) == 0xe8);
struct Format_RW { std::uint8_t Pad[0x18]; std::uint32_t Format; };
static_assert(offsetof(Format_RW, Format) == 0x18);
struct Backend_Owner_RW { std::uint8_t Pad[0x68]; void* Backend; };
static_assert(offsetof(Backend_Owner_RW, Backend) == 0x68);
struct Pointer_Array_RW { std::uint8_t Pad[8]; std::uint64_t* Data; };
static_assert(offsetof(Pointer_Array_RW, Data) == 8);
struct Gated_Value_RW { std::uint8_t Enabled; std::uint8_t Pad[0x1023]; float Value; };
static_assert(offsetof(Gated_Value_RW, Enabled) == 0);
static_assert(offsetof(Gated_Value_RW, Value) == 0x1024);
struct Colour_Owner_RW { std::uint8_t Pad[0xe4]; float Colour[4]; };
static_assert(offsetof(Colour_Owner_RW, Colour) == 0xe4);
struct Pending_Owner_RW { std::uint8_t Pad[0xb8]; void* Pending; };
static_assert(offsetof(Pending_Owner_RW, Pending) == 0xb8);
struct Scale_RW { std::uint8_t Pad[0x50]; float Scale; };
static_assert(offsetof(Scale_RW, Scale) == 0x50);
struct Scale_Link_RW { std::uint8_t Pad[0x148]; Scale_RW* Target; };
static_assert(offsetof(Scale_Link_RW, Target) == 0x148);
struct Scale_Owner_RW { std::uint8_t Pad[0x28]; Scale_Link_RW* Link; };
static_assert(offsetof(Scale_Owner_RW, Link) == 0x28);
struct Options_RW { std::uint8_t Pad[0x48]; std::uint32_t Mode; std::uint8_t First, Second; };
static_assert(offsetof(Options_RW, Mode) == 0x48);
static_assert(offsetof(Options_RW, First) == 0x4c);
static_assert(offsetof(Options_RW, Second) == 0x4d);
struct Byte_Array_RW { std::uint8_t Pad[8]; std::uint8_t Values[1]; };
static_assert(offsetof(Byte_Array_RW, Values) == 8);
struct Sort_Record_RW { std::uint8_t Pad[0x20]; double Value; };
static_assert(offsetof(Sort_Record_RW, Value) == 0x20);
struct Refcount_RW { std::uint8_t Pad[8]; volatile long References; };
static_assert(offsetof(Refcount_RW, References) == 8);
}

namespace leaf {
// CRT length-error thunk; the call never returns.
[[noreturn]] void Throw_Vector_Too_Long_RW() {
    reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1407ff868));
    __assume(0);
}
REIMPL_REPLACE(0x140022610, leaf::Throw_Vector_Too_Long_RW);

void* Construct_Empty_Word_RW(void* self) { static_cast<Word_RW*>(self)->Value = 0; return self; }
REIMPL_REPLACE(0x14002c400, leaf::Construct_Empty_Word_RW);
std::uintptr_t End_Scene_RW() { return End_Scene_And_Release_Targets_OS(); }
REIMPL_REPLACE(0x14013ce40, leaf::End_Scene_RW);

void Set_Render_Pointer_Dirty_RW(void* value) {
    *engine::graphics::Transform_Field<void*,0x410>() = value;
    *engine::graphics::Transform_Field<std::uint8_t,0x99d>() = 1;
}
REIMPL_REPLACE(0x14017f6d0, leaf::Set_Render_Pointer_Dirty_RW);
// The target ignores EDX, despite the thunk copying ECX there.
void* Get_Global_Transform_Pointers_RW(std::uint32_t) { return Get_Transform_Pointers_LJ(engine::graphics::Transform_Field<void,0x0>()); }
REIMPL_REPLACE(0x14017faf0, leaf::Get_Global_Transform_Pointers_RW);
// alD3dTexture slot 8: implementations 14018d9f0 / 140199320 take only RCX.
// Queued via 14013cad0 at 14018d37e; retain the tail callee's RAX (rule 5).
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Refresh_Texture_RW(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[8](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14018df60, leaf::Refresh_Texture_RW);
// Signature from call site 1401aeef7: RCX loaded from +68; callers
// 140183bfa / 1401b5fd4 define no further integer or XMM arguments after their last call.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Commit_Backend_RW(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    void* backend = static_cast<Backend_Owner_RW*>(self)->Backend;
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(backend))[65](backend, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1401aeef0, leaf::Commit_Backend_RW);
void* Copy_Word_RW(void* self, const void* source) {
    static_cast<Word_RW*>(self)->Value = static_cast<const Word_RW*>(source)->Value; return self;
}
REIMPL_REPLACE(0x1402024a0, leaf::Copy_Word_RW);
// GenericMultiLinkedList RTTI at 140818d60; RAX retains the vtable address.
void* Set_Generic_Multi_Linked_List_Vtable_RW(void* self) {return engine::graphics::Install_Generic_Object_List_Table(self);}
void* Pointer_Array_Element_RW(void* self, std::int32_t index) { return static_cast<Pointer_Array_RW*>(self)->Data + index; }
REIMPL_REPLACE(0x1402126b0, leaf::Pointer_Array_Element_RW);
void Prefetch_If_Enabled_RW(const void* pointer) {engine::graphics::Prefetch_Spatial_NTA(pointer);}
void Set_Enabled_Value_RW(void* self, float value) {
    auto* object = static_cast<Gated_Value_RW*>(self); if (object->Enabled) object->Value = value;
}
REIMPL_REPLACE(0x14021d090, leaf::Set_Enabled_Value_RW);
std::uintptr_t End_Scene_Forward_RW() { return End_Scene_RW(); }
REIMPL_REPLACE(0x14025e3f0, leaf::End_Scene_Forward_RW);
void Set_Owner_Colour_RW(void* self, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) {
    leaf_f::Float4_From_Byte_Args(static_cast<Colour_Owner_RW*>(self)->Colour, r, g, b, a);
}
REIMPL_REPLACE(0x140354a90, leaf::Set_Owner_Colour_RW);
void Process_Owner_Pending_RW(void*, void* owner) { Process_Pending_Objects_BU(static_cast<Pending_Owner_RW*>(owner)->Pending, owner); }
REIMPL_REPLACE(0x1403f7440, leaf::Process_Owner_Pending_RW);
void* Set_Linked_Scale_RW(void* self, float value) {
    auto* link = static_cast<Scale_Owner_RW*>(self)->Link; link->Target->Scale = value; return link;
}
REIMPL_REPLACE(0x14042b430, leaf::Set_Linked_Scale_RW);
void Set_Options_RW(void* self, std::uint32_t mode, std::uint8_t first, std::uint8_t second) {
    auto* options = static_cast<Options_RW*>(self); options->Mode = mode; options->First = first; options->Second = second;
}
REIMPL_REPLACE(0x140436240, leaf::Set_Options_RW);
float Multiply_Pointed_Floats_RW(void*, const float* a, const float* b) { return *a * *b; }
REIMPL_REPLACE(0x1404ad990, leaf::Multiply_Pointed_Floats_RW);
std::int64_t Set_Indexed_Byte_RW(void* self, std::uint8_t value, std::int32_t index) {
    static_cast<Byte_Array_RW*>(self)->Values[index] = value; return index;
}
REIMPL_REPLACE(0x1404d9fa0, leaf::Set_Indexed_Byte_RW);
bool Compare_Record_Value_RW(const void* a, const void* b) {
    return static_cast<const Sort_Record_RW*>(a)->Value > static_cast<const Sort_Record_RW*>(b)->Value;
}
REIMPL_REPLACE(0x1404e0b40, leaf::Compare_Record_Value_RW);
// 1404f9100 returns no meaningful value; its null-object path is also void.
void Update_Object_Cells_If_Present_RW(void* self, void* object) {
    if (object) leaf::Remove_Object_From_Terrain_Grid_ZB(self, object);
}
REIMPL_REPLACE(0x1404f90f0, leaf::Update_Object_Cells_If_Present_RW);
std::uintptr_t Validate_Special_Ability_RW(void* self) { return Validate_Special_Ability_NT(self); }
REIMPL_REPLACE(0x14052c940, leaf::Validate_Special_Ability_RW);
void* Decrement_Reference_RW(void* self) {
    return _InterlockedExchangeAdd(&static_cast<Refcount_RW*>(self)->References, -1) == 1 ? self : nullptr;
}
REIMPL_REPLACE(0x1405822a0, leaf::Decrement_Reference_RW);
// TaskForceClass slots 33 / 45: 1406003a0 / 1406008f0, identical in all
// Galactic/Space/Land subclasses. RCX self, RDX script, R8 Lua parameters; RAX result.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Set_Targeting_Stickiness_Threshold_RW(void* self, void* script, void* parameters, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[33](self, script, parameters, pass_r9);
}
REIMPL_REPLACE(0x1405f95a4, leaf::Set_Targeting_Stickiness_Threshold_RW);
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Test_Target_Contrast_RW(void* self, void* script, void* parameters, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[45](self, script, parameters, pass_r9);
}
REIMPL_REPLACE(0x1405f9634, leaf::Test_Target_Contrast_RW);
// GameObjectPerceptualEvaluatorClass slot 9, implementation 1406d8320.
// Signature from call site 1406d824c: adjusted RCX, zero EDX; target reads only these.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Clear_Game_Object_Evaluator_RW(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* object = static_cast<std::uint8_t*>(self) - 0x88;
    using Fn = std::uintptr_t (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(object))[9](object, nullptr, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1406d8240, leaf::Clear_Game_Object_Evaluator_RW);
// PlayerPerceptualEvaluatorClass slot 9: purecall base 14076af38, tactical
// implementation 1407357d0. Integer-only context and output arguments.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Evaluate_Player_Slot9_RW(void* self, void* context, void* output, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[9](self, context, output, pass_r9);
}
REIMPL_REPLACE(0x1406dfbb8, leaf::Evaluate_Player_Slot9_RW);
void* Destroy_Eat_Attack_Secondary_RW(void* self, std::uint32_t flags) {
    return EatAttackAbilityClass_Deleting_Destroy(static_cast<std::uint8_t*>(self) - 8, flags);
}
REIMPL_REPLACE(0x1406f7afc, leaf::Destroy_Eat_Attack_Secondary_RW);
// TacticalLocationPerceptualEvaluatorClass slot 15, 14072db60:
// RCX receiver, RDX context, R8 output, R9B true; returns AL.
bool Evaluate_Tactical_Location_RW(void* self, void* context, void* output) {
    using Fn = bool (*)(void*, void*, void*, std::uint8_t);
    return (*reinterpret_cast<Fn* const*>(self))[15](self, context, output, 1);
}
REIMPL_REPLACE(0x14072de30, leaf::Evaluate_Tactical_Location_RW);
// TacticalPlayerPerceptualEvaluatorClass slot 13, 1407356f0: same
// integer-only context/output arguments; R9D is zero, result in AL.
bool Evaluate_Tactical_Player_RW(void* self, void* context, void* output) {
    using Fn = bool (*)(void*, void*, void*, std::uint32_t);
    return (*reinterpret_cast<Fn* const*>(self))[13](self, context, output, 0);
}
REIMPL_REPLACE(0x140735030, leaf::Evaluate_Tactical_Player_RW);
} // namespace leaf
