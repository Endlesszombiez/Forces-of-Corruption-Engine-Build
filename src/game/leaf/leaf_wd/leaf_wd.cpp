#include "game/foundation/completion_callbacks.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include "game/foundation/reference_fixups.hpp"
#include <memory>
#include "game/ai/perception_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/window_state.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/target_location_reference.hpp"
#include "game/simulation/target_randomization.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/render/query_segment.hpp"
#include "game/leaf/leaf_ai/partner_limit.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ui/component_text.hpp"
#include "game/ui/component_tables.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/gameobject/object_search.hpp"
#include <stdexcept>
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/font_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown; recovered from the assigned x64 routines.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
namespace {
#define CHECK(T,F,O) static_assert(offsetof(T,F)==O)
struct Listbox { std::uint8_t Pad[0x98]; std::int32_t First; std::uint8_t Pad9c[0xfc]; std::int32_t Count; };
CHECK(Listbox,First,0x98); CHECK(Listbox,Count,0x198);
struct Player { std::uint8_t Pad[0xc6]; std::uint8_t Ready; std::uint8_t Tail[0x111]; };
CHECK(Player,Ready,0xc6); static_assert(sizeof(Player)==0x1d8);
struct Players { void* Unknown; Player* Data; std::int32_t Count; };
CHECK(Players,Data,8); CHECK(Players,Count,0x10);
struct Broadcaster { std::uint8_t Pad[0x38]; game_stl::WString Game; };
CHECK(Broadcaster,Game,0x38);
struct Particle_Type { std::uint8_t Pad[0x1107]; std::uint8_t Update; };
CHECK(Particle_Type,Update,0x1107);
struct Particle { std::uint8_t Pad[0x118]; Particle_Type* Type; };
CHECK(Particle,Type,0x118);
struct Particle_Manager { std::uint8_t Pad[0xc8]; std::uint8_t Suppress; std::uint8_t Padc9[7]; Particle** First; Particle** Last; };
CHECK(Particle_Manager,Suppress,0xc8); CHECK(Particle_Manager,First,0xd0); CHECK(Particle_Manager,Last,0xd8);
struct Tracking { void* Vtable; std::uint8_t Pad[0x48]; game_stl::Vector<void*> Items; };
CHECK(Tracking,Items,0x50);
struct Type { std::uint8_t Pad[0x1688]; std::uint32_t Index; };
CHECK(Type,Index,0x1688);
struct Locomotion { std::uint8_t Pad[0x2a8]; std::uint32_t Mode; };
CHECK(Locomotion,Mode,0x2a8);
struct Spatial_Object { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x24]; Locomotion* Movement; std::uint8_t Padb0[0x1e8]; Type* ObjectType; std::uint8_t Pad2a0[0x101]; std::uint8_t Flags; };
CHECK(Spatial_Object,Position,0x78); CHECK(Spatial_Object,Movement,0xa8); CHECK(Spatial_Object,ObjectType,0x298); CHECK(Spatial_Object,Flags,0x3a1);
// Constructor 0x140440be0 writes through +0xac; frame reserves 0xb0 bytes.
struct Spatial_Query { std::uint8_t Pad[0x20]; std::uint32_t State; float Position[3]; std::uint8_t Pad30[0x18]; float Radius; std::uint8_t Pad4c[0x12]; std::uint8_t Flag5e, Flag5f; std::uint8_t Pad60[0x48]; std::uint32_t Index; std::uint8_t Tail[4]; };
CHECK(Spatial_Query,State,0x20); CHECK(Spatial_Query,Position,0x24); CHECK(Spatial_Query,Radius,0x48); CHECK(Spatial_Query,Flag5e,0x5e); CHECK(Spatial_Query,Flag5f,0x5f); CHECK(Spatial_Query,Index,0xa8); static_assert(sizeof(Spatial_Query)==0xb0);
}
namespace leaf {
std::uintptr_t Get_Global_Lua_Forward_WD(void* self,void* script,void* args) { return Get_Global_Lua_Value_WB(self,script,args); }
REIMPL_REPLACE(0x140254d70,leaf::Get_Global_Lua_Forward_WD);
void Preload_Shader_Patterns_WD() {
    // RIP targets checked: 0x14081b230="*.fx", 0x14081b238="*.fxo".
    Preload_Shader_Pattern_VX("*.fx");
    Preload_Shader_Pattern_VX("*.fxo");
}
REIMPL_REPLACE(0x14018a850,leaf::Preload_Shader_Patterns_WD);
void Set_Listbox_First_Row_WD(void* object,std::int32_t index) {
    auto* self=static_cast<Listbox*>(object);
    if(index>=self->Count)return;
    self->First=index; Update_List_Row_Rendering_VD(self); Refresh_Listbox_Scrollbar_OU(self);
}
REIMPL_REPLACE(0x1401d1760,leaf::Set_Listbox_First_Row_WD);
void Print_Diagnostic_Node_WD(void* self) {
    game_stl::String text;
    // AIGoalTargetPerceptionNodeClass and related diagnostic nodes, slot 4.
    // signature from call site 0x1404dbf8e: rcx=self, rdx=32-byte string output.
    using Format=void*(*)(void*,void*);
    auto* result=(*reinterpret_cast<Format**>(self))[4](self,&text);
    auto* console=engine::ai::Get_Diagnostics_Manager();
    Append_Console_Line_UT(console,result);
    if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x1404dbf80,leaf::Print_Diagnostic_Node_WD);
bool All_Game_Players_Ready_WD(void* self) {
    game_stl::WString name;
    void* copy=Copy_Construct_WString(&name,&static_cast<Broadcaster*>(self)->Game);
    auto* players=static_cast<Players*>(Get_Players_In_Game_VT(self,copy));
    const auto count=players->Count;
    for(std::int32_t i=0;i<count;++i)if(!players->Data[i].Ready)return false;
    return true;
}
REIMPL_REPLACE(0x140336260,leaf::All_Game_Players_Ready_WD);
void Begin_Enabled_Particle_Updates_WD(void* object,const float* delta) {
    auto* self=static_cast<Particle_Manager*>(object);
    // IAT 0x1407fd358 is GetCurrentThreadId; RIP globals checked against next instructions.
    if((*reimpl::at<decltype(&::GetCurrentThreadId)>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return;
    if(!*engine::graphics::Particle_Override_Field() && self->Suppress)return;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(self->Last-self->First);++i) {
        auto* particle=self->First[i]; if(particle->Type->Update)Begin_Particle_Update_WB(particle,*delta);
    }
}
REIMPL_REPLACE(0x140174ac0,leaf::Begin_Enabled_Particle_Updates_WD);
void* Delete_Object_Tracking_WD(void* object,std::uint32_t flags) {return engine::modes::tracking::Delete(object,flags);}
REIMPL_REPLACE(0x140537d70,leaf::Delete_Object_Tracking_WD);
bool Is_Ring_Position_Unchanged_WD(void* object) {
    auto* self=static_cast<Spatial_Object*>(object);
    if(!self || (self->Flags&0x40))return false;
    if(!self->Movement || !self->Movement->Mode)return true;
    Spatial_Query query;
    Construct_Spatial_State_KL(&query,self);
    query.State=1; for(int i=0;i<3;++i)query.Position[i]=self->Position[i];
    query.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),self);
    query.Flag5e=0;query.Index=self->ObjectType->Index;query.Flag5f=1;
    Reset_Movement_Previews_UT(&query);
    float output[3];Find_Ring_Position_NR(Get_Singleton_Token_TY(),&query,output);
    const bool same=output[0]==self->Position[0] && output[1]==self->Position[1] && output[2]==self->Position[2];
    Destroy_Path_Storage_UP(&query);return same;
}
REIMPL_REPLACE(0x1404432d0,leaf::Is_Ring_Position_Unchanged_WD);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/lua/script/lua_script.hpp"
namespace {
// ObjectTrackingSystemClass constructor fields, 0x140537b30.
struct Track_Node { Track_Node* Next; Track_Node* Prev; std::uint8_t Value[0x10]; };
CHECK(Track_Node,Next,0);CHECK(Track_Node,Prev,8);static_assert(sizeof(Track_Node)==0x20);
struct Track_Record { std::uint8_t Pad[0x30]; std::uint8_t Flag30,Flag31; };
CHECK(Track_Record,Flag30,0x30);CHECK(Track_Record,Flag31,0x31);
struct Track_Full { void* Vtable; void* Links; std::uint8_t Flag10,Pad11[3]; float Load; Track_Node* Head; std::uint64_t Count; game_stl::Vector<void*> Buckets; std::uint64_t Mask,Max; game_stl::Vector<void*> Items; std::uint32_t Value68; std::uint32_t Pair[2]; };
CHECK(Track_Full,Links,8);CHECK(Track_Full,Flag10,0x10);CHECK(Track_Full,Load,0x14);CHECK(Track_Full,Head,0x18);CHECK(Track_Full,Count,0x20);CHECK(Track_Full,Buckets,0x28);CHECK(Track_Full,Mask,0x40);CHECK(Track_Full,Max,0x48);CHECK(Track_Full,Items,0x50);CHECK(Track_Full,Value68,0x68);CHECK(Track_Full,Pair,0x6c);
struct Args { std::uint8_t Pad[0x10]; void** First; void** Last; };
CHECK(Args,First,0x10);CHECK(Args,Last,0x18);
struct Lua_Text { void* Vtable; std::uint64_t Ref; game_stl::String Text; };
CHECK(Lua_Text,Text,0x10);
struct Type_Link { void* Info; Type_Link* Parent; };
CHECK(Type_Link,Parent,8);
// signature from call sites 0x1406970df / 0x1406a8101: only rcx defined.
Lua_Text* String_Value_WD(void* value) {
    if(!value)return nullptr;
    using GetType=Type_Link*(*)(void*);
    for(auto* t=(*reinterpret_cast<GetType**>(value))[4](value);t;t=t->Parent)
        if(engine::lua::Type_Matches(t,0x140a157d0))return static_cast<Lua_Text*>(value);
    return nullptr;
}
struct Game_Mode { std::uint8_t Pad[0x18]; void* Objects; };
CHECK(Game_Mode,Objects,0x18);
struct Pointer_Result { void* Pad; void** Data; std::int32_t Count; };
CHECK(Pointer_Result,Data,8);CHECK(Pointer_Result,Count,0x10);
struct Named_Component { void* Pad; void* Component; };
CHECK(Named_Component,Component,8);
struct Component { std::uint8_t Pad[0xa4]; std::int32_t Kind; std::uint8_t Pada8[0x20]; void* Model; };
CHECK(Component,Kind,0xa4);CHECK(Component,Model,0xc8);
struct Production_Type { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; void* Key; std::uint8_t Pad70[0x14]; std::uint32_t Index; };
CHECK(Production_Type,Id,0x4c);CHECK(Production_Type,Key,0x68);CHECK(Production_Type,Index,0x84);
struct Production_Node { std::uint8_t Pad[0x98]; Production_Type* Type; };
CHECK(Production_Node,Type,0x98);
struct Context_Inner { std::uint8_t Pad[0x40]; void* Interface; };
CHECK(Context_Inner,Interface,0x40);
struct Context { std::uint8_t Pad[0x58]; Context_Inner* Inner; };
CHECK(Context,Inner,0x58);
}
namespace leaf {
void* Construct_Object_Tracking_WD(void* object) {return engine::modes::tracking::Construct(object);}
REIMPL_REPLACE(0x140537b30,leaf::Construct_Object_Tracking_WD);
void* Find_Planet_WD(void* self,void* script,void* arguments) {
    auto* args=static_cast<Args*>(arguments);
    if((reinterpret_cast<std::uintptr_t>(args->Last)-reinterpret_cast<std::uintptr_t>(args->First))&~std::uintptr_t{7}) {
        auto* value=String_Value_WD(*args->First);
        if(value) {
            auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),value->Text.c_str());
            if(!type)return nullptr;
            auto* mode=*engine::modes::Manager_Field<Game_Mode*,0x38>();
            auto* found=static_cast<Pointer_Result*>(Find_First_Object_By_Type(mode->Objects,type));
            if(!found->Count || !*found->Data)return nullptr;
            void* wrapped=Wrap_Game_Object_RP(*found->Data,script,1);
            return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(wrapped));
        }
        Script_Error_VR(script,"FindPlanet -- Parameter 1 is not a valid string");
    } else Script_Error_VR(script,"FindPlanet -- No planet name set");
    return nullptr;
}
REIMPL_REPLACE(0x1406970a0,leaf::Find_Planet_WD);
std::uint32_t Stop_GUI_Component_Animation_WD(void*,void* script,void* arguments) {
    auto* args=static_cast<Args*>(arguments);auto count=args->Last-args->First;
    if(count!=1){Script_Error_VR(script,reimpl::at<char>(0x1408bc0e0),count);return 0;}
    auto* value=String_Value_WD(*args->First);
    if(!value){Script_Error_VR(script,reimpl::at<char>(0x1408bc130));return 0;}
    // signature from call site 0x1406a8155: rcx only (LuaVar add-reference slot 0).
    using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(value))[0](value);
    auto* entry=reimpl::original<Named_Component*(*)(const char*)>(0x140347b70)(value->Text.c_str());
    const char* error=nullptr;
    if(!entry || !entry->Component)error=reimpl::at<char>(0x1408bc180);
    else {
        auto* component=static_cast<Component*>(entry->Component);
        if(component->Kind)error=reimpl::at<char>(0x1408bc1c0);
        else if(!component->Model)error=reimpl::at<char>(0x1408bc1f8);
        else {
            auto frame=Model_Get_Animation_Frame_Count_LX(component->Model)-1;
            float time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            Set_Animation_Frame_Integer_ML(component->Model,static_cast<std::int32_t>(frame),time);
        }
    }
    if(error)Script_Error_VR(script,error);
    // signature from call site 0x1406a813a: rcx only, LuaVar release slot 1.
    (*reinterpret_cast<Ref**>(value))[1](value);return 0;
}
REIMPL_REPLACE(0x1406a80b0,leaf::Stop_GUI_Component_Animation_WD);
bool Can_Produce_Next_Type_WD(void* object,void* context,double* result) {
    auto* self=static_cast<Production_Node*>(object);if(!self->Type)return false;
    auto* type=reimpl::original<void*(*)(void*,std::int32_t,void*)>(0x140408040)(foundation::Type_Directory_Field<void,0x0>(),self->Type->Index+1,self->Type->Key);
    if(type) {
        void* interface=static_cast<Context*>(context)->Inner->Interface;if(!interface)return false;
        // signature from call site 0x140667a0e: rcx receiver; rdx is vtable scratch.
        using GetList=game_stl::Vector<void*>*(*)(void*);
        auto* list=(*reinterpret_cast<GetList**>(interface))[8](interface);
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Last-list->First);++i) {
            // signature from call site 0x140667a37: only rcx is defined.
            using Get=void*(*)(void*);void* item=list->First[i];void* owner=(*reinterpret_cast<Get**>(item))[6](item);if(!owner)continue;
            // signature from call site 0x140667a51: rcx=owner, edx=6; r8 is vtable scratch.
            using GetInterface=void*(*)(void*,std::uint32_t);
            void* production=(*reinterpret_cast<GetInterface**>(owner))[2](owner,6);if(!production)continue;
            std::int32_t id=0;bool match=false;
            for(std::int32_t slot=0;slot<2;++slot)if(Get_First_Recharge_Entry_BU(production,owner,slot,nullptr,nullptr,&id)==type){match=true;break;}
            if((match && id==self->Type->Id) || Can_Produce_Type_WC(self->Type,type,owner,0,1,nullptr,nullptr)){*result=1.0;return true;}
        }
    }
    *result=0.0;return true;
}
REIMPL_REPLACE(0x1406679a0,leaf::Can_Produce_Next_Type_WD);
}

