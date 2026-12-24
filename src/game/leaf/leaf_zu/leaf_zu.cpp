#include "game/application/space_restore_trace.hpp"
#include "game/render/mesh_additive.hpp"
#include "game/leaf/leaf_ez/leaf_api_ez.hpp"
#include "game/leaf/leaf_ez/leaf_api_ez.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/config/damage.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/indexed_access.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/statics/model_slot_settings.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/players/default_registry.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/ability/callbacks.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
// Leaf ZU: layouts and calls recovered from the original x64 instructions.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
struct Vec_ZU { float X, Y, Z; };
static_assert(sizeof(Vec_ZU)==12);
// GameObjectClass fields read by these abilities, from 1406cc640/140719c90.
struct Object_ZU {
    void** Vtable; std::uint8_t Pad08[0x48]; std::uint32_t Id;
    std::uint32_t Pad54; std::int32_t Owner; std::uint8_t Pad5c[0x1c];
    Vec_ZU Position; Vec_ZU Facing; std::uint8_t Pad90[0x70];
    void* AbilityData; std::uint8_t Pad108[0x190]; void* Type;
    std::uint8_t Pad2a0[0x10]; Object_ZU* Parent; std::uint8_t Pad2b8[0x7d];
    std::uint8_t HeroSlot;
};
static_assert(offsetof(Object_ZU,Id)==0x50);
static_assert(offsetof(Object_ZU,Owner)==0x58);
static_assert(offsetof(Object_ZU,Position)==0x78);
static_assert(offsetof(Object_ZU,Facing)==0x84);
static_assert(offsetof(Object_ZU,AbilityData)==0x100);
static_assert(offsetof(Object_ZU,Type)==0x298);
static_assert(offsetof(Object_ZU,Parent)==0x2b0);
static_assert(offsetof(Object_ZU,HeroSlot)==0x335);
struct Spawn_Type_ZU { std::uint8_t Pad[0xa9]; std::uint8_t Indigenous; };
static_assert(offsetof(Spawn_Type_ZU,Indigenous)==0xa9);
struct Owner_Type_ZU { std::uint8_t Pad[0x10b]; std::uint8_t Indigenous; };
static_assert(offsetof(Owner_Type_ZU,Indigenous)==0x10b);
struct Owner_ZU { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; Owner_Type_ZU* Type; };
static_assert(offsetof(Owner_ZU,Id)==0x4c);
static_assert(offsetof(Owner_ZU,Type)==0x68);
struct Game_ZU { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Game_ZU,Registry)==0x18);
struct Contamination_ZU { std::uint8_t Pad[0x2c0]; std::int32_t State; std::uint32_t ObjectId; };
static_assert(offsetof(Contamination_ZU,State)==0x2c0);
static_assert(offsetof(Contamination_ZU,ObjectId)==0x2c4);
struct Ability_Record_ZU { std::uint8_t Pad[0x1a0]; void* Event; };
static_assert(offsetof(Ability_Record_ZU,Event)==0x1a0);
struct Infection_Data_ZU { std::uint8_t Pad[0x158]; game_stl::String AbilityName; std::uint32_t TargetId; std::uint8_t Active; };
static_assert(offsetof(Infection_Data_ZU,AbilityName)==0x158);
static_assert(offsetof(Infection_Data_ZU,TargetId)==0x178);
static_assert(offsetof(Infection_Data_ZU,Active)==0x17c);
struct Ability_ZU { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x150]; void* ProjectileType; std::uint8_t Pad190[0x28]; void* InfectionType; };
static_assert(offsetof(Ability_ZU,Name)==0x18);
static_assert(offsetof(Ability_ZU,ProjectileType)==0x188);
static_assert(offsetof(Ability_ZU,InfectionType)==0x1b8);
struct Projectile_Type_ZU { std::uint8_t Pad[0x1fe8]; std::int32_t Kind; };
static_assert(offsetof(Projectile_Type_ZU,Kind)==0x1fe8);
void* Registry_ZU() { return (*engine::modes::Manager_Field<Game_ZU*,0x38>())->Registry; }
std::int32_t Owner_Count_ZU() {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>()))>>3);
}
// The three concrete slot-5 implementations (1406f8d10, 1406cc810,
// 140719e50) consume self/object/target and return AL, with no fourth argument.
bool Can_Activate_ZU(void* self, void* object, void* target) {
    return (*static_cast<bool(***)(void*,void*,void*)>(self))[5](self,object,target);
}
// signature from call site: slot 2 gets RCX receiver and EDX behavior id.
void* Behavior_ZU(void* object, std::uint32_t id) {
    return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,id);
}
void Begin_Infection_ZU(Ability_ZU* ability,Object_ZU* object,Object_ZU* target,Infection_Data_ZU* data) {
    Vec_ZU facing;
    leaf::Direction_To_Euler_BV(&facing,&object->Position,&target->Position);
    facing.X=0; facing.Y=0;
    leaf::Set_Object_Position_Pair(object,&facing.X);
    leaf::Refresh_Object_Then_Forward(object);
    leaf::Lock_Current_Orders_ZH(object,1);
    data->Active=1; data->TargetId=target->Id;
    if(void* behavior=Behavior_ZU(object,9)) {
        // signature from call site 1406cc71b / 140719de7: RCX only;
        // RDX is the vtable scratch, and no result is consumed (slot 24).
        (*static_cast<void(***)(void*)>(behavior))[24](behavior);
    }
    if(&data->AbilityName!=&ability->Name)
        leaf::Assign_String_TA(&data->AbilityName,ability->Name.c_str(),ability->Name.Size);
}
}
namespace leaf {
void Spawn_Indigenous_Owner_ZU(void*,void* object) {
    if(!object) return;
    auto* obj=static_cast<Object_ZU*>(object);
    if(!static_cast<Spawn_Type_ZU*>(obj->Type)->Indigenous) return;
    void* mode=Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>());
    if(!mode || Int32_2F4_Of_Sub_B8_Or_Minus1(mode)!=4) return;
    for(std::int32_t i=0;i<Owner_Count_ZU();++i) {
        auto* owner=static_cast<Owner_ZU*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));
        if(owner && owner->Type->Indigenous) { Change_Object_Owner_ZH(obj,owner->Id,nullptr); break; }
    }
}
REIMPL_REPLACE(0x1405314f0,leaf::Spawn_Indigenous_Owner_ZU);
// RadioactiveContaminateAbilityClass slot 15; R8D passes to Visit_Targets.
void Clear_Radioactive_Contamination_ZU(void* self,void* object,std::int32_t force) {
    auto* obj=static_cast<Object_ZU*>(object);
    auto* state=static_cast<Contamination_ZU*>(obj->AbilityData);
    if(!state || state->State!=0) return;
    SpecialAbilityClass_Visit_Targets_MB(self,object,force);
    state=static_cast<Contamination_ZU*>(obj->AbilityData);
    if(state && state->ObjectId!=0x3fffff) {
        void* found=::collision::Find_Object_By_Id(Registry_ZU(),state->ObjectId);
        if(found) Queue_Object_Removal_ZJ(Registry_ZU(),found);
        state->ObjectId=0x3fffff;
    }
    auto* record=static_cast<Ability_Record_ZU*>(Scan_Records_From_Index_Entry(object,0x32));
    if(record && record->Event) Set_Object_Loop_Audio_BU(object,0,record->Event);
}
REIMPL_REPLACE(0x140712c60,leaf::Clear_Radioactive_Contamination_ZU);
bool Eliminate_Hero_ZU(void* self,void* object,void* target) {
    if(!Can_Activate_ZU(self,object,target)) return false;
    auto* victim=static_cast<Object_ZU*>(target);
    if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(target))) {
        Hero_Defeated_ZI(target,object);
        Report_Hero_Defeated(object,target);
        Schedule_Hero_Respawn_ZI(target,nullptr,0.0f,0);
        reimpl::original<void(*)(void*)>(0x14048cf20)(target);
    } else {
        if(victim->HeroSlot==0xff) return false;
        void* behavior=Behavior_ZU(target,3);
        if(!behavior || !reimpl::original<bool(*)(void*)>(0x1403fa0d0)(behavior)) return false;
        reimpl::original<void(*)(void*,void*)>(0x1403fad70)(behavior,object);
        reimpl::original<void(*)(void*,void*)>(0x1403a0500)(object,target);
        reimpl::original<void(*)(void*)>(0x1403ff1f0)(behavior);
    }
    Apply_Effect_To_Two_Objects_CG(self,object,target);
    return true;
}
REIMPL_REPLACE(0x1406f8c20,leaf::Eliminate_Hero_ZU);
bool Infect_Target_ZU(void* self,void* object,void* target) {
    if(!Can_Activate_ZU(self,object,target)) return false;
    auto* obj=static_cast<Object_ZU*>(object);
    auto* data=static_cast<Infection_Data_ZU*>(obj->AbilityData);
    if(!data || !Check_Target_With_Script_Override(self,object,target,nullptr) ||
       Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
    auto* ability=static_cast<Ability_ZU*>(self);
    if(!ability->InfectionType) return false;
    Begin_Infection_ZU(ability,obj,static_cast<Object_ZU*>(target),data);
    Apply_Effect_To_Two_Objects_CG(self,object,target);
    return true;
}
REIMPL_REPLACE(0x1406cc640,leaf::Infect_Target_ZU);
bool Plant_Remote_Bomb_ZU(void* self,void* object,void* target) {
    if(!Can_Activate_ZU(self,object,target)) return false;
    auto* obj=static_cast<Object_ZU*>(object);
    auto* victim=static_cast<Object_ZU*>(target);
    auto* data=static_cast<Infection_Data_ZU*>(obj->AbilityData);
    if(!data) return false;
    Object_ZU* check=victim;
    if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target)) && victim->Parent) check=victim->Parent;
    if(!Check_Target_With_Script_Override(self,object,check,nullptr) ||
       Check_Target_Exclusion_With_Script_Override(self,object,check,nullptr)) return false;
    auto* ability=static_cast<Ability_ZU*>(self);
    if(!ability->ProjectileType || static_cast<Projectile_Type_ZU*>(ability->ProjectileType)->Kind!=3) return false;
    float angle=0, speed=0; Vec_ZU position;
    const auto* to=static_cast<float*>( ::gameobject::Position_With_Type_Offset<void*, void*>(target,&position));
    if(!Solve_Projectile_Launch_CG(ability->ProjectileType,&obj->Position.X,to,&angle,&speed)) return false;
    Begin_Infection_ZU(ability,obj,victim,data);
    Apply_Effect_To_Two_Objects_CG(self,object,target);
    return true;
}
REIMPL_REPLACE(0x140719c90,leaf::Plant_Remote_Bomb_ZU);
}

namespace {
// Restore-unit ability's modifier banks, each an MSVC hash map of 0x20 bytes.
struct Modifier_Banks_ZU { std::uint8_t Bank[11][0x20]; };
static_assert(sizeof(Modifier_Banks_ZU)==0x160);
struct Combat_Data_ZU { std::uint8_t Pad[0x138]; Modifier_Banks_ZU* Modifiers; };
static_assert(offsetof(Combat_Data_ZU,Modifiers)==0x138);
struct Combat_Object_ZU { std::uint8_t Pad[0xf0]; Combat_Data_ZU* Data; };
static_assert(offsetof(Combat_Object_ZU,Data)==0xf0);
struct Restore_Ability_ZU { std::uint8_t Pad[0x19c]; std::int32_t Index; };
static_assert(offsetof(Restore_Ability_ZU,Index)==0x19c);
struct Object_Key_ZU { std::uint8_t Storage[0x20]; };
static_assert(sizeof(Object_Key_ZU)==0x20);
struct Move_State_ZU {
    std::uint8_t Pad[0x14]; Vec_ZU Destination;
    std::uint8_t Pad20[0xc]; Vec_ZU Origin;
    std::uint8_t Pad38[0x10]; std::int32_t State;
    std::uint32_t Clear; std::uint8_t Pad50[0xc]; std::uint32_t Timer;
};
static_assert(offsetof(Move_State_ZU,Destination)==0x14);
static_assert(offsetof(Move_State_ZU,Origin)==0x2c);
static_assert(offsetof(Move_State_ZU,State)==0x48);
static_assert(offsetof(Move_State_ZU,Clear)==0x4c);
static_assert(offsetof(Move_State_ZU,Timer)==0x5c);
struct Locomotor_Object_ZU {
    std::uint8_t Pad[0x78]; Vec_ZU Position; Vec_ZU Facing;
    std::uint8_t Pad90[0x18]; Move_State_ZU* MoveState;
    std::uint8_t Padb0[0x1f0]; void* Model;
    std::uint8_t Pad2a8[0xfa]; std::uint8_t Flags;
};
static_assert(offsetof(Locomotor_Object_ZU,Position)==0x78);
static_assert(offsetof(Locomotor_Object_ZU,Facing)==0x84);
static_assert(offsetof(Locomotor_Object_ZU,MoveState)==0xa8);
static_assert(offsetof(Locomotor_Object_ZU,Model)==0x2a0);
static_assert(offsetof(Locomotor_Object_ZU,Flags)==0x3a2);
struct Locomotor_ZU { std::uint8_t Pad[0x28]; Locomotor_Object_ZU* Object; };
static_assert(offsetof(Locomotor_ZU,Object)==0x28);
// signature from call sites 1405c9ab4/1405c9acd: RCX only, RAX consumed.
void* Mode_System_ZU(std::size_t slot) {
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    if(!game) return nullptr;
    return (*static_cast<void*(***)(void*)>(game))[slot](game);
}
}
namespace leaf {
std::uint8_t Restore_Unit_Modifiers_ZU(void* self,void* object,void* target) {
    if(!Can_Activate_ZU(self,object,target)) return 0;
    auto* victim=static_cast<Combat_Object_ZU*>(target);
    if(!victim->Data || !victim->Data->Modifiers) return 0;
    auto* banks=victim->Data->Modifiers;
    auto* ability=static_cast<Restore_Ability_ZU*>(self);
    std::uint8_t changed=0;
    // Each key temporary is created and destroyed separately, as in the original.
    const unsigned order[]={2,4,3,1,5,9,0,8,10};
    for(unsigned n=0;n<9;++n) {
        Object_Key_ZU key;
        void* k=Init_Object_Key_From_Name(self,&key,object,0);
        bool removed=Remove_Matching_Keys_TZ(banks->Bank[order[n]],k,&ability->Index);
        Clear_Object_Key_Record(&key);
        if(n<3 && removed) {
            auto* obj=static_cast<Object_ZU*>(target);
            if(n==0) {
                float cap=Get_Modified_Speed_RJ(obj->Type,target);
                struct Health { std::uint8_t Pad[0x5c]; float Value; };
                static_assert(offsetof(Health,Value)==0x5c);
                if(static_cast<Health*>(target)->Value>cap) Set_Object_Health_Clamped(target,cap);
                Scale_Items_Field_28_Down_To_Limit(target);
            } else if(n==1) {
                float cap=Get_Modified_Other_Speed_RJ(obj->Type,target);
                if(reimpl::original<float(*)(void*)>(0x1403963c0)(target)>cap) Set_Or_Query_Object_F8_MC(target,cap);
            } else {
                float cap=Modified_Player_Value_RH(obj->Type,target);
                if(Read_Float_FC_Or_Zero(target)>cap) Set_Object_Shield_ZH(target,cap);
            }
        }
        changed=static_cast<std::uint8_t>(changed | static_cast<std::uint8_t>(removed));
    }
    Remove_Named_Object_Effect(self,object,target,0);
    return changed;
}
REIMPL_REPLACE(0x1406f4cf0,leaf::Restore_Unit_Modifiers_ZU);
// FighterLocomotorBehaviorClass / SimpleSpaceLocomotorBehaviorClass slot 88.
void Begin_Locomotor_Transition_ZU(void* self,std::int32_t kind) {
    auto* locomotor=static_cast<Locomotor_ZU*>(self);
    if(!locomotor->Object) return;
    Lock_Current_Orders_ZH(locomotor->Object,1);
    // signature from call site 1405c9aab, slot 64: RCX only; result ignored.
    (*static_cast<void(***)(void*)>(self))[64](self);
    if(Mode_System_ZU(69)) Remove_Object_From_Coordinators_NM(Mode_System_ZU(69),locomotor->Object);
    auto* state=locomotor->Object->MoveState;
    if(!state) return;
    state->Clear=0;
    state->Origin=locomotor->Object->Position;
    Vec_ZU facing, destination;
    // signature from call site 1405c9b31: RCX=self, RDX=position,
    // R8=facing, R9=out facing, stack arg=out destination; slot 84.
    (*static_cast<void(***)(void*,const Vec_ZU*,const Vec_ZU*,Vec_ZU*,Vec_ZU*)>(self))[84](
        self,&locomotor->Object->Position,&locomotor->Object->Facing,&facing,&destination);
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(locomotor->Object),&facing.X,0);
    state->Destination=destination;
    state->Timer=25u-static_cast<std::uint32_t>(kind);
    if(locomotor->Object->Model && !*events::Scheduled_Field<std::uint8_t,0xbe>()) Set_Flag_Pair(locomotor->Object->Model,1);
    locomotor->Object->Flags|=1;
    tiny::Set_Dword_Field<0x48>(state,0x2c);
    if(Mode_System_ZU(71)) Collect_Movement_Trace_TJ(Mode_System_ZU(71),locomotor->Object);
}
REIMPL_REPLACE(0x1405c9a80,leaf::Begin_Locomotor_Transition_ZU);
}

