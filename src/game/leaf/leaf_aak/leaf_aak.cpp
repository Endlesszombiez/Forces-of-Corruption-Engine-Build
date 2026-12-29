#include "game/simulation/type_index.hpp"
#include "game/events/imperial_unrest.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/production/cancellation.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/behaviors/indigenous_registry.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/players/control_source_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_fb/leaf_api_fb.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include <vector>
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cmath>
#include <cstring>
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include <xmmintrin.h>
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
namespace {
// Original class names unknown; fields follow the indicated load instructions.
struct Object_AAK {
    void** VTable;
    std::uint8_t Pad08[0x20]; void* Context;
    std::uint8_t Pad30[8]; Object_AAK* Owner;
    std::uint8_t Pad40[0x28]; game_stl::String* Name;
    std::uint8_t Pad70[8]; float Position[3];
    std::uint8_t Pad84[0xfc]; std::uint8_t Named;
};
static_assert(offsetof(Object_AAK,Context)==0x28);
static_assert(offsetof(Object_AAK,Owner)==0x38);
static_assert(offsetof(Object_AAK,Name)==0x68);
static_assert(offsetof(Object_AAK,Position)==0x78);
static_assert(offsetof(Object_AAK,Named)==0x180);
struct Pointer_Result_AAK {void* VTable; void** Data; std::int32_t Count;};
static_assert(offsetof(Pointer_Result_AAK,Data)==8);
static_assert(offsetof(Pointer_Result_AAK,Count)==0x10);
struct Context_AAK {std::uint8_t Pad00[0x18];void* Objects;};
static_assert(offsetof(Context_AAK,Objects)==0x18);
struct Name_Config_AAK {std::uint8_t Pad00[0x158];game_stl::Vector<game_stl::String> Names;};
static_assert(offsetof(Name_Config_AAK,Names)==0x158);
struct Motion_AAK {std::uint8_t Pad00[0x48];std::uint32_t State;};
static_assert(offsetof(Motion_AAK,State)==0x48);
struct Path_AAK {std::uint8_t Pad00[0x6d];std::uint8_t Active;};
static_assert(offsetof(Path_AAK,Active)==0x6d);
struct Moving_Object_AAK {std::uint8_t Pad00[0xa8];Motion_AAK* Motion;std::uint8_t PadB0[0x1e8];void* Type;};
static_assert(offsetof(Moving_Object_AAK,Motion)==0xa8);
static_assert(offsetof(Moving_Object_AAK,Type)==0x298);
struct Movement_Behavior_AAK {void** VTable;std::uint8_t Pad08[0x20];Moving_Object_AAK* Object;};
static_assert(offsetof(Movement_Behavior_AAK,Object)==0x28);
struct Members_AAK {void* VTable;void** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Members_AAK,Data)==8);
static_assert(offsetof(Members_AAK,Count)==0x10);
static_assert(offsetof(Members_AAK,Capacity)==0x14);
struct Container_AAK {std::uint8_t Pad00[0x150];Members_AAK Members;};
static_assert(offsetof(Container_AAK,Members)==0x150);
struct Unit_Type_AAK {std::uint8_t Pad00[0xf0c];std::uint32_t Level;};
static_assert(offsetof(Unit_Type_AAK,Level)==0xf0c);
struct Unit_AAK {std::uint8_t Pad00[0x298];Unit_Type_AAK* Type;};
static_assert(offsetof(Unit_AAK,Type)==0x298);
}
namespace leaf {
void Advance_Frame_Time_AAK() { Advance_Frame_Time_AAF(); }
REIMPL_REPLACE(0x14025fde0,leaf::Advance_Frame_Time_AAK);
void* Spawn_Named_Landing_Transport_AAK(void*,const char* name,std::int32_t player,const float* point,float facing,std::int32_t value,float first,float second,std::uint8_t flag,const char* hint) {
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);
    if(!type)return nullptr;
    float position[3]={point[0],point[1],point[2]};
    return Spawn_Landing_Transport_AAE(engine::camera::Motion_Field<void,0x0>(),type,player,position,facing,value,first,second,flag,hint);
}
REIMPL_REPLACE(0x14044af20,leaf::Spawn_Named_Landing_Transport_AAK);
bool Can_Target_With_Projectile_AAK(void*,void* source,void* target) {
    // Signature from call site 0x140706c9b/6cd2/6ce5: rcx receiver, edx behavior id; rax pointer.
    using Query=void*(*)(void*,std::uint32_t);
    auto query=[&](std::uint32_t id){return (*static_cast<Query**>(source))[2](source,id);};
    if(!query(9))return false;
    if(!static_cast<std::uint8_t>(Object_Targeting_Query_OT(source,target,0)))return false;
    if(static_cast<std::uint8_t>(Query_Targeting_At_Object_OS(source,target,nullptr)))return false;
    if(!query(10))return false;
    void* weapon=query(11);
    if(weapon && !static_cast<std::uint8_t>(reimpl::original<std::uint64_t(*)(void*,std::uintptr_t)>(0x140631cc0)(weapon,reinterpret_cast<std::uintptr_t>(target))))return false;
    return static_cast<std::uint8_t>(Probe_Projectile_AAA(source,target,nullptr))!=0;
}
REIMPL_REPLACE(0x140706c80,leaf::Can_Target_With_Projectile_AAK);
void Initialize_Mode_Objects_AAK(void* self) {
    Initialize_Mode_Script_AAB(self);
    auto* owner=static_cast<Object_AAK*>(self)->Owner;
    auto* context=static_cast<Context_AAK*>(Find_Global_Child_SF(owner->Context));
    if(!context)return;
    float point[3]={0,0,0};
    auto* result=static_cast<Pointer_Result_AAK*>(Filter_Objects_KX(context->Objects,-1,-1,-1,point,0,0x7fffffff,-1));
    if(!result)return;
    const std::int64_t count=result->Count;
    for(std::int64_t i=0;i<count;++i){
        // Signature from call site 0x14069065e: rcx self, rdx object. r8 is vtable scratch.
        using Add=void(*)(void*,void*);
        (*static_cast<Add**>(self))[0x98/8](self,result->Data[i]);
    }
}
REIMPL_REPLACE(0x1406905c0,leaf::Initialize_Mode_Objects_AAK);
void Apply_AI_Player_Names_AAK(void* objects,void*,void* config) {
    std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    if(manager){
        // Signature from call site 0x140291da5: rcx manager, eax mode.
        using Mode=std::int32_t(*)(void*);mode=(*static_cast<Mode**>(manager))[0xe0/8](manager);
    }
    if(mode!=0)return;
    auto* list=static_cast<game_stl::Vector<Object_AAK*>*>(objects);
    auto* names=&static_cast<Name_Config_AAK*>(config)->Names;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(list->Last-list->First);++i){
        Object_AAK* object=list->First[i];
        std::int32_t count=static_cast<std::int32_t>(names->Last-names->First);
        if(count<=0)continue;
        for(std::int32_t j=1;j<=count;j+=2){
            if(j>=static_cast<std::int32_t>(names->Last-names->First))break;
            if(foundation::Compare_Case_Insensitive(names->First[j-1].c_str(),object->Name->c_str())==0 && object->Named)
                Set_AI_Player_Name_AAB(object,names->First+j);
            count=static_cast<std::int32_t>(names->Last-names->First);
        }
    }
}
REIMPL_REPLACE(0x140291d80,leaf::Apply_AI_Player_Names_AAK);
void Move_Nearby_Squads_Outward_AAK(void* self) {
    // Explosion response distances from 0x140a442c0 and 0x140a442c4.
    constexpr float radius=500.0f, clearance=50.0f;
    const std::int64_t count=behaviors::Indigenous_Units().Objects.ActiveCount;
    auto* source=static_cast<Object_AAK*>(self);
    for(std::int64_t i=0;i<count;++i){
        const float x=source->Position[0], y=source->Position[1], z=source->Position[2];
        auto* other=(reinterpret_cast<Object_AAK**>(behaviors::Indigenous_Units().Objects.Vector))[i];
        float dx=other->Position[0]-x,dy=other->Position[1]-y,dz=other->Position[2]-z;
        float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
        if(length<=radius){
            length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
            if(length>0){float inverse=1.0f/length;dx*=inverse;dy*=inverse;dz*=inverse;}
            const float distance=radius+clearance;
            float point[3]={x+dx*distance,y+dy*distance,z+dz*distance};
            Move_Squad_To_Point_AAC((reinterpret_cast<void**>(behaviors::Indigenous_Units().Objects.Vector))[i],point);
        }
    }
}
REIMPL_REPLACE(0x140621bb0,leaf::Move_Nearby_Squads_Outward_AAK);
}

namespace leaf {
std::uint32_t Update_Ground_Locomotor_AAK(void* self,void* object,std::uint32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
    auto* behavior=static_cast<Movement_Behavior_AAK*>(self);
    // Signature from call site 0x140646818: rcx self, al predicate.
    using Predicate=bool(*)(void*);
    if(reinterpret_cast<Predicate>(behavior->VTable[0x210/8])(self))return 0x650000;
    std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x14064683d: rcx manager, eax mode.
    if(manager)mode=(*static_cast<std::int32_t(***)(void*)>(manager))[0xe0/8](manager);
    if(mode!=1)return 0x650000;
    Motion_AAK* original=behavior->Object->Motion;
    if(!original)return 0x80650001;
    if(original->State>0x16 || ((0x480001u>>original->State)&1u)==0)return 0x80650002;
    if(!behavior->Object->Type)return 0x80650001;
    for(;;){
        if(original->State==0){
            Motion_AAK* motion=behavior->Object->Motion;if(!motion)return 0x650000;
            tiny::Set_Dword_Field<0x48>(motion,0x13);continue;
        }
        if(original->State==0x13){
            Motion_AAK* motion=behavior->Object->Motion;
            if(!motion || !behavior->Object->Type)return 0x650000;
            auto* path=static_cast<Path_AAK*>(collision::Collision_Last_Ticket(motion));
            if(!path){tiny::Set_Dword_Field<0x48>(motion,0x16);continue;}
            path->Active=1;
            if(!Advance_Ground_Movement_ZZ(self))tiny::Set_Dword_Field<0x48>(motion,0x16);
            if(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path)))return 0x650000;
            reinterpret_cast<LocomotorDataPackClass*>(motion)->LocomotorDataPackClass::Pop_Last_Queued_Element(behavior->Object);
            Destroy_Object_ZI(behavior->Object,1);return 0x650000;
        }
        if(original->State==0x16 && Advance_Locomotor_Position_ZS(self))return 0x650000;
    }
}
REIMPL_REPLACE(0x140646800,leaf::Update_Ground_Locomotor_AAK);
void Trim_Contained_Units_To_Level_AAK(void* self,std::uint32_t level,void* source,std::int32_t category) {
    auto* members=&static_cast<Container_AAK*>(self)->Members;
    std::int32_t i=0;
    while(i<members->Count){
        void* unit=members->Data[i];
        if(!unit){
            if(i>=0 && i<members->Count){
                const std::int32_t remaining=members->Count-i-1;
                if(remaining!=0){
                    if(members->Capacity&0x80000000u)std::memmove(members->Data+i,members->Data+i+1,static_cast<std::size_t>(remaining)*8);
                    else if(remaining>0)for(std::int32_t j=0;j<remaining;++j)members->Data[i+j]=members->Data[i+j+1];
                }
                --members->Count;
            }
        }else if(static_cast<Unit_AAK*>(unit)->Type->Level<=level || !Remove_Contained_Unit_AAF(self,unit,members,source,category))++i;
    }
    std::int32_t current=Update_Building_Level_PH(self);
    while(current>static_cast<std::int32_t>(level)){
        const std::int32_t count=members->Count;if(count<1)return;
        void* unit=members->Data[count-1];
        if(!unit)Erase_Pointer_Vector_BP(members,count-1);
        else {if(!Remove_Contained_Unit_AAF(self,unit,members,source,category))return;current=Update_Building_Level_PH(self);}
    }
}
REIMPL_REPLACE(0x1404bb1a0,leaf::Trim_Contained_Units_To_Level_AAK);
}

