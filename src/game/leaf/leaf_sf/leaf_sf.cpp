#include "game/ai/contrast_settings.hpp"
#include "game/ui/component_categories.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/component_tables.hpp"
#include "game/modes/manager.hpp"
#include "game/render/mesh_render.hpp"
#include "leaf_api_sf.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"

namespace {
// Original class name unknown; field evidenced by the assigned accessor.
struct Priority_SF { std::uint8_t Padding[0x110]; std::int32_t Value; };
static_assert(offsetof(Priority_SF, Value) == 0x110);
// Original class name unknown; field evidenced by the assigned accessor.
struct Multiplicity_SF { std::uint8_t Padding[0x1390]; std::int32_t Count; };
static_assert(offsetof(Multiplicity_SF, Count) == 0x1390);
// Original class name unknown; field evidenced by the assigned accessor.
struct Weights_SF { std::uint8_t Padding[0x230]; float Values[4]; };
static_assert(offsetof(Weights_SF, Values) == 0x230);
// Original class name unknown; field evidenced by the assigned accessor.
struct Reference_SF { std::uint8_t Padding[0xb8]; std::uint8_t Record[0x28]; };
static_assert(offsetof(Reference_SF, Record) == 0xb8);
// Original class name unknown; field evidenced by the assigned accessor.
struct State_SF { std::uint8_t Padding[0x270]; std::uint8_t Flags; };
static_assert(offsetof(State_SF, Flags) == 0x270);
// Original class name unknown; field evidenced by the assigned accessor.
struct EffectHolder_SF { std::uint8_t Padding[0x30]; void* Effect; };
static_assert(offsetof(EffectHolder_SF, Effect) == 0x30);
// Original class name unknown; field evidenced by the assigned accessor.
struct Disabled_SF { std::uint8_t Padding[0xa0]; std::uint8_t Flag; };
static_assert(offsetof(Disabled_SF, Flag) == 0xa0);
// Original class name unknown; field evidenced by the assigned accessor.
struct ChildId_SF { std::uint8_t Padding[0x34]; std::int32_t Id; };
static_assert(offsetof(ChildId_SF, Id) == 0x34);
// Original class name unknown; field evidenced by the assigned accessor.
struct Behavior_SF { std::uint8_t Padding[0x28]; void* Object; };
static_assert(offsetof(Behavior_SF, Object) == 0x28);
// Original class name unknown; field evidenced by the assigned accessor.
struct ObjectLink_SF { std::uint8_t Padding[0x298]; void* Link; };
static_assert(offsetof(ObjectLink_SF, Link) == 0x298);
// Original class name unknown; field evidenced by the assigned accessor.
struct Score_SF { std::uint8_t Padding[0x2c]; float Value; };
static_assert(offsetof(Score_SF, Value) == 0x2c);
// Original class name unknown; field evidenced by the assigned accessor.
struct Resource_SF { std::uint8_t Padding[0x68]; float Value; };
static_assert(offsetof(Resource_SF, Value) == 0x68);
// Original class name unknown; field evidenced by the assigned accessor.
struct ResourceHolder_SF { std::uint8_t Padding[0xc0]; Resource_SF* Resource; };
static_assert(offsetof(ResourceHolder_SF, Resource) == 0xc0);
#pragma pack(push, 1)
struct ResetState_SF { std::uint8_t Padding[0x47c]; std::uint64_t Value; };
#pragma pack(pop)
static_assert(offsetof(ResetState_SF, Value) == 0x47c);
struct DefaultPair_SF { std::uint64_t First; std::uint64_t Second; };
static_assert(offsetof(DefaultPair_SF, First) == 0);
static_assert(offsetof(DefaultPair_SF, Second) == 8);
struct FloatPair_SF { float First; float Second; };
static_assert(offsetof(FloatPair_SF, First) == 0);
static_assert(offsetof(FloatPair_SF, Second) == 4);
struct TaskForce_SF { std::uint8_t Padding[0x78]; std::uintptr_t Begin; std::uintptr_t End; };
static_assert(offsetof(TaskForce_SF, Begin) == 0x78);
static_assert(offsetof(TaskForce_SF, End) == 0x80);
struct Invalidation_SF { std::uint8_t Padding[0x7c]; std::uint8_t Valid; std::uint8_t Gap[0x57]; std::uint32_t Generation; };
static_assert(offsetof(Invalidation_SF, Valid) == 0x7c);
static_assert(offsetof(Invalidation_SF, Generation) == 0xd4);
template<class Fn> Fn Slot_SF(void* self, std::size_t slot) { return (*static_cast<Fn**>(self))[slot]; }
} // namespace
namespace leaf {

// 0x14010c330: Original name unknown; recovered from the assigned instructions.
bool Compare_Priority_SF(const void* lhs, const void* rhs) { return static_cast<const Priority_SF*>(lhs)->Value < static_cast<const Priority_SF*>(rhs)->Value; }
REIMPL_REPLACE(0x14010c330, leaf::Compare_Priority_SF);

// 0x14012dee0: Original name unknown; recovered from the assigned instructions.
std::uint32_t Force_Model_Child_Visibility_SF(void* self) { return Update_Model_Child_Visibility_OW(self, 1); }
REIMPL_REPLACE(0x14012dee0, leaf::Force_Model_Child_Visibility_SF);

// 0x14013d800: Target 140187b10 checks +90, then calls the void 14017f6d0 on +80.
void Dirty_Render_Pointer_If_Present_SF(void* self) {engine::graphics::Bind_Mesh_Transforms_If_Present(self);}
// Registered by render/mesh_render.cpp.

// 0x14013f310: Original name unknown; recovered from the assigned instructions.
void Set_Primary_Device_Gamma_SF(float gamma) { Set_Device_Gamma_MT(0, gamma); }
REIMPL_REPLACE(0x14013f310, leaf::Set_Primary_Device_Gamma_SF);

// 0x14013f430: Original name unknown; recovered from the assigned instructions.
bool Render_Resource_Is_Available_SF(std::uint32_t kind) { return Render_Resource_Is_Available_MU(kind); }
REIMPL_REPLACE(0x14013f430, leaf::Render_Resource_Is_Available_SF);

// 0x14015d850: Both stores are qwords, including the zero upper dwords.
void* Initialize_Default_Pair_SF(void* self) { auto* p=static_cast<DefaultPair_SF*>(self); p->First=0x43160000; p->Second=0x3d4ccccd; return self; }
REIMPL_REPLACE(0x14015d850, leaf::Initialize_Default_Pair_SF);

// 0x14018ce90: alD3dEffect slot 13, implementation 1401b15a0 reads only RCX and returns EAX; preserve all integer positions.
std::uintptr_t Effect_Get_Value_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { auto* effect=static_cast<EffectHolder_SF*>(self)->Effect; using Fn=std::uintptr_t (*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return Slot_SF<Fn>(effect,13)(effect,pass_rdx,pass_r8,pass_r9); }
REIMPL_REPLACE(0x14018ce90, leaf::Effect_Get_Value_SF);

// 0x14019dc10: Original name unknown; recovered from the assigned instructions.
bool Has_Multiple_Items_SF(const void* self) { return static_cast<const Multiplicity_SF*>(self)->Count > 1; }
REIMPL_REPLACE(0x14019dc10, leaf::Has_Multiple_Items_SF);

// 0x140203c20: MOVSXD leaves the signed index in RAX.
std::int64_t Set_Indexed_Weight_SF(void* self, std::int32_t index, float value) { static_cast<Weights_SF*>(self)->Values[index]=value; return index; }
REIMPL_REPLACE(0x140203c20, leaf::Set_Indexed_Weight_SF);

// 0x1402647e0: Original name unknown; recovered from the assigned instructions.
void* Copy_Referenced_Member_SF(void* self, void* destination) { return Assign_Referenced_Record_CU(destination, static_cast<Reference_SF*>(self)->Record); }
REIMPL_REPLACE(0x1402647e0, leaf::Copy_Referenced_Member_SF);

// 0x140286350: Original name unknown; recovered from the assigned instructions.
std::uint32_t Clear_State_Value_SF(void* self) { static_cast<ResetState_SF*>(self)->Value=0; return 0; }
REIMPL_REPLACE(0x140286350, leaf::Clear_State_Value_SF);

// 0x14034a770: BaseComponentClass vtable; empty color destructor leaves the vtable address in RAX.
std::uintptr_t BaseComponent_Destroy_SF(void* self) { if(auto* owner=engine::ui::Peek_Command_Bar())engine::ui::Detach_Component_Category(owner,self); engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Base);  return reinterpret_cast<std::uintptr_t>(engine::ui::Component_Table(engine::ui::Component_Kind::Base)); }
REIMPL_REPLACE(0x14034a770, leaf::BaseComponent_Destroy_SF);

// 0x14034ce10: Original name unknown; recovered from the assigned instructions.
std::uint32_t Get_State_Bit_Six_SF(const void* self) { return (static_cast<const State_SF*>(self)->Flags >> 6) & 1u; }
REIMPL_REPLACE(0x14034ce10, leaf::Get_State_Bit_Six_SF);

// 0x1404327a0: Original name unknown; recovered from the assigned instructions.
float Get_Resource_Value_SF(void*, const void* holder) { return static_cast<const ResourceHolder_SF*>(holder)->Resource->Value; }
REIMPL_REPLACE(0x1404327a0, leaf::Get_Resource_Value_SF);

// 0x1404d9fb0: AIPerceptionSystemClass slot 12, implementation 1404df960 reads RCX only; RAX passes through. Queued by 1404df520 through 1401ff040; preserve all integer positions.
std::uintptr_t AIPerception_Post_Load_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { using Fn=std::uintptr_t (*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return Slot_SF<Fn>(self,12)(self,pass_rdx,pass_r8,pass_r9); }
REIMPL_REPLACE(0x1404d9fb0, leaf::AIPerception_Post_Load_SF);

// 0x1404db048: Original name unknown; recovered from the assigned instructions.
void* AITargetPerceptionNode_Delete_Adjusted_SF(void* self, std::uint32_t flags) { return AITargetPerceptionNodeClass_Delete_MI(static_cast<std::uint8_t*>(self)-8,flags); }
REIMPL_REPLACE(0x1404db048, leaf::AITargetPerceptionNode_Delete_Adjusted_SF);

// 0x1404e4510: 1404e0180 forwards to 14064c4d0, uint32_t(void*).
std::uint32_t Schedule_AI_System_SF(void* self) { return leaf::Schedule_Serviced_AI_SE(self); }
REIMPL_REPLACE(0x1404e4510, leaf::Schedule_AI_System_SF);

// 0x1405688e0: TargetingBehaviorClass/TeamTargetingBehaviorClass slot 27, 140565f90 reads RCX/DL, no floating or stack parameters; RAX passes through.
std::uintptr_t Targeting_Force_Update_SF(void* self, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { using Fn=std::uintptr_t (*)(void*,std::uint8_t,std::uintptr_t,std::uintptr_t); return Slot_SF<Fn>(self,27)(self,1,pass_r8,pass_r9); }
REIMPL_REPLACE(0x1405688e0, leaf::Targeting_Force_Update_SF);

// 0x140579da0: Original name unknown; recovered from the assigned instructions.
luascript::LuaTable* Guard_Target_Mode_Two_SF(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* args) { return GameObjectWrapper_Guard_Target(self,script,args,2); }
REIMPL_REPLACE(0x140579da0, leaf::Guard_Target_Mode_Two_SF);

// 0x1405d9e00: Original name unknown; recovered from the assigned instructions.
bool Is_Enabled_SF(const void* self) { return static_cast<const Disabled_SF*>(self)->Flag == 0; }
REIMPL_REPLACE(0x1405d9e00, leaf::Is_Enabled_SF);

// 0x1405f3420: Original name unknown; recovered from the assigned instructions.
std::uintptr_t Clear_Global_Resource_Hash_SF() { return engine::ai::Clear_Global_Contrast(); }
REIMPL_REPLACE(0x1405f3420, leaf::Clear_Global_Resource_Hash_SF);

// 0x1405f55e0: Original name unknown; recovered from the assigned instructions.
void* Find_Global_Child_SF(const void* self) { return Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),static_cast<const ChildId_SF*>(self)->Id); }
REIMPL_REPLACE(0x1405f55e0, leaf::Find_Global_Child_SF);

// 0x1405f9610: TaskForceClass slot 42, 1405fd100 reads RCX only and returns RAX; Lua callback registered at 1405f9172.
std::uintptr_t TaskForce_Get_Units_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { using Fn=std::uintptr_t (*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return Slot_SF<Fn>(self,42)(self,pass_rdx,pass_r8,pass_r9); }
REIMPL_REPLACE(0x1405f9610, leaf::TaskForce_Get_Units_SF);

// 0x1405fca10: Original name unknown; recovered from the assigned instructions.
std::int64_t TaskForce_Get_Unit_Count_SF(const void* self) { auto* p=static_cast<const TaskForce_SF*>(self); return static_cast<std::int64_t>(p->End-p->Begin) >> 3; }
REIMPL_REPLACE(0x1405fca10, leaf::TaskForce_Get_Unit_Count_SF);

// 0x1406360b0: Original name unknown; recovered from the assigned instructions.
std::uintptr_t Clear_Movement_Threshold_SF(void* self) { return Set_Movement_Threshold_PG(static_cast<Behavior_SF*>(self)->Object,0.0f); }
REIMPL_REPLACE(0x1406360b0, leaf::Clear_Movement_Threshold_SF);

// 0x140638930: Original name unknown; recovered from the assigned instructions.
void* Combatant_Get_Object_Link_SF(const void* self) { return static_cast<const ObjectLink_SF*>(static_cast<const Behavior_SF*>(self)->Object)->Link; }
REIMPL_REPLACE(0x140638930, leaf::Combatant_Get_Object_Link_SF);

// 0x140638af0: CombatantBehaviorClass slot 44, 140638860 reads RCX only and returns AL; no floating or stack parameters.
std::uintptr_t Combatant_Check_State_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { using Fn=std::uintptr_t (*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return Slot_SF<Fn>(self,44)(self,pass_rdx,pass_r8,pass_r9); }
REIMPL_REPLACE(0x140638af0, leaf::Combatant_Check_State_SF);

// 0x1406491f0: Original name unknown; recovered from the assigned instructions.
void Invalidate_Generation_SF(void* self) { auto* p=static_cast<Invalidation_SF*>(self); ++p->Generation; p->Valid=0; }
REIMPL_REPLACE(0x1406491f0, leaf::Invalidate_Generation_SF);

// 0x1406b5fa0: COMISS/SETA gives false for unordered comparisons.
bool Compare_Score_Descending_SF(const void* lhs, const void* rhs) { return static_cast<const Score_SF*>(rhs)->Value > static_cast<const Score_SF*>(lhs)->Value; }
REIMPL_REPLACE(0x1406b5fa0, leaf::Compare_Score_Descending_SF);

// 0x1406cc2c0: Original name unknown; recovered from the assigned instructions.
void* Initialize_Negative_Pair_SF(void* self) { auto* p=static_cast<FloatPair_SF*>(self); p->First=-1.0f; p->Second=-1.0f; return self; }
REIMPL_REPLACE(0x1406cc2c0, leaf::Initialize_Negative_Pair_SF);

// 0x1406d7f64: Original name unknown; recovered from the assigned instructions.
void* GameObjectPerceptualEvaluator_Delete_Adjusted_SF(void* self, std::uint32_t flags) { return GameObjectPerceptualEvaluatorClass_Delete(static_cast<std::uint8_t*>(self)-0x88,flags); }
REIMPL_REPLACE(0x1406d7f64, leaf::GameObjectPerceptualEvaluator_Delete_Adjusted_SF);

// 0x14072d5d0: PerceptualEvaluator subclasses slot 15; 14072db60/1406d3550 use RCX/RDX/R8, optional R9 flag, integer return and double output through R8. Callback 14072f050.
std::uintptr_t Evaluate_Location_Without_Flag_SF(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t) { using Fn=std::uintptr_t (*)(void*,std::uintptr_t,std::uintptr_t,std::uint32_t); return Slot_SF<Fn>(self,15)(self,pass_rdx,pass_r8,0); }
REIMPL_REPLACE(0x14072d5d0, leaf::Evaluate_Location_Without_Flag_SF);

} // namespace leaf