#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include <intrin.h>
#include <cwchar>
namespace {
void Guard_WD(std::uintptr_t address,std::uintptr_t destructor) {
    auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    struct TLS { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };CHECK(TLS,Epoch,0xd4);
    auto epoch=reinterpret_cast<TLS*>(blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)])->Epoch;
    auto* guard=reimpl::at<std::int32_t>(address);
    if(*guard>epoch){reimpl::call<void>(0x14076a054,guard);if(*guard==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));reimpl::call<void>(0x140769ff4,guard);}}
}
void Append_Dword_WD(game_stl::Vector<std::uint32_t>* vector,const std::uint32_t* value) {
    if(vector->Last==vector->End)leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,value);
    else *vector->Last++=*value;
}
struct Eval_Query { std::uint8_t Bindings[0x58]; void* Context; std::uint32_t* First; std::uint32_t* Last; std::uint64_t Zero; };
CHECK(Eval_Query,Context,0x58);CHECK(Eval_Query,First,0x60);CHECK(Eval_Query,Last,0x68);CHECK(Eval_Query,Zero,0x70);static_assert(sizeof(Eval_Query)==0x78);
struct Attack_Ability { std::uint8_t Pad[0x20]; std::int32_t Id; std::uint8_t Pad24[0x28]; std::uint8_t Active,Mode; };
CHECK(Attack_Ability,Id,0x20);CHECK(Attack_Ability,Active,0x4c);CHECK(Attack_Ability,Mode,0x4d);
struct Attack_Entry { std::uint8_t Pad[0x20]; Attack_Ability* Ability; float Timer; };
CHECK(Attack_Entry,Ability,0x20);CHECK(Attack_Entry,Timer,0x28);
struct Attack_State { std::uint8_t Pad[0x280]; void* Target; std::int32_t Index; };
CHECK(Attack_State,Target,0x280);CHECK(Attack_State,Index,0x288);
struct Attack_Object { std::uint8_t Pad[0xf0]; void* Ratio; std::uint8_t Padf8[8]; Attack_State* State; };
CHECK(Attack_Object,Ratio,0xf0);CHECK(Attack_Object,State,0x100);
struct Attack_Self { void* Vtable; std::uint8_t Pad[0x10]; std::string Key; };
CHECK(Attack_Self,Key,0x18);
struct Id_Entry { std::uint8_t Pad[0x10]; std::uint32_t Id; };
CHECK(Id_Entry,Id,0x10);
struct Sized_List { Id_Entry** First; std::uint64_t Count; };
CHECK(Sized_List,First,0);CHECK(Sized_List,Count,8);
struct Fire_Object { std::uint8_t Pad[0x348]; std::uint8_t Kind; };
CHECK(Fire_Object,Kind,0x348);
struct Fire_Wrapper { std::uint8_t Pad[0x60]; Fire_Object* Object; };
CHECK(Fire_Wrapper,Object,0x60);
struct Lua_Boolean { std::uint8_t Pad[0x10]; std::uint8_t Value; };
CHECK(Lua_Boolean,Value,0x10);
// signature from call sites in 0x14057ee20: rcx receiver, edx interface id.
void* Fire_Interface_WD(void* object,std::uint32_t id) {using F=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<F**>(object))[2](object,id);}
void Ref_WD(void* object,std::size_t slot) {using F=void(*)(void*);(*reinterpret_cast<F**>(object))[slot](object);}
void Change_Fire_WD(void* object,const Lua_Boolean* value) {
    void* primary=Fire_Interface_WD(object,9);void* secondary=Fire_Interface_WD(object,10);
    if(value->Value)leaf::Clear_Byte_6c_For_Kinds_5_To_10_Entry(object);
    else reimpl::original<void(*)(void*)>(0x140393b20)(object);
    // signature from call sites 0x14057ef56/67/7f/90 and 0x14057eff1/...:
    // only rcx defined, slots 24 (prevent) / 23 (allow), return ignored.
    const std::size_t slot=value->Value?24:23;if(primary)Ref_WD(primary,slot);if(secondary)Ref_WD(secondary,slot);
}
struct Lua_Pair { void* Key; void* Value; };
CHECK(Lua_Pair,Key,0);CHECK(Lua_Pair,Value,8);
struct Lua_Tree_Node { Lua_Tree_Node *Left,*Parent,*Right; std::uint8_t Color,Nil,Pad[6]; Lua_Pair Pair; };
CHECK(Lua_Tree_Node,Left,0);CHECK(Lua_Tree_Node,Parent,8);CHECK(Lua_Tree_Node,Right,0x10);CHECK(Lua_Tree_Node,Color,0x18);CHECK(Lua_Tree_Node,Nil,0x19);CHECK(Lua_Tree_Node,Pair,0x20);static_assert(sizeof(Lua_Tree_Node)==0x30);
struct Lua_Map { std::uint8_t Pad[0x10]; Lua_Tree_Node* Head; std::uint64_t Count; };
CHECK(Lua_Map,Head,0x10);CHECK(Lua_Map,Count,0x18);
struct Pending_Pairs { Lua_Map* Owner; game_stl::Vector<Lua_Pair> Pairs; };
CHECK(Pending_Pairs,Owner,0);CHECK(Pending_Pairs,Pairs,8);
struct Tree_Location { Lua_Tree_Node* Parent; std::uint32_t Left; std::uint32_t Pad; };
CHECK(Tree_Location,Parent,0);CHECK(Tree_Location,Left,8);
struct Label_Owner { std::uint8_t Pad[0x211c]; std::uint32_t Mode; };
CHECK(Label_Owner,Mode,0x211c);
}
namespace leaf {
void Update_Attack_Target_WD(void* object,void* target) {
    if(!target)return;auto* self=static_cast<Attack_Self*>(object);auto* unit=static_cast<Attack_Object*>(target);auto* state=unit->State;if(!state)return;
    auto* entries=static_cast<Sized_List*>(Find_Crc_Keyed_Entry(state,self->Key));void* related=nullptr;
    if(entries->Count)related=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_Mode*,0x38>())->Objects,(*entries->First)->Id);
    using Fallback=void(*)(void*,void*,void*);using Test=bool(*)(void*,void*);
    // signature from call sites 0x140706938 (rcx,rdx) and 0x14070694b (rcx,rdx,r8).
    if(!Is_Unit_Ability_Enabled_VU(unit,0x22,1)||!Can_Perform_Object_Action_VN(unit,0x22,0,0)||
       (static_cast<Attack_Object*>(related)->Ratio && ::leaf::Ratio_104_Below_Limit_Entry(static_cast<Attack_Object*>(related)->Ratio))) {
        (*reinterpret_cast<Fallback**>(self))[31](self,unit,related);return;
    }
    std::uint32_t index=0xffffffffu;void* attached=Find_Attached_Target_BQ(unit,&index);
    if(attached==state->Target && (state->Index==-1 || index==static_cast<std::uint32_t>(state->Index)))return;
    if(!(*reinterpret_cast<Test**>(self))[5](self,unit)){(*reinterpret_cast<Fallback**>(self))[31](self,unit,related);return;}
    std::int32_t id=0;
    if(state->Index>=0) {
        auto* entry=static_cast<Attack_Entry*>(Vector_Element_Or_Null(state->Target,state->Index));
        if(entry) {
            auto* ability=entry->Ability;
            if(!ability->Active || (ability && ability->Mode==1 && 0.0f>=entry->Timer))state->Index=-1;
            else id=ability->Id;
        }
    }
    Dispatch_Attack_WB(unit,state->Target,id,1,0,0xffffffffu,0);
}
REIMPL_REPLACE(0x140706850,leaf::Update_Attack_Target_WD);
std::uint32_t Evaluate_Guarded_Ratio_WD(void* object,void* context,double* output) {
    if(!static_cast<Production_Node*>(object)->Type)return 0;
    auto* denominator=&engine::ai::Perception_Dword_Scratch(0x140b3b0e8);
    if(denominator->Last-denominator->First)denominator->Last=denominator->First;
    Append_Dword_WD(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());Append_Dword_WD(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
    auto* numerator=&engine::ai::Perception_Dword_Scratch(0x140b3b108);
    if(numerator->Last-numerator->First)numerator->Last=numerator->First;
    Append_Dword_WD(numerator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Dword_WD(numerator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
    void* interface=static_cast<Context*>(context)->Inner->Interface;if(!interface)return 0;
    return Evaluate_Ratio_WB(interface,context,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator));
}
REIMPL_REPLACE(0x140732d00,leaf::Evaluate_Guarded_Ratio_WD);
bool Evaluate_Relative_Production_WD(void* object,void* context,double* output) {
    auto* self=static_cast<Production_Node*>(object);if(!self->Type)return false;
    auto* inner=static_cast<Context*>(context)->Inner;if(!inner->Interface)return false;
    // signature from call site 0x14065c937: rcx=interface, no other defined argument.
    using GetList=game_stl::Vector<void*>*(*)(void*);
    auto* list=(*reinterpret_cast<GetList**>(inner->Interface))[8](inner->Interface);
    Guard_WD(0x140b39a68,0x1407f6910);auto* keys=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b39a50);
    if(keys->Last-keys->First)keys->Last=keys->First;Append_Dword_WD(keys,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d10>());
    double maximum=0;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Last-list->First);++i) {
        double value=0;Eval_Query query;auto* saved=static_cast<Context*>(context)->Inner;
        Construct_Perception_Bindings_QF(&query);query.First=keys->First;query.Last=keys->Last;query.Context=saved;query.Zero=0;
        // signature from call sites 0x14065ca32 and 0x14065ca48: rcx; then rcx,rdx=query,r8=double output.
        using Get=void*(*)(void*);using Eval=bool(*)(void*,void*,double*);
        void* item=list->First[i];void* evaluator=(*reinterpret_cast<Get**>(item))[5](item);
        if(!(*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&query,&value)){Destroy_Perception_Bindings_VT(&query);return false;}
        // signature from call site 0x14065ca5a: rcx only, pointer result.
        item=list->First[i];if((*reinterpret_cast<Get**>(item))[6](item)==self->Type)*output=value;
        if(!(maximum>value))maximum=value;
        Destroy_Perception_Bindings_VT(&query);
    }
    if(maximum!=0)*output=*output/maximum;else *output=0;
    return true;
}
REIMPL_REPLACE(0x14065c8e0,leaf::Evaluate_Relative_Production_WD);
std::uint32_t Prevent_All_Fire_WD(void* object,void* script,void* arguments) {
    auto* self=static_cast<Fire_Wrapper*>(object);if(!self->Object)return 0;
    auto* args=static_cast<Args*>(arguments);auto count=args->Last-args->First;
    if(count!=1){Script_Error_VR(script,reimpl::at<char>(0x1408a04e0),count);return 0;}
    void* value=*args->First;bool valid=false;
    // signature from call site 0x14057ee73: rcx only, type-chain pointer result.
    if(value){using F=Type_Link*(*)(void*);for(auto* t=(*reinterpret_cast<F**>(value))[4](value);t;t=t->Parent)if(engine::lua::Type_Matches(t,0x140a157b0)){valid=true;break;}}
    if(!valid){Script_Error_VR(script,reimpl::at<char>(0x1408a0540));return 0;}
    Ref_WD(value,0);
    if(self->Object->Kind!=0xff) {
        void* members=Fire_Interface_WD(self->Object,0x16);
        if(!members){Ref_WD(value,1);return 0;}
        for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
            void* member=collision::Interface_Member_At(members,i);if(member)Change_Fire_WD(member,static_cast<Lua_Boolean*>(value));
        }
    }
    Change_Fire_WD(self->Object,static_cast<Lua_Boolean*>(value));Ref_WD(value,1);return 0;
}
REIMPL_REPLACE(0x14057ee20,leaf::Prevent_All_Fire_WD);
namespace {
// Save/load and both completion queues are serialized by the engine.
std::uint32_t pending_lua_maps=0;
void Apply_Pending_Lua_Pairs(void* object) {
    auto* self=static_cast<Pending_Pairs*>(object);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(self->Pairs.Last-self->Pairs.First);++i) {
        auto* map=self->Owner;auto* pair=self->Pairs.First+i;auto* source=pair;
        auto* candidate=map->Head;auto* node=candidate->Parent;Tree_Location location{node,0,0};
        while(!node->Nil){location.Parent=node;if(Value_Less_VV(&node->Pair,pair)){location.Left=0;node=node->Right;}else{candidate=node;location.Left=1;node=node->Left;}}
        if(candidate->Nil || Value_Less_VV(pair,&candidate->Pair)) {
            if(map->Count==0x555555555555555ull)leaf::Throw_Vector_Too_Long_RZ();
            auto* head=map->Head;node=static_cast<Lua_Tree_Node*>(game_stl::Game_New(0x30));node->Pair.Key=pair->Key;
            // signature from call site 0x14024b391: rcx=key, rdx is vtable scratch, return ignored.
            if(pair->Key)Ref_WD(pair->Key,0);
            node->Pair.Value=nullptr;node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Nil=0;
            candidate=static_cast<Lua_Tree_Node*>(Insert_Tree_Node_QI(&map->Head,&location,node));
        }
        if(candidate->Pair.Value!=source->Value) {
            // signature from call sites 0x14024b3e2/3f5: only rcx defined (smart-pointer release/add-reference).
            if(candidate->Pair.Value)Ref_WD(candidate->Pair.Value,1);
            candidate->Pair.Value=source->Value;if(source->Value)Ref_WD(source->Value,0);
        }
    }
}
void Release_Queued_Lua_Pairs(void* object) noexcept {
    Destroy_Pending_Lua_Pairs_WD(object);
    --pending_lua_maps;
}
}
std::uint32_t Pending_Lua_Map_Count_WD() noexcept { return pending_lua_maps; }
void Queue_Pending_Lua_Pairs_WD(void* object) {
    foundation::append_owned_completion_callback(foundation::reference_fixup_mode(),Apply_Pending_Lua_Pairs,
                                                  object,Release_Queued_Lua_Pairs);
    ++pending_lua_maps;
}
void Destroy_Pending_Lua_Pairs_WD(void* object) noexcept {
    auto* self=static_cast<Pending_Pairs*>(object);
    if(!self)return;
    auto& pairs=self->Pairs;
    if(pairs.First) {
        foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(pairs.First),
                                                         pairs.capacity()*sizeof(Lua_Pair));
        Tidy_Lua_Pairs_OJ(&pairs);
    }
    if(self->Owner)Ref_WD(self->Owner,1);
    game_stl::Game_Delete(self,sizeof(Pending_Pairs));
}
void Commit_Pending_Lua_Pairs_WD(void* object) {
    std::unique_ptr<void,decltype(&Destroy_Pending_Lua_Pairs_WD)> pending(object,Destroy_Pending_Lua_Pairs_WD);
    if(pending)Apply_Pending_Lua_Pairs(pending.get());
}
REIMPL_REPLACE(0x14024b290,leaf::Commit_Pending_Lua_Pairs_WD);
void Set_Comparison_Label_WD(void* owner,void* label,std::int32_t value,void* type,std::uint8_t bright,std::uint8_t flag) {
    wchar_t buffer[16];Format_Wide_Counted_IY(buffer,16,L"%d",value);
    game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    // signature from call site 0x14030a767: rcx=label, rdx=text, r8d=flag, r9d=0.
    using Text=void(*)(void*,void*,std::uint32_t,std::uint32_t);(*reinterpret_cast<Text**>(label))[41](label,&text,flag,0);
    auto mode=static_cast<Label_Owner*>(owner)->Mode;std::int32_t comparison=value;
    if(mode-2u>1)comparison=static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr));
    std::uint8_t r=0,g=0,b=0,a=255;const std::uint8_t intensity=bright?255:128;
    if(value==comparison){r=g=b=intensity;a=200;}else if(value<comparison)g=intensity;else r=intensity;
    // signature from call site 0x14030a808: four byte components, sixth byte flag.
    using Color=void(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t);(*reinterpret_cast<Color**>(label))[37](label,r,g,b,a,flag);
    float white[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
    // signature from call site 0x14030a832: rcx=label, rdx=four-float color.
    using Set=void(*)(void*,void*);(*reinterpret_cast<Set**>(label))[2](label,white);
    if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
}
REIMPL_REPLACE(0x14030a6d0,leaf::Set_Comparison_Label_WD);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cmath>
#include <cstring>
namespace {
struct Spread_Type { std::uint8_t Pad[0x500]; float Scale; };
CHECK(Spread_Type,Scale,0x500);
struct Spread_State { std::uint8_t Pad[0x14]; float Amount; };
CHECK(Spread_State,Amount,0x14);
struct Spread_Object { std::uint8_t Pad[0x230]; Spread_State* State; std::uint8_t Pad238[0x60]; Spread_Type* Type; std::uint8_t Pad2a0[0x84]; std::int32_t Index; std::uint8_t Pad328[0x62]; std::uint8_t Kind; };
CHECK(Spread_Object,State,0x230);CHECK(Spread_Object,Type,0x298);CHECK(Spread_Object,Index,0x324);CHECK(Spread_Object,Kind,0x38a);
struct Collision_State { std::uint8_t Pad[0x78]; std::uint32_t State,Mover,Retry; };
CHECK(Collision_State,State,0x78);CHECK(Collision_State,Mover,0x7c);CHECK(Collision_State,Retry,0x80);
struct Collision_Node { void* Vtable; Collision_State* State; };
CHECK(Collision_Node,State,8);
void Print_String_WD(const void* text){leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),text);}
struct Value_Type { std::uint8_t Pad[0x798]; float Multiplier; std::uint8_t Pad79c[0xeac]; std::uint64_t Mask; };
CHECK(Value_Type,Multiplier,0x798);CHECK(Value_Type,Mask,0x1648);
struct Value_Owner_Data { std::uint8_t Pad[0x3ac]; float Multiplier; };
CHECK(Value_Owner_Data,Multiplier,0x3ac);
struct Value_Owner { std::uint8_t Pad[0x68]; Value_Owner_Data* Data; };
CHECK(Value_Owner,Data,0x68);
struct Value_Attachment { std::uint8_t Pad[0x336]; std::uint8_t Kind; };
CHECK(Value_Attachment,Kind,0x336);
struct Value_Object { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x254]; Value_Attachment* Attachment; std::uint8_t Pad2b8[0xe8]; std::uint8_t Flags; };
CHECK(Value_Object,Owner,0x58);CHECK(Value_Object,Attachment,0x2b0);CHECK(Value_Object,Flags,0x3a0);
struct Value_Context_Inner { std::uint8_t Pad[0x50]; void* Value; };
CHECK(Value_Context_Inner,Value,0x50);
struct Value_Context { std::uint8_t Pad[0x58]; Value_Context_Inner* Inner; };
CHECK(Value_Context,Inner,0x58);
Value_Owner* Value_Player_WD(std::int32_t id) {return ::players::Native_Index_Lookup<Value_Owner*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
}
namespace leaf {
float* Randomize_Target_Position_WD(float* output,void* object,const float* source,const float* target,std::uint64_t mask,std::uint32_t category) {
    if(engine::simulation::Target_Randomization_Bypass_Flag()==1){for(int i=0;i<3;++i)output[i]=target[i];return output;}
    auto* self=static_cast<Spread_Object*>(object);float amount=Get_Ability_Cost_WA(self->Type,category,self);
    if(self->Kind!=0xff && self->State)amount=self->State->Amount;
    auto random=[](float x){return foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),-x,x);};
    if(amount>0) {
        float x=random(amount),y=random(amount),z=0;void* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t kind;
        // signature from call site 0x14054a074: rcx=mode, eax result.
        if(mode){using F=std::int32_t(*)(void*);kind=(*reinterpret_cast<F**>(mode))[28](mode);}else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(kind==2)z=random(amount);
        z=z+target[2];y=y+target[1];x=x+target[0];output[2]=z;output[1]=y;output[0]=x;return output;
    }
    if(mask) {
        amount=Blended_Mask_Value_RH(self->Type,mask,category,self);
        if(Front_Entry_Is_Type_3C(self->Type))if(void* type=Entry_Value_At_Or_Null(self->Type,self->Index)){float other=Blended_Mask_Value_RH(type,mask,category,self);if(!(amount>other))amount=other;}
        // comiss 0,amount; jb also takes the unordered path.
        if(!(0.0f>=amount)) {
            float dx=source[0]-target[0],dy=source[1]-target[1],dz=source[2]-target[2];
            float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
            float x=target[0],y=target[1],z=target[2];
            if(distance!=0){float spread=(distance*amount)/self->Type->Scale;x=x+random(spread);y=y+random(spread);z=z+random(spread);}
            output[2]=z;output[1]=y;output[0]=x;return output;
        }
    }
    for(int i=0;i<3;++i)output[i]=target[i];return output;
}
REIMPL_REPLACE(0x140549f80,leaf::Randomize_Target_Position_WD);
void Print_Collision_State_WD(void* object) {
    auto* self=static_cast<Collision_Node*>(object);Print_Collision_Diagnostics_VV(self);
    std::uint32_t state=self->State->State;
    if(state<=4) {
        // RIP literals checked from the next instruction; resolving counts its NUL.
        const std::uintptr_t addresses[]={0x1408b5170,0x1408b5530,0x1408b5208,0x1408b5218,0x1408b5230};
        const std::uint64_t sizes[]={11,16,15,19,22};
        game_stl::String line;line.Size=sizes[state];line.Capacity=(state==0||state==2)?15:31;
        char* destination=line.Buffer;if(line.Capacity==31){line.Pointer=static_cast<char*>(game_stl::Game_New(32));destination=line.Pointer;}
        std::memcpy(destination,reimpl::at<char>(addresses[state]),static_cast<std::size_t>(sizes[state]));destination[sizes[state]]=0;
        Print_String_WD(&line);game_stl::Tidy(&line);
    }
    game_stl::String text;game_stl::Construct_Empty(&text);text.Pointer=nullptr;
    Format_String_UA(&text,"Mover: %d",self->State->Mover);Print_String_WD(&text);
    if(self->State->State==4){Format_String_UA(&text,"Try again in: %d",self->State->Retry-*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());Print_String_WD(&text);}
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1406866f0,leaf::Print_Collision_State_WD);
bool Evaluate_Contained_Object_Value_WD(void* object,void* context,double* output) {
    auto* self=static_cast<Production_Node*>(object);void* source=self->Type;if(!source)return false;
    // signature from call site 0x1406daf68: rcx=source, edx=3, return ignored.
    using Query=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Query**>(source))[2](source,3);
    auto* objects=static_cast<Pointer_Result*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(self->Type));
    if(!objects->Count){*output=0;return true;}
    std::uint64_t mask=~std::uint64_t{0};Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
    void* input=static_cast<Value_Context*>(context)->Inner->Value;*output=0;
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* item=static_cast<Value_Object*>(objects->Data[i]);if(item->Flags&2)continue;
        // signature from call site 0x1406db021: rcx=self, rdx=item, r8=context value; AL tested.
        using Test=bool(*)(void*,void*,void*);if(!(*reinterpret_cast<Test**>(self))[11](self,item,input))continue;
        if(item->Attachment && item->Attachment->Kind!=0xff)continue;
        DynamicVectorClass<void*> contained;engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);contained.Vector=nullptr;contained.ActiveCount=0;contained.VectorMax=0;contained.IsAllocated=-1;
        Append_Contained_Objects_CF(item,&contained,1);
        for(std::int32_t j=0;j<contained.ActiveCount;++j) {
            auto* child=static_cast<Value_Object*>(contained.Vector[j]);if(!child)continue;
            auto* type=static_cast<Value_Type*>(GameObject_Get_Effective_Type_OV(child));if(!type)continue;
            auto* player=Value_Player_WD(child->Owner);if(!player || !player->Data)continue;
            player=Value_Player_WD(child->Owner);auto* data=player?player->Data:nullptr;
            if(data->Multiplier*type->Multiplier==0 || Slot2_Child_Or_Scaled_890(type,nullptr)==0)continue;
            if(mask && !(type->Mask&mask))continue;
            player=Value_Player_WD(child->Owner);data=player?player->Data:nullptr;
            float count=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr)));
            float ratio=Slot2_Child_Or_Scaled_890(type,nullptr);ratio=(count/ratio)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            *output=static_cast<double>((data->Multiplier*type->Multiplier)*ratio)+*output;
        }
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
        if(contained.Vector){if(contained.IsAllocated)::HeapFree(::GetProcessHeap(),0,contained.Vector);else game_stl::Game_Delete(contained.Vector,0);}
    }
    return true;
}
REIMPL_REPLACE(0x1406daf20,leaf::Evaluate_Contained_Object_Value_WD);
}

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/core/debug.hpp"
#include <limits>
namespace {
struct Conversion_Node { Conversion_Node* Next; Conversion_Node* Prev; std::uint8_t Value[0x28]; };
CHECK(Conversion_Node,Next,0);CHECK(Conversion_Node,Prev,8);static_assert(sizeof(Conversion_Node)==0x38);
struct Conversion_Map { std::uint8_t Flags,Pad[3];float Load;Conversion_Node* Head;std::uint64_t Count;game_stl::Vector<void*> Buckets;std::uint64_t Mask,Max; };
CHECK(Conversion_Map,Flags,0);CHECK(Conversion_Map,Load,4);CHECK(Conversion_Map,Head,8);CHECK(Conversion_Map,Count,0x10);CHECK(Conversion_Map,Buckets,0x18);CHECK(Conversion_Map,Mask,0x30);CHECK(Conversion_Map,Max,0x38);static_assert(sizeof(Conversion_Map)==0x40);
struct Conversion { void* Vtable; Conversion_Map Names,Values;std::uint64_t Extra; };
CHECK(Conversion,Names,8);CHECK(Conversion,Values,0x48);CHECK(Conversion,Extra,0x88);static_assert(sizeof(Conversion)==0x90);
void Construct_Conversion_Map_WD(Conversion_Map& map) {
    map.Load=0;map.Flags=0;map.Head=nullptr;map.Count=0;auto* head=static_cast<Conversion_Node*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;map.Head=head;
    map.Buckets={nullptr,nullptr,nullptr};map.Mask=7;map.Max=8;map.Load=1;leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(head));
}
struct Speech_Event { game_stl::String* Name;std::uint8_t Playing,Pad[3];std::uint32_t Value0c;std::int32_t Id,Value14; };
CHECK(Speech_Event,Name,0);CHECK(Speech_Event,Playing,8);CHECK(Speech_Event,Value0c,0xc);CHECK(Speech_Event,Id,0x10);CHECK(Speech_Event,Value14,0x14);static_assert(sizeof(Speech_Event)==0x18);
struct Speech_Manager { std::uint8_t Pad[0x60]; Speech_Event** First;Speech_Event** Last; };
CHECK(Speech_Manager,First,0x60);CHECK(Speech_Manager,Last,0x68);
struct Story_Mode { std::uint8_t Pad[0xa0];std::uint8_t Story[8]; };
CHECK(Story_Mode,Story,0xa0);
// Array cookie layout used by the original new[] allocation.
template<class T> struct Cookie_Array_WD { std::uint64_t Count; T Items[1]; };
std::uint64_t Array_Bytes_WD(std::uint64_t count,std::uint64_t stride) {
    if(count>(std::numeric_limits<std::uint64_t>::max()-8)/stride)return ~std::uint64_t{0};return count*stride+8;
}
struct Color_Player { std::uint8_t Pad[0x70];std::uint8_t Key[6];std::uint8_t Pad76[0x1a];std::uint32_t Color;std::uint8_t Tail[0x144]; };
CHECK(Color_Player,Key,0x70);CHECK(Color_Player,Color,0x90);static_assert(sizeof(Color_Player)==0x1d8);
struct Color_List { void* Vtable;Color_Player* Data;std::int32_t Count;std::uint32_t Flags; };
CHECK(Color_List,Data,8);CHECK(Color_List,Count,0x10);CHECK(Color_List,Flags,0x14);
struct Color_Mutex { HANDLE Handle;const char* Owner; };
CHECK(Color_Mutex,Handle,0);CHECK(Color_Mutex,Owner,8);
struct Color_Broadcaster { std::uint8_t Pad[0x38];game_stl::WString Game;std::uint8_t Pad58[0x90];Color_Player* Extra;std::int32_t Count;std::uint8_t Padf4[0x3c];Color_Mutex Mutex; };
CHECK(Color_Broadcaster,Game,0x38);CHECK(Color_Broadcaster,Extra,0xe8);CHECK(Color_Broadcaster,Count,0xf0);CHECK(Color_Broadcaster,Mutex,0x130);
struct Color_Local { std::uint8_t Pad[0xc4];std::uint8_t Enabled; };
CHECK(Color_Local,Enabled,0xc4);
}
namespace leaf {
void* Create_Space_Layer_Conversion_WD(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Space_Layer);}
REIMPL_REPLACE(0x1405e0c00,leaf::Create_Space_Layer_Conversion_WD);
void Kill_All_Active_Speech_WD(void* object,std::uint8_t callback) {
    audio::Clear_Speech_Queue(*static_cast<audio::Speech_Manager*>(object),callback);
}
REIMPL_REPLACE(0x140321830,leaf::Kill_All_Active_Speech_WD);
std::uint32_t Fix_Player_Color_Clash_WD(void* object,std::uint32_t requested,void* ignored,std::int32_t excluded) {
    auto* self=static_cast<Color_Broadcaster*>(object);std::uint8_t used[9]{};auto* local=static_cast<Color_Local*>(Get_Local_Player_Locked_BQ(self));if(!local)return requested;
    game_stl::WString name;auto* copy=Copy_Construct_WString(&name,&self->Game);auto* source=static_cast<Color_List*>(Get_Players_In_Game_VT(self,copy));
    auto flags=source->Flags;auto capacity=static_cast<std::int32_t>(flags<<1)>>1;Color_Player* data=nullptr;std::int32_t count=0;
    if(capacity) {
        auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if(flags&0x80000000u)data=static_cast<Color_Player*>((*reimpl::at<decltype(&::HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<decltype(&::GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,size*0x1d8));
        else {auto* raw=static_cast<Cookie_Array_WD<Color_Player>*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(Array_Bytes_WD(size,0x1d8)));if(raw){raw->Count=size;data=raw->Items;for(std::uint64_t i=0;i<size;++i)Construct_Internet_Player_UB(data+i);}}
        flags&=0x80000000u;count=source->Count;for(std::int32_t i=0;i<count;++i){Assign_Configuration_TR(data+i,source->Data+i);count=source->Count;}
    }
    std::uint32_t result=requested;
    if(requested<9) {
        if(local->Enabled) {
            auto* mutex=&self->Mutex;
            if((*reimpl::at<decltype(&::WaitForSingleObject)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==WAIT_OBJECT_0)mutex->Owner=reimpl::at<char>(0x14085eb50);
            else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<char>(0x14085eb50),mutex->Owner?mutex->Owner:"Unknown");
            for(std::int32_t i=0;i<count;++i){if(ignored){auto first=Hash_Six_Byte_Key_RY(data[i].Key);auto second=Hash_Six_Byte_Key_RY(static_cast<Color_Player*>(ignored)->Key);if(first==second)continue;}if(data[i].Color<9)used[data[i].Color]=1;}
            const auto extraCount=self->Count;for(std::int32_t i=0;i<extraCount;++i)if(i!=excluded && self->Extra[i].Color<9)used[self->Extra[i].Color]=1;
            const char* previous=mutex->Owner;mutex->Owner=nullptr;if(!(*reimpl::at<decltype(&::ReleaseMutex)>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle))Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",(*reimpl::at<decltype(&::GetLastError)>(reimpl::Import::KERNEL32_GetLastError))(),"RunDebugBuild",previous);
        }
        if(used[requested]==1)for(std::uint32_t i=0;i<9;++i)if(used[i]!=1){result=i;break;}
    }
    if(data){if(flags&0x80000000u)(*reimpl::at<decltype(&::HeapFree)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<decltype(&::GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,data);else leaf::Delete_Internet_Player_PC(data,3);}
    return result;
}
REIMPL_REPLACE(0x140334330,leaf::Fix_Player_Color_Clash_WD);
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
namespace {
// TextComponentClass, vtable 0x140863e70; constructor field writes.
struct Text_Config_WD { std::uint8_t Pad[0x2e8];std::uint32_t Dimensions[2];std::uint8_t Pad2f0[0x78];float Color[4];std::uint8_t Pad378[0x20];float Scale;std::uint8_t Pad39c[0x1c];std::int32_t FontSize;std::uint8_t Pad3bc[0x26];std::uint8_t Flags; };
CHECK(Text_Config_WD,Dimensions,0x2e8);CHECK(Text_Config_WD,Color,0x368);CHECK(Text_Config_WD,Scale,0x398);CHECK(Text_Config_WD,FontSize,0x3b8);CHECK(Text_Config_WD,Flags,0x3e2);
struct Text_Component_WD {
 void* Vtable;std::uint8_t Pad8[0x68];float BaseColor[4];Text_Config_WD* Config;std::uint8_t Pad88[0x34];std::uint32_t BaseValue;std::uint8_t Padc0[8];void* Link;std::uint64_t Valued0;std::uint8_t Padd8[0xc];float Color[4];std::int32_t Index;std::uint64_t Valuef8,Value100;float Scale;std::uint32_t Mode;std::uint8_t Pad110[4];std::uint8_t Enabled;std::uint8_t Pad115[3];void* Link118;std::uint64_t Value120;std::uint8_t Pad128[0xc];float Color134[4];std::uint8_t Pad144[4];std::uint64_t Value148,Value150;std::uint8_t Pad158[0xc];std::uint8_t Enabled164;std::uint8_t Pad165[3];void* Font;std::uint32_t Value170,Width,Height;std::uint8_t Flag17c,Flag17d,Flag17e,Flag17f;
};
CHECK(Text_Component_WD,BaseColor,0x70);CHECK(Text_Component_WD,Config,0x80);CHECK(Text_Component_WD,BaseValue,0xbc);CHECK(Text_Component_WD,Link,0xc8);CHECK(Text_Component_WD,Valued0,0xd0);CHECK(Text_Component_WD,Color,0xe4);CHECK(Text_Component_WD,Index,0xf4);CHECK(Text_Component_WD,Valuef8,0xf8);CHECK(Text_Component_WD,Value100,0x100);CHECK(Text_Component_WD,Scale,0x108);CHECK(Text_Component_WD,Mode,0x10c);CHECK(Text_Component_WD,Enabled,0x114);CHECK(Text_Component_WD,Link118,0x118);CHECK(Text_Component_WD,Value120,0x120);CHECK(Text_Component_WD,Color134,0x134);CHECK(Text_Component_WD,Value148,0x148);CHECK(Text_Component_WD,Value150,0x150);CHECK(Text_Component_WD,Enabled164,0x164);CHECK(Text_Component_WD,Font,0x168);CHECK(Text_Component_WD,Value170,0x170);CHECK(Text_Component_WD,Width,0x174);CHECK(Text_Component_WD,Height,0x178);CHECK(Text_Component_WD,Flag17c,0x17c);CHECK(Text_Component_WD,Flag17d,0x17d);CHECK(Text_Component_WD,Flag17e,0x17e);CHECK(Text_Component_WD,Flag17f,0x17f);
}
namespace leaf {
void* Construct_Text_Component_WD(void* object,void* owner) {
 auto* self=static_cast<Text_Component_WD*>(object);Construct_Base_Component_UA(self,owner);engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Text);
 self->Link=nullptr;self->Valued0=0;Float4_Set_One(self->Color);self->Enabled=1;self->Valuef8=0;self->Value100=0;self->Link118=nullptr;self->Value120=0;Float4_Set_One(self->Color134);self->Value148=0;self->Value150=0;self->Enabled164=1;self->Font=nullptr;self->Width=0;self->Height=0;self->Flag17c=0;self->Flag17f=1;self->Valued0=0;self->Mode=2;
 self->Scale=self->Config?self->Config->Scale:1.0f;self->Index=-1;self->Link=self;self->Link118=self;
 const float* color=self->Config?self->Config->Color:nullptr;std::memcpy(self->Color,color?color:self->BaseColor,16);
 engine::ui::Component_Font_Selection selection(self);
 engine::ui::Component_Fallback_Lease fallback(engine::config::Game_Constants_Field<void,0x4c0>(),*engine::config::Game_Constants_Field<std::int32_t,0x4e0>());
 if(selection.CStr()){self->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),selection.Name(),self->Config?self->Config->FontSize:0,1,0,0,1.0f);self->Flag17c=0;}
 self->Value170=self->BaseValue;
 // The original intentionally dereferences a null dimensions pointer here.
 auto* dimensions=self->Config?self->Config->Dimensions:nullptr;self->Width=dimensions[0];self->Height=dimensions[1];self->Flag17d=self->Config?((self->Config->Flags>>5)&1):0;self->Flag17e=self->Config?((self->Config->Flags>>6)&1):0;selection.Commit();fallback.Commit();return self;
}
REIMPL_REPLACE(0x14034a4b0,leaf::Construct_Text_Component_WD);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Ship_Context_WD {std::uint8_t Pad[0x28];void* Context;};CHECK(Ship_Context_WD,Context,0x28);
struct Ship_Mode_WD {std::uint8_t Pad[0x18];void* Objects;};CHECK(Ship_Mode_WD,Objects,0x18);
struct Ship_Type_WD {std::uint8_t Pad[0x65];std::uint8_t Ship;};CHECK(Ship_Type_WD,Ship,0x65);
struct Ship_Object_WD {std::uint8_t Pad[0x38];std::uint8_t Signal[0x260];Ship_Type_WD* Type;};CHECK(Ship_Object_WD,Signal,0x38);CHECK(Ship_Object_WD,Type,0x298);
struct Ship_Populator_WD {std::uint8_t Pad[0x28];Ship_Context_WD* Context;std::uint8_t Pad30[0xa0];std::uint8_t Listener[0x10];game_stl::Vector<void*> References;};CHECK(Ship_Populator_WD,Context,0x28);CHECK(Ship_Populator_WD,Listener,0xd0);CHECK(Ship_Populator_WD,References,0xe0);
struct Ship_Enum_WD {void* Vtable;std::uint8_t Pad[0x80];std::int32_t Last;};CHECK(Ship_Enum_WD,Last,0x88);
}
namespace leaf {
void Populate_Ship_Evaluators_WD(void* object) {
 auto* self=static_cast<Ship_Populator_WD*>(object);auto* mode=static_cast<Ship_Mode_WD*>(Find_Global_Child_SF(self->Context));if(!mode)return;
 float point[3]{};auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Objects,-1,-1,-1,point,0.0f,INT_MAX,-1));if(!objects)return;
 const std::int64_t count=objects->ActiveCount;for(std::int64_t i=0;i<count;++i){auto* item=static_cast<Ship_Object_WD*>(objects->Vector[i]);if(!item||!item->Type->Ship)continue;
 game_stl::String key;Construct_Object_Key_TZ(&key,item);auto* conversion=*reinterpret_cast<Ship_Enum_WD**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));std::int32_t id=-1;
 // signature from call site 0x1406ba421: rcx=conversion, rdx=key, r8=id output, AL tested; slot 4.
 using Find=bool(*)(void*,void*,std::int32_t*);if(!(*reinterpret_cast<Find**>(conversion))[4](conversion,&key,&id)){conversion=*reinterpret_cast<Ship_Enum_WD**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));id=conversion->Last+1;Register_Enum_Name_VU(conversion,id,&key);}
 auto* value=Create_Space_Ship_Evaluator_OT(self,item);Insert_Perception_Value_QQ(self,static_cast<std::uint32_t>(id),value);auto* signals=statics::Signal_Generator();Attach_Signal_If_Present_QP(signals,item->Signal,self->Listener,16);
 auto* reference=engine::ai::New_Target_Location_Reference(self,item);
 if(reference){
 // signature from call sites 0x1406ba4ac/4c7/4ed: only rcx=reference defined; slots 0 AddRef, 1 Release, return ignored.
 using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(reference))[0](reference);if(self->References.Last!=self->References.End){*self->References.Last=reference;(*reinterpret_cast<Ref**>(reference))[0](reference);++self->References.Last;}else Insert_Reference_SV(&self->References,self->References.Last,&reference);(*reinterpret_cast<Ref**>(reference))[1](reference);}
 game_stl::Tidy(&key);
 }
}
REIMPL_REPLACE(0x1406ba320,leaf::Populate_Ship_Evaluators_WD);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
namespace {
void Video_Key_WD(game_stl::String& key,std::uintptr_t address,std::uint64_t size) {
 key.Size=size;key.Capacity=size>15?31:15;if(size>15)key.Pointer=static_cast<char*>(game_stl::Game_New(32));std::memcpy(size>15?key.Pointer:key.Buffer,engine::ui::Video_Options_Text(address),size+1);
}
}
namespace leaf {
void Initialize_Video_Options_WD() {
 if(engine::ui::Video_Options().Active==1)return;
 auto* manager=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=&engine::ui::Video_Options().Id;game_stl::String key;
 Video_Key_WD(key,0x140818b30,24);*dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(manager,&key,reinterpret_cast<void*>(&leaf::Handle_Video_Options_Event_ACP),0,1,1.0f,1));game_stl::Tidy(&key);
 engine::ui::Video_Options().Initial_Windowed=leaf::Is_Render_Windowed();
 Video_Key_WD(key,0x140818b50,17);Dispatch_Gadget_Flag22_BS(manager,*dialog,reinterpret_cast<const std::string*>(&key),engine::ui::Video_Options().Initial_Windowed);game_stl::Tidy(&key);
 Video_Key_WD(key,0x140818b68,17);auto vsync=engine::graphics::Vsync_Enabled();Dispatch_Gadget_Flag22_BS(manager,*dialog,reinterpret_cast<const std::string*>(&key),vsync);game_stl::Tidy(&key);
 Video_Key_WD(key,0x140818b80,18);auto* cursor=engine::input::Get_Cursor_Manager();auto hardware=::tiny::Get_Byte_Field<0x10ba>(cursor);Dispatch_Gadget_Flag22_BS(manager,*dialog,reinterpret_cast<const std::string*>(&key),static_cast<std::uint8_t>(hardware));game_stl::Tidy(&key);
 Video_Key_WD(key,0x1407ffb28,23);Set_Gadget_Visible_NY(manager,*dialog,reinterpret_cast<const std::string*>(&key),0);game_stl::Tidy(&key);
 Video_Key_WD(key,0x140818b98,14);auto wide=player_profile::Widescreen();Dispatch_Gadget_Flag22_BS(manager,*dialog,reinterpret_cast<const std::string*>(&key),static_cast<std::uint8_t>(wide));game_stl::Tidy(&key);
 engine::ui::Set_Dialog_Dirty(manager,*dialog,1);
 std::uint32_t count=0;engine::ui::Video_Options().Resolutions=engine::ui::Collect_Video_Resolutions(reinterpret_cast<std::int32_t*>(&count));engine::ui::Video_Options().Resolution_Count=count;Populate_Resolution_Options_TP();
 std::uint32_t level;std::uint8_t settings[0x30];Get_Graphics_Detail_VZ(&level,settings);Populate_Video_Options_TM(static_cast<std::int32_t>(level),settings,0);engine::ui::Video_Options().Saved_Gamma=player_profile::Gamma();
 engine::ui::Video_Options().Detail_Dirty=0;engine::ui::Video_Options().Apply_Dirty=0;Video_Key_WD(key,0x140804558,9);Invoke_Named_Control_Slot12_RD(manager,*dialog,reinterpret_cast<const std::string*>(&key));game_stl::Tidy(&key);Update_Video_Option_Controls_TF();
 engine::ui::Video_Options().Active=1;engine::ui::Video_Options().Close_After_Confirm=0;engine::ui::Video_Options().Revert_Requested=0;engine::ui::Video_Options().Confirm_Pending=0;
}
REIMPL_REPLACE(0x140126fd0,leaf::Initialize_Video_Options_WD);
}

