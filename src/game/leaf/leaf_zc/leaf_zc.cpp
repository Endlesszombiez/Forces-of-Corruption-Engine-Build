#include "game/render/model_asset_names.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/ai/instantiated_goal.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/texture_references.hpp"
#include "game/foundation/owner_groups.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/render/renderable.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/terrain_material.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// Original names unknown; fields follow 14056ac32 and 1405382bf.
struct Shield_Type_ZC { std::uint8_t Pad[0x1430]; void* Sound; };
struct Shield_Object_ZC { std::uint8_t Pad[0x298]; Shield_Type_ZC* Type; };
struct Sound_ZC { std::uint8_t Pad[0xbc]; float Volume; };
struct History_ZC { std::uint8_t Pad[0x20]; std::int32_t Layer; };
struct History_Owner_ZC { std::uint8_t Pad[0x50]; History_ZC** First; History_ZC** Last; };
struct History_Object_ZC { std::uint8_t Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(Shield_Type_ZC,Sound)==0x1430);
static_assert(offsetof(Shield_Object_ZC,Type)==0x298);
static_assert(offsetof(Sound_ZC,Volume)==0xbc);
static_assert(offsetof(History_ZC,Layer)==0x20);
static_assert(offsetof(History_Owner_ZC,First)==0x50);
static_assert(offsetof(History_Owner_ZC,Last)==0x58);
static_assert(offsetof(History_Object_ZC,Id)==0x50);
// 1402fd253 scans byte +8 of each 0x68 record; the computed destination
// at (index+0x55)*0x68 is exactly eight bytes before that scan byte.
struct Arrow_ZC {
    std::uint8_t Pad[8]; std::uint8_t Active; std::uint8_t Source_Visible;
    std::uint8_t Follow; std::uint8_t PadB; std::uint32_t Frame;
    void* Source; void* Target; std::uint32_t Value_A; std::uint32_t Value_B;
    char Text[0x40];
};
struct Arrow_Owner_ZC { std::uint8_t Pad[0x211c]; std::uint32_t Frame; std::uint8_t PadB[0x168]; Arrow_ZC Arrows[10]; std::uint8_t Loaded; };
static_assert(sizeof(Arrow_ZC)==0x68);
static_assert(offsetof(Arrow_ZC,Active)==8);
static_assert(offsetof(Arrow_ZC,Source_Visible)==9);
static_assert(offsetof(Arrow_ZC,Follow)==10);
static_assert(offsetof(Arrow_ZC,Frame)==0xc);
static_assert(offsetof(Arrow_ZC,Source)==0x10);
static_assert(offsetof(Arrow_ZC,Target)==0x18);
static_assert(offsetof(Arrow_ZC,Value_A)==0x20);
static_assert(offsetof(Arrow_ZC,Value_B)==0x24);
static_assert(offsetof(Arrow_ZC,Text)==0x28);
static_assert(offsetof(Arrow_Owner_ZC,Frame)==0x211c);
static_assert(offsetof(Arrow_Owner_ZC,Arrows)==0x2288);
static_assert(offsetof(Arrow_Owner_ZC,Loaded)==0x2698);
}
namespace leaf {
// CRT initializer callback; both callees take no parameters.
std::uint32_t Restore_Rendering_ZC() { Restore_D3d_Resources_ML(); Initialize_Primitive_Rendering_YV(); return 0; }
REIMPL_REPLACE(0x14017a400,leaf::Restore_Rendering_ZC);
// BaseShieldBehaviorClass slot 11. XMM3 carries the fourth argument;
// the stale integer R9 is not an additional argument.
void Refresh_Base_Shield_ZC(void* self,void* object) {
    reimpl::original<void(*)(void*,void*)>(0x14056ad00)(self,object);
    if(Update_Shield_State_YV(self,object,1)==1) {
        void* sound=static_cast<Shield_Object_ZC*>(object)->Type->Sound;
        if(sound) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,static_cast<Sound_ZC*>(sound)->Volume,0);
    }
}
REIMPL_REPLACE(0x14056ac00,leaf::Refresh_Base_Shield_ZC);
bool Query_Object_History_ZC(void* self,void* object,const float* rectangle,float time) {
    if(!object) return false;
    auto layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));
    auto* owner=static_cast<History_Owner_ZC*>(self);
    auto** first=owner->First;
    const auto count=static_cast<std::uint64_t>(owner->Last-first);
    for(std::uint32_t i=0;i<count;++i) {
        if(first[i]->Layer==layer) return Query_Swept_History_ZA(first[i],rectangle,time,static_cast<History_Object_ZC*>(object)->Id,0x3fffff);
    }
    return false;
}
REIMPL_REPLACE(0x140538290,leaf::Query_Object_History_ZC);
void Add_Tutorial_Arrow_ZC(void* self,void* source,void* target,const char* text,std::uint8_t follow,std::uint32_t value_a,std::uint32_t value_b) {
    auto* owner=static_cast<Arrow_Owner_ZC*>(self);
    if(!owner->Loaded) Load_Ten_Render_Models_YZ(self,engine::graphics::model_names::Tutorial_Arrow);
    std::uint32_t i=0;
    while(owner->Arrows[i].Active) { if(++i==10) return; }
    auto* arrow=&owner->Arrows[i];
    if(!arrow) return;
    arrow->Source=source; arrow->Target=target;
    if(text) { char* destination=arrow->Text; do { *destination++=*text; } while(*text++); }
    else arrow->Text[0]=0;
    arrow->Source_Visible=source && !reimpl::original<bool(*)(void*)>(0x14034ceb0)(source);
    arrow->Frame=owner->Frame; arrow->Value_A=value_a; arrow->Value_B=value_b; arrow->Follow=follow;
    if(follow && !target) return;
    arrow->Active=1; Position_Interface_Object_ST(self,arrow);
}
REIMPL_REPLACE(0x1402fd210,leaf::Add_Tutorial_Arrow_ZC);
}

#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
namespace {
template<class F> F Virtual_ZC(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
struct Runtime_ZC { std::uint8_t Pad[0x18]; void* Registry; };
struct Type_Node_ZC { void* Value; Type_Node_ZC* Next; };
struct Detect_Type_ZC { std::uint8_t Pad[0x57]; std::uint8_t Detectable; };
struct Detect_Object_ZC { std::uint8_t Pad[0x298]; Detect_Type_ZC* Type; };
struct Ellipse_Query_ZC {
    float Radius_X,Radius_Y,Direction_X,Direction_Y,Start_X,Start_Y,End_X,End_Y,Start_Time,End_Time;
    std::uint32_t Skip_A,Skip_B; std::uint32_t Flags_A,Flags_B,Layer,Unwritten; game_stl::Vector<std::uint32_t>* Results;
};
static_assert(offsetof(Runtime_ZC,Registry)==0x18);
static_assert(offsetof(Type_Node_ZC,Next)==8);
static_assert(offsetof(Detect_Type_ZC,Detectable)==0x57);
static_assert(offsetof(Detect_Object_ZC,Type)==0x298);
static_assert(sizeof(Ellipse_Query_ZC)==0x48);
static_assert(offsetof(Ellipse_Query_ZC,Results)==0x40);
struct Goal_Member_ZC { std::uint8_t Pad[0x10]; void* Ref_Vtable; };
struct Goal_ZC {
    void* Vtable; std::uint8_t Pad[8]; MultiLinkedListMember Listener;
    std::uint8_t Diagnostics[0x40]; Goal_Member_ZC* Production; Goal_Member_ZC* Other;
    std::uint32_t Unknown70; std::uint32_t State;
};
static_assert(offsetof(Goal_Member_ZC,Ref_Vtable)==0x10);
static_assert(offsetof(Goal_ZC,Listener)==0x10);
static_assert(offsetof(Goal_ZC,Diagnostics)==0x20);
static_assert(offsetof(Goal_ZC,Production)==0x60);
static_assert(offsetof(Goal_ZC,Other)==0x68);
static_assert(offsetof(Goal_ZC,State)==0x74);
// Signature from call sites 140691898, 1406918c6 and 1406918da:
// only RCX (reference-count base +0x10) is defined, return ignored.
void Release_Goal_Member_ZC(Goal_Member_ZC* member) {
    if(member) Virtual_ZC<void(*)(void*)>(&member->Ref_Vtable,1)(&member->Ref_Vtable);
}
struct Render_Owner_ZC { std::uint8_t Pad[0x28]; struct Render_Object_ZC* Object; };
struct Render_Link_ZC { std::uint8_t Pad[0x18]; struct Render_Object_ZC* Object; };
struct Render_Object_ZC {
    std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t PadB[0x154]; Render_Link_ZC* Link;
    std::uint8_t PadC[0xc0]; void* Hierarchy; std::uint8_t PadD[8]; Render_Object_ZC* Parent;
    std::uint8_t PadE[0x90]; std::uint8_t Owner;
};
struct Transition_ZC { std::uint8_t Pad[0x30]; float Duration; };
struct Render_Model_ZC { std::uint8_t Pad[0xd0]; void* Material; };
static_assert(offsetof(Render_Owner_ZC,Object)==0x28);
static_assert(offsetof(Render_Link_ZC,Object)==0x18);
static_assert(offsetof(Render_Object_ZC,Position)==0x78);
static_assert(offsetof(Render_Object_ZC,Link)==0x1d8);
static_assert(offsetof(Render_Object_ZC,Hierarchy)==0x2a0);
static_assert(offsetof(Render_Object_ZC,Parent)==0x2b0);
static_assert(offsetof(Render_Object_ZC,Owner)==0x348);
static_assert(offsetof(Transition_ZC,Duration)==0x30);
static_assert(offsetof(Render_Model_ZC,Material)==0xd0);
}
namespace leaf {
bool Has_Detectable_Object_At_ZC(const float* position) {
    void* runtime=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 1404379c9: RCX runtime, RAX pointer.
    void* system=Virtual_ZC<void*(*)(void*)>(runtime,71)(runtime);
    if(!system) return false;
    void* index=::leaf::Find_Element_By_Key_Int_20_Entry(system,8);
    if(!index) return false;
    game_stl::Vector<std::uint32_t> results{};
    Ellipse_Query_ZC query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.Start_X=position[0];query.End_X=position[0];query.Start_Y=position[1];query.End_Y=position[1];
    query.Radius_X=0;query.Radius_Y=0;query.Direction_X=0;query.Direction_Y=0;
    query.Start_Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.End_Time=query.Start_Time;
    query.Skip_A=0x3fffff;query.Skip_B=0x3fffff;query.Results=&results;
    Query_Swept_Ellipse_YW(index,&query);
    bool found=false;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(results.Last-results.First);++i) {
        runtime=*engine::modes::Manager_Field<void*,0x38>();
        auto* object=static_cast<Detect_Object_ZC*>(::collision::Find_Object_By_Id(static_cast<Runtime_ZC*>(runtime)->Registry,results.First[i]));
        if(object && object->Type->Detectable) {found=true;break;}
    }
    if(results.First) game_stl::Free_Storage(&results);
    return found;
}
REIMPL_REPLACE(0x1404379a0,leaf::Has_Detectable_Object_At_ZC);
void* Destroy_Instantiated_Goal_ZC(void* self,std::uint32_t flags) {
    auto* goal=static_cast<Goal_ZC*>(self);
    engine::ai::Install_Instantiated_Goal_Tables(goal);
    // Retire pending writes when a rejected AI owner releases its goals.
    foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(goal),0x98);
    if(goal->Production) { Stop_Scripted_Production_YW(goal->Production); if(goal->Production) {Release_Goal_Member_ZC(goal->Production);goal->Production=nullptr;} }
    if(goal->State-1U<2) Remove_GUI_Registrations_US(self);
    Release_Goal_Member_ZC(goal->Other);Release_Goal_Member_ZC(goal->Production);
    Destroy_AI_Diagnostics_WG(goal->Diagnostics,0,0,0);
    engine::ai::Install_Goal_Listener_Base(&goal->Listener);goal->Listener.Unlink_All();
    engine::ai::Install_Goal_Reference_Base(goal);
    if(flags&1) game_stl::Game_Delete(self,0x98);
    return self;
}
REIMPL_REPLACE(0x140691840,leaf::Destroy_Instantiated_Goal_ZC);
void Update_Linked_Render_Transition_ZC(void* self) {
    auto* owner=static_cast<Render_Owner_ZC*>(self);
    auto* link=owner->Object->Link;
    if(!link || !link->Object) return;
    auto* transition=static_cast<Transition_ZC*>(Scan_Records_From_Index_Entry(owner->Object,10));
    if(!transition || !link->Object->Hierarchy) return;
    auto* model=reinterpret_cast<Render_Model_ZC*>(tiny::Get_Qword_Field<0x48>(link->Object->Hierarchy));
    if(!model) return;
    // Signature from call site 14062b768: RCX model; RDX is vtable scratch.
    auto* node=Virtual_ZC<Type_Node_ZC*(*)(void*)>(model,4)(model);
    for(;node;node=node->Next) {
        if(node!=engine::graphics::Emitter_Type<Type_Node_ZC>()) continue;
        float color[4]={1,1,1,1};Set_Particle_Transition_YV(model->Material,4,color,0.0f);
        for(auto& component:color) component=0;
        Set_Particle_Transition_YV(model->Material,4,color,transition->Duration*0.6f);
        auto* object=owner->Object;
        float position[3]={object->Position[0],object->Position[1],object->Position[2]};
        if(object->Parent) object=object->Parent;
        if(object->Owner!=0xff) {
            // Signature from call site 14062b82c: RCX object, EDX interface 0x16.
            void* interface_=Virtual_ZC<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);
            if(interface_) { auto* alternate=reimpl::original<const float*(*)(void*)>(0x140404c40)(interface_); for(int i=0;i<3;++i) position[i]=alternate[i]; }
        }
        float matrix[12]={1,0,0,position[0],0,1,0,position[1],0,0,1,position[2]};
        // Signature from call site 14062b89c: RCX model, RDX 3x4 matrix, return ignored.
        Virtual_ZC<void(*)(void*,const float*)>(model,11)(model,matrix);
        return;
    }
}
REIMPL_REPLACE(0x14062b6f0,leaf::Update_Linked_Render_Transition_ZC);
}

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Scoring_ZC { std::uint8_t Pad[0x10]; void* Script; };
struct Scoring_Object_ZC { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t PadB[0x2dc]; std::int8_t Player; };
struct Scoring_Player_ZC { std::uint8_t Pad[0x4c]; std::uint32_t Id; };
struct Scoring_Type_ZC { std::uint8_t Pad[0xf8]; game_stl::String Name; };
struct Lua_Table_ZC { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Scoring_ZC,Script)==0x10);
static_assert(offsetof(Scoring_Object_ZC,Id)==0x50);
static_assert(offsetof(Scoring_Object_ZC,Player)==0x330);
static_assert(offsetof(Scoring_Player_ZC,Id)==0x4c);
static_assert(offsetof(Scoring_Type_ZC,Name)==0xf8);
static_assert(offsetof(Lua_Table_ZC,Values)==0x10);
// Signature from call sites 140487b90/bc2, 14048833d/36f and following
// retain/release pairs: only RCX is defined, the return is ignored.
void Retain_ZC(void* object) { if(object) Virtual_ZC<void(*)(void*)>(object,0)(object); }
void Release_ZC(void* object) { if(object) Virtual_ZC<void(*)(void*)>(object,1)(object); }
void Push_Reference_ZC(Lua_Table_ZC* table,void* value) {
    Retain_ZC(value);
    if(table->Values.Last==table->Values.End) leaf::Insert_Ref_Vector_TB(&table->Values,table->Values.Last,&value);
    else { *table->Values.Last=value;Retain_ZC(value);++table->Values.Last; }
    Release_ZC(value);
}
Lua_Table_ZC* Make_Arguments_ZC(void* value) {
    if(!value) return nullptr;
    auto* table=reinterpret_cast<Lua_Table_ZC*>(luascript::Alloc_Lua_Table());
    Push_Reference_ZC(table,value);Retain_ZC(table);return table;
}
void Finish_Event_ZC(void* script,Lua_Table_ZC* arguments,const char* name) {
    void* result;
    leaf::Invoke_Named_Callback_YW(script,&result,name,arguments,0);
    Release_ZC(result);leaf::Queue_Sole_Reference_UQ(&arguments,0,0,0);Release_ZC(arguments);
}
struct Material_Record_ZC {
    void* Value; game_stl::String Name; std::uint8_t Middle[0x60]; void* Texture; game_stl::String Other_Name;
};
struct Material_Owner_ZC { std::uint8_t Pad[0xc0]; DynamicVectorClass<Material_Record_ZC> Materials; };
static_assert(sizeof(Material_Record_ZC)==0xb0);
static_assert(offsetof(Material_Record_ZC,Value)==0);
static_assert(offsetof(Material_Record_ZC,Name)==8);
static_assert(offsetof(Material_Record_ZC,Texture)==0x88);
static_assert(offsetof(Material_Record_ZC,Other_Name)==0x90);
static_assert(offsetof(Material_Owner_ZC,Materials)==0xc0);
}
namespace leaf {
void Send_Galactic_Destroyed_Event_ZC(void* self,void* object) {
    auto* manager=static_cast<Scoring_ZC*>(self);auto* unit=static_cast<Scoring_Object_ZC*>(object);
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- OID: %d\n","TheGameScoringManagerClass::Send_Galactic_Unit_Destroyed_Signal",unit->Id);
    auto* arguments=Make_Arguments_ZC(Wrap_Game_Object_RP(object,manager->Script,1));
    void* player=unit->Player==-1 ? ::collision::Find_Flagged_Owner(::players::Primary_Field<void>()) : collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Player);
    if(player) Push_Reference_ZC(arguments,Get_Player_Result_QQ(player,manager->Script));
    Finish_Event_ZC(manager->Script,arguments,"Galactic_Unit_Destroyed_Event");
}
REIMPL_REPLACE(0x140487b20,leaf::Send_Galactic_Destroyed_Event_ZC);
void Send_Tactical_Production_End_ZC(void* self,void* object,void* type,void* player) {
    if(!type || !player) return;
    auto* manager=static_cast<Scoring_ZC*>(self);
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- PID: %d, LID: %d, OT: %s\n","TheGameScoringManagerClass::Send_Tactical_Production_End_Event",static_cast<Scoring_Player_ZC*>(player)->Id,static_cast<Scoring_Object_ZC*>(object)->Id,static_cast<Scoring_Type_ZC*>(type)->Name.c_str());
    auto* arguments=Make_Arguments_ZC(Create_Type_Wrapper_YD(type,manager->Script));
    Push_Reference_ZC(arguments,Get_Player_Result_QQ(player,manager->Script));
    Push_Reference_ZC(arguments,Wrap_Game_Object_RP(object,manager->Script,1));
    Finish_Event_ZC(manager->Script,arguments,"Tactical_Production_End_Event");
}
REIMPL_REPLACE(0x1404882a0,leaf::Send_Tactical_Production_End_ZC);
bool Load_Material_Records_ZC(void* self,ChunkReaderClass* reader,std::int32_t count) {
 return engine::graphics::Load_Terrain_Materials(self,*reader,count,engine::graphics::Terrain_Material_Textures(),engine::graphics::Low_Memory_Mode()!=0);
}
REIMPL_REPLACE(0x1401338b0,leaf::Load_Material_Records_ZC);
}