namespace {
// GalacticTaskForceClass members loaded by 0x1406cf370/590.
struct Task_Name_AAK {std::uint8_t Pad00[0x28];game_stl::String Name;};
static_assert(offsetof(Task_Name_AAK,Name)==0x28);
struct Task_Player_AAK {std::uint8_t Pad00[0x2c];std::uint32_t Id;};
static_assert(offsetof(Task_Player_AAK,Id)==0x2c);
struct Task_Player_Link_AAK {Task_Player_AAK* Player;};
static_assert(offsetof(Task_Player_Link_AAK,Player)==0);
struct Task_Context_AAK {std::uint8_t Pad00[0x48];Task_Player_Link_AAK* Link;};
static_assert(offsetof(Task_Context_AAK,Link)==0x48);
struct Task_Owner_AAK {std::uint8_t Pad00[0x88];Task_Context_AAK* Context;};
static_assert(offsetof(Task_Owner_AAK,Context)==0x88);
struct Task_AAK {
 std::uint8_t Pad00[0x78];game_stl::Vector<void*> Units;
 std::uint8_t Pad90[0x58];Task_Name_AAK* Definition;Task_Owner_AAK* Owner;
 std::uint8_t PadF8[0x28];void* Fleet;
};
static_assert(offsetof(Task_AAK,Units)==0x78);
static_assert(offsetof(Task_AAK,Definition)==0xe8);
static_assert(offsetof(Task_AAK,Owner)==0xf0);
static_assert(offsetof(Task_AAK,Fleet)==0x120);
struct Fleet_Object_AAK {std::uint8_t Pad00[0x2b0];void* Planet;std::uint8_t Pad2B8[0xe8];std::uint8_t Flags;};
static_assert(offsetof(Fleet_Object_AAK,Planet)==0x2b0);
static_assert(offsetof(Fleet_Object_AAK,Flags)==0x3a0);
struct Lua_Arguments_AAK {std::uint8_t Pad00[0x10];game_stl::Vector<void*> Values;};
static_assert(offsetof(Lua_Arguments_AAK,Values)==0x10);
struct Type_Link_AAK {void* Type;Type_Link_AAK* Base;};
static_assert(offsetof(Type_Link_AAK,Base)==8);
Fleet_Object_AAK* Fleet_Object_From_Wrapper_AAK(void* value) {return ::engine::lua::Wrapped_Object_Value<Fleet_Object_AAK*>(value);}
void* Query_Task_Interface_AAK(void* object) {
 // Signature from call sites 0x1406cf4d5 and 0x1406cf660: rcx receiver, edx=4; r8 vtable scratch.
 using Query=void*(*)(void*,std::uint32_t);return (*static_cast<Query**>(object))[2](object,4);
}
bool Is_Task_Destination_AAK(void* value) {
 if(!value)return false;
 // Signature from call sites 0x1406cf483 and 0x1406cf6ec: rcx Lua value, rax type chain.
 using GetType=Type_Link_AAK*(*)(void*);
 for(auto* type=(*static_cast<GetType**>(value))[4](value);type;type=type->Base)if(engine::lua::Type_Matches(type,0x140a43b18))return true;
 return false;
}
void* Start_Task_Movement_Result_AAK(void* self,void* destination) {
 auto* task=static_cast<Task_AAK*>(self);
 void* status=reimpl::original<void*(*)(std::int32_t)>(0x1406aed50)(0x808);
 leaf::Attach_Movement_Hop_AAC(status,self,task->Fleet,destination,task->Owner->Context->Link->Player->Id);
 return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(status));
}
}
namespace leaf {
void* Task_Force_Move_To_AAK(void* self,void* script,void* arguments) {
 auto* task=static_cast<Task_AAK*>(self);
 auto error=[&](const char* text)->void* {
  Script_Error_VR(script,text,task->Definition->Name.c_str());
  return nullptr;
 };
 if(!task->Fleet || !Fleet_Object_From_Wrapper_AAK(task->Fleet) || (Fleet_Object_From_Wrapper_AAK(task->Fleet)->Flags&2) || task->Units.Last==task->Units.First)return error("GalacticTaskForceClass::Move_To -- No units in TaskForce %s, or no FleetObject");
 if(!Fleet_Object_From_Wrapper_AAK(task->Fleet)->Planet)return error("GalacticTaskForceClass::Move_To -- TaskForce %s is not at any planet.");
 auto* args=static_cast<Lua_Arguments_AAK*>(arguments);
 if(!args || args->Values.First==args->Values.Last)return error("GalacticTaskForceClass::Move_To -- No destination set for TaskForce %s");
 void* destination=args->Values.First[0];
 if(!Is_Task_Destination_AAK(destination) || !Fleet_Object_From_Wrapper_AAK(destination))return error("GalacticTaskForceClass::Move_To -- Parameter 1 is not a valid destination for TaskForce %s");
 void* interface=Query_Task_Interface_AAK(Fleet_Object_From_Wrapper_AAK(task->Fleet));
 if(!interface)return nullptr;
 auto* fleet=Fleet_Object_From_Wrapper_AAK(task->Fleet);
 reimpl::original<void(*)(void*,void*,std::uint64_t)>(0x140435750)(interface,fleet,0);
 return Start_Task_Movement_Result_AAK(self,destination);
}
REIMPL_REPLACE(0x1406cf370,leaf::Task_Force_Move_To_AAK);
void* Task_Force_Raid_AAK(void* self,void* script,void* arguments) {
 auto* task=static_cast<Task_AAK*>(self);
 auto error=[&](const char* text)->void* {
  Script_Error_VR(script,text,task->Definition->Name.c_str());
  return nullptr;
 };
 if(!task->Fleet || !Fleet_Object_From_Wrapper_AAK(task->Fleet) || (Fleet_Object_From_Wrapper_AAK(task->Fleet)->Flags&2) || task->Units.Last==task->Units.First)return error("GalacticTaskForceClass::Move_To -- No units in TaskForce %s, or no FleetObject");
 if(!Fleet_Object_From_Wrapper_AAK(task->Fleet)->Planet)return error("GalacticTaskForceClass::Raid -- TaskForce %s is not at any planet.");
 void* interface=Query_Task_Interface_AAK(Fleet_Object_From_Wrapper_AAK(task->Fleet));
 if(!interface || !static_cast<std::uint8_t>(Selection_Matches_Masks_OW(interface,static_cast<Object_AAK*>(interface)->Context)))return error("GalacticTaskForceClass::Raid -- TaskForce %s is not raid capable.");
 auto* args=static_cast<Lua_Arguments_AAK*>(arguments);
 if(!args || args->Values.First==args->Values.Last)return error("GalacticTaskForceClass::Raid -- No destination set for TaskForce %s");
 void* destination=args->Values.First[0];
 if(!Is_Task_Destination_AAK(destination) || !Fleet_Object_From_Wrapper_AAK(destination))return error("GalacticTaskForceClass::Raid -- Parameter 1 is not a valid destination for TaskForce %s");
 auto* target=Fleet_Object_From_Wrapper_AAK(destination);
 auto* fleet=Fleet_Object_From_Wrapper_AAK(task->Fleet);
 reimpl::original<void(*)(void*,void*,std::uint64_t)>(0x140435750)(interface,fleet,reinterpret_cast<std::uint64_t>(target));
 return Start_Task_Movement_Result_AAK(self,destination);
}
REIMPL_REPLACE(0x1406cf590,leaf::Task_Force_Raid_AAK);
}

namespace {
struct Campaign_UI_AAK {
 std::uint8_t Pad00[0xfc0];void* Camera;
 std::uint8_t PadFC8[0x1164];float MouseX;float MouseY;
 std::uint8_t Pad2134[0x900];std::uint8_t Ground;
};
static_assert(offsetof(Campaign_UI_AAK,Camera)==0xfc0);
static_assert(offsetof(Campaign_UI_AAK,MouseX)==0x212c);
static_assert(offsetof(Campaign_UI_AAK,MouseY)==0x2130);
static_assert(offsetof(Campaign_UI_AAK,Ground)==0x2a34);
struct Campaign_Manager_AAK {std::uint8_t Pad00[0x2d1];std::uint8_t Disabled;};
static_assert(offsetof(Campaign_Manager_AAK,Disabled)==0x2d1);
struct Projectile_Object_AAK {std::uint8_t Pad00[0x78];float Position[3];std::uint8_t Pad84[0x21c];void* Render;};
static_assert(offsetof(Projectile_Object_AAK,Position)==0x78);
static_assert(offsetof(Projectile_Object_AAK,Render)==0x2a0);
struct Projectile_Behavior_AAK {
 std::uint8_t Pad00[0xa0];Projectile_Object_AAK* Object;Projectile_Object_AAK* Target;
 std::uint8_t PadB0[0x28];std::int32_t Animation;
 std::uint8_t PadDC[8];std::int32_t Limit;
 std::uint8_t PadE8[8];game_stl::String Name;
 std::uint8_t Pad110[0x10];std::uint8_t Complete;
 std::uint8_t Pad121[3];std::int32_t Count;std::int32_t Index;std::uint32_t Frame;
};
static_assert(offsetof(Projectile_Behavior_AAK,Object)==0xa0);
static_assert(offsetof(Projectile_Behavior_AAK,Target)==0xa8);
static_assert(offsetof(Projectile_Behavior_AAK,Animation)==0xd8);
static_assert(offsetof(Projectile_Behavior_AAK,Limit)==0xe4);
static_assert(offsetof(Projectile_Behavior_AAK,Name)==0xf0);
static_assert(offsetof(Projectile_Behavior_AAK,Complete)==0x120);
static_assert(offsetof(Projectile_Behavior_AAK,Count)==0x124);
static_assert(offsetof(Projectile_Behavior_AAK,Index)==0x128);
static_assert(offsetof(Projectile_Behavior_AAK,Frame)==0x12c);
}
namespace leaf {
void Update_Campaign_Camera_Point_AAK(void* self) {
 auto* ui=static_cast<Campaign_UI_AAK*>(self);
 if((*engine::modes::Manager_Field<Campaign_Manager_AAK*,0x38>())->Disabled==1)return;
 void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(ui->Ground?0x2c2:0x4d));
 float position[4];
 // Signature from call site 0x1403d12ac: rcx widget, rdx output; r8 is vtable scratch.
 using Position=void(*)(void*,float*);(*static_cast<Position**>(widget))[0x50/8](widget,position);
 static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
 float origin[4],direction[4];
 Camera_Pixel_Ray_RY(ui->Camera,_mm_cvtt_ss2si(_mm_set_ss(ui->MouseX)),_mm_cvtt_ss2si(_mm_set_ss(ui->MouseY)),origin,direction);
 origin[0]-=position[0];origin[1]-=position[1];origin[2]-=position[2];
 const float* size=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
 float point[3]={(origin[0]/(size[0]/2.0f))*380.0f,(origin[1]/(size[1]/2.0f))*460.0f,10.0f};
 Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),point);
 if(ui->Ground){Close_Campaign_Modal_AAC(self);Open_Planet_Ground_Panel_XL(self);}
}
REIMPL_REPLACE(0x1403d1260,leaf::Update_Campaign_Camera_Point_AAK);
void Update_Projectile_Animation_AAK(void* self,std::uint32_t frame) {
 auto* state=static_cast<Projectile_Behavior_AAK*>(self);
 if(!state->Object || !state->Target || state->Complete==1)return;
 if(state->Index<0 && state->Object->Render){
  void* model=game::Get_Hierarchy_Model(state->Object->Render);
  if(model){state->Index=Find_Owner_String_Index_RW(model,state->Name.c_str());if(state->Index<0)state->Index=0;}
 }
 float direction[4];Direction_To_Euler_BV(direction,state->Object->Position,state->Target->Position);
 direction[0]=0;direction[1]=0;Set_Object_Position_Pair(state->Object,direction);
 if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(state->Object))==state->Animation){
  if( ::gameobject::Object_Animation_State(state->Object)!=2){if(state->Frame+4!=frame)return;Set_Muzzle_Flash_Visibility_CM(self,0);return;}
  if(state->Count>=state->Limit){state->Complete=1;return;}
 }
 Start_Projectile_Animation_ZZ(self,frame);
}
REIMPL_REPLACE(0x14071ef10,leaf::Update_Projectile_Animation_AAK);
}