namespace {
struct Tick_ZU { std::uint8_t Pad[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Tick_ZU,Frame)==0x10);
struct Clock_ZU { std::uint8_t Pad[0x20]; Tick_ZU* Tick; };
static_assert(offsetof(Clock_ZU,Tick)==0x20);
struct Buzz_Data_ZU {
    std::uint8_t Pad[8]; std::uint32_t Expiry, Count, Damage;
    std::uint32_t Pad14; std::uint8_t Name[0x10];
    std::uint32_t Flags, Kind; Vec_ZU Position;
};
static_assert(offsetof(Buzz_Data_ZU,Expiry)==8);
static_assert(offsetof(Buzz_Data_ZU,Count)==0xc);
static_assert(offsetof(Buzz_Data_ZU,Damage)==0x10);
static_assert(offsetof(Buzz_Data_ZU,Name)==0x18);
static_assert(offsetof(Buzz_Data_ZU,Flags)==0x28);
static_assert(offsetof(Buzz_Data_ZU,Kind)==0x2c);
static_assert(offsetof(Buzz_Data_ZU,Position)==0x30);
struct Buzz_Object_ZU { std::uint8_t Pad[0x228]; Buzz_Data_ZU* Buzz; std::uint8_t Pad230[0x88]; Clock_ZU* Clock; };
static_assert(offsetof(Buzz_Object_ZU,Buzz)==0x228);
static_assert(offsetof(Buzz_Object_ZU,Clock)==0x2b8);
struct Buzz_Ability_ZU {
    std::uint8_t Pad[0x180]; float Duration; std::uint32_t Damage,Count,Flags,Kind;
    std::uint8_t Pad194[0xc]; void* Type; std::uint8_t Name[0x10];
};
static_assert(offsetof(Buzz_Ability_ZU,Duration)==0x180);
static_assert(offsetof(Buzz_Ability_ZU,Damage)==0x184);
static_assert(offsetof(Buzz_Ability_ZU,Count)==0x188);
static_assert(offsetof(Buzz_Ability_ZU,Flags)==0x18c);
static_assert(offsetof(Buzz_Ability_ZU,Kind)==0x190);
static_assert(offsetof(Buzz_Ability_ZU,Type)==0x1a0);
static_assert(offsetof(Buzz_Ability_ZU,Name)==0x1a8);
struct Dynamic_Pointers_ZU { std::uint64_t Vtable; void** Items; std::int32_t Count; std::int32_t CapacityFlags; };
static_assert(offsetof(Dynamic_Pointers_ZU,Items)==8);
static_assert(offsetof(Dynamic_Pointers_ZU,Count)==0x10);
static_assert(offsetof(Dynamic_Pointers_ZU,CapacityFlags)==0x14);
struct Spawn_Area_Type_ZU { std::uint8_t Pad[0x1a00]; float Radius; };
static_assert(offsetof(Spawn_Area_Type_ZU,Radius)==0x1a00);
struct Owner_Id_ZU { std::uint8_t Pad[0xc]; std::int32_t Id; };
static_assert(offsetof(Owner_Id_ZU,Id)==0xc);
struct Spawn_Member_ZU { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x10]; };
static_assert(offsetof(Spawn_Member_ZU,Signal)==0x38);
struct Behavior_Member_ZU { std::uint8_t Pad[0x18]; std::uint8_t Membership[8]; };
static_assert(offsetof(Behavior_Member_ZU,Membership)==0x18);
}
namespace leaf {
bool Spawn_Buzz_Droids_ZU(void* self,void* object,void* target) {
    if(!object || !target || !Check_Target_With_Script_Override(self,object,target,nullptr) ||
       Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
    if(void* behavior=Behavior_ZU(object,1)) {
        // signature from call site 14071c49c, slot 86: RCX only, AL tested.
        if((*static_cast<bool(***)(void*)>(behavior))[86](behavior)) return false;
    }
    auto* obj=static_cast<Object_ZU*>(object); auto* victim=static_cast<Object_ZU*>(target);
    Refresh_Object_Then_Forward(object);
    Vec_ZU position=victim->Position, facing;
    Direction_To_Euler_BV(&facing,&obj->Position,&victim->Position);
    facing.X=0; facing.Y=0; Set_Object_Position_Pair(object,&facing.X);
    Queue_Object_Removal_ZJ(Registry_ZU(),target);
    Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(object),0x47);
    auto* ability=static_cast<Buzz_Ability_ZU*>(self); Vec_ZU zero{0,0,0};
    auto* spawned=static_cast<Buzz_Object_ZU*>(Create_Object_ZI(Registry_ZU(),ability->Type,obj->Owner,&position,&zero,1,0));
    if(spawned && spawned->Buzz) {
        auto* data=spawned->Buzz;
        data->Position=position;
        auto* clock=reinterpret_cast<Buzz_Object_ZU*>(object)->Clock;
        const float duration=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ability->Duration;
        data->Expiry=static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(duration)))+clock->Tick->Frame;
        data->Count=ability->Count; data->Damage=ability->Damage; data->Flags=ability->Flags; data->Kind=ability->Kind;
        audio::Assign_SFX_Reference(data->Name,ability->Name);
    }
    return true;
}
REIMPL_REPLACE(0x14071c430,leaf::Spawn_Buzz_Droids_ZU);
void* Spawn_Unteamed_Unit_ZU(void*,void* type,void* vector,void* source) {
    if(!source) return nullptr;
    auto* owner=static_cast<Owner_Id_ZU*>(Get_Cached_Owner_Value_KR(source));
    auto* obj=static_cast<Object_ZU*>(source);
    void* spawned=Create_Object_ZI(Registry_ZU(),type,owner->Id,&obj->Position,&obj->Facing,1,0);
    if(!spawned) return nullptr;
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(spawned,source);
    float radius=static_cast<Spawn_Area_Type_ZU*>(type)->Radius;
    if(0.0f>=radius) {
        void* behavior=Behavior_ZU(source,3);
        if(!behavior) return nullptr;
        Append_Unteamed_Object_CC(behavior,spawned);
    } else {
        Vec_ZU position=obj->Position;
        auto* objects=static_cast<Dynamic_Pointers_ZU*>(Filter_Objects_KX(Registry_ZU(),3,-1,-1,&position.X,radius,0x7fffffff,-1));
        if(objects) for(std::int32_t i=0;i<objects->Count;++i) {
            void* item=objects->Items[i];
            if(item) if(void* behavior=Behavior_ZU(item,3)) Append_Unteamed_Object_CC(behavior,spawned);
        }
    }
    auto* out=static_cast<Dynamic_Pointers_ZU*>(vector);
    const std::uint32_t capacityBits=static_cast<std::uint32_t>(out->CapacityFlags)<<1;
    const std::int32_t capacity=std::bit_cast<std::int32_t>(capacityBits)>>1;
    if(out->Count>=capacity) Resize_Pointer_Vector_BV(out,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    out->Items[out->Count++]=spawned;
    void* behavior=Behavior_ZU(source,3);
    auto* membership=behavior?static_cast<Behavior_Member_ZU*>(behavior)->Membership:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<Spawn_Member_ZU*>(spawned)->Signal,membership,0x28);
    return spawned;
}
REIMPL_REPLACE(0x1404b6e80,leaf::Spawn_Unteamed_Unit_ZU);
}

namespace {
struct Reference_Node_ZU { Reference_Node_ZU* Previous; Reference_Node_ZU* Next; void* Unknown; void* Member; };
static_assert(offsetof(Reference_Node_ZU,Next)==8);
static_assert(offsetof(Reference_Node_ZU,Member)==0x18);
struct Reference_List_ZU {
    void* Vtable; Reference_Node_ZU Head; void* Unknown;
    std::uint32_t Count,One,Tag,Padding; void* Tail;
};
static_assert(offsetof(Reference_List_ZU,Head)==8);
static_assert(offsetof(Reference_List_ZU,Count)==0x30);
static_assert(offsetof(Reference_List_ZU,One)==0x34);
static_assert(offsetof(Reference_List_ZU,Tag)==0x38);
static_assert(offsetof(Reference_List_ZU,Tail)==0x40);
static_assert(sizeof(Reference_List_ZU)==0x48);
struct Object_Membership_ZU { std::uint8_t Pad[0x18]; std::uint8_t Member[0x20]; std::uint8_t Signal[8]; };
static_assert(offsetof(Object_Membership_ZU,Member)==0x18);
static_assert(offsetof(Object_Membership_ZU,Signal)==0x38);
void* Member_Object_ZU(void* member) {
    return member?reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(Object_Membership_ZU,Member)):nullptr;
}
struct Order_ZU {
    Vec_ZU Position,Facing,Offset; std::uint32_t Kind;
    void* Target; std::uint64_t Auxiliary; std::uint32_t Value;
    Vec_ZU Direction; std::uint32_t Flags,Unknown4c,Unknown50;
    float Weight; std::uint32_t Unknown58,Options,Options2,Padding;
};
static_assert(offsetof(Order_ZU,Facing)==0xc);
static_assert(offsetof(Order_ZU,Offset)==0x18);
static_assert(offsetof(Order_ZU,Kind)==0x24);
static_assert(offsetof(Order_ZU,Target)==0x28);
static_assert(offsetof(Order_ZU,Auxiliary)==0x30);
static_assert(offsetof(Order_ZU,Value)==0x38);
static_assert(offsetof(Order_ZU,Direction)==0x3c);
static_assert(offsetof(Order_ZU,Flags)==0x48);
static_assert(offsetof(Order_ZU,Unknown4c)==0x4c);
static_assert(offsetof(Order_ZU,Unknown50)==0x50);
static_assert(offsetof(Order_ZU,Weight)==0x54);
static_assert(offsetof(Order_ZU,Unknown58)==0x58);
static_assert(offsetof(Order_ZU,Options)==0x5c);
static_assert(offsetof(Order_ZU,Options2)==0x60);
static_assert(sizeof(Order_ZU)==0x68);
Order_ZU Default_Order_ZU(const Vec_ZU& position) {
    Order_ZU o; o.Position=position; o.Facing={0,0,0};
    const float sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    // 140800850 = {0,0,0x5d5e0b6b,0x5d5e0b6b}.
    o.Offset={sentinel,sentinel,sentinel}; o.Kind=1;
    o.Target=nullptr; o.Auxiliary=0; o.Value=0; o.Direction={0,0,0};
    o.Flags=0; o.Unknown4c=0x3f; o.Unknown50=0; o.Weight=sentinel;
    o.Unknown58=0; o.Options=0; o.Options2=0x1000001; return o;
}
struct Transition_State_ZU { std::uint8_t Pad[0x14]; Vec_ZU Delta; std::uint8_t Pad20[0x28]; std::int32_t State; std::uint8_t Pad4c[0x22c]; Object_Membership_ZU* Source; };
static_assert(offsetof(Transition_State_ZU,Delta)==0x14);
static_assert(offsetof(Transition_State_ZU,State)==0x48);
static_assert(offsetof(Transition_State_ZU,Source)==0x278);
struct Move_Selection_ZU { std::uint8_t Pad[0x40]; std::uint8_t Invalid; std::uint8_t Pad41[0x1f]; float Weight; std::uint32_t Flags,Flags2; std::uint32_t Pad6c; void* Selected; Reference_List_ZU* Candidates; };
static_assert(offsetof(Move_Selection_ZU,Invalid)==0x40);
static_assert(offsetof(Move_Selection_ZU,Weight)==0x60);
static_assert(offsetof(Move_Selection_ZU,Flags)==0x64);
static_assert(offsetof(Move_Selection_ZU,Flags2)==0x68);
static_assert(offsetof(Move_Selection_ZU,Selected)==0x70);
static_assert(offsetof(Move_Selection_ZU,Candidates)==0x78);
struct Coordinator_View_ZU { std::uint8_t Pad[0x28]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Coordinator_View_ZU,Objects)==0x28);
struct Duel_Object_ZU { std::uint8_t Pad[0x333]; std::uint8_t GroundSlot; std::uint8_t Pad334[5]; std::uint8_t WeaponSlot; std::uint8_t Pad33a; std::uint8_t SpaceSlot; std::uint8_t Pad33c[0x78]; std::uint8_t Active; };
static_assert(offsetof(Duel_Object_ZU,GroundSlot)==0x333);
static_assert(offsetof(Duel_Object_ZU,WeaponSlot)==0x339);
static_assert(offsetof(Duel_Object_ZU,SpaceSlot)==0x33b);
static_assert(offsetof(Duel_Object_ZU,Active)==0x3b4);
struct Duel_Type_ZU { std::uint8_t Pad[0xe8]; void* FirstEvent; std::uint8_t Padf0[0x20]; void* SecondEvent; };
static_assert(offsetof(Duel_Type_ZU,FirstEvent)==0xe8);
static_assert(offsetof(Duel_Type_ZU,SecondEvent)==0x110);
struct Duel_ZU { void* Vtable; void* Owner; Duel_Type_ZU* Type; Duel_Object_ZU* First; Duel_Object_ZU* Second; std::uint8_t Pad28[0x18]; std::int32_t State; std::uint32_t Pad44; Duel_Object_ZU* Current; std::uint64_t Pad50; void* PendingFirst; void* PendingSecond; };
static_assert(offsetof(Duel_ZU,Owner)==8);
static_assert(offsetof(Duel_ZU,Type)==0x10);
static_assert(offsetof(Duel_ZU,First)==0x18);
static_assert(offsetof(Duel_ZU,Second)==0x20);
static_assert(offsetof(Duel_ZU,State)==0x40);
static_assert(offsetof(Duel_ZU,Current)==0x48);
static_assert(offsetof(Duel_ZU,PendingFirst)==0x58);
static_assert(offsetof(Duel_ZU,PendingSecond)==0x60);
void Reset_Duel_Object_ZU(Duel_Object_ZU* object,std::int32_t state) {
    if(!object || (state!=1 && state!=3 && state!=4)) return;
    auto reset=[&](std::uint32_t id) {
        void* behavior=Behavior_ZU(object,id);
        // signature from call sites 1406ac9d7..1406acb10, slot 23:
        // RCX only; RDX/R8 are vtable scratch, return unused.
        (*static_cast<void(***)(void*)>(behavior))[23](behavior);
    };
    if(state!=1) { if(object->WeaponSlot!=0xff) reset(7); if(object->GroundSlot!=0xff) reset(1); }
    leaf::Lock_Current_Orders_ZH(object,0);
    if(object->SpaceSlot!=0xff) reset(9);
    object->Active=0;
}
}
namespace leaf {
void Finish_Locomotor_Transition_ZU(void* self) {
    auto* loco=static_cast<Locomotor_ZU*>(self);
    auto* state=reinterpret_cast<Transition_State_ZU*>(loco->Object->MoveState);
    if(!state || state->State!=0x26) return;
    void* source=state->Source?state->Source->Signal:nullptr;
    auto* listener=static_cast<Object_Membership_ZU*>(self);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source,listener->Member,0x28);
    state->Source=nullptr;
    Reference_List_ZU list;
    list.Vtable=reimpl::at<void>(0x14085b948);
    list.Head.Previous=&list.Head; list.Head.Next=&list.Head;
    list.Head.Unknown=nullptr; list.Head.Member=nullptr; list.Unknown=nullptr;
    list.Count=0; list.One=1; list.Tag=0xfffffc19; list.Tail=nullptr;
    void* object=loco->Object;
    void* member=object?static_cast<Object_Membership_ZU*>(object)->Member:nullptr;
    if(Attach_Intrusive_Membership_BP(&list,member,1)==1) {
        // signature from call site 14063d175: RCX only, slot 0 AddRef.
        (*static_cast<void(***)(void*)>(object))[0](object);
    }
    Order_ZU order=Default_Order_ZU(loco->Object->Position);
    Move_Object_List_ZL(Registry_ZU(),&list,&loco->Object->Position.X,&order,0,0);
    Vec_ZU position{loco->Object->Position.X+state->Delta.X,loco->Object->Position.Y+state->Delta.Y,loco->Object->Position.Z+state->Delta.Z};
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(loco->Object),&position.X,0);
    list.Vtable=reimpl::at<void>(0x14085b948);
    while(list.Head.Next!=&list.Head && Member_Object_ZU(list.Head.Next->Member)) {
        void* out;
        void* memberOut=Take_First_Membership(&list,&out);
        void* item=Member_Object_ZU(memberOut);
        if(item) {
            // signature from call site 14063d2af: RCX only, release slot 1.
            (*static_cast<void(***)(void*)>(item))[1](item);
        }
    }
    Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