#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include <cstring>
namespace {
struct Radar_Object_ZC { std::uint8_t Pad[0x335]; std::uint8_t Planet; };
struct Script_String_ZC { std::uint8_t Pad[0x10]; game_stl::String Text; };
static_assert(offsetof(Radar_Object_ZC,Planet)==0x335);
static_assert(offsetof(Script_String_ZC,Text)==0x10);
// Signature from call sites 1406a6b3e/6c8f/6cc4: only RCX is defined;
// RAX returns the head of the type-info chain. Retain/release slots 0/1
// likewise take only RCX and their results are ignored.
bool Is_Type_ZC(void* object,std::uintptr_t type) {
    if(!object) return false;
    for(auto* node=Virtual_ZC<Type_Node_ZC*(*)(void*)>(object,4)(object);node;node=node->Next) if(engine::lua::Type_Matches(node,type)) return true;
    return false;
}
struct Dialog_Event_ZC { std::uint32_t Event;std::uint32_t Pad;game_stl::String Name;std::uint8_t Selected; };
struct Hints_ZC { std::uint8_t Pad[0x3f8];std::uint8_t Hints_A,Hints_B,Hints_C; };
static_assert(offsetof(Dialog_Event_ZC,Name)==8);
static_assert(offsetof(Dialog_Event_ZC,Selected)==0x28);
static_assert(offsetof(Hints_ZC,Hints_A)==0x3f8);
static_assert(offsetof(Hints_ZC,Hints_B)==0x3f9);
static_assert(offsetof(Hints_ZC,Hints_C)==0x3fa);
struct Buy_Type_ZC { std::uint8_t Pad[0x78];std::uint8_t Unique;std::uint8_t PadB[0x73];std::uint32_t Index;std::uint8_t PadC[0x868];struct Buy_Members_ZC* Members;std::int32_t Count; };
struct Buy_Members_ZC { void* Vtable;Buy_Type_ZC* First; };
struct Buy_Object_ZC { std::uint8_t Pad[0x58];std::int32_t Player; };
static_assert(offsetof(Buy_Type_ZC,Unique)==0x78);
static_assert(offsetof(Buy_Type_ZC,Index)==0xec);
static_assert(offsetof(Buy_Type_ZC,Members)==0x958);
static_assert(offsetof(Buy_Type_ZC,Count)==0x960);
static_assert(offsetof(Buy_Members_ZC,First)==8);
static_assert(offsetof(Buy_Object_ZC,Player)==0x58);
}
namespace leaf {
void* Add_Radar_Blip_ZC(void*,void* script,void* parameters) {
    void* runtime=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 1406a6ae7: RCX runtime, EAX game mode.
    auto mode=runtime?Virtual_ZC<std::int32_t(*)(void*)>(runtime,28)(runtime):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* table=static_cast<Lua_Table_ZC*>(parameters);
    const auto count=table->Values.Last-table->Values.First;
    auto error=[&](std::uintptr_t address) { reimpl::original<void(*)(void*,const char*,...)>(0x140248190)(script,reimpl::at<const char>(address)); };
    if(mode==0) {
        if(count!=1) {reimpl::original<void(*)(void*,const char*,...)>(0x140248190)(script,reimpl::at<const char>(0x1408bb710),count);return nullptr;}
        void* wrapper=*table->Values.First;
        if(!Is_Type_ZC(wrapper,0x140a43b18)) {error(0x1408bb760);return nullptr;}
        Retain_ZC(wrapper);
        if(::engine::lua::Wrapped_Object_Value<void*>(wrapper) && ::engine::lua::Wrapped_Object_Value<Radar_Object_ZC*>(wrapper)->Planet!=0xff) {
            void* object=::engine::lua::Wrapped_Object_Value<void*>(wrapper);
            Set_Matching_Component_Fade_OQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),object,1,-1.0f);
        } else error(0x1408bb760);
        Release_ZC(wrapper);return nullptr;
    }
    if(count!=2) {reimpl::original<void(*)(void*,const char*,...)>(0x140248190)(script,reimpl::at<const char>(0x1408bb7b0),count);return nullptr;}
    float position[4];
    if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(*table->Values.First,position,nullptr))) {error(0x1408bb800);return nullptr;}
    void* wrapper=*table->Values.First;void* object=nullptr;
    if(Is_Type_ZC(wrapper,0x140a43b18)) {Retain_ZC(wrapper);object=::engine::lua::Wrapped_Object_Value<void*>(wrapper);} else wrapper=nullptr;
    void* text=table->Values.First[1];
    if(Is_Type_ZC(text,0x140a157d0)) {
        Retain_ZC(text);auto& name=static_cast<Script_String_ZC*>(text)->Text;
        auto crc=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);
        Create_UI_Effect_YX(engine::ui::Command_Bar_At<void,0x140b27f60>(),position,-1.0f,crc,0,object);Release_ZC(text);
    } else error(0x1408bb840);
    Release_ZC(wrapper);return nullptr;
}
REIMPL_REPLACE(0x1406a6ac0,leaf::Add_Radar_Blip_ZC);
void Handle_Summary_Dialog_Event_ZC(void* event) {
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a113b8))) return;
    auto* e=static_cast<Dialog_Event_ZC*>(event);
    if(e->Event==0) {Close_Summary_Dialog();return;}
    if(e->Event==1) {if(e->Name.Size==16 && std::memcmp(e->Name.c_str(),"IDC_BUTTON_CLOSE",16)==0) Close_Summary_Dialog();return;}
    if(e->Event==2 && e->Selected) {
        auto matches=[&](const char* name,std::uint64_t length) {return e->Name.Size==length && std::memcmp(e->Name.c_str(),name,static_cast<std::size_t>(length))==0;};
        if(matches(reimpl::at<const char>(0x1408056e0),0x13)) {Close_Summary_Dialog();Show_Droid_Log_Dialog_VG();}
        else if(matches("IDC_DATA_CHART_RADIO",0x14)) {Close_Summary_Dialog();Show_Campaign_Chart_XK();}
        else if(matches(reimpl::at<const char>(0x140805710),0x13)) {Close_Summary_Dialog();Initialize_Tech_Tree_Dialog_VB();}
        else if(matches("IDC_SUMMARY_SCREEN_RADIO",0x18)) {Close_Summary_Dialog();if(!*reimpl::at<std::uint8_t>(0x140a62590)) Show_Production_Summary_YX(*engine::modes::Manager_Field<void*,0x38>());}
    } else if(e->Event==3) {
        game_stl::String name;std::memcpy(name.Buffer,"IDC_HINTS_CHECK",15);name.Buffer[15]=0;name.Size=15;name.Capacity=15;
        auto enabled=engine::ui::Named_Checkbox_State(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a113b8),&name);
        game_stl::Tidy(&name);auto* hints=static_cast<Hints_ZC*>(Current_Pointer(::players::Primary_Field<void>()));
        hints->Hints_A=enabled;hints->Hints_B=enabled;hints->Hints_C=enabled;
    }
}
REIMPL_REPLACE(0x14009cfd0,leaf::Handle_Summary_Dialog_Event_ZC);
bool Buy_Selected_Skirmish_Force_ZC() {
    game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));std::memcpy(name.Pointer,"IDC_SKIRMISH_BUY_FORCES_LISTBOX",31);name.Pointer[31]=0;name.Size=31;name.Capacity=31;
    auto selected=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),&name);game_stl::Tidy(&name);
    auto reject=[] {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);return false;};
    if(selected==-1) return reject();
    auto* type=(*reimpl::at<Buy_Type_ZC**>(0x140a11d98))[selected];
    if(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))>*reimpl::at<std::int32_t>(0x140a62218)) return reject();
    auto* bought=reimpl::at<DynamicVectorClass<Buy_Type_ZC*>>(0x140a11da8);
    if(type->Unique) {
        if(bought->Vector) for(std::int32_t i=0;i<bought->ActiveCount;++i) if(bought->Vector[i]==type && i!=-1) return reject();
        void* runtime=*engine::modes::Manager_Field<void*,0x38>();
        if(runtime) {
            void* lookup_type=type;
            if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5d,-1) && type->Count) lookup_type=type->Members->First;
            auto* objects=static_cast<DynamicVectorClass<Buy_Object_ZC*>*>(Collect_Objects_Of_Type_BQ(static_cast<Runtime_ZC*>(runtime)->Registry,lookup_type,nullptr));
            if(objects) for(std::int32_t i=0;i<objects->ActiveCount;++i) {auto** data=objects->Vector;auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(data[i]->Player==player) return false;}
        } else goto buy;
    }
    if(*engine::modes::Manager_Field<void*,0x38>()) {Select_Preview_Scenario_YW(engine::ui::HUD_Field<void,0x0>(),static_cast<std::int32_t>(type->Index));return true;}
buy:
    *reimpl::at<std::uint32_t>(0x140a62218)-=Get_Type_Cost_VS(type,nullptr);
    auto capacity=bought->VectorMax;
    if(capacity<=bought->ActiveCount) leaf::Resize_Pointer_Vector_BV(bought,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    bought->Vector[bought->ActiveCount]=type;++bought->ActiveCount;return true;
}
REIMPL_REPLACE(0x1400f0920,leaf::Buy_Selected_Skirmish_Force_ZC);
}

