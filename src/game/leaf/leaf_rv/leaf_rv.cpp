#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/render/postprocess_pending.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/transform_state.hpp"
#include "leaf_api_rv.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"

namespace {
// Original names unknown. Layouts follow the assigned accessor instructions.
struct PointerArray { std::uint8_t Pad[8]; void** Elements; };
struct InterfaceOwner { std::uint8_t Pad[0x38]; void* Interface; };
struct FloatTable { std::uint8_t Pad[0x230]; float Values[1]; };
struct EnabledCounter { std::uint8_t Enabled; std::uint8_t Pad[3]; std::uint32_t Count; };
struct StateOwner { std::uint8_t Pad[0x5f0]; std::uint32_t State; };
struct ThresholdValue { std::uint8_t Pad[0x14]; float Value; };
struct NestedState { std::uint8_t Pad[0x1d8]; std::uint32_t State; };
struct NestedHolder { std::uint8_t Pad[0xb8]; NestedState* Object; };
struct NestedOwner { std::uint8_t Pad[0x28]; NestedHolder* Holder; };
struct NamedOwner { std::uint8_t Pad[0xa8]; std::uint8_t Name; };
struct QwordPair { std::uint64_t First; std::uint64_t Second; };
struct DwordPairOwner { std::uint8_t Pad[0x48]; std::uint32_t First; std::uint32_t Second; };
struct EvaluatorOwner { std::uint8_t Pad[0x10]; void* Map; std::uint32_t Key; };
static_assert(offsetof(PointerArray, Elements) == 0x8);
static_assert(offsetof(InterfaceOwner, Interface) == 0x38);
static_assert(offsetof(FloatTable, Values) == 0x230);
static_assert(offsetof(EnabledCounter, Enabled) == 0x0);
static_assert(offsetof(EnabledCounter, Count) == 0x4);
static_assert(offsetof(StateOwner, State) == 0x5f0);
static_assert(offsetof(ThresholdValue, Value) == 0x14);
static_assert(offsetof(NestedState, State) == 0x1d8);
static_assert(offsetof(NestedHolder, Object) == 0xb8);
static_assert(offsetof(NestedOwner, Holder) == 0x28);
static_assert(offsetof(NamedOwner, Name) == 0xa8);
static_assert(offsetof(QwordPair, First) == 0x0);
static_assert(offsetof(QwordPair, Second) == 0x8);
static_assert(offsetof(DwordPairOwner, First) == 0x48);
static_assert(offsetof(DwordPairOwner, Second) == 0x4c);
static_assert(offsetof(EvaluatorOwner, Map) == 0x10);
static_assert(offsetof(EvaluatorOwner, Key) == 0x18);
} // namespace

