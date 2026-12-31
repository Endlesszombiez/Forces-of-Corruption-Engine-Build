#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/application/content_title.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_ge/membership_bridge.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include <memory>
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/datapack/dp_c/radar_map_data_pack.hpp"
#include <new>
#include "game/simulation/random_state.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/gameobject/lifetime.hpp"
#include "game/gameobject/hardpoint_vector.hpp"
#include "game/gameobject/hardpoint_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/model_access.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Closure group ZM. Names describe the original routines; original names unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
void Tidy_Script_Filenames_ZM(void* p) noexcept {
    auto* v=static_cast<game_stl::Vector<game_stl::String>*>(p);
    for(auto* i=v->First;i!=v->Last;++i)game_stl::Tidy(i);
    if(v->First)game_stl::Free_Storage(v);
}
// LuaScriptClass: the name and resolved filename written by 0x1402440f0.
struct Script_ZM {
    void** VTable;
    std::uint8_t Pad08[0x50];
    void* State;
    std::uint32_t Thread;
    std::uint8_t Pad64[4];
    game_stl::String Name;
    game_stl::String Filename;
    game_stl::String Error;
    std::uint8_t PadC8[0x59];
    std::uint8_t Reset, Pooled, InUse, Retain, ShouldCRC;
};
static_assert(offsetof(Script_ZM, State)==0x58);
static_assert(offsetof(Script_ZM, Thread)==0x60);
static_assert(offsetof(Script_ZM, Name)==0x68);
static_assert(offsetof(Script_ZM, Filename)==0x88);
static_assert(offsetof(Script_ZM, Error)==0xa8);
static_assert(offsetof(Script_ZM, Reset)==0x121);
static_assert(offsetof(Script_ZM, Pooled)==0x122);
static_assert(offsetof(Script_ZM, InUse)==0x123);
static_assert(offsetof(Script_ZM, Retain)==0x124);
static_assert(offsetof(Script_ZM, ShouldCRC)==0x125);
struct Game_ZM { void** VTable; std::uint8_t Pad08[8]; std::int32_t Frame; std::uint8_t Pad14[4]; void* Registry; };
static_assert(offsetof(Game_ZM, Frame)==0x10);
static_assert(offsetof(Game_ZM, Registry)==0x18);
struct Object_ZM {
    void** VTable;
    std::uint8_t Pad08[0x50]; std::int32_t OwnerIndex;
    std::uint8_t Pad5C[0xa4]; void* AbilityManager;
    std::uint8_t Pad108[0x190]; void* Type;
    std::uint8_t Pad2A0[0x78]; std::int8_t AbilityBehavior;
    std::uint8_t Pad319[0x5f]; std::int8_t SpecialAbilityBehavior;
    std::uint8_t Pad379[0x27]; std::uint8_t Flags;
    std::uint8_t Pad3A1[0x29]; std::uint8_t GravityDisabled;
};
static_assert(offsetof(Object_ZM, OwnerIndex)==0x58);
static_assert(offsetof(Object_ZM, AbilityManager)==0x100);
static_assert(offsetof(Object_ZM, Type)==0x298);
static_assert(offsetof(Object_ZM, AbilityBehavior)==0x318);
static_assert(offsetof(Object_ZM, SpecialAbilityBehavior)==0x378);
static_assert(offsetof(Object_ZM, Flags)==0x3a0);
static_assert(offsetof(Object_ZM, GravityDisabled)==0x3ca);
struct Ability_ZM {
    void** VTable; std::uint8_t Pad08[0x10]; game_stl::String Name;
    std::uint8_t Pad38[4]; std::uint32_t Kind;
};
static_assert(offsetof(Ability_ZM, Name)==0x18);
static_assert(offsetof(Ability_ZM, Kind)==0x3c);
struct Type_ZM {
    std::uint8_t Pad00[0xf8]; game_stl::String Name;
    std::uint8_t Pad118[0x1980]; Ability_ZM** AbilitiesBegin; Ability_ZM** AbilitiesEnd;
};
static_assert(offsetof(Type_ZM, Name)==0xf8);
static_assert(offsetof(Type_ZM, AbilitiesBegin)==0x1a98);
static_assert(offsetof(Type_ZM, AbilitiesEnd)==0x1aa0);
struct AbilityManager_ZM { std::uint8_t Pad00[0x10]; Object_ZM* Object; Type_ZM* Type; std::uint8_t Disabled; };
static_assert(offsetof(AbilityManager_ZM, Object)==0x10);
static_assert(offsetof(AbilityManager_ZM, Type)==0x18);
static_assert(offsetof(AbilityManager_ZM, Disabled)==0x20);
struct HardpointType_ZM {
    game_stl::String Name; std::uint8_t Pad20[0x28]; std::uint32_t Kind;
    std::uint8_t Pad4C[0x1e0]; float RandomDelay; std::uint32_t Delay;
    std::uint8_t Pad234[0x21c]; game_stl::String AbilityName;
};
static_assert(offsetof(HardpointType_ZM, Kind)==0x48);
static_assert(offsetof(HardpointType_ZM, RandomDelay)==0x22c);
static_assert(offsetof(HardpointType_ZM, Delay)==0x230);
static_assert(offsetof(HardpointType_ZM, AbilityName)==0x450);
// HardPointClass (RTTI 0x140865de8), exact fields initialized by its constructor.
struct Hardpoint_ZM {
    void* VTable; void* Link; Object_ZM* Owner; std::uint32_t Index; std::uint8_t Pad1C[4];
    HardpointType_ZM* Type; float Value; std::int32_t Bones[5];
    std::uint64_t State40, State48, State50;
    std::uint32_t RandomDelay, Delay, Frame, State64, StartFrame;
    std::uint8_t Enabled, Flag6D, Flag6E, Flag6F;
    DynamicVectorClass<std::int32_t> BonesVector;
    void* State88; std::int32_t Indices90[3]; float Position9C[3];
    void* StateA8; std::uint64_t StateB0; std::uint32_t StateB8; std::uint8_t PadBC[4];
    void* StateC0; std::int32_t IndexC8; std::uint32_t StateCC; std::uint8_t FlagD0;
};
static_assert(offsetof(Hardpoint_ZM, Owner)==0x10);
static_assert(offsetof(Hardpoint_ZM, Index)==0x18);
static_assert(offsetof(Hardpoint_ZM, Type)==0x20);
static_assert(offsetof(Hardpoint_ZM, Value)==0x28);
static_assert(offsetof(Hardpoint_ZM, Bones)==0x2c);
static_assert(offsetof(Hardpoint_ZM, State40)==0x40);
static_assert(offsetof(Hardpoint_ZM, State48)==0x48);
static_assert(offsetof(Hardpoint_ZM, State50)==0x50);
static_assert(offsetof(Hardpoint_ZM, RandomDelay)==0x58);
static_assert(offsetof(Hardpoint_ZM, Delay)==0x5c);
static_assert(offsetof(Hardpoint_ZM, Frame)==0x60);
static_assert(offsetof(Hardpoint_ZM, State64)==0x64);
static_assert(offsetof(Hardpoint_ZM, StartFrame)==0x68);
static_assert(offsetof(Hardpoint_ZM, Enabled)==0x6c);
static_assert(offsetof(Hardpoint_ZM, Flag6E)==0x6e);
static_assert(offsetof(Hardpoint_ZM, BonesVector)==0x70);
static_assert(offsetof(Hardpoint_ZM, State88)==0x88);
static_assert(offsetof(Hardpoint_ZM, Indices90)==0x90);
static_assert(offsetof(Hardpoint_ZM, Position9C)==0x9c);
static_assert(offsetof(Hardpoint_ZM, StateA8)==0xa8);
static_assert(offsetof(Hardpoint_ZM, StateB0)==0xb0);
static_assert(offsetof(Hardpoint_ZM, StateB8)==0xb8);
static_assert(offsetof(Hardpoint_ZM, StateC0)==0xc0);
static_assert(offsetof(Hardpoint_ZM, IndexC8)==0xc8);
static_assert(offsetof(Hardpoint_ZM, StateCC)==0xcc);
static_assert(offsetof(Hardpoint_ZM, FlagD0)==0xd0);
struct AbilityEvent_ZM {
    std::uint8_t Pad00[0x24]; std::int32_t Player;
    std::uint8_t Pad28[0x20]; std::uint32_t Objects[127];
    std::int32_t Count, Ability; std::uint8_t Enabled; std::uint8_t Pad24D[3];
    float Position[3]; std::uint8_t PlaySound, FailureSound; std::uint8_t Pad25E[2]; std::uint32_t Argument;
};
static_assert(offsetof(AbilityEvent_ZM, Player)==0x24);
static_assert(offsetof(AbilityEvent_ZM, Objects)==0x48);
static_assert(offsetof(AbilityEvent_ZM, Count)==0x244);
static_assert(offsetof(AbilityEvent_ZM, Ability)==0x248);
static_assert(offsetof(AbilityEvent_ZM, Enabled)==0x24c);
static_assert(offsetof(AbilityEvent_ZM, Position)==0x250);
static_assert(offsetof(AbilityEvent_ZM, PlaySound)==0x25c);
static_assert(offsetof(AbilityEvent_ZM, FailureSound)==0x25d);
static_assert(offsetof(AbilityEvent_ZM, Argument)==0x260);
struct SoundEntry_ZM { void* Sound; std::uint64_t Unknown08; };
struct PlayerSounds_ZM { std::uint8_t Pad00[0x7a0]; SoundEntry_ZM Enable[77], Disable[77], FriendlyEnable[77], FriendlyDisable[77]; };
static_assert(offsetof(PlayerSounds_ZM, Enable)==0x7a0);
static_assert(offsetof(PlayerSounds_ZM, Disable)==0xc70);
static_assert(offsetof(PlayerSounds_ZM, FriendlyEnable)==0x1140);
static_assert(offsetof(PlayerSounds_ZM, FriendlyDisable)==0x1610);
struct Player_ZM { std::uint8_t Pad00[0x68]; PlayerSounds_ZM* Sounds; };
static_assert(offsetof(Player_ZM, Sounds)==0x68);
template<class Fn> Fn Slot_ZM(void* object, std::size_t slot) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]); }
Game_ZM* Game_ZM_Pointer() { return *engine::modes::Manager_Field<Game_ZM*,0x38>(); }
bool Active_Ability_Kind_ZM(std::uint32_t kind) { return (kind>=1 && kind<=5) || kind==12; }
// Byte flags covered by the shared header's dwords, accessed separately in the originals.
struct ObjectByteFlags_ZM {
    std::uint8_t Pad00[0x39c];std::uint8_t Flag39C,Flag39D,Registered,Visible;
    std::uint8_t Flags[5];std::uint8_t Flag3A5,Flag3A6,Flag3A7;
};
static_assert(offsetof(ObjectByteFlags_ZM,Registered)==0x39e);
static_assert(offsetof(ObjectByteFlags_ZM,Visible)==0x39f);
static_assert(offsetof(ObjectByteFlags_ZM,Flags)==0x3a0);
void Clear_Object_Data_ZM(GameObjectClass* o) {
    o->LocomotorData=nullptr;o->SelectionData=nullptr;o->PlanetaryData=nullptr;o->FleetData=nullptr;
    o->TransportData=nullptr;o->ProductionData=nullptr;o->IdleData=nullptr;o->SquadLeaderData=nullptr;
    o->ProjectileData=nullptr;o->TacticalCombatantData=nullptr;o->FlagshipData=nullptr;o->SpecialAbilityData=nullptr;
    o->AIData=nullptr;o->TeamData=nullptr;o->SpawnSquadronData=nullptr;o->SpawnIndigenousUnitsData=nullptr;
    o->AmbientSFXData=nullptr;o->DebrisData=nullptr;o->TacticalUnderConstructionData=nullptr;o->TacticalSellData=nullptr;
    o->TacticalSuperWeaponData=nullptr;o->TacticalBuildObjectsData=nullptr;o->SpecialWeaponData=nullptr;
    o->TelekinesisData=nullptr;o->EarthquakeData=nullptr;o->VehicleThiefData=nullptr;o->DemolitionData=nullptr;
    o->BombData=nullptr;o->CashPointData=nullptr;o->CapturePointData=nullptr;o->DamageTrackingData=nullptr;
    o->LightEffectData=nullptr;o->GUIData=nullptr;o->MarkerData=nullptr;o->HintData=nullptr;
    o->BaseShieldData=nullptr;o->DeathData=nullptr;o->LureData=nullptr;o->AbilityCountdownData=nullptr;
    o->AffectedByShieldData=nullptr;o->BarrageAreaData=nullptr;o->DeployTroopersData=nullptr;o->InvulnerableData=nullptr;
    o->RadarMapData=nullptr;o->LandObstacleData=nullptr;o->GarrisonData=nullptr;o->InfectionData=nullptr;
    o->ProximityMineData=nullptr;o->BuzzDroidsData=nullptr;o->CorruptSystemsData=nullptr;o->DynamicTransformData=nullptr;
}
struct BehaviorList_ZM {void** Data;std::uint64_t Unknown08;std::int8_t Count;std::uint8_t Pad11[7];};
static_assert(offsetof(BehaviorList_ZM,Count)==0x10);static_assert(sizeof(BehaviorList_ZM)==0x18);
struct AbilityDefinition_ZM {void* VTable;void* RefVTable;std::uint64_t Unknown10;std::int32_t Ability;std::uint8_t Pad1C[0x230];std::uint8_t AutoFire;};
static_assert(offsetof(AbilityDefinition_ZM,RefVTable)==8);static_assert(offsetof(AbilityDefinition_ZM,Ability)==0x18);static_assert(offsetof(AbilityDefinition_ZM,AutoFire)==0x24c);
struct ObjectTypeInit_ZM {
    std::uint8_t Pad00[0x23];std::uint8_t HasText;std::uint8_t Pad24[0xb];std::uint8_t AlwaysUpdate;
    std::uint8_t Pad30[0x56];std::uint8_t ModelFlag;std::uint8_t Pad87[0x649];
    BehaviorList_ZM Common, Land, Space, Strategic;
    std::uint8_t Pad730[0x6cc];float HeightAdjust;std::uint8_t PadE00[0x38];HardpointType_ZM** Hardpoints;std::int32_t HardpointCount;
    std::uint8_t PadE44[0xc6c];AbilityDefinition_ZM** AbilityBegin;AbilityDefinition_ZM** AbilityEnd;
    std::uint8_t Pad1AC0[0x18];game_stl::String Script;
    std::uint8_t Pad1AF8[0x8f4];float ParentCounter;
};
static_assert(offsetof(ObjectTypeInit_ZM,HasText)==0x23);static_assert(offsetof(ObjectTypeInit_ZM,AlwaysUpdate)==0x2f);
static_assert(offsetof(ObjectTypeInit_ZM,ModelFlag)==0x86);
static_assert(offsetof(ObjectTypeInit_ZM,Common)==0x6d0);static_assert(offsetof(ObjectTypeInit_ZM,Land)==0x6e8);
static_assert(offsetof(ObjectTypeInit_ZM,Space)==0x700);static_assert(offsetof(ObjectTypeInit_ZM,Strategic)==0x718);
static_assert(offsetof(ObjectTypeInit_ZM,HeightAdjust)==0xdfc);static_assert(offsetof(ObjectTypeInit_ZM,Hardpoints)==0xe38);static_assert(offsetof(ObjectTypeInit_ZM,HardpointCount)==0xe40);
static_assert(offsetof(ObjectTypeInit_ZM,AbilityBegin)==0x1ab0);static_assert(offsetof(ObjectTypeInit_ZM,AbilityEnd)==0x1ab8);
static_assert(offsetof(ObjectTypeInit_ZM,Script)==0x1ad8);static_assert(offsetof(ObjectTypeInit_ZM,ParentCounter)==0x23ec);
struct Mode_ZM {std::uint8_t Pad00[0x20];void* Game;};static_assert(offsetof(Mode_ZM,Game)==0x20);
struct RefMember40_ZM {std::uint8_t Pad00[0x40];void* RefVTable;};static_assert(offsetof(RefMember40_ZM,RefVTable)==0x40);
struct ModelState_ZM {std::uint8_t Pad00[0x88];std::int32_t Index;};static_assert(offsetof(ModelState_ZM,Index)==0x88);
struct HardpointNames_ZM {std::uint8_t Pad00[0x80];game_stl::String Bone;std::uint8_t PadA0[0x40];game_stl::String HideBone,AltBone;std::uint8_t Pad120[0x60];game_stl::String Muzzle,FireBone;};
static_assert(offsetof(HardpointNames_ZM,Bone)==0x80);static_assert(offsetof(HardpointNames_ZM,HideBone)==0xe0);static_assert(offsetof(HardpointNames_ZM,AltBone)==0x100);static_assert(offsetof(HardpointNames_ZM,Muzzle)==0x180);static_assert(offsetof(HardpointNames_ZM,FireBone)==0x1a0);
void Free_Dynamic_Buffer_ZM(DynamicVectorClass<void*>* v) {
    if(v->IsAllocated){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v->Vector);}
    else game_stl::Game_Delete(v->Vector,0);
}
}

