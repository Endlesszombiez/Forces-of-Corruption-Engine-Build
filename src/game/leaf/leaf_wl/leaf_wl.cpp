#include "game/ai/task_force.hpp"
#include "game/players/control_source_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/video/playback.hpp"
#include "game/video/hud_hint.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/foundation/campaign_record.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ai/template_manager.hpp"
#include <memory>
#include "game/config/modal.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include <windows.h>
#include "game/simulation/random_state.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/xml/document.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/config/damage.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/config/multiplayer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/model_access.hpp"
#include "game/xml/document.hpp"
// Recovered leaf_wl routines. Layouts below follow the original field accesses.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/core/debug.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/singletons.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
namespace {
// Mouse database constructor 0x140607720: two strings, source and mode.
struct Mouse_Database_WL {
    game_stl::String Name;
    std::uint32_t Count;
    std::uint32_t Padding;
    game_stl::String Description;
    void* Source;
    std::uint32_t Mode;
};
static_assert(offsetof(Mouse_Database_WL,Name)==0);
static_assert(offsetof(Mouse_Database_WL,Count)==0x20);
static_assert(offsetof(Mouse_Database_WL,Description)==0x28);
static_assert(offsetof(Mouse_Database_WL,Source)==0x48);
static_assert(offsetof(Mouse_Database_WL,Mode)==0x50);
// Model instance, 0x140266040: rendering receiver +0x48, cached RGB +0x58.
struct Model_Color_WL { std::uint8_t Padding[0x48]; void* Renderer; std::uint8_t Gap[8]; float Color[3]; };
static_assert(offsetof(Model_Color_WL,Renderer)==0x48);
static_assert(offsetof(Model_Color_WL,Color)==0x58);
struct Type_Link_WL { void* Identity; Type_Link_WL* Parent; };
static_assert(offsetof(Type_Link_WL,Parent)==8);
// Preview receiver's owner; accesses in 0x140626390.
struct Preview_Object_WL { std::uint8_t Padding[0x78]; float Position[3]; std::uint8_t Gap[0x24]; void* Movement; };
static_assert(offsetof(Preview_Object_WL,Position)==0x78);
static_assert(offsetof(Preview_Object_WL,Movement)==0xa8);
struct Preview_Path_WL { std::uint8_t Padding[0x18]; std::uint8_t Route[1]; };
static_assert(offsetof(Preview_Path_WL,Route)==0x18);
}
namespace leaf {
std::uintptr_t Destroy_Serviced_AI_System_WL(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    engine::ai::Install_Serviced_Table(self);
    return Destroy_AI_Diagnostics_WG(self,pass_rdx,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x14064c290,leaf::Destroy_Serviced_AI_System_WL);
bool Average_Enemy_Default_Token_WL(void* self,void* source,double* output) {
    return Average_Enemy_Entries_VZ(self,source,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43cd8>());
}
REIMPL_REPLACE(0x140666de0,leaf::Average_Enemy_Default_Token_WL);
std::uint32_t Evaluate_Alternate_Request_Ratio_WL(void* self,void* request,double* output) {
    return Evaluate_Request_Ratio_WG(self,request,output,1);
}
REIMPL_REPLACE(0x14072de40,leaf::Evaluate_Alternate_Request_Ratio_WL);
void* Create_Produce_Object_WL(std::int32_t identifier) {return engine::lua::New_Produce_Command(identifier);}
REIMPL_REPLACE(0x1406967c0,leaf::Create_Produce_Object_WL);
void* Create_AI_Template_WL(const void* name,void* cursor) {
 if(!cursor)return nullptr;
 void* storage=game_stl::Game_New(0x1e8);
 try{Construct_Composite_MD(storage,name);}catch(...){game_stl::Game_Delete(storage,0x1e8);throw;}
 std::unique_ptr<void,void(*)(void*)> pending(storage,[](void* p){engine::ai::Release_Template_Record(nullptr,p);});
 if(Parse_AI_Template_Fields_UX(storage,cursor))return pending.release();
 return nullptr;
}
REIMPL_REPLACE(0x140670e10,leaf::Create_AI_Template_WL);
void Set_Model_Color_WL(void* self,const float* color,std::uint8_t force) {
    auto* model=static_cast<Model_Color_WL*>(self);
    // UCOMISS/JNE treats an unordered comparison as equal.
    auto unequal=[](float a,float b){return !std::isnan(a)&&!std::isnan(b)&&a!=b;};
    if(!unequal(color[0],model->Color[0])&&!unequal(color[1],model->Color[1])&&!unequal(color[2],model->Color[2])&&!force) return;
    model->Color[0]=color[0];
    std::memcpy(&model->Color[1],&color[1],4);
    std::memcpy(&model->Color[2],&color[2],4);
    void* renderer=model->Renderer;
    if(!renderer) return;
    // signature from call site 0x140266093: rcx receiver, rdx color and r8b force remain entry values.
    using Get_Type=Type_Link_WL*(*)(void*,const float*,std::uint8_t);
    auto* type=(*static_cast<Get_Type**>(renderer))[4](renderer,color,force);
    while(type) {
        if(type==engine::graphics::Hierarchy_Type<Type_Link_WL>()) { Colorize_Child_Materials_WE(renderer,color); return; }
        type=type->Parent;
    }
}
REIMPL_REPLACE(0x140266040,leaf::Set_Model_Color_WL);
void Reattach_Movement_Preview_WL(void* self,void* object,std::uint8_t restore) {
    auto* behavior=static_cast<BehaviorClass*>(self);
    behavior->BehaviorClass::Reattach_To_Object(static_cast<GameObjectClass*>(object));
    if(!restore) return;
    auto* owner=reinterpret_cast<Preview_Object_WL*>(behavior->Owner);
    // signature from call site 0x1406263b8: rcx self, rdx owner position; slot 95.
    using Set_Position=void(*)(void*,const float*);
    (*static_cast<Set_Position**>(self))[95](self,owner->Position);
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x1406263c8: only rcx manager is defined; slot 71.
    using Get_Preview=void*(*)(void*);
    void* preview=(*static_cast<Get_Preview**>(manager))[71](manager);
    if(!preview) return;
    owner=reinterpret_cast<Preview_Object_WL*>(behavior->Owner);
    auto* path=owner->Movement?static_cast<Preview_Path_WL*>(collision::Collision_Last_Ticket(owner->Movement)):nullptr;
    owner=reinterpret_cast<Preview_Object_WL*>(behavior->Owner);
    if(path) Create_Predicted_Path_WE(preview,owner,path->Route);
    else Update_Object_Movement_Mask_US(preview,owner,1);
}
REIMPL_REPLACE(0x140626390,leaf::Reattach_Movement_Preview_WL);
}

namespace {
// Effective type and object flags read by the recursive threat predicate.
struct Threat_Object_WL { std::uint8_t Pad[0x324]; std::int32_t Variant; std::uint8_t Gap[0x20]; std::int8_t Group; };
static_assert(offsetof(Threat_Object_WL,Variant)==0x324);
static_assert(offsetof(Threat_Object_WL,Group)==0x348);
struct Threat_Type_WL { std::uint8_t Pad[0xc48]; std::int32_t Variant_Count; };
static_assert(offsetof(Threat_Type_WL,Variant_Count)==0xc48);
struct Threat_Variant_WL { std::uint8_t Pad[0x1fe8]; std::int32_t Category; };
static_assert(offsetof(Threat_Variant_WL,Category)==0x1fe8);
}
namespace leaf {
bool Object_Has_Threat_Threshold_WL(void* self,void* object) {
    auto* obj=static_cast<Threat_Object_WL*>(object);
    if(obj->Group!=-1) {
        // signature from call site 0x1402f997e: rcx object and edx interface 22; slot 2.
        using Get_Interface=void*(*)(void*,std::uint32_t);
        void* group=(*static_cast<Get_Interface**>(object))[2](object,22);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(group);++i)
            if(Object_Has_Threat_Threshold_WL(self,collision::Interface_Member_At(group,i))) return true;
    }
    auto* type=static_cast<Threat_Type_WL*>(GameObject_Get_Effective_Type_OV(object));
    auto category_matches=[&](std::int32_t category) {
        return type->Variant_Count>0 && static_cast<Threat_Variant_WL*>(Entry_Value_At_Or_Null(type,obj->Variant))->Category==category;
    };
    const auto below_threshold=[&](std::uint32_t category) { const float setting=Category_Setting_Float_QK(static_cast<void*>(&engine::graphics::Weather_System()),category,object);return *engine::config::Game_Constants_Field<float,0x13bc>()>setting; };
    if(category_matches(4) && below_threshold(4)) return true;
    if(category_matches(6) && below_threshold(6)) return true;
    if(Is_Unit_Ability_Enabled_VU(object,11,1) && below_threshold(4)) return true;
    if(category_matches(7) && below_threshold(7)) return true;
    const float setting=Type_Setting_Float_QK(static_cast<void*>(&engine::graphics::Weather_System()),0,object);
    return *engine::config::Game_Constants_Field<float,0x13c0>()>setting;
}
REIMPL_REPLACE(0x1402f9950,leaf::Object_Has_Threat_Threshold_WL);
void Parse_Game_Constants_WL(void* self,void* cursor) {
    if(!cursor) return;
    for(;;) {
        game_stl::String name{},value{};
        name.Capacity=value.Capacity=15;
        struct Strings_Guard {game_stl::String &Name,&Value;~Strings_Guard(){game_stl::Tidy(&Value);game_stl::Tidy(&Name);}} cleanup{name,value};
        std::string node_name,node_value;
        Xml_Cursor_Get_Name(cursor,&node_name);
        Xml_Cursor_Get_Text(cursor,&node_value);
        Assign_String_TA(&name,node_name.data(),node_name.size());
        Assign_String_TA(&value,node_value.data(),node_value.size());
        if(value.Size) {
            if(value.Size==3 && std::memcmp(value.c_str(),"TBD",3)==0) {
                Debug_Printf("Warning: GameConstantsClass::Parse_Database_Entry() - key %s value is TBD. ",name.c_str());
                value.Size=0;
                (value.Capacity>=16?value.Pointer:value.Buffer)[0]=0;
            } else if(engine::config::Apply_Damage_Property(self,name,value)) {
                // Owned damage/armor storage mirrors the legacy member ABI.
            } else if(engine::config::Apply_Modal_Property(self,name,value)) {
                // Owned camera FX policy mirrors its recovered GameConstants member.
            } else if(engine::config::Apply_Production_Property(self,name,value)) {
                // Owned production policy mirrors the recovered member ABI.
            } else if(engine::config::Apply_Perception_Property(self,name,value)) {
                // Native setting mirrors its GameConstants member for remaining consumers.
            } else if(const auto mp=engine::config::Apply_Multiplayer_Property(self,name,value);mp!=engine::config::Multiplayer_Property::Unknown) {
                if(mp==engine::config::Multiplayer_Property::Invalid)
                    Debug_Printf("GameConstants: invalid multiplayer value %s for %s\n",value.c_str(),name.c_str());
            } else if(engine::text::Apply_Startup_Font_Property(self,name,value)) {
                // Owned font properties publish both native configuration and member storage.
            } else if(static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a33c90,0x40,615>(static_cast<void*>(foundation::Property_Indexes()),reinterpret_cast<std::uint64_t>(&name),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false))==0) {
                Debug_Printf("Warning: GameConstantsClass::Parse_Database_Entry() - Unprocessed entry '%s'. ",name.c_str());
            }
        }
        if(engine_xml::Has_Children(cursor)) {
            const auto status=static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor));
            if(status>=0 && status!=1) {
                auto& depth=engine::config::Game_Constants_Parse_Depth();
                ++depth;
                struct Child_Guard {void* Cursor;std::int32_t& Depth;~Child_Guard(){Xml_Cursor_Exit_To_Parent_KS_Entry(Cursor);--Depth;}} child{cursor,depth};
                Parse_Game_Constants_WL(self,cursor);
            }
        }
        if(engine::config::Game_Constants_Parse_Depth()<=0) { return; }
        const auto status=Xml_Cursor_Next_Sibling(cursor);
        if(status!=0) return;
    }
}
REIMPL_REPLACE(0x1402c8790,leaf::Parse_Game_Constants_WL);
}