namespace leaf {
bool Evaluate_Group_Relative_Production_WD(void* object,void* context,double* output) {
 auto* self=static_cast<Production_Node*>(object);if(!self->Type)return false;auto* inner=static_cast<Context*>(context)->Inner;if(!inner->Interface)return false;
 // signature from call site 0x14065d29e: rcx only, slot 8 returns vector pointer.
 using GetList=game_stl::Vector<void*>*(*)(void*);auto* list=(*reinterpret_cast<GetList**>(inner->Interface))[8](inner->Interface);
 // signature from call site 0x14065d2b3: rcx=node type, edx=3; slot 2 returns pointer.
 using Interface=void*(*)(void*,std::uint32_t);void* owner=(*reinterpret_cast<Interface**>(self->Type))[2](self->Type,3);
 Guard_WD(0x140b39a88,0x1407f6650);auto* groupKeys=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b39a70);if(groupKeys->Last-groupKeys->First)groupKeys->Last=groupKeys->First;Append_Dword_WD(groupKeys,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>());
 Guard_WD(0x140b39aa8,0x1407f69f0);auto* valueKeys=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b39a90);if(valueKeys->Last-valueKeys->First)valueKeys->Last=valueKeys->First;Append_Dword_WD(valueKeys,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d10>());
 auto init=[&](Eval_Query& query,game_stl::Vector<std::uint32_t>* keys){auto* saved=static_cast<Context*>(context)->Inner;Construct_Perception_Bindings_QF(&query);query.Context=saved;query.First=keys->First;query.Last=keys->Last;query.Zero=0;};
 Eval_Query group;init(group,groupKeys);auto index=gameobject::Planetary_Index(owner);
 // signature from call sites 0x14065d3e9/4ff: rcx=item only, slot 5 returns evaluator; 0x14065d408/460/516/5b6: slot 1, rcx=evaluator,rdx=query,r8=double output, AL tested.
 using Get=void*(*)(void*);using Eval=bool(*)(void*,void*,double*);void* item=list->First[index];void* evaluator=(*reinterpret_cast<Get**>(item))[5](item);double selected=0;
 if(!(*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&group,&selected)){Destroy_Perception_Bindings_VT(&group);return false;}
 const auto groupId=_mm_cvttsd_si32(_mm_set_sd(selected));Eval_Query value;init(value,valueKeys);bool success=(*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&value,output);double maximum=0;
 if(success){for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Last-list->First);++i){
 Eval_Query staging;init(staging,groupKeys);Assign_Perception_Bindings_QF(&group,&staging);group.Context=staging.Context;group.First=staging.First;group.Last=staging.Last;group.Zero=staging.Zero;Destroy_Perception_Bindings_VT(&staging);
 item=list->First[i];evaluator=(*reinterpret_cast<Get**>(item))[5](item);if(!(*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&group,&selected)){success=false;break;}
 if(_mm_cvttsd_si32(_mm_set_sd(selected))==groupId){double current=0;init(staging,valueKeys);Assign_Perception_Bindings_QF(&value,&staging);value.Context=staging.Context;value.First=staging.First;value.Last=staging.Last;value.Zero=staging.Zero;Destroy_Perception_Bindings_VT(&staging);if(!(*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&value,&current)){success=false;break;}if(!(maximum>current))maximum=current;}
 }if(success){if(maximum!=0)*output=*output/maximum;else *output=0;}}
 Destroy_Perception_Bindings_VT(&value);Destroy_Perception_Bindings_VT(&group);return success;
}
REIMPL_REPLACE(0x14065d240,leaf::Evaluate_Group_Relative_Production_WD);
}