namespace leaf {
void* Allocate_Named_Lua_Script_ZM(const void* name) {
    const auto previous=engine::lua::Capture_Script_Registration_For_ID(engine::lua::Next_Script_ID());
    auto* result=static_cast<Script_ZM*>(engine::lua::New_Script());
    // Keep an external reference while failure cleanup closes the self userdata.
    auto* held=reinterpret_cast<luascript::LuaVar*>(result);held->AddRef();
    try {
        engine::lua::Assign_Module_Stem(&result->Name,static_cast<const game_stl::String*>(name));
        Find_Lua_Script_File_TN(&result->Name,&result->Filename);
    } catch(...) {
        // Unpublished factory failure: close without allocating shutdown keys or
        // issuing successful-lifetime callbacks while the allocator is failing.
        engine::lua::Destroy_Partial_Script(result,previous);
        game_stl::Game_Delete(result,0x138);throw;
    }
    held->Release();
    return result;
}
REIMPL_REPLACE(0x1402440f0,leaf::Allocate_Named_Lua_Script_ZM);

void Dispatch_Unit_Ability_Event_ZM(void* self) {
    auto* event=static_cast<AbilityEvent_ZM*>(self);
    if(event->Count==0) return;
    static const bool mixed=engine::development::Background()&&engine::development::Environment("EAW_FORK_MIXED_FLEET")=="1";
    const bool trace=mixed&&event->Player==0;
    static const bool suite=engine::development::Background()&&
        engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
    if(suite){
        std::fprintf(stderr,"Fork suite event: frame=%d player=%d ability=%d enable=%u count=%d target=%u\n",
                     Game_ZM_Pointer()->Frame,event->Player,event->Ability,unsigned(event->Enabled),event->Count,event->Argument);
        std::fflush(stderr);
    }
    if(trace){
        std::fprintf(stderr,"Fork mixed event: ability=%d enabled=%u count=%d\n",event->Ability,unsigned(event->Enabled),event->Count);
        std::fflush(stderr);
    }
    for(std::int32_t i=0;i<3;++i) event->Position[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Position[i],i+1);
    bool success=false;
    if(event->Ability>0 && event->Ability<77 && event->Count!=0) {
        for(std::int32_t i=0;i<event->Count;++i) {
            if(trace){
                std::fprintf(stderr,"Fork mixed candidate: actor=%u\n",event->Objects[i]);
                std::fflush(stderr);
            }
            auto* object=static_cast<Object_ZM*>(collision::Find_Object_By_Id(Game_ZM_Pointer()->Registry,event->Objects[i]));
            if(suite){
                std::fprintf(stderr,"Fork suite recipient: frame=%d ability=%d actor=%u owner=%d type=%s\n",
                    Game_ZM_Pointer()->Frame,event->Ability,event->Objects[i],object?object->OwnerIndex:-1,
                    object&&object->Type?static_cast<Type_ZM*>(object->Type)->Name.c_str():"-");
                std::fflush(stderr);
            }
            if(!object) { success=false; break; }
            if(!Can_Perform_Object_Action_VN(object,event->Ability,event->Enabled,event->Enabled)) continue;
            const std::uint8_t enabled=event->Enabled;
            if(static_cast<std::uint8_t>(Is_Unit_Ability_Enabled_VU(object,event->Ability,1))==enabled) continue;
            if(enabled && object->SpecialAbilityBehavior!=-1) {
                // GameObjectClass slot 2, signature from call site 0x1404303d7: rcx receiver, edx behavior id.
                void* behavior=Slot_ZM<void*(*)(void*,std::uint32_t)>(object,2)(object,0x46);
                if(!behavior) {success=true; break;}
                if(!Slot_Value_Nonpositive(behavior,event->Ability)) continue;
            }
            float position[3]={event->Position[0],event->Position[1],event->Position[2]};
            const bool applied=(::leaf::Perform_Ability_ZH(object,event->Ability,event->Enabled,position,
                event->Player,static_cast<std::int32_t>(event->Argument)) & 0xffu) != 0;
            if(trace){
                std::fprintf(stderr,"Fork mixed dispatch: actor=%u applied=%u\n",event->Objects[i],unsigned(applied));
                std::fflush(stderr);
            }
            if(suite){
                // This point can only be reached after action, state and recharge checks.
                std::fprintf(stderr,"Fork suite dispatch: frame=%d ability=%d actor=%u eligible=1 applied=%u\n",
                    Game_ZM_Pointer()->Frame,event->Ability,event->Objects[i],unsigned(applied));
                std::fflush(stderr);
            }
            success=applied || success;
        }
    }
    void* sound;
    if(success) {
        if(!event->PlaySound) return;
        auto* player=static_cast<Player_ZM*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),event->Player));
        PlayerSounds_ZM* sounds=player->Sounds;
        if(!sounds || *engine::modes::Manager_Field<std::uint8_t,0x1e4>()) return;
        if(event->Enabled==1) {
            if(!sounds->Enable[event->Ability].Sound) return;
            const bool friendly=reimpl::original<bool(*)(void*,std::int32_t)>(0x1402824d0)(Current_Pointer(::players::Primary_Field<void>()),event->Player);
            sound=(friendly?sounds->FriendlyEnable:sounds->Enable)[event->Ability].Sound;
        } else {
            if(!sounds->Disable[event->Ability].Sound) return;
            const bool friendly=reimpl::original<bool(*)(void*,std::int32_t)>(0x1402824d0)(Current_Pointer(::players::Primary_Field<void>()),event->Player);
            sound=(friendly?sounds->FriendlyDisable:sounds->Disable)[event->Ability].Sound;
        }
    } else {
        if(!event->PlaySound || !event->FailureSound || Current_Pointer_Field_4C(::players::Primary_Field<void>())!=event->Player) return;
        sound=*audio::Audio_Constants_Field<void*,0x68>();
    }
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
}
REIMPL_REPLACE(0x140430270,leaf::Dispatch_Unit_Ability_Event_ZM);