namespace {
// Spatial query constructed by 0x140440be0 (highest write +0xa8).
struct alignas(8) Spatial_Query_WL {
    std::uint8_t Prefix[0x20]; std::int32_t State; float Position[3];
    std::uint8_t Gap30[0x18]; float Radius; std::uint8_t Gap4c[0x12];
    std::uint8_t Preview; std::uint8_t Alternate; std::uint8_t Gap60[0x48]; std::int32_t Mask;
};
static_assert(offsetof(Spatial_Query_WL,State)==0x20);
static_assert(offsetof(Spatial_Query_WL,Position)==0x24);
static_assert(offsetof(Spatial_Query_WL,Radius)==0x48);
static_assert(offsetof(Spatial_Query_WL,Preview)==0x5e);
static_assert(offsetof(Spatial_Query_WL,Alternate)==0x5f);
static_assert(offsetof(Spatial_Query_WL,Mask)==0xa8);
static_assert(sizeof(Spatial_Query_WL)==0xb0);
struct Spatial_Type_WL { std::uint8_t Pad[0x1688]; std::int32_t Mask; };
static_assert(offsetof(Spatial_Type_WL,Mask)==0x1688);
struct Spatial_Owner_WL { std::uint8_t Pad[0x298]; Spatial_Type_WL* Type; };
static_assert(offsetof(Spatial_Owner_WL,Type)==0x298);
// TaskForceClass, verified by all three original vtables written in 0x1405f9440.
struct Task_Force_WL {
    std::uint8_t Lua_Base[0x28]; std::uint8_t Listener[0x10];
    std::uint8_t Diagnostics[0x28]; std::uint8_t References60[0x18]; std::uint8_t References78[0x18];
    game_stl::Vector<std::int32_t> Indices; std::uint8_t Hash[0x40]; void* Reference;
    std::uint8_t Gapf0[0x18]; game_stl::Vector<std::int32_t> Other_Indices;
};
static_assert(offsetof(Task_Force_WL,Listener)==0x28);
static_assert(offsetof(Task_Force_WL,Diagnostics)==0x38);
static_assert(offsetof(Task_Force_WL,References60)==0x60);
static_assert(offsetof(Task_Force_WL,References78)==0x78);
static_assert(offsetof(Task_Force_WL,Indices)==0x90);
static_assert(offsetof(Task_Force_WL,Hash)==0xa8);
static_assert(offsetof(Task_Force_WL,Reference)==0xe8);
static_assert(offsetof(Task_Force_WL,Other_Indices)==0x108);
}
namespace leaf {
std::uint32_t Garrison_Exit_Is_Unblocked_WL(void* self,void* object) {
    if(!object) return 0;
    float desired[3],origin[4];
    Get_Garrison_Exit_Position_PW(self,object,desired,origin);
    Spatial_Query_WL query;
    Construct_Spatial_State_KL(&query,object);
    query.Position[0]=desired[0];query.Position[1]=desired[1];query.Position[2]=desired[2];query.State=1;
    query.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),object);
    query.Preview=1;query.Mask=static_cast<Spatial_Owner_WL*>(object)->Type->Mask;query.Alternate=1;
    Reset_Movement_Previews_UT(&query);
    float result[4];Find_Ring_Position_NR(Get_Singleton_Token_TY(),&query,result);
    const bool same=result[0]==desired[0]&&result[1]==desired[1]&&result[2]==desired[2];
    Destroy_Path_Storage_UP(&query);
    return same?1u:0u;
}
REIMPL_REPLACE(0x1404445a0,leaf::Garrison_Exit_Is_Unblocked_WL);
void* Destroy_Task_Force_Contents_WL(void* self) {
    auto* task=static_cast<Task_Force_WL*>(self);
    engine::ai::Install_Task_Force_Tables(self);
    if(task->Other_Indices.First)game_stl::Free_Storage(&task->Other_Indices);
    if(task->Reference) {
        // signature from call site 0x1405f94e1: rcx member only, release slot 1.
        using Release=void(*)(void*);
        (*static_cast<Release**>(task->Reference))[1](task->Reference);
    }
    statics::Destroy_Hash_Map_Trivial<0x20>(task->Hash);
    if(task->Indices.First)game_stl::Free_Storage(&task->Indices);
    Tidy_Reference_Vector_MC(task->References78);
    Tidy_Reference_Vector_MC(task->References60);
    Destroy_AI_Diagnostics_WG(task->Diagnostics,0,0,0);
    engine::ai::Install_Task_Force_Listener_Base(task->Listener);
    reinterpret_cast<MultiLinkedListMember*>(task->Listener)->Unlink_All();
    return Destroy_Lua_User_Var_LT(self);
}
void* Destroy_Task_Force_WL(void* self){return engine::ai::Destroy_Task_Force(self);}
REIMPL_REPLACE(0x1405f9440,leaf::Destroy_Task_Force_WL);
}

namespace {
// Unit shading flags read by 0x1402a7190.
struct Shadow_Type_WL { std::uint8_t Pad[0x3b]; std::uint8_t Cast; std::uint8_t Receive; };
static_assert(offsetof(Shadow_Type_WL,Cast)==0x3b);
static_assert(offsetof(Shadow_Type_WL,Receive)==0x3c);
struct Shadow_Object_WL {
    std::uint8_t Pad[0x298]; Shadow_Type_WL* Type; std::uint8_t Gap[0x9e];
    std::int8_t Flag33e; std::uint8_t Gap33f[7]; std::int8_t Flag346; std::uint8_t Gap347[15];
    std::int8_t Flag356; std::uint8_t Gap357[0x48]; std::uint8_t Enabled; std::uint8_t Flags; std::uint8_t Flags2;
};
static_assert(offsetof(Shadow_Object_WL,Type)==0x298);
static_assert(offsetof(Shadow_Object_WL,Flag33e)==0x33e);
static_assert(offsetof(Shadow_Object_WL,Flag346)==0x346);
static_assert(offsetof(Shadow_Object_WL,Flag356)==0x356);
static_assert(offsetof(Shadow_Object_WL,Enabled)==0x39f);
static_assert(offsetof(Shadow_Object_WL,Flags)==0x3a0);
static_assert(offsetof(Shadow_Object_WL,Flags2)==0x3a1);
struct Shadow_Link_WL { Shadow_Link_WL* Prev; Shadow_Link_WL* Next; void* Chain; void* Object_Member; };
static_assert(offsetof(Shadow_Link_WL,Next)==8);
static_assert(offsetof(Shadow_Link_WL,Object_Member)==0x18);
struct Shadow_System_WL { std::uint8_t Pad[0x40]; Shadow_Link_WL Sentinel; std::uint8_t Gap[0x5de]; std::uint8_t Disabled; };
static_assert(offsetof(Shadow_System_WL,Sentinel)==0x40);
static_assert(offsetof(Shadow_System_WL,Disabled)==0x63e);
struct Graphics_Detail_WL { std::uint8_t Pad[0x20]; float Shadow_Fraction; std::uint8_t Tail[12]; };
static_assert(offsetof(Graphics_Detail_WL,Shadow_Fraction)==0x20);
static_assert(sizeof(Graphics_Detail_WL)==0x30);
Shadow_Object_WL* Shadow_Object_From_Link_WL(Shadow_Link_WL* node) {
    return node->Object_Member?reinterpret_cast<Shadow_Object_WL*>(static_cast<std::uint8_t*>(node->Object_Member)-0x18):nullptr;
}
// Tractor beam ability 0x140710710 uses the +0x100 ability map and +0xf0 locomotion.
struct Tractor_Locomotion_WL { std::uint8_t Pad[0x132]; std::uint8_t Active; };
static_assert(offsetof(Tractor_Locomotion_WL,Active)==0x132);
struct Tractor_Object_WL { std::uint8_t Pad[0xf0]; Tractor_Locomotion_WL* Locomotion; std::uint8_t Gap[8]; void* Abilities; };
static_assert(offsetof(Tractor_Object_WL,Locomotion)==0xf0);
static_assert(offsetof(Tractor_Object_WL,Abilities)==0x100);
struct Tractor_Command_WL { std::uint8_t Pad[0x1a0]; void* Audio; };
static_assert(offsetof(Tractor_Command_WL,Audio)==0x1a0);
struct Tractor_Behavior_WL { std::uint8_t Pad[0x18]; game_stl::String Name; };
static_assert(offsetof(Tractor_Behavior_WL,Name)==0x18);
struct Tractor_List_WL { void** First; std::uint64_t Count; };
static_assert(offsetof(Tractor_List_WL,Count)==8);
struct Tractor_Entry_WL { std::uint8_t Pad[0x10]; std::uint32_t Id; };
static_assert(offsetof(Tractor_Entry_WL,Id)==0x10);
struct Object_Registry_Owner_WL { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Object_Registry_Owner_WL,Registry)==0x18);
}
namespace leaf {
void Update_Shadow_Selection_WL(void* self) {
    auto* system=static_cast<Shadow_System_WL*>(self);
    if(!system->Disabled && !*engine::modes::Manager_Field<std::uint8_t,0xb0>()) {
        Graphics_Detail_WL scratch;
        const float fraction=static_cast<Graphics_Detail_WL*>(Get_Current_Graphics_Detail_VR(&scratch))->Shadow_Fraction;
        if(fraction!=*engine::graphics::Mesh_Level_Scale()) {
            *engine::graphics::Mesh_Level_Scale()=fraction<0.0f?0.0f:(1.0f<fraction?1.0f:fraction);
            for(auto* node=system->Sentinel.Next;node!=&system->Sentinel;node=node->Next) {
                auto* object=Shadow_Object_From_Link_WL(node);
                if(!object || (object->Flags&2)) continue;
                bool enable=object->Flag346!=-1 || (object->Flags2&8) || !object->Type->Cast || !object->Type->Receive || object->Flag33e!=-1 || object->Flag356!=-1;
                if(!enable) {
                    auto* state=foundation::Free_Random_State_Field<std::uint32_t>();
                    *state=*state*0x41c64e6du+0xbdfu;
                    const float random=(static_cast<float>((*state>>10)&0x7fff)/32767.0f)*1.0f+0.0f;
                    enable=fraction>random;
                }
                if(enable) { if(!object->Enabled)Mark_Attachment_For_Update_SA(object); }
                else if(object->Enabled)Disable_And_Remove_Model_RZ(object);
            }
        }
    }
    for(auto* node=system->Sentinel.Next;node!=&system->Sentinel;node=node->Next) {
        auto* object=Shadow_Object_From_Link_WL(node);
        if(object && !(object->Flags&2))Update_Unit_Shadow_VX(object);
    }
}
REIMPL_REPLACE(0x1402a7190,leaf::Update_Shadow_Selection_WL);
void Update_Tractor_Beam_Command_WL(void* self,void* source) {
    auto* object=static_cast<Tractor_Object_WL*>(source);
    if(!object || !object->Abilities)return;
    auto* command=static_cast<Tractor_Command_WL*>(Scan_Records_From_Index_Entry(source,30));
    if(!command)return;
    Tractor_Object_WL* target=nullptr;
    if(object->Abilities) {
        auto* list=static_cast<Tractor_List_WL*>(Find_Crc_Keyed_Entry(object->Abilities,*reinterpret_cast<const std::string*>(&static_cast<Tractor_Behavior_WL*>(self)->Name)));
        if(list->Count) {
            auto* entry=static_cast<Tractor_Entry_WL*>(*list->First);
            target=static_cast<Tractor_Object_WL*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Object_Registry_Owner_WL*,0x38>())->Registry,entry->Id));
        }
    }
    if(Is_Unit_Ability_Enabled_VU(source,30,1) && Can_Perform_Object_Action_VN(source,30,0,1) && (!target->Locomotion || !::leaf::Ratio_104_Below_Limit_Entry(target->Locomotion))) {
        if(command->Audio) {
            Set_Object_Loop_Audio_BU(source,1,command->Audio);
            Set_Object_Loop_Audio_BU(target,1,command->Audio);
        }
        if(Check_Target_With_Script_Override(self,source,target,nullptr) && !Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr) && target->Locomotion) {
            target->Locomotion->Active=1;
            Update_Tractor_Beam_TU(self,source,target);
            return;
        }
    }
    // signature from call site 0x14071085d: rcx self, rdx source, r8 target; slot 31.
    using Update=void(*)(void*,void*,void*);
    (*static_cast<Update**>(self))[31](self,source,target);
}
REIMPL_REPLACE(0x140710710,leaf::Update_Tractor_Beam_Command_WL);
}

