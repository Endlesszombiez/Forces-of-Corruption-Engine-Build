#include "game/production/pending_records.hpp"
#include "game/lua/lua_api.hpp"
#include <stdexcept>
#include "game/config/game_constants.hpp"
#include "game/ui/retry_callbacks.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/texture_quality.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/device_state.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include <d3d9.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown; layouts follow the loads/stores at the assigned addresses.
struct Pointer_Range_RX { std::uintptr_t First; std::uintptr_t Last; };
static_assert(offsetof(Pointer_Range_RX, First)==0);
static_assert(offsetof(Pointer_Range_RX, Last)==8);
struct Effect_Owner_RX { std::uint8_t Pad[0x68]; void* Effect; };
static_assert(offsetof(Effect_Owner_RX, Effect)==0x68);
struct Lua_State_Owner_RX { std::uint8_t Pad[0x58]; void* State; };
static_assert(offsetof(Lua_State_Owner_RX, State)==0x58);
struct Float_Pair_Owner_RX { std::uint8_t Pad[0x60]; float First; float Second; };
static_assert(offsetof(Float_Pair_Owner_RX, First)==0x60);
static_assert(offsetof(Float_Pair_Owner_RX, Second)==0x64);
struct Pointer_Slots_RX { std::uint8_t Pad[0x48]; void* Slots[1]; };
static_assert(offsetof(Pointer_Slots_RX, Slots)==0x48);
struct Threshold_Object_RX { std::uint8_t Pad[0x500]; float Value; };
static_assert(offsetof(Threshold_Object_RX, Value)==0x500);
struct Embedded_Record_RX { std::uint8_t Pad[0x150]; std::uint8_t Record[1]; };
static_assert(offsetof(Embedded_Record_RX, Record)==0x150);
struct Record_Owner_RX { std::uint8_t Pad[0xb8]; Embedded_Record_RX* Object; };
static_assert(offsetof(Record_Owner_RX, Object)==0xb8);
struct Flag_Object_RX { std::uint8_t Pad[0x39]; std::uint8_t Flag; };
static_assert(offsetof(Flag_Object_RX, Flag)==0x39);
struct Flag_Intermediate_RX { std::uint8_t Pad[0x108]; Flag_Object_RX* Object; };
static_assert(offsetof(Flag_Intermediate_RX, Object)==0x108);
struct Flag_Owner_RX { std::uint8_t Pad[0x28]; Flag_Intermediate_RX* Object; };
static_assert(offsetof(Flag_Owner_RX, Object)==0x28);
struct State_Record_RX { std::uint8_t Pad[0x24]; std::uint32_t State; std::uint8_t Pad28[0x20]; std::uint8_t Flag; };
static_assert(offsetof(State_Record_RX, State)==0x24);
static_assert(offsetof(State_Record_RX, Flag)==0x48);
// MSVC locale facet reference count, observed at +8 in 1405822d0.
struct Facet_RX { void* Vtable; volatile long References; };
static_assert(offsetof(Facet_RX, References)==8);
}