void Disable_Gravity_Well_ZM(void* object) {
    // The initializer only reads ActiveCount and copies IDs from Vector.
    // Both the borrowed object list and the native event die after dispatch.
    SetUnitAbilityModeEventClass event;
    event.Flag_24c=0;
    DynamicVectorClass<void*> objects{nullptr,&object,1,1,0};
    float position[3]={0,0,0};
    Initialize_Object_Command_BU(&event,&objects,3,static_cast<Object_ZM*>(object)->OwnerIndex,position,1,0x3fffff);
    event.Execute();
    static_cast<Object_ZM*>(object)->GravityDisabled=1;
    if(engine::application::Base_Title())
        std::fprintf(stderr,"Fork gravity hardpoint disabled: actor=%d owner=%d count=%d ability=%d enable=%u\n",
            event.Entries_48[0],event.PlayerID,event.Field_244,event.Field_248,unsigned(event.Flag_24c));
}
REIMPL_REPLACE(0x1403a88a0,leaf::Disable_Gravity_Well_ZM);

void Toggle_Named_Special_Ability_ZM(void* self,const char* name,std::uint8_t toggle) {
    if(!name || !*name) return;
    auto* manager=static_cast<AbilityManager_ZM*>(self);
    Type_ZM* type=manager->Type; Ability_ZM* ability=nullptr;
    for(Ability_ZM** it=type->AbilitiesBegin;it!=type->AbilitiesEnd;++it) if(*it && foundation::Compare_Case_Insensitive(name,(*it)->Name.c_str())==0) {ability=*it;break;}
    const auto state=static_cast<std::uint32_t>(Query_Event_State_UB(self,ability));
    if((toggle==1 && state!=0) || (toggle==0 && state!=1) || !ability) return;
    if(state==1) {
        if(Check_Mode_Filter_PN(self,ability,nullptr)&0xff) {
            // signature from call site 0x14037dfcf: rcx only; eax count.
            if(Slot_ZM<std::int32_t(*)(void*)>(ability,3)(ability)>0) reimpl::original<void(*)(void*,void*)>(0x14037d660)(self,ability);
        }
        // signature from call site 0x14037dfeb: rcx ability, rdx owner.
        Slot_ZM<void(*)(void*,void*)>(ability,14)(ability,manager->Object);
        if((Check_Mode_Filter_PN(self,ability,nullptr)&0xff) && Active_Ability_Kind_ZM(ability->Kind) && manager->Object && manager->Type && manager->Disabled!=1) {
            std::uint8_t enabled=0;
            Execute_Special_Ability_NY(ability,manager->Object,nullptr,nullptr,&enabled);
            if(enabled==1) {
                // signature from call site 0x14037e06b: rcx only, xmm0 multiplier.
                float multiplier=Slot_ZM<float(*)(void*)>(ability,12)(ability);
                reimpl::original<bool(*)(void*,void*,float,std::uint8_t)>(0x14048eb10)(manager->Object,nullptr,multiplier,1);
                reimpl::original<void(*)(void*)>(0x14048cf20)(manager->Object);
            }
        }
    } else if(state==0) {
        // signature from call site 0x14037e0aa: rcx ability, rdx owner, r8d=1.
        Slot_ZM<void(*)(void*,void*,std::uint32_t)>(ability,15)(ability,manager->Object,1);
        Erase_Named_Record_KY(self,ability);
    }
}
REIMPL_REPLACE(0x14037df00,leaf::Toggle_Named_Special_Ability_ZM);