namespace leaf {

// 0x140036cc0: Original name unknown; exact tiny accessor or recovered tail forward.
void Clear_Targeting_Reticles_RV(void* self) {
    Clear_Targeting_Reticles_PA(self);
}
REIMPL_REPLACE(0x140036cc0, leaf::Clear_Targeting_Reticles_RV);

// 0x140046c40: Original name unknown; exact tiny accessor or recovered tail forward.
void* Pointer_Array_Element_RV(void* self, std::int32_t index) {
    return static_cast<PointerArray*>(self)->Elements + index;
}
REIMPL_REPLACE(0x140046c40, leaf::Pointer_Array_Element_RV);

// 0x140058000: GameModeClass slot 84: 14035d540, 1403b7af0, 1404d75a0 take only rcx and return no xmm value; preserve rax per tail-forward rule.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t GameMode_Post_Load_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t); return (*static_cast<Fn**>(self))[84](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140058000, leaf::GameMode_Post_Load_RV);

// 0x14013e820: Original name unknown; exact tiny accessor or recovered tail forward.
std::uintptr_t Copy_Bink_To_Texture_RV(void* bink, void* texture) {
    return Copy_Bink_To_Texture_PT(texture, bink);
}
REIMPL_REPLACE(0x14013e820, leaf::Copy_Bink_To_Texture_RV);

// 0x14013e930: Original name unknown; exact tiny accessor or recovered tail forward.
void Pick_Random_Records_If_Present_RV(void* self, void* first, void* second, std::uint8_t state) {
    if (self) leaf::Pick_Random_Record_IV(self, first, second, state);
}
REIMPL_REPLACE(0x14013e930, leaf::Pick_Random_Records_If_Present_RV);

// 0x14017f6b0: Original name unknown; exact tiny accessor or recovered tail forward.
void Set_Load_Context_RV(void* context) {
    *engine::graphics::Transform_Field<void*,0x408>() = context; *engine::graphics::Transform_Field<std::uint8_t,0x99c>() = 1;
}
REIMPL_REPLACE(0x14017f6b0, leaf::Set_Load_Context_RV);

// 0x140198410: signature from call site 140198417: rcx is the loaded receiver; callers 1401837e2 and 1401b7adb define only rcx and read rax, with no xmm or stack arguments.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.


// 0x1401ba930: RefCountClass vtable confirmed by RTTI; rax retains the vtable address, not self.
void* Construct_RefCount_Base_RV(void* self) {
    reimpl::use_original_vtable(self, 0x1407ff8b8); return reimpl::at<void>(0x1407ff8b8);
}
REIMPL_REPLACE(0x1401ba930, leaf::Construct_RefCount_Base_RV);

// 0x140202490: Original name unknown; exact tiny accessor or recovered tail forward.
bool Equal_Qword_Values_RV(const void* first, const void* second) {
    return *static_cast<const std::uint64_t*>(first) == *static_cast<const std::uint64_t*>(second);
}
REIMPL_REPLACE(0x140202490, leaf::Equal_Qword_Values_RV);

// 0x140203ac0: Original name unknown; exact tiny accessor or recovered tail forward.
float Get_Indexed_Float_RV(const void* self, std::int32_t index) {
    return static_cast<const FloatTable*>(self)->Values[index];
}
REIMPL_REPLACE(0x140203ac0, leaf::Get_Indexed_Float_RV);

// 0x140207450: Original name unknown; exact tiny accessor or recovered tail forward.

// 0x14025fb10: Original name unknown; exact tiny accessor or recovered tail forward.
void Set_Global_Mode_RV(std::uint32_t mode) {
    engine::graphics::Pending_Postprocess_Mode() = static_cast<std::int32_t>(mode);
}
REIMPL_REPLACE(0x14025fb10, leaf::Set_Global_Mode_RV);

// 0x1402d7050: Original name unknown; exact tiny accessor or recovered tail forward.
void Increment_Enabled_Counter_RV(void* self) {
    auto* counter = static_cast<EnabledCounter*>(self); if (counter->Enabled) ++counter->Count;
}
REIMPL_REPLACE(0x1402d7050, leaf::Increment_Enabled_Counter_RV);

// 0x1402dc740: Original name unknown; exact tiny accessor or recovered tail forward.
std::uint32_t Add_Dword_Values_RV(void*, const std::uint32_t* first, const std::uint32_t* second) {
    return *first + *second;
}
REIMPL_REPLACE(0x1402dc740, leaf::Add_Dword_Values_RV);

// 0x140355190: Original name unknown; exact tiny accessor or recovered tail forward.
void Reset_State_Three_RV(void* self) {
    auto* object = static_cast<StateOwner*>(self); if (object->State == 3) object->State = 1;
}
REIMPL_REPLACE(0x140355190, leaf::Reset_State_Three_RV);

// 0x140395c00: Original name unknown; exact tiny accessor or recovered tail forward.
void* GameObject_Get_Bounds_From_Cull_RV(void* self) {
    return GameObject_Get_Bounds_PA(static_cast<std::uint8_t*>(self) - 0x28);
}
REIMPL_REPLACE(0x140395c00, leaf::GameObject_Get_Bounds_From_Cull_RV);

// 0x1403d42f0: comiss/setae rejects NaN; constant at 14085d690 is 52.0f.
bool Value_At_Least_52_RV(void*, const void* value) {
    return static_cast<const ThresholdValue*>(value)->Value >= 52.0f;
}
REIMPL_REPLACE(0x1403d42f0, leaf::Value_At_Least_52_RV);

// 0x1403fe710: Original name unknown; exact tiny accessor or recovered tail forward.
void Set_Nested_State_RV(void* self, std::uint32_t state) {
    static_cast<NestedOwner*>(self)->Holder->Object->State = state;
}
REIMPL_REPLACE(0x1403fe710, leaf::Set_Nested_State_RV);

// 0x140428db0: Original name unknown; exact tiny accessor or recovered tail forward.
void Set_Line_Dashes_If_Present_RV(void* self, float length, float gap, float phase) {
    if (void* object = *static_cast<void**>(self)) leaf::Generate_Dashed_Line_TM(object, length, gap, phase);
}
REIMPL_REPLACE(0x140428db0, leaf::Set_Line_Dashes_If_Present_RV);

// 0x1404af360: Original name unknown; exact tiny accessor or recovered tail forward.
void* Find_Owner_Named_Element_RV(void* self) {
    return Find_Named_Element_Entry((&engine::factions::Primary()), &static_cast<NamedOwner*>(self)->Name);
}
REIMPL_REPLACE(0x1404af360, leaf::Find_Owner_Named_Element_RV);

// 0x1404b6b00: movzx eax clears the high 24 bits before or al.
std::uint32_t Or_Byte_Values_RV(void*, const std::uint8_t* first, const std::uint8_t* second) {
    return static_cast<std::uint32_t>(*first | *second);
}
REIMPL_REPLACE(0x1404b6b00, leaf::Or_Byte_Values_RV);

// 0x1404bdf30: Original name unknown; exact tiny accessor or recovered tail forward.
std::uint32_t Clear_Qword_Pair_RV(void* self) {
    auto* pair = static_cast<QwordPair*>(self); pair->First = 0; pair->Second = 0; return 0;
}
REIMPL_REPLACE(0x1404bdf30, leaf::Clear_Qword_Pair_RV);

// 0x1404c2050: Original name unknown; exact tiny accessor or recovered tail forward.
float Get_Global_Count_As_Float_RV() {
    return static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
}
REIMPL_REPLACE(0x1404c2050, leaf::Get_Global_Count_As_Float_RV);

// 0x1404fa6d0: Original name unknown; exact tiny accessor or recovered tail forward.
bool Add_Object_To_Grid_RV(void* self, void* object, std::int32_t x, std::int32_t y) {
    return Add_Object_To_Grid_LA(self, object, x, y);
}
REIMPL_REPLACE(0x1404fa6d0, leaf::Add_Object_To_Grid_RV);

// 0x1405b06b0: Original name unknown; exact tiny accessor or recovered tail forward.
bool Set_Dword_Pair_RV(void* self, std::uint32_t first, std::uint32_t second) {
    auto* object = static_cast<DwordPairOwner*>(self); object->First = first; object->Second = second; return true;
}
REIMPL_REPLACE(0x1405b06b0, leaf::Set_Dword_Pair_RV);

// 0x1405f9598: TaskForceClass slot 32, implementation 140600060: rcx/rdx/r8, integer return; Lua callback registered by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Set_Targeting_Priorities_RV(void* self, void* script, void* parameters, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t); return (*static_cast<Fn**>(self))[32](self, script, parameters, pass_r9);
}
REIMPL_REPLACE(0x1405f9598, leaf::TaskForce_Set_Targeting_Priorities_RV);