namespace {
struct Ownership_Type_AAK {void** VTable;std::uint8_t Pad08[0x1ac8];Ownership_Type_AAK* Successor;};
static_assert(offsetof(Ownership_Type_AAK,Successor)==0x1ad0);
struct Linked_Members_AAK {std::uint8_t Pad00[0x10];void** Data;std::int32_t Count;};
static_assert(offsetof(Linked_Members_AAK,Data)==0x10);
static_assert(offsetof(Linked_Members_AAK,Count)==0x18);
struct Ownership_Object_AAK {
 void** VTable;std::uint8_t Pad08[0x4c];std::uint32_t Index;std::int32_t Player;
 std::uint8_t Pad5C[0xb4];Linked_Members_AAK* Members;
 std::uint8_t Pad118[0x180];Ownership_Type_AAK* Type;
 std::uint8_t Pad2A0[0x10];Ownership_Object_AAK* Linked;
 std::uint8_t Pad2B8[0xc9];std::uint8_t Slot4F;std::uint8_t Slot50;
 std::uint8_t Pad383[5];std::uint8_t Slot56;
 std::uint8_t Pad389[0x19];std::uint8_t Flags;
};
static_assert(offsetof(Ownership_Object_AAK,Index)==0x54);
static_assert(offsetof(Ownership_Object_AAK,Player)==0x58);
static_assert(offsetof(Ownership_Object_AAK,Members)==0x110);
static_assert(offsetof(Ownership_Object_AAK,Type)==0x298);
static_assert(offsetof(Ownership_Object_AAK,Linked)==0x2b0);
static_assert(offsetof(Ownership_Object_AAK,Slot4F)==0x381);
static_assert(offsetof(Ownership_Object_AAK,Slot50)==0x382);
static_assert(offsetof(Ownership_Object_AAK,Slot56)==0x388);
static_assert(offsetof(Ownership_Object_AAK,Flags)==0x3a2);
struct Ownership_Effect_AAK {std::uint8_t Pad00[0x1f20];void* Attachment;};
static_assert(offsetof(Ownership_Effect_AAK,Attachment)==0x1f20);
void* Global_Objects_AAK(){return (*engine::modes::Manager_Field<Context_AAK*,0x38>())->Objects;}
bool Is_Linked_Object_AAK(void* object){return gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(object));}
std::uint8_t Type_Mode_Flag_AAK(void* type){return leaf::Type_Mode_Flag_O(type,-1);}
void* Player_Record_AAK(std::int32_t player){return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player);}
void Reset_Owner_Type_AAK(Ownership_Object_AAK* object){
 auto* old=object->Type;auto* next=old->Successor;
 if(next && old!=next){
  // Signature from call sites 0x1404ca418/5ac (release) and 0x1404ca428/5bc (retain): rcx only.
  using Ref=void(*)(void*);
  if(old)reinterpret_cast<Ref>(old->VTable[1])(old);
  engine::simulation::Object_Type_Changed();
  object->Type=next;reinterpret_cast<Ref>(next->VTable[0])(next);
 }
}
void Remove_Owner_Attachment_AAK(Ownership_Object_AAK* object){
 // Signature from call sites 0x1404ca449/4c3/5dd: rcx object, edx=0x20; rax interface.
 using Query=void*(*)(void*,std::uint32_t);
 void* interface=reinterpret_cast<Query>(object->VTable[2])(object,0x20);
 if(interface){
  // Signature from call sites 0x1404ca45d/4d7/5f1: rcx interface, rdx object; r8 vtable scratch.
  using Remove=void(*)(void*,void*);(*static_cast<Remove**>(interface))[0x78/8](interface,object);
  leaf::Remove_Object_Attachment_TC(object,interface);
 }
}
}
namespace leaf {
void Change_Unit_And_Linked_Ownership_AAK(void*,void* unit,std::int32_t player,void* effect) {
 auto* object=static_cast<Ownership_Object_AAK*>(unit);
 auto* settings=static_cast<Ownership_Effect_AAK*>(effect);
 if(object->Player==player)return;
 if(Is_Linked_Object_AAK(object)){
  auto* linked=object->Linked;linked->Flags|=4;
  auto* members=linked->Members;if(!members)return;
  for(std::int32_t i=0;i<members->Count;++i)if(members->Data[i])static_cast<Ownership_Object_AAK*>(members->Data[i])->Flags|=4;
 }else object->Flags|=4;
 void* oldPlayer=Player_Record_AAK(object->Player);
 Change_Object_Owner_ZH(object,player,nullptr);
 if(Type_Mode_Flag_AAK(object->Type)==1)Query_Related_Player_Flag_OK(Global_Objects_AAK(),object,oldPlayer);
 if(object->Index!=0x3fffff)Mark_Successor_Owner_TG(Global_Objects_AAK(),object->Index,object->Type,object);
 Reset_Owner_Type_AAK(object);
 if(settings->Attachment)Create_Attached_Object_AAD(object,settings->Attachment);
 Remove_Owner_Attachment_AAK(object);
 if(Is_Linked_Object_AAK(object)){
  auto* linked=object->Linked;
  if(Type_Mode_Flag_AAK(linked->Type))Query_Related_Player_Flag_OK(Global_Objects_AAK(),linked,oldPlayer);
  Remove_Owner_Attachment_AAK(linked);
  auto* members=linked->Members;if(!members)return;
  for(std::int32_t i=0;i<members->Count;++i){
   auto* member=static_cast<Ownership_Object_AAK*>(members->Data[i]);if(!member || member==object)continue;
   if(Type_Mode_Flag_AAK(member->Type))Query_Related_Player_Flag_OK(Global_Objects_AAK(),member,oldPlayer);
   if(member->Index!=0x3fffff)Mark_Successor_Owner_TG(Global_Objects_AAK(),member->Index,member->Type,member);
   Reset_Owner_Type_AAK(member);
   if(settings->Attachment)Create_Attached_Object_AAD(member,settings->Attachment);
   Remove_Owner_Attachment_AAK(member);
  }
 }
 std::uint32_t slot;
 if(object->Slot50!=0xff)slot=0x50;else if(object->Slot4F!=0xff)slot=0x4f;else if(object->Slot56!=0xff)slot=0x56;else return;
 // Signature from call site 0x1404ca64c: rcx object, edx behavior id.
 using Query=void*(*)(void*,std::uint32_t);void* interface=reinterpret_cast<Query>(object->VTable[2])(object,slot);
 if(interface)Eject_Garrison_Members_AAB(interface,object,0);
}
REIMPL_REPLACE(0x1404ca2f0,leaf::Change_Unit_And_Linked_Ownership_AAK);
}

namespace {
struct Ability_Effect_AAK {void** VTable;std::uint8_t Pad08[0x10];game_stl::String Name;std::uint8_t Pad38[0x148];float Duration;std::uint8_t Pad184[0x8c];void* Attachment;};
static_assert(offsetof(Ability_Effect_AAK,Name)==0x18);
static_assert(offsetof(Ability_Effect_AAK,Duration)==0x180);
static_assert(offsetof(Ability_Effect_AAK,Attachment)==0x210);
struct Ability_Data_AAK {std::uint8_t Pad00[0x370];std::int32_t Duration;std::uint32_t AttachedId;};
static_assert(offsetof(Ability_Data_AAK,Duration)==0x370);
static_assert(offsetof(Ability_Data_AAK,AttachedId)==0x374);
struct Ability_Object_AAK {std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[0xac];Ability_Data_AAK* Data;};
static_assert(offsetof(Ability_Object_AAK,Id)==0x50);
static_assert(offsetof(Ability_Object_AAK,Data)==0x100);
struct Ability_Record_AAK {std::uint8_t Pad00[0x1a0];void* Sound;};
static_assert(offsetof(Ability_Record_AAK,Sound)==0x1a0);
struct Crc_Key_AAK {std::uint8_t Pad00[0x10];std::uint32_t ObjectId;};
static_assert(offsetof(Crc_Key_AAK,ObjectId)==0x10);
struct Crc_Result_AAK {Crc_Key_AAK** First;std::uint64_t Count;};
static_assert(offsetof(Crc_Result_AAK,First)==0);
static_assert(offsetof(Crc_Result_AAK,Count)==8);
}
namespace leaf {
bool Activate_Galaxy_Connection_AAK(void* self,void* source,void* target) {
 auto* effect=static_cast<Ability_Effect_AAK*>(self);
 // Signature from call site 0x1407177c6: rcx self, rdx source, r8 target; al result.
 using Can=bool(*)(void*,void*,void*);
 if(!reinterpret_cast<Can>(effect->VTable[5])(self,source,target))return false;
 auto* data=static_cast<Ability_Object_AAK*>(source)->Data;if(!data)return false;
 auto* record=static_cast<Ability_Record_AAK*>(Scan_Records_From_Index_Entry(source,0x3a));if(!record)return false;
 if(!Check_Target_With_Script_Override(self,source,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr))return false;
 if(static_cast<Ability_Object_AAK*>(source)->Data){
  auto* result=static_cast<Crc_Result_AAK*>(Find_Crc_Keyed_Entry(static_cast<Ability_Object_AAK*>(source)->Data,reinterpret_cast<const std::string&>(effect->Name)));
  if(result->Count){
   void* object=::collision::Find_Object_By_Id(Global_Objects_AAK(),(*result->First)->ObjectId);
   if(object)Remove_Object_Effect_And_Resources_ZW(self,source,object);
  }
 }
 Apply_Named_Object_Effect(self,source,target,0,0);
 float position[3]={0,0,0};Perform_Ability_ZH(source,0x3a,1,position,-1,0x3fffff);
 Set_Named_Object_Modifier_UR(self,source);Update_Galaxy_Connection_TM(self,source,target);
 data->Duration=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*effect->Duration));
 if(record->Sound){Set_Object_Loop_Audio_BU(source,1,record->Sound);Set_Object_Loop_Audio_BU(target,1,record->Sound);}
 auto* attached=static_cast<Ability_Object_AAK*>(Create_Attached_Object_AAD(target,effect->Attachment));if(attached)data->AttachedId=attached->Id;
 Set_Interface_46_Value(static_cast<GameObjectClass*>(source),0x3a);return true;
}
REIMPL_REPLACE(0x1407177a0,leaf::Activate_Galaxy_Connection_AAK);
}

namespace {
struct Order_AAK {std::uint8_t Bytes[0x68];};
static_assert(sizeof(Order_AAK)==0x68);
struct Formation_AAK {
 game_stl::Vector<void*> Units;std::uint8_t Pad18[0xd0];game_stl::Vector<Order_AAK> Orders;
 std::uint8_t Pad100[0xcc];std::uint32_t State;
 std::uint8_t Pad1D0[0xc];std::uint32_t StateCopy;
 std::uint8_t Pad1E0[0x38];std::int32_t Index;
 std::uint8_t Pad21C[0x10];std::uint32_t Mode;
 std::uint8_t Pad230[0x20];float X;float Y;
 std::uint8_t Pad258[8];float CopyX;float CopyY;std::uint8_t Pad268[0x10];
};
static_assert(sizeof(Formation_AAK)==0x278);
static_assert(offsetof(Formation_AAK,Orders)==0xe8);
static_assert(offsetof(Formation_AAK,State)==0x1cc);
static_assert(offsetof(Formation_AAK,StateCopy)==0x1dc);
static_assert(offsetof(Formation_AAK,Index)==0x218);
static_assert(offsetof(Formation_AAK,Mode)==0x22c);
static_assert(offsetof(Formation_AAK,X)==0x250);
static_assert(offsetof(Formation_AAK,Y)==0x254);
static_assert(offsetof(Formation_AAK,CopyX)==0x260);
static_assert(offsetof(Formation_AAK,CopyY)==0x264);
struct Formation_Manager_AAK {std::uint8_t Pad00[0x28];game_stl::Vector<void*> Units;std::uint8_t Order[0x24];std::int32_t Mode;std::uint8_t Pad68[0x40];std::uint32_t Pending;};
static_assert(offsetof(Formation_Manager_AAK,Units)==0x28);
static_assert(offsetof(Formation_Manager_AAK,Order)==0x40);
static_assert(offsetof(Formation_Manager_AAK,Mode)==0x64);
static_assert(offsetof(Formation_Manager_AAK,Pending)==0xa8);
struct Damage_State_AAK {std::uint8_t Pad00[0x10c];std::int32_t Frame;};
static_assert(offsetof(Damage_State_AAK,Frame)==0x10c);
struct Damage_Object_AAK {std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[0x24];float Position[3];float Direction[3];std::uint8_t Pad90[0x60];Damage_State_AAK* Damage;std::uint8_t PadF8[0x1a0];void* Type;};
static_assert(offsetof(Damage_Object_AAK,Id)==0x50);
static_assert(offsetof(Damage_Object_AAK,Position)==0x78);
static_assert(offsetof(Damage_Object_AAK,Direction)==0x84);
static_assert(offsetof(Damage_Object_AAK,Damage)==0xf0);
static_assert(offsetof(Damage_Object_AAK,Type)==0x298);
struct Damage_Type_AAK {std::uint8_t Pad00[0x54];std::uint8_t Asteroid;};
static_assert(offsetof(Damage_Type_AAK,Asteroid)==0x54);
struct Damage_Behavior_AAK {std::uint8_t Pad00[0x28];void* Owner;std::uint8_t Pad30[0x10];void* Query;};
static_assert(offsetof(Damage_Behavior_AAK,Owner)==0x28);
static_assert(offsetof(Damage_Behavior_AAK,Query)==0x40);
struct Damage_Query_AAK {
 std::uint64_t Zero;float Facing[2];float Min[2];float Max[2];float Time[2];std::uint32_t Id;std::uint32_t Other;
 std::uint8_t Pad30[0x10];game_stl::Vector<std::uint32_t>* Output;
};
static_assert(offsetof(Damage_Query_AAK,Facing)==8);
static_assert(offsetof(Damage_Query_AAK,Min)==0x10);
static_assert(offsetof(Damage_Query_AAK,Max)==0x18);
static_assert(offsetof(Damage_Query_AAK,Time)==0x20);
static_assert(offsetof(Damage_Query_AAK,Id)==0x28);
static_assert(offsetof(Damage_Query_AAK,Other)==0x2c);
static_assert(offsetof(Damage_Query_AAK,Output)==0x40);
static_assert(sizeof(Damage_Query_AAK)==0x48);
}
namespace leaf {
bool Rebuild_Movement_Formations_AAK(void* self) {
 auto* manager=static_cast<Formation_Manager_AAK*>(self);
 bool stop=true;if(manager->Mode==3 && !Has_Mask_Bits_SD(manager->Order,2))stop=false;
 game_stl::Vector<void*> included{nullptr,nullptr,nullptr};
 for(std::uint32_t i=0;i<manager->Units.size();++i){
  void* unit=manager->Units.First[i];
  if(!Any_Pointer_Entry_Accepts_Entry(self,reinterpret_cast<std::uint64_t>(unit))){
   if(included.Last==included.End){std::uint64_t value=reinterpret_cast<std::uint64_t>(unit);Insert_Qword_Vector_TB(&included,included.Last,&value);}
   else *included.Last++=unit;
  }
 }
 game_stl::Vector<Formation_AAK> formations{nullptr,nullptr,nullptr};
 Group_Movement_Formations_AAC(&included,manager->Order,&formations,&manager->Units,1);
 for(std::uint32_t i=0;i<formations.size();++i){
  auto* formation=formations.First+i;
  auto* destination=static_cast<Formation_AAK*>(Create_Indexed_Formation_CC(self));
  if(!destination)continue;
  tiny::Set_Dword_Field<0x228>(destination,formation->Index);
  if(static_cast<std::int32_t>(formation->Orders.size())!=1)continue;
  void* order=static_cast<void*>(foundation::Last_Movement_Command_At_E8(formation));
  Set_Unit_Order_UU(destination,order,0);
  const std::uint32_t count=static_cast<std::uint32_t>(formation->Units.size());
  for(std::uint32_t j=0;j<count;++j){void* unit=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14041b480)(formation,j);Add_Formation_Object_ZH(destination,unit,static_cast<std::uint8_t>(stop));}
  ::tiny::Set_Dword_Field<0x23c>(destination,formation->Mode);
  destination->CopyX=formation->X;destination->CopyY=formation->Y;destination->StateCopy=formation->State;
 }
 manager->Pending=0;
 if(formations.First){for(auto* item=formations.First;item!=formations.Last;++item)Destroy_Formation_QK(item);game_stl::Free_Storage(&formations);}
 if(included.First)game_stl::Free_Storage(&included);
 return false;
}
REIMPL_REPLACE(0x14043e5b0,leaf::Rebuild_Movement_Formations_AAK);
std::uint32_t Update_Asteroid_Field_Damage_AAK(void* self,void* object,std::uint32_t frame) {
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
 auto* behavior=static_cast<Damage_Behavior_AAK*>(self);auto* source=static_cast<Damage_Object_AAK*>(object);
 if(!source->Damage)return 0x650000;
 auto layer=static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(behavior->Owner),static_cast<std::uint8_t>(0)));
 if(layer-1u>=2 && layer!=0x20)return 0x650000;
 // Signatures from call sites 0x140437375,386,39a,3ae: rcx receiver, edx=1 only for query; al predicates.
 using Query=void*(*)(void*,std::uint32_t);using Predicate=bool(*)(void*);
 void* locomotor=(*static_cast<Query**>(behavior->Owner))[2](behavior->Owner,1);
 if(locomotor && (!(*static_cast<Predicate**>(locomotor))[0x1a8/8](locomotor) || (*static_cast<Predicate**>(locomotor))[0x1b8/8](locomotor) || (*static_cast<Predicate**>(locomotor))[0x2b0/8](locomotor)))return 0x650000;
 if(!behavior->Query){
  void* manager=*engine::modes::Manager_Field<void*,0x38>();
  // Signature from call site 0x1404373cd: rcx manager, rax query service.
  using Service=void*(*)(void*);void* service=(*static_cast<Service**>(manager))[0x238/8](manager);
  if(service)behavior->Query=::leaf::Find_Element_By_Key_Int_20_Entry(service,8);
 }
 if(*engine::config::Game_Constants_Field<float,0x1564>()==0 || *engine::config::Game_Constants_Field<float,0x1560>()==0)return 0x650000;
 bool found=false;
 if(behavior->Query){
  game_stl::Vector<std::uint32_t> results{nullptr,nullptr,nullptr};Damage_Query_AAK query;
  leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
  query.Min[0]=source->Position[0];query.Min[1]=source->Position[1];query.Max[0]=query.Min[0];query.Max[1]=query.Min[1];
  float facing[2];query.Facing[0]=Degrees_To_Cos_Sin_LB_Entry(source->Direction,facing)[0];query.Facing[1]=Degrees_To_Cos_Sin_LB_Entry(source->Direction,facing)[1];
  query.Id=source->Id;query.Other=0x3fffff;query.Zero=0;query.Output=&results;
  query.Time[0]=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.Time[1]=query.Time[0];
  Query_Swept_Ellipse_YW(behavior->Query,&query);
  for(std::uint32_t i=0;i<results.size();++i){
   auto* target=static_cast<Damage_Object_AAK*>(::collision::Find_Object_By_Id(Global_Objects_AAK(),results.First[i]));
   if(static_cast<Damage_Type_AAK*>(target->Type)->Asteroid){
    const float damage=*engine::config::Game_Constants_Field<float,0x1560>(), probability=*engine::config::Game_Constants_Field<float,0x1564>();
    if(foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0,1)<=probability)Damage_And_Emit_Surface_Effect_AAC(self,object,target,damage);
    found=true;source->Damage->Frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
   }
  }
  if(results.First)game_stl::Free_Storage(&results);
 }
 if(!found)source->Damage->Frame=-1;
 return 0x650000;
}
REIMPL_REPLACE(0x140437310,leaf::Update_Asteroid_Field_Damage_AAK);
}