namespace {
struct Lua_Arguments_WL { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Lua_Arguments_WL,First)==0x10);
static_assert(offsetof(Lua_Arguments_WL,Last)==0x18);
struct Radar_Lua_Value_WL { std::uint8_t Pad[0x10]; game_stl::String Text; std::uint8_t Gap[0x30]; void* Object; };
static_assert(offsetof(Radar_Lua_Value_WL,Text)==0x10);
static_assert(offsetof(Radar_Lua_Value_WL,Object)==0x60);
struct Radar_Object_WL { std::uint8_t Pad[0x335]; std::int8_t Planet; };
static_assert(offsetof(Radar_Object_WL,Planet)==0x335);
// Detachment path in 0x1404f4690: pointer list +0xd8 of owner's +0xb8.
struct Attachment_List_WL { std::uint8_t Header[8]; void** First; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Attachment_List_WL,First)==8);
static_assert(offsetof(Attachment_List_WL,Count)==0x10);
struct Attachment_State_WL { std::uint8_t Pad[0xd8]; Attachment_List_WL Children; };
static_assert(offsetof(Attachment_State_WL,Children)==0xd8);
struct Attachment_Source_WL { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Gap[0x34]; Attachment_State_WL* State; };
static_assert(offsetof(Attachment_Source_WL,Position)==0x78);
static_assert(offsetof(Attachment_Source_WL,State)==0xb8);
struct Attachment_Target_State_WL { std::uint8_t Pad[0x40]; void* Source; };
static_assert(offsetof(Attachment_Target_State_WL,Source)==0x40);
struct Attachment_Target_WL { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x18]; std::uint8_t Gap[0x78]; Attachment_Target_State_WL* State; };
static_assert(offsetof(Attachment_Target_WL,Signal)==0x38);
static_assert(offsetof(Attachment_Target_WL,State)==0xc8);
struct Attachment_Interface_WL { std::uint8_t Pad[0x18]; std::uint8_t Signal[1]; };
static_assert(offsetof(Attachment_Interface_WL,Signal)==0x18);
}
namespace leaf {
std::uint32_t Remove_Radar_Blip_WL(void*,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_WL*>(arguments);
    auto* first=args->First;
    const auto count=(reinterpret_cast<std::intptr_t>(args->Last)-reinterpret_cast<std::intptr_t>(first))>>3;
    if(count!=1) { Script_Error_VR(script,reimpl::at<char>(0x1408bb890),count);return 0; }
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t mode;
    if(manager) {
        // signature from call site 0x1406a8c12: rcx manager, mode getter slot 28.
        using Mode=std::int32_t(*)(void*);mode=(*static_cast<Mode**>(manager))[28](manager);
        first=args->First;
    } else mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* value=static_cast<Radar_Lua_Value_WL*>(*first);
    const auto identity=mode==0?0x140a43b18ull:0x140a157d0ull;
    bool valid=false;
    if(value) {
        // signature from call sites 0x1406a8c32 / 0x1406a8cf6: rcx value, type slot 4.
        using Type=Type_Link_WL*(*)(void*);
        for(auto* type=(*reinterpret_cast<Type**>(value))[4](value);type;type=type->Parent)
            if(engine::lua::Type_Matches(type,identity)) {valid=true;break;}
    }
    if(!valid) {Script_Error_VR(script,reimpl::at<char>(mode==0?0x1408bb760:0x1408bb8e0));return 0;}
    // signature from call sites 0x1406a8c61 / 0x1406a8d3a: rcx value only, AddRef slot 0.
    using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(value))[0](value);
    if(mode==0) {
        if(::engine::lua::Wrapped_Object_Value<void*>(value) && static_cast<Radar_Object_WL*>(::engine::lua::Wrapped_Object_Value<void*>(value))->Planet!=-1)
            Set_Matching_Component_Fade_OQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),::engine::lua::Wrapped_Object_Value<void*>(value),0,-1.0f);
        else Script_Error_VR(script,reimpl::at<char>(0x1408bb760));
    } else {
        const auto key=crc32_bytes_Entry(value->Text.c_str(),static_cast<std::uint32_t>(value->Text.Size),0);
        reimpl::original<bool(*)(void*,std::int32_t)>(0x1402ff240)(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(key));
    }
    // signature from call sites 0x1406a8cac / 0x1406a8cd6 / 0x1406a8d69: rcx value, Release slot 1.
    (*reinterpret_cast<Ref**>(value))[1](value);
    return 0;
}
REIMPL_REPLACE(0x1406a8bb0,leaf::Remove_Radar_Blip_WL);
void Detach_Unit_Effect_WL(void* self,void* target,void* source) {
    Detach_Unit_Effects_In_Radius_WA(self,target,source);
    auto* from=static_cast<Attachment_Source_WL*>(source);
    auto* to=static_cast<Attachment_Target_WL*>(target);
    auto& children=from->State->Children;
    if(children.First && children.Count>0) {
        for(std::int32_t i=0;i<children.Count;++i)
            if(children.First[i]==target) {Erase_Pointer_Vector_BP(&children,i);break;}
    }
    // signature from call site 0x1404f4711: rcx source, edx interface 3, slot 2.
    using Interface=Attachment_Interface_WL*(*)(void*,std::uint32_t);
    auto* iface=(*static_cast<Interface**>(source))[2](source,3);
    void* sender=iface?iface->Signal:nullptr;
    void* receiver=target?to->Signal:nullptr;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),receiver,sender,40);
    to->State->Source=nullptr;
    gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(target),nullptr);
    float position[3]={from->Position[0],from->Position[1],from->Position[2]};
    Set_Position_Refresh(static_cast<GameObjectClass*>(target),position,0);
}
REIMPL_REPLACE(0x1404f4690,leaf::Detach_Unit_Effect_WL);
}

namespace {
struct Movie_Draw_WL { std::uint8_t Pad[0x78]; void* Movie; };
static_assert(offsetof(Movie_Draw_WL,Movie)==0x78);
struct Movie_Origin_WL { std::uint8_t Pad[0x98]; float X; float Y; };
static_assert(offsetof(Movie_Origin_WL,X)==0x98);
static_assert(offsetof(Movie_Origin_WL,Y)==0x9c);
struct Movie_System_WL {
    std::uint8_t Pad[0xdd0]; Movie_Draw_WL* Draw; std::uint8_t Gap[0x1e8]; void* Camera;
    std::uint8_t Gapfc8[0x28]; void* Render_List; float Height; float Width;
    std::uint8_t Gap1000[0x111c]; std::int32_t Mode;
    std::uint8_t Gap2120[0x591]; std::uint8_t Playing; std::uint8_t Gap26b2[6];
    game_stl::String Name; std::uint8_t Visible; std::uint8_t Loop;
};
static_assert(offsetof(Movie_System_WL,Draw)==0xdd0);
static_assert(offsetof(Movie_System_WL,Camera)==0xfc0);
static_assert(offsetof(Movie_System_WL,Render_List)==0xff0);
static_assert(offsetof(Movie_System_WL,Height)==0xff8);
static_assert(offsetof(Movie_System_WL,Width)==0xffc);
static_assert(offsetof(Movie_System_WL,Mode)==0x211c);
static_assert(offsetof(Movie_System_WL,Playing)==0x26b1);
static_assert(offsetof(Movie_System_WL,Name)==0x26b8);
static_assert(offsetof(Movie_System_WL,Visible)==0x26d8);
static_assert(offsetof(Movie_System_WL,Loop)==0x26d9);
// Target-distance filter accesses in 0x1403ef4c0.
struct Distance_Faction_WL { std::uint8_t Pad[0x10b]; std::uint8_t Penalty; };
static_assert(offsetof(Distance_Faction_WL,Penalty)==0x10b);
struct Distance_Player_WL { std::uint8_t Pad[0x62]; std::uint8_t Human; std::uint8_t Gap[5]; Distance_Faction_WL* Faction; };
static_assert(offsetof(Distance_Player_WL,Human)==0x62);
static_assert(offsetof(Distance_Player_WL,Faction)==0x68);
struct Distance_Type_WL { std::uint8_t Pad[0x2c9]; std::uint8_t Eligible; std::uint8_t Gap[0x2a]; std::int32_t Kind; };
static_assert(offsetof(Distance_Type_WL,Eligible)==0x2c9);
static_assert(offsetof(Distance_Type_WL,Kind)==0x2f4);
struct Distance_Object_WL { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Gap[0x34]; Distance_Type_WL* Type; };
static_assert(offsetof(Distance_Object_WL,Position)==0x78);
static_assert(offsetof(Distance_Object_WL,Type)==0xb8);
struct Distance_Filter_WL { std::uint8_t Pad[0x108]; Distance_Player_WL* Player; std::uint8_t Gap[8]; void* Preferred; std::uint8_t Gap120[2]; std::uint8_t Allied; std::uint8_t Other; std::uint8_t Prefer; std::uint8_t Require_Access; };
static_assert(offsetof(Distance_Filter_WL,Player)==0x108);
static_assert(offsetof(Distance_Filter_WL,Preferred)==0x118);
static_assert(offsetof(Distance_Filter_WL,Allied)==0x122);
static_assert(offsetof(Distance_Filter_WL,Other)==0x123);
static_assert(offsetof(Distance_Filter_WL,Prefer)==0x124);
static_assert(offsetof(Distance_Filter_WL,Require_Access)==0x125);
struct Distance_Scale_WL { std::uint8_t Pad[0x50]; float Value; };
static_assert(offsetof(Distance_Scale_WL,Value)==0x50);
struct Plot_Manager_WL { std::uint8_t Pad[0xa0]; std::uint8_t Plots[1]; };
static_assert(offsetof(Plot_Manager_WL,Plots)==0xa0);
}
namespace leaf {
static bool Play_Bar_Movie_WL(void* self,const char* name,std::uint8_t loop,bool hint) {
    auto* s=static_cast<Movie_System_WL*>(self);
    if(std::strcmp(name,engine::video::kLightLoopMovie)) leaf::Clear_Entries_Delete_V_Entry(self);
    if(*engine::video::Field<void*,0x140b30690>())Stop_Movie_Rendering_RN();
    Remove_From_Six_Render_Lists_CE(s->Render_List,s->Draw);
    s->Playing=0;s->Visible=0;Resize_String_UA(&s->Name,0,0);
    auto callback=loop?nullptr:reimpl::original<void(*)()>(0x1402fb120);
    const bool started=hint ? engine::video::Play_Hud_Hint(self)
                            : loop ? engine::video::Play_Bar_Loop(self,name,loop)
                            : Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),name,loop,callback,0,1);
    if(!started)return false;
    Assign_String_TA(&s->Name,name,std::strlen(name));
    std::int32_t id;
    if(s->Mode==1)id=0x27a;else if(s->Mode==0)return false;else id=0x27b;
    void* anchor=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
    if(!anchor)return false;
    // signature from call site 0x1402fc8b9: rcx anchor, rdx output; r8 is vtable scratch, slot 10.
    using Get_Point=void(*)(void*,float*);
    float point[4];(*static_cast<Get_Point**>(anchor))[10](anchor,point);
    point[0]=point[0]+*engine::config::Game_Constants_Field<float,0x1290>();
    point[1]=point[1]+*engine::config::Game_Constants_Field<float,0x1294>();
    auto* origin=*engine::video::Field<Movie_Origin_WL*,0x140b306d0>();
    point[0]=point[0]+origin->X;point[1]=point[1]+origin->Y;
    float x=0,y=0;Project_World_Point_BW(s->Camera,point,&x,&y,nullptr);
    const auto width=leaf_f::Get_Cached_Value_1C(reinterpret_cast<leaf_f::CachedPairOwner*>(*engine::video::Field<void*,0x140b306e8>()));
    const auto height=leaf_f::Get_Cached_Value_18(reinterpret_cast<leaf_f::CachedPairOwner*>(*engine::video::Field<void*,0x140b306e8>()));
    const float horizontal=static_cast<float>(width)/s->Width;
    const float vertical=static_cast<float>(height)/s->Height;
    // signature from call sites 0x1402fc994 / 0x1402fc9a7: rcx draw, xmm1/xmm2 floats; slots 2 and 4.
    using Set_Pair=void(*)(void*,float,float);
    (*reinterpret_cast<Set_Pair**>(s->Draw))[2](s->Draw,x,y);
    (*reinterpret_cast<Set_Pair**>(s->Draw))[4](s->Draw,vertical,horizontal);
    auto* draw=s->Draw;void* movie=*engine::video::Field<void*,0x140b306e8>();
    // signature from call sites 0x1402fc9d3 / 0x1402fc9e5: rcx only, reference slots 1 and 0.
    using Ref=void(*)(void*);
    if(draw->Movie!=movie) {
        if(draw->Movie)(*static_cast<Ref**>(draw->Movie))[1](draw->Movie);
        draw->Movie=movie;
        if(movie)(*static_cast<Ref**>(movie))[0](movie);
    }
    // signature from call site 0x1402fc9f8: rcx draw, rdx global color; slot 5.
    using Color=void(*)(void*,const void*);
    (*reinterpret_cast<Color**>(s->Draw))[5](s->Draw,engine::config::Game_Constants_Field<void,0x12d0>());
    reimpl::original<void(*)(void*,void*)>(0x14025c080)(s->Render_List,s->Draw);
    s->Playing=1;s->Visible=1;s->Loop=loop;
    return true;
}
bool Play_Screen_Movie_WL(void* self,const char* name,std::uint8_t loop) {
    return Play_Bar_Movie_WL(self,name,loop,false);
}
REIMPL_REPLACE(0x1402fc7a0,leaf::Play_Screen_Movie_WL);
bool Play_Command_Bar_Hint_WL(void* bar) {
    // An automatic hint must never displace other playback or start a
    // decoder before its command bar can attach the draw object.
    const auto* hud=static_cast<const Movie_System_WL*>(bar);
    if(!hud || !hud->Mode || !hud->Draw || !hud->Render_List || !hud->Camera ||
       *engine::video::Field<void*,0x140b30690>() ||
       !leaf_c::Global_Table72_Value(hud->Mode==1?0x27a:0x27b))return false;
    // Some mods omit this optional hover effect. Check the active database
    // before touching render lists or allocating a playback session. Looking
    // it up again also honors a later database reload.
    const auto* hint=engine::resources::Find_Movie(engine::resources::Movies(),engine::video::kLightLoopMovie);
    if(!hint || !hint->File.Size)return false;
    return Play_Bar_Movie_WL(bar,engine::video::kLightLoopMovie,1,true);
}
bool Recordable_Bar_Loop_WL(void* bar,bool updating) {
    const auto* hud=static_cast<const Movie_System_WL*>(bar);
    return hud && hud->Playing && hud->Visible && hud->Loop && hud->Draw && hud->Render_List &&
           engine::video::Owns_Bar_Loop(bar,hud->Draw->Movie,hud->Name,updating);
}
bool Command_Bar_Hint_Playing_WL(void* bar) {
    const auto* hud=static_cast<const Movie_System_WL*>(bar);
    return hud && hud->Playing && hud->Visible && hud->Loop && hud->Draw && hud->Render_List &&
           engine::video::Owns_Hud_Hint(bar,hud->Draw->Movie,hud->Name);
}
bool Filter_Target_Distance_WL(void* self,void** source,void** target,std::uintptr_t pass_r9,void* scale,float* distance) {
    auto* s=static_cast<Distance_Filter_WL*>(self);
    auto* from=static_cast<Distance_Object_WL*>(*source);auto* to=static_cast<Distance_Object_WL*>(*target);
    // signature from call site 0x1403ef4ef: rcx source, edx 3, r8 target holder and entry r9 preserved; slot 2.
    using First_Interface=void*(*)(void*,std::uint32_t,void**,std::uintptr_t);
    void* a=(*reinterpret_cast<First_Interface**>(from))[2](from,3,target,pass_r9);
    // signature from call site 0x1403ef500: rcx target, edx 3; r9 is vtable scratch, slot 2.
    using Interface=void*(*)(void*,std::uint32_t);
    void* b=(*reinterpret_cast<Interface**>(to))[2](to,3);
    if(s->Player->Human) {
        if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())&&!to->Type->Eligible)return false;
    } else if(s->Require_Access &&  ::players::Control_Source_Present<bool, void*>(s->Player)) {
        if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(a),from))return false;
        if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(b),to))return false;
    }
    const float dx=from->Position[0]-to->Position[0],dy=from->Position[1]-to->Position[1],dz=from->Position[2]-to->Position[2];
    *distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    if(scale)*distance=*distance/static_cast<Distance_Scale_WL*>(scale)->Value;
    if(s->Prefer && *target==s->Preferred)return true;
    if(Check_Enabled_Plots_QE((*engine::modes::Manager_Field<Plot_Manager_WL*,0x38>())->Plots,to,nullptr))return false;
    if(Matches_Owner_Filter_WE(self,to)) { if(s->Allied)return true; }
    else if(!s->Other)return false;
    if(!Is_Perception_Enemy_WA(self,to))return true;
    if(to->Type->Kind!=-1 && s->Player->Faction->Penalty) {*distance=*distance+100.0f;return true;}
    return false;
}
REIMPL_REPLACE(0x1403ef4c0,leaf::Filter_Target_Distance_WL);
}