REIMPL_REPLACE(0x14063d0a0,leaf::Finish_Locomotor_Transition_ZU);
void Move_Selected_Objects_ZU(void* self,const void* point,std::uint8_t initialize) {
    auto* selection=static_cast<Move_Selection_ZU*>(self);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1407389d2: RCX only, slot 69 returns pointer.
    void* system=(*static_cast<void*(***)(void*)>(game))[69](game);
    void* coordinator=system?Create_Movement_Coordinator_UA(system):nullptr;
    if(initialize) Initialize_Moving_Selection_UN(self,0,0,0);
    if(!selection->Selected || !selection->Candidates) { selection->Invalid=1; return; }
    auto* list=selection->Candidates;
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        void* object=Member_Object_ZU(node->Member);
        if(object && coordinator && Can_Move_Object_PU(system,object)) {
            Attach_Intrusive_Membership_BP(selection->Selected,static_cast<Object_Membership_ZU*>(object)->Member,1);
            Remove_Object_From_Coordinators_NM(system,object);
            // signature from call site 140738a8f: RCX=coordinator,
            // RDX=object, R8D=0; slot 3, result ignored.
            (*static_cast<void(***)(void*,void*,std::uint32_t)>(coordinator))[3](coordinator,object,0);
        }
    }
    if(!coordinator) return;
    auto* coord=static_cast<Coordinator_View_ZU*>(coordinator);
    if(static_cast<std::int32_t>(coord->Objects.size())==0) { Remove_Pointer_And_Delete_Entry(system,coordinator); return; }
    Order_ZU order=Default_Order_ZU(*static_cast<const Vec_ZU*>(point));
    order.Flags=selection->Flags; order.Unknown4c=selection->Flags2;
    if(selection->Weight!=std::bit_cast<float>(0x5d5e0b6bu)) order.Weight=selection->Weight;
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x1407389a0,leaf::Move_Selected_Objects_ZU);
std::uintptr_t Remove_Duel_Target_ZU(void* self,void* object) {
    if(!object) return 0;
    auto* duel=static_cast<Duel_ZU*>(self);
    if(object==duel->PendingFirst) duel->PendingFirst=nullptr;
    if(object==duel->PendingSecond) duel->PendingSecond=nullptr;
    auto* first=duel->First;
    if(object==first) {
        duel->First=nullptr;
        return reimpl::original<std::uintptr_t(*)(void*,void*)>(0x1406ac660)(self,duel->Second);
    }
    if(object!=duel->Second) return 0;
    duel->Second=nullptr;
    Reset_Duel_Object_ZU(first,duel->State);
    Reset_Duel_Object_ZU(duel->Second,duel->State);
    duel->Current=first; duel->State=4;
    if(first) {
        void* event=nullptr;
        if(first==duel->First) event=duel->Type->FirstEvent;
        else if(first==duel->Second) event=duel->Type->SecondEvent;
        if(event) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);
    }
    // signature from call site 1406acb71: RCX=owner, RDX=self, slot 1.
    return (*static_cast<std::uintptr_t(***)(void*,void*)>(duel->Owner))[1](duel->Owner,self);
}
REIMPL_REPLACE(0x1406ac940,leaf::Remove_Duel_Target_ZU);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct Remove_Reward_ZU { std::uint8_t Pad[0x50]; game_stl::String Name; std::uint8_t Pad70[0x10]; std::uint64_t Repeat; };
static_assert(offsetof(Remove_Reward_ZU,Name)==0x50);
static_assert(offsetof(Remove_Reward_ZU,Repeat)==0x80);
struct Reward_Registry_ZU { std::uint8_t Pad[0x40]; Reference_Node_ZU Head; };
static_assert(offsetof(Reward_Registry_ZU,Head)==0x40);
struct Reward_Object_ZU { std::uint8_t Pad[0xb8]; void* BuildData; std::uint8_t Padc0[0x2e0]; std::uint8_t Flags; };
static_assert(offsetof(Reward_Object_ZU,BuildData)==0xb8);
static_assert(offsetof(Reward_Object_ZU,Flags)==0x3a0);
struct Build_Node_ZU { Build_Node_ZU* Next; std::uint8_t Pad[0x10]; void* Type; };
static_assert(offsetof(Build_Node_ZU,Type)==0x18);
struct Build_Data_ZU { std::uint8_t Pad[0x240]; Build_Node_ZU* Head; };
static_assert(offsetof(Build_Data_ZU,Head)==0x240);
struct Build_Type_ZU { std::uint8_t Pad[0x958]; void** Parents; std::int32_t Count; };
static_assert(offsetof(Build_Type_ZU,Parents)==0x958);
static_assert(offsetof(Build_Type_ZU,Count)==0x960);
struct Repair_Type_ZU { std::uint8_t Pad[0x4d]; std::uint8_t Limited; std::uint8_t Pad4e[0x422]; float Cost,Amount; };
static_assert(offsetof(Repair_Type_ZU,Limited)==0x4d);
static_assert(offsetof(Repair_Type_ZU,Cost)==0x470);
static_assert(offsetof(Repair_Type_ZU,Amount)==0x474);
struct Dword_Vector_ZU { void* Vtable; std::uint32_t* Items; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Dword_Vector_ZU,Items)==8);
static_assert(offsetof(Dword_Vector_ZU,Count)==0x10);
static_assert(offsetof(Dword_Vector_ZU,CapacityFlags)==0x14);
struct Repair_ZU { std::uint8_t Pad[0x10]; void* Parent; std::uint64_t Pad18; Repair_Type_ZU* Type; float Value; std::uint8_t Pad2c[0x42]; std::uint8_t Enabled,Active; Dword_Vector_ZU Owners; };
static_assert(offsetof(Repair_ZU,Parent)==0x10);
static_assert(offsetof(Repair_ZU,Type)==0x20);
static_assert(offsetof(Repair_ZU,Value)==0x28);
static_assert(offsetof(Repair_ZU,Enabled)==0x6e);
static_assert(offsetof(Repair_ZU,Active)==0x6f);
static_assert(offsetof(Repair_ZU,Owners)==0x70);
struct Repair_Owner_ZU { std::uint8_t Pad[0x70]; float Credits; };
static_assert(offsetof(Repair_Owner_ZU,Credits)==0x70);
struct Health_Object_ZU { std::uint8_t Pad[0x5c]; float Health; };
static_assert(offsetof(Health_Object_ZU,Health)==0x5c);
}
namespace leaf {
void Remove_Named_Objects_ZU(void* self) {
    auto* reward=static_cast<Remove_Reward_ZU*>(self);
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->Name.c_str());
    if(!type) return;
    Select_Component_UC(engine::ui::Command_Bar_At<void,0x140b27f60>(),nullptr,0,0);
    auto* registry=static_cast<Reward_Registry_ZU*>(Registry_ZU());
    for(auto* node=registry->Head.Next;node!=&registry->Head;node=node->Next) {
        void* object=Member_Object_ZU(node->Member);
        if(!(static_cast<Reward_Object_ZU*>(object)->Flags&0x46) && GameObject_Get_Effective_Type_OV(object)==type) {
            Destroy_Object_ZI(object,1);
            Story_Log_Printf_NL("STORY REWARD - REMOVE OBJECT %s\015\012",reward->Name.c_str());
            if(!reward->Repeat) return;
        }
    }
    Vec_ZU zero{0,0,0};
    auto* objects=static_cast<Dynamic_Pointers_ZU*>(Filter_Objects_KX(Registry_ZU(),3,-1,-1,&zero.X,0,0x7fffffff,-1));
    for(std::int32_t i=0;i<objects->Count;++i) {
        void* object=objects->Items[i];
        auto* data=static_cast<Build_Data_ZU*>(static_cast<Reward_Object_ZU*>(object)->BuildData);
        // signature from call site 1404613f7: RCX object, EDX=3, R8 vtable scratch; slot 2 returns RAX.
        void* behavior=Behavior_ZU(object,3);
        if(!data || !behavior) continue;
        auto* head=data->Head;
        auto* node=head->Next;
        while(node!=head) {
            auto* candidate=static_cast<Build_Type_ZU*>(node->Type);
            if(candidate==type || (candidate->Count>0 && candidate->Parents[1]==type)) {
                Erase_Node_By_Key_Entry(behavior,reinterpret_cast<std::uint64_t>(candidate));
                head=data->Head; node=head->Next;
                if(!reward->Repeat) return;
            }
            node=node->Next;
        }
    }
}
REIMPL_REPLACE(0x1404612a0,leaf::Remove_Named_Objects_ZU);
void Update_Hardpoint_Repair_ZU(void* self) {
    auto* repair=static_cast<Repair_ZU*>(self);
    if(repair->Owners.Count<=0) { repair->Active=0; return; }
    if(repair->Type && repair->Type->Limited==1 && 0.0f>=repair->Value) {
        foundation::free_dynamic_vector_storage(&repair->Owners); repair->Active=0; return;
    }
    std::int32_t i=0;
    while(i<repair->Owners.Count) {
        auto* owner=static_cast<Repair_Owner_ZU*>(::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),repair->Owners.Items[i]));
        if(!owner) {
            if(i>=0 && i<repair->Owners.Count) {
                const auto remaining=repair->Owners.Count-i-1;
                if(remaining && (repair->Owners.CapacityFlags&0x80000000))
                    reimpl::original<void*(*)(void*,const void*,std::size_t)>(0x14076bd80)(repair->Owners.Items+i,repair->Owners.Items+i+1,static_cast<std::size_t>(remaining)*4);
                else for(std::int32_t j=0;j<remaining;++j) repair->Owners.Items[i+j]=repair->Owners.Items[i+j+1];
                --repair->Owners.Count;
            }
            continue;
        }
        const float cost=repair->Type->Cost;
        if(cost>owner->Credits) { Erase_Dword_Vector_BP(&repair->Owners,i); continue; }
        Player_Add_Credits_NF(owner,std::bit_cast<float>(std::bit_cast<std::uint32_t>(cost)^0x80000000u),0);
        float amount=repair->Type->Amount;
        const float limit=Get_Modified_Mode_Value_RI(self);
        amount+=repair->Value;
        repair->Value=0.0f>amount?0.0f:(limit<amount?limit:amount);
        const float fraction=Get_Speed_Fraction_RN(repair->Parent);
        const float ratio=Get_Level_Hardpoint_Ratio_RO(repair->Parent);
        if(ratio>fraction) Set_Object_Health_Clamped(repair->Parent,static_cast<Health_Object_ZU*>(repair->Parent)->Health*((ratio-fraction)+1.0f));
        if(repair->Value==Get_Modified_Mode_Value_RI(self)) {
            foundation::free_dynamic_vector_storage(&repair->Owners);
            repair->Enabled=0; repair->Active=0;
            Update_Hardpoint_Effects_ZM(self,1,0); return;
        }
        ++i;
    }
}
REIMPL_REPLACE(0x140387170,leaf::Update_Hardpoint_Repair_ZU);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
struct Bombard_Ability_ZU { std::uint8_t Pad[0x180]; float Lifetime,Damage; std::uint64_t Pad188; void* Type; std::int32_t Count; std::uint32_t Pad19c; std::uint64_t Name[2]; };
static_assert(offsetof(Bombard_Ability_ZU,Lifetime)==0x180);
static_assert(offsetof(Bombard_Ability_ZU,Damage)==0x184);
static_assert(offsetof(Bombard_Ability_ZU,Type)==0x190);
static_assert(offsetof(Bombard_Ability_ZU,Count)==0x198);
static_assert(offsetof(Bombard_Ability_ZU,Name)==0x1a0);
struct Bombard_Record_ZU { std::uint8_t Pad[0xa8]; float Spread; };
static_assert(offsetof(Bombard_Record_ZU,Spread)==0xa8);
struct Bombard_Frame_ZU { std::uint8_t Pad[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Bombard_Frame_ZU,Frame)==0x10);
struct Bombard_Clock_ZU { std::uint8_t Pad[0x20]; Bombard_Frame_ZU* Clock; };
static_assert(offsetof(Bombard_Clock_ZU,Clock)==0x20);
struct Bombard_Source_ZU { std::uint8_t Pad[0x2b8]; Bombard_Clock_ZU* Clock; };
static_assert(offsetof(Bombard_Source_ZU,Clock)==0x2b8);
struct Bombard_Data_ZU { std::uint64_t Pad; std::uint32_t Expiry; float Damage; std::uint64_t Name[2]; };
static_assert(offsetof(Bombard_Data_ZU,Expiry)==8);
static_assert(offsetof(Bombard_Data_ZU,Damage)==0xc);
static_assert(offsetof(Bombard_Data_ZU,Name)==0x10);
struct Bombard_Object_ZU { std::uint8_t Pad[0x220]; Bombard_Data_ZU* Data; };
static_assert(offsetof(Bombard_Object_ZU,Data)==0x220);
}
namespace leaf {
bool Spawn_Area_Bombs_ZU(void* self,void* source,const void* point) {
    if(!source) return false;
    auto* record=static_cast<Bombard_Record_ZU*>(Scan_Records_From_Index_Entry(source,0x43));
    if(!record) return false;
    const float spread=record->Spread;
    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(source));
    if(!scene) return false;
    void* root=SceneClass_Get_Root_LW(scene);
    if(!root) return false;
    auto* ability=static_cast<Bombard_Ability_ZU*>(self);
    const std::uint32_t expiry=static_cast<Bombard_Source_ZU*>(source)->Clock->Clock->Frame+static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ability->Lifetime)))+1u;
    const Vec_ZU facing{0,0,0};
    const auto* center=static_cast<const Vec_ZU*>(point);
    const float radians=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
    const float negative=std::bit_cast<float>(std::bit_cast<std::uint32_t>(spread)^0x80000000u);
    const float zero=0.0f,zeroProduct=zero*zero;
    for(std::int32_t i=0;i<ability->Count;++i) {
        const float angle=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),zero,*reimpl::at<float>(0x1408007f4));
        const float radius=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),negative,spread);
        const float theta=radians*angle;
        const bool trig=(std::bit_cast<std::uint32_t>(theta)&0x7f800000u)>0x1d000000u;
        const float sn=trig?foundation::Sine(theta):theta;
        const float cs=trig?foundation::Cosine(theta): ::engine::constants::Scalar_One;
        float x=cs*zero; float y=cs*zero; float temporary=sn*zero;
        x-=sn; temporary+=cs; y+=sn;
        const float snzero=sn*zero;
        x*=zero; float yz=cs-snzero;
        x+=temporary; yz*=zero;
        x+=zeroProduct; yz+=y;
        x*=radius; yz+=zeroProduct;
        x+=center->X; yz*=radius; yz+=center->Y;
        Vec_ZU position{x,yz,Terrain_Bilinear_Height_CE(root,x,yz)};
        void* spawned=Create_Object_ZI(Registry_ZU(),ability->Type,static_cast<Object_ZU*>(source)->Owner,&position,&facing,1,0);
        if(!spawned) return false;
        auto* data=static_cast<Bombard_Object_ZU*>(spawned)->Data;
        if(!data) { Queue_Object_Removal_ZJ(Registry_ZU(),spawned); return false; }
        audio::Assign_SFX_Reference(data->Name,ability->Name);
        data->Damage=ability->Damage; data->Expiry=expiry;
    }
    return true;
}
REIMPL_REPLACE(0x14071a650,leaf::Spawn_Area_Bombs_ZU);
}

#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct Event_Data_ZU { std::uint8_t Pad[8]; std::uint8_t Events[0x268]; void* Target; std::uint8_t Pad278[0x2c]; std::uint8_t Timed; };
static_assert(offsetof(Event_Data_ZU,Events)==8);
static_assert(offsetof(Event_Data_ZU,Target)==0x270);
static_assert(offsetof(Event_Data_ZU,Timed)==0x2a4);
struct Event_Record_ZU { std::uint8_t Pad[0xf0]; void** Types; std::int32_t Count; };
static_assert(offsetof(Event_Record_ZU,Types)==0xf0);
static_assert(offsetof(Event_Record_ZU,Count)==0xf8);
struct Event_Watch_ZU { std::uint64_t Pad; std::uint32_t Id; std::uint8_t Triggered; };
static_assert(offsetof(Event_Watch_ZU,Id)==8);
static_assert(offsetof(Event_Watch_ZU,Triggered)==0xc);
struct Event_Object_ZU { std::uint8_t Pad[0x100]; Event_Data_ZU* Data; std::uint64_t Pad108; void* Team; std::uint8_t Pad118[0x60]; Event_Watch_ZU* Watch; std::uint8_t Pad180[0x1c8]; std::uint8_t TeamIndex; std::uint8_t Pad349[6]; std::uint8_t WatchIndex; std::uint8_t Pad350[0x28]; std::uint8_t AbilityIndex; std::uint8_t Pad379[0x2e7]; Event_Record_ZU* Record; };
static_assert(offsetof(Event_Object_ZU,Data)==0x100);
static_assert(offsetof(Event_Object_ZU,Team)==0x110);
static_assert(offsetof(Event_Object_ZU,Watch)==0x178);
static_assert(offsetof(Event_Object_ZU,TeamIndex)==0x348);
static_assert(offsetof(Event_Object_ZU,WatchIndex)==0x34f);
static_assert(offsetof(Event_Object_ZU,AbilityIndex)==0x378);
static_assert(offsetof(Event_Object_ZU,Record)==0x660);
}
namespace leaf {
void Notify_Object_Target_Event_ZU(void* self,void* other,void* target) {
    auto* object=static_cast<Event_Object_ZU*>(self);
    if(void* behavior=Behavior_ZU(self,0x18)) {
        // signature from call site 1403a06d7: RCX behavior, RDX self, R8 other, R9 target; slot 26.
        (*static_cast<void(***)(void*,void*,void*,void*)>(behavior))[26](behavior,self,other,target);
    }
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1403a06ee: RCX game, RDX self, R8 other; slot 76.
    (*static_cast<void(***)(void*,void*,void*)>(game))[76](game,self,other);
    auto* data=object->Data;
    if(data && data->Timed) { Begin_Timed_Effect_UQ(self,(0x1.333334p-2f)); data=object->Data; }
    if(data) leaf::Visit_Listed_Objects_Slot23_EZ(data->Events,other,target);
    if(Is_Unit_Ability_Enabled_VU(self,0x29,1)) {
        void* effective=static_cast<Object_ZU*>(self)->Parent?static_cast<Object_ZU*>(self)->Parent:self;
        auto* current=static_cast<Event_Object_ZU*>(effective);
        if(current->Data && current->Data->Target==other) {
            Event_Record_ZU* record=nullptr;
            if(!engine::ability::Flag2a(engine::ability::Table_As<void>(),0x29) && current->TeamIndex!=0xff) {
                if(current->Team) record=static_cast<Event_Record_ZU*>(Scan_Records_From_Index_Entry(Get_First_Node_Link(current->Team),0x29));
            } else record=current->Record;
            if(!record || record->Count<=0 || !record->Types[1] || record->Types[1]==static_cast<Object_ZU*>(target)->Type) {
                Vec_ZU position{0,0,0}; Perform_Ability_ZH(self,0x29,0,&position,-1,0x3fffff);
            }
        }
    }
    if(object->WatchIndex==0xff) return;
    void* behavior=Behavior_ZU(self,0x1d);
    if(!behavior || !tiny::Dword_Field_Equals<0x3c,0>(behavior)) return;
    auto* watch=object->Watch;
    if(!watch || !other || watch->Id!=static_cast<Object_ZU*>(other)->Id || watch->Triggered) return;
    watch->Triggered=1;
    Vec_ZU position=static_cast<Object_ZU*>(other)->Position;
    Perform_Ability_ZH(self,5,1,&position,-1,0x3fffff);
    if(object->AbilityIndex!=0xff) if(void* next=Behavior_ZU(self,0x46)) reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(next,5);
}
REIMPL_REPLACE(0x1403a06a0,leaf::Notify_Object_Target_Event_ZU);
}