#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include <windows.h>
namespace {
struct Type_Vector_ZC {void* Vtable;void* Storage;std::uint32_t Count,Capacity;};
static_assert(offsetof(Type_Vector_ZC,Storage)==8);
static_assert(offsetof(Type_Vector_ZC,Count)==0x10);
static_assert(offsetof(Type_Vector_ZC,Capacity)==0x14);
struct Reference_Record_ZC {void* Reference;std::uint8_t Rest[0x10];};
static_assert(sizeof(Reference_Record_ZC)==0x18);
// Same inline DynamicVectorClass<GameObjectTypeClass*> destructor as
// 14036ad40: the high capacity bit chooses process heap versus game delete.
void Destroy_Type_Vector_ZC(Type_Vector_ZC* vector) {
    foundation::Destroy_Type_Pointer_Vector(vector);
}
void Destroy_Reference_Vector_ZC(game_stl::Vector<Reference_Record_ZC>* vector) {
    if(!vector->First) return;
    auto* finish=vector->Last;
    for(auto* record=vector->First;record!=finish;++record) leaf::Release_Owned_Pointer_Base(&record->Reference);
    game_stl::Free_Storage(vector);
}
// RTTI GameObjectTypeClass (140865850); member boundaries are verified
// against the descending destructor calls in 14036a070..14036be12.
struct Object_Type_ZC {
    void* Vtable;
    std::uint8_t Padding_8[0xf0];
    game_stl::String Text_f8;
    std::uint8_t Padding_118[0x8];
    game_stl::String Text_120;
    game_stl::WString Wide_Text_140;
    game_stl::String Text_160;
    game_stl::String Text_180;
    game_stl::String Text_1a0;
    game_stl::String Text_1c0;
    game_stl::String Text_1e0;
    game_stl::String Text_200;
    std::uint8_t Member_220[0x28];
    game_stl::String Text_248;
    game_stl::String Text_268;
    void* Reference_288;
    void* Reference_290;
    void* Reference_298;
    void* Reference_2a0;
    void* Reference_2a8;
    void* Reference_2b0;
    void* Reference_2b8;
    std::uint8_t Model_Vector_2c0[0x18];
    std::uint8_t Member_2d8[0x18];
    std::uint8_t Unused_Base_2f0[0x1];
    std::uint8_t Padding_2f1[0x2f];
    game_stl::String Text_320;
    std::uint8_t Padding_340[0x8];
    game_stl::String Text_348;
    std::uint8_t Padding_368[0x70];
    game_stl::String Text_3d8;
    game_stl::String Text_3f8;
    game_stl::String Text_418;
    std::uint8_t Padding_438[0x1c];
    std::uint8_t Unused_Base_454[0x1];
    std::uint8_t Padding_455[0x3b];
    std::uint8_t Member_490[0x78];
    std::uint8_t Member_508[0x38];
    game_stl::String Text_540;
    game_stl::String Text_560;
    game_stl::String Text_580;
    std::uint8_t Padding_5a0[0x50];
    game_stl::String Text_5f0;
    game_stl::String Text_610;
    std::uint8_t Text_Vector_630[0x18];
    std::uint8_t Padding_648[0x28];
    game_stl::String Text_670;
    game_stl::String Text_690;
    game_stl::String Text_6b0;
    std::uint8_t String_Vector_6d0[0x18];
    std::uint8_t String_Vector_6e8[0x18];
    std::uint8_t String_Vector_700[0x18];
    std::uint8_t String_Vector_718[0x18];
    std::uint8_t String_Vector_730[0x18];
    std::uint8_t Animation_Storage_748[0x10];
    std::uint8_t Animation_Storage_758[0x10];
    std::uint8_t Animation_Storage_768[0x10];
    std::uint8_t Animation_Storage_778[0x10];
    std::uint8_t Animation_Storage_788[0x10];
    std::uint8_t Padding_798[0x8];
    game_stl::String Text_7a0;
    std::uint8_t Padding_7c0[0x20];
    std::uint8_t Registered_Text_7e0[0x20];
    std::uint8_t Padding_800[0x10];
    std::uint8_t Registered_Text_810[0x20];
    std::uint8_t Member_830[0x18];
    game_stl::String Text_848;
    std::uint8_t Padding_868[0x40];
    void* Owned_Reference_8a8;
    std::uint8_t Padding_8b0[0x8];
    void* Owned_Reference_8b8;
    std::uint8_t Padding_8c0[0x8];
    void* Owned_Reference_8c8;
    std::uint8_t Padding_8d0[0x8];
    game_stl::String Text_8d8;
    game_stl::WString Wide_Text_8f8;
    std::uint8_t Unused_Base_918[0x1];
    std::uint8_t Padding_919[0x17];
    std::uint8_t Registered_Text_930[0x20];
    std::uint8_t Registered_Text_950[0x20];
    std::uint8_t Registered_Text_970[0x20];
    std::uint8_t Padding_990[0x8];
    std::uint8_t Member_998[0x20];
    std::uint8_t Member_9b8[0x18];
    std::uint8_t Member_9d0[0x18];
    void* Owned_Reference_9e8;
    std::uint8_t Padding_9f0[0x20];
    std::uint8_t Registered_Text_a10[0x20];
    std::uint8_t Padding_a30[0x8];
    game_stl::String Text_a38;
    void* Owned_Reference_a58;
    std::uint8_t Padding_a60[0x8];
    void* Owned_Reference_a68;
    std::uint8_t Padding_a70[0x8];
    std::uint8_t Registered_Text_a78[0x20];
    std::uint8_t Padding_a98[0x8];
    std::uint8_t Text_Vector_aa0[0x18];
    std::uint8_t Member_ab8[0x18];
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_ad0;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_ae8;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b00;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b18;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b30;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b48;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b60;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b78;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_b90;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_ba8;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_bc0;
    game_stl::Vector<Reference_Record_ZC> Reference_Vector_bd8;
    std::uint8_t Padding_bf0[0x8];
    std::uint8_t Registered_Text_bf8[0x20];
    std::uint8_t Padding_c18[0x10];
    void* Owned_Reference_c28;
    std::uint8_t Padding_c30[0x8];
    std::uint8_t Registered_Text_c38[0x20];
    game_stl::String Text_c58;
    std::uint8_t Registered_Text_c78[0x20];
    std::uint8_t Registered_Text_c98[0x20];
    std::uint8_t Registered_Text_cb8[0x20];
    std::uint8_t Registered_Text_cd8[0x20];
    std::uint8_t Registered_Text_cf8[0x20];
    std::uint8_t Registered_Text_d18[0x20];
    std::uint8_t Registered_Text_d38[0x20];
    std::uint8_t Member_d58[0x48];
    void* Owned_Reference_da0;
    std::uint8_t Padding_da8[0x8];
    void* Owned_Reference_db0;
    std::uint8_t Padding_db8[0x48];
    std::uint8_t Text_Vector_e00[0x18];
    std::uint8_t String_Vector_e18[0x18];
    std::uint8_t Member_e30[0x18];
    std::uint8_t String_Vector_e48[0x18];
    std::uint8_t Member_e60[0x18];
    std::uint8_t String_Vector_e78[0x18];
    std::uint8_t Member_e90[0x18];
    std::uint8_t Member_ea8[0x18];
    std::uint8_t Member_ec0[0x18];
    std::uint8_t Text_Vector_ed8[0x18];
    std::uint8_t Member_ef0[0x28];
    std::uint8_t Registered_Text_f18[0x20];
    std::uint8_t Member_f38[0x18];
    std::uint8_t Registered_Text_f50[0x20];
    std::uint8_t Registered_Text_f70[0x20];
    std::uint8_t Sound_Reference_f90[0x10];
    std::uint8_t Sound_Reference_fa0[0x10];
    std::uint8_t Sound_Reference_fb0[0x10];
    std::uint8_t Sound_Reference_fc0[0x10];
    std::uint8_t Sound_Reference_fd0[0x10];
    std::uint8_t Sound_Reference_fe0[0x10];
    std::uint8_t Sound_Reference_ff0[0x10];
    std::uint8_t Sound_Reference_1000[0x10];
    std::uint8_t Sound_Reference_1010[0x10];
    std::uint8_t Sound_Reference_1020[0x10];
    std::uint8_t Sound_Reference_1030[0x10];
    std::uint8_t Sound_Reference_1040[0x10];
    std::uint8_t Sound_Reference_1050[0x10];
    std::uint8_t Sound_Reference_1060[0x10];
    std::uint8_t Sound_Reference_1070[0x10];
    std::uint8_t Sound_Reference_1080[0x10];
    std::uint8_t Sound_Reference_1090[0x10];
    std::uint8_t Sound_Reference_10a0[0x10];
    std::uint8_t Sound_Reference_10b0[0x10];
    std::uint8_t Sound_Reference_10c0[0x10];
    std::uint8_t Sound_Reference_10d0[0x10];
    std::uint8_t Sound_Reference_10e0[0x10];
    std::uint8_t Sound_Reference_10f0[0x10];
    std::uint8_t Sound_Reference_1100[0x10];
    std::uint8_t Sound_Reference_1110[0x10];
    std::uint8_t Sound_Reference_1120[0x10];
    std::uint8_t Sound_Reference_1130[0x10];
    std::uint8_t Sound_Reference_1140[0x10];
    std::uint8_t Sound_Reference_1150[0x10];
    std::uint8_t Sound_Reference_1160[0x10];
    std::uint8_t Sound_Reference_1170[0x10];
    std::uint8_t Sound_Reference_1180[0x10];
    std::uint8_t Sound_Reference_1190[0x10];
    std::uint8_t Sound_Reference_11a0[0x10];
    std::uint8_t Sound_Reference_11b0[0x10];
    std::uint8_t Sound_Reference_11c0[0x10];
    std::uint8_t Sound_Reference_11d0[0x10];
    std::uint8_t Sound_Reference_11e0[0x10];
    std::uint8_t Sound_Reference_11f0[0x10];
    std::uint8_t Sound_Reference_1200[0x10];
    std::uint8_t Sound_Reference_1210[0x10];
    std::uint8_t Sound_Reference_1220[0x10];
    std::uint8_t Sound_Reference_1230[0x10];
    std::uint8_t Sound_Reference_1240[0x10];
    std::uint8_t Sound_Reference_1250[0x10];
    std::uint8_t Sound_Reference_1260[0x10];
    std::uint8_t Sound_Reference_1270[0x10];
    std::uint8_t Sound_Reference_1280[0x10];
    std::uint8_t Sound_Reference_1290[0x10];
    std::uint8_t Sound_Reference_12a0[0x10];
    std::uint8_t Sound_Reference_12b0[0x10];
    std::uint8_t Sound_Reference_12c0[0x10];
    std::uint8_t Sound_Reference_12d0[0x10];
    std::uint8_t Sound_Reference_12e0[0x10];
    std::uint8_t Sound_Reference_12f0[0x10];
    std::uint8_t Sound_Reference_1300[0x10];
    std::uint8_t Sound_Reference_1310[0x10];
    std::uint8_t Sound_Reference_1320[0x10];
    std::uint8_t Sound_Reference_1330[0x10];
    std::uint8_t Sound_Reference_1340[0x10];
    std::uint8_t Sound_Reference_1350[0x10];
    std::uint8_t Sound_Reference_1360[0x10];
    std::uint8_t Sound_Reference_1370[0x10];
    std::uint8_t Sound_Reference_1380[0x10];
    std::uint8_t Sound_Reference_1390[0x10];
    std::uint8_t Sound_Reference_13a0[0x10];
    std::uint8_t Sound_Reference_13b0[0x10];
    std::uint8_t Sound_Reference_13c0[0x10];
    std::uint8_t Sound_Reference_13d0[0x10];
    std::uint8_t Sound_Reference_13e0[0x10];
    std::uint8_t Sound_Reference_13f0[0x10];
    std::uint8_t Sound_Reference_1400[0x10];
    std::uint8_t Sound_Reference_1410[0x10];
    std::uint8_t Sound_Reference_1420[0x10];
    std::uint8_t Sound_Reference_1430[0x10];
    std::uint8_t Sound_Reference_1440[0x10];
    std::uint8_t Sound_Reference_1450[0x10];
    std::uint8_t Sound_Reference_1460[0x10];
    std::uint8_t Sound_Reference_1470[0x10];
    std::uint8_t Sound_Reference_1480[0x10];
    std::uint8_t Sound_Reference_1490[0x10];
    std::uint8_t Sound_Reference_14a0[0x10];
    std::uint8_t Sound_Reference_14b0[0x10];
    std::uint8_t Sound_Reference_14c0[0x10];
    std::uint8_t Sound_Reference_14d0[0x10];
    std::uint8_t Sound_Reference_14e0[0x10];
    std::uint8_t Sound_Reference_14f0[0x10];
    std::uint8_t Sound_Reference_1500[0x10];
    std::uint8_t Sound_Reference_1510[0x10];
    std::uint8_t Sound_Reference_1520[0x10];
    std::uint8_t Padding_1530[0x8];
    std::uint8_t Member_1538[0x18];
    std::uint8_t Registry_C_Text_1550[0x28];
    std::uint8_t Registry_C_Text_1578[0x28];
    std::uint8_t Registry_C_Text_15a0[0x28];
    game_stl::String Text_15c8;
    std::uint8_t Member_15e8[0x28];
    std::uint8_t Member_1610[0xe8];
    game_stl::String Text_16f8;
    std::uint8_t Padding_1718[0x10];
    game_stl::String Text_1728;
    std::uint8_t Padding_1748[0x10];
    game_stl::String Text_1758;
    game_stl::String Text_1778;
    game_stl::String Text_1798;
    std::uint8_t Padding_17b8[0x18];
    game_stl::String Text_17d0;
    game_stl::String Text_17f0;
    std::uint8_t Padding_1810[0x10];
    game_stl::String Text_1820;
    game_stl::String Text_1840;
    game_stl::String Text_1860;
    std::uint8_t String_Vector_1880[0x18];
    std::uint8_t String_Vector_1898[0x18];
    game_stl::String Text_18b0;
    game_stl::String Text_18d0;
    game_stl::String Text_18f0;
    game_stl::String Text_1910;
    std::uint8_t Padding_1930[0x8];
    std::uint8_t String_Vector_1938[0x18];
    std::uint8_t String_Vector_1950[0x18];
    game_stl::String Text_1968;
    std::uint8_t Padding_1988[0x8];
    game_stl::String Text_1990;
    game_stl::String Text_19b0;
    std::uint8_t String_Vector_19d0[0x18];
    std::uint8_t String_Vector_19e8[0x18];
    std::uint8_t Padding_1a00[0x8];
    std::uint8_t Member_1a08[0x20];
    void* Owned_Reference_1a28;
    std::uint8_t Padding_1a30[0x8];
    void* Owned_Reference_1a38;
    std::uint8_t Padding_1a40[0x8];
    void* Owned_Reference_1a48;
    std::uint8_t Padding_1a50[0x8];
    void* Owned_Reference_1a58;
    std::uint8_t Padding_1a60[0x8];
    void* Owned_Reference_1a68;
    std::uint8_t Padding_1a70[0x8];
    void* Owned_Reference_1a78;
    std::uint8_t Padding_1a80[0x18];
    std::uint8_t Member_1a98[0x18];
    std::uint8_t Member_1ab0[0x18];
    void* Owned_Reference_1ac8;
    std::uint8_t Padding_1ad0[0x8];
    game_stl::String Text_1ad8;
    void* Reference_1af8;
    std::uint8_t Padding_1b00[0x18];
    game_stl::String Text_1b18;
    std::uint8_t Padding_1b38[0x10];
    void* Owned_Reference_1b48;
    std::uint8_t Padding_1b50[0x8];
    void* Owned_Reference_1b58;
    std::uint8_t Padding_1b60[0x38];
    void* Owned_Reference_1b98;
    std::uint8_t Padding_1ba0[0x8];
    game_stl::String Text_1ba8;
    game_stl::String Text_1bc8;
    game_stl::String Text_1be8;
    game_stl::String Text_1c08;
    game_stl::String Text_1c28;
    game_stl::String Text_1c48;
    game_stl::String Text_1c68;
    std::uint8_t Member_1c88[0x18];
    Type_Vector_ZC Type_Vector_1ca0;
    Type_Vector_ZC Type_Vector_1cb8;
    Type_Vector_ZC Type_Vector_1cd0;
    Type_Vector_ZC Type_Vector_1ce8;
    Type_Vector_ZC Type_Vector_1d00;
    Type_Vector_ZC Type_Vector_1d18;
    std::uint8_t Member_1d30[0x48];
    game_stl::String Text_1d78;
    game_stl::String Text_1d98;
    std::uint8_t Padding_1db8[0x8];
    game_stl::String Text_1dc0;
    std::uint8_t Padding_1de0[0x20];
    game_stl::String Text_1e00;
    std::uint8_t Padding_1e20[0x8];
    void* Owned_Reference_1e28;
    std::uint8_t Padding_1e30[0x20];
    void* Owned_Reference_1e50;
    std::uint8_t Padding_1e58[0x8];
    void* Owned_Reference_1e60;
    std::uint8_t Padding_1e68[0x8];
    void* Owned_Reference_1e70;
    std::uint8_t Padding_1e78[0x20];
    void* Owned_Reference_1e98;
    std::uint8_t Padding_1ea0[0x10];
    std::uint8_t Registered_Text_1eb0[0x20];
    std::uint8_t Padding_1ed0[0x8];
    void* Owned_Reference_1ed8;
    std::uint8_t Padding_1ee0[0x18];
    void* Owned_Reference_1ef8;
    std::uint8_t Padding_1f00[0x18];
    void* Owned_Reference_1f18;
    std::uint8_t Padding_1f20[0x20];
    void* Owned_Reference_1f40;
    std::uint8_t Padding_1f48[0x20];
    void* Owned_Reference_1f68;
    std::uint8_t Padding_1f70[0x10];
    void* Owned_Reference_1f80;
    std::uint8_t Padding_1f88[0x18];
    void* Owned_Reference_1fa0;
    std::uint8_t Padding_1fa8[0x20];
    game_stl::String Text_1fc8;
    std::uint8_t Padding_1fe8[0x18];
    void* Owned_Reference_2000;
    std::uint8_t Padding_2008[0x8];
    void* Owned_Reference_2010;
    std::uint8_t Padding_2018[0x8];
    std::uint8_t Registered_Text_2020[0x20];
    std::uint8_t Padding_2040[0x18];
    game_stl::String Text_2058;
    game_stl::String Text_2078;
    std::uint8_t Member_2098[0x18];
    std::uint8_t Member_20b0[0x18];
    std::uint8_t Member_20c8[0x30];
    std::uint8_t Registered_Text_20f8[0x20];
    std::uint8_t Padding_2118[0x38];
    std::uint8_t Sound_Reference_2150[0x10];
    std::uint8_t Sound_Reference_2160[0x10];
    std::uint8_t Sound_Reference_2170[0x10];
    std::uint8_t Member_2180[0x38];
    std::uint8_t Text_Vector_21b8[0x18];
    std::uint8_t Padding_21d0[0x28];
    void* Owned_Reference_21f8;
    std::uint8_t Padding_2200[0x10];
    std::uint8_t Registered_Text_2210[0x20];
    game_stl::String Text_2230;
    game_stl::String Text_2250;
    game_stl::String Text_2270;
    std::uint8_t Padding_2290[0x8];
    game_stl::String Text_2298;
    std::uint8_t Padding_22b8[0x20];
    void* Owned_Reference_22d8;
    std::uint8_t Padding_22e0[0x8];
    void* Owned_Reference_22e8;
    std::uint8_t Padding_22f0[0x8];
    void* Owned_Reference_22f8;
    std::uint8_t Padding_2300[0x8];
    game_stl::String Text_2308;
    std::uint8_t Sound_Reference_2328[0x10];
    std::uint8_t Sound_Reference_2338[0x10];
    std::uint8_t Padding_2348[0x28];
    std::uint8_t String_Vector_2370[0x18];
    std::uint8_t Member_2388[0x38];
    game_stl::String Text_23c0;
    std::uint8_t Padding_23e0[0x60];
    void* Owned_Reference_2440;
    std::uint8_t Padding_2448[0x28];
    std::uint8_t Registered_Text_2470[0x20];
    std::uint8_t Padding_2490[0x10];
    std::uint8_t Registered_Text_24a0[0x20];
    game_stl::String Text_24c0;
    game_stl::String Text_24e0;
    std::uint8_t Padding_2500[0x8];
    std::uint8_t Registry_C_Text_2508[0x28];
    game_stl::String Text_2530;
    std::uint8_t Registry_C_Text_2550[0x28];
    game_stl::String Text_2578;
    game_stl::String Text_2598;
    std::uint8_t Registry_C_Text_25b8[0x28];
    std::uint8_t Padding_25e0[0x8];
    void* Owned_Reference_25e8;
    std::uint8_t Padding_25f0[0x8];
    void* Owned_Reference_25f8;
    std::uint8_t Padding_2600[0x10];
    std::uint8_t Registered_Text_2610[0x20];
    std::uint8_t Padding_2630[0x10];
    std::uint8_t Registered_Text_2640[0x20];
    game_stl::String Text_2660;
    game_stl::String Text_2680;
    std::uint8_t Padding_26a0[0x8];
    std::uint8_t Registry_C_Text_26a8[0x28];
    game_stl::String Text_26d0;
    std::uint8_t Registry_C_Text_26f0[0x28];
    game_stl::String Text_2718;
    game_stl::String Text_2738;
    std::uint8_t Registry_C_Text_2758[0x28];
    std::uint8_t Padding_2780[0x8];
    void* Owned_Reference_2788;
    std::uint8_t Padding_2790[0x8];
    void* Owned_Reference_2798;
    std::uint8_t Padding_27a0[0x10];
    std::uint8_t Registered_Text_27b0[0x20];
    std::uint8_t Padding_27d0[0x10];
    std::uint8_t Registered_Text_27e0[0x20];
    game_stl::String Text_2800;
    game_stl::String Text_2820;
    std::uint8_t Padding_2840[0x8];
    std::uint8_t Registry_C_Text_2848[0x28];
    game_stl::String Text_2870;
    std::uint8_t Registry_C_Text_2890[0x28];
    game_stl::String Text_28b8;
    game_stl::String Text_28d8;
    std::uint8_t Registry_C_Text_28f8[0x28];
    std::uint8_t Padding_2920[0x8];
    void* Owned_Reference_2928;
    std::uint8_t Padding_2930[0x8];
    void* Owned_Reference_2938;
};
static_assert(offsetof(Object_Type_ZC,Text_f8)==0xf8);
static_assert(offsetof(Object_Type_ZC,Text_120)==0x120);
static_assert(offsetof(Object_Type_ZC,Wide_Text_140)==0x140);
static_assert(offsetof(Object_Type_ZC,Text_160)==0x160);
static_assert(offsetof(Object_Type_ZC,Text_180)==0x180);
static_assert(offsetof(Object_Type_ZC,Text_1a0)==0x1a0);
static_assert(offsetof(Object_Type_ZC,Text_1c0)==0x1c0);
static_assert(offsetof(Object_Type_ZC,Text_1e0)==0x1e0);
static_assert(offsetof(Object_Type_ZC,Text_200)==0x200);
static_assert(offsetof(Object_Type_ZC,Member_220)==0x220);
static_assert(offsetof(Object_Type_ZC,Text_248)==0x248);
static_assert(offsetof(Object_Type_ZC,Text_268)==0x268);
static_assert(offsetof(Object_Type_ZC,Reference_288)==0x288);
static_assert(offsetof(Object_Type_ZC,Reference_290)==0x290);
static_assert(offsetof(Object_Type_ZC,Reference_298)==0x298);
static_assert(offsetof(Object_Type_ZC,Reference_2a0)==0x2a0);
static_assert(offsetof(Object_Type_ZC,Reference_2a8)==0x2a8);
static_assert(offsetof(Object_Type_ZC,Reference_2b0)==0x2b0);
static_assert(offsetof(Object_Type_ZC,Reference_2b8)==0x2b8);
static_assert(offsetof(Object_Type_ZC,Model_Vector_2c0)==0x2c0);
static_assert(offsetof(Object_Type_ZC,Member_2d8)==0x2d8);
static_assert(offsetof(Object_Type_ZC,Unused_Base_2f0)==0x2f0);
static_assert(offsetof(Object_Type_ZC,Text_320)==0x320);
static_assert(offsetof(Object_Type_ZC,Text_348)==0x348);
static_assert(offsetof(Object_Type_ZC,Text_3d8)==0x3d8);
static_assert(offsetof(Object_Type_ZC,Text_3f8)==0x3f8);
static_assert(offsetof(Object_Type_ZC,Text_418)==0x418);
static_assert(offsetof(Object_Type_ZC,Unused_Base_454)==0x454);
static_assert(offsetof(Object_Type_ZC,Member_490)==0x490);
static_assert(offsetof(Object_Type_ZC,Member_508)==0x508);
static_assert(offsetof(Object_Type_ZC,Text_540)==0x540);
static_assert(offsetof(Object_Type_ZC,Text_560)==0x560);
static_assert(offsetof(Object_Type_ZC,Text_580)==0x580);
static_assert(offsetof(Object_Type_ZC,Text_5f0)==0x5f0);
static_assert(offsetof(Object_Type_ZC,Text_610)==0x610);
static_assert(offsetof(Object_Type_ZC,Text_Vector_630)==0x630);
static_assert(offsetof(Object_Type_ZC,Text_670)==0x670);
static_assert(offsetof(Object_Type_ZC,Text_690)==0x690);
static_assert(offsetof(Object_Type_ZC,Text_6b0)==0x6b0);
static_assert(offsetof(Object_Type_ZC,String_Vector_6d0)==0x6d0);
static_assert(offsetof(Object_Type_ZC,String_Vector_6e8)==0x6e8);
static_assert(offsetof(Object_Type_ZC,String_Vector_700)==0x700);
static_assert(offsetof(Object_Type_ZC,String_Vector_718)==0x718);
static_assert(offsetof(Object_Type_ZC,String_Vector_730)==0x730);
static_assert(offsetof(Object_Type_ZC,Animation_Storage_748)==0x748);
static_assert(offsetof(Object_Type_ZC,Animation_Storage_758)==0x758);
static_assert(offsetof(Object_Type_ZC,Animation_Storage_768)==0x768);
static_assert(offsetof(Object_Type_ZC,Animation_Storage_778)==0x778);
static_assert(offsetof(Object_Type_ZC,Animation_Storage_788)==0x788);
static_assert(offsetof(Object_Type_ZC,Text_7a0)==0x7a0);
static_assert(offsetof(Object_Type_ZC,Registered_Text_7e0)==0x7e0);
static_assert(offsetof(Object_Type_ZC,Registered_Text_810)==0x810);
static_assert(offsetof(Object_Type_ZC,Member_830)==0x830);
static_assert(offsetof(Object_Type_ZC,Text_848)==0x848);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_8a8)==0x8a8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_8b8)==0x8b8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_8c8)==0x8c8);
static_assert(offsetof(Object_Type_ZC,Text_8d8)==0x8d8);
static_assert(offsetof(Object_Type_ZC,Wide_Text_8f8)==0x8f8);
static_assert(offsetof(Object_Type_ZC,Unused_Base_918)==0x918);
static_assert(offsetof(Object_Type_ZC,Registered_Text_930)==0x930);
static_assert(offsetof(Object_Type_ZC,Registered_Text_950)==0x950);
static_assert(offsetof(Object_Type_ZC,Registered_Text_970)==0x970);
static_assert(offsetof(Object_Type_ZC,Member_998)==0x998);
static_assert(offsetof(Object_Type_ZC,Member_9b8)==0x9b8);
static_assert(offsetof(Object_Type_ZC,Member_9d0)==0x9d0);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_9e8)==0x9e8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_a10)==0xa10);
static_assert(offsetof(Object_Type_ZC,Text_a38)==0xa38);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_a58)==0xa58);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_a68)==0xa68);
static_assert(offsetof(Object_Type_ZC,Registered_Text_a78)==0xa78);
static_assert(offsetof(Object_Type_ZC,Text_Vector_aa0)==0xaa0);
static_assert(offsetof(Object_Type_ZC,Member_ab8)==0xab8);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_ad0)==0xad0);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_ae8)==0xae8);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b00)==0xb00);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b18)==0xb18);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b30)==0xb30);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b48)==0xb48);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b60)==0xb60);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b78)==0xb78);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_b90)==0xb90);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_ba8)==0xba8);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_bc0)==0xbc0);
static_assert(offsetof(Object_Type_ZC,Reference_Vector_bd8)==0xbd8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_bf8)==0xbf8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_c28)==0xc28);
static_assert(offsetof(Object_Type_ZC,Registered_Text_c38)==0xc38);
static_assert(offsetof(Object_Type_ZC,Text_c58)==0xc58);
static_assert(offsetof(Object_Type_ZC,Registered_Text_c78)==0xc78);
static_assert(offsetof(Object_Type_ZC,Registered_Text_c98)==0xc98);
static_assert(offsetof(Object_Type_ZC,Registered_Text_cb8)==0xcb8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_cd8)==0xcd8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_cf8)==0xcf8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_d18)==0xd18);
static_assert(offsetof(Object_Type_ZC,Registered_Text_d38)==0xd38);
static_assert(offsetof(Object_Type_ZC,Member_d58)==0xd58);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_da0)==0xda0);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_db0)==0xdb0);
static_assert(offsetof(Object_Type_ZC,Text_Vector_e00)==0xe00);
static_assert(offsetof(Object_Type_ZC,String_Vector_e18)==0xe18);
static_assert(offsetof(Object_Type_ZC,Member_e30)==0xe30);
static_assert(offsetof(Object_Type_ZC,String_Vector_e48)==0xe48);
static_assert(offsetof(Object_Type_ZC,Member_e60)==0xe60);
static_assert(offsetof(Object_Type_ZC,String_Vector_e78)==0xe78);
static_assert(offsetof(Object_Type_ZC,Member_e90)==0xe90);
static_assert(offsetof(Object_Type_ZC,Member_ea8)==0xea8);
static_assert(offsetof(Object_Type_ZC,Member_ec0)==0xec0);
static_assert(offsetof(Object_Type_ZC,Text_Vector_ed8)==0xed8);
static_assert(offsetof(Object_Type_ZC,Member_ef0)==0xef0);
static_assert(offsetof(Object_Type_ZC,Registered_Text_f18)==0xf18);
static_assert(offsetof(Object_Type_ZC,Member_f38)==0xf38);
static_assert(offsetof(Object_Type_ZC,Registered_Text_f50)==0xf50);
static_assert(offsetof(Object_Type_ZC,Registered_Text_f70)==0xf70);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_f90)==0xf90);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_fa0)==0xfa0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_fb0)==0xfb0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_fc0)==0xfc0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_fd0)==0xfd0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_fe0)==0xfe0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_ff0)==0xff0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1000)==0x1000);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1010)==0x1010);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1020)==0x1020);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1030)==0x1030);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1040)==0x1040);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1050)==0x1050);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1060)==0x1060);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1070)==0x1070);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1080)==0x1080);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1090)==0x1090);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10a0)==0x10a0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10b0)==0x10b0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10c0)==0x10c0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10d0)==0x10d0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10e0)==0x10e0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_10f0)==0x10f0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1100)==0x1100);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1110)==0x1110);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1120)==0x1120);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1130)==0x1130);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1140)==0x1140);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1150)==0x1150);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1160)==0x1160);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1170)==0x1170);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1180)==0x1180);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1190)==0x1190);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11a0)==0x11a0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11b0)==0x11b0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11c0)==0x11c0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11d0)==0x11d0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11e0)==0x11e0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_11f0)==0x11f0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1200)==0x1200);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1210)==0x1210);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1220)==0x1220);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1230)==0x1230);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1240)==0x1240);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1250)==0x1250);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1260)==0x1260);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1270)==0x1270);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1280)==0x1280);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1290)==0x1290);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12a0)==0x12a0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12b0)==0x12b0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12c0)==0x12c0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12d0)==0x12d0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12e0)==0x12e0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_12f0)==0x12f0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1300)==0x1300);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1310)==0x1310);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1320)==0x1320);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1330)==0x1330);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1340)==0x1340);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1350)==0x1350);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1360)==0x1360);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1370)==0x1370);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1380)==0x1380);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1390)==0x1390);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13a0)==0x13a0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13b0)==0x13b0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13c0)==0x13c0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13d0)==0x13d0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13e0)==0x13e0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_13f0)==0x13f0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1400)==0x1400);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1410)==0x1410);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1420)==0x1420);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1430)==0x1430);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1440)==0x1440);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1450)==0x1450);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1460)==0x1460);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1470)==0x1470);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1480)==0x1480);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1490)==0x1490);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14a0)==0x14a0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14b0)==0x14b0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14c0)==0x14c0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14d0)==0x14d0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14e0)==0x14e0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_14f0)==0x14f0);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1500)==0x1500);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1510)==0x1510);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_1520)==0x1520);
static_assert(offsetof(Object_Type_ZC,Member_1538)==0x1538);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_1550)==0x1550);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_1578)==0x1578);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_15a0)==0x15a0);
static_assert(offsetof(Object_Type_ZC,Text_15c8)==0x15c8);
static_assert(offsetof(Object_Type_ZC,Member_15e8)==0x15e8);
static_assert(offsetof(Object_Type_ZC,Member_1610)==0x1610);
static_assert(offsetof(Object_Type_ZC,Text_16f8)==0x16f8);
static_assert(offsetof(Object_Type_ZC,Text_1728)==0x1728);
static_assert(offsetof(Object_Type_ZC,Text_1758)==0x1758);
static_assert(offsetof(Object_Type_ZC,Text_1778)==0x1778);
static_assert(offsetof(Object_Type_ZC,Text_1798)==0x1798);
static_assert(offsetof(Object_Type_ZC,Text_17d0)==0x17d0);
static_assert(offsetof(Object_Type_ZC,Text_17f0)==0x17f0);
static_assert(offsetof(Object_Type_ZC,Text_1820)==0x1820);
static_assert(offsetof(Object_Type_ZC,Text_1840)==0x1840);
static_assert(offsetof(Object_Type_ZC,Text_1860)==0x1860);
static_assert(offsetof(Object_Type_ZC,String_Vector_1880)==0x1880);
static_assert(offsetof(Object_Type_ZC,String_Vector_1898)==0x1898);
static_assert(offsetof(Object_Type_ZC,Text_18b0)==0x18b0);
static_assert(offsetof(Object_Type_ZC,Text_18d0)==0x18d0);
static_assert(offsetof(Object_Type_ZC,Text_18f0)==0x18f0);
static_assert(offsetof(Object_Type_ZC,Text_1910)==0x1910);
static_assert(offsetof(Object_Type_ZC,String_Vector_1938)==0x1938);
static_assert(offsetof(Object_Type_ZC,String_Vector_1950)==0x1950);
static_assert(offsetof(Object_Type_ZC,Text_1968)==0x1968);
static_assert(offsetof(Object_Type_ZC,Text_1990)==0x1990);
static_assert(offsetof(Object_Type_ZC,Text_19b0)==0x19b0);
static_assert(offsetof(Object_Type_ZC,String_Vector_19d0)==0x19d0);
static_assert(offsetof(Object_Type_ZC,String_Vector_19e8)==0x19e8);
static_assert(offsetof(Object_Type_ZC,Member_1a08)==0x1a08);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a28)==0x1a28);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a38)==0x1a38);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a48)==0x1a48);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a58)==0x1a58);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a68)==0x1a68);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1a78)==0x1a78);
static_assert(offsetof(Object_Type_ZC,Member_1a98)==0x1a98);
static_assert(offsetof(Object_Type_ZC,Member_1ab0)==0x1ab0);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1ac8)==0x1ac8);
static_assert(offsetof(Object_Type_ZC,Text_1ad8)==0x1ad8);
static_assert(offsetof(Object_Type_ZC,Reference_1af8)==0x1af8);
static_assert(offsetof(Object_Type_ZC,Text_1b18)==0x1b18);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1b48)==0x1b48);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1b58)==0x1b58);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1b98)==0x1b98);
static_assert(offsetof(Object_Type_ZC,Text_1ba8)==0x1ba8);
static_assert(offsetof(Object_Type_ZC,Text_1bc8)==0x1bc8);
static_assert(offsetof(Object_Type_ZC,Text_1be8)==0x1be8);
static_assert(offsetof(Object_Type_ZC,Text_1c08)==0x1c08);
static_assert(offsetof(Object_Type_ZC,Text_1c28)==0x1c28);
static_assert(offsetof(Object_Type_ZC,Text_1c48)==0x1c48);
static_assert(offsetof(Object_Type_ZC,Text_1c68)==0x1c68);
static_assert(offsetof(Object_Type_ZC,Member_1c88)==0x1c88);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1ca0)==0x1ca0);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1cb8)==0x1cb8);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1cd0)==0x1cd0);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1ce8)==0x1ce8);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1d00)==0x1d00);
static_assert(offsetof(Object_Type_ZC,Type_Vector_1d18)==0x1d18);
static_assert(offsetof(Object_Type_ZC,Member_1d30)==0x1d30);
static_assert(offsetof(Object_Type_ZC,Text_1d78)==0x1d78);
static_assert(offsetof(Object_Type_ZC,Text_1d98)==0x1d98);
static_assert(offsetof(Object_Type_ZC,Text_1dc0)==0x1dc0);
static_assert(offsetof(Object_Type_ZC,Text_1e00)==0x1e00);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1e28)==0x1e28);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1e50)==0x1e50);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1e60)==0x1e60);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1e70)==0x1e70);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1e98)==0x1e98);
static_assert(offsetof(Object_Type_ZC,Registered_Text_1eb0)==0x1eb0);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1ed8)==0x1ed8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1ef8)==0x1ef8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1f18)==0x1f18);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1f40)==0x1f40);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1f68)==0x1f68);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1f80)==0x1f80);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_1fa0)==0x1fa0);
static_assert(offsetof(Object_Type_ZC,Text_1fc8)==0x1fc8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2000)==0x2000);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2010)==0x2010);
static_assert(offsetof(Object_Type_ZC,Registered_Text_2020)==0x2020);
static_assert(offsetof(Object_Type_ZC,Text_2058)==0x2058);
static_assert(offsetof(Object_Type_ZC,Text_2078)==0x2078);
static_assert(offsetof(Object_Type_ZC,Member_2098)==0x2098);
static_assert(offsetof(Object_Type_ZC,Member_20b0)==0x20b0);
static_assert(offsetof(Object_Type_ZC,Member_20c8)==0x20c8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_20f8)==0x20f8);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_2150)==0x2150);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_2160)==0x2160);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_2170)==0x2170);
static_assert(offsetof(Object_Type_ZC,Member_2180)==0x2180);
static_assert(offsetof(Object_Type_ZC,Text_Vector_21b8)==0x21b8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_21f8)==0x21f8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_2210)==0x2210);
static_assert(offsetof(Object_Type_ZC,Text_2230)==0x2230);
static_assert(offsetof(Object_Type_ZC,Text_2250)==0x2250);
static_assert(offsetof(Object_Type_ZC,Text_2270)==0x2270);
static_assert(offsetof(Object_Type_ZC,Text_2298)==0x2298);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_22d8)==0x22d8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_22e8)==0x22e8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_22f8)==0x22f8);
static_assert(offsetof(Object_Type_ZC,Text_2308)==0x2308);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_2328)==0x2328);
static_assert(offsetof(Object_Type_ZC,Sound_Reference_2338)==0x2338);
static_assert(offsetof(Object_Type_ZC,String_Vector_2370)==0x2370);
static_assert(offsetof(Object_Type_ZC,Member_2388)==0x2388);
static_assert(offsetof(Object_Type_ZC,Text_23c0)==0x23c0);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2440)==0x2440);
static_assert(offsetof(Object_Type_ZC,Registered_Text_2470)==0x2470);
static_assert(offsetof(Object_Type_ZC,Registered_Text_24a0)==0x24a0);
static_assert(offsetof(Object_Type_ZC,Text_24c0)==0x24c0);
static_assert(offsetof(Object_Type_ZC,Text_24e0)==0x24e0);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_2508)==0x2508);
static_assert(offsetof(Object_Type_ZC,Text_2530)==0x2530);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_2550)==0x2550);
static_assert(offsetof(Object_Type_ZC,Text_2578)==0x2578);
static_assert(offsetof(Object_Type_ZC,Text_2598)==0x2598);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_25b8)==0x25b8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_25e8)==0x25e8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_25f8)==0x25f8);
static_assert(offsetof(Object_Type_ZC,Registered_Text_2610)==0x2610);
static_assert(offsetof(Object_Type_ZC,Registered_Text_2640)==0x2640);
static_assert(offsetof(Object_Type_ZC,Text_2660)==0x2660);
static_assert(offsetof(Object_Type_ZC,Text_2680)==0x2680);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_26a8)==0x26a8);
static_assert(offsetof(Object_Type_ZC,Text_26d0)==0x26d0);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_26f0)==0x26f0);
static_assert(offsetof(Object_Type_ZC,Text_2718)==0x2718);
static_assert(offsetof(Object_Type_ZC,Text_2738)==0x2738);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_2758)==0x2758);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2788)==0x2788);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2798)==0x2798);
static_assert(offsetof(Object_Type_ZC,Registered_Text_27b0)==0x27b0);
static_assert(offsetof(Object_Type_ZC,Registered_Text_27e0)==0x27e0);
static_assert(offsetof(Object_Type_ZC,Text_2800)==0x2800);
static_assert(offsetof(Object_Type_ZC,Text_2820)==0x2820);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_2848)==0x2848);
static_assert(offsetof(Object_Type_ZC,Text_2870)==0x2870);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_2890)==0x2890);
static_assert(offsetof(Object_Type_ZC,Text_28b8)==0x28b8);
static_assert(offsetof(Object_Type_ZC,Text_28d8)==0x28d8);
static_assert(offsetof(Object_Type_ZC,Registry_C_Text_28f8)==0x28f8);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2928)==0x2928);
static_assert(offsetof(Object_Type_ZC,Owned_Reference_2938)==0x2938);
}
namespace leaf {
void Destroy_Game_Object_Type_ZC(void* self) {
    auto* object=static_cast<Object_Type_ZC*>(self);
    gameobject::Install_Type_Table(object);
    Reset_Mode_References_ZA(self);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2938);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2928);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_28f8);
    game_stl::Tidy(&object->Text_28d8);
    game_stl::Tidy(&object->Text_28b8);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_2890);
    game_stl::Tidy(&object->Text_2870);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_2848);
    game_stl::Tidy(&object->Text_2820);
    game_stl::Tidy(&object->Text_2800);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_27e0);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_27b0);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2798);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2788);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_2758);
    game_stl::Tidy(&object->Text_2738);
    game_stl::Tidy(&object->Text_2718);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_26f0);
    game_stl::Tidy(&object->Text_26d0);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_26a8);
    game_stl::Tidy(&object->Text_2680);
    game_stl::Tidy(&object->Text_2660);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_2640);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_2610);
    Release_Owned_Pointer_Base(&object->Owned_Reference_25f8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_25e8);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_25b8);
    game_stl::Tidy(&object->Text_2598);
    game_stl::Tidy(&object->Text_2578);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_2550);
    game_stl::Tidy(&object->Text_2530);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_2508);
    game_stl::Tidy(&object->Text_24e0);
    game_stl::Tidy(&object->Text_24c0);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_24a0);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_2470);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2440);
    game_stl::Tidy(&object->Text_23c0);
    engine::modes::Destroy_Indices(&object->Member_2388);
    String_DynamicVector_Destroy_Body(&object->String_Vector_2370);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_2338);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_2328);
    game_stl::Tidy(&object->Text_2308);
    Release_Owned_Pointer_Base(&object->Owned_Reference_22f8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_22e8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_22d8);
    game_stl::Tidy(&object->Text_2298);
    game_stl::Tidy(&object->Text_2270);
    game_stl::Tidy(&object->Text_2250);
    game_stl::Tidy(&object->Text_2230);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_2210);
    Release_Owned_Pointer_Base(&object->Owned_Reference_21f8);
    Tidy_Vector_Of_Strings_IY(&object->Text_Vector_21b8);
    audio::Destroy_Music_Reference(&object->Member_2180);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_2170);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_2160);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_2150);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_20f8);
    Destroy_Reference_Vector_ZC(reinterpret_cast<game_stl::Vector<Reference_Record_ZC>*>(&object->Member_20c8));
    Destroy_Reference_Vector_ZC(reinterpret_cast<game_stl::Vector<Reference_Record_ZC>*>(&object->Member_20b0));
    gameobject::Destroy_Type_String_Records(&object->Member_2098,0x28,0);
    game_stl::Tidy(&object->Text_2078);
    game_stl::Tidy(&object->Text_2058);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_2020);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2010);
    Release_Owned_Pointer_Base(&object->Owned_Reference_2000);
    game_stl::Tidy(&object->Text_1fc8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1fa0);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1f80);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1f68);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1f40);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1f18);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1ef8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1ed8);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_1eb0);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1e98);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1e70);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1e60);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1e50);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1e28);
    game_stl::Tidy(&object->Text_1e00);
    game_stl::Tidy(&object->Text_1dc0);
    game_stl::Tidy(&object->Text_1d98);
    game_stl::Tidy(&object->Text_1d78);
    Destroy_Reference_Vector_ZC(reinterpret_cast<game_stl::Vector<Reference_Record_ZC>*>(&object->Member_1d30));
    Destroy_Type_Vector_ZC(&object->Type_Vector_1d18);
    Destroy_Type_Vector_ZC(&object->Type_Vector_1d00);
    Destroy_Type_Vector_ZC(&object->Type_Vector_1ce8);
    Destroy_Type_Vector_ZC(&object->Type_Vector_1cd0);
    Destroy_Type_Vector_ZC(&object->Type_Vector_1cb8);
    Destroy_Type_Vector_ZC(&object->Type_Vector_1ca0);
    foundation::Destroy_Type_Pointer_Vector(&object->Member_1c88);
    game_stl::Tidy(&object->Text_1c68);
    game_stl::Tidy(&object->Text_1c48);
    game_stl::Tidy(&object->Text_1c28);
    game_stl::Tidy(&object->Text_1c08);
    game_stl::Tidy(&object->Text_1be8);
    game_stl::Tidy(&object->Text_1bc8);
    game_stl::Tidy(&object->Text_1ba8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1b98);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1b58);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1b48);
    game_stl::Tidy(&object->Text_1b18);
    Release_ZC(object->Reference_1af8);
    game_stl::Tidy(&object->Text_1ad8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1ac8);
    gameobject::Destroy_Type_Secondary_References(&object->Member_1ab0);
    gameobject::Destroy_Type_Secondary_References(&object->Member_1a98);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a78);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a68);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a58);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a48);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a38);
    Release_Owned_Pointer_Base(&object->Owned_Reference_1a28);
    engine::modes::Destroy_Indices(&object->Member_1a08);
    String_DynamicVector_Destroy_Body(&object->String_Vector_19e8);
    String_DynamicVector_Destroy_Body(&object->String_Vector_19d0);
    game_stl::Tidy(&object->Text_19b0);
    game_stl::Tidy(&object->Text_1990);
    game_stl::Tidy(&object->Text_1968);
    String_DynamicVector_Destroy_Body(&object->String_Vector_1950);
    String_DynamicVector_Destroy_Body(&object->String_Vector_1938);
    game_stl::Tidy(&object->Text_1910);
    game_stl::Tidy(&object->Text_18f0);
    game_stl::Tidy(&object->Text_18d0);
    game_stl::Tidy(&object->Text_18b0);
    String_DynamicVector_Destroy_Body(&object->String_Vector_1898);
    String_DynamicVector_Destroy_Body(&object->String_Vector_1880);
    game_stl::Tidy(&object->Text_1860);
    game_stl::Tidy(&object->Text_1840);
    game_stl::Tidy(&object->Text_1820);
    game_stl::Tidy(&object->Text_17f0);
    game_stl::Tidy(&object->Text_17d0);
    game_stl::Tidy(&object->Text_1798);
    game_stl::Tidy(&object->Text_1778);
    game_stl::Tidy(&object->Text_1758);
    game_stl::Tidy(&object->Text_1728);
    game_stl::Tidy(&object->Text_16f8);
    foundation::Destroy_Name_Reference_Record_Vector(&object->Member_1610);
    audio::Destroy_Music_Reference(&object->Member_15e8);
    game_stl::Tidy(&object->Text_15c8);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_15a0);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_1578);
    Unregister_From_Registry_C_And_Clear_String(&object->Registry_C_Text_1550);
    gameobject::Destroy_Type_Two_String_Records(&object->Member_1538);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1520);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1510);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1500);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14f0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14e0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14d0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14c0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14b0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_14a0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1490);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1480);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1470);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1460);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1450);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1440);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1430);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1420);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1410);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1400);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13f0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13e0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13d0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13c0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13b0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_13a0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1390);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1380);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1370);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1360);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1350);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1340);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1330);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1320);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1310);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1300);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12f0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12e0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12d0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12c0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12b0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_12a0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1290);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1280);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1270);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1260);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1250);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1240);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1230);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1220);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1210);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1200);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11f0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11e0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11d0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11c0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11b0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_11a0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1190);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1180);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1170);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1160);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1150);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1140);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1130);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1120);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1110);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1100);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10f0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10e0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10d0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10c0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10b0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_10a0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1090);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1080);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1070);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1060);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1050);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1040);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1030);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1020);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1010);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_1000);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_ff0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_fe0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_fd0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_fc0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_fb0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_fa0);
    audio::Destroy_SFX_Reference(&object->Sound_Reference_f90);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_f70);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_f50);
    gameobject::Destroy_Type_Byte_Buffer(&object->Member_f38);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_f18);
    foundation::Destroy_Pointer_Vector(reinterpret_cast<foundation::Pointer_Vector*>(&object->Member_ef0));
    Tidy_Vector_Of_Strings_IY(&object->Text_Vector_ed8);
    engine::modes::Destroy_Indices(&object->Member_ec0);
    gameobject::Destroy_Type_Vector(&object->Member_ea8,gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&object->Member_e90,gameobject::Type_Vector_Kind::Hard_Point_Types);
    String_DynamicVector_Destroy_Body(&object->String_Vector_e78);
    engine::modes::Destroy_Indices(&object->Member_e60);
    String_DynamicVector_Destroy_Body(&object->String_Vector_e48);
    gameobject::Destroy_Type_Vector(&object->Member_e30,gameobject::Type_Vector_Kind::Hard_Point_Data);
    String_DynamicVector_Destroy_Body(&object->String_Vector_e18);
    Tidy_Vector_Of_Strings_IY(&object->Text_Vector_e00);
    Release_Owned_Pointer_Base(&object->Owned_Reference_db0);
    Release_Owned_Pointer_Base(&object->Owned_Reference_da0);
    foundation::Destroy_Name_Reference_Record_Map(&object->Member_d58);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_d38);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_d18);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_cf8);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_cd8);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_cb8);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_c98);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_c78);
    game_stl::Tidy(&object->Text_c58);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_c38);
    Release_Owned_Pointer_Base(&object->Owned_Reference_c28);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_bf8);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_bd8);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_bc0);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_ba8);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b90);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b78);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b60);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b48);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b30);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b18);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_b00);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_ae8);
    Destroy_Reference_Vector_ZC(&object->Reference_Vector_ad0);
    gameobject::Destroy_Type_Vector(&object->Member_ab8,gameobject::Type_Vector_Kind::Floats);
    Tidy_Vector_Of_Strings_IY(&object->Text_Vector_aa0);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_a78);
    Release_Owned_Pointer_Base(&object->Owned_Reference_a68);
    Release_Owned_Pointer_Base(&object->Owned_Reference_a58);
    game_stl::Tidy(&object->Text_a38);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_a10);
    Release_Owned_Pointer_Base(&object->Owned_Reference_9e8);
    foundation::Destroy_Name_Reference_Record_Vector(&object->Member_9d0);
    foundation::Destroy_Name_Reference_Record_Vector(&object->Member_9b8);
    engine::modes::Destroy_Positions(&object->Member_998);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_970);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_950);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_930);

    game_stl::Tidy(&object->Wide_Text_8f8);
    game_stl::Tidy(&object->Text_8d8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_8c8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_8b8);
    Release_Owned_Pointer_Base(&object->Owned_Reference_8a8);
    game_stl::Tidy(&object->Text_848);
    gameobject::Destroy_Type_String_Records(&object->Member_830,0x28,0);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_810);
    Remove_From_Global_Vector_Then_Destroy(&object->Registered_Text_7e0);
    game_stl::Tidy(&object->Text_7a0);
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(&object->Animation_Storage_788));
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(&object->Animation_Storage_778));
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(&object->Animation_Storage_768));
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(&object->Animation_Storage_758));
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(&object->Animation_Storage_748));
    String_DynamicVector_Destroy_Body(&object->String_Vector_730);
    String_DynamicVector_Destroy_Body(&object->String_Vector_718);
    String_DynamicVector_Destroy_Body(&object->String_Vector_700);
    String_DynamicVector_Destroy_Body(&object->String_Vector_6e8);
    String_DynamicVector_Destroy_Body(&object->String_Vector_6d0);
    game_stl::Tidy(&object->Text_6b0);
    game_stl::Tidy(&object->Text_690);
    game_stl::Tidy(&object->Text_670);
    Tidy_Vector_Of_Strings_IY(&object->Text_Vector_630);
    game_stl::Tidy(&object->Text_610);
    game_stl::Tidy(&object->Text_5f0);
    game_stl::Tidy(&object->Text_580);
    game_stl::Tidy(&object->Text_560);
    game_stl::Tidy(&object->Text_540);
    gameobject::Destroy_Type_List(&object->Member_508);
    foundation::Destroy_Named_Reference(&object->Member_490,foundation::Named_Reference_Kind::Faction);

    game_stl::Tidy(&object->Text_418);
    game_stl::Tidy(&object->Text_3f8);
    game_stl::Tidy(&object->Text_3d8);
    game_stl::Tidy(&object->Text_348);
    game_stl::Tidy(&object->Text_320);

    gameobject::Destroy_Type_Raw_Records(&object->Member_2d8,0x18);
    engine::graphics::Install_Texture_Reference_Table(&object->Model_Vector_2c0); Tidy_Texture_References_OU(&object->Model_Vector_2c0);
    Release_ZC(object->Reference_2b8);
    Release_ZC(object->Reference_2b0);
    Release_ZC(object->Reference_2a8);
    Release_ZC(object->Reference_2a0);
    Release_ZC(object->Reference_298);
    Release_ZC(object->Reference_290);
    Release_ZC(object->Reference_288);
    game_stl::Tidy(&object->Text_268);
    game_stl::Tidy(&object->Text_248);
    gameobject::Destroy_Type_String_Records(&object->Member_220,0x28,8);
    game_stl::Tidy(&object->Text_200);
    game_stl::Tidy(&object->Text_1e0);
    game_stl::Tidy(&object->Text_1c0);
    game_stl::Tidy(&object->Text_1a0);
    game_stl::Tidy(&object->Text_180);
    game_stl::Tidy(&object->Text_160);
    game_stl::Tidy(&object->Wide_Text_140);
    game_stl::Tidy(&object->Text_120);
    game_stl::Tidy(&object->Text_f8);
    gameobject::Install_Type_Base_Table(object);
}
REIMPL_REPLACE(0x14036a070,leaf::Destroy_Game_Object_Type_ZC);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
struct Saved_Type_ZC {std::uint8_t Pad[0x11c];std::uint32_t Id;};
struct Saved_Pair_Node_ZC {Saved_Pair_Node_ZC* Next;void* Previous;std::uint32_t Key,Value;};
struct Saved_Unit_Node_ZC {Saved_Unit_Node_ZC* Next;void* Previous;std::uint64_t Key;game_stl::Vector<void*> Units;std::uint64_t Value;};
struct Saved_Unit_List_ZC {std::uint8_t Pad[8];Saved_Unit_Node_ZC* Head;std::uint32_t Count;};
struct Saved_Goal_Node_ZC {Saved_Goal_Node_ZC* Next;void* Previous;std::uint32_t Id;std::uint32_t Pad;std::uint64_t Value;Saved_Type_ZC* Type;std::uint32_t State;std::uint32_t PadB;std::uint64_t Other;};
struct Saved_Script_ZC {std::uint8_t Pad[0x68];game_stl::String Name;};
struct Saved_Group_ZC {
    std::uint8_t Pad[0x28];std::uint8_t Identity[0x18];Saved_Unit_List_ZC* Unit_List;std::uint8_t Active;
    std::uint8_t PadB[0x37];Saved_Script_ZC* Script;game_stl::Vector<void*> Objects;
    std::uint8_t Pair_Pad[8];Saved_Pair_Node_ZC* Pair_Head;std::uint8_t PadC[0x38];Saved_Goal_Node_ZC* Goal_Head;
    std::uint8_t PadD[0x30];game_stl::Vector<void*> Others;
};
static_assert(offsetof(Saved_Type_ZC,Id)==0x11c);
static_assert(offsetof(Saved_Pair_Node_ZC,Next)==0);
static_assert(offsetof(Saved_Pair_Node_ZC,Key)==0x10);
static_assert(offsetof(Saved_Pair_Node_ZC,Value)==0x14);
static_assert(offsetof(Saved_Unit_Node_ZC,Key)==0x10);
static_assert(offsetof(Saved_Unit_Node_ZC,Units)==0x18);
static_assert(offsetof(Saved_Unit_Node_ZC,Value)==0x30);
static_assert(offsetof(Saved_Unit_List_ZC,Head)==8);
static_assert(offsetof(Saved_Unit_List_ZC,Count)==0x10);
static_assert(offsetof(Saved_Goal_Node_ZC,Id)==0x10);
static_assert(offsetof(Saved_Goal_Node_ZC,Value)==0x18);
static_assert(offsetof(Saved_Goal_Node_ZC,Type)==0x20);
static_assert(offsetof(Saved_Goal_Node_ZC,State)==0x28);
static_assert(offsetof(Saved_Goal_Node_ZC,Other)==0x30);
static_assert(offsetof(Saved_Script_ZC,Name)==0x68);
static_assert(offsetof(Saved_Group_ZC,Identity)==0x28);
static_assert(offsetof(Saved_Group_ZC,Unit_List)==0x40);
static_assert(offsetof(Saved_Group_ZC,Active)==0x48);
static_assert(offsetof(Saved_Group_ZC,Script)==0x80);
static_assert(offsetof(Saved_Group_ZC,Objects)==0x88);
static_assert(offsetof(Saved_Group_ZC,Pair_Head)==0xa8);
static_assert(offsetof(Saved_Group_ZC,Goal_Head)==0xe8);
static_assert(offsetof(Saved_Group_ZC,Others)==0x120);
// Keep the bitwise result accumulation: every writer runs even after a failure.
std::uint8_t Save_Micro_ZC(ChunkWriterClass* writer,std::uint8_t id,const void* data,std::int32_t bytes) {
    auto good=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
    good &= static_cast<std::uint8_t>(writer->Write(data,bytes,nullptr));good &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());return good;
}
std::uint8_t Save_Pointer_Vector_ZC(ChunkWriterClass* writer,std::uint32_t chunk,game_stl::Vector<void*>* vector) {
    const auto count=static_cast<std::uint32_t>(vector->Last-vector->First);
    auto good=static_cast<std::uint8_t>(writer->Begin_Chunk(chunk));
    for(std::uint32_t i=0;i<count;++i) {
        if(vector->First[i]) reimpl::original<void(*)()>(0x1401fed10)();
        good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,3,vector->First+i,8));
    }
    good &= static_cast<std::uint8_t>(writer->End_Chunk());return good;
}
}
namespace leaf {
std::uint8_t Save_Instantiated_Group_ZC(void* self,ChunkWriterClass* writer) {
    auto* group=static_cast<Saved_Group_ZC*>(self);auto count=group->Unit_List->Count;
    auto good=static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    auto identity=reinterpret_cast<std::uint64_t>(self);
    good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,9,&identity,8));foundation::note_saved_identity(identity);
    identity=reinterpret_cast<std::uint64_t>(group->Identity);
    good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,12,&identity,8));foundation::note_saved_identity(identity);
    good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,2,&count,4));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,10,&group->Active,1));good &= static_cast<std::uint8_t>(writer->End_Chunk());
    if(group->Script) {
        good &= static_cast<std::uint8_t>(writer->Begin_Chunk(13));good &= static_cast<std::uint8_t>(writer->Write_String(group->Script->Name.c_str(),nullptr));good &= static_cast<std::uint8_t>(writer->End_Chunk());
        good &= static_cast<std::uint8_t>(writer->Begin_Chunk(14));good &= static_cast<std::uint8_t>(Save_Script_Threads_YV(group->Script,writer));good &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    game_stl::Vector<std::uint32_t> absent{};
    for(std::int32_t i=0;i<static_cast<std::int32_t>(group->Objects.Last-group->Objects.First);++i) {
        if(group->Objects.First[i]==reinterpret_cast<void*>(~std::uintptr_t{0})) {
            auto index=static_cast<std::uint32_t>(i);
            if(absent.Last==absent.End) Insert_Dword_Reallocate_TA(&absent,absent.Last,&index);else *absent.Last++=index;
            group->Objects.First[i]=nullptr;
        }
    }
    auto section=static_cast<std::uint8_t>(writer->Begin_Chunk(17));
    auto absent_count=static_cast<std::uint32_t>(absent.Last-absent.First);
    for(std::uint32_t i=0;i<absent_count;++i) section &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,3,absent.First+i,4));
    section &= static_cast<std::uint8_t>(writer->End_Chunk());good &= static_cast<std::uint8_t>(section);
    good &= static_cast<std::uint8_t>(Save_Pointer_Vector_ZC(writer,15,&group->Objects));
    if(reinterpret_cast<std::uintptr_t>(self)==~std::uintptr_t{0}-0x9f || !writer) good=0;
    else {
        section=writer->Begin_Chunk(16);
        for(auto* node=group->Pair_Head->Next;node!=group->Pair_Head;node=node->Next) {
            section &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));section &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,1,&node->Key,4));section &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,2,&node->Value,4));section &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        section &= static_cast<std::uint8_t>(writer->End_Chunk());good &= static_cast<std::uint8_t>(section);
    }
    for(auto* node=group->Unit_List->Head->Next;node!=group->Unit_List->Head;node=node->Next) {
        good &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,5,&node->Key,8));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,6,&node->Value,8));good &= static_cast<std::uint8_t>(writer->End_Chunk());
        section=writer->Begin_Chunk(8);auto size=static_cast<std::uint32_t>(node->Units.Last-node->Units.First);
        for(std::uint32_t i=0;i<size;++i) section &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,3,node->Units.First+i,8));
        section &= static_cast<std::uint8_t>(writer->End_Chunk());good &= static_cast<std::uint8_t>(section);
    }
    for(auto* node=group->Goal_Head->Next;node!=group->Goal_Head;node=node->Next) {
        good &= static_cast<std::uint8_t>(writer->Begin_Chunk(18));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,19,&node->Id,4));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,20,&node->Value,8));
        auto id=node->Type?node->Type->Id:0;good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,21,&id,4));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,22,&node->State,4));good &= static_cast<std::uint8_t>(Save_Micro_ZC(writer,23,&node->Other,8));good &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    good &= static_cast<std::uint8_t>(Save_Pointer_Vector_ZC(writer,24,&group->Others));
    if(absent.First) game_stl::Free_Storage(&absent);return good;
}
REIMPL_REPLACE(0x1404d5250,leaf::Save_Instantiated_Group_ZC);
}