namespace {
struct Binding_Node_WL { Binding_Node_WL* Next; Binding_Node_WL* Prev; std::int32_t Token; std::uint32_t Padding; void* Value; };
static_assert(offsetof(Binding_Node_WL,Next)==0);
static_assert(offsetof(Binding_Node_WL,Token)==0x10);
static_assert(offsetof(Binding_Node_WL,Value)==0x18);
struct Binding_State_WL { std::uint8_t Pad[0x10]; Binding_Node_WL* Head; std::uint64_t Count; std::uint8_t Gap[0x28]; double Value; std::int32_t Frame; };
static_assert(offsetof(Binding_State_WL,Head)==0x10);
static_assert(offsetof(Binding_State_WL,Count)==0x18);
static_assert(offsetof(Binding_State_WL,Value)==0x48);
static_assert(offsetof(Binding_State_WL,Frame)==0x50);
void Print_Binding_Literal_WL(const char* text,std::uint64_t length,bool heap) {
    game_stl::String line;
    if(heap) {line.Pointer=static_cast<char*>(game_stl::Game_New(32));line.Size=length;line.Capacity=31;std::memcpy(line.Pointer,text,static_cast<std::size_t>(length+1));}
    else {line.Size=length;line.Capacity=15;std::memcpy(line.Buffer,text,static_cast<std::size_t>(length+1));}
    leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&line);
    game_stl::Tidy(&line);
}
void Print_Binding_Number_WL(const char* prefix,std::uint64_t prefix_length) {
    game_stl::String source;source.Pointer=nullptr;source.Size=prefix_length;source.Capacity=15;
    std::memcpy(source.Buffer,prefix,static_cast<std::size_t>(prefix_length+1));
    const char* number=reimpl::at<char>(0x140b3acd0);const auto length=std::strlen(number);
    if(length<=15-prefix_length) {
        source.Size+=length;std::memmove(source.Buffer+prefix_length,number,length);source.Buffer[source.Size]=0;
    } else leaf::Grow_String_Append_SW(&source,length,0,number,length);
    game_stl::String moved;std::memcpy(&moved,&source,sizeof(moved));
    source.Size=0;source.Capacity=15;source.Buffer[0]=0;
    leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&moved);
    game_stl::Tidy(&moved);game_stl::Tidy(&source);
}
}
namespace leaf {
void Print_Parameter_Bindings_WL(void* self,void* state) {
    auto* bindings=static_cast<Binding_State_WL*>(state);
    Print_Binding_Literal_WL("--------------------",20,true);
    Print_Binding_Literal_WL("Parameter bindings: ",20,true);
    if(!bindings->Count)Print_Binding_Literal_WL("No parameters",13,false);
    else for(auto* node=bindings->Head->Next;node!=bindings->Head;node=node->Next)
        if(node->Value)Print_Lua_Value_B_VP(self,node->Token,node->Value);
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(bindings->Frame));
    const float seconds=static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3acd0),"%f",static_cast<double>(seconds));
    Print_Binding_Number_WL("Age: ",5);
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3acd0),"%f",bindings->Value);
    Print_Binding_Number_WL("Value: ",7);
    Print_Binding_Literal_WL("--------------------",20,true);
}
REIMPL_REPLACE(0x1406e17b0,leaf::Print_Parameter_Bindings_WL);
}

namespace {
struct Recharge_Plan_WL { std::uint8_t Pad[0x4c]; std::int32_t Index; std::uint8_t Gap[0x18]; float Rate; std::uint8_t Gap6c[4]; float Constant; };
static_assert(offsetof(Recharge_Plan_WL,Index)==0x4c);
static_assert(offsetof(Recharge_Plan_WL,Rate)==0x68);
static_assert(offsetof(Recharge_Plan_WL,Constant)==0x70);
struct Recharge_Profile_WL { std::uint8_t Pad[0x190]; Recharge_Plan_WL Plan; };
static_assert(offsetof(Recharge_Profile_WL,Plan)==0x190);
struct Recharge_AI_WL { std::uint8_t Pad[0x40]; Recharge_Profile_WL* Profile; };
static_assert(offsetof(Recharge_AI_WL,Profile)==0x40);
struct Recharge_Group_WL { std::uint8_t Pad[0x28]; Recharge_AI_WL* AI; };
static_assert(offsetof(Recharge_Group_WL,AI)==0x28);
struct Recharge_Context_Data_WL { std::uint8_t Pad[0x40]; Recharge_Group_WL* Group; std::uint8_t Gap[8]; Recharge_Plan_WL* Plan; };
static_assert(offsetof(Recharge_Context_Data_WL,Group)==0x40);
static_assert(offsetof(Recharge_Context_Data_WL,Plan)==0x50);
struct Recharge_Context_WL { std::uint8_t Pad[0x58]; Recharge_Context_Data_WL* Data; };
static_assert(offsetof(Recharge_Context_WL,Data)==0x58);
struct Recharge_Evaluator_WL { std::uint8_t Pad[0x98]; Recharge_Plan_WL* Plan; };
static_assert(offsetof(Recharge_Evaluator_WL,Plan)==0x98);
struct Recharge_Type_WL { std::uint8_t Pad[0x86c]; std::int32_t Count; std::uint8_t Gap[0x69c]; std::uint32_t Flags; };
static_assert(offsetof(Recharge_Type_WL,Count)==0x86c);
static_assert(offsetof(Recharge_Type_WL,Flags)==0xf0c);
struct Recharge_Unit_WL { std::uint8_t Pad[0xd0]; void* Recharge; };
static_assert(offsetof(Recharge_Unit_WL,Recharge)==0xd0);
struct Recharge_Stats_WL { std::uint8_t Pad[0x88]; void* Values; };
static_assert(offsetof(Recharge_Stats_WL,Values)==0x88);
struct Recharge_Controller_WL { std::uint8_t Pad[0xf0]; Recharge_Stats_WL* Stats; };
static_assert(offsetof(Recharge_Controller_WL,Stats)==0xf0);
struct Recharge_State_WL { std::uint8_t Pad[0xa0]; Recharge_Controller_WL* Controller; std::uint8_t Active; std::uint8_t Gap[0x30]; std::uint8_t Complete; };
static_assert(offsetof(Recharge_State_WL,Controller)==0xa0);
static_assert(offsetof(Recharge_State_WL,Active)==0xa8);
static_assert(offsetof(Recharge_State_WL,Complete)==0xd9);
struct Recharge_Pair_WL { std::uint8_t Pad[0x18]; Recharge_State_WL* State; };
static_assert(offsetof(Recharge_Pair_WL,State)==0x18);
}
namespace leaf {
std::uint32_t Evaluate_Recharge_Time_WL(void* self,void* context,double* output) {
    auto* s=static_cast<Recharge_Evaluator_WL*>(self);auto* c=static_cast<Recharge_Context_WL*>(context);
    if(c->Data->Plan!=s->Plan){*output=0;return 1;}
    auto* group=c->Data->Group;
    if(!group || !group->AI || !group->AI->Profile)return 0;
    auto* plan=&group->AI->Profile->Plan;
    std::uint64_t token=~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&token);
    game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
    std::uint32_t result=0;
    if(Find_Typed_Name_UC(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c68>(),&name)) {
        auto* type=static_cast<Recharge_Type_WL*>(Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name)));
        if(type) {
            const std::int32_t index=type->Count>0 && (type->Flags || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1))?0:1;
            float rate=Slot2_Child_Or_Scaled_890(type,nullptr);
            float remaining=static_cast<float>(Get_Type_Cost_VS(type,nullptr));
            bool adjusted=false,zero=false;
            // signature from call site 0x140667283: rcx group only, vector getter slot 8.
            using Get_List=game_stl::Vector<void*>*(*)(void*);
            auto* units=(*reinterpret_cast<Get_List**>(group))[8](group);
            for(std::uint32_t i=0;i<units->size();++i) {
                void* item=units->First[i];
                // signature from call site 0x1406672b7: rcx item, rdx vector begin remains defined by the loop; slot 6.
                using Get_Unit=Recharge_Unit_WL*(*)(void*,void**);
                auto* unit=(*static_cast<Get_Unit**>(item))[6](item,units->First);
                if(!unit)continue;
                // signature from call site 0x1406672d1: rcx unit, edx interface 6; r8 vtable scratch, slot 2.
                using Interface=void*(*)(void*,std::uint32_t);
                void* iface=(*reinterpret_cast<Interface**>(unit))[2](unit,6);
                if(!iface)continue;
                float ratio=0,span=rate;std::int32_t id=-1;
                if(Get_First_Recharge_Entry_BU(iface,unit,index,&ratio,&span,&id)!=type || id!=s->Plan->Index)continue;
                auto* pair=static_cast<Recharge_Pair_WL*>(Pointer_Pair_At_38(unit->Recharge,index));
                auto* state=pair->State;
                if(!state){zero=true;break;}
                if(state->Active){if(state->Complete){zero=true;break;}continue;}
                void* values=state->Controller->Stats->Values;
                const float available=(1.0f-ratio)*static_cast<float>(Get_Type_Cost_VS(type,nullptr));
                if(!(available>remaining))remaining=available;
                const float reserve=reimpl::original<float(*)(void*)>(0x1406928c0)(values);
                if(!(reserve>remaining))remaining=reserve;
                remaining-=reimpl::original<float(*)(void*)>(0x140692ca0)(values);
                if(!(span>rate))rate=span;
                const float value=reimpl::original<float(*)(void*)>(0x140692840)(values);
                if(!(value>rate))rate=value;
                adjusted=true;
            }
            if(zero)*output=0;
            else {
                const float factor=token==~std::uint64_t{0}?plan->Rate:reimpl::original<float(*)(void*,std::uint32_t)>(0x1406134c0)(plan,static_cast<std::uint32_t>(token));
                double total=static_cast<double>(rate*factor);
                if(!adjusted)total+=token==~std::uint64_t{0}?static_cast<double>(s->Plan->Constant):static_cast<double>(reimpl::original<float(*)(void*,std::uint32_t)>(0x1406135e0)(plan,static_cast<std::uint32_t>(token)));
                if(0.0001f>remaining)*output=0;
                else if(0.0>=total)*output=9.999999843067494e17;
                else *output=static_cast<double>(remaining)/total;
            }
            result=1;
        }
    }
    game_stl::Tidy(&name);return result;
}
REIMPL_REPLACE(0x140667120,leaf::Evaluate_Recharge_Time_WL);
}