#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct AI_Player_ZU { void* Vtable; std::uint8_t Pad[0x20]; Owner_ZU* Owner; void* Definition; game_stl::Vector<void*> Managers; std::uint64_t Pad50; std::int32_t Adjustment; };
static_assert(offsetof(AI_Player_ZU,Owner)==0x28);
static_assert(offsetof(AI_Player_ZU,Managers)==0x38);
static_assert(offsetof(AI_Player_ZU,Adjustment)==0x58);
struct AI_Adjustment_ZU { std::uint8_t Pad[0x50]; float Health,Shield; };
static_assert(offsetof(AI_Adjustment_ZU,Health)==0x50);
static_assert(offsetof(AI_Adjustment_ZU,Shield)==0x54);
struct Hardpoint_Value_ZU { std::uint8_t Pad[0x28]; float Value; };
static_assert(offsetof(Hardpoint_Value_ZU,Value)==0x28);
}
namespace leaf {
void* Create_AI_Player_ZU(void* owner,const void* name) {
    if(!owner) return nullptr;
    void* system=engine::ai::Get_Personality_Manager();
    void* definition=engine::ai::Find_Personality(system,static_cast<const game_stl::String*>(name));
    if(!definition) { Debug_Printf_RZ("Unrecognized AI player type: %s!\012",static_cast<const game_stl::String*>(name)->c_str()); return nullptr; }
    void* memory=game_stl::Game_New(0x60);
    if(!memory) return nullptr;
    auto* player=static_cast<AI_Player_ZU*>(Construct_AIPlayer_Tail(memory,reinterpret_cast<std::uint64_t>(owner),reinterpret_cast<std::uint64_t>(definition)));
    if(!player) return nullptr;
    const auto modes=engine::modes::Mode_Count(engine::modes::Manager_Field<void,0x0>());
    bool success=true;
    for(std::int32_t i=0;i<modes;++i) {
        void* mode=engine::modes::Mode_At(engine::modes::Manager_Field<void,0x0>(),i);
        if(!mode) continue;
        // signature from call site 1404b0049: RCX mode only, RDX vtable scratch; slot 28 returns EAX.
        auto id=(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode);
        void* manager=Create_Tactical_AI_Manager_OD(id,player);
        if(!manager) { success=false; continue; }
        if(player->Managers.Last!=player->Managers.End) *player->Managers.Last++=manager;
        else Insert_Qword_SV(&player->Managers,player->Managers.Last,&manager);
    }
    if(!success) {
        // AIPlayerClass deleting destructor, slot 0; flags EDX=1 at 1404b00a6.
        (*static_cast<void*(***)(void*,std::uint32_t)>(static_cast<void*>(player)))[0](player,1);
        return nullptr;
    }
    float health=(1.0f),shield=health;
    if(player->Adjustment!=-1) {
        health=static_cast<AI_Adjustment_ZU*>(Get_Adjustment_KZ(player))->Health;
        shield=static_cast<AI_Adjustment_ZU*>(Get_Adjustment_KZ(player))->Shield;
    }
    player->Adjustment=1;
    auto* list=static_cast<Reference_List_ZU*>(Record72_At_Index_Entry(Registry_ZU(),player->Owner->Id));
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        void* object=Member_Object_ZU(node->Member);
        if(!object) continue;
        float value=static_cast<Health_Object_ZU*>(object)->Health;
        value*=static_cast<AI_Adjustment_ZU*>(Get_Adjustment_KZ(player))->Health/health;
        Set_Object_Health_Clamped(object,value);
        for(std::int32_t i=0;i<gameobject::Hardpoint_Count(object);++i) {
            void* hardpoint=Vector_Element_Or_Null(object,i);
            if(hardpoint && static_cast<Hardpoint_Value_ZU*>(hardpoint)->Value>0.0f) {
                float current=static_cast<Hardpoint_Value_ZU*>(hardpoint)->Value;
                current*=static_cast<AI_Adjustment_ZU*>(Get_Adjustment_KZ(player))->Health/health;
                Set_Clamped_Scalar_0_To_Limit(hardpoint,current);
            }
        }
        float current=Read_Float_FC_Or_Zero(object);
        current*=static_cast<AI_Adjustment_ZU*>(Get_Adjustment_KZ(player))->Shield/shield;
        Set_Object_Shield_ZH(object,current);
    }
    return player;
}
REIMPL_REPLACE(0x1404aff90,leaf::Create_AI_Player_ZU);
}

#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
namespace {
struct Selection_Drag_ZU { void* Border; void* Fill; std::uint8_t Pad10[0xdf]; std::uint8_t Active; std::uint32_t Padf0; float X,Y; std::uint8_t Padfc[0x794]; void* Object; };
static_assert(offsetof(Selection_Drag_ZU,Border)==0);
static_assert(offsetof(Selection_Drag_ZU,Fill)==8);
static_assert(offsetof(Selection_Drag_ZU,Active)==0xef);
static_assert(offsetof(Selection_Drag_ZU,X)==0xf4);
static_assert(offsetof(Selection_Drag_ZU,Y)==0xf8);
static_assert(offsetof(Selection_Drag_ZU,Object)==0x890);
struct Drag_Owner_ZU { std::uint8_t Pad[0x30]; std::int32_t State; };
static_assert(offsetof(Drag_Owner_ZU,State)==0x30);
float Min_ZU(float a,float b) { return a<b?a:b; }
float Max_ZU(float a,float b) { return a>b?a:b; }
// signature from call sites 140039834/873 (slot 2), 14003984e/898 (slot 4):
// RCX widget; XMM1 horizontal and XMM2 vertical; return ignored.
void Widget_Pair_ZU(void* widget,std::size_t slot,float x,float y) {
    (*static_cast<void(***)(void*,float,float)>(widget))[slot](widget,x,y);
}
}
namespace leaf {
std::uintptr_t Update_Selection_Drag_ZU(void* self,const void* point) {
    auto* drag=static_cast<Selection_Drag_ZU*>(self);
    if(!drag->Active) return 0;
    const auto* position=static_cast<const Vec_ZU*>(point);
    const auto absolute=[](float value) { return static_cast<float>(foundation::Absolute(static_cast<double>(value))); };
    const float dx=absolute(drag->X-position->X),dy=absolute(drag->Y-position->Y);
    const float extent=absolute(dx>dy?drag->X-position->X:drag->Y-position->Y);
    auto ownerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    void* owner=reimpl::original<void*(*)(void*,std::int32_t)>(0x1402ad080)(Registry_ZU(),ownerId);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1400395fb: RCX game; RDX vtable scratch; slot 28 returns EAX.
    auto mode=(*static_cast<std::int32_t(***)(void*)>(game))[28](game);
    if(!(extent>*engine::config::Game_Constants_Field<float,0x11f8>()) && !(owner && static_cast<Drag_Owner_ZU*>(owner)->State==0) && mode!=0) {
        if(extent>*engine::config::Game_Constants_Field<float,0x11f4>()) return reinterpret_cast<std::uintptr_t>(Destroy_Selection_Overlay_OI(self));
        Destroy_Selection_Overlay_OI(self);
    } else {
        const float width=static_cast<float>(Read_First_Of_Zeroed_Pair());
        const float height=static_cast<float>(Read_Second_Of_Zeroed_Pair());
        const float minimum=(3.0f),inset=(1.0f);
        if(!drag->Border) {
            const float x=position->X/width,y=position->Y/height;
            void* memory=reimpl::original<void*(*)(std::size_t)>(0x140769c58)(0x78);
            float color[4];
            drag->Border=memory?Construct_Draw_Rect_KX(memory,x,y,minimum/width,minimum/height,Copy_Float4(color,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tactical_Border)),0,(0x1.6f0068p-10f)):nullptr;
            memory=reimpl::original<void*(*)(std::size_t)>(0x140769c58)(0x50);
            drag->Fill=memory?FillRect_Construct_JK(memory,inset/width+x,inset/height+y,inset/width,inset/height,Copy_Float4(color,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tactical_Fill))):nullptr;
            engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),drag->Border);
            engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),drag->Fill);
        }
        float lowY=Min_ZU(drag->Y,position->Y),lowX=Min_ZU(drag->X,position->X);
        float highY=Max_ZU(drag->Y,position->Y),highX=Max_ZU(drag->X,position->X);
        float sizeY=Max_ZU(minimum,highY-lowY),sizeX=Max_ZU(minimum,highX-lowX);
        Widget_Pair_ZU(drag->Border,2,lowX/width,lowY/height);
        Widget_Pair_ZU(drag->Border,4,sizeX/width,sizeY/height);
        lowY+=inset;lowX+=inset;
        Widget_Pair_ZU(drag->Fill,2,lowX/width,lowY/height);
        sizeY-=inset;sizeX-=inset;
        Widget_Pair_ZU(drag->Fill,4,sizeX/width,sizeY/height);
    }
    if(drag->Object) { Destroy_Object_ZI(drag->Object,1); drag->Object=nullptr; }
    return static_cast<std::uintptr_t>(Flush_Resource_References_PB(self));
}
REIMPL_REPLACE(0x140039540,leaf::Update_Selection_Drag_ZU);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
struct Bounds_ZU { Vec_ZU Center,Extent; };
static_assert(sizeof(Bounds_ZU)==0x18);
struct Decoration_Mode_ZU { std::uint8_t Pad[0x18]; void* Registry; std::uint8_t Pad20[0x1b0]; std::uint32_t FirstId,SecondId; std::uint8_t Pad1d8[0x150]; void* Environment; std::uint64_t Pad330; void* Terrain; };
static_assert(offsetof(Decoration_Mode_ZU,Registry)==0x18);
static_assert(offsetof(Decoration_Mode_ZU,FirstId)==0x1d0);
static_assert(offsetof(Decoration_Mode_ZU,SecondId)==0x1d4);
static_assert(offsetof(Decoration_Mode_ZU,Environment)==0x328);
static_assert(offsetof(Decoration_Mode_ZU,Terrain)==0x338);
struct Decoration_Owner_ZU { std::uint8_t Pad[0x48]; std::int32_t Id; };
static_assert(offsetof(Decoration_Owner_ZU,Id)==0x48);
}
namespace leaf {
void Spawn_Environment_Decorations_ZU(void* self) {
    auto* mode=static_cast<Decoration_Mode_ZU*>(self);
    if(!mode->Environment) return;
    // signature from call site 1403bc1ee: RCX mode only, slot 60; return ignored.
    (*static_cast<void(***)(void*)>(self))[60](self);
    game_stl::String first,second;
    Copy_String_Construct(&first,statics::Model_Slot_Skybox_Name(mode->Environment,-1));
    Copy_String_Construct(&second,statics::Model_Slot_Background_Name(mode->Environment,-1));
    if(first.Size || second.Size) {
        Bounds_ZU bounds;
        Terrain_Height_Bounds_CE(mode->Terrain,&bounds.Center.X);
        const float divisor=(2.0f);
        Vec_ZU position{((bounds.Center.X+bounds.Extent.X)-(bounds.Center.X-bounds.Extent.X))/divisor,
                        ((bounds.Center.Y+bounds.Extent.Y)-(bounds.Center.Y-bounds.Extent.Y))/divisor,
                        ((bounds.Center.Z+bounds.Extent.Z)-(bounds.Center.Z-bounds.Extent.Z))/divisor};
        // 1403bc30a/1403bc379: the key comes from 0x140a172d0 and the owner table is
        // 0x140a17008 here (most other owner lookups use 0x140a16fd0).
        void* key=First_Element_With_Flag_108((&engine::factions::Primary()));
        auto* owner=reinterpret_cast<Decoration_Owner_ZU*>(leaf_c::Find_By_Key68(::players::Default_Field<leaf_c::KeyedArrayOwner>(),key));
        const auto id=owner->Id;
        if(first.Size) {
            void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&first));
            if(type) {
                Vec_ZU facing;
                facing.Y=0;
                facing.X=statics::Model_Slot_Skybox_Angle_X(mode->Environment,-1);
                facing.Z=statics::Model_Slot_Skybox_Angle_Z(mode->Environment,-1);
                mode->FirstId=static_cast<Object_ZU*>(Create_Object_ZI(mode->Registry,type,id,&position,&facing,1,0))->Id;
            } else {
                mode->FirstId=0xffffffffu;
                game_stl::String empty;game_stl::Construct_Empty(&empty);
                Set_Slot_Name_TX(mode->Environment,&empty,-1);
            }
        }
        if(second.Size) {
            void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&second));
            if(type) {
                Vec_ZU facing;facing.Y=0;
                facing.X=statics::Model_Slot_Background_Angle_X(mode->Environment,-1);
                facing.Z=statics::Model_Slot_Background_Angle_Z(mode->Environment,-1);
                mode->SecondId=static_cast<Object_ZU*>(Create_Object_ZI(mode->Registry,type,id,&position,&facing,1,0))->Id;
            } else {
                mode->SecondId=0xffffffffu;
                game_stl::String empty;game_stl::Construct_Empty(&empty);
                Set_Animation_Name_TY(mode->Environment,&empty,-1);
            }
        }
        // signature from call site 1403bc4e3: RCX mode only, slot 81; return ignored.
        (*static_cast<void(***)(void*)>(self))[81](self);
    }
    game_stl::Tidy(&second);game_stl::Tidy(&first);
}
REIMPL_REPLACE(0x1403bc1c0,leaf::Spawn_Environment_Decorations_ZU);
}

#include "game/render/model_hierarchy.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
namespace {
struct Beam_Data_ZU { std::uint8_t Pad[0x1a8]; Dynamic_Pointers_ZU Visuals,Targets,SourceBones,TargetBones; };
static_assert(offsetof(Beam_Data_ZU,Visuals)==0x1a8);
static_assert(offsetof(Beam_Data_ZU,Targets)==0x1c0);
static_assert(offsetof(Beam_Data_ZU,SourceBones)==0x1d8);
static_assert(offsetof(Beam_Data_ZU,TargetBones)==0x1f0);
struct Beam_Type_ZU { std::uint8_t Pad[0x30]; std::uint8_t Animation; std::uint8_t Pad31[0x23bb]; float Lifetime; };
static_assert(offsetof(Beam_Type_ZU,Animation)==0x30);
static_assert(offsetof(Beam_Type_ZU,Lifetime)==0x23ec);
struct Beam_Object_ZU { std::uint8_t Pad[0x2a0]; void* Render; std::uint8_t Pad2a8[0x38]; void* Target; };
static_assert(offsetof(Beam_Object_ZU,Render)==0x2a0);
static_assert(offsetof(Beam_Object_ZU,Target)==0x2e0);
struct Beam_Visual_ZU { std::uint8_t Pad[0x166]; std::uint8_t Finished; };
static_assert(offsetof(Beam_Visual_ZU,Finished)==0x166);
struct Matrix_ZU { float Row[3][4]; };
static_assert(sizeof(Matrix_ZU)==0x30);
void Bone_Position_ZU(void* object,std::int32_t bone,Vec_ZU& position) {
    void* model=game::Get_Hierarchy_Model(static_cast<Beam_Object_ZU*>(object)->Render);
    Matrix_ZU matrix;
    leaf::alHModel_Copy_Matrix_NF(model,bone,&matrix);
    position={matrix.Row[0][3],matrix.Row[1][3],matrix.Row[2][3]};
}
}
namespace leaf {
void Update_Target_Beams_ZU(void* self,void* object) {
    if(!object) return;
    void* effective=object;
    auto* event=static_cast<Event_Object_ZU*>(object);
    if(event->TeamIndex!=0xff && event->Team) {
        // signature from call site 14070cbd6: RCX ability and RDX object; slot 11 returns RAX.
        effective=(*static_cast<void*(***)(void*,void*)>(self))[11](self,object);
        if(!effective) return;
    }
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 14070cbfc: RCX game only; slot 28 returns EAX.
    const auto mode=game?(*static_cast<std::int32_t(***)(void*)>(game))[28](game):*engine::modes::Manager_Field<std::int32_t,0x20>();
    if(mode!=1) return;
    auto* data=static_cast<Beam_Data_ZU*>(static_cast<Object_ZU*>(object)->AbilityData);
    if(!data || leaf::Object_Model_Animation_Count_As<std::uint32_t>(effective,0x5b)<1u) return;
    if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(effective))==0x5b) {
        if( ::gameobject::Object_Animation_State(effective)==2) {
            if(data->Targets.Count>0 && data->Targets.Items[0]) {
                Count_Selected_Behaviors_PU(effective,0,1);
                auto* type=static_cast<Beam_Type_ZU*>(static_cast<Object_ZU*>(effective)->Type);
                const auto group=Get_Dominant_Relation_WC(effective);
                const float one=(1.0f);
                Change_Object_Animation_YF(effective,group,0,type->Animation,0,one,0,0,0,0);
                for(std::int32_t i=0;i<data->Targets.Count;++i) {
                    if(!data->Targets.Items[i]) continue;
                    gameobject::Update_Scaled_Unknown5C(static_cast<GameObjectClass*>(data->Targets.Items[i]),one);
                    Update_Damage_Animation_YE(data->Targets.Items[i]);
                    auto* registry=static_cast<Reward_Registry_ZU*>(Registry_ZU());
                    for(auto* node=registry->Head.Next;node!=&registry->Head;node=node->Next) {
                        void* candidate=Member_Object_ZU(node->Member);
                        if(candidate && static_cast<Beam_Type_ZU*>(static_cast<Object_ZU*>(candidate)->Type)->Lifetime>0.0f && static_cast<Beam_Object_ZU*>(candidate)->Target==data->Targets.Items[i]) Destroy_Object_ZI(candidate,1);
                    }
                }
                Release_Three_Dynamic_Buffers_CD(data);
                Clear_Targeting_OI(self,object);
                reimpl::original<void(*)(void*,void*)>(0x14048ce70)(self,object);
            }
            Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<Object_Membership_ZU*>(object)->Signal,0x29,0);
        } else {
            for(std::int32_t i=0;i<data->Targets.Count;++i) {
                if(!data->Targets.Items[i] || !data->Visuals.Items[i]) continue;
                Vec_ZU from,to;
                 ::gameobject::Position_With_Type_Offset<void*, void*>(effective,&from);
                 ::gameobject::Position_With_Type_Offset<void*, void*>(data->Targets.Items[i],&to);
                const auto sourceBone=static_cast<std::int32_t*>(static_cast<void*>(data->SourceBones.Items))[i];
                if(sourceBone>=0) Bone_Position_ZU(effective,sourceBone,from);
                const auto targetBone=static_cast<std::int32_t*>(static_cast<void*>(data->TargetBones.Items))[i];
                if(targetBone>=0) Bone_Position_ZU(data->Targets.Items[i],targetBone,to);
                Set_Corners_And_Notify_Children(data->Visuals.Items[i],&from.X,&to.X);
            }
        }
    }
    bool removed=false;
    for(std::int32_t i=data->Visuals.Count-1;i>=0;--i) {
        void* visual=data->Visuals.Items[i];
        if(visual && static_cast<Beam_Visual_ZU*>(visual)->Finished==1) {
            reimpl::original<void(*)(void*)>(0x1407dcd00)(visual);
            void** item=&data->Visuals.Items[i];
            if(*item) {
                // signature from call site 14070d001: RCX visual only; release slot 1; return ignored.
                (*static_cast<void(***)(void*)>(*item))[1](*item); *item=nullptr;
            }
            removed=true;
        }
    }
    if(removed) {
        for(std::int32_t i=data->Visuals.Count-1;i>=0;--i) if(data->Visuals.Items[i]) return;
        Tidy_Texture_References_OU(&data->Visuals);
    }
}
REIMPL_REPLACE(0x14070cb90,leaf::Update_Target_Beams_ZU);
}