#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
struct Path_Data_ZC {std::uint8_t Pad[0x200];LocomotorSubObject Path;};
struct Path_Type_ZC {std::uint8_t Pad[0xc48];std::int32_t Count;};
struct Path_Object_ZC {std::uint8_t Pad[0x78];float Position[3];std::uint8_t PadB[0x24];Path_Data_ZC* Data;std::uint8_t PadC[0x1e8];Path_Type_ZC* Type;std::uint8_t PadD[0x84];std::int32_t Variant;};
static_assert(offsetof(Path_Data_ZC,Path)==0x200);
static_assert(offsetof(Path_Type_ZC,Count)==0xc48);
static_assert(offsetof(Path_Object_ZC,Position)==0x78);
static_assert(offsetof(Path_Object_ZC,Data)==0xa8);
static_assert(offsetof(Path_Object_ZC,Type)==0x298);
static_assert(offsetof(Path_Object_ZC,Variant)==0x324);
float Length_ZC(float x,float y) {return foundation::Square_Root(x*x+y*y);}
}
namespace leaf {
bool Trim_Path_At_Obstruction_ZC(std::uintptr_t self,void* object,void* target,const float* destination) {
    if(!object || !target) return false;
    auto* unit=static_cast<Path_Object_ZC*>(object);
    if(!unit->Data || static_cast<std::int32_t>(unit->Data->Path.Keys.size())==0) return false;
    auto* type=unit->Type;auto* path=&unit->Data->Path;
    auto* attached=static_cast<Path_Object_ZC*>(Find_Attached_Target_BQ(object,nullptr));
    float radius=0;
    if(attached) {
        radius=Get_Object_Scale_WI(type,object);
        if(type->Count>0 && Entry_Value_At_Or_Null(type,unit->Variant)) radius+=GameObject_Get_Bounds_Radius_OV(attached);
    }
    auto* last=static_cast<const float*>(Get_Entry_Clamped(path,static_cast<std::uint32_t>(path->Keys.size()-1)));
    game_stl::Vector<void*> candidates{};
    float rectangle[4]={last[0]-80.0f,last[1]-80.0f,160.0f,160.0f};
    void* runtime=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140685fba: only RCX runtime, RAX pointer.
    void* system=Virtual_ZC<void*(*)(void*)>(runtime,71)(runtime);
    void* index=system?::leaf::Find_Element_By_Key_Int_20_Entry(system,16):nullptr;
    bool result=false;
    if(index) {
        reimpl::original<std::uint64_t(*)(void*,std::uintptr_t,void*)>(0x1405d7a00)(index,reinterpret_cast<std::uintptr_t>(rectangle),&candidates);
        if(candidates.Last==candidates.End) {auto value=reinterpret_cast<std::uint64_t>(target);Insert_Qword_Vector_TB(&candidates,candidates.Last,&value);}else *candidates.Last++=target;
        for(auto** item=candidates.First;item!=candidates.Last;) {
            // Signatures from 14068603b/604c/605c: RCX object and EDX 1
            // for interface lookup; subsequent predicates use only RCX.
            void* interface_=Virtual_ZC<void*(*)(void*,std::uint32_t)>(*item,2)(*item,1);
            if(!interface_ || Virtual_ZC<bool(*)(void*)>(interface_,53)(interface_) || Virtual_ZC<bool(*)(void*)>(interface_,54)(interface_)) {
                std::memmove(item,item+1,static_cast<std::size_t>(candidates.Last-(item+1))*8);--candidates.Last;
            } else ++item;
        }
        float total=Compute_Path_Length_BU(path),distance=total;
        float point[3]={0,0,0},direction[3]={0,0,0},dimensions[2]={0,0};
        Get_Type_Dimensions_YX(type,dimensions,dimensions+1);dimensions[0]+=5.0f;
        while(distance>=0) {
            if(!path->Sample_Position_And_Direction(distance,point,direction)) break;
            float normalized[2]={direction[0],direction[1]};float length=Length_ZC(normalized[0],normalized[1]);
            if(length>0) {float reciprocal=1.0f/length;normalized[0]*=reciprocal;normalized[1]*=reciprocal;}
            float perpendicular[2]={-normalized[1],normalized[0]};float origin[2]={point[0],point[1]};
            std::uint8_t bounds[0x20];Construct_Four_Pairs_BS(bounds,origin,dimensions,normalized,perpendicular);
            bool blocked=false;
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(candidates.Last-candidates.First);++i) {
                if(candidates.First[i]) {
                    std::uint8_t other_bounds[0xb0];Construct_Rotated_Bounds_KR(candidates.First[i],other_bounds);
                    if(reimpl::original<bool(*)(const void*,const void*)>(0x14020d690)(other_bounds,bounds)) {blocked=true;break;}
                }
            }
            if(!blocked && attached) blocked=Length_ZC(point[1]-attached->Position[1],point[0]-attached->Position[0])>radius;
            if(!blocked) {
                if(destination[0]!=0 || destination[1]!=0 || destination[2]!=0) {
                    float to_point=Length_ZC(point[1]-last[1],point[0]-last[0]);
                    float to_destination=Length_ZC(destination[1]-last[1],destination[0]-last[0]);
                    if(to_point>to_destination) break;
                }
                Trim_Overlapping_Paths_TS(self,object,(total-distance)+3.0f);
                float x=direction[0],y=direction[1];length=Length_ZC(x,y);
                if(length>0) {float reciprocal=1.0f/length;x*=reciprocal;y*=reciprocal;}
                auto* other=static_cast<Path_Object_ZC*>(target);
                float dot=(other->Position[1]-point[1])*y+x*(other->Position[0]-point[0]);
                result=!(-0.001>static_cast<double>(dot));break;
            }
            if(distance==0) break;
            distance-=5.0f;if(distance<0) distance=0;
        }
    }
    if(candidates.First) game_stl::Free_Storage(&candidates);return result;
}
REIMPL_REPLACE(0x140685e10,leaf::Trim_Path_At_Obstruction_ZC);
}