namespace {
struct XML_Cursor_WL { void* Node; void* Document; game_stl::String Filename; void* Buffer; std::uint8_t Tail[0x20]; };
static_assert(offsetof(XML_Cursor_WL,Node)==0);
static_assert(offsetof(XML_Cursor_WL,Document)==8);
static_assert(offsetof(XML_Cursor_WL,Filename)==0x10);
static_assert(offsetof(XML_Cursor_WL,Buffer)==0x30);
static_assert(sizeof(XML_Cursor_WL)==0x58);
void Initialize_XML_Cursor_WL(XML_Cursor_WL& cursor) {
    cursor.Node=nullptr;cursor.Document=nullptr;cursor.Filename.Pointer=nullptr;cursor.Filename.Size=0;cursor.Filename.Capacity=15;cursor.Buffer=nullptr;
}
void Destroy_XML_Cursor_WL(XML_Cursor_WL& cursor) {
    if(cursor.Document)leaf::Delete_XML_Node_VN(cursor.Document,1);
    if(cursor.Buffer)game_stl::Game_Delete(cursor.Buffer,0);
    game_stl::Tidy(&cursor.Filename);
}
struct Movement_Map_WL { std::uint8_t Pad[8]; std::uint8_t Map[0x10]; };
static_assert(offsetof(Movement_Map_WL,Map)==8);
struct Movie_Node_WL { Movie_Node_WL* Left;Movie_Node_WL* Parent;Movie_Node_WL* Right;std::uint8_t Color;std::uint8_t Nil;std::uint8_t Pad[6];std::uint32_t Key;std::uint32_t Gap;void* Definition; };
static_assert(offsetof(Movie_Node_WL,Left)==0);
static_assert(offsetof(Movie_Node_WL,Parent)==8);
static_assert(offsetof(Movie_Node_WL,Right)==0x10);
static_assert(offsetof(Movie_Node_WL,Color)==0x18);
static_assert(offsetof(Movie_Node_WL,Nil)==0x19);
static_assert(offsetof(Movie_Node_WL,Key)==0x20);
static_assert(offsetof(Movie_Node_WL,Definition)==0x28);
static_assert(sizeof(Movie_Node_WL)==0x30);
struct Movie_Map_WL { Movie_Node_WL* Head;std::uint64_t Size; };
static_assert(offsetof(Movie_Map_WL,Head)==0);
static_assert(offsetof(Movie_Map_WL,Size)==8);
struct Movie_Database_WL { std::uint8_t Pad[8];game_stl::String Filename;Movie_Map_WL Map; };
static_assert(offsetof(Movie_Database_WL,Filename)==8);
static_assert(offsetof(Movie_Database_WL,Map)==0x28);
struct Movie_Insert_Location_WL {Movie_Node_WL* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(offsetof(Movie_Insert_Location_WL,Parent)==0);
static_assert(offsetof(Movie_Insert_Location_WL,Left)==8);
}
namespace leaf {
std::uint32_t Load_Movement_Class_Types_WL(void* self) {
    struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}} document;
    auto& cursor=document.Value;
    auto status=static_cast<std::int32_t>(engine_xml::Load(cursor,".\\Data\\XML\\MovementClassTypeDefs.XML",true));
    bool good=true;
    if(status<0)good=false;
    else if(status==0) {
        do {
            std::string name;
            if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(&cursor,&name))<0)good=false;
            else {
                std::string value;
                if(static_cast<std::int32_t>(Xml_Cursor_Get_Text(&cursor,&value))<0)good=false;
                else {
                    std::int32_t value_id=1,name_id=-1;
                    void* values=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Cell_Passability);
                    // signature from call sites 0x140477dc7 / 0x140477de9: rcx converter, rdx string, r8 output; slot 4.
                    using Lookup=bool(*)(void*,const void*,std::int32_t*);
                    if(!(*static_cast<Lookup**>(values))[4](values,&value,&value_id))good=false;
                    void* names=foundation::Movement_Class_Enum_Slot();
                    if(!(*static_cast<Lookup**>(names))[4](names,&name,&name_id))good=false;
                    const std::int32_t pair[2]={name_id,value_id};alignas(8) std::uint8_t result[16];
                    Insert_Integer_Dword_QK(static_cast<Movement_Map_WL*>(self)->Map,result,pair);
                }
            }
            status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(&cursor));
        }while(status==0);
    }
    return good?1u:0u;
}
REIMPL_REPLACE(0x140477c10,leaf::Load_Movement_Class_Types_WL);
bool Load_Bink_Movie_Database_WL(void* self,const void* filename) {return engine::resources::Load_Movies(*static_cast<engine::resources::Movie_Database*>(self),*static_cast<const game_stl::String*>(filename));}
REIMPL_REPLACE(0x140480560,leaf::Load_Bink_Movie_Database_WL);
}

#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
// GameObjectClass and GameObjectTypeClass: accesses in 140567c50 / 140593350.
struct Target_Type_WL {
    std::uint8_t Pad[0x41];std::uint8_t Targetable;std::uint8_t Gap42[0x29];std::uint8_t SpecialTarget;
    std::uint8_t Gap6c[0x34];std::uint8_t ProductionOverride;std::uint8_t Gapa1[3];std::uint8_t AllowTimeout;
    std::uint8_t Gapa5[0x15a3];std::uint64_t ExclusionMask;std::uint8_t Gap1650[0xd6c];float Restriction;
};
static_assert(offsetof(Target_Type_WL,Targetable)==0x41);
static_assert(offsetof(Target_Type_WL,SpecialTarget)==0x6b);
static_assert(offsetof(Target_Type_WL,ProductionOverride)==0xa0);
static_assert(offsetof(Target_Type_WL,AllowTimeout)==0xa4);
static_assert(offsetof(Target_Type_WL,ExclusionMask)==0x1648);
static_assert(offsetof(Target_Type_WL,Restriction)==0x23bc);
struct Target_Component_WL {std::uint8_t Pad[0x1f0];void* Queue;std::uint8_t Gap[0xb0];std::int32_t State;};
static_assert(offsetof(Target_Component_WL,Queue)==0x1f0);
static_assert(offsetof(Target_Component_WL,State)==0x2a8);
struct Target_Context_WL {std::uint8_t Pad[8];void* Target;};
static_assert(offsetof(Target_Context_WL,Target)==8);
struct Target_Flag_WL {std::uint8_t Pad[0x21c];std::uint8_t Enabled;};
static_assert(offsetof(Target_Flag_WL,Enabled)==0x21c);
struct Target_Children_WL {std::uint8_t Pad[0x10];std::int32_t Count;};
static_assert(offsetof(Target_Children_WL,Count)==0x10);
struct Target_Object_WL {
    void** Vtable;std::uint8_t Pad8[0x50];std::int32_t Owner;std::uint8_t Gap5c[0x4c];Target_Component_WL* Component;
    std::uint8_t Gapb0[0x40];Target_Context_WL* Context;std::uint8_t Gapf8[8];Target_Flag_WL* Flag;
    std::uint8_t Gap108[8];void* Links;std::uint8_t Gap118[0x180];Target_Type_WL* Type;
    std::uint8_t Gap2a0[0x10];Target_Object_WL* Linked;std::uint8_t Gap2b8[0x18];Target_Children_WL* Children;
    std::uint8_t Gap2d8[0x64];std::int8_t Fighter;std::uint8_t Gap33d[6];std::int8_t Planet;
    std::uint8_t Gap344[4];std::int8_t Unit;std::uint8_t Gap349[0x18];std::int8_t Invalid;
    std::uint8_t Gap362[0x2c];std::int8_t Land;std::uint8_t Gap38f[0x11];std::uint8_t Flags;
    std::uint8_t Gap3a1[6];std::uint8_t Dead;std::uint8_t Gap3a8[0xc];std::uint8_t Disabled;
    std::uint8_t Gap3b5[0x16];std::uint8_t RandomProduction;
};
static_assert(offsetof(Target_Object_WL,Vtable)==0x0);
static_assert(offsetof(Target_Object_WL,Owner)==0x58);
static_assert(offsetof(Target_Object_WL,Component)==0xa8);
static_assert(offsetof(Target_Object_WL,Context)==0xf0);
static_assert(offsetof(Target_Object_WL,Flag)==0x100);
static_assert(offsetof(Target_Object_WL,Links)==0x110);
static_assert(offsetof(Target_Object_WL,Type)==0x298);
static_assert(offsetof(Target_Object_WL,Linked)==0x2b0);
static_assert(offsetof(Target_Object_WL,Children)==0x2d0);
static_assert(offsetof(Target_Object_WL,Fighter)==0x33c);
static_assert(offsetof(Target_Object_WL,Planet)==0x343);
static_assert(offsetof(Target_Object_WL,Unit)==0x348);
static_assert(offsetof(Target_Object_WL,Invalid)==0x361);
static_assert(offsetof(Target_Object_WL,Land)==0x38e);
static_assert(offsetof(Target_Object_WL,Flags)==0x3a0);
static_assert(offsetof(Target_Object_WL,Dead)==0x3a7);
static_assert(offsetof(Target_Object_WL,Disabled)==0x3b4);
static_assert(offsetof(Target_Object_WL,RandomProduction)==0x3cb);
struct Target_Behavior_WL {void** Vtable;std::uint8_t Pad[0x20];Target_Object_WL* Object;};
static_assert(offsetof(Target_Behavior_WL,Vtable)==0);
static_assert(offsetof(Target_Behavior_WL,Object)==0x28);
struct Target_Manager_WL {std::uint8_t Pad[0x38];void* Grid;};
static_assert(offsetof(Target_Manager_WL,Grid)==0x38);
bool Has_Link_WL(Target_Object_WL* o){return gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(o));}
std::int32_t Layer_WL(Target_Object_WL* o){return static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(reinterpret_cast<GameObjectClass*>(o)),static_cast<std::uint8_t>(0)));}
std::int32_t Current_Mode_WL() {
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call sites 140567faf, 14059345e, 14059365c: rcx manager; slot 28 returns EAX.
    using Fn=std::int32_t(*)(void*);
    return manager?(*static_cast<Fn**>(manager))[28](manager):*engine::modes::Manager_Field<std::int32_t,0x1c>();
}
}
namespace leaf {
bool Validate_Attack_Target_WL(void* self,void* target,float* range,std::int32_t* reason) {
    auto* b=static_cast<Target_Behavior_WL*>(self);auto* t=static_cast<Target_Object_WL*>(target);
    if(!t)return false;
    auto* context=b->Object->Context;if(!context)return false;
    auto* type=t->Type;*range=-1.0f;*reason=0;
    if(t->Unit==-1 && t->Planet==-1) {
        if(!t->Type->Targetable){*reason=1;return false;}
        if(!type->SpecialTarget){*reason=11;return false;}
    }
    if(t->Planet!=-1) {
        void* grid=(*engine::modes::Manager_Field<Target_Manager_WL*,0x38>())->Grid;
        if(!grid || !reimpl::original<bool(*)(void*,void*)>(0x1404944e0)(grid,b->Object)){*reason=11;return false;}
    }
    if(t->Dead==1){*reason=2;return false;}
    if(t->Flags&0x40){*reason=3;return false;}
    if(t->Disabled==1){*reason=4;return false;}
    if(Is_In_2b0_C8_List(t) || (t->Invalid!=-1 && t->Land==-1))return false;
    if(t->Planet==-1 && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),b->Object->Owner,t,1)==1){*reason=5;return false;}
    if(Is_Below_Global_Threshold_RX(b->Object->Type)) {
        auto* owner=b->Object;auto* other=t;
        if(Has_Link_WL(t) && Layer_WL(t)==0)other=t->Linked;
        if(Has_Link_WL(b->Object) && Layer_WL(b->Object)==0)owner=b->Object->Linked;
        const auto a=Layer_WL(owner);const auto c=Layer_WL(other);
        if((a && c && !(a&c)) || (t->Type->Restriction>0.0f && t->Component && t->Component->State==1)){*reason=6;return false;}
    }
    auto* owner=b->Object;if(owner->Unit!=-1)owner=static_cast<Target_Object_WL*>(Get_First_Node_Link(owner->Links));
    if(!owner)return false;
    if(Has_Mask_SE(GameObject_Get_Effective_Type_OV(b->Object),type->ExclusionMask)){*reason=7;return false;}
    bool allowed=owner->Fighter!=-1;
    if(!allowed && owner->Children) {
        const auto count=owner->Children->Count;
        for(std::int32_t i=0;i<count;++i){void* child=Vector_Element_Or_Null(owner,i);if(child && Hardpoint_State_Allows_Firing_WF(child,t)){allowed=true;break;}}
    }
    if(!(owner->Flag && owner->Flag->Enabled) && !allowed){*reason=8;return false;}
    // signature from call site 140567f42: rcx behavior, rdx effective type; slot 35, XMM0 float.
    using Range=float(*)(void*,void*);
    *range=reinterpret_cast<Range>(b->Vtable[35])(b,GameObject_Get_Effective_Type_OV(t));
    if(*range==-1.0f){*reason=9;return false;}
    owner=b->Object;
    if(Has_Link_WL(owner)) {
        auto* linked=b->Object->Linked;
        // signature from call site 140567f8d: rcx linked object, edx=1; slot 2.
        using Interface=void*(*)(void*,std::int32_t);
        void* iface=reinterpret_cast<Interface>(linked->Vtable[2])(linked,1);
        if(iface) {
            // signature from call site 140567fc0: rcx interface; slot 70, AL predicate.
            using Predicate=bool(*)(void*);
            if(Current_Mode_WL()==2 || (*static_cast<Predicate**>(iface))[70](iface))owner=b->Object->Linked;
        }
    }
    void* queue=nullptr;bool same=false;
    if(owner->Component) {
        queue=owner->Component->Queue;
        same=(queue?Find_Queued_Target_CF(queue,nullptr,-1):context->Target)==t;
    }
    float result[2]={0.0f};
    // signature from call sites 140568029 / 14056803f: rcx behavior, rdx target, r8d=0; slots 44/45, AL.
    using Predicate=bool(*)(void*,void*,std::uint32_t);
    if(!same && !(reinterpret_cast<Predicate>(b->Vtable[44])(b,t,0) && !reinterpret_cast<Predicate>(b->Vtable[45])(b,t,0)) && !(queue && Query_Order_Range_TF(queue,owner,t,result))){*reason=10;return false;}
    return !leaf::Timeout_Check_Field_2BC_Entry(t) || b->Object->Type->AllowTimeout || t->Owner==b->Object->Owner;
}
REIMPL_REPLACE(0x140567c50,leaf::Validate_Attack_Target_WL);
}