namespace {
struct Flight_Motion_AAK {std::uint8_t Pad00[0x48];std::uint32_t State;std::uint8_t Pad4C[0x84];std::uint8_t Visible;std::uint8_t PadD1[3];std::int32_t Deadline;std::uint8_t PadD8[0x14];float Step;};
static_assert(offsetof(Flight_Motion_AAK,State)==0x48);
static_assert(offsetof(Flight_Motion_AAK,Visible)==0xd0);
static_assert(offsetof(Flight_Motion_AAK,Deadline)==0xd4);
static_assert(offsetof(Flight_Motion_AAK,Step)==0xec);
struct Flight_Object_AAK {std::uint8_t Pad00[0x78];float Position[3];float Direction[3];std::uint8_t Pad90[0x18];Flight_Motion_AAK* Motion;std::uint8_t PadB0[0x1e8];void* Type;void* Render;};
static_assert(offsetof(Flight_Object_AAK,Position)==0x78);
static_assert(offsetof(Flight_Object_AAK,Direction)==0x84);
static_assert(offsetof(Flight_Object_AAK,Motion)==0xa8);
static_assert(offsetof(Flight_Object_AAK,Type)==0x298);
static_assert(offsetof(Flight_Object_AAK,Render)==0x2a0);
struct Flight_Behavior_AAK {void** VTable;std::uint8_t Pad08[0x20];Flight_Object_AAK* Object;};
static_assert(offsetof(Flight_Behavior_AAK,Object)==0x28);
void Set_Flight_State_AAK(void* motion,std::uint32_t state){tiny::Set_Dword_Field<0x48>(motion,state);}
}
namespace leaf {
std::uint32_t Update_Space_Locomotor_AAK(void* self,void* object,std::int32_t frame) {
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* behavior=static_cast<Flight_Behavior_AAK*>(self);
 // Signature from call site 0x14062644b: rcx self, al predicate.
 using Predicate=bool(*)(void*);
 if(reinterpret_cast<Predicate>(behavior->VTable[0x210/8])(self)){
  std::uint32_t result=0x650000;auto* owner=behavior->Object;if(!owner || !owner->Motion)return 0x80650001;
  auto* motion=owner->Motion;
  switch(motion->State){case 4:Update_Landing_Motion_AAD(self,motion,&result);break;case 5:Initialize_Space_Flight_ZX(self,motion,&result);break;case 0x28:Advance_Evacuation_ZV(self,motion,&result);break;case 0x2c:Advance_Travel_State_AAC(self,motion,&result);break;default:break;}return result;
 }
 Flight_Motion_AAK* original=behavior->Object->Motion;
 if(!original)return 0x80650001;
 if(original->State>0x16 || ((0x480001u>>original->State)&1u)==0)return 0x80650002;
 if(!behavior->Object->Type)return 0x80650001;
 for(;;){
  if(original->State==0){Set_Flight_State_AAK(behavior->Object->Motion,0x13);continue;}
  if(original->State==0x13){
   auto* motion=behavior->Object->Motion;if(!motion || !behavior->Object->Type)return 0x80650001;
   auto* path=static_cast<Path_AAK*>(collision::Collision_Last_Ticket(motion));
   if(path){
    path->Active=1;
    float oldPosition[3],oldDirection[3],position[3],direction[3];
    std::memcpy(oldPosition,behavior->Object->Position,12);std::memcpy(oldDirection,behavior->Object->Direction,12);std::memcpy(position,oldPosition,12);std::memcpy(direction,oldDirection,12);
    auto* active=behavior->Object->Motion;void* ticket=collision::Collision_Last_Ticket(active);float step=active->Step;
    // Signature from call site 0x14062674b: rcx self, rdx path, r8d frame, r9 old position; five stack parameters.
    using Advance=void(*)(void*,void*,std::int32_t,const float*,const float*,float,float*,float*,float*);
    reinterpret_cast<Advance>(behavior->VTable[0x1d8/8])(self,ticket,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),oldPosition,oldDirection,step,position,direction,&step);
    Set_Object_Position_Pair(behavior->Object,direction);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Object),position,0);
    // Signature from call site 0x140626779: rcx self, rdx 0x30-byte output, full rax passed onward.
    float orientation[12];using Orientation=void*(*)(void*,void*);void* result=reinterpret_cast<Orientation>(behavior->VTable[0x1e8/8])(self,orientation);
    leaf::Set_Secondary_Orientation_AA(behavior->Object,result);active->Step=step;
    if(oldPosition[0]==position[0] && oldPosition[1]==position[1] && oldPosition[2]==position[2] && oldDirection[0]==direction[0] && oldDirection[1]==direction[1] && oldDirection[2]==direction[2])Set_Flight_State_AAK(motion,0x16);
    if(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path)))break;
    reinterpret_cast<LocomotorDataPackClass*>(motion)->LocomotorDataPackClass::Pop_Last_Queued_Element(behavior->Object);
   }
   Set_Flight_State_AAK(motion,0x16);break;
  }
  if(original->State!=0x16)continue;
  auto* owner=behavior->Object;float direction[3];std::memcpy(direction,owner->Direction,12);
  float x=direction[0];
  if(x!=0){float amount=Scale_By_Mode_Table_KT_Entry(owner->Type);
   if(x<0){x=amount+x;x=x<0?x:0;}else if(x>0){x=x-amount;x=x>0?x:0;}
   direction[0]=x;Set_Object_Position_Pair(behavior->Object,direction);owner=behavior->Object;
  }
  if(owner->Motion)owner->Motion->Step=0;break;
 }
 auto* input=static_cast<Flight_Object_AAK*>(object);
 if(input->Render){
  const std::int32_t index=Is_Unit_Ability_Enabled_VU(object,9,1)?1:0;
  if(!original->Visible){
   if(original->Deadline>0){float value=static_cast<float>(static_cast<std::uint32_t>(original->Deadline)-static_cast<std::uint32_t>(frame))*2.0f;float pulse[3]={value,value,value};float level=reimpl::original<float(*)(const float*)>(0x1407d8310)(pulse);level=((level*0.5f)+0.5f)*0.2f;Set_Particle_Transition_ZQ(input->Render,index,level,0.001f);}
   else if(leaf::Field_20_Is_One_FB(input->Render,index))Set_Visibility_State_VS(input->Render,index,0);
  }else {
   if(!leaf::Field_20_Is_One_FB(input->Render,index))Set_Visibility_State_VS(input->Render,index,1);
   float speed=collision::Collision_Type_Speed(behavior->Object->Type,behavior->Object);float level=0;
   if(speed>0){float ratio=(original->Step*0.8f)/speed+0.2f;if(!(ratio<0))level=ratio>1?1:ratio;}
   Set_Particle_Transition_ZQ(input->Render,index,level,0);
  }
  if(static_cast<std::uint32_t>(frame)+1==static_cast<std::uint32_t>(original->Deadline))Set_Particle_Transition_ZQ(input->Render,index,1,0.1f);
 }
 const float step=original->Step;const float limit=*engine::config::Game_Constants_Field<float,0x1554>()*1.1f;
 Set_Engine_Moving_Audio_BU(object,static_cast<std::uint8_t>(limit<=step || std::isnan(limit) || std::isnan(step)));
 Set_Engine_Idle_Audio_XJ(object,static_cast<std::uint8_t>(limit>step));return 0x650000;
}
REIMPL_REPLACE(0x140626420,leaf::Update_Space_Locomotor_AAK);
}