#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/collision/collision_common.hpp"
#include <xmmintrin.h>
#include <bit>
namespace {
struct Queued_Order_ZC {std::uint8_t Pad[0x38];std::uint32_t Frame;std::uint8_t PadB[0x10];std::uint32_t Mask;std::uint8_t PadC[0x18];};
struct Movement_Data_ZC {std::uint8_t Pad[0xec];float Speed;std::uint8_t PadB[0x1bc];std::uint32_t Duration;};
struct Movement_Object_ZC {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t PadB[0x24];float Position[3];float Orientation[3];std::uint8_t PadC[0x18];Movement_Data_ZC* Data;std::uint8_t PadD[0x1e8];void* Type;};
struct Movement_Order_ZC {game_stl::Vector<void*> Objects;std::uint8_t Pad[0x40];game_stl::Vector<LocomotorPathKey> Path;std::uint8_t PadB[0x18];std::uint32_t State;std::uint8_t PadC[0x5c];game_stl::Vector<Queued_Order_ZC> Orders;};
static_assert(sizeof(Queued_Order_ZC)==0x68);
static_assert(offsetof(Queued_Order_ZC,Frame)==0x38);
static_assert(offsetof(Queued_Order_ZC,Mask)==0x4c);
static_assert(offsetof(Movement_Data_ZC,Speed)==0xec);
static_assert(offsetof(Movement_Data_ZC,Duration)==0x2ac);
static_assert(offsetof(Movement_Object_ZC,Id)==0x50);
static_assert(offsetof(Movement_Object_ZC,Position)==0x78);
static_assert(offsetof(Movement_Object_ZC,Orientation)==0x84);
static_assert(offsetof(Movement_Object_ZC,Data)==0xa8);
static_assert(offsetof(Movement_Object_ZC,Type)==0x298);
static_assert(offsetof(Movement_Order_ZC,Objects)==0);
static_assert(offsetof(Movement_Order_ZC,Path)==0x58);
static_assert(offsetof(Movement_Order_ZC,State)==0x88);
static_assert(offsetof(Movement_Order_ZC,Orders)==0xe8);
static_assert(offsetof(Ellipse_Query_ZC,Layer)==0x38);
}
namespace leaf {
bool Build_Single_Object_Path_ZC(void* self) {
    auto* order=static_cast<Movement_Order_ZC*>(self);auto count=order->Objects.Last-order->Objects.First;
    if(static_cast<std::uint32_t>(count)!=1 || !count || !*order->Objects.First) return false;
    const auto size=order->Orders.Last-order->Orders.First;
    auto frame=size?order->Orders.First[size-1].Frame:*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(foundation::Last_Formation_Order_Fallback()) + 0x38);
    if(frame<*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) return false;
    auto* object=static_cast<Movement_Object_ZC*>(*order->Objects.First);
    if(!object->Type || !object->Data) return false;
    // Signature from call site 140418e60: RCX object, EDX interface 1, RAX pointer.
    void* interface_=Virtual_ZC<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
    if(!interface_) return false;
    float duration=static_cast<float>(object->Data->Duration);
    reimpl::original<void(*)(void*)>(0x14054e720)(&order->Path);
    float start[3]={object->Position[0],object->Position[1],object->Position[2]},heading[2];
    Degrees_To_Cos_Sin_LB_Entry(object->Orientation,heading);
    float distance=Movement_Path_Distance_NJ(self,object->Data->Speed);
    float finish[3]={start[0]+heading[0]*distance,start[1]+heading[1]*distance,start[2]+0.0f};
    float radius=collision::Collision_Object_Radius(object)/ *engine::config::Game_Constants_Field<float,0x1554>();
    Ellipse_Query_ZC query;leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    Get_Type_Dimensions_YX(object->Type,&query.Radius_X,&query.Radius_Y);
    query.Direction_X=heading[0];query.Direction_Y=heading[1];query.Start_X=start[0];query.Start_Y=start[1];query.End_X=finish[0];query.End_Y=finish[1];
    query.Start_Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.End_Time=(query.Start_Time+duration)+radius;query.Skip_A=object->Id;
    query.Layer=static_cast<std::uint32_t>(static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1))));
    void* runtime=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140418ff0: RCX runtime, RAX pointer.
    void* system=Virtual_ZC<void*(*)(void*)>(runtime,71)(runtime);
    if(!system) return false;
    auto mask=leaf::Query_Collision_Mask_Entry(system,&query);
    if(!mask) {query.Layer=8;mask=leaf::Query_Collision_Mask_Entry(system,&query);}
    auto* first=static_cast<Queued_Order_ZC*>(foundation::Movement_Order_At(self,0));
    if(static_cast<std::uint32_t>(order->Orders.Last-order->Orders.First)!=1 || !(mask&first->Mask)) {
        float speed=object->Data->Speed;float zero[3]={0,0,0};
        // The stack temporary at rsp+0x90 has 0x90 bytes available; the
        // constructor writes one 0x34-byte path key into its prefix.
        std::uint8_t temporary[0x90];
        auto append=[&](const float* position) {
            auto* value=leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(temporary),reinterpret_cast<const std::uint32_t*>(position),reinterpret_cast<const std::uint32_t*>(zero));
            if(order->Path.Last==order->Path.End) Insert_Record52_SZ(&order->Path,order->Path.Last,value);
            else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(order->Path.Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(value));++order->Path.Last;}
        };
        append(start);append(finish);
        auto* a=reinterpret_cast<LocomotorPathKey*>(reinterpret_cast<LocomotorSubObject*>(&order->Path)->Key_Or_Default(static_cast<std::uint32_t>(0)));
        auto* b=reinterpret_cast<LocomotorPathKey*>(reinterpret_cast<LocomotorSubObject*>(&order->Path)->Key_Or_Default(static_cast<std::uint32_t>(1)));
        a->Value_30=std::bit_cast<std::uint32_t>(query.Start_Time);a->Direction[2]=0;a->Direction[0]=heading[0];a->Direction[1]=heading[1];a->Value_18=std::bit_cast<std::uint32_t>(speed);
        b->Direction[2]=0;b->Direction[0]=heading[0];b->Direction[1]=heading[1];b->Value_30=std::bit_cast<std::uint32_t>(query.Start_Time+duration);
        float desired=reimpl::original<float(*)(void*)>(0x14041b200)(self);
        // Signatures from call sites 14041924c and 14041925d: only RCX
        // interface receiver; each result is consumed as float in XMM0.
        float deceleration=Virtual_ZC<float(*)(void*)>(interface_,92)(interface_);
        if(desired>speed) {
            float acceleration=Virtual_ZC<float(*)(void*)>(interface_,91)(interface_);
            desired=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(desired),_mm_set_ss(acceleration*duration+speed)));
        } else desired=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(desired),_mm_set_ss(speed-deceleration*duration)));
        b->Value_18=std::bit_cast<std::uint32_t>(desired);order->State=6;return true;
    }
    runtime=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140419077: only RCX runtime, RAX pointer.
    void* groups=Virtual_ZC<void*(*)(void*)>(runtime,69)(runtime);
    if(groups) {
        game_stl::Vector<void*> units{};auto value=reinterpret_cast<std::uint64_t>(object);
        Insert_Qword_Vector_TB(&units,nullptr,&value);Notify_Affected_Groups_TJ(groups,&units,0,0);
        if(units.First) game_stl::Free_Storage(&units);
    }
    return false;
}
REIMPL_REPLACE(0x140418d90,leaf::Build_Single_Object_Path_ZC);
}