namespace {
struct Production_Option_WL {void* Type;std::int32_t Current,Limit,Enabled;std::uint32_t Padding;};
static_assert(offsetof(Production_Option_WL,Type)==0);
static_assert(offsetof(Production_Option_WL,Current)==8);
static_assert(offsetof(Production_Option_WL,Limit)==0xc);
static_assert(offsetof(Production_Option_WL,Enabled)==0x10);
static_assert(sizeof(Production_Option_WL)==0x18);
struct Production_Kind_WL {std::uint8_t Pad[0x4d];std::uint8_t Kind;};
static_assert(offsetof(Production_Kind_WL,Kind)==0x4d);
struct Production_Entry_WL {std::uint8_t Pad[0x20];Production_Kind_WL* Type;float Remaining;};
static_assert(offsetof(Production_Entry_WL,Type)==0x20);
static_assert(offsetof(Production_Entry_WL,Remaining)==0x28);
struct Production_State_WL {std::uint8_t Pad[8];game_stl::Vector<Production_Option_WL> Options;game_stl::Vector<Production_Entry_WL*> Queue;std::uint8_t Gap38[0x18];std::int32_t Blocked;std::uint8_t Gap54[0xc];std::int32_t Player,Minimum;};
static_assert(offsetof(Production_State_WL,Options)==8);
static_assert(offsetof(Production_State_WL,Queue)==0x20);
static_assert(offsetof(Production_State_WL,Blocked)==0x50);
static_assert(offsetof(Production_State_WL,Player)==0x60);
static_assert(offsetof(Production_State_WL,Minimum)==0x64);
struct Production_Player_Flags_WL {std::uint8_t Pad[0x10b];std::uint8_t Enabled;};
static_assert(offsetof(Production_Player_Flags_WL,Enabled)==0x10b);
struct Production_Player_WL {std::uint8_t Pad[0x68];Production_Player_Flags_WL* Flags;std::uint8_t Gap70[0x278];std::int32_t Count;};
static_assert(offsetof(Production_Player_WL,Flags)==0x68);
static_assert(offsetof(Production_Player_WL,Count)==0x2e8);
}
namespace leaf {
bool Has_Available_Production_WL(void* self,void* state,std::int32_t level) {
    auto* b=static_cast<Target_Behavior_WL*>(self);auto* s=static_cast<Production_State_WL*>(state);
    if(!b->Object->Type->ProductionOverride && tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) && !*engine::camera::Motion_Field<std::int32_t,0x380>())return false;
    void* current=Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>());
    if(current && Int32_2F4_Of_Sub_B8_Or_Minus1(current)==5) {
        auto* player=static_cast<Production_Player_WL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Target_Object_WL*>(current)->Owner));
        auto* flags=player?player->Flags:nullptr;
        if(!flags->Enabled)return false;
    }
    // signature from call site 1405933ff: rcx object, edx=1; slot 2, RAX pointer.
    using Interface=void*(*)(void*,std::int32_t);
    void* iface=reinterpret_cast<Interface>(b->Object->Vtable[2])(b->Object,1);
    // signature from call site 14059340d: rcx interface; slot 66, AL predicate (r8 is table scratch).
    using Predicate=bool(*)(void*);
    if((iface && (*static_cast<Predicate**>(iface))[66](iface)) || Is_Unit_Ability_Enabled_VU(b->Object,1,1) || s->Blocked || level<s->Minimum)return false;
    if(Current_Mode_WL()==2) {
        std::uint32_t i=0;
        if(s->Queue.First!=s->Queue.Last)do {
            auto* entry=s->Queue.First[i];auto* type=entry->Type;const auto kind=type->Kind;
            if(kind && type && kind==1 && 0.0f>=entry->Remaining) {
                auto* place=s->Queue.First+i;
                std::memmove(place,place+1,reinterpret_cast<std::uintptr_t>(s->Queue.Last)-reinterpret_cast<std::uintptr_t>(place+1));
                --s->Queue.Last;--i;
            }
            ++i;
        }while(i<static_cast<std::uint64_t>(s->Queue.Last-s->Queue.First));
        if(s->Queue.First==s->Queue.Last)return false;
    }
    if(b->Object->RandomProduction) {
        std::int32_t index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(s->Options.Last-s->Options.First)-1);
        auto* object=static_cast<Target_Object_WL*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
        std::int64_t wide=index;
        if(s->Options.First!=s->Options.Last) {
            std::uint32_t scanned=0;
            do {
                std::int32_t chosen=0;std::int64_t offset=0;
                if(index<static_cast<std::int32_t>(s->Options.Last-s->Options.First)){chosen=index;offset=wide;}
                auto* option=s->Options.First+offset;
                if((!object || !Flags_Mask_Test_Or_Call_810(object->Type,option->Type)) && option->Current<option->Limit && option->Enabled)return true;
                wide=offset+1;index=chosen+1;++scanned;
            }while(scanned<static_cast<std::uint64_t>(s->Options.Last-s->Options.First));
        }
    }
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && Current_Mode_WL()==2 && b->Object->Land!=-1) {
        const auto player_count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};
        for(std::int32_t i=0;i<player_count();++i) {
            auto* player=static_cast<Production_Player_WL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(player && Flag_Table_Is_Clear(player,b->Object->Owner) && player->Count>0){s->Player=i;return true;}
        }
    }
    return false;
}
REIMPL_REPLACE(0x140593350,leaf::Has_Available_Production_WL);
}