// 0x1405f9628: TaskForceClass slot 44, implementation 1405fcec0 reads only rcx and returns a Lua value pointer; registered by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Get_Total_Health_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t); return (*static_cast<Fn**>(self))[44](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9628, leaf::TaskForce_Get_Total_Health_RV);

// 0x1406d4450: TacticalPlayerPerceptualEvaluatorClass slot 13, 1407356f0: rcx/rdx/r8/r9b; integer return, no xmm return.
std::uintptr_t Evaluate_Player_Visible_RV(void* self, void* context, double* result) {
    using Fn = std::uintptr_t (*)(void*, void*, double*, std::uint8_t); return (*static_cast<Fn**>(self))[13](self, context, result, 1);
}
REIMPL_REPLACE(0x1406d4450, leaf::Evaluate_Player_Visible_RV);

// 0x1406dfab0: PlayerPerceptualEvaluatorClass slot 11 (14001fa90); callback queued at 1406e0f68 via 1401ff040 receives only self; tail preserves rax.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Player_Evaluator_Deferred_Update_RV(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t); return (*static_cast<Fn**>(self))[11](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1406dfab0, leaf::Player_Evaluator_Deferred_Update_RV);

// 0x1406dfbd8: Original name unknown; exact tiny accessor or recovered tail forward.
void* Delete_Player_Evaluator_Subobject_RV(void* self, std::uint32_t flags) {
    return PlayerPerceptualEvaluatorClass_Delete(static_cast<std::uint8_t*>(self) - 0x88, flags);
}
REIMPL_REPLACE(0x1406dfbd8, leaf::Delete_Player_Evaluator_Subobject_RV);

// 0x1406f41c0: Original name unknown; exact tiny accessor or recovered tail forward.
void* Delete_Combat_Bonus_Subobject_RV(void* self, std::uint32_t flags) {
    return CombatBonusAbilityClass_Deleting_Destructor(static_cast<std::uint8_t*>(self) - 8, flags);
}
REIMPL_REPLACE(0x1406f41c0, leaf::Delete_Combat_Bonus_Subobject_RV);

// 0x1407254a0: Original name unknown; exact tiny accessor or recovered tail forward.
std::uint64_t Lookup_Owner_Evaluator_RV(void* self) {
    auto* owner = static_cast<EvaluatorOwner*>(self); return engine::ai::Lookup_Perception_Value(owner->Map, owner->Key);
}
REIMPL_REPLACE(0x1407254a0, leaf::Lookup_Owner_Evaluator_RV);

// 0x14072d610: TacticalLocationPerceptualEvaluatorClass slot 17: 14072ebc0 and LandLocation 1406d5ac0 read rcx/rdx/r8/r9b and return integer; xor r9d supplies zero.
std::uintptr_t Evaluate_Location_Hidden_RV(void* self, void* context, void* result) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uint32_t); return (*static_cast<Fn**>(self))[17](self, context, result, 0);
}
REIMPL_REPLACE(0x14072d610, leaf::Evaluate_Location_Hidden_RV);
} // namespace leaf