bool Set_Type_Special_Ability_ZM(void* self,void* type,const void* name,std::uint8_t flag) {
    struct OwnerFlags_ZM { std::uint8_t Pad00[0x378]; std::uint8_t Flags[0x20]; };
    static_assert(offsetof(OwnerFlags_ZM,Flags)==0x378);
    if(!Set_Named_Type_Flag_TH(static_cast<OwnerFlags_ZM*>(self)->Flags,type,name,flag)) return false;
    auto* objects=reimpl::original<DynamicVectorClass<Object_ZM*>*(*)(void*,void*)>(0x1402aa300)(Game_ZM_Pointer()->Registry,nullptr);
    if(objects) for(std::int32_t i=0;i<objects->ActiveCount;++i) {
        Object_ZM* object=objects->Vector[i];
        if(object && object->Type==type && collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex)==self && object->AbilityManager) {
            struct ManagerBase_ZM { std::uint8_t Pad00[8]; AbilityManager_ZM Manager; };
            static_assert(offsetof(ManagerBase_ZM,Manager)==8);
            Toggle_Named_Special_Ability_ZM(&static_cast<ManagerBase_ZM*>(object->AbilityManager)->Manager,static_cast<const game_stl::String*>(name)->c_str(),flag);
        }
    }
    return true;
}
REIMPL_REPLACE(0x140288890,leaf::Set_Type_Special_Ability_ZM);

std::uint32_t Set_Hardpoint_Special_Ability_ZM(void* self,std::uint8_t enabled) {
    auto* hardpoint=static_cast<Hardpoint_ZM*>(self);
    if(hardpoint->Owner->Flags&0x80) return 0;
    game_stl::String name;
    Copy_String_Construct(&name,&hardpoint->Type->AbilityName);
    bool result=false;
    if(name.Size) {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),hardpoint->Owner->OwnerIndex);
        if(player) {
            result=Set_Type_Special_Ability_ZM(player,hardpoint->Owner->Type,&name,enabled^1);
            if(!result) Debug_Printf("Hardpoint '%s' failed to %s special ability '%s' on objects of its owner's type '%s'\012",hardpoint->Type->Name.c_str(),enabled ? "enable" : "disable",name.c_str(),static_cast<Type_ZM*>(hardpoint->Owner->Type)->Name.c_str());
        }
    }
    game_stl::Tidy(&name);
    return result;
}
REIMPL_REPLACE(0x140384bb0,leaf::Set_Hardpoint_Special_Ability_ZM);

void* Construct_Hardpoint_ZM(void* self,void* owner,std::uint32_t index,void* type,float value) {
    auto* hp=static_cast<Hardpoint_ZM*>(self);
    hp->Type=static_cast<HardpointType_ZM*>(type);
    hp->State40=hp->State48=hp->State50=0;
    hp->RandomDelay=hp->Delay=hp->Frame=hp->State64=hp->StartFrame=0;
    hp->Enabled=1;hp->Flag6D=hp->Flag6E=hp->Flag6F=0;
    hp->BonesVector.Vector=nullptr;hp->BonesVector.ActiveCount=0;hp->BonesVector.VectorMax=0;hp->BonesVector.IsAllocated=-1;
    gameobject::Install_Hardpoint_Table(hp);engine::modes::Install_Vector_Table(&hp->BonesVector,engine::modes::Vector_Kind::Indices);
    hp->Value=value;hp->Owner=static_cast<Object_ZM*>(owner);hp->Index=index;hp->Link=nullptr;
    for(auto& bone:hp->Bones) bone=-1;
    hp->Position9C[0]=hp->Position9C[1]=hp->Position9C[2]=0;
    hp->StateB0=0;hp->StateB8=0;hp->State88=nullptr;
    for(auto& i:hp->Indices90)i=-1;
    hp->StateA8=nullptr;hp->StateC0=nullptr;hp->IndexC8=-1;hp->StateCC=0;hp->FlagD0=0;
    const float delay=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*hp->Type->RandomDelay;
    hp->RandomDelay=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(delay))));
    auto* game=Game_ZM_Pointer();hp->StartFrame=game?game->Frame:0;
    hp->Delay=hp->Type->Delay;
    game=Game_ZM_Pointer();hp->Frame=game?game->Frame:0;
    hp->State40=hp->State48=hp->State50=0;hp->Enabled=1;hp->Flag6D=0;
    if(!hp->Flag6E && hp->Type->Kind==11) Set_Hardpoint_Special_Ability_ZM(self,1);
    Apply_Named_Bone_Z_Rotation_CQ(self);
    return self;
}
REIMPL_REPLACE(0x140381a90,leaf::Construct_Hardpoint_ZM);

void Initialize_Special_Abilities_ZM(void* self,void* object,std::uint8_t loading,std::uint8_t refresh,void* mode) {
    if(!object || !mode) return;
    auto* manager=static_cast<AbilityManager_ZM*>(self);auto* obj=static_cast<Object_ZM*>(object);
    manager->Object=obj;manager->Type=static_cast<Type_ZM*>(obj->Type);
    Type_ZM* type=manager->Type;
    if(!type || (obj->Flags&0x80))return;
    const bool reset=!loading || refresh==1;
    for(Ability_ZM** it=type->AbilitiesBegin;it!=type->AbilitiesEnd;++it) {
        Ability_ZM* ability=*it;
        if(!ability || static_cast<std::uint32_t>(Query_Event_State_UB(self,ability))!=1)continue;
        if(reset && (Check_Mode_Filter_PN(self,ability,mode)&0xff)) {
            // signature from call sites 0x14037c12d/13a: rcx only, eax count (queried twice).
            if(Slot_ZM<std::int32_t(*)(void*)>(ability,3)(ability)>0) {
                const auto count=Slot_ZM<std::int32_t(*)(void*)>(ability,3)(ability);
                if(count>0) {
                    auto* game=Game_ZM_Pointer();std::int32_t start=game?game->Frame:0;if(start<0)start=0;
                    Set_Event_Value_UB(self,ability,foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),start,static_cast<std::int32_t>(static_cast<std::uint32_t>(start)+count)));
                }
            }
        }
        // signature from call site 0x14037c17e: rcx ability, rdx object.
        Slot_ZM<void(*)(void*,void*)>(ability,14)(ability,object);
        if((Check_Mode_Filter_PN(self,ability,mode)&0xff) && Active_Ability_Kind_ZM(ability->Kind) && manager->Object && manager->Type && manager->Disabled!=1) {
            std::uint8_t enabled=0;Execute_Special_Ability_NY(ability,manager->Object,nullptr,nullptr,&enabled);
            if(enabled==1) {
                // signature from call site 0x14037c1ec: rcx only; xmm0 multiplier.
                float multiplier=Slot_ZM<float(*)(void*)>(ability,12)(ability);
                reimpl::original<bool(*)(void*,void*,float,std::uint8_t)>(0x14048eb10)(manager->Object,nullptr,multiplier,1);
                reimpl::original<void(*)(void*)>(0x14048cf20)(manager->Object);
            }
        }
    }
}
REIMPL_REPLACE(0x14037c050,leaf::Initialize_Special_Abilities_ZM);