#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
namespace {
struct Task_Enabled_ZC {std::uint8_t Pad[0xd0];std::uint8_t Enabled;};
struct Task_Settings_ZC {std::uint8_t Pad[0x60];Task_Enabled_ZC* Settings;};
struct Task_Data_ZC {std::uint8_t Pad[0xf0];Task_Settings_ZC* Data;};
struct Task_ZC {
    std::uint8_t Pad[0x30];void* Reference;std::uint8_t PadB[8];std::uint8_t Link[0x28];void* Owner;
    std::uint8_t PadC[0x18];void* Type;std::uint8_t PadD[0x10];Task_Data_ZC* Data;
};
struct Task_Ring_Node_ZC {Task_Ring_Node_ZC* Previous;Task_Ring_Node_ZC* Next;void* Unknown;void* Value;};
struct Task_Ring_ZC {void* Vtable;Task_Ring_Node_ZC Sentinel;};
struct Task_Mode_ZC {std::uint8_t Pad[0x34];std::int32_t Mode;};
struct Task_Source_ZC {std::uint8_t Pad[0x28];Task_Mode_ZC* Mode;std::uint8_t PadB[0x10];Task_Ring_ZC* Tasks;};
struct Group_Adder_ZC {std::uint8_t Pad[0x28];std::uint8_t Listener[0x10];Task_Source_ZC* Source;void* Map;std::uint8_t PadM[0x38];void* Script;std::uint8_t PadB[0x18];std::uint8_t Counts[0x40];};
struct Addable_Object_ZC {std::uint8_t Pad[0x38];std::uint8_t Signals[0x10];std::uint8_t PadB[0x358];std::uint8_t Flags;std::uint8_t PadC[0x27];std::uint8_t Enabled;};
struct Task_Map_Node_ZC {void* Next;void* Previous;void* Key;game_stl::Vector<Task_ZC*> Tasks;};
struct Task_Map_Value_ZC {void* Key;game_stl::Vector<Task_ZC*> Tasks;std::uint64_t Other;};
struct Map_Insert_ZC {void* Node;std::uint8_t Inserted;std::uint8_t Pad[7];};
struct Count_Node_ZC {std::uint8_t Pad[0x14];std::uint32_t Count;};
static_assert(offsetof(Task_Enabled_ZC,Enabled)==0xd0);
static_assert(offsetof(Task_Settings_ZC,Settings)==0x60);
static_assert(offsetof(Task_Data_ZC,Data)==0xf0);
static_assert(offsetof(Task_ZC,Reference)==0x30);
static_assert(offsetof(Task_ZC,Link)==0x40);
static_assert(offsetof(Task_ZC,Owner)==0x68);
static_assert(offsetof(Task_ZC,Type)==0x88);
static_assert(offsetof(Task_ZC,Data)==0xa0);
static_assert(offsetof(Task_Ring_Node_ZC,Next)==8);
static_assert(offsetof(Task_Ring_Node_ZC,Value)==0x18);
static_assert(offsetof(Task_Ring_ZC,Sentinel)==8);
static_assert(offsetof(Task_Mode_ZC,Mode)==0x34);
static_assert(offsetof(Task_Source_ZC,Mode)==0x28);
static_assert(offsetof(Task_Source_ZC,Tasks)==0x40);
static_assert(offsetof(Group_Adder_ZC,Listener)==0x28);
static_assert(offsetof(Group_Adder_ZC,Source)==0x38);
static_assert(offsetof(Group_Adder_ZC,Map)==0x40);
static_assert(offsetof(Group_Adder_ZC,Script)==0x80);
static_assert(offsetof(Group_Adder_ZC,Counts)==0xa0);
static_assert(offsetof(Addable_Object_ZC,Signals)==0x38);
static_assert(offsetof(Addable_Object_ZC,Flags)==0x3a0);
static_assert(offsetof(Addable_Object_ZC,Enabled)==0x3c8);
static_assert(offsetof(Task_Map_Node_ZC,Tasks)==0x18);
static_assert(offsetof(Task_Map_Value_ZC,Tasks)==8);
static_assert(offsetof(Map_Insert_ZC,Inserted)==8);
static_assert(offsetof(Count_Node_ZC,Count)==0x14);
// Signature from 1404d2e1c/2e38/2e5b/2fb7: RCX reference base
// at Task+0x30, retain slot 0 / release slot 1, return ignored.
void Task_Retain_ZC(Task_ZC* task) {if(task) Retain_ZC(&task->Reference);}
void Task_Release_ZC(Task_ZC* task) {if(task) Release_ZC(&task->Reference);}
}
namespace leaf {
bool Add_Object_To_Instantiated_Group_ZC(void* self,void* object) {
    if(!object) return false;
    auto* unit=static_cast<Addable_Object_ZC*>(object);
    if((unit->Flags&0xc2) || !unit->Enabled) return false;
    auto* group=static_cast<Group_Adder_ZC*>(self);
    Task_Map_Value_ZC value{object,{},0};Map_Insert_ZC inserted;
    // 1404d2cd6 loads the map pointer from group+0x40 (mov rcx,[rcx+0x40]);
    // passing group+0x40 itself made Find_Object_Position read group fields as buckets.
    Insert_Object_Tasks_Copy_QC(group->Map,&inserted,&value);
    bool good=false;
    if(inserted.Inserted) {
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),unit->Signals,group->Listener,16);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),unit->Signals,group->Listener,26);
        void* type=Resolve_Object_Type_BX(object);auto* ring=group->Source->Tasks;
        std::uint32_t id=static_cast<Saved_Type_ZC*>(type)->Id;Map_Insert_ZC counter;
        auto* counter_result=static_cast<Map_Insert_ZC*>(Insert_Integer_Value_QL(group->Counts,&counter,&id));
        ++static_cast<Count_Node_ZC*>(counter_result->Node)->Count;
        auto* sentinel=&ring->Sentinel;
        for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
            auto* task=node->Value?reinterpret_cast<Task_ZC*>(static_cast<std::uint8_t*>(node->Value)-offsetof(Task_ZC,Link)):nullptr;
            if(task->Owner || Has_Valid_Index_SA(task) || task->Type!=type || !task->Data || !task->Data->Data->Settings->Enabled) continue;
            Invalidate_Generation_SF(task);Task_Retain_ZC(task);
            auto* map_node=static_cast<Task_Map_Node_ZC*>(inserted.Node);auto& tasks=map_node->Tasks;
            if(tasks.Last==tasks.End) Insert_Reference_Reallocate_TA(&tasks,tasks.Last,reinterpret_cast<void* const*>(&task));
            else {*tasks.Last=task;Task_Retain_ZC(task);++tasks.Last;}
            Task_Release_ZC(task);
        }
        // Signature from call site 1404d2e76: RCX group, RDX object;
        // return ignored (no read of RAX or XMM0).
        Virtual_ZC<void(*)(void*,void*)>(self,23)(self,object);
        void* runtime=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 1404d2ea3: RCX runtime, EAX mode.
        auto mode=runtime?Virtual_ZC<std::int32_t(*)(void*)>(runtime,28)(runtime):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(group->Source->Mode->Mode==mode && group->Script) {
            auto* arguments=reinterpret_cast<Lua_Table_ZC*>(luascript::Alloc_Lua_Table());Retain_ZC(arguments);
            Push_Reference_ZC(arguments,Wrap_Game_Object_RP(object,group->Script,1));
            Finish_Event_ZC(group->Script,arguments,engine::lua::callback_names::On_Unit_Added);
        }
        good=inserted.Inserted!=0;
    }
    if(value.Tasks.First) {auto* end=value.Tasks.Last;for(auto** entry=value.Tasks.First;entry!=end;++entry) Task_Release_ZC(*entry);game_stl::Free_Storage(&value.Tasks);}
    return good;
}
REIMPL_REPLACE(0x1404d2c90,leaf::Add_Object_To_Instantiated_Group_ZC);
}