#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
namespace {
// signature from call sites 1405e7cf1/7d40/7d7e/7db8/7e15 (retain slot 0),
// 1405e7d2b/7d6d/7d8c/7df3/802f (release slot 1): RCX only, return ignored.
void Script_Reference_ZU(void* script,std::size_t slot) { (*static_cast<void(***)(void*)>(script))[slot](script); }
struct Script_Name_ZU { std::uint8_t Pad[0x68]; game_stl::String Name; };
static_assert(offsetof(Script_Name_ZU,Name)==0x68);
struct Script_Manager_ZU { std::uint64_t Pad; std::uint8_t Map[0x40]; };
static_assert(offsetof(Script_Manager_ZU,Map)==8);
struct Script_Node_Value_ZU { game_stl::String Name; void* Script; };
static_assert(offsetof(Script_Node_Value_ZU,Script)==0x20);
struct Script_UI_ZU { std::uint8_t Pad[0x88]; std::int32_t Count; };
static_assert(offsetof(Script_UI_ZU,Count)==0x88);
struct Script_UI_Object_ZU { std::uint8_t Pad[0x88]; void* Script; };
static_assert(offsetof(Script_UI_Object_ZU,Script)==0x88);
struct Type_Link_ZU { std::uintptr_t Id; Type_Link_ZU* Parent; };
static_assert(offsetof(Type_Link_ZU,Parent)==8);
}
namespace leaf {
bool Load_And_Cache_Script_ZU(void* self,const void* name,std::uint8_t reload,std::uint8_t direct) {
 using luascript::LuaVar;LuaVar* script=nullptr;
 struct PendingDirect{LuaVar* Value=nullptr;engine::lua::Script_Registration_Snapshot Previous{};bool Direct=true;} pending;
 return engine::lua::With_Cleanup(&pending,+[](void* p)noexcept{auto& value=*static_cast<PendingDirect*>(p);if(value.Value){if(value.Direct){engine::lua::Destroy_Partial_Script(value.Value,value.Previous);game_stl::Game_Delete(value.Value,0x138);}else{engine::lua::Abandon_Named_Script(value.Value);value.Value->Release();}}},[&]() -> bool {
 return engine::lua::With_Reference(script,[&]() -> bool {
  script=reinterpret_cast<LuaVar*>(Tree_Find_Value_Or_Zero(self,name));
  if(script){script->AddRef();if(!reload)return false;Erase_Named_Object_UQ(self,name);}
  auto select=[&](LuaVar* next){if(script!=next){if(script)script->Release();script=next;if(script)script->AddRef();}};
  bool valid=direct!=0;
  if(direct){pending.Previous=engine::lua::Capture_Script_Registration_For_ID(engine::lua::Next_Script_ID());pending.Value=static_cast<LuaVar*>(Allocate_Named_Lua_Script_ZM(name));if(pending.Value)pending.Value->AddRef();select(pending.Value);}
  else {
   LuaVar* acquired=nullptr;
   engine::lua::With_Reference(acquired,[&]{Acquire_Pooled_Lua_Script_ZM(reinterpret_cast<void**>(&acquired),name,reload);select(acquired);if(acquired){pending.Direct=false;pending.Value=acquired;pending.Value->AddRef();}});
   if(!script)return false;
   auto* target=*reinterpret_cast<lua50::lua_State**>(reinterpret_cast<char*>(script)+0x58);
   LuaVar* function=nullptr;
   engine::lua::With_Reference(function,[&]{
    engine::lua::With_Target_Recovery(target,[&]{function=static_cast<LuaVar*>(Forward_Object58_Flag_Entry(script,const_cast<char*>("Evaluate"),0));if(function)function->AddRef();});
    if(function)for(auto* type=function->Get_Type_Info();type;type=type->Parent)if(engine::lua::Type_Matches(type,0x140a15820)){valid=true;break;}
   });
  }
  if(!script)return false;
  if(!valid)return false;
  auto* target=*reinterpret_cast<lua50::lua_State**>(reinterpret_cast<char*>(script)+0x58);
  engine::lua::With_Target_Recovery(target,[&]{Register_Script_Builtins_XB(script);Register_Game_Lua_Commands_XC(script);});
  auto* scriptName=&reinterpret_cast<Script_Name_ZU*>(script)->Name;
  if(!Tree_Find_Value_Or_Zero(self,scriptName)){
   Script_Node_Value_ZU value{};game_stl::Construct_Empty(&value.Name);value.Script=script;
   engine::lua::With_Cleanup(&value,+[](void* p)noexcept{game_stl::Tidy(&static_cast<Script_Node_Value_ZU*>(p)->Name);},[&]{
    Copy_String_Construct(&value.Name,Uppercase_Thread_String_UB(scriptName));
    LuaVar* managerReference=script;managerReference->AddRef();
    engine::lua::With_Reference(managerReference,[&]{
     struct Result{void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];} result{};
     Insert_Moved_String_Word_QK(static_cast<Script_Manager_ZU*>(self)->Map,&result,&value);
     if(result.Inserted){managerReference=nullptr;if(pending.Value){pending.Value->Release();pending.Value=nullptr;}}
    });
   });
  }
  if(pending.Value)return false; // An acquired script must have a published owner before binding.
  auto* registry=static_cast<foundation::UInt_Enum*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
  if(!registry)return false;
  const std::string text="Script_"+std::string(scriptName->c_str(),scriptName->Size);
  const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(registry->Maximum)+1u);
  (void)Register_Enum_Name_VU(registry,next,&text);
  // Duplicates can resolve to an existing ID;reject an unwritten lookup result.
  std::int32_t id=-1;using Lookup=bool(*)(void*,const void*,std::int32_t*);
  if(!(*static_cast<Lookup**>(static_cast<void*>(registry)))[4](registry,&text,&id))return false;
  auto* wrapper=reinterpret_cast<Script_UI_Object_ZU*>(Lookup_Global_Hash_Value_KL(static_cast<std::uint32_t>(id)));
  if(wrapper)wrapper->Script=script; // Borrowed from the published evaluator manager.
  return true;
 });
 });
}
REIMPL_REPLACE(0x1405e7cb0,leaf::Load_And_Cache_Script_ZU);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
namespace {
struct Fleet_Panel_ZU { std::uint8_t Pad[0x10c0]; std::uint8_t Pending; std::uint8_t Pad10c1[0x108f]; void* Selected; std::uint8_t Pad2158[0x54c]; std::uint8_t Enabled; std::uint8_t Pad26a5[0x63]; game_stl::String Factions[3]; std::uint8_t Pad2768[0x2cc]; std::uint8_t Locked; };
static_assert(offsetof(Fleet_Panel_ZU,Pending)==0x10c0);
static_assert(offsetof(Fleet_Panel_ZU,Selected)==0x2150);
static_assert(offsetof(Fleet_Panel_ZU,Enabled)==0x26a4);
static_assert(offsetof(Fleet_Panel_ZU,Factions)==0x2708);
static_assert(offsetof(Fleet_Panel_ZU,Locked)==0x2a34);
struct Panel_Mode_ZU { std::uint8_t Pad[0x44]; std::int32_t Kind; };
static_assert(offsetof(Panel_Mode_ZU,Kind)==0x44);
struct Panel_Object_ZU { std::uint8_t Pad[0xb8]; void* Planet; void* Garrison; };
static_assert(offsetof(Panel_Object_ZU,Planet)==0xb8);
static_assert(offsetof(Panel_Object_ZU,Garrison)==0xc0);
struct Panel_Planet_ZU { std::uint8_t Pad[0x2c8]; std::uint8_t Special; };
static_assert(offsetof(Panel_Planet_ZU,Special)==0x2c8);
struct Panel_Type_ZU { std::uint8_t Pad[0x1988]; std::int32_t Layout; };
static_assert(offsetof(Panel_Type_ZU,Layout)==0x1988);
struct Panel_Garrison_ZU { std::uint8_t Pad[0x18]; std::int32_t Count; };
static_assert(offsetof(Panel_Garrison_ZU,Count)==0x18);
void* Panel_Widget_ZU(std::int32_t id) { return engine::ui::Named_Binding(id); }
std::uintptr_t Panel_Visibility_ZU(std::int32_t id,std::uint8_t flag) { return reimpl::original<std::uintptr_t(*)(std::int32_t,std::uint8_t,std::uintptr_t,std::uintptr_t)>(0x140347bf0)(id,flag,0,0); }
// signature from call sites 1403e8400/84ef/8599: RCX widget, EDX=0; slot 15.
void Panel_Hide_ZU(void* widget) { (*static_cast<void(***)(void*,std::uint32_t)>(widget))[15](widget,0); }
// signature from call sites 1403e84e1/858b/85d7: RCX widget, RDX text,
// R8B replace flag (R8D=0 in final call), R9D=0; slot 41, no result consumed.
void Panel_Text_ZU(void* widget,void* text,std::uint8_t replace) { (*static_cast<void(***)(void*,void*,std::uint8_t,std::uint32_t)>(widget))[41](widget,text,replace,0); }
}
namespace leaf {
std::uintptr_t Update_Fleet_Panel_ZU(void* self) {
    auto* panel=static_cast<Fleet_Panel_ZU*>(self);
    if(!panel->Enabled || panel->Locked) return Panel_Visibility_ZU(0x5a,1);
    if((engine::graphics::Galactic_Camera<Panel_Mode_ZU>())->Kind!=3) {
        Panel_Visibility_ZU(0x5a,1);
        if(panel->Pending) return Attach_Pending_Scene_OY(self);
        return 0;
    }
    void* widget=Panel_Widget_ZU(0x5a);
    Panel_Visibility_ZU(0x5a,0);Panel_Hide_ZU(widget);
    const auto layout=static_cast<Panel_Planet_ZU*>(static_cast<Panel_Object_ZU*>(panel->Selected)->Planet)->Special?8:static_cast<Panel_Type_ZU*>(static_cast<Object_ZU*>(panel->Selected)->Type)->Layout;
    // signature from call site 1403e8437: RCX widget, EDX layout; slot 96.
    (*static_cast<void(***)(void*,std::int32_t)>(widget))[96](widget,layout);
    if(!panel->Selected) return 0;
    void* behavior=Behavior_ZU(panel->Selected,3);
    for(std::int32_t i=0;i<3;++i) {
        void* item=Panel_Widget_ZU(i+0x271);
        if(!item) continue;
        game_stl::String name;game_stl::Construct_Empty(&name);
        Format_String_UA(&name,"TEXT_FLEET_PANE_%d",i);
        Panel_Text_ZU(item,Find_Localized_Name_UQ(localization::Master_As<void>(),&name,1),1);
        Panel_Hide_ZU(item);
        // signature from call site 1403e84fa: RCX widget, DL=1; slot 52.
        (*static_cast<void(***)(void*,std::uint8_t)>(item))[52](item,1);
        game_stl::Tidy(&name);
    }
    widget=Panel_Widget_ZU(0x277);
    if(layout==8) {
        // signature from call site 1403e8567: RCX widget, DL=1; slot 15.
        (*static_cast<void(***)(void*,std::uint8_t)>(widget))[15](widget,1);
    } else {
        Panel_Text_ZU(widget,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BASE_LAYOUT"),1);
        Panel_Hide_ZU(widget);
        void* text=nullptr;
        if(!Has_Ground_Visibility_Or_Bit7_QL(panel->Selected,-1)) text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_UNKNOWN");
        // signature from call site 1403e85d7: R8D=0 (full integer width).
        (*static_cast<void(***)(void*,void*,std::uint32_t,std::uint32_t)>(widget))[41](widget,text,0,0);
    }
    Refresh_Fleet_Widgets_SY(self);
    auto* objects=static_cast<Dynamic_Pointers_ZU*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(panel->Selected));
    void* current=Current_Pointer(::players::Primary_Field<void>());
    bool allowed=true;
    for(std::int32_t i=0;i<objects->Count;++i) {
        void* object=objects->Items[i];
        if(!object || !panel->Selected) continue;
        void* selected=panel->Selected;
        const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if(!Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(id)),0)) {
            if(!Object_Is_Visible_Or_Special_OR(selected,-1) || Get_Object_Gate(object)) continue;
        }
        object=objects->Items[i];
        auto* garrison=static_cast<Panel_Garrison_ZU*>(static_cast<Panel_Object_ZU*>(object)->Garrison);
        if(garrison && garrison->Count==0) { Destroy_Object_ZI(object,1); continue; }
        if(!Child_Id_Lookup_Then_Flag_Clear(object,current,0)) { allowed=false;break; }
    }
    if(allowed && Planetary_Find_Owner_NF(behavior)==Current_Pointer(::players::Primary_Field<void>())) Refresh_Contained_Controls_VT(self);
    else Refresh_Selection_Controls_VS(self);
    const auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b30)(behavior,panel->Selected);
    if(Can_Produce_Space_QL(panel->Selected,-1) && count>0) {
        std::int32_t index=0;
        for(;index<3;++index) {
            auto* owner=static_cast<Owner_ZU*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Object_ZU*>(panel->Selected)->Owner));
            void* faction=owner?owner->Type:nullptr;
            if(faction==Find_Named_Element_Entry((&engine::factions::Primary()),&panel->Factions[index])) break;
        }
        const auto scene=index<3?count-1+index*5:((count-1)<1?count-1:0)+15;
        Show_Station_Scene_SI(self,scene);
    }
    widget=Panel_Widget_ZU(0x5c);
    // signature from call site 1403e880d: RCX widget, EDX=0,R8D=0; slot 20.
    (*static_cast<void(***)(void*,std::uint32_t,std::uint32_t)>(widget))[20](widget,0,0);
    // signature from call site 1403e881c: RCX widget, DL=1; slot 16 (R8 vtable scratch).
    (*static_cast<void(***)(void*,std::uint8_t)>(widget))[16](widget,1);
    return Update_Ability_Widget_WS(self);
}
REIMPL_REPLACE(0x1403e83a0,leaf::Update_Fleet_Panel_ZU);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Assassin_Ability_ZU { std::uint8_t Pad[0x17c]; float Success,Critical; };
static_assert(offsetof(Assassin_Ability_ZU,Success)==0x17c);
static_assert(offsetof(Assassin_Ability_ZU,Critical)==0x180);
struct Assassin_Type_ZU { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x28]; game_stl::WString DisplayName; };
static_assert(offsetof(Assassin_Type_ZU,Name)==0xf8);
static_assert(offsetof(Assassin_Type_ZU,DisplayName)==0x140);
void Assassin_Message_ZU(std::uintptr_t format,void* first,void* second) {
    wchar_t buffer[256];
    leaf::Format_Wide_Counted_IY(buffer,0x100,reimpl::at<const wchar_t>(format),static_cast<Assassin_Type_ZU*>(static_cast<Object_ZU*>(first)->Type)->DisplayName.c_str(),static_cast<Assassin_Type_ZU*>(static_cast<Object_ZU*>(second)->Type)->DisplayName.c_str());
    game_stl::WString text;text.Buffer[0]=0;text.Size=0;text.Capacity=7;
    std::uint64_t length=0;while(buffer[length]) ++length;
    leaf::Assign_Wide_Text_TC(&text,buffer,length);
    float color[4];leaf::Copy_Float4(color,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Notification_Text));
    // signature from call sites 1407028bf/29df/2b83/2c9f/2e0f:
    // RCX wide text, RDX float4 color, R8D=0,R9D=0, stack qword=0; result ignored.
    (engine::abilities::Callbacks().Notification)(&text,color,nullptr,nullptr,nullptr);

    game_stl::Tidy(&text);
}
}
namespace leaf {
bool Assassinate_Target_ZU(void* self,void* source,void* target,void* context) {
    if(!source || !target) return false;
    auto* ability=static_cast<Assassin_Ability_ZU*>(self);
    auto* from=static_cast<Object_ZU*>(source);auto* to=static_cast<Object_ZU*>(target);
    if(ability->Success>leaf_h::Random_Unit()) {
        Hero_Defeated_ZI(target,source);Report_Hero_Defeated(source,target);
        if(from->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Assassin_Message_ZU(0x1408c8840,source,target);
        else if(to->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Assassin_Message_ZU(0x1408c8890,target,source);
        Debug_Printf_RZ("%s has assassinated %s!\012",static_cast<Assassin_Type_ZU*>(from->Type)->Name.c_str(),static_cast<Assassin_Type_ZU*>(to->Type)->Name.c_str());
        Schedule_Hero_Respawn_ZI(target,context,0,0);
        reimpl::original<void(*)(void*)>(0x14048cf20)(target);
    } else if(ability->Critical>leaf_h::Random_Unit()) {
        if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(source))) { Hero_Defeated_ZI(source,target);Report_Hero_Defeated(target,source); }
        if(from->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Assassin_Message_ZU(0x1408c8920,source,target);
        else if(to->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Assassin_Message_ZU(0x1408c89c0,source,target);
        Debug_Printf_RZ("%s has critically failed to assassinate %s and has been captured by the enemy!\012",static_cast<Assassin_Type_ZU*>(from->Type)->Name.c_str(),static_cast<Assassin_Type_ZU*>(to->Type)->Name.c_str());
        Schedule_Hero_Respawn_ZI(source,context,0,0);
        reimpl::original<void(*)(void*)>(0x14048cf20)(source);
    } else {
        if(from->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Assassin_Message_ZU(0x1408c8ac0,source,target);
        Debug_Printf_RZ("%s has failed to assassinate %s.\012",static_cast<Assassin_Type_ZU*>(from->Type)->Name.c_str(),static_cast<Assassin_Type_ZU*>(to->Type)->Name.c_str());
    }
    Apply_Effect_To_Two_Objects_CG(self,source,context);
    return true;
}
REIMPL_REPLACE(0x140702790,leaf::Assassinate_Target_ZU);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
namespace {
struct Neutralize_ZU { std::uint64_t Vtable; void* Type; std::uint32_t SourceId; std::uint8_t Pad14[0x24]; float TargetDelay,SourceDelay; std::uint8_t Sfx[0x21]; std::uint8_t Enabled,PlanetMode; };
static_assert(offsetof(Neutralize_ZU,Type)==8);
static_assert(offsetof(Neutralize_ZU,SourceId)==0x10);
static_assert(offsetof(Neutralize_ZU,TargetDelay)==0x38);
static_assert(offsetof(Neutralize_ZU,SourceDelay)==0x3c);
static_assert(offsetof(Neutralize_ZU,Sfx)==0x40);
static_assert(offsetof(Neutralize_ZU,Enabled)==0x61);
static_assert(offsetof(Neutralize_ZU,PlanetMode)==0x62);
struct Neutralize_Owner_ZU { std::uint8_t Pad[0x62]; std::uint8_t Human; std::uint8_t Pad63[5]; void* Faction; float Credits; };
static_assert(offsetof(Neutralize_Owner_ZU,Human)==0x62);
static_assert(offsetof(Neutralize_Owner_ZU,Faction)==0x68);
static_assert(offsetof(Neutralize_Owner_ZU,Credits)==0x70);
struct Neutralize_Type_ZU { std::uint8_t Pad[0x13]; std::uint8_t Hero,Special; std::uint8_t Pad15[0xab]; std::uint8_t Vigilant; std::uint8_t Padc1[0x120f]; void* Sfx; };
static_assert(offsetof(Neutralize_Type_ZU,Hero)==0x13);
static_assert(offsetof(Neutralize_Type_ZU,Special)==0x14);
static_assert(offsetof(Neutralize_Type_ZU,Vigilant)==0xc0);
static_assert(offsetof(Neutralize_Type_ZU,Sfx)==0x12d0);
struct Neutralize_Object_ZU { std::uint8_t Pad[0x330]; std::uint8_t OwnerByte; std::uint8_t Pad331[6]; std::uint8_t Container; };
static_assert(offsetof(Neutralize_Object_ZU,OwnerByte)==0x330);
static_assert(offsetof(Neutralize_Object_ZU,Container)==0x337);
struct Story_Game_ZU { std::uint8_t Pad[0xa0]; std::uint8_t Story[8]; };
static_assert(offsetof(Story_Game_ZU,Story)==0xa0);
Neutralize_Owner_ZU* Neutralize_Owner_Lookup_ZU(std::int32_t id) { return static_cast<Neutralize_Owner_ZU*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id)); }
void Neutralize_Notify_ZU(void* text,void* color,void* target) {
    // signature from call sites 140616967/69c0/6b68/6d05/6fa5:
    // RCX text,RDX faction color,R8 icon,R9 callback address,stack target; result ignored.
    (engine::abilities::Callbacks().Notification)(text,color,reimpl::at<const char>(0x140800888),reimpl::at<void>(0x1402b04b0),target);
}
void* Neutralize_Color_ZU(void* source) {
    auto* owner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(source)->Owner);
    return leaf::Select_Field_By_Current(owner?owner->Faction:nullptr,0);
}
void Neutralize_Buffer_Message_ZU(wchar_t* buffer,void* source,void* target) {
    game_stl::WString text;text.Buffer[0]=0;text.Size=0;text.Capacity=7;
    std::uint64_t length=0;while(buffer[length]) ++length;
    leaf::Assign_Wide_Text_TC(&text,buffer,length);
    Neutralize_Notify_ZU(&text,Neutralize_Color_ZU(source),target);
    game_stl::Tidy(&text);
}
}
namespace leaf {
bool Neutralize_Hero_ZU(void* self,std::uint32_t sourceId,void* target) {
    auto* ability=static_cast<Neutralize_ZU*>(self);
    void* source=::collision::Find_Object_By_Id(Registry_ZU(),sourceId);
    if(!source || !target) return false;
    void* behavior=Behavior_ZU(target,3);
    if(!behavior) return false;
    Neutralize_Owner_ZU* payingOwner=nullptr;
    float cost;
    bool eligible=(!ability->PlanetMode || reimpl::original<bool(*)(void*)>(0x1403fa0d0)(behavior)) && ability->Enabled;
    if(eligible) {
        cost=Sum_Clamped_Float_List_BX(self);
        payingOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(source)->Owner);
        eligible=payingOwner && !(cost>payingOwner->Credits);
    }
    const auto fail=[&]() {
        if(static_cast<Object_ZU*>(source)->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);
        return false;
    };
    if(!eligible) return fail();
    void* originalSource=nullptr;
    if(!ability->PlanetMode) {
        originalSource=::collision::Find_Object_By_Id(Registry_ZU(),ability->SourceId);
        if(!originalSource) return fail();
    }
    void* sourceType;
    std::int32_t ownerId;
    if(!ability->PlanetMode) { sourceType=static_cast<Object_ZU*>(originalSource)->Type;ownerId=static_cast<Object_ZU*>(originalSource)->Owner; }
    else {
        sourceType=reimpl::original<void*(*)(void*)>(0x1403f94a0)(behavior);
        ownerId=reimpl::original<std::int32_t(*)(void*)>(0x1403f94c0)(behavior);
    }
    auto* owner=Neutralize_Owner_Lookup_ZU(ownerId);
    auto* targetType=static_cast<Neutralize_Type_ZU*>(static_cast<Object_ZU*>(target)->Type);
    auto* actorType=static_cast<Neutralize_Type_ZU*>(static_cast<Object_ZU*>(source)->Type);
    if(targetType->Vigilant && actorType->Special) {
        if(engine::abilities::Callbacks().Notification) {
            auto* localOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(source)->Owner);
            if(localOwner==Current_Pointer(::players::Primary_Field<void>())) {
                localOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(source)->Owner);
                void* color=Select_Field_By_Current(localOwner?localOwner->Faction:nullptr,0);
                void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_NEUTRALIZE_HERO_FAILURE_VIGILANCE");
                Neutralize_Notify_ZU(text,color,target);
            }
            if(ownerId==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && owner) {
                void* color=Select_Field_By_Current(owner->Faction,0);
                void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_NEUTRALIZE_HERO_PREVENTED_VIGILANCE");
                Neutralize_Notify_ZU(text,color,target);
            }
        }
        Schedule_Hero_Respawn_ZI(source,target,0,0);Destroy_Object_ZI(source,1);return false;
    }
    if(engine::abilities::Callbacks().Notification) {
        if(localization::Current_As<std::int32_t>()==0) {
            void* current=Current_Pointer(::players::Primary_Field<void>());
            auto* capturedType=static_cast<Neutralize_Type_ZU*>(sourceType);
            const auto wide=[](std::uintptr_t address) {return reimpl::at<const wchar_t>(address);};
            const auto* empty=wide(0x1407ff7e8);
            const auto* temporary=wide(0x1408ac9a8);
            const auto* enemy=wide(0x1408ac990);
            const auto* your=wide(0x1408ac9c8);
            wchar_t buffer[256];
            if(payingOwner==current && payingOwner->Human) {
                Format_Wide_Counted_IY(buffer,0x100,wide(0x1408ac9e0),actorType->Hero?empty:your,static_cast<Assassin_Type_ZU*>(static_cast<void*>(actorType))->DisplayName.c_str(),capturedType->Hero?temporary:empty,capturedType->Hero?empty:enemy,static_cast<Assassin_Type_ZU*>(sourceType)->DisplayName.c_str(),static_cast<Assassin_Type_ZU*>(static_cast<Object_ZU*>(target)->Type)->DisplayName.c_str());
                Neutralize_Buffer_Message_ZU(buffer,source,target);
            } else if(localization::Current_As<std::int32_t>()==0 && ownerId==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && owner && owner->Human) {
                Format_Wide_Counted_IY(buffer,0x100,wide(0x1408aca30),capturedType->Hero?empty:your,static_cast<Assassin_Type_ZU*>(sourceType)->DisplayName.c_str(),capturedType->Hero?temporary:empty,actorType->Hero?empty:enemy,static_cast<Assassin_Type_ZU*>(static_cast<void*>(actorType))->DisplayName.c_str(),static_cast<Assassin_Type_ZU*>(static_cast<Object_ZU*>(target)->Type)->DisplayName.c_str());
                Neutralize_Buffer_Message_ZU(buffer,source,target);
            }
        }
        if(localization::Current_As<std::int32_t>()!=0) {
            bool notify=payingOwner==Current_Pointer(::players::Primary_Field<void>());
            if(!notify) notify=ownerId==Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if(notify) {
                char key[128];
                if(actorType->Hero==1) Format_Narrow_Unbounded_Flagged_IY(key,"TEXT_%s_NEUTRALIZES_%s",static_cast<Assassin_Type_ZU*>(static_cast<void*>(actorType))->Name.c_str(),static_cast<Assassin_Type_ZU*>(sourceType)->Name.c_str());
                else Format_Narrow_Unbounded_Flagged_IY(key,"TEXT_BOUNTY_HUNTER_NEUTRALIZES_%s",static_cast<Assassin_Type_ZU*>(sourceType)->Name.c_str());
                auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key));
                game_stl::WString copy;copy.Size=0;copy.Capacity=0;
                const auto size=localized->Size;
                if(size<8) { copy.Capacity=7;copy.Size=size; reimpl::original<void*(*)(void*,const void*,std::size_t)>(0x14076bd80)(copy.Buffer,localized->c_str(),16); }
                else {
                    copy.Capacity=(size|7u)>0x7ffffffffffffffeull?0x7ffffffffffffffeull:(size|7u);
                    copy.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&copy,copy.Capacity+1));
                    reimpl::original<void*(*)(void*,const void*,std::size_t)>(0x14076bd80)(copy.Pointer,localized->c_str(),size*2+2);copy.Size=size;
                }
                if(!size) {
                    auto* fallback=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_GENERIC_NEUTRALIZE_MESSAGE"));
                    if(&copy!=fallback) Assign_Wide_Text_TC(&copy,fallback->c_str(),fallback->Size);
                }
                wchar_t buffer[256];
                Format_Wide_Counted_IY(buffer,0x100,L"%s %s",copy.c_str(),static_cast<Assassin_Type_ZU*>(static_cast<Object_ZU*>(target)->Type)->DisplayName.c_str());
                Neutralize_Buffer_Message_ZU(buffer,source,target);game_stl::Tidy(&copy);
            }
        }
    }
    static_cast<Neutralize_Object_ZU*>(source)->OwnerByte=0xff;
    if(!ability->PlanetMode) {
        static_cast<Neutralize_Object_ZU*>(originalSource)->OwnerByte=static_cast<std::uint8_t>(static_cast<Object_ZU*>(source)->Owner);
        Schedule_Hero_Respawn_ZI(originalSource,target,ability->SourceDelay,1);
        void* linked=static_cast<Object_ZU*>(originalSource)->Parent;
        if(!linked || static_cast<Neutralize_Object_ZU*>(linked)->Container==0xff) linked=originalSource;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<Object_Membership_ZU*>(linked)->Signal,0x27,reinterpret_cast<std::uintptr_t>(source));
        reimpl::original<void(*)(void*)>(0x14048cf20)(originalSource);
    } else {
        if(ability->Type) Galactic_Neutralized_Event_ZF(statics::Quit_Handler_Singleton(),ability->Type,source);
        reimpl::original<void(*)(void*)>(0x1403ff1f0)(behavior);
    }
    Player_Add_Credits_NF(payingOwner,std::bit_cast<float>(std::bit_cast<std::uint32_t>(cost)^0x80000000u),0);
    Story_Hero_Landed_BT((*engine::modes::Manager_Field<Story_Game_ZU*,0x38>())->Story,target,source);
    Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<Story_Game_ZU*,0x38>())->Story,reimpl::at<const char>(0x1408acae8));
    if(payingOwner==Current_Pointer(::players::Primary_Field<void>())) Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),ability->Sfx,0,0,0);
    if(ownerId==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        void* type=nullptr;
        if(ability->PlanetMode==1) type=reimpl::original<void*(*)(void*)>(0x1403f94a0)(behavior);
        else if(originalSource) type=static_cast<Object_ZU*>(originalSource)->Type;
        if(type) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<Neutralize_Type_ZU*>(type)->Sfx,0,0,0);
    }
    Schedule_Hero_Respawn_ZI(source,target,ability->TargetDelay,0);
    reimpl::original<void(*)(void*)>(0x14048cf20)(source);
    return true;
}
REIMPL_REPLACE(0x140616740,leaf::Neutralize_Hero_ZU);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
namespace {
struct Capture_Behavior_ZU { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Capture_Behavior_ZU,Owner)==0x28);
struct Capture_Data_ZU { std::uint64_t Pad; std::int32_t Owner; float Progress; };
static_assert(offsetof(Capture_Data_ZU,Owner)==8);
static_assert(offsetof(Capture_Data_ZU,Progress)==0xc);
struct Capture_Object_ZU { std::uint8_t Pad[0x1e0]; Capture_Data_ZU* Capture; std::uint8_t Pad1e8[0x193]; std::uint8_t AudioIndex; };
static_assert(offsetof(Capture_Object_ZU,Capture)==0x1e0);
static_assert(offsetof(Capture_Object_ZU,AudioIndex)==0x37b);
struct Capture_Type_ZU { std::uint8_t Pad[0x1758]; game_stl::String Effect; std::uint8_t Pad1778[0x84c]; float Duration; };
static_assert(offsetof(Capture_Type_ZU,Effect)==0x1758);
static_assert(offsetof(Capture_Type_ZU,Duration)==0x1fc4);
struct Capture_Faction_ZU { std::uint8_t Pad[0x108]; std::uint8_t Neutral; std::uint8_t Pad109[0x251f]; void* Sfx; };
static_assert(offsetof(Capture_Faction_ZU,Neutral)==0x108);
static_assert(offsetof(Capture_Faction_ZU,Sfx)==0x2628);
struct Capture_Record_ZU { float Value; std::uint8_t Pad[0x2c]; };
static_assert(sizeof(Capture_Record_ZU)==0x30);
struct Capture_Node_ZU { Capture_Node_ZU* Left; Capture_Node_ZU* Parent; Capture_Node_ZU* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[0xe]; Capture_Record_ZU* First; Capture_Record_ZU* Last; };
static_assert(offsetof(Capture_Node_ZU,Parent)==8);
static_assert(offsetof(Capture_Node_ZU,Right)==0x10);
static_assert(offsetof(Capture_Node_ZU,Nil)==0x19);
static_assert(offsetof(Capture_Node_ZU,First)==0x28);
static_assert(offsetof(Capture_Node_ZU,Last)==0x30);
struct Capture_Modifiers_ZU { std::uint8_t Pad[0x288]; Capture_Node_ZU* Head; std::uint64_t Count; float Lower,Upper; std::uint8_t HasLower,HasUpper; };
static_assert(offsetof(Capture_Modifiers_ZU,Head)==0x288);
static_assert(offsetof(Capture_Modifiers_ZU,Lower)==0x298);
static_assert(offsetof(Capture_Modifiers_ZU,Upper)==0x29c);
static_assert(offsetof(Capture_Modifiers_ZU,HasLower)==0x2a0);
static_assert(offsetof(Capture_Modifiers_ZU,HasUpper)==0x2a1);
struct Capture_Effect_ZU { std::uint8_t Pad[0xf0]; void* Parameters; std::int32_t Count; };
static_assert(offsetof(Capture_Effect_ZU,Parameters)==0xf0);
static_assert(offsetof(Capture_Effect_ZU,Count)==0xf8);
struct Capture_Parameter_ZU { std::uint64_t Key; void* Shader; };
static_assert(sizeof(Capture_Parameter_ZU)==0x10);
std::int32_t Capture_Frame_ZU(void* self) {
    // signature from call sites 140501e14/140502008: RCX behavior only; slot 5 returns EAX.
    return (*static_cast<std::int32_t(***)(void*)>(self))[5](self);
}
std::uint32_t Capture_Animation_ZU(void* type,void* faction) { return leaf::Find_Named_Id_Case_Insensitive_BZ(type,static_cast<const std::string*>(faction)); }
}
namespace leaf {
std::uint32_t Update_Capture_ZU(void* self,void* unused,std::int32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(unused), frame);
    float delay=0;
    if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        void* game=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call sites 1405019d2/19fe: RCX game, slot 28 returns EAX.
        const auto mode=game?(*static_cast<std::int32_t(***)(void*)>(game))[28](game):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(mode==1) delay=*engine::config::Game_Constants_Field<float,0x11e74>();
        else {
            game=*engine::modes::Manager_Field<void*,0x38>();
            const auto second=game?(*static_cast<std::int32_t(***)(void*)>(game))[28](game):*engine::modes::Manager_Field<std::int32_t,0x1c>();
            if(second==2) delay=*engine::config::Game_Constants_Field<float,0x11e70>();
        }
    }
    const auto threshold=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*delay+0.5f));
    auto* behavior=static_cast<Capture_Behavior_ZU*>(self);
    auto* owner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(behavior->Owner)->Owner);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    auto* clock=static_cast<Bombard_Frame_ZU*>(game);
    const auto now=clock?static_cast<std::int32_t>(clock->Frame):0;
    if(now<threshold && owner && (!owner->Faction || !static_cast<Capture_Faction_ZU*>(owner->Faction)->Neutral)) return 0x650000;
    auto* data=static_cast<Capture_Object_ZU*>(behavior->Owner)->Capture;
    if(!data) return 0x650000;
    std::uint8_t contested;
    const auto next=Find_Occupying_Owner_WG(self,&contested,-1);
    const float one=(1.0f);
    if(next!=static_cast<Object_ZU*>(behavior->Owner)->Owner) {
        data->Owner=next;
        auto* newOwner=Neutralize_Owner_Lookup_ZU(next);
        if(data->Progress==0.0f) {
            auto* oldOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(behavior->Owner)->Owner);
            void* local=Current_Pointer(::players::Primary_Field<void>());
            void* faction=newOwner->Faction;
            if(faction && static_cast<Capture_Faction_ZU*>(faction)->Neutral) faction=oldOwner->Faction;
            const auto animation=Capture_Animation_ZU(static_cast<Object_ZU*>(behavior->Owner)->Type,faction);
            Change_Object_Animation_YF(behavior->Owner,0x4b,animation,1,0,one,0,0,0,0);
            if(Flag_Table_Is_Clear_For_Entry(local,oldOwner) || Flag_Table_Is_Clear_For_Entry(local,newOwner)) {
                auto* type=static_cast<Capture_Type_ZU*>(static_cast<Object_ZU*>(behavior->Owner)->Type);
                if(type->Effect.Size) Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&type->Effect),behavior->Owner);
                if(static_cast<Capture_Object_ZU*>(behavior->Owner)->AudioIndex!=0xff && oldOwner==Current_Pointer(::players::Primary_Field<void>()) && newOwner==::collision::Find_Flagged_Owner(::players::Primary_Field<void>())) {
                    auto* localOwner=static_cast<Neutralize_Owner_ZU*>(Current_Pointer(::players::Primary_Field<void>()));
                    void* sfx=static_cast<Capture_Faction_ZU*>(localOwner->Faction)->Sfx;
                    if(sfx) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sfx,0,0,0);
                }
            }
        }
        game=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 140501c66: RCX game, EDX next owner; slot 68 returns RAX.
        auto* modifiers=(*static_cast<Capture_Modifiers_ZU*(***)(void*,std::int32_t)>(game))[68](game,next);
        float multiplier=one;
        if(modifiers) {
            struct Functor { void* Vtable; std::uint64_t Padding; } greater,plus;
            greater.Vtable=engine::modifiers::Float_Greater_Table();plus.Vtable=engine::modifiers::Float_Plus_Table();
            bool first=true;multiplier=0;
            auto* node=modifiers->Head->Left;
            while(node!=modifiers->Head) {
                if(node->First!=node->Last) {
                    float value=node->First->Value;
                    for(auto* item=node->First;item!=node->Last;++item) {
                        // GreaterThan<float>, slot 0 implementation 14033fa70: self, two float pointers -> AL.
                        if((*static_cast<bool(***)(void*,void*,void*)>(static_cast<void*>(&greater)))[0](&greater,item,&value)) value=item->Value;
                    }
                    if(first) { multiplier=value;first=false; }
                    else {
                        // Plus<float>, slot 0 implementation 14027f1f0 returns XMM0.
                        multiplier=(*static_cast<float(***)(void*,const float*,const float*)>(static_cast<void*>(&plus)))[0](&plus,&multiplier,&value);
                    }
                }
                if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;}
                else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}node=parent;}
            }
            if(modifiers->HasLower==1 && modifiers->Lower>multiplier) multiplier=modifiers->Lower;
            if(modifiers->HasUpper==1 && !(modifiers->Upper>multiplier) && !(multiplier==modifiers->Upper)) multiplier=modifiers->Upper;
            multiplier+=one;
            if(0.0f>=multiplier) multiplier=one;
        }
        const float duration=multiplier*static_cast<Capture_Type_ZU*>(static_cast<Object_ZU*>(behavior->Owner)->Type)->Duration;
        float step=one;
        if(duration!=0.0f) {step=one/duration;step/=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());step*=static_cast<float>(Capture_Frame_ZU(self));}
        const float progress=step+data->Progress;
        data->Progress=Min_ZU(one,progress);
        if(data->Progress>=one) {
            auto* oldOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(behavior->Owner)->Owner);
            Notify_Owner_Change_YR(self,oldOwner,newOwner);
            Change_Object_Owner_ZH(behavior->Owner,data->Owner,nullptr);data->Progress=0;
        }
    } else {
        if(!(data->Progress>0.0f)) return 0x650000;
        const float duration=static_cast<Capture_Type_ZU*>(static_cast<Object_ZU*>(behavior->Owner)->Type)->Duration;
        float step=one;
        if(duration!=0.0f) {step=one/duration;step/=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());step*=static_cast<float>(Capture_Frame_ZU(self));}
        data->Progress=Max_ZU(0,data->Progress-step);
        if(data->Progress==0.0f) {
            auto* oldOwner=Neutralize_Owner_Lookup_ZU(static_cast<Object_ZU*>(behavior->Owner)->Owner);
            auto animation=Capture_Animation_ZU(static_cast<Object_ZU*>(behavior->Owner)->Type,oldOwner?oldOwner->Faction:nullptr);
            Change_Object_Animation_YF(behavior->Owner,0,animation,1,0,one,0,0,0,0);data->Owner=next;
        }
    }
    float color[4];Compute_Owner_Color_UA(self,color);
    float updated[4];updated[0]=color[0];updated[1]=color[1];updated[2]=color[2];
    void* render=static_cast<Beam_Object_ZU*>(behavior->Owner)->Render;
    if(render) Set_Model_Color_WL(render,updated,0);
    float additive[4]={updated[0],updated[1],updated[2],engine::graphics::Mesh_Additive_Alpha};
    Set_Mesh_Additive_PH(self,additive);

    float progress=data->Progress;
    auto* opposing=static_cast<Owner_ZU*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
    if(next==opposing->Id) progress=one-progress;
    render=static_cast<Beam_Object_ZU*>(behavior->Owner)->Render;
    if(!render) return 0x650000;
    void* model=game::Get_Hierarchy_Model(render);
    if(!model) return 0x650000;
    progress*=0.5f;
    for(std::int32_t i=0;i<engine::graphics::Hierarchy_Count_As<std::int32_t>(model);++i) {
        void* effect=Pair16_Value_At(model,i);if(!effect) continue;
        // signature from call site 140501f8d: RCX effect, RDX vtable scratch; slot 4 returns RAX descriptor.
        auto* type=(*static_cast<Type_Link_ZU*(***)(void*)>(effect))[4](effect);
        while(type && type!=engine::graphics::Mesh_Type<Type_Link_ZU>()) type=type->Parent;
        if(!type) continue;
        auto* dataEffect=static_cast<Capture_Effect_ZU*>(effect);
        for(std::int32_t j=0;j<dataEffect->Count;++j) {
            void* shader=static_cast<Capture_Parameter_ZU*>(dataEffect->Parameters)[j].Shader;if(!shader) continue;
            const char* name=engine::graphics::Mesh_Additive_Offset_Prefix;
            std::uint64_t length=0;while(name[length]) ++length;
            // signature from call site 1405020f3: RCX shader only; slot 6 returns RAX string.
            const char* shaderName=(*static_cast<const char*(***)(void*)>(shader))[6](shader);
            if(foundation::Compare_Case_Insensitive_Bounded(shaderName,engine::graphics::Mesh_Additive_Offset_Prefix,length)) continue;
            // signature from call site 140502119: RCX shader,RDX parameter name; slot 17 returns EAX index.
            auto index=(*static_cast<std::int32_t(***)(void*,const char*)>(shader))[17](shader,engine::graphics::Mesh_Additive_UV_Parameter);
            if(index==-1) continue;
            // signature from call site 14050212e: RCX shader,EDX index; slot 15 returns EAX type.
            if((*static_cast<std::int32_t(***)(void*,std::int32_t)>(shader))[15](shader,index)!=3) continue;
            float vector[4]={0,progress,0,0};
            // signature from call site 140502157: RCX shader,EDX index,R8 vector; slot 20.
            (*static_cast<void(***)(void*,std::int32_t,void*)>(shader))[20](shader,index,vector);
        }
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140501980,leaf::Update_Capture_ZU);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
namespace {
struct Story_Load_ZU { std::uint8_t Pad[0x18]; foundation::IdentityMap Events; std::uint8_t Pad58[0x5b8]; void* Script; std::uint8_t Pad618[0x20]; void* Owner; std::uint8_t Pad640[0x20]; std::uint8_t Enabled; };
static_assert(offsetof(Story_Load_ZU,Events)==0x18);
static_assert(offsetof(Story_Load_ZU,Script)==0x610);
static_assert(offsetof(Story_Load_ZU,Owner)==0x638);
static_assert(offsetof(Story_Load_ZU,Enabled)==0x660);
struct Story_Event_ZU { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint32_t Type; std::uint8_t Pad3c[0x1ec]; void* Owner; };
static_assert(offsetof(Story_Event_ZU,Name)==0x18);
static_assert(offsetof(Story_Event_ZU,Type)==0x38);
static_assert(offsetof(Story_Event_ZU,Owner)==0x228);
std::uint32_t Story_Hash_ZU(std::uint32_t key) {
    const std::uint32_t seed=(key^0xdeadbeefu)&0x7fffffffu;
    const auto high=static_cast<std::uint32_t>((std::uint64_t{0x69c16bd}*seed)>>32);
    const auto quotient=(((seed-high)>>1)+high)>>16;
    const auto remainder=seed-quotient*0x1f31du;
    const auto mixed=remainder*0x41a7u-quotient*0xb14u;
    return static_cast<std::int32_t>(mixed)>=0?mixed:mixed+0x7fffffffu;
}
}
namespace leaf {
bool Load_Story_State_ZU(void* self,void* input) {
    auto* state=static_cast<Story_Load_ZU*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String eventName,scriptName;game_stl::Construct_Empty(&eventName);game_stl::Construct_Empty(&scriptName);
    std::int32_t ownerId=-1;std::uint32_t eventType=0;bool success=true;
    foundation::IdentityMap previous;
    previous.opaque_00=state->Events.opaque_00;previous.maximum_load=state->Events.maximum_load;
    previous.count=0;
    previous.sentinel=static_cast<foundation::IdentityNode*>(game_stl::Game_New(0x20));
    previous.sentinel->next=previous.sentinel;previous.sentinel->previous=previous.sentinel;
    previous.buckets=nullptr;previous.buckets_end=nullptr;previous.buckets_capacity=nullptr;
    previous.mask=state->Events.mask;previous.bucket_count=state->Events.bucket_count;
    Assign_Qword_Storage_KO(&previous.buckets,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(state->Events.buckets_end)-reinterpret_cast<std::uintptr_t>(state->Events.buckets))/8,reinterpret_cast<std::uint64_t>(previous.sentinel));
    Insert_Dword_Range_RM(&previous,state->Events.sentinel->next,state->Events.sentinel);
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 11:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 12: { std::uint64_t saved=0;success=reader->Read(&saved,8,nullptr)&success;foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break; }
                case 13: reader->Read(&state->Enabled,1,nullptr);break;
                case 14: reader->Read(&ownerId,4,nullptr);break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 15:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 16: reader->Read_String(reinterpret_cast<std::string*>(&eventName),nullptr);break;
                case 47: reader->Read(&eventType,4,nullptr);break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 17: {
            auto* event=reinterpret_cast<Story_Event_ZU*>(Find_Upper_Name_Entry(self,eventName.c_str()));
            if(!event) {
                event=static_cast<Story_Event_ZU*>(Create_Story_Event_QH(eventType));
                if(&event->Name!=&eventName) Assign_String_TA(&event->Name,eventName.c_str(),eventName.Size);
                event->Owner=self;
            }
            if(event->Type==eventType) {
                // signature from call site 14052f309: RCX event,RDX reader; slot 8 returns AL.
                success=(*static_cast<bool(***)(void*,void*)>(static_cast<void*>(event)))[8](event,reader)&success;
            }
            break;
        }
        case 29: success=reader->Read_String(reinterpret_cast<std::string*>(&scriptName),nullptr)&success;break;
        case 30: {
            if(state->Script) {
                Shutdown_Script_YQ(state->Script);
                if(state->Script) {Script_Reference_ZU(state->Script,1);state->Script=nullptr;}
            }
            game_stl::String name;game_stl::Construct_Empty(&name);
            std::uint64_t length=0;while(scriptName.c_str()[length]) ++length;
            Assign_String_TA(&name,scriptName.c_str(),length);
            void* script=Allocate_Named_Lua_Script_ZM(&name);
            if(state->Script!=script) {
                if(state->Script) Script_Reference_ZU(state->Script,1);
                state->Script=script;if(script) Script_Reference_ZU(script,0);
            }
            Register_Script_Builtins_XB(state->Script);Register_Game_Lua_Commands_XC(state->Script);
            game_stl::Tidy(&name);
            success=static_cast<bool>(Load_Script_ZF(state->Script,reader))&success;break;
        }
        case 18: {
            bool loaded=false;
            if(reinterpret_cast<std::uintptr_t>(self)+offsetof(Story_Load_ZU,Events)!=0 && reader) {
                foundation::clear_identity_map(&state->Events);loaded=true;
                while(reader->Open_Chunk()) {
                    std::uint32_t key=0;std::uint64_t saved=0;
                    while(reader->Open_Micro_Chunk()) {
                        switch(reader->Cur_Micro_Chunk_Id()) {case 1:reader->Read(&key,4,nullptr);break;case 2:reader->Read(&saved,8,nullptr);break;default:break;}
                        reader->Close_Micro_Chunk();
                    }
                    if(loaded) {
                        foundation::IdentityInsertResult result;
                        auto* inserted=static_cast<foundation::IdentityInsertResult*>(Insert_Unsigned_Zero_QP(&state->Events,&result,&key));
                        inserted->node->value=saved;
                    }
                    loaded=reader->Close_Chunk()&loaded;
                }
                if(loaded) for(auto* node=state->Events.sentinel->next;node!=state->Events.sentinel;node=node->next)
                    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&node->value),node->value,0,0);
            }
            success=loaded&success;break;
        }
        default:break;
        }
        reader->Close_Chunk();
    }
    for(auto* node=previous.sentinel->next;node!=previous.sentinel;node=node->next) {
        const auto key=static_cast<std::uint32_t>(node->key);
        auto& map=state->Events;
        auto& bucket=map.buckets[static_cast<std::uint64_t>(static_cast<std::int32_t>(Story_Hash_ZU(key)))&map.mask];
        auto* found=bucket.last;
        if(found==map.sentinel) found=nullptr;
        else {
            while(static_cast<std::uint32_t>(found->key)>key) {
                if(found==bucket.first) {found=nullptr;break;}
                found=found->previous;
            }
            if(found && static_cast<std::uint32_t>(found->key)<key) found=nullptr;
        }
        if(!found) {
            std::uint64_t result[2];Insert_Dword_Record_RL(&state->Events,result,&node->key);
        }
    }
    state->Owner=Neutralize_Owner_Lookup_ZU(ownerId);
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&previous));
    game_stl::Tidy(&scriptName);game_stl::Tidy(&eventName);
    return success;
}
REIMPL_REPLACE(0x14052f0a0,leaf::Load_Story_State_ZU);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
namespace {
struct Projectile_Request_ZU { void* Source; Vec_ZU Position; std::int32_t Owner; std::int32_t Bone,SecondBone; void* Target; Vec_ZU Destination; std::int32_t TargetBone; void* Type; float Lifetime; std::uint32_t Mask; float Radius; std::uint8_t Probe,Result; };
static_assert(offsetof(Projectile_Request_ZU,Source)==0);
static_assert(offsetof(Projectile_Request_ZU,Position)==8);
static_assert(offsetof(Projectile_Request_ZU,Owner)==0x14);
static_assert(offsetof(Projectile_Request_ZU,Bone)==0x18);
static_assert(offsetof(Projectile_Request_ZU,SecondBone)==0x1c);
static_assert(offsetof(Projectile_Request_ZU,Target)==0x20);
static_assert(offsetof(Projectile_Request_ZU,Destination)==0x28);
static_assert(offsetof(Projectile_Request_ZU,TargetBone)==0x34);
static_assert(offsetof(Projectile_Request_ZU,Type)==0x38);
static_assert(offsetof(Projectile_Request_ZU,Lifetime)==0x40);
static_assert(offsetof(Projectile_Request_ZU,Mask)==0x44);
static_assert(offsetof(Projectile_Request_ZU,Radius)==0x48);
static_assert(offsetof(Projectile_Request_ZU,Probe)==0x4c);
static_assert(offsetof(Projectile_Request_ZU,Result)==0x4d);
struct Turret_Bones_ZU { std::uint64_t Pad; std::int32_t* Bones; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Turret_Bones_ZU)==0x18);
static_assert(offsetof(Turret_Bones_ZU,Bones)==8);
static_assert(offsetof(Turret_Bones_ZU,Count)==0x10);
struct Projectile_Settings_ZU {
    std::uint8_t Pad[0x4a]; std::uint8_t SearchSpeed; std::uint8_t Pad4b[0x59]; std::uint8_t Friendly; std::uint8_t Pada5[0x39b];
    std::uint32_t Mask; std::uint8_t Pad444[0x30]; float Lifetime; std::uint8_t Pad478[0x44]; float Radius;
    std::uint8_t Pad4c0[0x788]; std::int32_t WeaponCount; std::uint8_t Padc4c[0xe34]; void* Extra;
    std::uint8_t Pad1a88[0x3f8]; float Gravity,GravityScale; std::uint8_t Pad1e88[0x160]; std::int32_t Kind;
    std::uint8_t Pad1fec[0x3b4]; Turret_Bones_ZU* Turrets; std::int32_t TurretCount;
};
static_assert(offsetof(Projectile_Settings_ZU,SearchSpeed)==0x4a);
static_assert(offsetof(Projectile_Settings_ZU,Friendly)==0xa4);
static_assert(offsetof(Projectile_Settings_ZU,Mask)==0x440);
static_assert(offsetof(Projectile_Settings_ZU,Lifetime)==0x474);
static_assert(offsetof(Projectile_Settings_ZU,Radius)==0x4bc);
static_assert(offsetof(Projectile_Settings_ZU,WeaponCount)==0xc48);
static_assert(offsetof(Projectile_Settings_ZU,Extra)==0x1a80);
static_assert(offsetof(Projectile_Settings_ZU,Gravity)==0x1e80);
static_assert(offsetof(Projectile_Settings_ZU,GravityScale)==0x1e84);
static_assert(offsetof(Projectile_Settings_ZU,Kind)==0x1fe8);
static_assert(offsetof(Projectile_Settings_ZU,Turrets)==0x23a0);
static_assert(offsetof(Projectile_Settings_ZU,TurretCount)==0x23a8);
struct Projectile_Combat_ZU { std::uint8_t Pad[0x90]; std::int32_t* Bones; std::uint8_t Pad98[8]; std::int8_t Count; };
static_assert(offsetof(Projectile_Combat_ZU,Bones)==0x90);
static_assert(offsetof(Projectile_Combat_ZU,Count)==0xa0);
struct Projectile_Object_ZU { std::uint8_t Pad[0xe8]; void* Projectile; Projectile_Combat_ZU* Combat; std::uint8_t Padf8[0x150]; Matrix_ZU Transform; std::uint8_t Pad278[0xa0]; std::int32_t Weapon; std::uint8_t Pad31c[0x1f]; std::uint8_t ParentMarker; std::uint8_t Pad33c[0x6b]; std::uint8_t Linked; };
static_assert(offsetof(Projectile_Object_ZU,Projectile)==0xe8);
static_assert(offsetof(Projectile_Object_ZU,Combat)==0xf0);
static_assert(offsetof(Projectile_Object_ZU,Transform)==0x248);
static_assert(offsetof(Projectile_Object_ZU,Weapon)==0x318);
static_assert(offsetof(Projectile_Object_ZU,ParentMarker)==0x33b);
static_assert(offsetof(Projectile_Object_ZU,Linked)==0x3a7);
struct Projectile_Weapon_ZU { std::uint8_t Pad[0x324]; std::int32_t Index; };
static_assert(offsetof(Projectile_Weapon_ZU,Index)==0x324);
struct Projectile_Model_ZU { std::uint8_t Pad[0xc4]; std::int32_t Index; };
static_assert(offsetof(Projectile_Model_ZU,Index)==0xc4);
struct Projectile_Data_ZU {
    std::uint64_t Pad;void* Target;std::int32_t TargetBone;std::uint32_t Pad14;
    void* TrackingTarget;std::int32_t TrackingBone;Vec_ZU Correction;std::uint8_t Pad30[0xc];Vec_ZU Destination;
    std::uint8_t Pad48[0x10];std::uint32_t SourceId,State,Expiry;float Lifetime;std::uint32_t Mask;float Radius;
    std::uint32_t Pad70;Vec_ZU Rotation,Position;std::uint32_t Frame;float Speed;
};
static_assert(offsetof(Projectile_Data_ZU,Target)==8);
static_assert(offsetof(Projectile_Data_ZU,TargetBone)==0x10);
static_assert(offsetof(Projectile_Data_ZU,TrackingTarget)==0x18);
static_assert(offsetof(Projectile_Data_ZU,TrackingBone)==0x20);
static_assert(offsetof(Projectile_Data_ZU,Correction)==0x24);
static_assert(offsetof(Projectile_Data_ZU,Destination)==0x3c);
static_assert(offsetof(Projectile_Data_ZU,SourceId)==0x58);
static_assert(offsetof(Projectile_Data_ZU,State)==0x5c);
static_assert(offsetof(Projectile_Data_ZU,Expiry)==0x60);
static_assert(offsetof(Projectile_Data_ZU,Lifetime)==0x64);
static_assert(offsetof(Projectile_Data_ZU,Mask)==0x68);
static_assert(offsetof(Projectile_Data_ZU,Radius)==0x6c);
static_assert(offsetof(Projectile_Data_ZU,Rotation)==0x74);
static_assert(offsetof(Projectile_Data_ZU,Position)==0x80);
static_assert(offsetof(Projectile_Data_ZU,Frame)==0x8c);
static_assert(offsetof(Projectile_Data_ZU,Speed)==0x90);
float Root_ZU(float value) {return foundation::Square_Root(value);}
float Projectile_Speed_ZU(void* type) {return collision::Collision_Type_Speed(type,nullptr);}
void* Projectile_Model_For_ZU(void* object) {return game::Get_Hierarchy_Model(static_cast<Beam_Object_ZU*>(object)->Render);}
Vec_ZU Translation_ZU(const Matrix_ZU& matrix) {return {matrix.Row[0][3],matrix.Row[1][3],matrix.Row[2][3]};}
void Copy_Matrix_ZU(Matrix_ZU& to,const Matrix_ZU& from) {for(int i=0;i<3;++i) for(int j=0;j<4;++j) to.Row[i][j]=from.Row[i][j];}
}
namespace leaf {
void* Spawn_Projectile_ZU(void* self) {
    auto* request=static_cast<Projectile_Request_ZU*>(self);
    auto* settings=static_cast<Projectile_Settings_ZU*>(request->Type);
    namespace trace=engine::application::space_trace;
    const auto requested=trace::hardpoints?trace::Id(request->Target):0u;
    const auto point=trace::hardpoints?request->TargetBone:-1;
    const auto finish=[&](const char* reason,void* result=nullptr) {
        if(trace::order_probe && request->Probe) {
            trace::order_probe->outcome=reason;
            trace::order_probe->effective=trace::Id(request->Target);
        }
        if(trace::hardpoints)
            std::fprintf(stderr,"Fork ion direct result: frame=%u actor=%u target=%u requested=%u point=%d effective=%d muzzle=%d second=%d probe=%u outcome=%s\n",
                trace::frame,trace::Id(request->Source),trace::Id(request->Target),requested,point,request->TargetBone,
                request->Bone,request->SecondBone,unsigned(request->Probe),reason);
        return result;
    };
    void* recovered=nullptr;
    if(request->Source) {
        recovered=Find_Ability_Target_Value_VX(request->Source,request->Target,request->TargetBone);
        if(request->Target && leaf::Timeout_Check_Field_2BC_Entry(request->Target) && !static_cast<Projectile_Settings_ZU*>(static_cast<Object_ZU*>(request->Source)->Type)->Friendly && static_cast<Object_ZU*>(request->Target)->Owner!=static_cast<Object_ZU*>(request->Source)->Owner) return finish("protected");
    }
    if(request->Target && request->TargetBone>=0) {
        auto* hardpoint=static_cast<Repair_ZU*>(Vector_Element_Or_Null(request->Target,request->TargetBone));
        if(!hardpoint || (hardpoint->Type && hardpoint->Type->Limited==1 && 0.0f>=hardpoint->Value)) request->TargetBone=-1;
    }
    if(recovered) settings=static_cast<Projectile_Settings_ZU*>(recovered);
    if(!settings) {
        if(!request->Source) return finish("source");
        auto* sourceType=static_cast<Projectile_Settings_ZU*>(static_cast<Object_ZU*>(request->Source)->Type);
        if(sourceType->WeaponCount<=0) return finish("weapon-count");
        settings=static_cast<Projectile_Settings_ZU*>(Entry_Value_At_Or_Null(sourceType,static_cast<Projectile_Weapon_ZU*>(request->Source)->Index));
        if(!settings) return finish("settings");
    }
    Matrix_ZU matrix;
    for(int i=0;i<3;++i) for(int j=0;j<4;++j) matrix.Row[i][j]=engine::math::Identity_Affine_Data<0>()[i*4+j];
    Vec_ZU position;
    bool selected=false;
    void* linked=request->Source;
    if(linked && static_cast<Projectile_Object_ZU*>(linked)->Linked) {
        linked=static_cast<Object_ZU*>(linked)->Parent;
        if(linked) {
            if(static_cast<Object_ZU*>(linked)->Parent) linked=static_cast<Object_ZU*>(linked)->Parent;
            auto* sourceType=static_cast<Projectile_Settings_ZU*>(static_cast<Object_ZU*>(linked)->Type);
            if(sourceType->TurretCount!=0) {
                void* model=Projectile_Model_For_ZU(linked);
                const auto index=static_cast<Projectile_Model_ZU*>(model)->Index;
                if(index>=0 && index<Max_Object_Field_C4(Projectile_Model_For_ZU(linked)) && sourceType->Turrets) {
                    auto* turret=&sourceType->Turrets[index];
                    if(turret && turret->Count!=0) {
                        Vec_ZU destination=request->Target?static_cast<Object_ZU*>(request->Target)->Position:request->Destination;
                        game_stl::Vector<Matrix_ZU> candidates{nullptr,nullptr,nullptr};
                        for(std::int32_t i=0;i<turret->Count;++i) {
                            Matrix_ZU transform;
                            if(!alHModel_Copy_Matrix_NF(Projectile_Model_For_ZU(linked),turret->Bones[i],&transform)) continue;
                            Vec_ZU angle;Direction_To_Euler_BV(&angle,&static_cast<Object_ZU*>(linked)->Position,&destination);
                            Vec_ZU forward{transform.Row[0][0],transform.Row[1][0],transform.Row[2][0]};
                            Vec_ZU zero{0,0,0},facing,difference;
                            Direction_To_Euler_BV(&facing,&zero,&forward);
                            Subtract_Euler_Once_CE(&facing.X,&difference.X,&angle.X);
                            float azimuth=difference.Z;
                            if(azimuth>180.0f) azimuth-=360.0f;
                            azimuth=std::bit_cast<float>(std::bit_cast<std::uint32_t>(azimuth)&0x7fffffffu);
                            if(!(60.0f>=azimuth)) continue;
                            if(candidates.Last!=candidates.End) *candidates.Last++=transform;
                            else Insert_Plain48_Vector_SO(&candidates,candidates.Last,&transform);
                        }
                        const auto count=candidates.size();
                        if(count) {
                            auto indexChoice=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(count-1));
                            Copy_Matrix_ZU(matrix,candidates.First[indexChoice]);selected=true;
                        }
                        if(candidates.First) game_stl::Deallocate_Bytes(candidates.First,candidates.capacity()*sizeof(Matrix_ZU));
                    }
                }
            }
        }
    }
    if(selected) position=Translation_ZU(matrix);
    else {
        if(request->Source) {
            if(request->Bone>=0) {
                if(!static_cast<Beam_Object_ZU*>(request->Source)->Render) return finish("model");
                Matrix_ZU first;
                if(!alHModel_Copy_Matrix_NF(Projectile_Model_For_ZU(request->Source),request->Bone,&first)) return finish("muzzle");
                if(request->SecondBone>=0) {
                    Matrix_ZU second;
                    if(!alHModel_Copy_Matrix_NF(Projectile_Model_For_ZU(request->Source),request->SecondBone,&second)) return finish("second-muzzle");
                    position.X=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),Min_ZU(first.Row[0][3],second.Row[0][3]),Max_ZU(first.Row[0][3],second.Row[0][3]));
                    position.Y=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),Min_ZU(first.Row[1][3],second.Row[1][3]),Max_ZU(first.Row[1][3],second.Row[1][3]));
                    position.Z=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),Min_ZU(first.Row[2][3],second.Row[2][3]),Max_ZU(first.Row[2][3],second.Row[2][3]));
                } else position=Translation_ZU(first);
                Copy_Matrix_ZU(matrix,first);
            } else {
                Vec_ZU output;
                position=*static_cast<Vec_ZU*>( ::gameobject::Position_With_Type_Offset<void*, void*>(request->Source,&output));
                const auto& sourceMatrix=static_cast<Projectile_Object_ZU*>(request->Source)->Transform;
                for(int i=0;i<3;++i) for(int j=0;j<3;++j) matrix.Row[i][j]=sourceMatrix.Row[i][j];
                matrix.Row[0][3]=position.X;matrix.Row[1][3]=position.Y;matrix.Row[2][3]=position.Z;
            }
        } else position=request->Position;
    }
    Vec_ZU destination;
    if(!request->Target) destination=request->Destination;
    else {
        if(static_cast<Event_Object_ZU*>(request->Target)->TeamIndex!=0xff) {
            void* behavior=Behavior_ZU(request->Target,0x16);
            Vec_ZU from=position;
            void* parent=static_cast<Object_ZU*>(request->Source)->Parent;
            if(parent && static_cast<Projectile_Object_ZU*>(parent)->ParentMarker!=0xff) from=static_cast<Object_ZU*>(parent)->Position;
            request->Target=Nearest_Contained_Object_CF(behavior,&from.X);
            if(!request->Target) return finish("team");
            request->TargetBone=-1;
        }
        Vec_ZU output;destination=*static_cast<Vec_ZU*>( ::gameobject::Position_With_Type_Offset<void*, void*>(request->Target,&output));
    }
    if(trace::hardpoints)
        std::fprintf(stderr,"Fork ion direct origin: frame=%u actor=%u target=%u kind=%u turret=%d pos=%.9g,%.9g,%.9g matrix=%.9g,%.9g,%.9g destination=%.9g,%.9g,%.9g\n",
            trace::frame,trace::Id(request->Source),trace::Id(request->Target),unsigned(settings->Kind),int(selected),
            position.X,position.Y,position.Z,matrix.Row[0][3],matrix.Row[1][3],matrix.Row[2][3],destination.X,destination.Y,destination.Z);
    float launchAngle=0,speed=0;
    if(settings->Kind==3) {
        float dx=position.X-destination.X,dy=position.Y-destination.Y;
        const float distance=Root_ZU(dx*dx+dy*dy);
        const float dz=destination.Z-position.Z;
        const float gravity=settings->GravityScale*settings->Gravity;
        float current=Projectile_Speed_ZU(settings);
        const float dzSquared=dz*dz,gravitySquared=gravity*gravity,gravityDz=gravity*dz;
        const float term=(gravity* (2.0f))*dz;
        bool valid=false;
        for(;;) {
            float horizontal=distance==0.0f?(0x1.a36e2ep-14f):distance;
            horizontal*=horizontal;
            float squared=current*current;
            float numerator=squared-gravityDz;
            float discriminant=squared*squared-term*squared-gravitySquared*horizontal;
            if(!(discriminant>=0.0f)) {valid=false;break;}
            float denominator=dzSquared/horizontal;
            denominator+=::engine::constants::Scalar_One;denominator*=2.0f;
            if(denominator==0.0f) {valid=false;break;}
            numerator-=Root_ZU(discriminant);numerator/=denominator;
            if(!(numerator>=0.0f)) {valid=false;break;}
            float ratio=Root_ZU(numerator)/current;
            launchAngle=reimpl::original<float(*)(float)>(0x1407823c8)(ratio);
            speed=current;valid=true;
            current*=0.8f;
            if(!settings->SearchSpeed) break;
        }
        if(speed==0.0f && !valid) return finish("trajectory");
    }
    Vec_ZU correction{0,0,0},offset{0,0,0},rotation;
    bool aimed;
    if(!request->Source) { Direction_To_Euler_BV(&rotation,&position,&destination);aimed=true; }
    else if(settings->Kind==2) { rotation=static_cast<Object_ZU*>(request->Source)->Facing;aimed=true; }
    else if(settings->Kind==9) {
        Direction_To_Euler_BV(&rotation,&position,&destination);aimed=true;
        auto* bounds=static_cast<Bounds_ZU*>(GameObject_Get_Bounds_PA(request->Source));
        position.Z+=(bounds->Extent.Z+bounds->Center.Z)*0.5f;
    } else {
        const Vec_ZU axis{matrix.Row[0][0],matrix.Row[1][0],matrix.Row[2][0]};
        aimed=Calculate_Target_Aim_WM(request->Source,settings,&matrix.Row[0][0],request->Target,&rotation.X,&destination.X,&offset.X,&correction.X,request->Probe);
        if(settings->Kind==4 || settings->Kind==6 || settings->Kind==8) {
            Vec_ZU normalized=axis;
            float length=Root_ZU((axis.X*axis.X+axis.Y*axis.Y)+axis.Z*axis.Z);
            if(length>0) {float inverse=(1.0f)/length;normalized.X*=inverse;normalized.Y*=inverse;normalized.Z*=inverse;}
            Vec_ZU zero{0,0,0};Direction_To_Euler_BV(&rotation,&zero,&normalized);
        }
    }
    if(request->Probe==1) {request->Result=static_cast<std::uint8_t>(aimed);return finish("probe");}
    if(!aimed) return finish("arc-or-zero");
    std::uint32_t sourceId=0x3fffff;std::int32_t ownerId=request->Owner;
    if(request->Source) {sourceId=static_cast<Object_ZU*>(request->Source)->Id;ownerId=static_cast<Object_ZU*>(request->Source)->Owner;}
    void* created=Create_Object_ZI(Registry_ZU(),settings,ownerId,&position,&rotation,1,0);
    if(!created) return finish("create");
    auto* data=static_cast<Projectile_Data_ZU*>(static_cast<Projectile_Object_ZU*>(created)->Projectile);
    if(!data) return finish("data");
    data->SourceId=sourceId;data->State=0;data->Target=request->Target;data->TargetBone=request->TargetBone;
    data->Lifetime=request->Lifetime>0?request->Lifetime:settings->Lifetime;
    const auto defaultMask=engine::config::Default_Damage_Hash();
    data->Mask=request->Mask==defaultMask?settings->Mask:request->Mask;
    data->Radius=request->Radius>0?request->Radius:settings->Radius;
    if(request->Target) {
        data->Radius+=GameObject_Get_Bounds_Radius_OV(request->Target);
        if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(request->Target))) {
            if(request->Source || !Is_Below_Global_Threshold_RX(static_cast<Object_ZU*>(request->Source)->Type)) data->Radius+=GameObject_Get_Bounds_Radius_OV(static_cast<Object_ZU*>(request->Target)->Parent);
        }
    }
    const float elevation=std::bit_cast<float>(std::bit_cast<std::uint32_t>(destination.Z-position.Z)&0x7fffffffu);
    data->Radius+=elevation;
    if(request->Target) {
        void* behavior=Behavior_ZU(created,8);
        struct Listener_ZU { std::uint8_t Pad[0x18]; std::uint8_t Listener[8]; };
        static_assert(offsetof(Listener_ZU,Listener)==0x18);
        void* listener=behavior?static_cast<Listener_ZU*>(behavior)->Listener:nullptr;
        void* signal=static_cast<Object_Membership_ZU*>(request->Target)->Signal;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,listener,0x28);
    }
    std::int32_t timeout=0;
    if(request->Source && request->Bone>=0) {
        auto* combat=static_cast<Projectile_Object_ZU*>(request->Source)->Combat;
        if(combat) for(std::int32_t i=0;i<combat->Count;++i) {
            if(combat->Bones[static_cast<std::int8_t>(i)]==request->Bone) {timeout=std::bit_cast<std::int32_t>(leaf::Projectile_Timeout_Dword_EZ(static_cast<Object_ZU*>(request->Source)->Type,i));break;}
        }
    }
    data->Expiry=0;
    if(request->Source) data->Expiry=static_cast<Bombard_Source_ZU*>(request->Source)->Clock->Clock->Frame+static_cast<std::uint32_t>(timeout);
    if(timeout) Disable_And_Remove_Model_RZ(created);
    const auto frame=static_cast<Bombard_Source_ZU*>(created)->Clock->Clock->Frame;
    if(settings->Kind==3) {
        float scale=(360.0f)/((0x1.921fb6p+1f)* (2.0f));
        float pitch=scale*launchAngle;pitch=std::bit_cast<float>(std::bit_cast<std::uint32_t>(pitch)^0x80000000u);
        Vec_ZU facing{static_cast<Object_ZU*>(created)->Facing.X,pitch,static_cast<Object_ZU*>(created)->Facing.Z};
        Set_Object_Position_Pair(created,&facing.X);Update_Object_Transform_XK(created,0);
        data->Rotation=facing;data->Position=position;data->Frame=frame;data->Speed=speed;
    } else {
        data->Rotation=static_cast<Object_ZU*>(created)->Facing;data->Position=static_cast<Object_ZU*>(created)->Position;data->Frame=frame;data->Speed=Projectile_Speed_ZU(settings);
    }
    if(settings->Kind!=1) {data->TrackingTarget=nullptr;data->TrackingBone=-1;data->Destination=offset;}
    else {
        data->TrackingTarget=data->Target;data->TrackingBone=data->TargetBone;
        if(data->Target) {
            Matrix_ZU sourceMatrix=static_cast<Projectile_Object_ZU*>(data->Target)->Transform;
            Invert_Uniform_Scale_Transform_BW(&sourceMatrix,&matrix);
            data->Correction.X=(matrix.Row[0][1]*correction.Y+matrix.Row[0][0]*correction.X)+matrix.Row[0][2]*correction.Z;
            data->Correction.Y=(matrix.Row[1][1]*correction.Y+matrix.Row[1][0]*correction.X)+matrix.Row[1][2]*correction.Z;
            data->Correction.Z=(matrix.Row[2][1]*correction.Y+matrix.Row[2][0]*correction.X)+matrix.Row[2][2]*correction.Z;
        }
    }
    if(settings->Extra) Create_Object_ZI(Registry_ZU(),settings->Extra,ownerId,&position,&rotation,1,0);
    return finish("spawn",created);
}
REIMPL_REPLACE(0x14054ade0,leaf::Spawn_Projectile_ZU);
}