#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
namespace {
struct Thread_Node_WD {Thread_Node_WD* Next;Thread_Node_WD* Prev;game_stl::String Key;void* Value;};CHECK(Thread_Node_WD,Next,0);CHECK(Thread_Node_WD,Prev,8);CHECK(Thread_Node_WD,Key,0x10);CHECK(Thread_Node_WD,Value,0x30);static_assert(sizeof(Thread_Node_WD)==0x38);
struct Thread_Map_WD {std::uint32_t Flags;float Load;Thread_Node_WD* Head;std::uint64_t Count;game_stl::Vector<Thread_Node_WD*> Buckets;std::uint64_t Mask,Max;};CHECK(Thread_Map_WD,Load,4);CHECK(Thread_Map_WD,Head,8);CHECK(Thread_Map_WD,Count,0x10);CHECK(Thread_Map_WD,Buckets,0x18);CHECK(Thread_Map_WD,Mask,0x30);CHECK(Thread_Map_WD,Max,0x38);static_assert(sizeof(Thread_Map_WD)==0x40);
struct Thread_Values_WD {std::uint8_t Pad[0x28];game_stl::Vector<Thread_Map_WD> Maps;};CHECK(Thread_Values_WD,Maps,0x28);
struct Thread_Script_WD {std::uint8_t Pad[0x60];std::int32_t Index;};CHECK(Thread_Script_WD,Index,0x60);
struct Thread_Location_WD {Thread_Node_WD* Position;Thread_Node_WD* Found;};CHECK(Thread_Location_WD,Position,0);CHECK(Thread_Location_WD,Found,8);
float Unsigned_Float_WD(std::uint64_t n) {if(n>>63){float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1)));return half+half;}return static_cast<float>(static_cast<std::int64_t>(n));}
}
namespace leaf {
std::uint32_t Set_Thread_Value_WD(void* object,void* script,void* arguments) {
 auto* self=static_cast<Thread_Values_WD*>(object);auto* args=static_cast<Args*>(arguments);auto count=args->Last-args->First;if(count!=2){Script_Error_VR(script,"ThreadValue::Set -- Invalid number of parameters %d should be 2",count);return 0;}
 // Lua value slot 4 type chain: signature from call site 0x1402570eb, rcx only, pointer return.
 auto* text=String_Value_WD(*args->First);if(!text){Script_Error_VR(script,"ThreadValue::Set -- Invalid parameter 1, should be a string.");return 0;}
 const std::int64_t index=static_cast<Thread_Script_WD*>(script)->Index;if(index<0)return 0;
 auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);if(next>static_cast<std::int32_t>(self->Maps.Last-self->Maps.First))Resize_Hash_Records_CU(&self->Maps,static_cast<std::uint64_t>(static_cast<std::int64_t>(next)));
 game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;Thread_Node_WD* pending=nullptr;try{Assign_String_TA(&name,text->Text.c_str(),std::strlen(text->Text.c_str()));auto* map=self->Maps.First+index;auto** values=args->First;
 std::uint64_t fnv=0xcbf29ce484222325ull;for(std::uint64_t i=0;i<name.Size;++i){fnv^=static_cast<std::uint8_t>(name.c_str()[i]);fnv*=0x100000001b3ull;}
 auto bits=static_cast<std::uint32_t>(fnv)&0x7fffffffu;auto folded=static_cast<std::int32_t>((bits%0x1f31du)*0x41a7u-(bits/0x1f31du)*0xb14u);if(folded<0)folded=static_cast<std::int32_t>(static_cast<std::uint32_t>(folded)+0x7fffffffu);auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(folded));
 Thread_Location_WD location;Find_String_Hash_Position_KO(map,&location,&name,hash);auto* node=location.Found;
 if(!node){if(map->Count==0x492492492492492ull)throw std::length_error("unordered_map/set too long");node=static_cast<Thread_Node_WD*>(game_stl::Game_New(0x38));node->Key.Size=0;node->Key.Capacity=0;std::memcpy(&node->Key,&name,0x20);name.Size=0;name.Capacity=15;name.Buffer[0]=0;node->Value=nullptr;pending=node;auto size=map->Count;
 float load=Unsigned_Float_WD(size+1)/Unsigned_Float_WD(map->Max);if(load>map->Load){Grow_String_Table_NB(map);Thread_Location_WD again;auto* result=static_cast<Thread_Location_WD*>(Find_String_Hash_Position_KO(map,&again,&node->Key,hash));location=*result;size=map->Count;}
 auto* position=location.Position;auto* previous=position->Prev;map->Count=size+1;node->Next=position;node->Prev=previous;previous->Next=node;position->Prev=node;auto bucket=(map->Mask&hash)*2;auto* first=map->Buckets.First[bucket];if(first==map->Head){map->Buckets.First[bucket]=node;map->Buckets.First[bucket+1]=node;}else if(first==position)map->Buckets.First[bucket]=node;else if(map->Buckets.First[bucket+1]==previous)map->Buckets.First[bucket+1]=node;
 pending=nullptr;
 }
 Assign_Lua_Reference_OP(&node->Value,values+1);game_stl::Tidy(&name);return 0;}catch(...){if(pending){game_stl::Tidy(&pending->Key);game_stl::Game_Delete(pending,0x38);}game_stl::Tidy(&name);throw;}
}
REIMPL_REPLACE(0x140257090,leaf::Set_Thread_Value_WD);
}