namespace {
using Campaign_Vector_WL=engine::resources::Campaign_Vector;
using Campaign_Data_WL=engine::resources::Campaign_Record;
void Initialize_Campaign_Vector_WL(Campaign_Vector_WL& v,engine::resources::Campaign_Vector_Kind kind) {
    engine::resources::Install_Campaign_Vector_Table(&v,kind);v.Data=nullptr;v.CountAndCapacity=0;
}
void Initialize_Campaign_String_WL(game_stl::String& text) {text.Pointer=nullptr;text.Size=0;text.Capacity=15;}
}
namespace leaf {
void* Construct_Campaign_Data_WL(void* self,void* cursor) {
    auto* s=static_cast<Campaign_Data_WL*>(self);
    bool registered=false,initialized=false;
    try {
    Initialize_Campaign_String_WL(s->Name);s->Id=0;
    s->UnusedText.Pointer=nullptr;s->UnusedText.Size=0;s->UnusedText.Capacity=15;
    s->MapName.Pointer=nullptr;s->MapName.Size=0;s->MapName.Capacity=15;
    s->CampaignName.Pointer=nullptr;s->CampaignName.Size=0;s->CampaignName.Capacity=15;
    Initialize_Campaign_Vector_WL(s->Overrides[0],engine::resources::Campaign_Vector_Kind::Override_Values);
    s->DefaultValue=1000;s->Flag1=1;s->Flag2=1;s->Flag3=1;s->Scale=40.0f;s->Zero=0;s->Range=1200.0f;
    Initialize_Campaign_String_WL(s->Description);Initialize_Campaign_String_WL(s->StoryName);
    Initialize_Campaign_Vector_WL(s->Overrides[1],engine::resources::Campaign_Vector_Kind::Override_Values);Initialize_Campaign_Vector_WL(s->Overrides[2],engine::resources::Campaign_Vector_Kind::Override_Values);
    Construct_NameRef_Vector_Register_Flag(s->NameReferences);registered=true;
    s->Strings.First=nullptr;engine::resources::Install_Campaign_Vector_Table(&s->Routes,engine::resources::Campaign_Vector_Kind::Trade_Routes);
    s->Strings.Last=nullptr;s->Strings.End=nullptr;s->Objects.First=nullptr;s->Objects.Last=nullptr;s->Objects.End=nullptr;
    s->Routes.Data=nullptr;s->Routes.CountAndCapacity=0;
    Initialize_Campaign_Vector_WL(s->StartingForces,engine::resources::Campaign_Vector_Kind::Starting_Forces);Initialize_Campaign_Vector_WL(s->AdditionalForces,engine::resources::Campaign_Vector_Kind::Starting_Forces);
    Initialize_Campaign_Vector_WL(s->NameOverrides,engine::resources::Campaign_Vector_Kind::Override_Names);Initialize_Campaign_Vector_WL(s->PlayerOverrides,engine::resources::Campaign_Vector_Kind::Override_Values);
    Initialize_Campaign_String_WL(s->Key);
    for(auto& v:s->Zeros210)v=0;
    s->Enabled=1;s->Mode=1;s->Limit=5;s->Credits=10000;Initialize_Campaign_String_WL(s->Text);s->Flag260=0;
    s->Zeros268[0]=0;s->Zeros268[1]=0;engine::modes::Install_Vector_Table(&s->StringVector,engine::modes::Vector_Kind::Strings);s->Zeros268[2]=0;
    for(auto& v:s->Zeros290)v=0;
    for(auto& v:s->Zeros300)v=0;
    s->StringVector.Data=nullptr;s->StringVector.CountAndCapacity=0;
    s->Value280=0;s->Multiplier284=1.0f;s->Value288=0;s->Value2f0=0;s->Multiplier2f4=1.0f;s->Value2f8=0;
    for(auto& v:s->Zeros360)v=0;
    s->Flag378=1;s->Flag379=1;s->Flag37a=0;
    s->Name.Size=0;const_cast<char*>(s->Name.c_str())[0]=0;
    s->Description.Size=0;const_cast<char*>(s->Description.c_str())[0]=0;s->Initialized=0;
    auto* first=s->Strings.First;auto* last=s->Strings.Last;
    if(first!=last){do{game_stl::Tidy(first);++first;}while(first!=last);first=s->Strings.First;}
    s->Strings.Last=first;
    // Constructor just cleared these vectors, so their conditional release paths are unreachable.
    s->StoryName.Size=0;const_cast<char*>(s->StoryName.c_str())[0]=0;
    s->Key.Size=0;const_cast<char*>(s->Key.c_str())[0]=0;s->Crc=0;
    initialized=true;
    if(cursor)Parse_Campaign_Database_WG(s,cursor);
    if(s->Key.Size)s->Crc=crc32_bytes_Entry(s->Key.c_str(),static_cast<std::uint32_t>(s->Key.Size),0);
    return s;
    }catch(...){
        if(initialized)Destroy_Planner_Members_OH(s);
        else if(registered)foundation::Unregister_Name_Reference_Vector(s->NameReferences);
        throw;
    }
}
REIMPL_REPLACE(0x1404ae110,leaf::Construct_Campaign_Data_WL);
}