namespace {
struct Spawned_Effect_AAK {std::uint8_t Pad00[0x18];game_stl::String Key;std::uint8_t Pad38[0x150];void* Type;std::uint8_t Pad190[8];game_stl::String Bone;};
static_assert(offsetof(Spawned_Effect_AAK,Key)==0x18);
static_assert(offsetof(Spawned_Effect_AAK,Type)==0x188);
static_assert(offsetof(Spawned_Effect_AAK,Bone)==0x198);
struct Spawned_Data_AAK {std::uint8_t Pad00[0x39c];std::uint32_t SpawnedId;std::int32_t Countdown;std::uint8_t Pad3A4[0xc];std::int32_t Delay;std::uint32_t Frame;};
static_assert(offsetof(Spawned_Data_AAK,SpawnedId)==0x39c);
static_assert(offsetof(Spawned_Data_AAK,Countdown)==0x3a0);
static_assert(offsetof(Spawned_Data_AAK,Delay)==0x3b0);
static_assert(offsetof(Spawned_Data_AAK,Frame)==0x3b4);
struct Spawned_Object_AAK {std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3];std::uint8_t Pad84[0x7c];Spawned_Data_AAK* Data;std::uint8_t Pad108[0x190];void* Type;void* Render;std::uint8_t Pad2A8[0xf8];std::uint8_t Flags;};
static_assert(offsetof(Spawned_Object_AAK,Id)==0x50);
static_assert(offsetof(Spawned_Object_AAK,Player)==0x58);
static_assert(offsetof(Spawned_Object_AAK,Position)==0x78);
static_assert(offsetof(Spawned_Object_AAK,Data)==0x100);
static_assert(offsetof(Spawned_Object_AAK,Type)==0x298);
static_assert(offsetof(Spawned_Object_AAK,Render)==0x2a0);
static_assert(offsetof(Spawned_Object_AAK,Flags)==0x3a0);
// Movement order at rbp-0x59..+0x0b in 0x14071e290; gaps remain unwritten.
struct Spawn_Order_AAK {
 float Position[3];std::uint32_t Zero0C;std::uint32_t Zero10;std::uint32_t Sentinel14;std::uint32_t Sentinel18;std::uint32_t Sentinel1C;
 std::uint32_t Sentinel20;std::uint32_t Kind;void* Target;
 std::uint64_t Zero30;std::uint64_t Zero38;std::uint64_t Zero40;std::uint32_t Zero48;
 std::uint64_t Mask;std::uint64_t Sentinel58;std::uint32_t Zero60;std::uint32_t Flags;
};
// The qwords at +0x4c and +0x54 are unaligned in the native record.
#pragma pack(push,1)
struct Packed_Spawn_Order_AAK {
 std::uint64_t Zero00;std::uint64_t Zero08;std::uint32_t Zero10;std::uint32_t Sentinel14;std::uint32_t Sentinel18;std::uint32_t Sentinel1C;std::uint32_t Sentinel20;std::uint32_t Kind;void* Target;std::uint64_t Zero30;std::uint64_t Zero38;std::uint64_t Zero40;std::uint32_t Zero48;std::uint64_t Mask;std::uint64_t Sentinel54;std::uint32_t Zero5C;std::uint32_t Flags;
};
#pragma pack(pop)
static_assert(offsetof(Packed_Spawn_Order_AAK,Kind)==0x24);
static_assert(offsetof(Packed_Spawn_Order_AAK,Target)==0x28);
static_assert(offsetof(Packed_Spawn_Order_AAK,Mask)==0x4c);
static_assert(offsetof(Packed_Spawn_Order_AAK,Sentinel54)==0x54);
static_assert(offsetof(Packed_Spawn_Order_AAK,Zero5C)==0x5c);
static_assert(offsetof(Packed_Spawn_Order_AAK,Flags)==0x60);
static_assert(sizeof(Packed_Spawn_Order_AAK)==0x64);
}
namespace leaf {
void Update_Spawned_Effect_AAK(void* self,void* object,std::uint32_t frame) {
 if(!object)return;auto* source=static_cast<Spawned_Object_AAK*>(object);auto* data=source->Data;if(!data)return;
 if(data->Delay>0)--data->Delay;
 if(data->SpawnedId!=0x3fffff){void* spawned=::collision::Find_Object_By_Id(Global_Objects_AAK(),data->SpawnedId);if(spawned && !GameObjectClass_Has_Active_Orders_OI(spawned)){Remove_Spawned_Effect_AAF(self,object,data);return;}}
 if(data->Countdown<=0)return;if(--data->Countdown!=0)return;
 auto* effect=static_cast<Spawned_Effect_AAK*>(self);Spawned_Object_AAK* owner=nullptr;
 if(source->Data){auto* match=static_cast<Crc_Result_AAK*>(Find_Crc_Keyed_Entry(source->Data,reinterpret_cast<const std::string&>(effect->Key)));if(match->Count)owner=static_cast<Spawned_Object_AAK*>(::collision::Find_Object_By_Id(Global_Objects_AAK(),(*match->First)->ObjectId));}
 if(!owner || (owner->Flags&0x42)){Count_Selected_Behaviors_PU(object,0,1);data->Frame=frame;return;}
 float orientation[3]={0,0,0};auto* spawned=static_cast<Spawned_Object_AAK*>(Create_Object_ZI(Global_Objects_AAK(),effect->Type,source->Player,source->Position,orientation,1,0));if(!spawned)return;
 void* model=game::Get_Hierarchy_Model(source->Render);const std::int32_t index=Find_Owner_String_Index_RW(model,effect->Bone.c_str());
 float position[4];gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(object),position);
 model=game::Get_Hierarchy_Model(source->Render);float matrix[12];alHModel_Copy_Matrix_NF(model,index,matrix);position[0]=matrix[3];position[1]=matrix[7];position[2]=matrix[11];
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(spawned),position,0);data->SpawnedId=spawned->Id;
 void* sound=Select_Type_Sound_CI(spawned->Type,nullptr);Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,spawned,0,0);
 Count_Selected_Behaviors_PU(object,0,1);Dispatch_Attack_WB(spawned,owner,0,1,0,0xffffffff,0);
 Packed_Spawn_Order_AAK order;
 order.Zero00=0;order.Zero08=0;order.Zero10=0;order.Sentinel14=0x5d5e0b6b;order.Sentinel18=0x5d5e0b6b;order.Sentinel1C=0x5d5e0b6b;order.Sentinel20=0x5d5e0b6b;order.Kind=3;order.Target=owner;order.Zero30=0;order.Zero38=0;order.Zero40=0;order.Zero48=0;order.Mask=0x3f;order.Sentinel54=0x5d5e0b6b;order.Zero5C=0;order.Flags=0x1000001;
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14071e522: rcx manager, rax coordinator system.
 using System=void*(*)(void*);void* system=(*static_cast<System**>(manager))[0x228/8](manager);if(!system)return;
 void* coordinator=Create_Movement_Coordinator_UA(system);if(!coordinator)return;
 Remove_Object_From_Coordinators_NM(system,spawned);
 // Signature from call site 0x14071e557: rcx coordinator, rdx spawned, r8d=0; r9 vtable scratch.
 using Add=void(*)(void*,void*,std::uint32_t);(*static_cast<Add**>(coordinator))[3](coordinator,spawned,0);
 Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x14071e290,leaf::Update_Spawned_Effect_AAK);
}

namespace {
struct Movement_Order_AAK {float Position[3];std::uint8_t Pad0C[0x18];std::uint32_t Kind;void* Target;std::uint8_t Pad30[0x18];std::uint32_t Flags;std::uint8_t Pad4C[0x1c];};
static_assert(sizeof(Movement_Order_AAK)==0x68);
static_assert(offsetof(Movement_Order_AAK,Kind)==0x24);
static_assert(offsetof(Movement_Order_AAK,Target)==0x28);
static_assert(offsetof(Movement_Order_AAK,Flags)==0x48);
struct Moving_Group_AAK {std::uint8_t Pad00[0x10];game_stl::Vector<void*> Units;std::uint8_t Pad28[0xd0];game_stl::Vector<Movement_Order_AAK> Orders;std::uint8_t Pad110[0xc0];std::uint32_t Wait;std::uint8_t Pad1D4[0x6c];std::uint8_t Single;};
static_assert(offsetof(Moving_Group_AAK,Units)==0x10);
static_assert(offsetof(Moving_Group_AAK,Orders)==0xf8);
static_assert(offsetof(Moving_Group_AAK,Wait)==0x1d0);
static_assert(offsetof(Moving_Group_AAK,Single)==0x240);
struct Movement_Target_Type_AAK {std::uint8_t Pad00[0xa4];std::uint8_t Flag;};
static_assert(offsetof(Movement_Target_Type_AAK,Flag)==0xa4);
}
namespace leaf {
bool Advance_Group_Movement_AAK(void* self) {
 auto* group=static_cast<Moving_Group_AAK*>(self);
 if(static_cast<std::int32_t>(group->Orders.size())==0)return true;
 if(static_cast<std::int32_t>(group->Orders.size())==1)group->Single=1;
 auto* flags=group->Orders.size()?&group->Orders.Last[-1].Flags:reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(foundation::Last_Formation_Order_Fallback()) + 0x48);
 if(*flags&0x20)*flags&=~0x20u;
 if(static_cast<std::int32_t>(group->Orders.size())==1 && static_cast<std::int32_t>(group->Units.size())!=0){
  auto* order=static_cast<Movement_Order_AAK*>(foundation::Last_Formation_Order(&group->Units));
  if(order->Target){
   float targetPosition[4],position[4];void* target=Nearest_Eligible_To_Centroid_PZ(&group->Units,targetPosition);
   bool force=false;
   if(leaf::Timeout_Check_Field_2BC_Entry(order->Target) && (!target || !static_cast<Movement_Target_Type_AAK*>(static_cast<Flight_Object_AAK*>(target)->Type)->Flag))force=true;
   Clamp_Offset_Position_To_Mode_PY(order,position,target);
   if(target && (force || Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),static_cast<Ownership_Object_AAK*>(target)->Player,order->Target,1))){
    const float dy=position[1]-targetPosition[1],dx=position[0]-targetPosition[0];
    float distance=foundation::Square_Root(dy*dy+dx*dx);
    // COMISS 40,distance; JBE: unordered takes the distant path.
    if(distance<40){
     Movement_Order_AAK replacement;Copy_Record_64_JR(&replacement,order);
     replacement.Position[0]=targetPosition[0];replacement.Position[1]=targetPosition[1];replacement.Position[2]=targetPosition[2];replacement.Kind=1;replacement.Target=nullptr;
     Set_Unit_Order_UU(self,&replacement,1);
     for(std::uint32_t i=0;i<static_cast<std::uint32_t>(group->Units.size());++i)if(i<group->Units.size() && group->Units.First[i])Dispatch_Attack_WB(group->Units.First[i],nullptr,0,1,0,0xffffffff,0);
     return false;
    }
    group->Wait=0;return false;
   }
  }
 }
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14042332d: rcx manager, eax mode.
 using Mode=std::int32_t(*)(void*);
 if((*static_cast<Mode**>(manager))[0xe0/8](manager)==2 && *engine::config::Game_Constants_Field<std::uint8_t,0x1551>() && static_cast<std::int32_t>(group->Units.size())!=0 && static_cast<std::int32_t>(group->Orders.size())==1 && group->Units.size()!=0){
  auto* unit=static_cast<Flight_Object_AAK*>(group->Units.First[0]);
  // EDX retains the computed order count (1) at 0x1404233a4; callee reads DL.
  if(unit && static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(unit),static_cast<std::uint8_t>(1)))!=0){
   // Signature from call sites 0x1404233bc/3cd: rcx unit, edx interface id; r8 is scratch in the latter.
   using Query=void*(*)(void*,std::uint32_t);void* attack=(*reinterpret_cast<Query**>(unit))[2](unit,9);void* motion=(*reinterpret_cast<Query**>(unit))[2](unit,1);
   auto* order=static_cast<Movement_Order_AAK*>(foundation::Movement_Order_At(&group->Units,0));
   // Signature from call site 0x1404233f1: rcx locomotor; rdx vtable scratch; al predicate.
   using Predicate=bool(*)(void*);
   if(!order->Target || !attack || !(*static_cast<Predicate**>(motion))[0x1b8/8](motion)){
    Refresh_Object_Positions_MP(&group->Units);
    float duration=*engine::config::Game_Constants_Field<float,0x155c>();float sample=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0,duration*0.5f);
    const auto frames=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss((duration+sample)+0.5f)));
    auto* pack=unit->Motion;float direction[2];float* result=Degrees_To_Cos_Sin_LB_Entry(unit->Direction,direction);
    return !Add_Projected_Movement_TL(self,*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),frames,unit->Position,result,pack->Step,0);
   }
  }
 }
 return !Check_Movement_Completion_AAE(self);
}
REIMPL_REPLACE(0x140423070,leaf::Advance_Group_Movement_AAK);
}