std::uint32_t Prompt_Lua_Error_Reload_ZM(void* state) {
    if(!engine::lua::Callbacks().Error) return 0;
    const auto count=lua_gettop(static_cast<lua50::lua_State*>(state));
    const char* error=nullptr;
    for(std::int32_t i=1;i<=count;++i) {
        error=lua_tostring(static_cast<lua50::lua_State*>(state),i);
        if(error) {
            Print_Lua_Callstack_UR(state,0);
            game_stl::String text;
            text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(0x2010));text.Size=0;text.Capacity=0x200f;text.Pointer[0]=0;
            Format_String_UA(&text,"LuaScriptClass::ERROR -- %s",error);
            // signature from call site 0x140246bac: rcx formatted string, no other defined argument.
            (engine::lua::Callbacks().Error)(text.c_str());
            if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
        }
    }
    struct LuaExtra_ZM { std::uint8_t Pad00[0x38]; Script_ZM* Script; };
    static_assert(offsetof(LuaExtra_ZM,Script)==0x38);
    if(count>0 && error) {
        Debug_Printf("LuaScriptClass::ALERT -- %s\012",error);
        auto* extra=reinterpret_cast<LuaExtra_ZM*>(Lua_Get_File_Hooks(static_cast<lua50::lua_State*>(state)));
        Script_ZM* script=extra?extra->Script:nullptr;
        Assign_String_TA(&script->Error,error,std::strlen(error));
    }
    auto* extra=reinterpret_cast<LuaExtra_ZM*>(Lua_Get_File_Hooks(static_cast<lua50::lua_State*>(state)));
    Script_ZM* script=extra?extra->Script:nullptr;
    game_stl::String message;
    message.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(0x2010));message.Size=0;message.Capacity=0x200f;message.Pointer[0]=0;
    Format_String_UA(&message,"LuaScript Error in %s.lua!\012\012%s",script->Name.c_str(),script->Error.c_str());
    constexpr char question[]="\n\nDo you wish to reload the script now?";
    static_assert(sizeof(question)-1==0x27);
    if(message.Capacity-message.Size<0x27) Grow_String_Append_SW(&message,0x27,0,question,0x27);
    else {char* end=const_cast<char*>(message.c_str())+message.Size;message.Size+=0x27;std::memmove(end,question,0x27);end[0x27]=0;}
    script->Error.Size=0;const_cast<char*>(script->Error.c_str())[0]=0;
    // Rule 8: popup logger's volatile r8/r9 are don't-care and are passed as zero.
    const auto answer=reimpl::original<std::int32_t(*)(const char*,std::uint32_t,std::uintptr_t,std::uintptr_t)>(0x140214a10)(message.c_str(),4,0,0);
    if(message.Capacity>=16)game_stl::Deallocate_Bytes(message.Pointer,message.Capacity+1);
    return answer==6;
}
REIMPL_REPLACE(0x140246ad0,leaf::Prompt_Lua_Error_Reload_ZM);

std::uint32_t Require_Lua_Script_ZM(void* self,const void* name) {
    auto* script=static_cast<Script_ZM*>(self);auto* filename=static_cast<const game_stl::String*>(name);
    game_stl::String command{};command.Capacity=15;
    return engine::lua::With_Cleanup(&command,engine::lua::Tidy_String,[&]() -> std::uint32_t {
        Assign_String_TA(&command,"require (\"",10);
        auto append=[&](const char* text,std::uint64_t length){
            if(command.Capacity-command.Size<length)Grow_String_Append_SW(&command,length,0,text,length);
            else {char* end=const_cast<char*>(command.c_str())+command.Size;command.Size+=length;std::memmove(end,text,length);end[length]=0;}
        };
        append(filename->c_str(),filename->Size);append("\")\n",3);
        std::int32_t status;
        engine::lua::With_Target_Recovery(static_cast<lua50::lua_State*>(script->State),[&]{status=dostring(static_cast<lua50::lua_State*>(script->State),command.c_str());});
        if(status!=0)return Prompt_Lua_Error_Reload_ZM(script->State)==1?Require_Lua_Script_ZM(self,name):0;
        if(engine::lua::Callbacks().Files) {
            game_stl::Vector<game_stl::String> filenames{};
            engine::lua::With_Cleanup(&filenames,Tidy_Script_Filenames_ZM,[&]{
                Collect_Loaded_Script_Filenames_UN(self,&filenames);
                for(std::int32_t i=0;i<static_cast<std::int32_t>(filenames.Last-filenames.First);++i)
                    (engine::lua::Callbacks().Files)(filenames.First[i].c_str());
            });
        }
        return 1;
    });
}
REIMPL_REPLACE(0x140245f80,leaf::Require_Lua_Script_ZM);

bool Load_Named_Lua_Script_ZM(void* self,const void* name) {
    auto* script=static_cast<Script_ZM*>(self);
    engine::lua::Assign_Module_Stem(&script->Name,static_cast<const game_stl::String*>(name));
    if(!Require_Lua_Script_ZM(self,name))return false;
    Release_Slot_Objects(self);Find_Lua_Script_File_TN(&script->Name,&script->Filename);
    auto* state=static_cast<lua50::lua_State*>(script->State);
    engine::lua::With_Target_Recovery(state,[&]{
        lua_pushstring(state,"ScriptShouldCRC");lua_gettable(state,lua50::LUA_GLOBALSINDEX);
        auto* value=static_cast<luascript::LuaVar*>(Read_Lua_Value_YJ(state,0,1,0));
        if(value)value->AddRef();
        luascript::LuaVar* boolean=nullptr;
        engine::lua::With_Reference(boolean,[&]{
            engine::lua::With_Reference(value,[&]{
                if(value && luascript::Is_Kind_Of(value,luascript::type_info::kLuaBool)){value->AddRef();boolean=value;}
            });
            if(boolean)script->ShouldCRC=static_cast<luascript::LuaBool*>(boolean)->Value;
            if(void* observer=engine::lua::Script_Debug_Observer()) {
                // Slot 6 receives the loaded Script after CRC publication.
                Slot_ZM<void(*)(void*,void*)>(observer,6)(observer,self);
            }
        });
    });
    return true;
}
REIMPL_REPLACE(0x140245e30,leaf::Load_Named_Lua_Script_ZM);

void** Acquire_Pooled_Lua_Script_ZM(void** output,const void* name,std::uint8_t discard) {
    return engine::lua::Acquire_Named_Script(output,*static_cast<const game_stl::String*>(name),discard);
}
REIMPL_REPLACE(0x140244170,leaf::Acquire_Pooled_Lua_Script_ZM);

bool Attach_Object_Lua_Script_ZM(void* self,const char* name,std::uint8_t deferred) {
    auto* object=static_cast<GameObjectClass*>(self);
    game_stl::String text;text.Pointer=nullptr;text.Size=0;text.Capacity=15;Assign_String_TA(&text,name,std::strlen(name));
    if(deferred) {
        void* script=Allocate_Named_Lua_Script_ZM(&text);
        void* previous=reinterpret_cast<void*>(object->Unknown2D8);
        if(previous!=script){if(previous)Slot_ZM<void(*)(void*)>(previous,1)(previous);object->Unknown2D8=reinterpret_cast<std::uintptr_t>(script);if(script)Slot_ZM<void(*)(void*)>(script,0)(script);}
        game_stl::Tidy(&text);
        Register_Script_Builtins_XB(reinterpret_cast<void*>(object->Unknown2D8));Register_Game_Lua_Commands_XC(reinterpret_cast<void*>(object->Unknown2D8));
    } else {
        void* acquired;void** result=Acquire_Pooled_Lua_Script_ZM(&acquired,&text,0);
        void* old=reinterpret_cast<void*>(object->Unknown2D8);void* script=*result;
        // LuaScriptClass refcount slots 0/1, signatures from 0x14038d04c/61/70.
        if(old!=script){if(old){Slot_ZM<void(*)(void*)>(old,1)(old);script=*result;}object->Unknown2D8=reinterpret_cast<std::uintptr_t>(script);if(script)Slot_ZM<void(*)(void*)>(script,0)(script);}
        if(acquired)Slot_ZM<void(*)(void*)>(acquired,1)(acquired);
        game_stl::Tidy(&text);
        if(!object->Unknown2D8)return false;
        Register_Script_Builtins_XB(reinterpret_cast<void*>(object->Unknown2D8));Register_Game_Lua_Commands_XC(reinterpret_cast<void*>(object->Unknown2D8));
        if(reinterpret_cast<Script_ZM*>(object->Unknown2D8)->Pooled) {
            Invoke_Named_Callback_YW(reinterpret_cast<void*>(object->Unknown2D8),&acquired,engine::lua::callback_names::Base_Definitions,nullptr,0);
            if(acquired)Slot_ZM<void(*)(void*)>(acquired,1)(acquired);
        }
        Create_Script_Thread_YV(reinterpret_cast<void*>(object->Unknown2D8),engine::lua::callback_names::Main,nullptr,0);
        void* wrapper=Wrap_Game_Object_RP(self,reinterpret_cast<void*>(object->Unknown2D8),1);
        Forward_Object58_Two_Pointers_Entry(reinterpret_cast<void*>(object->Unknown2D8),wrapper,const_cast<char*>(engine::lua::binding_names::Object));
    }
    struct ObjectFlags {std::uint8_t Pad00[0x39e];std::uint8_t Registered;};static_assert(offsetof(ObjectFlags,Registered)==0x39e);
    if(!static_cast<ObjectFlags*>(self)->Registered){Add_Item_To_Set_E8(object->Mode,self);static_cast<ObjectFlags*>(self)->Registered=1;}
    return true;
}
REIMPL_REPLACE(0x14038cf30,leaf::Attach_Object_Lua_Script_ZM);