#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
namespace {
struct Avoid_Movement_WD {std::uint8_t Pad[0x14];float Velocity[3];std::uint8_t Pad20[0x294];std::int32_t Delay;};CHECK(Avoid_Movement_WD,Velocity,0x14);CHECK(Avoid_Movement_WD,Delay,0x2b4);
struct Avoid_Partner_WD {std::uint8_t Pad[0x110];void* Owner;};CHECK(Avoid_Partner_WD,Owner,0x110);
struct Avoid_Object_WD {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x24];Avoid_Movement_WD* Movement;std::uint8_t Padb0[0x1e8];void* Type;std::uint8_t Pad2a0[0x10];Avoid_Partner_WD* Partner;};CHECK(Avoid_Object_WD,Position,0x78);CHECK(Avoid_Object_WD,Movement,0xa8);CHECK(Avoid_Object_WD,Type,0x298);CHECK(Avoid_Object_WD,Partner,0x2b0);
struct Avoid_Owner_WD {std::uint8_t Pad[0x28];Avoid_Object_WD* Object;};CHECK(Avoid_Owner_WD,Object,0x28);
struct Avoid_Link_WD {void* Unknown;void* Member;std::uint8_t Pad[8];Avoid_Link_WD* Next;};CHECK(Avoid_Link_WD,Member,8);CHECK(Avoid_Link_WD,Next,0x18);
struct Avoid_Registry_WD {void* Unknown;Avoid_Link_WD* Head;};CHECK(Avoid_Registry_WD,Head,8);
struct Avoid_Objects_WD {std::uint8_t Pad[0x558];Avoid_Registry_WD* Registry;};CHECK(Avoid_Objects_WD,Registry,0x558);
struct Avoid_Mode_WD {std::uint8_t Pad[0x18];Avoid_Objects_WD* Objects;};CHECK(Avoid_Mode_WD,Objects,0x18);
struct Avoid_Box_WD {float Center[3],Extent[3];};CHECK(Avoid_Box_WD,Center,0);CHECK(Avoid_Box_WD,Extent,0xc);
struct Avoid_Result_WD {std::uint8_t Flags[2],Pad[2];float Distance;float Values[7];std::uint8_t Tail[0xc];};CHECK(Avoid_Result_WD,Flags,0);CHECK(Avoid_Result_WD,Distance,4);CHECK(Avoid_Result_WD,Values,8);static_assert(sizeof(Avoid_Result_WD)==0x30);
struct Avoid_Ray_WD {float Start[3],End[3],Delta[3],Unit[3],LengthSq,Length;};static_assert(sizeof(Avoid_Ray_WD)==0x38);
struct Avoid_Query_WD {Avoid_Result_WD* Result;void* Component;std::uint8_t Flag,Pad[3];std::uint32_t Mode;Avoid_Ray_WD Ray;};CHECK(Avoid_Query_WD,Result,0);CHECK(Avoid_Query_WD,Component,8);CHECK(Avoid_Query_WD,Flag,0x10);CHECK(Avoid_Query_WD,Mode,0x14);CHECK(Avoid_Query_WD,Ray,0x18);static_assert(sizeof(Avoid_Query_WD)==0x50);
}
namespace leaf {
bool Avoid_Collision_WD(void* object,float* output,float angular,float linear,float yaw) {
 auto* self=static_cast<Avoid_Owner_WD*>(object);auto* registry=(*engine::modes::Manager_Field<Avoid_Mode_WD*,0x38>())->Objects->Registry;if(!registry)return false;auto* movement=self->Object->Movement;if(!movement)return false;
 float turn=Scaled_Field_38C_By_Mode(self->Object->Type);float time=2.0f/(turn*((3.1415927410125732f*2.0f)/360.0f));auto* partner=self->Object->Partner;if(partner&&partner->Owner&&Get_First_Node_Link(partner->Owner)==self->Object)time=time*2.0f;
 float speed=std::sqrt((movement->Velocity[0]*movement->Velocity[0]+movement->Velocity[1]*movement->Velocity[1])+movement->Velocity[2]*movement->Velocity[2]);Avoid_Box_WD box;for(int i=0;i<3;++i){float low=self->Object->Position[i]-speed;float high=speed+self->Object->Position[i];box.Center[i]=(high+low)*0.5f;box.Extent[i]=std::fabs(high-low)*0.5f;}Query_Spatial_Bounds_VW(registry,&box);
 float target[3];target[1]=time*movement->Velocity[1]+self->Object->Position[1];target[2]=time*movement->Velocity[2]+self->Object->Position[2];target[0]=time*movement->Velocity[0]+self->Object->Position[0];
 Avoid_Result_WD result;result.Flags[0]=0;result.Flags[1]=0;result.Distance=1.0f;result.Values[0]=0;result.Values[1]=0;result.Values[2]=0;result.Values[3]=1.0f;result.Values[4]=0;result.Values[5]=0;result.Values[6]=0;Avoid_Query_WD query;query.Result=&result;query.Component=nullptr;query.Flag=0;query.Mode=1;engine::graphics::Set_Query_Segment(&query.Ray,self->Object->Position,target);
 for(auto* link=registry->Head;link;link=link->Next){auto* other=link->Member?reinterpret_cast<Avoid_Object_WD*>(static_cast<std::uint8_t*>(link->Member)-0x28):nullptr;if(Intersect_Model_RI(other,&query)&&query.Result->Flags[1]==0){float delta[3];for(int i=0;i<3;++i)delta[i]=self->Object->Position[i]-other->Position[i];if(delta[0]==0&&delta[1]==0&&delta[2]==0){delta[0]=1;delta[1]=0;delta[2]=0;}for(int i=0;i<3;++i)target[i]=delta[i]+self->Object->Position[i];float velocity=::leaf::Clamp_To_Half_Of_Partner_Limit(self);Advance_Movement_Toward_Point_UB(self,target,velocity,&angular,&linear,&yaw);movement->Delay=15;return true;}}
 if(movement->Delay>0){--movement->Delay;float z=movement->Velocity[2]*10.0f+self->Object->Position[2];float y=movement->Velocity[1]*10.0f+self->Object->Position[1];float x=movement->Velocity[0]*10.0f+self->Object->Position[0];output[2]=z;output[1]=y;output[0]=x;}return false;
}
REIMPL_REPLACE(0x1405c8b70,leaf::Avoid_Collision_WD);
}