#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
namespace {
// GUI cleanup records from 1403027d0. Tree node payloads are at +0x28.
struct Cleanup_Array_WL {void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Cleanup_Array_WL,Data)==0);
static_assert(offsetof(Cleanup_Array_WL,Count)==8);
static_assert(offsetof(Cleanup_Array_WL,Capacity)==0xc);
static_assert(sizeof(Cleanup_Array_WL)==0x10);
struct Cleanup_Row_WL {void* Vtable;Cleanup_Array_WL Data;};
static_assert(offsetof(Cleanup_Row_WL,Vtable)==0);
static_assert(offsetof(Cleanup_Row_WL,Data)==8);
static_assert(sizeof(Cleanup_Row_WL)==0x18);
struct Cleanup_Group_WL {Cleanup_Row_WL Rows[5];std::uint8_t Gap[0x18];};
static_assert(offsetof(Cleanup_Group_WL,Rows)==0);
static_assert(sizeof(Cleanup_Group_WL)==0x90);
struct Cleanup_Reference_WL {void* Object;std::uint8_t Gap[0x48];};
static_assert(offsetof(Cleanup_Reference_WL,Object)==0);
static_assert(sizeof(Cleanup_Reference_WL)==0x50);
struct Cleanup_Small_WL {std::uint8_t Pad[0x40];Cleanup_Reference_WL References[3];std::uint8_t Gap130[0x38];void* First;std::uint8_t Gap170[0x60];void* Second;};
static_assert(offsetof(Cleanup_Small_WL,References)==0x40);
static_assert(offsetof(Cleanup_Small_WL,First)==0x168);
static_assert(offsetof(Cleanup_Small_WL,Second)==0x1d0);
struct Cleanup_Large_WL {std::uint8_t Pad[0xc8];std::uint8_t FirstRecords[0x18];std::uint8_t SecondRecords[0x18];std::uint8_t Gapf8[0x40];Cleanup_Reference_WL References[4];void* First;std::uint8_t Gap280[0x48];void* Second;};
static_assert(offsetof(Cleanup_Large_WL,FirstRecords)==0xc8);
static_assert(offsetof(Cleanup_Large_WL,SecondRecords)==0xe0);
static_assert(offsetof(Cleanup_Large_WL,References)==0x138);
static_assert(offsetof(Cleanup_Large_WL,First)==0x278);
static_assert(offsetof(Cleanup_Large_WL,Second)==0x2c8);
struct Cleanup_Pair_WL {void* Button;Cleanup_Large_WL* Component;std::uint64_t Unknown;};
static_assert(offsetof(Cleanup_Pair_WL,Button)==0);
static_assert(offsetof(Cleanup_Pair_WL,Component)==8);
static_assert(sizeof(Cleanup_Pair_WL)==0x18);
struct Cleanup_Panel_WL {Cleanup_Large_WL* Components[2];void* Buttons[4];void** Items;void* OtherButtons[3];std::int32_t Count;std::uint32_t Unknown;};
static_assert(offsetof(Cleanup_Panel_WL,Components)==0);
static_assert(offsetof(Cleanup_Panel_WL,Buttons)==0x10);
static_assert(offsetof(Cleanup_Panel_WL,Items)==0x30);
static_assert(offsetof(Cleanup_Panel_WL,OtherButtons)==0x38);
static_assert(offsetof(Cleanup_Panel_WL,Count)==0x50);
static_assert(sizeof(Cleanup_Panel_WL)==0x58);
struct Cleanup_Button_WL {void** Vtable;std::uint8_t Pad8[0xa4];std::uint32_t Value;std::uint8_t Gapb0[4];std::uint32_t OtherValue;std::uint8_t Gapb8[8];std::uint8_t Flags;};
static_assert(offsetof(Cleanup_Button_WL,Vtable)==0);
static_assert(offsetof(Cleanup_Button_WL,Value)==0xac);
static_assert(offsetof(Cleanup_Button_WL,OtherValue)==0xb4);
static_assert(offsetof(Cleanup_Button_WL,Flags)==0xc0);
struct Cleanup_Record_WL {void* Component;std::uint8_t Gap[0x20];};
static_assert(offsetof(Cleanup_Record_WL,Component)==0);
static_assert(sizeof(Cleanup_Record_WL)==0x28);
// Original owner name unknown; fields are named by the cleanup operations.
#pragma pack(push, 1)
struct Cleanup_Owner_WL {
    std::uint8_t Gap0[0x5c0];
    std::uint32_t Status;
    std::uint16_t StatusFlags;
    std::uint8_t Gap5c6[0x7a];
    Movie_Map_WL ActiveObjects;
    std::uint8_t Gap650[0x10];
    Movie_Map_WL SmallComponents;
    std::uint8_t Gap670[0x10];
    Cleanup_Group_WL Groups[13];
    void* MovieChild;
    std::uint8_t Gapdd8[0x1a0];
    void* ActiveComponent;
    std::uint8_t Gapf80[0x18];
    void* OtherComponent;
    std::uint8_t Gapfa0[0x50];
    void* RenderLists;
    std::uint8_t Gapff8[0x120];
    Cleanup_Array_WL OwnedStorage;
    std::uint8_t StorageReset;
    std::uint8_t Gap1129[0x27];
    Cleanup_Array_WL BaseComponents;
    std::uint16_t ComponentFlags;
    std::uint8_t ComponentFlag;
    std::uint8_t Gap1163[0xd];
    Cleanup_Array_WL ButtonReferences;
    std::uint8_t Gap1180[0xe78];
    Movie_Map_WL FirstPairs;
    Movie_Map_WL SecondPairs;
    Movie_Map_WL Panels;
    void* PairStorage;
    void* CurrentSelection;
    std::uint8_t Gap2038[0xa];
    std::uint8_t Selecting;
    std::uint8_t Gap2043[0x5];
    void* Selection;
    std::uint8_t Gap2050[0x10];
    std::uint8_t SelectionFlag;
    std::uint32_t SelectionValue;
    std::uint8_t SelectionExtraFlag;
    std::uint8_t Gap2066[0x2];
    std::uint32_t SelectionIndex;
    std::uint8_t Gap206c[0x4];
    void* Buttons[4];
    std::uint8_t Gap2090[0x8];
    void* OtherSelection;
    std::uint8_t Gap20a0[0xc];
    std::uint8_t OtherSelecting;
    std::uint8_t Gap20ad[0x23];
    void* BaseComponent;
    void* OtherBaseComponent;
    std::uint8_t Gap20e0[0x3c];
    std::uint32_t ComponentCount;
    std::uint8_t Gap2120[0x4];
    std::uint32_t ResetMode;
    std::uint8_t Gap2128[0x38];
    void* CurrentObject;
    std::uint8_t Gap2168[0x8];
    Cleanup_Array_WL Objects;
    std::uint8_t Gap2180[0x8];
    std::uint16_t ObjectFlags;
    std::uint8_t Gap218a[0x16];
    void* PendingObject;
    std::uint8_t CallbackActive;
    std::uint8_t Gap21a9[0x1f];
    void* BaseSlots[10];
    std::uint8_t Gap2218[0x18];
    Cleanup_Array_WL ComponentRecords;
    std::uint8_t Gap2240[0x38];
    void* AttachedObject;
    std::uint8_t Attached;
    std::uint8_t Gap2281[0x430];
    std::uint8_t MovieActive;
    std::uint16_t MovieFlags;
    std::uint8_t Gap26b4[0x4];
    game_stl::String MovieName;
    std::uint8_t MovieFlag;
    std::uint8_t Gap26d9[0xf7];
    void (*Callback)();
    std::uint8_t Gap27d8[0x190];
    std::int32_t Mode;
    std::uint8_t Gap296c[0xc6];
    std::uint16_t FinalFlags;
    std::uint8_t FinalFlag;
};
#pragma pack(pop)
static_assert(offsetof(Cleanup_Owner_WL,Status)==0x5c0);
static_assert(offsetof(Cleanup_Owner_WL,StatusFlags)==0x5c4);
static_assert(offsetof(Cleanup_Owner_WL,ActiveObjects)==0x640);
static_assert(offsetof(Cleanup_Owner_WL,SmallComponents)==0x660);
static_assert(offsetof(Cleanup_Owner_WL,Groups)==0x680);
static_assert(offsetof(Cleanup_Owner_WL,MovieChild)==0xdd0);
static_assert(offsetof(Cleanup_Owner_WL,ActiveComponent)==0xf78);
static_assert(offsetof(Cleanup_Owner_WL,OtherComponent)==0xf98);
static_assert(offsetof(Cleanup_Owner_WL,RenderLists)==0xff0);
static_assert(offsetof(Cleanup_Owner_WL,OwnedStorage)==0x1118);
static_assert(offsetof(Cleanup_Owner_WL,StorageReset)==0x1128);
static_assert(offsetof(Cleanup_Owner_WL,BaseComponents)==0x1150);
static_assert(offsetof(Cleanup_Owner_WL,ComponentFlags)==0x1160);
static_assert(offsetof(Cleanup_Owner_WL,ComponentFlag)==0x1162);
static_assert(offsetof(Cleanup_Owner_WL,ButtonReferences)==0x1170);
static_assert(offsetof(Cleanup_Owner_WL,FirstPairs)==0x1ff8);
static_assert(offsetof(Cleanup_Owner_WL,SecondPairs)==0x2008);
static_assert(offsetof(Cleanup_Owner_WL,Panels)==0x2018);
static_assert(offsetof(Cleanup_Owner_WL,PairStorage)==0x2028);
static_assert(offsetof(Cleanup_Owner_WL,CurrentSelection)==0x2030);
static_assert(offsetof(Cleanup_Owner_WL,Selecting)==0x2042);
static_assert(offsetof(Cleanup_Owner_WL,Selection)==0x2048);
static_assert(offsetof(Cleanup_Owner_WL,SelectionFlag)==0x2060);
static_assert(offsetof(Cleanup_Owner_WL,SelectionValue)==0x2061);
static_assert(offsetof(Cleanup_Owner_WL,SelectionExtraFlag)==0x2065);
static_assert(offsetof(Cleanup_Owner_WL,SelectionIndex)==0x2068);
static_assert(offsetof(Cleanup_Owner_WL,Buttons)==0x2070);
static_assert(offsetof(Cleanup_Owner_WL,OtherSelection)==0x2098);
static_assert(offsetof(Cleanup_Owner_WL,OtherSelecting)==0x20ac);
static_assert(offsetof(Cleanup_Owner_WL,BaseComponent)==0x20d0);
static_assert(offsetof(Cleanup_Owner_WL,OtherBaseComponent)==0x20d8);
static_assert(offsetof(Cleanup_Owner_WL,ComponentCount)==0x211c);
static_assert(offsetof(Cleanup_Owner_WL,ResetMode)==0x2124);
static_assert(offsetof(Cleanup_Owner_WL,CurrentObject)==0x2160);
static_assert(offsetof(Cleanup_Owner_WL,Objects)==0x2170);
static_assert(offsetof(Cleanup_Owner_WL,ObjectFlags)==0x2188);
static_assert(offsetof(Cleanup_Owner_WL,PendingObject)==0x21a0);
static_assert(offsetof(Cleanup_Owner_WL,CallbackActive)==0x21a8);
static_assert(offsetof(Cleanup_Owner_WL,BaseSlots)==0x21c8);
static_assert(offsetof(Cleanup_Owner_WL,ComponentRecords)==0x2230);
static_assert(offsetof(Cleanup_Owner_WL,AttachedObject)==0x2278);
static_assert(offsetof(Cleanup_Owner_WL,Attached)==0x2280);
static_assert(offsetof(Cleanup_Owner_WL,MovieActive)==0x26b1);
static_assert(offsetof(Cleanup_Owner_WL,MovieFlags)==0x26b2);
static_assert(offsetof(Cleanup_Owner_WL,MovieName)==0x26b8);
static_assert(offsetof(Cleanup_Owner_WL,MovieFlag)==0x26d8);
static_assert(offsetof(Cleanup_Owner_WL,Callback)==0x27d0);
static_assert(offsetof(Cleanup_Owner_WL,Mode)==0x2968);
static_assert(offsetof(Cleanup_Owner_WL,FinalFlags)==0x2a32);
static_assert(offsetof(Cleanup_Owner_WL,FinalFlag)==0x2a34);
void Release_Cleanup_Reference_WL(void* object) {
    // signature from call sites 140302a08/a1a/a43, 140302b59/b6b/b93,
    // 140302c99/cab/cd3, 140302dce/de0/e03, 140302e54/e66/e93:
    // rcx resource only, Release slot 1; all other volatile registers are scratch/residue.
    if(object){using Fn=void(*)(void*);(*static_cast<Fn**>(object))[1](object);}
}
void Destroy_Cleanup_Large_WL(Cleanup_Large_WL* object) {
    if(!object)return;
    Release_Cleanup_Reference_WL(object->Second);Release_Cleanup_Reference_WL(object->First);
    for(int i=3;i>=0;--i)Release_Cleanup_Reference_WL(object->References[i].Object);
    leaf::Tidy_Reference_Records_RH(object->SecondRecords);leaf::Tidy_Reference_Records_RH(object->FirstRecords);
    leaf::BaseComponent_Destroy_SF(object);game_stl::Game_Delete(object,0x300);
}
void Destroy_Cleanup_Button_WL(void* object) {
    if(object){leaf::Destroy_Text_Button_VM(object);game_stl::Game_Delete(object,0x7e8);}
}
void Destroy_Cleanup_Base_WL(void* object) {
    if(object){leaf::BaseComponent_Destroy_SF(object);game_stl::Game_Delete(object,0xc8);}
}
Movie_Node_WL* Next_Cleanup_Node_WL(Movie_Node_WL* node) {
    if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}
    else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
    return node;
}
void Clear_Cleanup_Map_WL(Movie_Map_WL& map) {auto* head=map.Head;foundation::Erase_Trivial_Tree_Storage(head->Parent,0x30);head->Left=head;head->Parent=head;head->Right=head;map.Size=0;}
void Free_Cleanup_Array_WL(Cleanup_Array_WL& array) {
    void* data=array.Data;if(!data)return;
    if(array.Capacity&0x80000000u) {
        HeapFree(GetProcessHeap(),0,data);
    }else game_stl::Game_Delete(data,0);
    array.Capacity&=0x80000000u;array.Data=nullptr;array.Count=0;
}
}
namespace leaf {
void Reset_Interface_Resources_WL(void* self) {
    auto* s=static_cast<Cleanup_Owner_WL*>(self);
    if(s->ActiveObjects.Size)for(auto* node=s->ActiveObjects.Head->Left;node!=s->ActiveObjects.Head;node=Next_Cleanup_Node_WL(node)) {
        // signature from call site 140302817: rcx payload; slot 14, ignored return.
        void* object=node->Definition;using Fn=void(*)(void*);(*static_cast<Fn**>(object))[14](object);
    }
    for(auto& group:s->Groups)for(auto& row:group.Rows)Free_Cleanup_Array_WL(row.Data);
    for(auto* node=s->SmallComponents.Head->Left;node!=s->SmallComponents.Head;node=Next_Cleanup_Node_WL(node)) {
        auto* object=static_cast<Cleanup_Small_WL*>(node->Definition);
        if(object){Release_Cleanup_Reference_WL(object->Second);Release_Cleanup_Reference_WL(object->First);for(int i=2;i>=0;--i)Release_Cleanup_Reference_WL(object->References[i].Object);game_stl::Game_Delete(object,0x208);}
    }
    Clear_Cleanup_Map_WL(s->SmallComponents);s->ResetMode=1;s->CurrentObject=nullptr;
    // signature from call site 140302aef: callback target in RAX; no defined arguments after tree cleanup.
    if(s->Callback && s->CallbackActive){s->Callback();s->CallbackActive=0;}
    Clear_Text_Button_Entries_VV(s,1);
    const auto destroy_pairs=[](Movie_Map_WL& map) {
        for(auto* node=map.Head->Left;node!=map.Head;node=Next_Cleanup_Node_WL(node)) {
            auto* pair=static_cast<Cleanup_Pair_WL*>(node->Definition);Destroy_Cleanup_Button_WL(pair->Button);Destroy_Cleanup_Large_WL(pair->Component);game_stl::Game_Delete(pair,0x18);
        }
        Clear_Cleanup_Map_WL(map);
    };
    destroy_pairs(s->FirstPairs);destroy_pairs(s->SecondPairs);game_stl::Game_Delete(s->PairStorage,0x18);s->PairStorage=nullptr;
    for(auto* node=s->Panels.Head->Left;node!=s->Panels.Head;node=Next_Cleanup_Node_WL(node)) {
        auto* panel=static_cast<Cleanup_Panel_WL*>(node->Definition);
        Destroy_Cleanup_Large_WL(panel->Components[0]);Destroy_Cleanup_Large_WL(panel->Components[1]);
        for(int i=0;i<4;++i)Destroy_Cleanup_Button_WL(panel->Buttons[i]);
        if(panel->Items){for(std::int32_t i=0;i<panel->Count;++i)Destroy_Cleanup_Button_WL(panel->Items[i]);game_stl::Game_Delete(panel->Items,0);}
        for(int i=0;i<3;++i)Destroy_Cleanup_Button_WL(panel->OtherButtons[i]);game_stl::Game_Delete(panel,0x58);
    }
    Clear_Cleanup_Map_WL(s->Panels);
    for(std::int32_t i=0;i<s->Objects.Count;++i) {
        void* object=static_cast<void**>(s->Objects.Data)[i];
        // signature from call site 14030309e: rcx object; slot 19, ignored return.
        using Fn=void(*)(void*);(*static_cast<Fn**>(object))[19](object);
    }
    s->Objects.Count=0;s->ObjectFlags=0;s->ActiveComponent=nullptr;leaf_er::Release_Owned_Pair_Entry(s);
    for(std::int32_t i=0;i<s->ButtonReferences.Count;++i)Destroy_Cleanup_Button_WL(*static_cast<void***>(s->ButtonReferences.Data)[i]);
    Free_Cleanup_Array_WL(s->ButtonReferences);s->ComponentCount=0;
    for(std::int32_t i=0;i<s->ComponentRecords.Count;++i) {
        void* object=static_cast<Cleanup_Record_WL*>(s->ComponentRecords.Data)[i].Component;
        if(object){ButtonComponent_Destroy_PS(object);game_stl::Game_Delete(object,0x600);}
    }
    s->ComponentRecords.Count=0;s->CurrentSelection=nullptr;
    if(s->Attached) {
        void* manager=*engine::modes::Manager_Field<void*,0x38>();
        if(manager) {
            // signature from call site 1403031da: rcx manager; slot 32 returns RAX pointer.
            using Get=void*(*)(void*);void* attach=(*static_cast<Get**>(manager))[32](manager);
            // signature from call site 1403031ed: rcx interface, rdx object; slot 6 (r8 is table scratch).
            using Detach=void(*)(void*,void*);(*static_cast<Detach**>(attach))[6](attach,s->AttachedObject);
            Set_Flag_Pair(s->AttachedObject,1);leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(s->AttachedObject),0);s->Attached=0;
        }
    }
    Reset_Owner_And_Storage_QE(engine::tutorial::Field<void>(0x0));s->OtherComponent=nullptr;s->StorageReset=1;Free_Cleanup_Array_WL(s->OwnedStorage);
    for(auto& slot:s->BaseSlots)if(slot){Destroy_Cleanup_Base_WL(slot);slot=nullptr;}
    if(s->BaseComponent){Destroy_Cleanup_Base_WL(s->BaseComponent);s->BaseComponent=nullptr;}
    s->Selecting=0;s->Selection=nullptr;s->SelectionValue=0;s->SelectionFlag=0;s->SelectionExtraFlag=0;s->SelectionIndex=0;
    for(std::int32_t i=0;i<s->BaseComponents.Count;++i)Destroy_Cleanup_Base_WL(static_cast<void**>(s->BaseComponents.Data)[i]);
    s->BaseComponents.Count=0;
    if(s->MovieActive) {
        if(*engine::video::Field<void*,0x140b30690>())Stop_Movie_Rendering_RN();
        Remove_From_Six_Render_Lists_CE(s->RenderLists,s->MovieChild);s->MovieActive=0;s->MovieFlag=0;Resize_String_UA(&s->MovieName,0,0);
    }
    s->MovieFlags=0;Resize_String_UA(&s->MovieName,0,0);s->StatusFlags=0;s->Status=0;Clear_Entries_Delete_V_Entry(s);
    for(auto& button:s->Buttons)if(button){Destroy_Cleanup_Button_WL(button);button=nullptr;}
    void* base=s->OtherBaseComponent;s->OtherSelecting=0;s->OtherSelection=nullptr;
    if(base){Destroy_Cleanup_Base_WL(base);s->OtherBaseComponent=nullptr;}
    const bool reset=s->Mode!=1;
    s->ComponentFlags=0;s->ComponentFlag=0;s->PendingObject=nullptr;s->CurrentSelection=nullptr;
    if(reset) {
        s->Mode=1;
        for(const std::int32_t id:{0x26d,0x26a}) {
            auto* button=reinterpret_cast<Cleanup_Button_WL*>(leaf_c::Global_Table72_Value(id));
            if(button) {
                auto* table=button->Vtable;button->Flags&=0xef;button->OtherValue=0;button->Value=0;
                // signature from call sites 140303528 / 140303558: rcx button, rdx table is scratch; slot 19.
                using Fn=void(*)(void*);reinterpret_cast<Fn>(table[19])(button);
            }
        }
        Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>());Resume_Ready_Samples(audio::Primary_Audio_Field<void,0x68>());Resume_Streams_After_Pause_BW(audio::Primary_Audio_Field<void,0xf40>());
        Decrement_Count_Clamped(audio::Speech_Field<void,0x0>());Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio()));
    }
    s->FinalFlags=0;s->FinalFlag=0;
}
REIMPL_REPLACE(0x1403027d0,leaf::Reset_Interface_Resources_WL);
}

namespace engine::ai {
bool Galactic_Player_Callback_666de0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Enemy_Default_Token_WL(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_667120(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Recharge_Time_WL(p,in,const_cast<double*>(out)))!=0;}
}