void Update_Hardpoint_Effects_ZM(void* self,std::uint8_t enabled,std::uint8_t destroyed) {
    auto* hp=static_cast<Hardpoint_ZM*>(self);
    const auto kind=hp->Type->Kind;
    const char* status=(destroyed?"destroyed":"disabled");
    auto disableAbility=[&](std::int32_t ability){if(Is_Unit_Ability_Enabled_VU(hp->Owner,ability,1)){float position[3]={0,0,0};::leaf::Perform_Ability_ZH(hp->Owner,ability,0,position,-1,0x3fffff);}};
    if(kind==0) {
        if(enabled==1)reimpl::original<void(*)(void*)>(0x140393980)(hp->Owner);
        else {
            const auto remaining=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140397c10)(hp->Owner,0);
            if(remaining>0)Debug_Printf("*** Hard point %s: Engines not off-line.  %d remain. ***\012",status,remaining);
            else {reimpl::original<void(*)(void*,std::uint8_t,float)>(0x1403924f0)(hp->Owner,destroyed,-1.0f);disableAbility(9);disableAbility(43);}
        }
    } else if(kind==1) {
        // GameObjectClass slot 2, signature from call site 0x140384e3e: rcx owner, edx behavior.
        void* behavior=Slot_ZM<void*(*)(void*,std::uint32_t)>(hp->Owner,2)(hp->Owner,16);
        if(enabled==1) {if(behavior)reimpl::original<void(*)(void*,void*)>(0x140549590)(behavior,hp->Owner);}
        else {
            const auto remaining=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140397c10)(hp->Owner,1);
            if(remaining>0)Debug_Printf("*** Hard point %s: Shields not off-line.  %d remain. ***\012",status,remaining);
            else {Debug_Printf("*** Hard point %s: Shields off-line ***\012",status);if(behavior)reimpl::original<void(*)(void*,void*)>(0x140549550)(behavior,hp->Owner);disableAbility(1);}
        }
    } else if(kind==2) {
        if(enabled==1)::tiny::Store_Byte_Field<0x3ca, 0x0>(hp->Owner);
        else {Debug_Printf("*** Hard point destroyed: Gravity Well is %s ***\012",status);Disable_Gravity_Well_ZM(hp->Owner);}
    } else if(kind>=5 && kind<=10) {
        Debug_Printf("*** Hard point %s: Weapon hardpoint is %s ***\012",(enabled?"enabled":"disabled"),(enabled?"on":"off"));
        struct WeaponObject {std::uint8_t Pad00[0x344];std::int8_t Behavior;};static_assert(offsetof(WeaponObject,Behavior)==0x344);
        if(static_cast<WeaponObject*>(static_cast<void*>(hp->Owner))->Behavior!=-1) {
            // GameObjectClass slot 2, signature from call site 0x140384fb3: rcx owner, edx=0x12.
            void* behavior=Slot_ZM<void*(*)(void*,std::uint32_t)>(hp->Owner,2)(hp->Owner,18);
            if(behavior)Recompute_Directional_Firepower_XR(behavior);
        }
    } else if(kind==11) {
        game_stl::String name;Copy_String_Construct(&name,&hp->Type->AbilityName);
        Debug_Printf("*** Hard point %s: Owner's '%s' special ability is %s ***\012",(enabled?"enabled":"disabled"),name.c_str(),(enabled?"on":"off"));
        game_stl::Tidy(&name);Set_Hardpoint_Special_Ability_ZM(self,enabled);
    }
    struct RequiredType {std::uint8_t Pad00[0x3d8];std::uint8_t Required;};static_assert(offsetof(RequiredType,Required)==0x3d8);
    if(static_cast<RequiredType*>(static_cast<void*>(hp->Type))->Required!=1 || !hp->Owner)return;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),hp->Owner->OwnerIndex);if(!player)return;
    auto count=[](){return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>()))>>3);};
    struct PlayerName {std::uint8_t Pad00[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::uint32_t Id;};
    static_assert(offsetof(PlayerName,Name)==0x28);static_assert(offsetof(PlayerName,Id)==0x4c);
    struct PlayerObject {std::uint8_t Pad00[0x2f0];std::uint8_t RequiredEnabled;};static_assert(offsetof(PlayerObject,RequiredEnabled)==0x2f0);
    for(std::int32_t i=0;i<count();++i) {
        auto* other=static_cast<PlayerName*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(other && Flag_Table_Is_Clear_For_Entry(player,other)) {
            auto* game=Game_ZM_Pointer();
            // signature from call site 0x140385112: rcx game, edx player id; r8 is vtable scratch.
            auto* playerObject=Slot_ZM<PlayerObject*(*)(void*,std::uint32_t)>(game,68)(game,other->Id);
            if(playerObject){playerObject->RequiredEnabled=enabled;Debug_Printf("SpecialWeaponRequiredHardpointEnabled flag set to %s for player %S\012",(enabled?"true":"false"),other->Name.c_str());}
        }
    }
}
REIMPL_REPLACE(0x140384d00,leaf::Update_Hardpoint_Effects_ZM);