#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
namespace {
struct Formation_Object_ZC {std::uint8_t Pad[0x54];std::uint32_t Id;std::uint8_t PadB[0x34];float Angle;};
struct Formation_Owner_ZC {std::uint8_t Pad[0x28];Formation_Object_ZC* Object;};
struct Formation_Names_ZC {std::uint8_t Pad[0x720];game_stl::String* Names;std::int32_t Count;};
struct Formation_Type_ZC {std::uint8_t Pad[0x67];std::uint8_t Team;std::uint8_t PadB[0x8f0];void** Members;std::int32_t Count;std::uint8_t PadC[0x11fc];void* Fallback;std::uint8_t PadD[0x2dc];std::int32_t Row_Count;std::uint8_t PadE[0x10];Formation_Names_ZC* Behaviors;};
struct Formation_Point_ZC {float X,Y,Z;};
struct Formation_Output_ZC {std::uint8_t Pad[0x48];Formation_Type_ZC* Type;std::uint8_t PadB[0x28];game_stl::Vector<Formation_Point_ZC> Points;};
static_assert(offsetof(Formation_Object_ZC,Id)==0x54);
static_assert(offsetof(Formation_Object_ZC,Angle)==0x8c);
static_assert(offsetof(Formation_Owner_ZC,Object)==0x28);
static_assert(offsetof(Formation_Names_ZC,Names)==0x720);
static_assert(offsetof(Formation_Names_ZC,Count)==0x728);
static_assert(offsetof(Formation_Type_ZC,Team)==0x67);
static_assert(offsetof(Formation_Type_ZC,Members)==0x958);
static_assert(offsetof(Formation_Type_ZC,Count)==0x960);
static_assert(offsetof(Formation_Type_ZC,Fallback)==0x1b60);
static_assert(offsetof(Formation_Type_ZC,Row_Count)==0x1e44);
static_assert(offsetof(Formation_Type_ZC,Behaviors)==0x1e58);
static_assert(offsetof(Formation_Output_ZC,Type)==0x48);
static_assert(offsetof(Formation_Output_ZC,Points)==0x78);
}
namespace leaf {
void Generate_Rotated_Formation_ZC(void* self,void* output) {
    auto* owner=static_cast<Formation_Owner_ZC*>(self);auto* out=static_cast<Formation_Output_ZC*>(output);auto* type=out->Type;
    if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        void* object=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>(),owner->Object->Id);
        type=static_cast<Formation_Type_ZC*>(GameObject_Get_Effective_Type_OV(object));
    }
    if(!type || !type->Count) return;
    auto* first=static_cast<Formation_Type_ZC*>(type->Members[1]);void* model=first;
    if(!Get_Type_Model_YP(first,1,nullptr) && first->Fallback) model=first->Fallback;
    float dimensions[2]={0,0},bounds[8];
    if(!first->Team) {
        reimpl::original<void(*)(void*,float*,float*)>(0x14041b170)(model,dimensions,dimensions+1);
        if(!Generate_Spaced_Rows_TG(dimensions,type->Count,&out->Points,bounds)) return;
    } else {
        auto n=type->Count<type->Row_Count?type->Count:type->Row_Count;
        reimpl::original<void(*)(void*,float*,float*)>(0x14041b170)(model,dimensions,dimensions+1);
        bool container=false;auto* behaviors=type->Behaviors;
        if(behaviors && reinterpret_cast<std::uintptr_t>(behaviors)!=std::uintptr_t(-0x718)) {
            game_stl::String key;key.Pointer=static_cast<char*>(game_stl::Game_New(32));key.Size=29;key.Capacity=31;
            std::memcpy(key.Pointer,"LAND_TEAM_CONTAINER_LOCOMOTOR\000",30);
            if(behaviors->Names) for(std::int32_t i=0;i<behaviors->Count;++i) if(behaviors->Names[i].Size==29 && !std::memcmp(behaviors->Names[i].c_str(),key.Pointer,29)) {container=true;break;}
            game_stl::Tidy(&key);
        }
        float inner[8];
        if(container) {
            float spacing=::tiny::Get_Float_Field<0x16d4>(first)*20.0f;
            float radii[2];Get_Type_Dimensions_YX(model,radii,radii+1);
            Build_Formation_Grid_TK(radii,spacing,n,&out->Points,inner);
        } else if(!Generate_Spaced_Rows_TG(dimensions,n,&out->Points,inner)) return;
        dimensions[0]=inner[3]*3.0f;dimensions[1]=inner[4]*3.0f;
        if(!Generate_Spaced_Rows_TG(dimensions,(type->Count-1+n)/n,&out->Points,bounds)) return;
    }
    float angle=((3.1415927410125732f*2.0f)/360.0f)*owner->Object->Angle;
    bool large=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000;
    float sine=large?foundation::Sine(angle):angle;
    float cosine=large?foundation::Cosine(angle):1.0f;
    float zy=cosine*0.0f-sine*0.0f,zx=cosine*0.0f+sine*0.0f;
    float yy=cosine-sine*0.0f,yx=cosine*0.0f+sine,xy=cosine*0.0f-sine,xx=sine*0.0f+cosine;
    auto* points=out->Points.First;
    if(out->Points.Last-points) {std::uint32_t i=0;do {float x=points[i].X,y=points[i].Y,z=points[i].Z;
        points[i].Z=zy*y+zx*x+z;points[i].Y=yy*y+yx*x+z*0.0f;points[i].X=xy*y+xx*x+z*0.0f;
        ++i;
    } while(i<static_cast<std::uint64_t>(out->Points.Last-out->Points.First));}
}
REIMPL_REPLACE(0x140643130,leaf::Generate_Rotated_Formation_ZC);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
namespace {
struct Ability_Tooltip_ZC {std::uint8_t Pad[8];std::uint8_t Container[0x558];DynamicVectorClass<void*> Widgets;std::uint8_t PadB[0x29];std::uint8_t Alternate;std::uint8_t PadC[2];std::uint32_t Ability;};
static_assert(offsetof(Ability_Tooltip_ZC,Container)==8);
static_assert(offsetof(Ability_Tooltip_ZC,Widgets)==0x560);
static_assert(offsetof(Ability_Tooltip_ZC,Alternate)==0x5a1);
static_assert(offsetof(Ability_Tooltip_ZC,Ability)==0x5a4);
void Move_Text_ZC(game_stl::String* destination,void* source) {
    auto* text=static_cast<game_stl::String*>(source);
    if(destination!=text) {game_stl::Tidy(destination);*destination=*text;game_stl::Construct_Empty(text);}
}
void* Tooltip_Widget_ZC(std::int32_t index) {return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));}
std::int32_t Tooltip_Integer_ZC(float value) {return _mm_cvtt_ss2si(_mm_set_ss(value));}
void Tooltip_Append_ZC(DynamicVectorClass<void*>& widgets,void* value) {
    auto capacity=static_cast<std::int32_t>(widgets.VectorMax);
    if(widgets.ActiveCount>=capacity) leaf::Resize_Pointer_Vector_BV(&widgets,capacity+(capacity/10<10?10:capacity/10),0,1);
    widgets.Vector[widgets.ActiveCount++]=value;
}
void Tooltip_Image_ZC(void* widget,const char* image,float scale) {
    // Signatures from call sites 1402f43fb/44df/4650: RCX widget,
    // RDX image, R8D zero; R9 only holds the vtable scratch pointer.
    Virtual_ZC<void(*)(void*,const char*,std::uint32_t)>(widget,20)(widget,image,0);
    // Signature from call sites 1402f4410/44f4/4665: RCX widget,
    // XMM1 scale; RDX is only vtable scratch, no integer argument.
    Virtual_ZC<void(*)(void*,float)>(widget,8)(widget,scale);
}
void Tooltip_Slot_ZC(void* widget,std::int32_t value,std::int32_t index) {leaf::Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(value)),index);}
}
namespace leaf {
void Build_Ability_Tooltip_ZC(void* self,std::uint32_t ability,void* object,std::int32_t index,std::uint8_t alternate) {
    auto* panel=static_cast<Ability_Tooltip_ZC*>(self);panel->Ability=ability;
    game_stl::WString wide_name,wide_description;wide_name.Size=wide_description.Size=0;wide_name.Capacity=wide_description.Capacity=7;wide_name.Buffer[0]=wide_description.Buffer[0]=0;
    game_stl::String name,description,temporary;game_stl::Construct_Empty(&name);game_stl::Construct_Empty(&description);
    void* table=engine::ability::Table_As<void>();
    Move_Text_ZC(&name,object?Get_Object_Ability_Tooltip_Name_UK(table,&temporary,index,object):Get_Ability_Tooltip_Name_UK(table,&temporary,ability));game_stl::Tidy(&temporary);
    Move_Text_ZC(&description,object?Get_Ability_Tooltip_Key_UH(table,&temporary,index,object):Make_Ability_Description_Key_UJ(table,&temporary,ability));game_stl::Tidy(&temporary);
    if(name.Size) {
        Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&name,&wide_name,1);
        Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&description,&wide_description,1);
        if(!alternate) Create_Wrapped_Text_YY(self,Tooltip_Widget_ZC(0x1e0),&wide_name,panel->Container,nullptr,1,0,0,0,0);
        else {
            panel->Alternate=1;game_stl::String art;game_stl::Construct_Empty(&art);
            Move_Text_ZC(&art,object?static_cast<void*>(Construct_Behavior_Name_BX(table,reinterpret_cast<std::string*>(&temporary),index,object)):Copy_Entry_String_Or_Empty(table,&temporary,ability));game_stl::Tidy(&temporary);
            const char* image=art.c_str();void* main_widget=Tooltip_Widget_ZC(0x1e5);
            auto size=+[](void* object)->const float* { return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(object)); };
            auto position=+[](void* object)->const float* { return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(object)); };
            auto half=Tooltip_Integer_ZC(*size(main_widget)/2.0f);
            void* clone=Clone_Component_YP(Tooltip_Widget_ZC(0x1ea),0,nullptr,nullptr);
            Tooltip_Image_ZC(clone,"e_topbar2.tga",1.0f);
            Tooltip_Slot_ZC(clone,half-Tooltip_Integer_ZC(*position(Tooltip_Widget_ZC(0x1e5))),1);Tooltip_Slot_ZC(clone,0,3);Tooltip_Append_ZC(panel->Widgets,clone);
            std::int32_t x;
            if(image) {
                x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
                clone=Clone_Component_YP(Tooltip_Widget_ZC(0x1ea),0,nullptr,nullptr);Tooltip_Image_ZC(clone,image,1.25f);
                Tooltip_Slot_ZC(clone,x-Tooltip_Integer_ZC(*position(Tooltip_Widget_ZC(0x1e5))),1);Tooltip_Slot_ZC(clone,0,3);Tooltip_Append_ZC(panel->Widgets,clone);
                Tooltip_Slot_ZC(clone,*engine::config::Game_Constants_Field<std::int32_t,0x13ac>(),2);Tooltip_Slot_ZC(clone,1,3);
                x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
            } else x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
            auto height=Tooltip_Integer_ZC(*size(Tooltip_Widget_ZC(0x1e6)))+8;
            Create_Wrapped_Text_YY(self,Tooltip_Widget_ZC(0x1e6),&wide_name,&panel->Widgets,nullptr,1,x,0,1,height);
            if(image) {
                size(main_widget);position(main_widget);
                clone=Clone_Component_YP(Tooltip_Widget_ZC(0x1ea),0,reinterpret_cast<void*>(1),nullptr);
                Tooltip_Image_ZC(clone,"e_line.tga",1.0f);
                Tooltip_Slot_ZC(clone,half-Tooltip_Integer_ZC(*position(Tooltip_Widget_ZC(0x1e5))),1);Tooltip_Slot_ZC(clone,0,3);Tooltip_Append_ZC(panel->Widgets,clone);
            }
            Create_Wrapped_Text_YY(self,Tooltip_Widget_ZC(0x1e7),&wide_description,&panel->Widgets,nullptr,1,0,0,0,0);Layout_Panel_Rows_YW(self,0);game_stl::Tidy(&art);
        }
    }
    game_stl::Tidy(&description);game_stl::Tidy(&name);game_stl::Tidy(&wide_description);game_stl::Tidy(&wide_name);
}
REIMPL_REPLACE(0x1402f3e20,leaf::Build_Ability_Tooltip_ZC);
}