namespace {
struct Transport_Type_Entry_AAK {std::uint64_t Key;void* Type;};
static_assert(sizeof(Transport_Type_Entry_AAK)==0x10);
static_assert(offsetof(Transport_Type_Entry_AAK,Type)==8);
struct Transport_Type_AAK {std::uint8_t Pad00[0x958];Transport_Type_Entry_AAK* Entries;std::int32_t Count;std::uint8_t Pad964[0x197c];void* Special;};
static_assert(offsetof(Transport_Type_AAK,Entries)==0x958);
static_assert(offsetof(Transport_Type_AAK,Count)==0x960);
static_assert(offsetof(Transport_Type_AAK,Special)==0x22e0);
struct Transport_Object_AAK {std::uint8_t Pad00[0x28];void* Owner;std::uint8_t Pad30[0x28];std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3];float Direction[3];std::uint8_t Pad90[0x208];void* Type;};
static_assert(offsetof(Transport_Object_AAK,Owner)==0x28);
static_assert(offsetof(Transport_Object_AAK,Player)==0x58);
static_assert(offsetof(Transport_Object_AAK,Position)==0x78);
static_assert(offsetof(Transport_Object_AAK,Direction)==0x84);
static_assert(offsetof(Transport_Object_AAK,Type)==0x298);
void* Transport_Interface_AAK(void* object){
 // Signature from call sites 0x1402aea..: rcx object, edx=5; rax transport interface.
 using Query=void*(*)(void*,std::uint32_t);return (*static_cast<Query**>(object))[2](object,5);
}
}
namespace leaf {
void Rebalance_Transport_Members_AAK(void* registry,void* objects,void* definition) {
 auto* input=static_cast<Pointer_Result_AAK*>(objects);auto* type=static_cast<Transport_Type_AAK*>(definition);
 std::vector<void*> selected;
 for(std::int32_t i=input->Count-1;i>=0;--i){
  void* object=input->Data[i];if(!object)continue;void* interface=Transport_Interface_AAK(object);if(!interface)continue;
  if(::gameobject::Transport_Definition(interface,object)!=definition)continue;
  selected.push_back(object);
  if(i<input->Count){Move_Qword_Range_JK(input,i,i+1,static_cast<std::uint32_t>(input->Count-i-1));--input->Count;}
 }
 const auto count=static_cast<std::int32_t>(selected.size());
 for(std::int32_t i=0;i<count;++i){void* object=selected[i];if(!object)continue;void* interface=Transport_Interface_AAK(object);if(!interface)continue;
  auto remaining=::gameobject::Transport_Member_Count(interface,object);
  for(std::int32_t j=remaining-1;j>=0;--j){
   auto* member=static_cast<Transport_Object_AAK*>(Pointer_Element_At_C8_Entry(interface,object,static_cast<unsigned>(j)));
   if(!member || member->Type!=type->Special)continue;
   Remove_Transport_Member_AAC(interface,object,member);
   if(!--remaining){selected[i]=nullptr;break;}
  }
 }
 std::uint32_t types=0;void* lastType=nullptr;
 const std::int64_t entries=type->Count;
 for(std::int64_t i=0;i<entries;++i){void* candidate=type->Entries[i].Type;if(candidate && candidate!=type->Special){++types;lastType=candidate;}}
 for(std::int32_t i=0;i<count;++i){void* object=selected[i];if(!object)continue;void* interface=Transport_Interface_AAK(object);if(!interface)continue;
  std::int32_t members=::gameobject::Transport_Member_Count(interface,object);std::int32_t j=i+1;
  while(members!=0 && members<static_cast<std::int32_t>(types) && j<count){
   for(;j<count;++j){void* donor=selected[j];if(!donor)continue;void* other=Transport_Interface_AAK(donor);if(!other)continue;
    const auto available=::gameobject::Transport_Member_Count(other,donor);
    if(available<=0 || static_cast<std::uint32_t>(available)>=types)continue;
    void* member=Pointer_Element_At_C8_Entry(other,donor,0);
    if(!Transfer_Transport_Member_AF(other,donor,interface,object,member))continue;
    if(available==1)selected[j]=nullptr;
    ++members;break;
   }
  }
 }
 for(std::int32_t i=0;i<count;++i){auto* object=static_cast<Transport_Object_AAK*>(selected[i]);if(!object)continue;void* interface=Transport_Interface_AAK(object);if(!interface)continue;
  const std::int32_t members=::gameobject::Transport_Member_Count(interface,object);
  const float ratio=static_cast<float>(members)/static_cast<float>(static_cast<std::int32_t>(types));
  // COMISS threshold,ratio; JBE includes unordered, so NaN takes the refill path.
  const float threshold=*engine::config::Game_Constants_Field<float,0x11718>();
  const bool disband=threshold>ratio;
  engine::development::Trace_Company_Refill(object,members,static_cast<std::int32_t>(types),threshold,!disband);
  if(disband){
   selected[i]=nullptr; // Never add special members to a disbanded company.
   Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(interface),object,nullptr);
  }
  else for(std::int32_t j=static_cast<std::int32_t>(types-static_cast<std::uint32_t>(members));j>0;--j){void* member=Create_Object_ZI(registry,lastType,object->Player,object->Position,object->Direction,1,0);Add_Transport_Member_AF(interface,object,member);}
 }
 for(std::int32_t i=0;i<count;++i){auto* object=static_cast<Transport_Object_AAK*>(selected[i]);if(!object)continue;auto* interface=static_cast<Transport_Object_AAK*>(Transport_Interface_AAK(object));if(!interface)continue;
  if(::gameobject::Transport_Member_Count(interface,interface->Owner)!=0)for(std::int32_t j=static_cast<std::int32_t>(types);j>0;--j){void* member=Create_Object_ZI(registry,type->Special,object->Player,object->Position,object->Direction,1,0);Add_Transport_Member_AF(interface,object,member);}
 }
}
REIMPL_REPLACE(0x1402aea10,leaf::Rebalance_Transport_Members_AAK);
}