void Initialize_Game_Object_ZM(void* self,std::uint8_t loading,std::uint8_t refresh,std::uint8_t reset_data) {
    auto* o=static_cast<GameObjectClass*>(self);auto* f=static_cast<ObjectByteFlags_ZM*>(self);
    o->Unknown290=0;f->Registered=0;
    // signature from call sites 0x1403989f3/a11: member release slot 1, rcx only.
    if(o->Unknown2A0){Slot_ZM<void(*)(void*)>(o->Unknown2A0,1)(o->Unknown2A0);o->Unknown2A0=nullptr;}
    if(o->Unknown2A8){auto* r=&static_cast<RefMember40_ZM*>(o->Unknown2A8)->RefVTable;Slot_ZM<void(*)(void*)>(r,1)(r);o->Unknown2A8=nullptr;}
    o->Unknown2B0=nullptr;o->HardPoints=nullptr;
    if(reset_data)Clear_Object_Data_ZM(o);
    f->Visible=1;
    for(std::size_t i=1;i<54;++i)o->Unknown330[i]=-1;
    o->Unknown5C=0;const float speed=Get_Modified_Speed_RJ(o->Type,nullptr);std::memcpy(&o->Unknown5C,&speed,4);
    o->Unknown300=0;o->Unknown3A6=0;o->Unknown3A7=0;o->Unknown3A8=0;
    // Original unaligned dword at +0x3b5 clears only these three bytes and +0x3b8.
    o->Unknown3B4=static_cast<std::int32_t>(static_cast<std::uint32_t>(o->Unknown3B4)&0xff);
    o->Unknown3B8=0;o->Unknown3C0=0;
    if(o->Type) {
        auto* type=static_cast<ObjectTypeInit_ZM*>(o->Type);
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(type->AbilityEnd-type->AbilityBegin);++i) {
            AbilityDefinition_ZM* ability=type->AbilityBegin[i];
            if(static_cast<std::uint32_t>(ability->Ability-1)<76) {
                auto& slot=o->Slots[ability->Ability];
                auto* old=reinterpret_cast<AbilityDefinition_ZM*>(slot.Value);
                if(old!=ability) {
                    // signature from call sites 0x140398c8d/ca1: RefCountClass subobject +8, release/addref slots 1/0.
                    if(old){void* ref=&old->RefVTable;Slot_ZM<void(*)(void*)>(ref,1)(ref);}
                    slot.Value=reinterpret_cast<std::uintptr_t>(ability);
                    if(ability){void* ref=&ability->RefVTable;Slot_ZM<void(*)(void*)>(ref,0)(ref);}
                }
            }
        }
        using Profile=engine::simulation::Work_Profile;
        if(!gameobject::Sync_Inspection()) {
            const Profile::Sample model;
            GameObjectClass_Refresh_Model_YW(self);
            model.Finish(Profile::InitModel);
        }
        if(o->Unknown2A0) {
            Set_Object_Position_Pair(self,reinterpret_cast<const float*>(&o->Unknown84));
            if(static_cast<ObjectTypeInit_ZM*>(o->Type)->HasText) {
                void* game=static_cast<Mode_ZM*>(o->Mode)->Game;
                // signature from call site 0x140398d0b: rcx mode, rax pointer result, slot 67.
                if(Slot_ZM<void*(*)(void*)>(game,67)(game))Update_Object_Text_WK(self);
            }
            static_cast<ModelState_ZM*>(o->Unknown2A0)->Index=-1;
            if(!loading)Update_Object_Transform_XK(self,1);
            Set_Visibility_State_VS(o->Unknown2A0,1,0);Set_Visibility_State_VS(o->Unknown2A0,5,0);Set_Visibility_State_VS(o->Unknown2A0,7,0);
        }
        if(o->Flags3A1&1)Update_Object_Transform_XK(self,0);
        if(!loading || refresh) {
            type=static_cast<ObjectTypeInit_ZM*>(o->Type);
            const Profile::Sample behaviors;
            Attach_Named_Behaviors_PQ(self,&type->Common,loading);
            void* game=static_cast<Mode_ZM*>(o->Mode)->Game;
            // signature from call site 0x140398ddd: rcx mode only, eax mode kind, slot 28.
            auto kind=Slot_ZM<std::int32_t(*)(void*)>(game,28)(game);
            type=static_cast<ObjectTypeInit_ZM*>(o->Type);
            BehaviorList_ZM* names=kind==0?&type->Land:kind==1?&type->Strategic:kind==2?&type->Space:nullptr;
            if(static_cast<std::int8_t>(o->Unknown288>>8)<names->Count)Resize_Small_Vector_PN(&o->Unknown278,names->Count);
            Attach_Named_Behaviors_PQ(self,names,loading);
            behaviors.Finish(Profile::InitBehaviors);
            type=static_cast<ObjectTypeInit_ZM*>(o->Type);
            if(type->Script.Size && type->Script.c_str()) {
                const Profile::Sample script;
                Attach_Object_Lua_Script_ZM(self,type->Script.c_str(),0);
                script.Finish(Profile::InitScript);
            }
            if(o->OwnerIndex==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && *player_profile::Field<std::uint8_t>(&PlayerProfileClass::AbilitiesDefaultToAutofire)) {
                type=static_cast<ObjectTypeInit_ZM*>(o->Type);
                for(std::uint32_t i=0;i<static_cast<std::uint64_t>(type->AbilityEnd-type->AbilityBegin);++i) {
                    auto* ability=type->AbilityBegin[i];const auto id=ability->Ability;
                    if(ability->AutoFire && static_cast<std::uint32_t>(id-1)<76) {
                        foundation::OwnedTrivialVector<void*> objects;
                        objects.Append(self);
                        std::unique_ptr<EventClass> event(events::Create_Set_Ability_Autofire_Event());
                        events::Initialize_Ability_Autofire(event.get(),&objects,id,1);
                        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event.release());
                    }
                }
            }
        }
        if(static_cast<std::int8_t>(o->Flags3A0)>=0) {
            auto* hardpoints=static_cast<DynamicVectorClass<void*>*>(o->HardPoints);
            if(hardpoints) {
                if(hardpoints->Vector){Free_Dynamic_Buffer_ZM(hardpoints);hardpoints->VectorMax=0;hardpoints->Vector=nullptr;hardpoints->ActiveCount=0;hardpoints=static_cast<DynamicVectorClass<void*>*>(o->HardPoints);}
                // signature from call site 0x14039904c: deleting destructor slot 0, rcx vector and edx flags.
                if(hardpoints)Slot_ZM<void*(*)(void*,std::uint32_t)>(hardpoints,0)(hardpoints,1);
                o->HardPoints=nullptr;
            }
            if(o->Unknown2A0) {
                const auto count=static_cast<ObjectTypeInit_ZM*>(o->Type)->HardpointCount;
                if(count>0) {
                    auto* vector=static_cast<DynamicVectorClass<void*>*>(game_stl::Game_New(0x18));
                    if(vector){gameobject::Install_Hardpoint_Vector_Table(vector);vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;vector->IsAllocated=0;}o->HardPoints=vector;
                    for(std::int32_t i=0;i<count;++i) {
                        auto* hpType=static_cast<ObjectTypeInit_ZM*>(o->Type)->Hardpoints[i];
                        auto* hp=static_cast<Hardpoint_ZM*>(game_stl::Game_New(0xd8));
                        if(hp)hp=static_cast<Hardpoint_ZM*>(Construct_Hardpoint_ZM(hp,self,i,hpType,Get_Mode_Scaled_Value_OT(hpType)));
                        void* model=game::Get_Hierarchy_Model(o->Unknown2A0);
                        auto* names=reinterpret_cast<HardpointNames_ZM*>(hpType);
                        hp->Bones[0]=names->Bone.Size?Find_Owner_String_Index_RW(model,names->Bone.c_str()):-1;
                        void* hierarchy=Resolve_Model_Hierarchy_TC(hp);
                        if(hierarchy) {
                            // Original's empty muzzle-name branch writes +0x3c (not +0x38).
                            if(names->Muzzle.Size)hp->Bones[3]=Find_Owner_String_Index_RW(hierarchy,names->Muzzle.c_str());else hp->Bones[4]=-1;
                            hp->Bones[4]=names->FireBone.Size?Find_Owner_String_Index_RW(hierarchy,names->FireBone.c_str()):-1;
                        }
                        hp->Bones[1]=-1;
                        if(names->HideBone.Size) {
                            auto bone=Find_Owner_String_Index_RW(model,names->HideBone.c_str());
                            const auto subobjects=engine::graphics::Hierarchy_Count_As<std::int32_t>(model);
                            for(std::int32_t j=0;j<subobjects;++j)if(Is_Subobject_In_Bone_Chain(model,j,bone)==1){struct Sub {std::uint8_t Pad00[0x30];std::uint8_t Flags;};static_assert(offsetof(Sub,Flags)==0x30);static_cast<Sub*>(Pair16_Value_At(model,j))->Flags|=1;}
                            hp->Bones[1]=bone;
                        }
                        hp->Bones[2]=names->AltBone.Size?Find_Owner_String_Index_RW(model,names->AltBone.c_str()):-1;
                        vector=static_cast<DynamicVectorClass<void*>*>(o->HardPoints);
                        if(vector->ActiveCount>=vector->VectorMax){std::int32_t growth=vector->VectorMax/10;if(growth<10)growth=10;Resize_Pointer_Vector_BV(vector,vector->VectorMax+growth,0,1);}
                        vector->Vector[vector->ActiveCount]=hp;++vector->ActiveCount;
                    }
                }
                auto* vector=static_cast<DynamicVectorClass<void*>*>(o->HardPoints);
                if(vector)for(std::int32_t i=0;i<vector->ActiveCount;++i){if(vector->Vector[i]){Recompute_Hardpoint_Weight_QK(vector->Vector[i]);vector=static_cast<DynamicVectorClass<void*>*>(o->HardPoints);}}
            }
        }
        if(Type_Has_Special_Abilities_AA(o->Type)) {
            void* data=o->SpecialAbilityData;
            if(!data){
                data=game_stl::Game_New(0x3b8);
                if(data)try{::new(data)SpecialAbilityDataPackClass();}
                catch(...){game_stl::Game_Delete(data,0x3b8);throw;}
                o->SpecialAbilityData=static_cast<SpecialAbilityDataPackClass*>(data);
            }
            if(data) {
                struct SpecialData {void* VTable;AbilityManager_ZM Manager;};static_assert(offsetof(SpecialData,Manager)==8);
                Initialize_Special_Abilities_ZM(&static_cast<SpecialData*>(data)->Manager,self,loading,refresh,static_cast<Mode_ZM*>(o->Mode)->Game);
                if(Has_Range_Elements_RZ(&reinterpret_cast<SpecialData*>(o->SpecialAbilityData)->Manager) && !f->Registered){Add_Item_To_Set_E8(o->Mode,self);f->Registered=1;}
            }
        }
        if(static_cast<ObjectTypeInit_ZM*>(o->Type)->AlwaysUpdate)Add_Item_To_Set_130(o->Mode,self);
    }
    if(!o->RadarMapData){void* radar=game_stl::Game_New(0x20);if(radar)radar=::new(radar)RadarMapDataPackClass();o->RadarMapData=static_cast<RadarMapDataPackClass*>(radar);}
}
REIMPL_REPLACE(0x1403989a0,leaf::Initialize_Game_Object_ZM);