namespace leaf {
// CRT length-error helper; the original has no return after the throw.
[[noreturn]] void Throw_Container_Length_RX() {
    throw std::length_error("vector too long");
}
REIMPL_REPLACE(0x140022630, leaf::Throw_Container_Length_RX);

std::int64_t Pointer_Range_Count_RX(void* self) {
    const auto* range=static_cast<Pointer_Range_RX*>(self);
    return static_cast<std::int64_t>(range->Last-range->First)>>3;
}
REIMPL_REPLACE(0x1400478c0, leaf::Pointer_Range_Count_RX);

std::uint64_t Set_Global_Stage_Transform_RX(std::int32_t stage, std::uint32_t mode, const float* matrix) {
    return Set_Global_Stage_Transform_PP(stage,mode,matrix);
}
REIMPL_REPLACE(0x14013d880, leaf::Set_Global_Stage_Transform_RX);

// Caller 140066980 ignores RAX; 14018a530 is the void shader reload routine.
void Reload_Shaders_If_Enabled_RX(std::uint8_t force) {
    if(engine::graphics::Render_Readiness().Resources_Initialized!=0)
        leaf::Reload_Shaders_VD(force);
}
REIMPL_REPLACE(0x14013e190, leaf::Reload_Shaders_If_Enabled_RX);

// IDirect3DDevice9 slot 89 (0x2c8): SetFVF.


// Signature from call site 1401b0207: RCX=effect, RDX=name, R8=data,
// R9D=byte count (callers 1401b5c10, 1401908d0). ID3DXBaseEffect slot 20, SetValue.
std::int32_t Set_Effect_Value_RX(void* self, const char* name, const void* data, std::uint32_t bytes) {
    void* effect=static_cast<Effect_Owner_RX*>(self)->Effect;
    using Fn=std::int32_t(*)(void*,const char*,const void*,std::uint32_t);
    return (*static_cast<Fn**>(effect))[20](effect,name,data,bytes);
}
REIMPL_REPLACE(0x1401b0200, leaf::Set_Effect_Value_RX);

void Prefetch_If_Enabled_RX(const void* data) {engine::graphics::Prefetch_Spatial_T0(data);}

// ThreadClass vtable from RTTI; RAX contains the vtable address at RET.


std::uint32_t Lua_State_Checksum_RX(void* self, std::uint32_t seed) {
    return leaf::security_hash_state(static_cast<lua50::lua_State*>(static_cast<Lua_State_Owner_RX*>(self)->State),seed);
}
REIMPL_REPLACE(0x140243630, leaf::Lua_State_Checksum_RX);

// LuaUserVar slot 18, implementation 140245ca0: integer/pointer result,
// no parameters beyond the receiver (also override 1402586d0).
// Registered as Is_Pool_Safe at 140249c84.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Lua_Is_Pool_Safe_RX(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn=std::uintptr_t(*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[18](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14024a10c, leaf::Lua_Is_Pool_Safe_RX);

std::uintptr_t Xor_Pointer_Cookie_RX(std::uintptr_t value) { return value^0xdeadbeefULL; }
REIMPL_REPLACE(0x14024a890, leaf::Xor_Pointer_Cookie_RX);
std::int32_t Evict_Managed_Resources_RX() { return Evict_Managed_Resources_LY(); }
REIMPL_REPLACE(0x14025fb20, leaf::Evict_Managed_Resources_RX);
std::uint32_t Set_Global_Byte_Value_RX(std::uint8_t value) {
    *engine::input::Force_Software_Cursor_Field()=value;
    return value;
}
REIMPL_REPLACE(0x140263290, leaf::Set_Global_Byte_Value_RX);
void Set_Float_Pair_RX(void* self, float first, float second) {
    auto* object=static_cast<Float_Pair_Owner_RX*>(self);
    object->First=first; object->Second=second;
}
REIMPL_REPLACE(0x140267fe0, leaf::Set_Float_Pair_RX);
void* BaseComponent_Clear_Output_RX(void*, std::uint64_t* output) { *output=0; return output; }
REIMPL_REPLACE(0x14034bdb0, leaf::BaseComponent_Clear_Output_RX);
std::int64_t Set_Pointer_Slot_RX(void* self, void* value, std::int32_t index) {
    static_cast<Pointer_Slots_RX*>(self)->Slots[index]=value;
    return index; // MOVSXD leaves the signed index in RAX.
}
REIMPL_REPLACE(0x140353ad0, leaf::Set_Pointer_Slot_RX);
// Float4's empty destructor, 1401f9440, takes the incoming fourth argument.
void Destroy_Fourth_Color_RX(void*, std::uintptr_t, std::uintptr_t, void* color) {
    reimpl::original<void(*)(void*)>(0x1401f9440)(color);
}
REIMPL_REPLACE(0x140364ef0, leaf::Destroy_Fourth_Color_RX);
bool Is_Below_Global_Threshold_RX(void* self) {
    return *engine::config::Game_Constants_Field<float,0x11b40>()>=static_cast<Threshold_Object_RX*>(self)->Value;
}
REIMPL_REPLACE(0x140372210, leaf::Is_Below_Global_Threshold_RX);
std::uint32_t Or_Dword_Inputs_RX(void*, const std::uint32_t* first, const std::uint32_t* second) { return *first|*second; }
REIMPL_REPLACE(0x1403f3780, leaf::Or_Dword_Inputs_RX);
void* Get_Embedded_Record_RX(void*, void* owner) { return static_cast<Record_Owner_RX*>(owner)->Object->Record; }
REIMPL_REPLACE(0x1403f8b60, leaf::Get_Embedded_Record_RX);
void Set_Global_Pointer_Pair_RX(std::uintptr_t first, std::uintptr_t second) {
    engine::ui::Retry_Callbacks().Open=reinterpret_cast<void(*)()>(first);
    engine::ui::Retry_Callbacks().Ready=reinterpret_cast<std::uint32_t(*)()>(second);
}
REIMPL_REPLACE(0x140463c80, leaf::Set_Global_Pointer_Pair_RX);
std::uint32_t Get_Nested_Byte_Flag_RX(void* self) { return static_cast<Flag_Owner_RX*>(self)->Object->Object->Flag; }
REIMPL_REPLACE(0x1404f5920, leaf::Get_Nested_Byte_Flag_RX);
void Set_State_And_Flag_RX(void* self, std::uint32_t state, std::uint8_t flag) {
    auto* object=static_cast<State_Record_RX*>(self);
    object->State=state; object->Flag=flag;
}
REIMPL_REPLACE(0x140532620, leaf::Set_State_And_Flag_RX);
// 140340f20 tail-forwards to the recovered void reset 1403409f0.
void Reset_State_Storage_RX(void* self) { leaf::Reset_Retreat_State_ABP(self); }
REIMPL_REPLACE(0x140534b10, leaf::Reset_State_Storage_RX);
std::uint64_t Snapshot_Global_Qword_RX() {
    auto* vector=static_cast<game_stl::Vector<void*>*>(engine::production::Pending_Records());
    const auto value=reinterpret_cast<std::uintptr_t>(vector->First);
    vector->Last=vector->First;
    return value;
}
REIMPL_REPLACE(0x14053d520, leaf::Snapshot_Global_Qword_RX);
void Locale_Facet_Add_Ref_RX(void* self) { _InterlockedIncrement(&static_cast<Facet_RX*>(self)->References); }
REIMPL_REPLACE(0x1405822d0, leaf::Locale_Facet_Add_Ref_RX);

// TaskForceClass slot 34, 1405fd320: receiver only, pointer return.
// Callback Is_Valid registered by 1405f8760 at 1405f8eba.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Is_Valid_RX(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn=std::uintptr_t(*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[34](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f95b0, leaf::TaskForce_Is_Valid_RX);
// TaskForceClass slot 24. Implementations 1405fc3b0, 1406cf370,
// 1406e7940 and 1406ec410 use integer arguments (this, script, arguments)
// and return Lua result pointers. Move_To callback in 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Move_To_RX(void* self, void* script, void* arguments, std::uintptr_t pass_r9) {
    using Fn=std::uintptr_t(*)(void*, void*, void*, std::uintptr_t);
    return (*static_cast<Fn**>(self))[24](self, script, arguments, pass_r9);
}
REIMPL_REPLACE(0x1405f9640, leaf::TaskForce_Move_To_RX);
void Check_Nonnull_Callback_RX(void* self, void* value) {
    if(value) reimpl::original<void(*)(void*,void*)>(0x14001fa90)(self,value);
}
REIMPL_REPLACE(0x140635590, leaf::Check_Nonnull_Callback_RX);
// PlayerPerceptualEvaluatorClass secondary SignalListener receiver (-0x88).
// Slot 12: 1406e1690, Galactic override 14066d6c0; (this, player).
// Rule 5 preserves integer/residual RAX from either implementation.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Clear_Perceptual_Player_RX(void* secondary, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    void* self=static_cast<std::uint8_t*>(secondary)-0x88;
    using Fn=std::uintptr_t(*)(void*, void*, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[12](self, nullptr, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1406e1680, leaf::Clear_Perceptual_Player_RX);
// CancelSpecialAbilityClass / CombatBonusAbilityClass slot 30:
// 1406f3fc0 and 1406f42d0 read this, source and target, return in RAX/AL.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Activate_Special_Ability_RX(void* self, void* source, void* target, std::uintptr_t pass_r9) {
    using Fn=std::uintptr_t(*)(void*, void*, void*, std::uintptr_t);
    return (*static_cast<Fn**>(self))[30](self, source, target, pass_r9);
}
REIMPL_REPLACE(0x1406f40b0, leaf::Activate_Special_Ability_RX);
void* ForceHealing_Deleting_Destroy_Adjusted_RX(void* self, std::uint32_t flags) {
    return ForceHealingAbilityClass_Deleting_Destroy(static_cast<std::uint8_t*>(self)-8,flags);
}
REIMPL_REPLACE(0x1406fb844, leaf::ForceHealing_Deleting_Destroy_Adjusted_RX);
// TacticalLocationPerceptualEvaluatorClass slot 16, 14072ea70:
// (this, context, double* output, byte visible), AL success result.
// Callback registered by 14072ef80 at 14072f653; R9B is forced to 1.
bool Evaluate_Visible_Location_RX(void* self, void* context, double* output) {
    using Fn=bool(*)(void*,void*,double*,std::uint8_t);
    return (*static_cast<Fn**>(self))[16](self,context,output,1);
}
REIMPL_REPLACE(0x14072de60, leaf::Evaluate_Visible_Location_RX);
} // namespace leaf