#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include <bit>
namespace {
struct Ring_Parameters_WD {float Begin[3],End[3],Fallback[3];std::uint32_t Kind;void* Target;void* Attachment;std::uint32_t Value38;float Angle,Radius;std::uint32_t Values44[6];std::uint8_t Flags[8];};CHECK(Ring_Parameters_WD,Begin,0);CHECK(Ring_Parameters_WD,End,0xc);CHECK(Ring_Parameters_WD,Fallback,0x18);CHECK(Ring_Parameters_WD,Kind,0x24);CHECK(Ring_Parameters_WD,Target,0x28);CHECK(Ring_Parameters_WD,Attachment,0x30);CHECK(Ring_Parameters_WD,Value38,0x38);CHECK(Ring_Parameters_WD,Angle,0x3c);CHECK(Ring_Parameters_WD,Radius,0x40);CHECK(Ring_Parameters_WD,Values44,0x44);CHECK(Ring_Parameters_WD,Flags,0x5c);static_assert(sizeof(Ring_Parameters_WD)==0x68);
struct Ring_Entity_WD {std::uint8_t Pad[0x254];float Diameter;float Bounds[8];};CHECK(Ring_Entity_WD,Diameter,0x254);CHECK(Ring_Entity_WD,Bounds,0x258);
bool Ring_Compare_WD(const void* first,const void* second){return leaf::Compare_Projected_Positions_RI(const_cast<void*>(first),const_cast<void*>(second));}
float Ring_Spacing_WD(float radius,float sum){float square=radius*radius;float diameterSquare=sum*sum;diameterSquare=diameterSquare*0.25f;float root=foundation::Square_Root(square-diameterSquare);return reimpl::call<float>(0x1407823c8,root/radius);}
bool Ring_In_Limit_WD(float angle,float limit){auto absolute=foundation::Absolute(static_cast<double>(angle));return limit>=static_cast<float>(absolute);}
void Ring_Candidate_WD(float* candidate,const float* anchor,float x,float y,float z,float angle,bool left){auto bits=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;float cosine=bits>0x1d000000u?foundation::Cosine(angle):1.0f;float sine=bits>0x1d000000u?foundation::Sine(angle):angle;candidate[2]=anchor[2]+z;candidate[0]=anchor[0]+(x*cosine-sine*y);candidate[1]=anchor[1]+(left?(x*sine+cosine*y):(cosine*y+x*sine));}
}
namespace leaf {
bool Place_Ring_Formation_WD(void** first,void** last,void* parameters,const float* direction,float radius,float limitDegrees,std::uint8_t apply,void* excluded) {
 game_stl::Vector<void*> items{nullptr,nullptr,nullptr};for(;first!=last;++first){if(items.Last!=items.End)*items.Last++=*first;else Insert_Qword_Vector_TB(&items,items.Last,reinterpret_cast<const std::uint64_t*>(first));}
 const auto count=static_cast<std::uint64_t>(items.Last-items.First);Sort_Pointers_By_Callback_VP(items.First,items.Last,static_cast<std::int64_t>(count),Ring_Compare_WD);
 auto body=[&]()->bool {
 // signature from call site 0x14043b638: rcx=global mode only, slot 71 returns pointer, null tested.
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();using Get=void*(*)(void*);if(!(*reinterpret_cast<Get**>(mode))[71](mode))return false;
 const float z=radius*direction[2],y=radius*direction[1],x=radius*direction[0];const float radians=(3.1415927410125732f*2.0f)/360.0f;const float step=radians*5.0f;const float limit=limitDegrees*radians;
 const auto middle=static_cast<std::uint32_t>(count)>>1;auto* center=static_cast<Ring_Entity_WD*>(items.First[middle]);const float centerDiameter=center->Diameter;float centerAngle=0;
 if((count&1)==0){float absolute=std::fabs(radius);centerAngle=Ring_Spacing_WD(absolute,centerDiameter)*2.0f;if(centerAngle>limit)return false;}
 float centroid[4]{};auto* selected=Nearest_Eligible_To_Centroid_PZ(center,centroid);if(!selected)return false;float bounds[8];collision::Initialize_Collision_Bounds(bounds);float anchor[4];Clamp_Position_To_Mode_PT(parameters,anchor,selected);float candidate[6];
 auto commit=[&](std::uint32_t index,float angle,bool fixedCenter){if(!apply)return;auto* source=static_cast<Ring_Parameters_WD*>(parameters);Ring_Parameters_WD copy;std::memcpy(&copy,source,0x64);copy.Angle=angle;copy.Radius=radius;auto* item=items.First[index];reimpl::original<void(*)(void*,std::uint32_t,void*)>(0x140423e70)(item,0,&copy);auto* target=fixedCenter?center:static_cast<Ring_Entity_WD*>(items.First[index]);if(&target->Bounds[0]!=&bounds[0])for(int j=0;j<4;++j)target->Bounds[j]=bounds[j];for(int j=4;j<8;++j)target->Bounds[j]=bounds[j];};
 for(;;){if(!Ring_In_Limit_WD(centerAngle,limit))return false;Ring_Candidate_WD(candidate,anchor,x,y,z,centerAngle,false);if(Formation_Position_Is_Clear_WC(center,candidate,parameters,excluded,bounds)){commit(middle,centerAngle,true);break;}if(centerAngle==0)centerAngle=step;else if(centerAngle>0)centerAngle=-centerAngle;else centerAngle=-centerAngle+step;}
 const float absolute=std::fabs(radius);
 if(middle){std::uint32_t i=middle-1;float previous=static_cast<Ring_Entity_WD*>(items.First[i])->Diameter;float angle=centerAngle-Ring_Spacing_WD(absolute,previous+centerDiameter)*2.0f;selected=Nearest_Eligible_To_Centroid_PZ(items.First[i],centroid);if(!selected)return false;float temporary[6];auto* position=Clamp_Position_To_Mode_PT(parameters,temporary,selected);std::memcpy(anchor,position,12);
 for(;;){if(!Ring_In_Limit_WD(angle,limit))return false;Ring_Candidate_WD(candidate,anchor,x,y,z,angle,true);if(Formation_Position_Is_Clear_WC(items.First[i],candidate,parameters,excluded,bounds)){commit(i,angle,false);if(i==0)break;--i;float next=static_cast<Ring_Entity_WD*>(items.First[i])->Diameter;angle=angle-Ring_Spacing_WD(absolute,next+previous);previous=next;}else angle=angle-step;}}
 std::uint32_t i=middle+1;if(count<=i)return true;float previous=static_cast<Ring_Entity_WD*>(items.First[i])->Diameter;float angle=Ring_Spacing_WD(absolute,previous+centerDiameter)*2.0f+centerAngle;selected=Nearest_Eligible_To_Centroid_PZ(items.First[i],centroid);if(!selected)return false;float temporary[6];auto* position=Clamp_Position_To_Mode_PT(parameters,temporary,selected);std::memcpy(anchor,position,12);
 for(;;){if(!Ring_In_Limit_WD(angle,limit))return false;Ring_Candidate_WD(candidate,anchor,x,y,z,angle,false);if(Formation_Position_Is_Clear_WC(items.First[i],candidate,parameters,excluded,bounds)){commit(i,angle,false);if(i==count-1)return true;++i;float next=static_cast<Ring_Entity_WD*>(items.First[i])->Diameter;angle=angle+Ring_Spacing_WD(absolute,next+previous);previous=next;}else angle=angle+step;}
 };
 bool result=body();game_stl::Free_Storage(&items);return result;
}
REIMPL_REPLACE(0x14043b520,leaf::Place_Ring_Formation_WD);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c8e0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Relative_Production_WD(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65d240(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Group_Relative_Production_WD(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6daf20(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Contained_Object_Value_WD(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_6679a0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Can_Produce_Next_Type_WD(p,in,const_cast<double*>(out)))!=0;}
}