void* Construct_Placed_Game_Object_ZM(void* self,void* mode,void* type,std::int32_t owner,const float* position,const float* rotation,std::uint8_t height_adjust,std::uint8_t flags) {
    auto* o=static_cast<GameObjectClass*>(self);gameobject::Initialize_Base_Tables(o);auto* f=static_cast<ObjectByteFlags_ZM*>(self);
    o->RefCount=0;
    o->Chain=nullptr;
    o->CullObjectClass::Unknown08=0;
    game::Construct_Signal_Generator(static_cast<SignalGeneratorClass*>(o));gameobject::Install_Tables(o);
    o->Unknown50=0x3fffff;
    o->PositionX=0;o->PositionY=0;o->PositionZ=0;o->Unknown84=0;o->Unknown88=0;o->Unknown90=0;o->Unknown98=0;o->UnknownA0=0;
    o->Unknown54=0x3fffff;o->OwnerIndex=owner;o->Unknown5C=0;
    o->LandObstacleData=nullptr;o->GarrisonData=nullptr;o->InfectionData=nullptr;o->ProximityMineData=nullptr;
    o->BuzzDroidsData=nullptr;o->CorruptSystemsData=nullptr;o->BoardableData=nullptr;o->DynamicTransformData=nullptr;
    o->Unknown60=o->Unknown68=o->Unknown70=0;
    auto resetTransform=[&](){o->Unknown248=1.0f;o->Unknown24C=0;o->Unknown250=0;o->Unknown258=0;o->Unknown25C=1.0f;o->Unknown260=0;o->Unknown264[0]=0;o->Unknown264[1]=0;o->Unknown26C=0;o->Unknown270=1.0f;o->Unknown274=0;};
    resetTransform();o->Unknown278=&o->Unknown280;o->Unknown288=0x100;o->Unknown290=0;o->Type=type;
    // GameObjectTypeClass root addref, signature from call site 0x140388ce3 (rcx only).
    if(type)Slot_ZM<void(*)(void*)>(type,0)(type);
    o->Unknown2A0=nullptr;o->Unknown2A8=nullptr;o->Mode=mode;o->Unknown2B0=nullptr;o->Unknown2C0=0;o->Unknown2C8=0;
    o->HardPoints=nullptr;o->Unknown2D8=0;o->Unknown2E0=0;o->Unknown2F0=0;o->Unknown2F8=0;o->Unknown318=0;
    o->Unknown2E8=0;o->Unknown300=0;o->Unknown320=0;o->Unknown328=0;o->Unknown330[0]=-1;
    o->Unknown39C=0x1000000;o->Unknown3A5=1;o->Unknown3A6=0;o->Unknown3A7=0;o->Unknown3A8=0;
    o->Unknown3AC=0xff;o->Unknown3B0=-1;o->Unknown3B4=0;o->Unknown3B8=0;o->Unknown3C0=0;o->Unknown3C8=1;o->Unknown3CC=0;
    for(auto& slot:o->Slots){slot.Value=0;slot.Flags=0;}
    Clear_Object_Data_ZM(o);
    o->Flags3A0=gameobject::Default_Flags[0];o->Flags3A1=gameobject::Default_Flags[1];
    o->Flags3A2=gameobject::Default_Flags[2];o->Flags3A3=gameobject::Default_Flags[3];o->Flags3A4=gameobject::Default_Flags[4];
    if(flags==1)o->Flags3A0|=0xc0;
    if(!o->Mode)return self;
    o->Unknown50=Next_Registry_Object_ID_IN(o->Mode);
    std::memcpy(&o->PositionX,position,12);
    if(height_adjust==1 && static_cast<ObjectTypeInit_ZM*>(type)->HeightAdjust!=0.0f)o->PositionZ=static_cast<ObjectTypeInit_ZM*>(type)->HeightAdjust+o->PositionZ;
    // Position copies at +0x9c, rotation triples at +0x84 and +0x90.
    struct Placement {std::uint8_t Pad00[0x84];float Rotation[3],PreviousRotation[3],PreviousPosition[3];};
    static_assert(offsetof(Placement,Rotation)==0x84);static_assert(offsetof(Placement,PreviousRotation)==0x90);static_assert(offsetof(Placement,PreviousPosition)==0x9c);
    auto* placement=static_cast<Placement*>(self);std::memcpy(placement->PreviousPosition,&o->PositionX,12);
    std::memcpy(placement->Rotation,rotation,12);std::memcpy(placement->PreviousRotation,placement->Rotation,12);
    resetTransform();Initialize_Game_Object_ZM(self,0,1,1);
    void* current=Current_Pointer(::players::Primary_Field<void>());void* again=Current_Pointer(::players::Primary_Field<void>());
    struct AttachedModel {std::uint8_t Pad00[0x32];std::uint8_t Flags;};static_assert(offsetof(AttachedModel,Flags)==0x32);
    struct ParentCount {std::uint8_t Pad00[0x328];std::int32_t Count;};static_assert(offsetof(ParentCount,Count)==0x328);
    auto modelObject=[&](void* model){return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(model));};
    if(current==again) {
        bool visible=true;
        if(!*events::Scheduled_Field<std::uint8_t,0xbe>()) {
            for(std::int32_t i=0;i<static_cast<std::int8_t>(o->Unknown288);++i) {
                void* behavior=static_cast<void**>(o->Unknown278)[static_cast<std::int8_t>(i)];
                // signature from call site 0x1403890d5: rcx behavior, rdx player; al visibility, slot 20.
                if(!Slot_ZM<bool(*)(void*,void*)>(behavior,20)(behavior,current)){visible=false;break;}
            }
        }
        if(!visible) {
            if(f->Visible) {
                f->Visible=0;
                if(o->Unknown2A0) {
                    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(self));
                    if(o->Unknown2A0) {
                        if(o->Unknown2E0) {
                            auto* parent=reinterpret_cast<GameObjectClass*>(o->Unknown2E0);
                            if(parent->Unknown2A0) {
                                void* model=game::Get_Hierarchy_Model(parent->Unknown2A0);
                                if(model && !alHModel_Remove_Child_PN(model,modelObject(o->Unknown2A0))) {
                                    // signature from call site 0x14038925a: rcx scene, rdx render object, slot 6.
                                    Slot_ZM<void(*)(void*,void*)>(scene,6)(scene,o->Unknown2A0);
                                }
                            }
                            if(o->Unknown2E0 && static_cast<ObjectTypeInit_ZM*>(o->Type)->ParentCounter>0.0f)--reinterpret_cast<ParentCount*>(o->Unknown2E0)->Count;
                            o->Unknown2E0=0;o->Unknown2F8=0;
                        } else if(scene) {
                            // signature from call site 0x14038929e: rcx scene, rdx render object remains defined.
                            Slot_ZM<void(*)(void*,void*)>(scene,6)(scene,o->Unknown2A0);
                        }
                    }
                }
            }
        } else if(!f->Visible) {
            f->Visible=1;
            if(o->Unknown2A0) {
                void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(self));
                if(scene && o->Unknown2A0) {
                    if(void* object=modelObject(o->Unknown2A0)){auto* model=static_cast<AttachedModel*>(object);model->Flags^=(static_cast<ObjectTypeInit_ZM*>(o->Type)->ModelFlag^model->Flags)&1;}
                    bool attached=false;
                    if(o->Unknown2E0) {
                        auto* parent=reinterpret_cast<GameObjectClass*>(o->Unknown2E0);
                        const auto parentScene=GameObjectClass_Get_Render_Scene_OZ(parent);const auto thisScene=GameObjectClass_Get_Render_Scene_OZ(self);
                        if(parentScene==thisScene) {
                            attached=true;parent=reinterpret_cast<GameObjectClass*>(o->Unknown2E0);
                            if(parent->Unknown2A0) {
                                void* model=game::Get_Hierarchy_Model(parent->Unknown2A0);o->Unknown2F8=reinterpret_cast<std::uintptr_t>(model);
                                if(model)Attach_Indexed_Object_UA(model,modelObject(o->Unknown2A0),o->Unknown2F0);
                            }
                        }
                    }
                    if(!attached) {
                        // signature from call site 0x1403892b0: rcx scene, rdx render object, slot 5.
                        Slot_ZM<void(*)(void*,void*)>(scene,5)(scene,o->Unknown2A0);
                        if(o->Unknown2E0 && !f->Registered){Add_Item_To_Set_E8(o->Mode,self);f->Registered=1;}
                    }
                }
            }
        }
    }
    for(std::int32_t i=0;i<static_cast<std::int8_t>(o->Unknown288);++i) {
        void* behavior=static_cast<void**>(o->Unknown278)[static_cast<std::int8_t>(i)];
        // signature from call site 0x140389305: rcx behavior, rdx player, slot 21; return unused.
        Slot_ZM<void(*)(void*,void*)>(behavior,21)(behavior,current);
    }
    return self;
}
REIMPL_REPLACE(0x140388b60,leaf::Construct_Placed_Game_Object_ZM);
}