#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
namespace {
// Fields read by Take_Control ability 0x1405b07c0.
struct Control_Ability_AAK {std::uint8_t Pad00[0x188];void* SpawnType;std::uint8_t Pad190[8];void* Attachment;float Height;std::uint8_t Pad1A4[4];void* SuccessSound;std::uint8_t Pad1B0[8];void* FailureSound;};
static_assert(offsetof(Control_Ability_AAK,SpawnType)==0x188);
static_assert(offsetof(Control_Ability_AAK,Attachment)==0x198);
static_assert(offsetof(Control_Ability_AAK,Height)==0x1a0);
static_assert(offsetof(Control_Ability_AAK,SuccessSound)==0x1a8);
static_assert(offsetof(Control_Ability_AAK,FailureSound)==0x1b8);
struct Control_Type_AAK {std::uint8_t Pad00[0x2358];std::int32_t Cost;std::uint8_t Pad235C[0x84];float GroundMultiplier;float SpaceMultiplier;};
static_assert(offsetof(Control_Type_AAK,Cost)==0x2358);
static_assert(offsetof(Control_Type_AAK,GroundMultiplier)==0x23e0);
static_assert(offsetof(Control_Type_AAK,SpaceMultiplier)==0x23e4);
struct Control_Data_AAK {std::uint8_t Pad00[0x2a4];std::uint8_t Timed;};
static_assert(offsetof(Control_Data_AAK,Timed)==0x2a4);
struct Control_Object_AAK {std::uint8_t Pad00[0x38];std::uint8_t Signal[0x18];std::uint32_t Id;std::uint32_t Index;std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3];std::uint8_t Pad84[0x7c];Control_Data_AAK* Data;std::uint8_t Pad108[8];Linked_Members_AAK* Members;std::uint8_t Pad118[0x180];Control_Type_AAK* Type;void* Render;std::uint8_t Pad2A8[0xa0];std::uint8_t LinkedSlot;std::uint8_t Pad349[0x83];std::uint8_t Captured;};
static_assert(offsetof(Control_Object_AAK,Signal)==0x38);
static_assert(offsetof(Control_Object_AAK,Index)==0x54);
static_assert(offsetof(Control_Object_AAK,Player)==0x58);
static_assert(offsetof(Control_Object_AAK,Position)==0x78);
static_assert(offsetof(Control_Object_AAK,Data)==0x100);
static_assert(offsetof(Control_Object_AAK,Members)==0x110);
static_assert(offsetof(Control_Object_AAK,Type)==0x298);
static_assert(offsetof(Control_Object_AAK,Render)==0x2a0);
static_assert(offsetof(Control_Object_AAK,LinkedSlot)==0x348);
static_assert(offsetof(Control_Object_AAK,Captured)==0x3cc);
struct Control_Player_AAK {std::uint8_t Pad00[0x70];float Credits;};
static_assert(offsetof(Control_Player_AAK,Credits)==0x70);
struct Control_Mode_AAK {std::uint8_t Pad00[0xb8];void* Data;};
static_assert(offsetof(Control_Mode_AAK,Data)==0xb8);
struct Control_Mode_Data_AAK {std::uint8_t Pad00[0x2f4];std::int32_t Mode;};
static_assert(offsetof(Control_Mode_Data_AAK,Mode)==0x2f4);
struct Control_Render_AAK {std::uint8_t Pad00[0x98];float BaseHeight;std::uint8_t Pad9C[8];float Height;};
static_assert(offsetof(Control_Render_AAK,BaseHeight)==0x98);
static_assert(offsetof(Control_Render_AAK,Height)==0xa4);
}
namespace leaf {
bool Take_Control_Of_Target_AAK(void* self,void* source,void* target) {
 auto* ability=static_cast<Control_Ability_AAK*>(self);auto* actor=static_cast<Control_Object_AAK*>(source);auto* victim=static_cast<Control_Object_AAK*>(target);auto* actual=victim;
 if(Is_Linked_Object_AAK(target) && static_cast<Ownership_Object_AAK*>(target)->Linked){
  actual=reinterpret_cast<Control_Object_AAK*>(static_cast<Ownership_Object_AAK*>(target)->Linked);
  if(!Check_Target_With_Script_Override(self,source,actual,nullptr) && !Check_Target_With_Script_Override(self,source,target,nullptr))return false;
  if(Check_Target_Exclusion_With_Script_Override(self,source,actual,nullptr) && Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr))return false;
 }else if(!Check_Target_With_Script_Override(self,source,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr))return false;
 // Signature from call site 0x1405b08b7: rcx ability, rdx source, r8 target; AL predicate, slot 5.
 using Allowed=bool(*)(void*,void*,void*);if(!(*static_cast<Allowed**>(self))[5](self,source,target))return false;
 auto* player=static_cast<Control_Player_AAK*>(Player_Record_AAK(actor->Player));float cost=actual?static_cast<float>(actual->Type->Cost):0;
 if(cost<=1)cost=0;
 else {auto* mode=static_cast<Control_Mode_AAK*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));if(mode && mode->Data)cost*=static_cast<Control_Mode_Data_AAK*>(mode->Data)->Mode==-1?actor->Type->GroundMultiplier:actor->Type->SpaceMultiplier;}
 if(!player || cost>player->Credits || 0>=cost){Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),ability->FailureSound,source,0,0);return true;}
 Refresh_Object_Then_Forward(source);Refresh_Object_Then_Forward(target);Player_Add_Credits_NF(player,-cost,0);Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),ability->SuccessSound,source,0,0);Set_Interface_46_Value(static_cast<GameObjectClass*>(source),0x3b);
 float orientation[3]={0,0,0};if(*engine::config::Game_Constants_Field<std::int32_t,0x119e8>()<1)return false;
 std::int32_t index=-1;
 for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x119e8>();++i){auto* names=*engine::config::Game_Constants_Field<game_stl::String*,0x119e0>();void* model=game::Get_Hierarchy_Model(victim->Render);index=Find_Owner_String_Index_RW(model,names[i].c_str());if(index>=0)break;}
 float position[3];float matrix[12];
 if(index>0 && alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(victim->Render),index,matrix)){position[0]=matrix[3];position[1]=matrix[7];position[2]=matrix[11]+ability->Height;}
 else {auto* render=static_cast<Control_Render_AAK*>(victim->Render);position[0]=victim->Position[0];position[1]=victim->Position[1];position[2]=victim->Position[2]+((render->Height+render->BaseHeight)+ability->Height);}
 void* spawned=Create_Object_ZI(Global_Objects_AAK(),ability->SpawnType,actor->Player,position,orientation,1,0);if(spawned)Change_Object_Animation_YF(spawned,0,0xffff,1,0,1,0,0,0,0);
 Create_Attached_Object_AAD(target,ability->Attachment);victim->Captured=1;if(actor->Data && actor->Data->Timed)Begin_Timed_Effect_UQ(source,0.3f);
 void* oldPlayer=Player_Record_AAK(victim->Player);const auto owner=actor->Player;Change_Object_Owner_ZH(target,owner,nullptr);
 if(Type_Mode_Flag_AAK(victim->Type))Query_Related_Player_Flag_OK(Global_Objects_AAK(),target,oldPlayer);
 if(victim->Index!=0x3fffff)Mark_Successor_Owner_TG(Global_Objects_AAK(),victim->Index,victim->Type,target);
 Reset_Owner_Type_AAK(static_cast<Ownership_Object_AAK*>(target));Register_Object_And_Children_OR(Global_Objects_AAK(),target,actor->Player);
 if(Is_Linked_Object_AAK(target)){
  void* currentPlayer=Player_Record_AAK(victim->Player);if(Type_Mode_Flag_AAK(actual->Type))Query_Related_Player_Flag_OK(Global_Objects_AAK(),actual,currentPlayer);Refresh_Object_Then_Forward(actual);
  if(actual->LinkedSlot!=0xff && actual->Members){auto* members=actual->Members;const std::int64_t count=members->Count;for(std::int64_t i=0;i<count;++i){if(static_cast<std::int32_t>(i)>=members->Count)continue;auto* member=static_cast<Control_Object_AAK*>(members->Data[i]);if(!member || member==victim)continue;member->Captured=1;if(Type_Mode_Flag_AAK(member->Type))Query_Related_Player_Flag_OK(Global_Objects_AAK(),member,currentPlayer);if(member->Index!=0x3fffff)Mark_Successor_Owner_TG(Global_Objects_AAK(),member->Index,member->Type,member);Reset_Owner_Type_AAK(reinterpret_cast<Ownership_Object_AAK*>(member));}}
 }
 auto* object=static_cast<Ownership_Object_AAK*>(target);const std::uint32_t id=object->Slot50!=0xff?0x50:object->Slot4F!=0xff?0x4f:object->Slot56!=0xff?0x56:0;
 // Signature from call site 0x1405b0dd2: rcx target, edx interface ID, RAX interface; slot 2.
 using Query=void*(*)(void*,std::uint32_t);if(id){void* interface=(*static_cast<Query**>(target))[2](target,id);if(interface)Eject_Garrison_Members_AAB(interface,target,0);}
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),actor->Signal,0x29,0);return true;
}
REIMPL_REPLACE(0x1405b07c0,leaf::Take_Control_Of_Target_AAK);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
namespace {
// ProductionBehaviorClass update 0x140402840, queue and object fields.
struct Production_Type_AAK {std::uint8_t Pad00[0xf8];game_stl::String Name;std::uint8_t Pad118[0x28];game_stl::WString DisplayName;std::uint8_t Pad160[0x734];std::int32_t Technology;std::uint8_t Pad898[0xbc8];void* GalacticSound;std::uint8_t Pad1468[0x38];void* TacticalSound;std::uint8_t Pad14A8[0xf0];void* Speech;std::uint8_t Pad15A0[0x68];void* Playback;};
static_assert(offsetof(Production_Type_AAK,Name)==0xf8);
static_assert(offsetof(Production_Type_AAK,DisplayName)==0x140);
static_assert(offsetof(Production_Type_AAK,Technology)==0x894);
static_assert(offsetof(Production_Type_AAK,GalacticSound)==0x1460);
static_assert(offsetof(Production_Type_AAK,TacticalSound)==0x14a0);
static_assert(offsetof(Production_Type_AAK,Speech)==0x1598);
static_assert(offsetof(Production_Type_AAK,Playback)==0x1608);
struct Production_Item_AAK {void** VTable;Production_Type_AAK* Type;std::uint8_t Pad10[0x10];std::int32_t Player;std::uint8_t Pad24[0xc];void* Created;};
static_assert(offsetof(Production_Item_AAK,Type)==8);
static_assert(offsetof(Production_Item_AAK,Player)==0x20);
static_assert(offsetof(Production_Item_AAK,Created)==0x30);
struct Production_Queue_AAK {void* VTable;Production_Item_AAK** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Production_Queue_AAK)==0x18);
static_assert(offsetof(Production_Queue_AAK,Data)==8);
static_assert(offsetof(Production_Queue_AAK,Count)==0x10);
static_assert(offsetof(Production_Queue_AAK,Capacity)==0x14);
struct Production_Data_AAK {std::uint8_t Pad00[8];Production_Queue_AAK Queues[2];};
static_assert(offsetof(Production_Data_AAK,Queues)==8);
struct Production_Planet_AAK {std::uint8_t Pad00[0xc8];void** Orbit;std::int32_t OrbitCount;std::uint8_t PadD4[0x68];std::int32_t StarbaseOwner;};
static_assert(offsetof(Production_Planet_AAK,Orbit)==0xc8);
static_assert(offsetof(Production_Planet_AAK,OrbitCount)==0xd0);
static_assert(offsetof(Production_Planet_AAK,StarbaseOwner)==0x13c);
struct Production_Object_AAK {std::uint8_t Pad00[0x38];std::uint8_t Signal[0x18];std::uint8_t Pad50[8];std::int32_t Player;std::uint8_t Pad5C[0x5c];Production_Planet_AAK* Planet;void* Fleet;std::uint8_t PadC8[8];Production_Data_AAK* Data;std::uint8_t PadD8[0x1c0];Production_Type_AAK* Type;std::uint8_t Pad2A0[0x8c];float Progress;std::uint8_t Pad330[6];std::uint8_t ContainedSlot;std::uint8_t Pad337[0x69];std::uint8_t Flags;};
static_assert(offsetof(Production_Object_AAK,Signal)==0x38);
static_assert(offsetof(Production_Object_AAK,Player)==0x58);
static_assert(offsetof(Production_Object_AAK,Planet)==0xb8);
static_assert(offsetof(Production_Object_AAK,Fleet)==0xc0);
static_assert(offsetof(Production_Object_AAK,Data)==0xd0);
static_assert(offsetof(Production_Object_AAK,Type)==0x298);
static_assert(offsetof(Production_Object_AAK,Progress)==0x32c);
static_assert(offsetof(Production_Object_AAK,ContainedSlot)==0x336);
static_assert(offsetof(Production_Object_AAK,Flags)==0x3a0);
struct Production_Fleet_AAK {std::uint8_t Pad00[0x94];std::uint8_t Enemy;};
static_assert(offsetof(Production_Fleet_AAK,Enemy)==0x94);
struct Production_Player_AAK {std::uint8_t Pad00[0x4c];std::int32_t Id;std::uint8_t Pad50[0x12];std::uint8_t AI;std::uint8_t Pad63[5];game_stl::String* Name;float Credits;};
static_assert(offsetof(Production_Player_AAK,Id)==0x4c);
static_assert(offsetof(Production_Player_AAK,AI)==0x62);
static_assert(offsetof(Production_Player_AAK,Name)==0x68);
static_assert(offsetof(Production_Player_AAK,Credits)==0x70);
bool Production_Bit_AAK(void* type,std::int32_t bit){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1);}
bool Production_Cancel_AAK(void* self,Production_Object_AAK* planet,Production_Item_AAK* item,
                           std::int32_t category,const char* reason){
 if(engine::development::Background()&&(engine::development::Environment("EAW_FORK_RECONSTRUCT")=="1"||
    engine::development::Environment("EAW_FORK_HAVEN")=="outpost")){
  std::fprintf(stderr,"Fork interrupted order: planet=%s type=%s player=%d reason=%s\n",
    planet->Type->Name.c_str(),item->Type->Name.c_str(),item->Player,reason);
  std::fflush(stderr);
 }
 leaf::Debug_Printf_RZ("Planet %s: cancelled production of %s (%s).\n",
                       planet->Type->Name.c_str(),item->Type->Name.c_str(),reason);
 // Automatic interruptions send the usual cancellation signal without a
 // player refund. The queue owns the record until the callbacks return.
 return engine::production::Cancel_Order(self,planet,category,nullptr,false,
                                         engine::production::Cancel_Target::Slot,item->Type,0)!=nullptr;
}
}
namespace leaf {
std::uint32_t Update_Production_Queues_AAK(void* self,void* object,std::uint32_t frame){
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
 auto* planet=static_cast<Production_Object_AAK*>(object);auto* data=planet->Data;
 // Signature from call site 0x14040288e: rcx object, edx=3; RAX production interface, slot 2.
 using Query=void*(*)(void*,std::uint32_t);void* interface=(*static_cast<Query**>(object))[2](object,3);if(!interface)return 0x650000;
 for(std::int32_t i=0;i<2;++i)Update_Production_Queue_ZN(Pointer_Pair_At_38(data,i),object);
 const bool strike=engine::unrest::Striking(object);
 for(std::int32_t i=0;i<2;++i){auto* queue=&data->Queues[i];const auto initialCount=queue->Count;if(initialCount<1)continue;auto* item=queue->Data[0];auto* orbital=planet->Planet;
  if(Production_Bit_AAK(item->Type,0x5e)||Production_Bit_AAK(item->Type,0x60)||Production_Bit_AAK(item->Type,4)||Production_Bit_AAK(item->Type,0x61)){
   if(orbital->StarbaseOwner!=item->Player){Production_Cancel_AAK(self,planet,item,i,"station ownership lost");return 0x650000;}
  }
  if(Production_Bit_AAK(item->Type,0x5c) && !reimpl::original<bool(*)(void*,void*)>(0x1402b0470)(Global_Objects_AAK(),object)){
   bool enemy=false;
   for(std::int32_t j=0;j<orbital->OrbitCount;++j){auto* other=static_cast<Production_Object_AAK*>(orbital->Orbit[j]);if(other && other->Fleet && !(other->Flags&2) && other->Player!=item->Player && !static_cast<std::uint8_t>(Get_Object_Gate(other)) && static_cast<Production_Fleet_AAK*>(other->Fleet)->Enemy==1){enemy=true;break;}}
   if(enemy){
    const auto builder=item->Player;
    if(!Production_Cancel_AAK(self,planet,item,i,"hostile fleet in orbit"))return 0x650000;
    if(builder!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))return 0x650000;
    game_stl::WString format;Copy_Construct_WString(&format,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_TOOLTIP_INTERRUPTED_PRODUCTION"));game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    Format_Wide_String_TZ(&text,format.c_str(),planet->Type->DisplayName.c_str());float color[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,0,193,91,255);Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,color,1,nullptr);game_stl::Tidy(&text);game_stl::Tidy(&format);return 0x650000;
   }
  }
  item=queue->Data[0];
  // Preserve remaining work with the same timer refresh used for an unfunded queue.
  if(strike && item->Player==planet->Player){Update_Registry_From_Scale_SA(item);continue;}
  if(reimpl::original<std::uint8_t(*)(void*)>(0x140498f70)(item)==1){
   if(i==0 && Count_Entries_Without_Flag2_Entry(interface,object)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()){void* first=Planetary_Find_Owner_NF(interface);void* second=reimpl::original<void*(*)(void*)>(0x1403f9220)(interface);if(first && second && first!=second)continue;}
   if(queue->Count>0){const auto remaining=queue->Count-1;if(remaining){if(queue->Capacity&0x80000000)std::memmove(queue->Data,queue->Data+1,static_cast<std::size_t>(remaining)*sizeof(*queue->Data));else for(std::int32_t j=0;j<remaining;++j)queue->Data[j]=queue->Data[j+1];}--queue->Count;}
   auto* type=item->Type;*engine::ui::Command_Bar_At<std::uint8_t,0x140b29088>()=0;
   if(type->Playback)Queue_Playback_TX(audio::Music_Field<void,0x0>(),type->Playback,4,1,0);
   if(type->Speech)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),type->Speech);
   else {void* player=Player_Record_AAK(item->Player);if(Current_Pointer(::players::Primary_Field<void>())==player){void* manager=*engine::modes::Manager_Field<void*,0x38>();if(manager){
    // Signature from call sites 0x140402b57/2c36: rcx mode manager, AL predicate; slots 31 and 30.
    using Predicate=std::uint8_t(*)(void*);if((*static_cast<Predicate**>(manager))[31](manager)==1){if(type->GalacticSound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->GalacticSound,0,0,0);game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));name.Size=0x23;name.Capacity=0x2f;std::memcpy(name.Pointer,"Galactic_Build_Complete_Planet_Ping",0x23);name.Pointer[0x23]=0;Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name),object);game_stl::Tidy(&name);}
    else {manager=*engine::modes::Manager_Field<void*,0x38>();if(manager && (*static_cast<Predicate**>(manager))[30](manager)==1 && type->TacticalSound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->TacticalSound,0,0,0);}
   }}}
   auto* player=static_cast<Production_Player_AAK*>(Player_Record_AAK(item->Player));
   if(type->Technology)Set_Technology_Level_YD(player,type->Technology,1,1);
   else {item->Created=Create_Constructed_Object_AAC(self,type,object,item->Player);if(!item->Created && !Production_Bit_AAK(type,0x5c) && !Production_Bit_AAK(type,0x5b) && !Production_Bit_AAK(type,0x60) && !Production_Bit_AAK(type,0x5f)){float refund=Refund_Remaining_Credits_SY(self,item,player);leaf::Debug_Printf_RZ("Planet %s: %s was not created and placed - Refunding %.2f credits to %s player (ID %d)\012",planet->Type->Name.c_str(),type->Name.c_str(),static_cast<double>(refund),player->Name->c_str(),player->Id);}}
   Add_Reference_Count_QJ(player,reinterpret_cast<std::uint64_t>(type),1);Dispatch_Optional_Signal_UB(statics::Signal_Generator(),planet->Signal,4,reinterpret_cast<std::uintptr_t>(item));
   auto* created=static_cast<Production_Object_AAK*>(item->Created);if(created){if(player->AI){reimpl::original<void(*)(void*,void*,void*)>(0x14001fa90)(interface,object,player);created=static_cast<Production_Object_AAK*>(item->Created);}if(created->ContainedSlot!=0xff){Production_Queue_AAK members{nullptr,nullptr,0,0x80000000};engine::modes::Install_Vector_Table(&members,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(created,&members,0);if(members.Count>0 && members.Data[0])reinterpret_cast<Production_Object_AAK*>(members.Data[0])->Progress=reimpl::original<float(*)(void*)>(0x140499000)(item);if(members.Data){if(members.Capacity&0x80000000){HeapFree(GetProcessHeap(),0,members.Data);}else game_stl::Game_Delete(members.Data,0);}}else created->Progress=reimpl::original<float(*)(void*)>(0x140499000)(item);}
   // Signature from call site 0x140402ee3: rcx item, edx deleting flag 1; slot 1.
   using Destroy=void*(*)(void*,std::uint32_t);reinterpret_cast<Destroy>(item->VTable[1])(item,1);if(initialCount>=2)Reset_First_Task_SZ(self,object,i);planet->Flags|=1;
  }else {auto* player=static_cast<Production_Player_AAK*>(Player_Record_AAK(item->Player));bool advance=true;if(static_cast<std::uint8_t>(Flag62_Zero_Or_Global_Byte(player))){float cost=reimpl::original<float(*)(void*)>(0x140498ec0)(item);if( ::players::Control_Source_Present<std::uint8_t, void*>(player)==1 && !player->AI){if(!Spend_Budget_TX(Pointer_Pair_At_38(data,i),cost))advance=false;}else if(!(player->Credits>=cost))advance=false;else Player_Add_Credits_NF(player,-cost,0);}if(advance){Announce_Countdown_VA(self,item);reimpl::original<void(*)(void*)>(0x140499070)(item);}else Update_Registry_From_Scale_SA(item);}
 }
 return 0x650000;
}
REIMPL_REPLACE(0x140402840,leaf::Update_Production_Queues_AAK);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
// Tactical marker list/hash fields and shadow handle, 0x140040aa0.
struct Marker_Node_AAK {Marker_Node_AAK* Next;Marker_Node_AAK* Prev;std::int32_t Id;std::uint8_t Pad14[4];void* Shadow;};
static_assert(sizeof(Marker_Node_AAK)==0x20);
static_assert(offsetof(Marker_Node_AAK,Id)==0x10);
static_assert(offsetof(Marker_Node_AAK,Shadow)==0x18);
struct Marker_Bucket_AAK {Marker_Node_AAK* First;Marker_Node_AAK* Last;};
struct Marker_Controller_AAK {std::uint8_t Pad00[0x890];void* Object;std::uint8_t Pad898[8];Marker_Node_AAK* Head;std::uint64_t Count;Marker_Bucket_AAK* Buckets;std::uint8_t Pad8B8[0x10];std::uint64_t Mask;std::uint8_t Pad8D0[8];std::uint8_t Allowed;};
static_assert(offsetof(Marker_Controller_AAK,Object)==0x890);
static_assert(offsetof(Marker_Controller_AAK,Head)==0x8a0);
static_assert(offsetof(Marker_Controller_AAK,Count)==0x8a8);
static_assert(offsetof(Marker_Controller_AAK,Buckets)==0x8b0);
static_assert(offsetof(Marker_Controller_AAK,Mask)==0x8c8);
static_assert(offsetof(Marker_Controller_AAK,Allowed)==0x8d8);
struct Marker_Object_Type_AAK {std::uint8_t Pad00[0x318];float Scale;std::uint8_t Pad31C[0x33c];float Radius;};
static_assert(offsetof(Marker_Object_Type_AAK,Scale)==0x318);
static_assert(offsetof(Marker_Object_Type_AAK,Radius)==0x658);
struct Marker_Object_AAK {std::uint8_t Pad00[0x50];std::int32_t Id;std::uint8_t Pad54[4];std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3];std::uint8_t Pad84[0x214];Marker_Object_Type_AAK* Type;std::uint8_t Pad2A0[0xa8];std::uint8_t LinkedSlot;std::uint8_t Pad349[0x59];std::uint8_t Flags;};
static_assert(offsetof(Marker_Object_AAK,Id)==0x50);
static_assert(offsetof(Marker_Object_AAK,Player)==0x58);
static_assert(offsetof(Marker_Object_AAK,Position)==0x78);
static_assert(offsetof(Marker_Object_AAK,Type)==0x298);
static_assert(offsetof(Marker_Object_AAK,LinkedSlot)==0x348);
static_assert(offsetof(Marker_Object_AAK,Flags)==0x3a2);
struct Marker_Subsystem_AAK {std::uint8_t Pad00[0x20];void* Scene;};
static_assert(offsetof(Marker_Subsystem_AAK,Scene)==0x20);
struct Marker_Shadow_AAK {std::uint8_t Pad00[0xe0];std::uint32_t Texture;};
static_assert(offsetof(Marker_Shadow_AAK,Texture)==0xe0);
struct Marker_Rect_AAK {float AxisX[2];float AxisY[2];float Origin[2];float Rest[2];};
static_assert(sizeof(Marker_Rect_AAK)==0x20);
struct Marker_Formation_AAK {std::uint8_t Pad00[0x258];Marker_Rect_AAK Rect;};
static_assert(sizeof(Marker_Formation_AAK)==0x278);
static_assert(offsetof(Marker_Formation_AAK,Rect)==0x258);
#pragma pack(push,1)
struct Marker_Order_AAK {float Position[3];std::uint32_t Zero0C;std::uint64_t Zero10;std::uint32_t Sentinel18;std::uint32_t Sentinel1C;std::uint32_t Sentinel20;std::uint32_t Kind;void* Target;std::uint64_t Zero30;std::uint64_t Zero38;std::uint32_t Zero40;float Yaw;std::uint32_t Mode;std::uint64_t Mask;std::uint64_t Sentinel54;std::uint8_t Flag5C;std::uint16_t Zero5D;std::uint8_t Flag5F;std::uint32_t Flags;};
#pragma pack(pop)
static_assert(sizeof(Marker_Order_AAK)==0x64);
static_assert(offsetof(Marker_Order_AAK,Yaw)==0x44);
static_assert(offsetof(Marker_Order_AAK,Mask)==0x4c);
static_assert(offsetof(Marker_Order_AAK,Flag5C)==0x5c);
static_assert(offsetof(Marker_Order_AAK,Flags)==0x60);
std::uint64_t Marker_Hash_AAK(std::int32_t id){std::uint32_t value=(static_cast<std::uint32_t>(id)^0xdeadbeef)&0x7fffffff;const auto high=static_cast<std::uint32_t>((static_cast<std::uint64_t>(value)*0x69c16bd)>>32);const auto quotient=(((value-high)>>1)+high)>>16;const auto remainder=value-quotient*0x1f31d;std::uint32_t result=remainder*0x41a7-quotient*0xb14;if(static_cast<std::int32_t>(result)<0)result+=0x7fffffff;return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(result)));}
Marker_Node_AAK* Find_Marker_AAK(Marker_Controller_AAK* self,std::int32_t id){auto* bucket=&self->Buckets[Marker_Hash_AAK(id)&self->Mask];auto* node=bucket->Last;if(node==self->Head)return self->Head;while(node->Id>id){if(node==bucket->First)return self->Head;node=node->Prev;}return node->Id<id?self->Head:node;}
void Marker_Ref_AAK(void* shadow,std::uint32_t slot){
 // Signature from call sites 0x140040d1c/de0/dfb/0x1400413ba/14be: rcx shadow only; slots 0 retain and 1 release.
 using Ref=void(*)(void*);(*static_cast<Ref**>(shadow))[slot](shadow);
}
}
namespace leaf {
bool Update_Tactical_Markers_AAK(void* self,const float* screen,std::uint8_t force){
 auto* controller=static_cast<Marker_Controller_AAK*>(self);if(!controller->Object)return false;
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x140040b15: rcx mode manager, EAX mode; slot 28.
 using Mode=std::int32_t(*)(void*);if((*static_cast<Mode**>(manager))[28](manager)!=1)return false;
 if(!force && *engine::simulation::Synchronizer_Field<std::int32_t,0x0>()%3)return false;
 void* scene=static_cast<Marker_Subsystem_AAK*>(Global_Objects_AAK())->Scene;
 // Signature from call site 0x140040b5b: rcx scene subsystem, RAX scene; slot 32.
 using Scene=void*(*)(void*);scene=(*static_cast<Scene**>(scene))[32](scene);if(!scene)return false;void* terrain=SceneClass_Get_Root_LW(scene);if(!terrain)return false;
 game_stl::Vector<void*> objects{};game_stl::Vector<std::uint32_t> missing{};
 auto cleanup=[&](){if(missing.First)game_stl::Free_Storage(&missing);if(objects.First)game_stl::Free_Storage(&objects);};
 for(auto* node=controller->Head->Next;node!=controller->Head;node=node->Next){const auto id=static_cast<std::uint32_t>(node->Id);void* object=::collision::Find_Object_By_Id(Global_Objects_AAK(),id);if(!object){if(missing.Last!=missing.End)*missing.Last++=id;else Insert_Dword_Reallocate_TA(&missing,missing.Last,&id);}else {if(objects.Last!=objects.End)*objects.Last++=object;else {const auto value=reinterpret_cast<std::uint64_t>(object);Insert_Qword_Vector_TB(&objects,objects.Last,&value);}}}
 for(std::uint32_t i=0;i<missing.size();++i){auto* node=Find_Marker_AAK(controller,static_cast<std::int32_t>(missing.First[i]));if(node==controller->Head)continue;void* shadow=node->Shadow;if(shadow)Marker_Ref_AAK(shadow,0);Remove_Reference_NT(terrain,shadow);auto* bucket=&controller->Buckets[Marker_Hash_AAK(node->Id)&controller->Mask];if(bucket->Last==node){if(bucket->First==node)bucket->First=bucket->Last=controller->Head;else bucket->Last=node->Prev;}else if(bucket->First==node)bucket->First=node->Next;--controller->Count;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;if(node->Shadow)Marker_Ref_AAK(node->Shadow,1);game_stl::Game_Delete(node,0x20);if(shadow)Marker_Ref_AAK(shadow,1);}
 manager=*engine::modes::Manager_Field<void*,0x38>();if(!manager){cleanup();return false;}
 float point[3]={0,0,0};Screen_Terrain_Point_TA(manager,_mm_cvttss_si32(_mm_set_ss(screen[0])),_mm_cvttss_si32(_mm_set_ss(screen[1])),point);float euler[3];auto* origin=static_cast<Marker_Object_AAK*>(controller->Object);Direction_To_Euler_BV(euler,origin->Position,point);
 const auto random=*engine::simulation::Random_State_Field<std::uint32_t>();game_stl::Vector<Marker_Formation_AAK> formations{};Marker_Order_AAK order;
 order.Position[0]=origin->Position[0];order.Position[1]=origin->Position[1];order.Position[2]=origin->Position[2];order.Zero0C=0;order.Zero10=0;order.Sentinel18=0x5d5e0b6b;order.Sentinel1C=0x5d5e0b6b;order.Sentinel20=0x5d5e0b6b;order.Kind=1;order.Target=nullptr;order.Zero30=0;order.Zero38=0;order.Zero40=0;order.Yaw=euler[2];order.Mode=4;order.Mask=0x3f;order.Sentinel54=0x5d5e0b6b;order.Flag5C=1;order.Zero5D=0;order.Flag5F=1;order.Flags=0x1000001;
 Group_Movement_Formations_AAC(&objects,&order,&formations,&objects,0);*engine::simulation::Random_State_Field<std::uint32_t>()=random;
 game_stl::String text;text.Pointer=static_cast<char*>(game_stl::Game_New(0x20));text.Size=0x11;text.Capacity=0x1f;std::memcpy(text.Pointer,"Invalid_Move_Land",0x11);text.Pointer[0x11]=0;const auto invalid=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&text);game_stl::Tidy(&text);
 text.Pointer=static_cast<char*>(game_stl::Game_New(0x20));text.Size=0x10;text.Capacity=0x1f;std::memcpy(text.Pointer,"Yellow_Move_Land",0x10);text.Pointer[0x10]=0;const auto yellow=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&text);game_stl::Tidy(&text);
 bool allowed=true;
 for(std::uint32_t i=0;i<objects.size();++i){auto* object=static_cast<Marker_Object_AAK*>(objects.First[i]);if(!object || !object->Type)continue;for(std::uint32_t j=0;j<formations.size();++j){auto* formation=&formations.First[j];if(!reimpl::original<bool(*)(void*,void*)>(0x14041c0a0)(formation,object))continue;std::uint8_t valid=1;if(reimpl::original<bool(*)(void*,void*,std::uint8_t*)>(0x14041c0d0)(formation,object,&valid) && !valid)allowed=false;break;}}
 for(std::uint32_t i=0;i<objects.size();++i){auto* object=static_cast<Marker_Object_AAK*>(objects.First[i]);if(!object || !object->Type)continue;auto* type=object->Type;
  for(std::uint32_t j=0;j<formations.size();++j){auto* formation=&formations.First[j];if(!reimpl::original<bool(*)(void*,void*)>(0x14041c0a0)(formation,object))continue;std::uint8_t valid=1;if(!reimpl::original<bool(*)(void*,void*,std::uint8_t*)>(0x14041c0d0)(formation,object,&valid))break;Marker_Rect_AAK rect;Copy_Oriented_Rect_BV(&rect,&formation->Rect);float local[3]={0,0,0};if(!reimpl::original<bool(*)(void*,void*,float*)>(0x14041a8d0)(formation,object,local))break;
   const float x=(rect.Origin[0]+rect.AxisX[0]*local[0])+rect.AxisY[0]*local[1];const float y=(rect.Origin[1]+rect.AxisX[1]*local[0])+rect.AxisY[1]*local[1];const float z=Terrain_Bilinear_Height_CE(terrain,x,y);auto* node=Find_Marker_AAK(controller,object->Id);if(node==controller->Head)break;void* shadow=node->Shadow;if(shadow)Marker_Ref_AAK(shadow,0);const float size=type->Radius*type->Scale;float position[3]={x,y,z};float dimensions[2]={size,size};Update_Terrain_Shadow_Transform_TM(shadow,position,0,dimensions,1);
   std::uint32_t texture=yellow;bool update=true;
   if(!valid){texture=invalid;allowed=false;}else if(allowed){auto* player=static_cast<Production_Player_AAK*>(Player_Record_AAK(object->Player));if(!player || !player->Name)update=false;else {bool flagged=(object->Flags&0x12)!=0;if(object->LinkedSlot!=0xff){
    // Signature from call site 0x140041461: rcx object, edx=0x16; RAX interface; slot 2.
    using Query=void*(*)(void*,std::uint32_t);void* linked=(*reinterpret_cast<Query**>(object))[2](object,0x16);if(linked && collision::Interface_Member_Count(linked)>0){auto* member=static_cast<Marker_Object_AAK*>(collision::Interface_Member_At(linked,0));const bool childFlag=(member->Flags&0x12)!=0;flagged=flagged | childFlag;}}
    texture=reimpl::original<std::uint32_t(*)(void*,std::uint8_t)>(0x14033e4d0)(player->Name,flagged?1:0);
   }}
   if(update){static_cast<Marker_Shadow_AAK*>(shadow)->Texture=texture;Set_Byte_2c_Unless_Owner_Thread(shadow,1);}if(shadow)Marker_Ref_AAK(shadow,1);break;
  }
 }
 controller->Allowed=allowed?1:0;if(formations.First){for(auto* formation=formations.First;formation!=formations.Last;++formation)Destroy_Formation_QK(formation);game_stl::Free_Storage(&formations);}cleanup();return true;
}
REIMPL_REPLACE(0x140040aa0,leaf::Update_Tactical_Markers_AAK);
}
