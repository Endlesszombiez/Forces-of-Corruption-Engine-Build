#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/ai/task_force.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_fc/minimap_bounds.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/players/color_lookup.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include <initializer_list>
#include "game/camera/tactical_runtime.hpp"
namespace engine::lua {void Install_Budget_Wrapper(void*);}
#include "game/lua/script/budget_wrapper.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
namespace leaf_ew {bool BudgetWrapper_Write_Chunk_Value(void*,std::uintptr_t,void*);}
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/color_components.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/effect_serialization_legacy.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/xml/document.hpp"
#include "game/io/archive_manager.hpp"
// Original names unknown; recovered from the assigned x64 routines.
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include "leaf_api_wk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>
namespace {
struct Text_State_WK { std::uint8_t Pad[0x3e1]; std::uint8_t Flags; };
static_assert(offsetof(Text_State_WK,Flags)==0x3e1);
struct Text_Component_WK { std::uint8_t Pad[0x80]; Text_State_WK* State; std::uint8_t Gap[0xe0]; void* Font; };
static_assert(offsetof(Text_Component_WK,State)==0x80);
static_assert(offsetof(Text_Component_WK,Font)==0x168);
struct Screen_Object_WK { std::uint8_t Pad[0x78]; float X; float Y; };
static_assert(offsetof(Screen_Object_WK,X)==0x78);
static_assert(offsetof(Screen_Object_WK,Y)==0x7c);
struct Object_Owner_WK { std::uint8_t Pad[0x28]; Screen_Object_WK* Object; };
static_assert(offsetof(Object_Owner_WK,Object)==0x28);
struct Speech_Reward_WK { std::uint8_t Pad[0x50]; game_stl::String Name; };
static_assert(offsetof(Speech_Reward_WK,Name)==0x50);
struct Lua_Type_WK { void* Name; Lua_Type_WK* Base; };
static_assert(offsetof(Lua_Type_WK,Base)==8);
struct Lua_Bool_WK { void* Vtable; std::uint32_t References; std::uint32_t Padding; std::uint8_t Value; std::uint8_t Tail[7]; };
static_assert(offsetof(Lua_Bool_WK,References)==8);
static_assert(offsetof(Lua_Bool_WK,Value)==0x10);
// Signature from call site 0x14024c24d/280: rcx only; rax is a type-chain pointer.
void* As_Lua_Value_WK(void* value) {
    if (!value) return nullptr;
    using Type_Fn=Lua_Type_WK*(*)(void*);
    for(auto* type=(*static_cast<Type_Fn**>(value))[4](value);type;type=type->Base)
        if(engine::lua::Type_Matches(type,0x140a157a0)) return value;
    return nullptr;
}
}
namespace leaf {
std::uint8_t Evaluate_Default_Normalized_Sum_WK(void* self,void* input,double* output) {
    return Evaluate_Normalized_Sum_WI(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);
}
REIMPL_REPLACE(0x1406d9560,leaf::Evaluate_Default_Normalized_Sum_WK);
bool Evaluate_Default_Contained_Objects_WK(void* self,void* input,double* output) {
    return Evaluate_Contained_Objects_WA(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);
}
REIMPL_REPLACE(0x1406e3680,leaf::Evaluate_Default_Contained_Objects_WK);
std::uint8_t Evaluate_Disabled_State_Ratio_WK(void* self,void* input,double* output) {
    return Evaluate_State_Ratio_WI(self,input,output,0);
}
REIMPL_REPLACE(0x140735020,leaf::Evaluate_Disabled_State_Ratio_WK);
std::uintptr_t Wrap_Text_Component_WK(void* self,const void* text,float maximum,std::int32_t width,void* output) {
    auto* s=static_cast<Text_Component_WK*>(self);
    if(!s->Font) return 0;
    const auto divisor=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(width)/ *engine::ui::Command_Bar_At<float,0x140b28f60>()));
    return Wrap_Text_Lines_UT(text,maximum,s->Font,s->State?static_cast<std::uint8_t>((s->State->Flags>>3)&1):0,output,divisor);
}
REIMPL_REPLACE(0x140355100,leaf::Wrap_Text_Component_WK);
float* Get_Object_Screen_Rect_WK(void* self,float* output) {
    auto* s=static_cast<Object_Owner_WK*>(self);
    auto* object=s->Object;
    auto* type=GameObject_Get_Effective_Type_OV(object);
    const float radius=Get_Object_Scale_WI(type,object);
    const float y=s->Object->Y-radius;
    const float x=s->Object->X-radius;
    output[1]=y; output[2]=radius*2.0f; output[0]=x; output[3]=radius*2.0f; // .rdata 0x1408007d4
    return output;
}
REIMPL_REPLACE(0x140724ce0,leaf::Get_Object_Screen_Rect_WK);
void Play_Exclusive_Speech_WK(const char* name) {
    audio::Reset_Speech_Conversation();
    audio::Cancel_SFX_Conversation();
    Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
    game_stl::String text; game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&text);
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140105d30,leaf::Play_Exclusive_Speech_WK);
void Story_Play_Speech_WK(void* self,const char* name) {
    auto* s=static_cast<Speech_Reward_WK*>(self);
    if(!s->Name.Size && !name) return;
    if(!name) name=s->Name.c_str();
    audio::Reset_Speech_Conversation();
    Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
    game_stl::String text; game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&text);
    game_stl::Tidy(&text);
    Story_Log_Printf_NL("STORY REWARD - Speech %s\012",name);
}
REIMPL_REPLACE(0x1404623e0,leaf::Story_Play_Speech_WK);
std::uint32_t Lua_Compare_Values_WK(void* state) {
    auto* first=static_cast<void**>(lua_touserdata(static_cast<lua50::lua_State*>(state),1));
    auto* second=static_cast<void**>(lua_touserdata(static_cast<lua50::lua_State*>(state),2));
    void* a=As_Lua_Value_WK(*first); void* b=As_Lua_Value_WK(*second);
    Lua_Bool_WK result; engine::lua::Initialize_Bool_Header(&result); result.References=0;
    // Signature from call site 0x14024c2b8: rcx=value, rdx=other; AL consumed.
    using Compare_Fn=std::uint8_t(*)(void*,void*);
    result.Value=(*static_cast<Compare_Fn**>(a))[9](a,b);
    Push_Script_Value_WF(state,&result);
    return 1;
}
REIMPL_REPLACE(0x14024c200,leaf::Lua_Compare_Values_WK);
}

#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/render/multi_linked_list_member.hpp"
namespace {
// Call-site signatures: each instantiation records precisely the argument positions
// and result used by the instruction cited at the call.
template<class R,class... A> R Virtual_WK(void* object,std::size_t slot,A... args) {
    return (*static_cast<R(***)(void*,A...)>(object))[slot](object,args...);
}
struct Bounds_Item_WK { std::uint8_t Pad[0x2c]; float Bounds[6]; };
static_assert(offsetof(Bounds_Item_WK,Bounds)==0x2c);
struct Bounds_Tree_WK { float Bounds[6]; game_stl::Vector<Bounds_Item_WK*> Items; Bounds_Tree_WK* Left; Bounds_Tree_WK* Right; };
static_assert(offsetof(Bounds_Tree_WK,Items)==0x18);
static_assert(offsetof(Bounds_Tree_WK,Left)==0x30);
static_assert(offsetof(Bounds_Tree_WK,Right)==0x38);
struct Ray_Result_WK { std::uint8_t Hit,Mode; std::uint16_t Padding; float Fraction; float Point[3]; float Normal[3]; void* Object; };
static_assert(sizeof(Ray_Result_WK)==0x28);
static_assert(offsetof(Ray_Result_WK,Fraction)==4);
static_assert(offsetof(Ray_Result_WK,Point)==8);
static_assert(offsetof(Ray_Result_WK,Normal)==0x14);
static_assert(offsetof(Ray_Result_WK,Object)==0x20);
struct Effect_Owner_WK { std::uint8_t Pad[0x180]; std::uint8_t UseOwner; };
static_assert(offsetof(Effect_Owner_WK,UseOwner)==0x180);
struct Owned_Object_WK { std::uint8_t Pad[0x335]; std::uint8_t Owner; };
static_assert(offsetof(Owned_Object_WK,Owner)==0x335);
struct Owner_Value_WK { std::uint32_t Unknown; std::int32_t Owner; };
static_assert(offsetof(Owner_Value_WK,Owner)==4);
// CollisionClass: vector at +0x40; each object's interface slot 2 supplies the
// receiver for slot 48. Signatures from 0x1405c6167 and 0x1405c6178.
struct Collision_WK { void* Vtable; std::uint8_t Gap8[8]; MultiLinkedListMember Listener; std::uint8_t Gap20[0x18]; std::uint32_t Id; std::uint8_t Gap3c[4]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Collision_WK,Listener)==0x10);
static_assert(offsetof(Collision_WK,Id)==0x38);
static_assert(offsetof(Collision_WK,Objects)==0x40);
struct Task_Force_WK { std::uint8_t Base[0x28]; MultiLinkedListMember Listener; std::uint8_t Diagnostics[0x28]; game_stl::Vector<void*> ReferencesA; game_stl::Vector<void*> ReferencesB; game_stl::Vector<std::uint32_t> IdsA; std::uint8_t Map[0x40]; void* Reference; std::uint8_t GapF0[0x18]; game_stl::Vector<std::uint32_t> IdsB; };
static_assert(offsetof(Task_Force_WK,Listener)==0x28);
static_assert(offsetof(Task_Force_WK,Diagnostics)==0x38);
static_assert(offsetof(Task_Force_WK,ReferencesA)==0x60);
static_assert(offsetof(Task_Force_WK,ReferencesB)==0x78);
static_assert(offsetof(Task_Force_WK,IdsA)==0x90);
static_assert(offsetof(Task_Force_WK,Map)==0xa8);
static_assert(offsetof(Task_Force_WK,Reference)==0xe8);
static_assert(offsetof(Task_Force_WK,IdsB)==0x108);
// BudgetWrapper and LuaMemberFunctionWrapper<BudgetWrapper>, RTTI checked.
struct Budget_Wrapper_WK { std::uint8_t Base[0x28]; void* Budget; };
static_assert(offsetof(Budget_Wrapper_WK,Budget)==0x28);
struct Effect_Node_WK { void* Previous; Effect_Node_WK* Next; void* Unknown; void* Member; };
static_assert(offsetof(Effect_Node_WK,Next)==8);
static_assert(offsetof(Effect_Node_WK,Member)==0x18);
struct Effect_Record_WK { void* Vtable; std::uint8_t Gap8[0x60]; void* Effect; std::uint8_t Gap70[0x118]; game_stl::String Filename; const char* Path; };
static_assert(offsetof(Effect_Record_WK,Effect)==0x68);
static_assert(offsetof(Effect_Record_WK,Filename)==0x188);
static_assert(offsetof(Effect_Record_WK,Path)==0x1a8);
}
namespace leaf {
void Collect_Intersecting_Bounds_WK(void* self,const float* ray,void* output) {engine::graphics::Collect_Cull_Ray(self,ray,output);}
std::uint32_t Apply_Effect_By_Owner_WK(void* self,void* object,void* player) {
    // Signature from call site 0x14070b11b: entry rcx,rdx,r8; AL tested.
    if(!Virtual_WK<std::uint8_t>(self,5,object,player)) return 0;
    if(static_cast<Effect_Owner_WK*>(self)->UseOwner==1 && static_cast<Owned_Object_WK*>(object)->Owner!=0xff) {
        auto* value=static_cast<Owner_Value_WK*>(Get_Cached_Owner_Value_KR(object));
        player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),value->Owner);
        return Apply_Player_Effects_WH(self,object,player);
    }
    return Apply_Effect_To_Player_Collection_VY(self,object,player);
}
REIMPL_REPLACE(0x14070b100,leaf::Apply_Effect_By_Owner_WK);
void* Delete_Collision_WK(void* self,std::uint32_t flags) {
    Destroy_Collision_WN(self);
    if(flags&1)game_stl::Game_Delete(self,0x78);
    return self;
}
REIMPL_REPLACE(0x1405c6110,leaf::Delete_Collision_WK);
void* Delete_Task_Force_WK(void* self,std::uint32_t flags) {return engine::ai::Delete_Task_Force(self,flags);
}
REIMPL_REPLACE(0x1405f9710,leaf::Delete_Task_Force_WK);
void* Construct_Budget_Wrapper_WK(void* self,void* budget) {
    Construct_Lua_User_WI(self,0,1);
    // The plan is borrowed: neither construction nor deletion owns it.
    static_cast<Budget_Wrapper_WK*>(self)->Budget=budget;
    engine::lua::Install_Budget_Wrapper(self);
    using engine::lua::User_Call;
    struct Binding {const char* Name;User_Call Callback;};
    const Binding bindings[]={
        {"Get_Unallocated_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Get_Unallocated_Resources)},
        {"Get_Spendable_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Get_Spendable_Resources)},
        {"Allocate_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Allocate_Resources)},
        {"Wait_For_Spendable_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Wait_For_Spendable_Resources)},
        {"Wait_For_Unallocated_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Wait_For_Unallocated_Resources)},
        {"Give_Resources_To_Goal",reinterpret_cast<User_Call>(&BudgetWrapper_Give_Resources_To_Goal)},
        {"Take_Resources_From_Goal",reinterpret_cast<User_Call>(&BudgetWrapper_Take_Resources_From_Goal)},
        {"Flush_Unallocated_Resources",engine::lua::Flush_Budget_Unallocated},
        {"Flush_All_Resources",reinterpret_cast<User_Call>(&BudgetWrapper_Flush_All_Resources)},
        {"Flush_Category",reinterpret_cast<User_Call>(&BudgetWrapper_Flush_Category)}};
    try {for(const auto& b:bindings)engine::lua::Bind_Adjusted_Script_Member(self,b.Name,b.Callback,0);}
    catch(...){engine::lua::Delete_Budget_Wrapper(self,0);throw;}
    return self;
}
REIMPL_REPLACE(0x1406bc8b0,leaf::Construct_Budget_Wrapper_WK);

}

#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include <cmath>
namespace {
struct Xml_Cursor_WK { void* Current; void* Root; game_stl::String Name; void* Buffer; std::uint8_t Remaining[0x20]; };
static_assert(sizeof(Xml_Cursor_WK)==0x58);
static_assert(offsetof(Xml_Cursor_WK,Root)==8);
static_assert(offsetof(Xml_Cursor_WK,Name)==0x10);
static_assert(offsetof(Xml_Cursor_WK,Buffer)==0x30);
void Initialize_Xml_WK(Xml_Cursor_WK* s) {s->Current=nullptr;s->Root=nullptr;s->Name.Pointer=nullptr;s->Name.Size=0;s->Name.Capacity=15;s->Buffer=nullptr;}
void Destroy_Xml_WK(Xml_Cursor_WK* s) {if(s->Root) leaf::Delete_XML_Node_VN(s->Root,1);if(s->Buffer)game_stl::Game_Delete(s->Buffer,0);game_stl::Tidy(&s->Name);}
Xml_Cursor_WK* Allocate_Xml_WK() {auto* s=static_cast<Xml_Cursor_WK*>(game_stl::Game_New(0x58));if(s)Initialize_Xml_WK(s);return s;}
std::int32_t Parse_Xml_Name_WK(Xml_Cursor_WK* cursor,const char* name) {
    game_stl::String text;game_stl::Construct_Empty(&text);
    struct Text_Guard{game_stl::String& S;~Text_Guard(){game_stl::Tidy(&S);}}guard{text};
    leaf::Assign_String_TA(&text,name,std::strlen(name));
    return static_cast<std::int32_t>(leaf::Parse_Xml_File_WI(cursor,&text,1));
}
struct Audio_Database_WK {std::uint8_t Loaded;std::uint8_t Gap1[7];std::uint64_t Timestamp;game_stl::String Filename;};
static_assert(offsetof(Audio_Database_WK,Timestamp)==8);
static_assert(offsetof(Audio_Database_WK,Filename)==0x10);
struct Property_Map_WK {std::uint64_t Unknown;std::uint8_t Map[0x40];};
static_assert(offsetof(Property_Map_WK,Map)==8);
struct String_Value_WK {game_stl::String Name;void* Value;};
static_assert(offsetof(String_Value_WK,Value)==0x20);
struct Tree_Header_WK;
struct Parameter_Record_WK {float Value;std::uint8_t Remaining[0x2c];};
static_assert(sizeof(Parameter_Record_WK)==0x30);
struct Tree_Node_WK {Tree_Node_WK* Left;Tree_Node_WK* Parent;Tree_Node_WK* Right;std::uint8_t Color;std::uint8_t Nil;std::uint8_t Gap1a[6];std::uint64_t Key;game_stl::Vector<Parameter_Record_WK> Values;};
static_assert(offsetof(Tree_Node_WK,Parent)==8);
static_assert(offsetof(Tree_Node_WK,Right)==0x10);
static_assert(offsetof(Tree_Node_WK,Nil)==0x19);
static_assert(offsetof(Tree_Node_WK,Values)==0x28);
Tree_Node_WK* Next_Node_WK(Tree_Node_WK* node) {
    auto* p=node->Right;
    if(!p->Nil){node=p;while(!node->Left->Nil)node=node->Left;return node;}
    p=node->Parent;while(!p->Nil && node==p->Right){node=p;p=p->Parent;}return p;
}
// Parameter set is 0x160 bytes: eleven 0x18-byte tree records, then bounds.
struct Parameter_Set_WK {std::uint8_t Trees[0x100];Tree_Node_WK* Head;std::uint64_t Count;float Minimum,Maximum;std::uint8_t HasMinimum,HasMaximum;std::uint8_t Tail[0x46];};
static_assert(sizeof(Parameter_Set_WK)==0x160);
static_assert(offsetof(Parameter_Set_WK,Head)==0x100);
static_assert(offsetof(Parameter_Set_WK,Minimum)==0x110);
static_assert(offsetof(Parameter_Set_WK,Maximum)==0x114);
static_assert(offsetof(Parameter_Set_WK,HasMinimum)==0x118);
static_assert(offsetof(Parameter_Set_WK,HasMaximum)==0x119);
struct Typed_Object_WK {std::uint8_t Pad[0x298];void* Type;};
static_assert(offsetof(Typed_Object_WK,Type)==0x298);
}
namespace leaf {
bool Load_Audio_Database_WK(void* self,const void* filename) {
    return audio::Load_Audio_Constants(*static_cast<audio::AudioConstants*>(self), *static_cast<const std::string*>(filename));
}
REIMPL_REPLACE(0x1404457e0,leaf::Load_Audio_Database_WK);
bool Load_Tactical_Cameras_WK(const char* filename) {return engine::camera::Load_Tactical_Database(filename);}
REIMPL_REPLACE(0x14047ffe0,leaf::Load_Tactical_Cameras_WK);
std::uint32_t Load_Proposal_Properties_WK(void* self,const void* filename,const void* name,std::uint8_t merge) {
 if(!self)return 0;
 auto* file=static_cast<const game_stl::String*>(filename);
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}document;
 auto& cursor=document.Value;
 const auto status=static_cast<std::int32_t>(engine_xml::Load(cursor,std::string(file->c_str(),file->Size),true));std::uint32_t result=0;
 if(status>=0){
  auto value=Tree_Find_Value_Or_Zero(self,name);
  if(merge){if(!value)return 0;Load_Named_Property_Pairs_UF(reinterpret_cast<void*>(value),&cursor,const_cast<void*>(filename),1);result=1;}
  else {
   void* properties=Create_Proposal_Function_Set_UR(&cursor,filename);
   struct Set_Guard{void* P;~Set_Guard(){if(P)engine::ai::Delete_Proposal_Set(P,1);}}guard{properties};
   if(properties){if(engine::ai::Insert_Proposal_Value(self,static_cast<const game_stl::String*>(name),properties))guard.P=nullptr;result=1;}
  }
 }
 return result;
}
REIMPL_REPLACE(0x1405e5f70,leaf::Load_Proposal_Properties_WK);
float Get_Parameter_Adjusted_Scale_WK(void* self) {
    void* object=static_cast<Object_Owner_WK*>(self)->Object;if(!object)return 0;
    float scale=Get_Object_Scale_WI(static_cast<Typed_Object_WK*>(object)->Type,object);
    Parameter_Set_WK parameters;Construct_Eleven_Tree_Settings_LA(&parameters);
    if(Merge_Object_Parameters_MC(static_cast<Object_Owner_WK*>(self)->Object,&parameters)&0xff){
        void* greater=engine::modifiers::Float_Greater_Table();void* plus=engine::modifiers::Float_Plus_Table();float sum=0;bool first=true;
        for(auto* node=parameters.Head->Left;node!=parameters.Head;node=Next_Node_WK(node)){
            if(node->Values.First==node->Values.Last)continue;
            float best=node->Values.First->Value;
            for(auto* record=node->Values.First;record!=node->Values.Last;++record){
                // GreaterThan<float> slot 0, signature from 0x140566d88: rcx functor, rdx record, r8 best; AL.
                if(Virtual_WK<std::uint8_t>(&greater,0,record,&best)==1)best=record->Value;
            }
            if(first){sum=best;first=false;}
            else { // Plus<float> slot 0, signature from 0x140566dd3: pointer operands, xmm0 result.
                sum=Virtual_WK<float>(&plus,0,&sum,&best);
            }
        }
        if(parameters.HasMinimum==1 && parameters.Minimum>sum)sum=parameters.Minimum;
        if(parameters.HasMaximum==1 && !(parameters.Maximum>sum) && sum!=parameters.Maximum)sum=parameters.Maximum;
        scale*=sum+1.0f;
    }
    Destroy_Eleven_Trees_QQ(&parameters);return scale;
}
REIMPL_REPLACE(0x140566ca0,leaf::Get_Parameter_Adjusted_Scale_WK);
void Update_Minimap_Bounds_WK(void* self) {
    float bounds[6]; // 0x18-byte box, virtual writes exactly six floats.
    // Signature from 0x14035f165: rcx self, rdx box output, no return consumed; slot 63.
    Virtual_WK<void>(self,63,bounds);
    bool zero=true;for(float value:bounds)if(value!=0)zero=false;if(zero)return;
    leaf::Set_Target_Byte_134_BA_Entry(engine::graphics::Radar_Field<void,0x0>(),engine::visibility::Fog_Of_War_Enabled());
    // Signature from 0x14035f256: rcx self only, rax camera; slot 61.
    void* camera=Virtual_WK<void*>(self,61);float position[6],box[6];
    const bool hasCamera=(Get_Camera_Bounds(camera,position,box)&0xff)!=0;
    auto context=[](){return *engine::graphics::Radar_Field<void*,0x0>();};
    float upper[2],lower[2];
    if(hasCamera){if(context())leaf_fc::Store_Two_Six_Dword_Blocks_Entry(context(),position,box);
        const float radius=box[3]>box[4]?box[3]:box[4];upper[0]=box[0]+radius;lower[1]=box[1]-radius;lower[0]=box[0]-radius;upper[1]=box[1]+radius;
    }else{const float xMax=bounds[3]+bounds[0],yMin=bounds[1]-bounds[4],xMin=bounds[0]-bounds[3],yMax=bounds[4]+bounds[1];
        position[3]=position[4]=position[5]=0;box[3]=box[4]=box[5]=0;
        if(context())leaf_fc::Store_Two_Six_Dword_Blocks_Entry(context(),position,box);
        upper[0]=xMax;lower[1]=yMin;lower[0]=xMin;upper[1]=yMax;
    }
    if(context())Set_Minimap_Bounds_VZ(context(),lower,upper);
}
REIMPL_REPLACE(0x14035f140,leaf::Update_Minimap_Bounds_WK);
}

#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/cleanup.hpp"
#include <bit>
namespace {
struct Lua_Arguments_WK {std::uint8_t Pad[0x10];game_stl::Vector<void*> Values;};
static_assert(offsetof(Lua_Arguments_WK,Values)==0x10);
struct Lua_String_WK {std::uint8_t Base[0x10];game_stl::String Value;};
static_assert(offsetof(Lua_String_WK,Value)==0x10);
struct Lua_Target_WK {std::uint8_t Pad[0x38];void* Target;};
static_assert(offsetof(Lua_Target_WK,Target)==0x38);
struct Lua_Player_WK {std::uint8_t Base[0x28];void* Player;};
static_assert(offsetof(Lua_Player_WK,Player)==0x28);
struct Player_AI_WK {std::uint8_t Pad[0x360];void* AI;};
static_assert(offsetof(Player_AI_WK,AI)==0x360);
struct AI_Flags_WK {std::uint8_t Pad[0x38];void* Flags;};
static_assert(offsetof(AI_Flags_WK,Flags)==0x38);
void* Lua_Cast_WK(void* value,std::uintptr_t typeAddress) {
    // Signature from call sites 0x1406a2ffe/3076/30d7/310e/316a and 0x14069f7a6:
    // only rcx is defined, rax supplies the linked type descriptor (slot 4).
    if(!value)return nullptr;
    for(auto* type=Virtual_WK<Lua_Type_WK*>(value,4);type;type=type->Base)
        if(engine::lua::Type_Matches(type,typeAddress)){Virtual_WK<void>(value,0);return value;}
    return nullptr;
}
void Release_Lua_WK(void* value) {if(value)Virtual_WK<void>(value,1);}
struct Range_Component_WK {std::uint8_t Pad[0x48];std::uint32_t Kind;std::uint8_t Enabled;std::uint8_t Damageable;std::uint8_t Gap4e[0x1ea];float Range;};
static_assert(offsetof(Range_Component_WK,Kind)==0x48);
static_assert(offsetof(Range_Component_WK,Damageable)==0x4d);
static_assert(offsetof(Range_Component_WK,Range)==0x238);
struct Object_Component_WK {std::uint8_t Pad[0x20];Range_Component_WK* Type;float Health;};
static_assert(offsetof(Object_Component_WK,Type)==0x20);
static_assert(offsetof(Object_Component_WK,Health)==0x28);
struct Component_Array_WK {std::uint8_t Pad[0x10];std::int32_t Count;};
static_assert(offsetof(Component_Array_WK,Count)==0x10);
struct Range_Object_WK {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Gap84[0x8c];void* Link;std::uint8_t Gap118[0x180];void* Type;std::uint8_t Gap2a0[0x30];Component_Array_WK* Components;std::uint8_t Gap2d8[0x70];std::uint8_t Behavior;};
static_assert(offsetof(Range_Object_WK,Position)==0x78);
static_assert(offsetof(Range_Object_WK,Link)==0x110);
static_assert(offsetof(Range_Object_WK,Type)==0x298);
static_assert(offsetof(Range_Object_WK,Components)==0x2d0);
static_assert(offsetof(Range_Object_WK,Behavior)==0x348);
}
namespace leaf {
void* Check_AI_Story_Flag_WK(void* self,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_WK*>(arguments);
    const auto count=args->Values.Last-args->Values.First;
    if(count!=4){Script_Error_VR(script,"Check_AI_Story_Flag -- invalid number of parameters.  Expected between 4, got %d.",count);return nullptr;}
    struct References {void* Player=nullptr;void* Name=nullptr;void* Object=nullptr;void* Target=nullptr;void* Boolean=nullptr;} refs;
    return engine::lua::With_Cleanup(&refs,+[](void* raw) noexcept {
        auto* r=static_cast<References*>(raw);
        for(auto** slot:{&r->Boolean,&r->Target,&r->Object,&r->Name,&r->Player}){auto* p=*slot;*slot=nullptr;Release_Lua_WK(p);}
    },[&]()->void* {
        refs.Player=Lua_Cast_WK(args->Values.First[0],0x140a44260);
        if(!refs.Player){Script_Error_VR(script,"Check_AI_Story_Flag -- invalid type for parameter 1.  Expected player");return nullptr;}
        refs.Name=Lua_Cast_WK(args->Values.First[1],0x140a157d0);
        if(!refs.Name){Script_Error_VR(script,"Check_AI_Story_Flag -- invalid type for parameter 2.  Expected string");return nullptr;}
        refs.Object=Lua_Cast_WK(args->Values.First[2],0x140a43b18);
        refs.Target=Lua_Cast_WK(args->Values.First[2],0x140a44280);
        void* gameObject=nullptr;
        if(refs.Object){gameObject=static_cast<luascript::GameObjectWrapper*>(refs.Object)->Object;
            if(!gameObject){Script_Error_VR(script,"Check_AI_Story_Flag -- target specified is dead; unable to check flag.");return nullptr;}}
        else if(refs.Target){auto* target=static_cast<Lua_Target_WK*>(refs.Target)->Target;
            if(!target){Script_Error_VR(script,"Check_AI_Story_Flag -- target specified is dead; unable to check flag.");return nullptr;}
            gameObject=Virtual_WK<void*>(target,6);
            if(!gameObject){game_stl::String text;game_stl::Construct_Empty(&text);
                engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{auto* returned=Virtual_WK<game_stl::String*>(target,10,&text);
                    Script_Error_VR(script,"Check_AI_Story_Flag -- target %s is not a game object; unable to check story flag.",returned->c_str());});return nullptr;}}
        refs.Boolean=Lua_Cast_WK(args->Values.First[3],0x140a157b0);
        if(!refs.Boolean){Script_Error_VR(script,"Check_AI_Story_Flag -- invalid type for parameter 4; expected boolean.");return nullptr;}
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        const auto modeId=mode?Virtual_WK<std::int32_t>(mode,28):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        auto* player=static_cast<Player_AI_WK*>(static_cast<Lua_Player_WK*>(refs.Player)->Player);
        auto* ai=player&&player->AI?static_cast<AI_Flags_WK*>(Find_Current_Global_Child_ST(player->AI,modeId)):nullptr;
        if(!ai){Script_Error_VR(script,"Check_AI_Story_Flag -- could not locate tactical AI manager.");return nullptr;}
        const auto key=reinterpret_cast<std::uint64_t>(gameObject);auto* name=static_cast<Lua_String_WK*>(refs.Name);
        const auto found=static_cast<std::uint8_t>(Lookup_Composite_Flag_KZ(ai->Flags,&name->Value,key));
        if(found && static_cast<Lua_Bool_WK*>(refs.Boolean)->Value)Set_Composite_Flag_QL(ai->Flags,&name->Value,key,0);
        auto* value=luascript::New_Bool(false);reinterpret_cast<Lua_Bool_WK*>(value)->Value=found;
        return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),value);
    });
}
REIMPL_REPLACE(0x1406a2f90,leaf::Check_AI_Story_Flag_WK);
void* Project_By_Unit_Range_WK(void* self,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_WK*>(arguments);const auto count=args->Values.Last-args->Values.First;
    if(count!=2){Script_Error_VR(script,"Project_By_Unit_Range -- invalid number of parameters.  Expected 2 got %d.",count);return nullptr;}
    // Signature from 0x14069f73e: rcx mode only, AL tactical predicate, slot 30.
    if(!Virtual_WK<std::uint8_t>(*engine::modes::Manager_Field<void*,0x38>(),30)){Script_Error_VR(script,"Project_By_Unit_Range -- this function is only valid in tactical.");return nullptr;}
    void* wrapper=Lua_Cast_WK(args->Values.First[0],0x140a43b18);
    if(!wrapper){Script_Error_VR(script,"Project_By_Unit_Range -- invalid type for parameter 1.  Expected game object.");return nullptr;}
    return engine::lua::With_Reference(wrapper,[&]()->void* {
    auto getObject=[&](){return reinterpret_cast<Range_Object_WK*>(static_cast<luascript::GameObjectWrapper*>(wrapper)->Object);};
    if(!getObject()){Script_Error_VR(script,"Project_By_Unit_Range -- target is already dead.");return nullptr;}
    float position[3];if(!(Resolve_Wrapper_Position_PU(args->Values.First[1],position,nullptr)&0xff)){Script_Error_VR(script,"Project_By_Unit_Range -- unable to extract a position from parameter 2.");return nullptr;}
    auto* object=getObject();float x=position[0]-object->Position[0],z=position[2]-object->Position[2],y=position[1]-object->Position[1];
    if(x==0 && y==0 && z==0){Lua_Warning_WA(script,"Project_By_Unit_Range -- unable to project: positions are identical.");return nullptr;}
    const float square=(x*x+y*y)+z*z;
    if(square>0){float half=square*0.5f;const auto bits=std::bit_cast<std::int32_t>(square);float inv=std::bit_cast<float>(std::int32_t{0x5f375a86}-(bits>>1));
        inv*=1.5f-(half*inv)*inv;inv*=1.5f-(half*inv)*inv;x*=inv;y=inv*y;z=inv*z;}
    object=getObject();if(object->Behavior!=0xff)object=static_cast<Range_Object_WK*>(Get_First_Node_Link(object->Link));
    float projected[3];
    if(!object){auto* value=Create_Record820_From_Triple_Entry(position);return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(value));}
    float range=Get_Object_Scale_WI(object->Type,object);
    for(std::int32_t i=0;i<(object->Components?object->Components->Count:0);++i){auto* component=static_cast<Object_Component_WK*>(Vector_Element_Or_Null(object,i));if(!component)continue;auto* type=component->Type;
        if(type->Damageable && type && type->Damageable==1 && 0.0f>=component->Health)continue;
        if(type->Kind-5<=5){const float candidate=type->Range;if(!(range>candidate))range=candidate;}}
    projected[2]=position[2]+z*range;projected[1]=position[1]+y*range;projected[0]=position[0]+x*range;
    float bounds[6]; // Signature from 0x14069fa87: rcx mode, rdx box output; slot 63.
    Virtual_WK<void>(*engine::modes::Manager_Field<void*,0x38>(),63,bounds);
    for(int i=0;i<2;++i){const float low=bounds[i]-bounds[i+3],high=bounds[i]+bounds[i+3];if(low>projected[i])projected[i]=low;else projected[i]=high<projected[i]?high:projected[i];}
    auto* value=Create_Record820_From_Triple_Entry(projected);return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(value));
    });
}
REIMPL_REPLACE(0x14069f6f0,leaf::Project_By_Unit_Range_WK);
}

#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct Queue_Key_WK {std::uint8_t Pad[0x28];std::int32_t Key;};
struct Queue_Object_WK {std::uint8_t Pad[0x48];Queue_Key_WK** Key;};
struct Queue_Entry_WK {std::uint8_t Pad[0x38];float Cost,Remaining;std::uint8_t Gap40[8];void* Object;};
struct Queue_Value_WK {std::uint8_t Pad[0x44];float Free;std::uint8_t Gap48[4];float Other;std::uint8_t Gap50[0x18];game_stl::Vector<Queue_Entry_WK*> Entries;};
struct Queue_Node_WK {void* Next;Queue_Node_WK* Previous;std::int32_t Key;std::uint32_t Padding;Queue_Value_WK* Value;};
struct Queue_Bucket_WK {Queue_Node_WK* First;Queue_Node_WK* Last;};
struct Queue_Link_WK {std::uint8_t Pad[0x28];void* Object;};
struct Queue_Manager_WK {std::uint8_t Pad[0x28];Queue_Link_WK* Link;std::uint8_t Gap30[4];std::int32_t Status;};
struct Production_Queue_WK {std::uint8_t Pad[0x30];Queue_Node_WK* Head;std::uint8_t Gap38[8];Queue_Bucket_WK* Buckets;std::uint8_t Gap48[0x10];std::uint64_t Mask;std::uint8_t Gap60[0x18];Queue_Manager_WK* Manager;float Total;};
static_assert(offsetof(Queue_Key_WK,Key)==0x28);
static_assert(offsetof(Queue_Object_WK,Key)==0x48);
static_assert(offsetof(Queue_Entry_WK,Cost)==0x38);
static_assert(offsetof(Queue_Entry_WK,Remaining)==0x3c);
static_assert(offsetof(Queue_Entry_WK,Object)==0x48);
static_assert(offsetof(Queue_Value_WK,Free)==0x44);
static_assert(offsetof(Queue_Value_WK,Other)==0x4c);
static_assert(offsetof(Queue_Value_WK,Entries)==0x68);
static_assert(offsetof(Queue_Node_WK,Previous)==8);
static_assert(offsetof(Queue_Node_WK,Key)==0x10);
static_assert(offsetof(Queue_Node_WK,Value)==0x18);
static_assert(offsetof(Queue_Link_WK,Object)==0x28);
static_assert(offsetof(Queue_Manager_WK,Link)==0x28);
static_assert(offsetof(Queue_Manager_WK,Status)==0x34);
static_assert(offsetof(Production_Queue_WK,Head)==0x30);
static_assert(offsetof(Production_Queue_WK,Buckets)==0x40);
static_assert(offsetof(Production_Queue_WK,Mask)==0x58);
static_assert(offsetof(Production_Queue_WK,Manager)==0x78);
static_assert(offsetof(Production_Queue_WK,Total)==0x80);
struct Binding_Node_WK {Binding_Node_WK* Next;void* Previous;std::uint32_t Key;std::uint32_t Padding;void* Value;};
struct Binding_Input_WK {std::uint8_t Pad[0x10];Binding_Node_WK* Head;std::uint64_t Count;std::uint8_t Gap20[0x28];double Value;std::int32_t Time;};
static_assert(offsetof(Binding_Node_WK,Key)==0x10);
static_assert(offsetof(Binding_Node_WK,Value)==0x18);
static_assert(offsetof(Binding_Input_WK,Head)==0x10);
static_assert(offsetof(Binding_Input_WK,Count)==0x18);
static_assert(offsetof(Binding_Input_WK,Value)==0x48);
static_assert(offsetof(Binding_Input_WK,Time)==0x50);
void Console_Text_WK(game_stl::String* text) {leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),text);}
void Console_Long_WK(std::uintptr_t address) {game_stl::String text;text.Pointer=static_cast<char*>(game_stl::Game_New(32));text.Size=20;text.Capacity=31;std::memcpy(text.Pointer,reimpl::at<char>(address),20);text.Pointer[20]=0;Console_Text_WK(&text);game_stl::Tidy(&text);}
void Console_Number_WK(std::uintptr_t prefix,std::uint64_t size) {
    game_stl::String source;source.Pointer=nullptr;std::memcpy(source.Buffer,reimpl::at<char>(prefix),size);source.Buffer[size]=0;source.Size=size;source.Capacity=15;
    auto* buffer=reimpl::at<char>(0x140b3ac00);auto length=std::strlen(buffer);game_stl::String* result=&source;
    if(length<=15-size){source.Size+=length;std::memmove(source.Buffer+size,buffer,length);source.Buffer[size+length]=0;}
    else result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&source,length,0,buffer,length));
    game_stl::String destination=*result;game_stl::Construct_Empty(result);Console_Text_WK(&destination);game_stl::Tidy(&destination);game_stl::Tidy(&source);
}
}
namespace leaf {
void Remove_Queued_Production_WK(void* self,void* object) {
    auto* s=static_cast<Production_Queue_WK*>(self);if(s->Manager->Status)return;
    auto key=(*static_cast<Queue_Object_WK*>(object)->Key)->Key;auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    auto hash=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);if(hash<0)hash+=0x7fffffff;
    auto& bucket=s->Buckets[static_cast<std::uint64_t>(hash)&s->Mask];auto* node=bucket.Last;
    if(node==s->Head)node=nullptr;else {while(key<node->Key){if(node==bucket.First){node=nullptr;break;}node=node->Previous;}if(node && node->Key<key)node=nullptr;}
    // No category means no queued record to refund. The map sentinel
    // owns only the ring links and has no category payload.
    if(!node||!node->Value)return;
    auto* value=node->Value;auto* end=value->Entries.Last;
    for(auto* slot=value->Entries.First;slot!=end;++slot){auto* entry=*slot;if(entry->Object!=object)continue;
        const float sum=entry->Remaining+entry->Cost;value->Free=sum+value->Free;
        reimpl::original<void(*)(void*,std::uintptr_t)>(0x140693720)(entry->Object,0);
        // Signature from call site 0x1406149b3: rcx entry, edx deleting flag; slot 0.
        if(*slot)Virtual_WK<void*>(*slot,0,std::uint32_t{1});
        value=node->Value;std::memmove(slot,slot+1,static_cast<std::size_t>(value->Entries.Last-(slot+1))*8);--value->Entries.Last;
        if(!(sum>0) || s->Manager->Status)return;if(!(Flag62_Zero_Or_Global_Byte(s->Manager->Link->Object)&0xff))return;
        if(!::engine::lua::Wrapped_Object_Value<void*>(object))return;
        const float spent=Select_Production_Within_Budget_WE(::engine::lua::Wrapped_Object_Value<void*>(object),sum);
        node->Value->Free-=spent;node->Value->Other-=spent;s->Total=spent+s->Total;return;
    }
}
REIMPL_REPLACE(0x140614880,leaf::Remove_Queued_Production_WK);
void Print_Parameter_Bindings_WK(void* self,void* input) {
    auto* s=static_cast<Binding_Input_WK*>(input);Console_Long_WK(0x1408b4100);Console_Long_WK(0x1408b4118);
    if(!s->Count){game_stl::String text;game_stl::Construct_Empty(&text);std::memcpy(text.Buffer,reimpl::at<char>(0x1408b4130),14);text.Size=13;Console_Text_WK(&text);game_stl::Tidy(&text);}
    else for(auto* node=s->Head->Next;node!=s->Head;node=node->Next)if(node->Value)Print_Script_Value_A_VQ(self,node->Key,node->Value);
    const auto ticks=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(s->Time));
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3ac00),reimpl::at<char>(0x140803a5c),static_cast<double>(static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));Console_Number_WK(0x1408b4140,5);
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3ac00),reimpl::at<char>(0x140803a5c),s->Value);Console_Number_WK(0x1408b4148,7);Console_Long_WK(0x1408b4100);
}
REIMPL_REPLACE(0x1406d8710,leaf::Print_Parameter_Bindings_WK);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
namespace {
struct Eligible_Player_WK {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Gap50[0x18];void* Faction;std::uint8_t Gap70[0x14];std::int32_t Tech,Level;};
struct Eligible_Type_WK {std::uint8_t Pad[0x21];std::uint8_t Disabled;std::uint8_t Gap22[7];std::uint8_t Flag29,Flag2a;std::uint8_t Gap2b[0x96];std::uint8_t Unlock,Override;std::uint8_t Gapc3[0x7b9];std::int32_t Limit;std::uint8_t Gap880[0x14];std::int32_t RequiredLevel;std::uint8_t Gap898[4];std::int32_t Tech;std::uint8_t Gap8a0[0x6b0];std::uint8_t Factions[0x10];std::int32_t FactionCount;};
struct Eligible_Object_WK {std::uint8_t Pad[0x298];void* Type;std::uint8_t Gap2a0[0x98];std::uint8_t Production;};
struct Owner_Ids_WK {std::uint32_t Unknown;std::int32_t Owner;std::uint32_t Unknown8;std::int32_t OriginalOwner;};
static_assert(offsetof(Eligible_Player_WK,Id)==0x4c);
static_assert(offsetof(Eligible_Player_WK,Faction)==0x68);
static_assert(offsetof(Eligible_Player_WK,Tech)==0x84);
static_assert(offsetof(Eligible_Player_WK,Level)==0x88);
static_assert(offsetof(Eligible_Type_WK,Disabled)==0x21);
static_assert(offsetof(Eligible_Type_WK,Flag29)==0x29);
static_assert(offsetof(Eligible_Type_WK,Flag2a)==0x2a);
static_assert(offsetof(Eligible_Type_WK,Unlock)==0xc1);
static_assert(offsetof(Eligible_Type_WK,Override)==0xc2);
static_assert(offsetof(Eligible_Type_WK,Limit)==0x87c);
static_assert(offsetof(Eligible_Type_WK,RequiredLevel)==0x894);
static_assert(offsetof(Eligible_Type_WK,Tech)==0x89c);
static_assert(offsetof(Eligible_Type_WK,Factions)==0xf50);
static_assert(offsetof(Eligible_Type_WK,FactionCount)==0xf60);
static_assert(offsetof(Eligible_Object_WK,Type)==0x298);
static_assert(offsetof(Eligible_Object_WK,Production)==0x338);
static_assert(offsetof(Owner_Ids_WK,Owner)==4);
static_assert(offsetof(Owner_Ids_WK,OriginalOwner)==0xc);
bool Type_Bit_WK(void* type,std::int32_t bit){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1);}
}
namespace leaf {
bool Can_Queue_Production_WK(void* self,void* rawType,void* rawObject) {
    auto* s=static_cast<Eligible_Player_WK*>(self);auto* type=static_cast<Eligible_Type_WK*>(rawType);auto* object=static_cast<Eligible_Object_WK*>(rawObject);
    if(!type || !object || object->Production==0xff || type->Disabled==1 || static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))<=0)return false;
    if(type->Tech>s->Tech || type->Tech>s->Level || (type->RequiredLevel && (s->Tech!=type->Tech || type->RequiredLevel>s->Level)))return false;
    if(reimpl::original<bool(*)(const void*,const void*)>(0x140282550)(self,type)==1)return false;
    if(type->Unlock==1 && !statics::Contains_Pointer<0x1b0,0x1b8>(self,type) && !type->Override)return false;
    auto owner=static_cast<Owner_Ids_WK*>(Get_Cached_Owner_Value_KR(object))->Owner;auto* ids=static_cast<Owner_Ids_WK*>(Get_Cached_Owner_Value_KR(object));
    if(owner!=s->Id || ids->OriginalOwner!=owner || type->Flag2a || type->Flag29 || Type_Bit_WK(type,5)==1)return false;
    // Signature from call sites 0x1402802c2/2d3: rcx object, edx behavior id, rax pointer; slot 2.
    void* production=Virtual_WK<void*>(object,2,std::uint32_t{3});void* queue=Virtual_WK<void*>(object,2,std::uint32_t{6});
    if(!List_Contains_Pointer(type,s->Faction) || !Check_Required_Object_Types_OO(self,object,type,nullptr))return false;
    if(Type_Bit_WK(type,0x5f)){
        auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8af0)(production,object);count+=Count_Production_Flag_CQ(queue,object,0x5f);
        if(count>=reimpl::original<std::int32_t(*)(const std::uint8_t*,const std::uint8_t*)>(0x140372740)(static_cast<const std::uint8_t*>(object->Type),reinterpret_cast<const std::uint8_t*>(object)))return false;
    }else if(Type_Bit_WK(type,0x60)){
        auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b10)(production,object);count+=Count_Production_Flag_CQ(queue,object,0x60);
        if(count>=reimpl::original<std::int32_t(*)(const std::uint8_t*,const std::uint8_t*)>(0x140372760)(static_cast<const std::uint8_t*>(object->Type),reinterpret_cast<const std::uint8_t*>(object)))return false;
    }
    if(type->FactionCount>0 && !Pair_List_Contains_Key(type->Factions,object->Type))return false;
    for(auto bit:{0x5f,0x60})if(Type_Bit_WK(type,bit)==1 && type->Limit>=0){
        auto count=reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x1403f94f0)(production,object,reinterpret_cast<std::uint64_t>(type));
        auto other=reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x140401ac0)(queue,object,reinterpret_cast<std::uint64_t>(type));if(other+count>=type->Limit)return false;
    }
    if(Flag_B9_Or_Linked_2C8_Entry(object->Type,object)&0xff)return true;
    return !Type_Bit_WK(type,0x5b) && !Type_Bit_WK(type,0x5d) && !Type_Bit_WK(type,0x5f);
}
REIMPL_REPLACE(0x140280190,leaf::Can_Queue_Production_WK);
}

#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
struct Minimap_Record_WK {std::uint8_t Data[0x54];};
struct Render_Minimap_WK {game_stl::Vector<Minimap_Record_WK> Records[3];std::uint8_t Gap48[0x5c];float Left,Bottom,Right,Top;std::uint8_t Gapb4[4];void* Base;void* Background;void* Overlay;void* Border;void* Grid;void* Icons;std::uint8_t Gape8[0x30];void* Selected[2];std::int32_t Selection;std::uint8_t Gap12c[0x2c];std::uint8_t Camera[0x74];float U0,V0,U1,V1;};
static_assert(sizeof(Minimap_Record_WK)==0x54);
static_assert(offsetof(Render_Minimap_WK,Records)==0);
static_assert(offsetof(Render_Minimap_WK,Left)==0xa4);
static_assert(offsetof(Render_Minimap_WK,Bottom)==0xa8);
static_assert(offsetof(Render_Minimap_WK,Right)==0xac);
static_assert(offsetof(Render_Minimap_WK,Top)==0xb0);
static_assert(offsetof(Render_Minimap_WK,Base)==0xb8);
static_assert(offsetof(Render_Minimap_WK,Background)==0xc0);
static_assert(offsetof(Render_Minimap_WK,Overlay)==0xc8);
static_assert(offsetof(Render_Minimap_WK,Border)==0xd0);
static_assert(offsetof(Render_Minimap_WK,Grid)==0xd8);
static_assert(offsetof(Render_Minimap_WK,Icons)==0xe0);
static_assert(offsetof(Render_Minimap_WK,Selected)==0x118);
static_assert(offsetof(Render_Minimap_WK,Selection)==0x128);
static_assert(offsetof(Render_Minimap_WK,Camera)==0x158);
static_assert(offsetof(Render_Minimap_WK,U0)==0x1cc);
static_assert(offsetof(Render_Minimap_WK,V0)==0x1d0);
static_assert(offsetof(Render_Minimap_WK,U1)==0x1d4);
static_assert(offsetof(Render_Minimap_WK,V1)==0x1d8);
void Minimap_Texture_WK(void* texture,std::uint8_t flags){::Set_Slot_Object_Flags(0,texture,flags,flags);}
}
namespace leaf {
void Render_Minimap_WK(void* self) {
    auto* s=static_cast<::Render_Minimap_WK*>(self);Upload_Minimap_Pixels_VZ(s);std::int32_t buffer=0;
    std::uint32_t count=(s->Overlay!=nullptr)+(s->Border!=nullptr)+(s->Selected[s->Selection]!=nullptr)+(s->Background!=nullptr)+(s->Grid!=nullptr)+(s->Base!=nullptr);
    if(s->Icons)count+=static_cast<std::uint32_t>(s->Records[2].Last-s->Records[2].First)+static_cast<std::uint32_t>(s->Records[1].Last-s->Records[1].First)+static_cast<std::uint32_t>(s->Records[0].Last-s->Records[0].First);
    Lock_Vertex_Ring_TL(static_cast<std::int32_t>(count*4+8),&buffer);
    std::uint32_t overlay=~0U,border=~0U,selected=~0U,background=~0U,grid=~0U,base=~0U;std::int32_t starts[3]={-1,-1,-1};
    if(s->Overlay)overlay=Write_Scaled_Quad_KK(s,1,~0U);
    auto first=static_cast<std::int32_t>(Build_Quad_Vertices_LR(s,&s->Records[0],&starts[0]));
    if(s->Border)border=Write_Scaled_Quad_KK(s,1,~0U);
    if(s->Selected[s->Selection])selected=Write_Scaled_Quad_KK(s,1,~0U);
    if(s->Background)background=Write_Scaled_Quad_KK(s,1,~0U);
    if(s->Grid)grid=Write_Scaled_Quad_KK(s,25,~0U);
    if(s->Base)base=Write_Scaled_Quad_KK(s,1,~0U);
    auto second=static_cast<std::int32_t>(Build_Quad_Vertices_LR(s,&s->Records[1],&starts[1]));auto third=static_cast<std::int32_t>(Build_Quad_Vertices_LR(s,&s->Records[2],&starts[2]));auto outline=Build_Quad_Outline_KX(s);Unlock_Vertex_Buffer_TY();
    // Original .rdata constants at 0x1408007c0/0x1407ffaf8 are 0.5/1.0.
    s->U0=(s->Left+1.0f)*0.5f;s->V0=0.5f-s->Top*0.5f;s->U1=(s->Right+1.0f)*0.5f;s->V1=0.5f-s->Bottom*0.5f;Apply_Camera_Range_TD(s->Camera);
    std::uint32_t matrix[12];std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),sizeof(matrix));Set_Matrix_And_Enable_SQ(matrix);
    auto draw=[&](std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,std::int32_t type){Draw_Buffer_Primitives_SO(buffer,start,-1,0,vertices,primitives,type,2,0,0);};
    if(s->Overlay){Minimap_Texture_WK(s->Overlay,1);draw(overlay,4,1,4);}
    if(first>0){Minimap_Texture_WK(s->Icons,1);draw(starts[0],first*4,first,4);}
    if(s->Border){Minimap_Texture_WK(s->Border,1);draw(border,4,1,4);}
    if(s->Selected[s->Selection]){Minimap_Texture_WK(s->Selected[s->Selection],1);draw(selected,4,1,4);}
    if(s->Background){Minimap_Texture_WK(s->Background,1);draw(background,4,1,4);}
    if(s->Grid){Minimap_Texture_WK(s->Grid,0);draw(grid,4,1,4);}
    if(s->Base){Minimap_Texture_WK(s->Base,1);draw(base,4,1,4);}
    auto total=third+second;if(total>0){Minimap_Texture_WK(s->Icons,1);draw(second>0?starts[1]:starts[2],total*4,total,4);}
    Minimap_Texture_WK(nullptr,1);draw(outline,8,4,3);
}
REIMPL_REPLACE(0x14026a7d0,leaf::Render_Minimap_WK);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
namespace {
struct Speech_Node_WK {Speech_Node_WK* Left;Speech_Node_WK* Parent;Speech_Node_WK* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];game_stl::String Name;};
static_assert(offsetof(Speech_Node_WK,Left)==0);
static_assert(offsetof(Speech_Node_WK,Parent)==8);
static_assert(offsetof(Speech_Node_WK,Right)==0x10);
static_assert(offsetof(Speech_Node_WK,Nil)==0x19);
static_assert(offsetof(Speech_Node_WK,Name)==0x20);
struct Speech_Archives_WK {std::int32_t* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Speech_Archives_WK,Data)==0);
static_assert(offsetof(Speech_Archives_WK,Count)==8);
static_assert(offsetof(Speech_Archives_WK,Capacity)==0xc);
}
namespace leaf {
void Close_Speech_State_WK() {
    if(!*reimpl::at<std::uint8_t>(0x140a62198))return;
    void* file=reimpl::original<void*(*)(const char*,const char*)>(0x14078013c)(*reimpl::at<const char*>(0x140a11cb0),reimpl::at<char>(0x140816db0));
    if(file){for(auto* node=(*reimpl::at<Speech_Node_WK*>(0x140a621b0))->Left;node!=*reimpl::at<Speech_Node_WK*>(0x140a621b0);){
        reimpl::original<std::int32_t(*)(void*,const wchar_t*,...)>(0x1400e9400)(file,reimpl::at<const wchar_t>(0x140816db4),node->Name.c_str());
        if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
    }reimpl::original<std::int32_t(*)(void*)>(0x14077ff48)(file);}
    Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=1;Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),1);
    *reimpl::at<std::uint32_t>(0x140a6219c)=0;*reimpl::at<std::int32_t>(0x140a11c88)=-1;*reimpl::at<std::int32_t>(0x140a11c8c)=-1;
    Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a621a0));void* second=*reimpl::at<void*>(0x140a621a8);*reimpl::at<void*>(0x140a621a0)=nullptr;Clear_Owned_Text_Arrays_KW(second);*reimpl::at<void*>(0x140a621a8)=nullptr;
    auto* archives=reimpl::at<Speech_Archives_WK>(0x140a11ca0);for(std::int32_t i=0;i<archives->Count;++i)Remove_Archive_Id_TX(The_Archive_Manager(),archives->Data[i]);
    if(archives->Data){if(archives->Capacity&0x80000000U){
        // Verified game IAT slots: GetProcessHeap and HeapFree.
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,archives->Data);
    }else game_stl::Game_Delete(archives->Data,0);archives->Capacity&=0x80000000U;archives->Data=nullptr;archives->Count=0;}
    *reimpl::at<std::uint8_t>(0x140a62198)=0;
}
REIMPL_REPLACE(0x1400e5ea0,leaf::Close_Speech_State_WK);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Text_Renderer_WK {std::uint8_t Pad[0x48];void* Renderer;};
struct Text_Behavior_WK {std::uint8_t Pad[0x20];Text_Renderer_WK* Context;};
struct Object_Text_Type_WK {std::uint8_t Pad[0x140];game_stl::WString Name;};
struct Object_Text_Display_WK {std::uint8_t Pad[0x40];void* Reference;};
struct Text_Object_WK {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Gap5c[0x23c];Object_Text_Type_WK* Type;std::uint8_t Gap2a0[8];Object_Text_Display_WK* Display;std::uint8_t Gap2b0[8];Text_Behavior_WK* Behavior;};
struct Text_Player_WK {std::uint8_t Pad[0x68];void* Faction;};
struct Text_Faction_WK {std::uint8_t Pad[0xb8];float Color[4];};
static_assert(offsetof(Text_Renderer_WK,Renderer)==0x48);
static_assert(offsetof(Text_Behavior_WK,Context)==0x20);
static_assert(offsetof(Object_Text_Type_WK,Name)==0x140);
static_assert(offsetof(Object_Text_Display_WK,Reference)==0x40);
static_assert(offsetof(Text_Object_WK,Owner)==0x58);
static_assert(offsetof(Text_Object_WK,Type)==0x298);
static_assert(offsetof(Text_Object_WK,Display)==0x2a8);
static_assert(offsetof(Text_Object_WK,Behavior)==0x2b8);
static_assert(offsetof(Text_Player_WK,Faction)==0x68);
static_assert(offsetof(Text_Faction_WK,Color)==0xb8);
// DrawTextClass's RefCountClass subobject: signature from call sites
// 0x1403a4553/4781/4798; only rcx is defined, slots 1/0, return ignored.
void Text_Reference_WK(Object_Text_Display_WK* display,std::size_t slot){Virtual_WK<void>(&display->Reference,slot);}
}
namespace leaf {
void Update_Object_Text_WK(void* self) {
    auto* s=static_cast<Text_Object_WK*>(self);
    if(s->Display){Remove_From_Six_Render_Lists_CE(s->Behavior->Context->Renderer,s->Display);if(s->Display){Text_Reference_WK(s->Display,1);s->Display=nullptr;}}
    double value=0;
    auto* dataManager=engine::ai::Get_Data_Manager();
    if(Evaluate_Planner_WC(dataManager,s,&value)){
        char buffer[128];
        // Verified IAT 0x1407fd848 is wsprintfA; .rdata multiplier is 100.0.
        (*reimpl::at<std::int32_t(*)(char*,const char*,...)>(reimpl::Import::USER32_wsprintfA))(buffer,reimpl::at<char>(0x14086659c),s->Type->Name.c_str(),_mm_cvttsd_si32(_mm_set_sd(value*100.0)));
        game_stl::String narrow;narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=15;Assign_String_TA(&narrow,buffer,std::strlen(buffer));game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));game_stl::Tidy(&narrow);
        auto* storage=game_stl::Game_New(0xc8);Object_Text_Display_WK* display=nullptr;
        if(storage){
            // Signature from call site 0x1403a46f7: rcx context only, rax pointer; slot 67.
            void* source=Virtual_WK<void*>(s->Behavior->Context,67);
            auto* player=static_cast<Text_Player_WK*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner));
            auto* faction=static_cast<Text_Faction_WK*>(player?player->Faction:nullptr);float color[4];auto* copied=Copy_Float4(color,faction?faction->Color:reinterpret_cast<const float*>(std::uintptr_t{0xb8}));
            display=static_cast<Object_Text_Display_WK*>(Construct_Positioned_Draw_Text_TZ(storage,&wide,0.5f,0.5f,copied,source,0,1));
        }
        if(s->Display!=display){if(s->Display)Text_Reference_WK(s->Display,1);s->Display=display;if(display)Text_Reference_WK(display,0);}game_stl::Tidy(&wide);
    }
    if(s->Display){reimpl::original<void(*)(void*,void*)>(0x14025c080)(s->Behavior->Context->Renderer,s->Display);Add_Item_Once_To_Set_178(s->Behavior,s);}
}
REIMPL_REPLACE(0x1403a4510,leaf::Update_Object_Text_WK);
}

#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace {
// Command-bar component XML settings. Member boundaries follow constructor stores.
struct Command_Settings_WK {
 game_stl::String Name,Text;game_stl::Vector<game_stl::String> Labels,Descriptions;game_stl::String Icon;game_stl::Vector<game_stl::String> Images,States;game_stl::String Tooltip,Help,Style;game_stl::Vector<game_stl::String> Actions,Conditions;game_stl::String Font,Sound;game_stl::Vector<game_stl::String> Bindings,Children,Animations,Events;game_stl::String Caption;game_stl::Vector<game_stl::String> DisplayNames,Resources;game_stl::String Texture,Highlight,Disabled,Selected,Background;game_stl::Vector<void*> Entries;std::uint64_t EntryState[2];std::uint32_t Numeric[20];float Colors[4][4];float Scale,Delay,Amount,Position[2];std::uint8_t Gaps3ac[8];std::int32_t Mode;std::uint8_t Gap3b8[4];std::int32_t Index;game_stl::String Group;std::uint8_t Flags[7];
};
static_assert(offsetof(Command_Settings_WK,Name)==0x0);
static_assert(offsetof(Command_Settings_WK,Text)==0x20);
static_assert(offsetof(Command_Settings_WK,Labels)==0x40);
static_assert(offsetof(Command_Settings_WK,Descriptions)==0x58);
static_assert(offsetof(Command_Settings_WK,Icon)==0x70);
static_assert(offsetof(Command_Settings_WK,Images)==0x90);
static_assert(offsetof(Command_Settings_WK,States)==0xa8);
static_assert(offsetof(Command_Settings_WK,Tooltip)==0xc0);
static_assert(offsetof(Command_Settings_WK,Help)==0xe0);
static_assert(offsetof(Command_Settings_WK,Style)==0x100);
static_assert(offsetof(Command_Settings_WK,Actions)==0x120);
static_assert(offsetof(Command_Settings_WK,Conditions)==0x138);
static_assert(offsetof(Command_Settings_WK,Font)==0x150);
static_assert(offsetof(Command_Settings_WK,Sound)==0x170);
static_assert(offsetof(Command_Settings_WK,Bindings)==0x190);
static_assert(offsetof(Command_Settings_WK,Children)==0x1a8);
static_assert(offsetof(Command_Settings_WK,Animations)==0x1c0);
static_assert(offsetof(Command_Settings_WK,Events)==0x1d8);
static_assert(offsetof(Command_Settings_WK,Caption)==0x1f0);
static_assert(offsetof(Command_Settings_WK,DisplayNames)==0x210);
static_assert(offsetof(Command_Settings_WK,Resources)==0x228);
static_assert(offsetof(Command_Settings_WK,Texture)==0x240);
static_assert(offsetof(Command_Settings_WK,Highlight)==0x260);
static_assert(offsetof(Command_Settings_WK,Disabled)==0x280);
static_assert(offsetof(Command_Settings_WK,Selected)==0x2a0);
static_assert(offsetof(Command_Settings_WK,Background)==0x2c0);
static_assert(offsetof(Command_Settings_WK,Entries)==0x2e0);
static_assert(offsetof(Command_Settings_WK,EntryState)==0x2f8);
static_assert(offsetof(Command_Settings_WK,Numeric)==0x308);
static_assert(offsetof(Command_Settings_WK,Colors)==0x358);
static_assert(offsetof(Command_Settings_WK,Scale)==0x398);
static_assert(offsetof(Command_Settings_WK,Delay)==0x39c);
static_assert(offsetof(Command_Settings_WK,Amount)==0x3a0);
static_assert(offsetof(Command_Settings_WK,Position)==0x3a4);
static_assert(offsetof(Command_Settings_WK,Mode)==0x3b4);
static_assert(offsetof(Command_Settings_WK,Index)==0x3bc);
static_assert(offsetof(Command_Settings_WK,Group)==0x3c0);
static_assert(offsetof(Command_Settings_WK,Flags)==0x3e0);

void Initialize_Setting_String_WK(game_stl::String* text){text->Pointer=nullptr;text->Size=0;text->Capacity=15;}
void Clear_Setting_String_WK(game_stl::String* text){text->Size=0;const_cast<char*>(text->c_str())[0]=0;}
void Clear_Setting_Vector_WK(game_stl::Vector<game_stl::String>* values){auto* end=values->Last;for(auto* p=values->First;p!=end;++p)game_stl::Tidy(p);values->Last=values->First;}
}
namespace leaf {
void* Construct_Command_Settings_WK(void* self,void* cursor){
 auto* s=static_cast<Command_Settings_WK*>(self);
 for(auto* text:{&s->Name,&s->Text,&s->Icon,&s->Tooltip,&s->Help,&s->Style,&s->Font,&s->Sound,&s->Caption,&s->Texture,&s->Highlight,&s->Disabled,&s->Selected})Initialize_Setting_String_WK(text);
 for(auto* values:{&s->Labels,&s->Descriptions,&s->Images,&s->States,&s->Actions,&s->Conditions,&s->Bindings,&s->Children,&s->Animations,&s->Events,&s->DisplayNames,&s->Resources}){values->First=values->Last=values->End=nullptr;}
 s->Entries.First=s->Entries.Last=s->Entries.End=nullptr;s->EntryState[0]=s->EntryState[1]=0;s->Numeric[0]=s->Numeric[1]=0x5d5e0b6b;for(unsigned i=2;i<20;++i)s->Numeric[i]=0;
 Initialize_Setting_String_WK(&s->Background);for(auto& color:s->Colors)Float4_Set_One(color);
 s->Flags[5]&=8;s->Flags[0]&=0x40;s->Flags[5]|=0x80;s->Flags[6]&=0xfe;s->Flags[4]=(s->Flags[4]&0x9f)|3;
 s->Scale=1.0f;s->Delay=0.2f;s->Amount=0;s->Position[0]=s->Position[1]=0;s->Mode=2;s->Index=0;Initialize_Setting_String_WK(&s->Group);s->Flags[1]=0;s->Flags[2]=2;s->Flags[3]=0;
 Clear_Setting_String_WK(&s->Text);Clear_Setting_Vector_WK(&s->Labels);Clear_Setting_Vector_WK(&s->Descriptions);Clear_Setting_String_WK(&s->Icon);Clear_Setting_Vector_WK(&s->States);Clear_Setting_String_WK(&s->Tooltip);Clear_Setting_Vector_WK(&s->Actions);
 for(auto* text:{&s->Font,&s->Selected,&s->Background,&s->Group})Clear_Setting_String_WK(text);
 leaf_f::Float4_From_Byte_Args(s->Colors[0],255,255,255,255);leaf_f::Float4_From_Byte_Args(s->Colors[3],255,255,255,255);
 try {
 if(cursor){Parse_Command_Bar_Component_Entries_VQ(s,cursor);for(auto* text=s->DisplayNames.First;text!=s->DisplayNames.Last;++text){auto* data=const_cast<char*>(text->c_str());auto* end=data+text->Size;for(;data!=end;++data)if(*data=='_')*data=' ';}}
 } catch(...) { Destroy_String_Settings_LS(self); throw; }
 return self;
}
REIMPL_REPLACE(0x140348a50,leaf::Construct_Command_Settings_WK);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
namespace {
struct Submesh_WK {void* Mesh;void* Effect;};
struct Submeshes_WK {std::uint64_t State;Submesh_WK* Data;std::int32_t Count;std::uint32_t Capacity;};
struct Render_Mesh_WK {std::uint8_t Pad[0x30];std::uint8_t Flags,MeshFlags;std::uint8_t Gap32[0x92];std::int32_t NameHash;game_stl::String Name;Submeshes_WK Submeshes;float Center[3],Extent[3];std::int32_t TextureChannel,Suffix;};
struct Mesh_Header_WK {std::int32_t Count;float Minimum[3],Maximum[3];std::uint32_t Unknown;std::int32_t Flag,Special;std::uint8_t Remainder[0x58];};
struct Effect_Kind_WK {std::uint8_t Pad[0x20];std::int32_t Kind;};
static_assert(sizeof(Submesh_WK)==0x10);
static_assert(offsetof(Submeshes_WK,Data)==8);
static_assert(offsetof(Submeshes_WK,Count)==0x10);
static_assert(offsetof(Render_Mesh_WK,Flags)==0x30);
static_assert(offsetof(Render_Mesh_WK,MeshFlags)==0x31);
static_assert(offsetof(Render_Mesh_WK,NameHash)==0xc4);
static_assert(offsetof(Render_Mesh_WK,Name)==0xc8);
static_assert(offsetof(Render_Mesh_WK,Submeshes)==0xe8);
static_assert(offsetof(Render_Mesh_WK,Center)==0x100);
static_assert(offsetof(Render_Mesh_WK,Extent)==0x10c);
static_assert(offsetof(Render_Mesh_WK,TextureChannel)==0x118);
static_assert(offsetof(Render_Mesh_WK,Suffix)==0x11c);
static_assert(sizeof(Mesh_Header_WK)==0x80);
static_assert(offsetof(Mesh_Header_WK,Minimum)==4);
static_assert(offsetof(Mesh_Header_WK,Maximum)==0x10);
static_assert(offsetof(Mesh_Header_WK,Flag)==0x20);
static_assert(offsetof(Mesh_Header_WK,Special)==0x24);
static_assert(offsetof(Effect_Kind_WK,Kind)==0x20);
// alD3dMesh/alD3dEffectInstance refcount slots 0/1: signatures from
// 0x14014c9c3/9de/cc4a/cc58/ccc8/ccd5/cd4b/cd5e, only rcx defined.
void Mesh_Reference_WK(void* object,std::size_t slot){Virtual_WK<void>(object,slot);}
bool Mesh_Skinned_WK(void* mesh){ return engine::graphics::Mesh_Has_Skin(mesh); }
void Assign_Mesh_Reference_WK(void*& member,void* value){if(member!=value){if(member)Mesh_Reference_WK(member,1);member=value;if(value)Mesh_Reference_WK(value,0);}}
}
namespace leaf {
// Retained legacy worker route until the asset/hierarchy owner is queued as a unit.
bool Load_Renderable_Mesh_Worker_WK(void* self,void* input){
 auto* s=static_cast<Render_Mesh_WK*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 for(std::int32_t i=0;i<s->Submeshes.Count;++i){auto* data=s->Submeshes.Data;if(data[i].Mesh){Mesh_Reference_WK(data[i].Mesh,1);data[i].Mesh=nullptr;}data=s->Submeshes.Data;if(data[i].Effect){Mesh_Reference_WK(data[i].Effect,1);data[i].Effect=nullptr;}}
 reader->Open_Chunk();reader->Read_String(reinterpret_cast<std::string*>(&s->Name),nullptr);reader->Close_Chunk();
 s->Suffix=engine::graphics::Parse_Mesh_LOD(s->Name.c_str());s->NameHash=engine::graphics::Parse_Mesh_Alternate(s->Name.c_str());
 reader->Open_Chunk();Mesh_Header_WK header;reader->Read(&header,0x80,nullptr);reader->Close_Chunk();
 // The image's 0x1408007c0 is 0.5; absolute differences clear the sign bit, including NaNs.
 for(unsigned i=0;i<3;++i){s->Center[i]=(header.Maximum[i]+header.Minimum[i])*0.5f;float difference=header.Maximum[i]-header.Minimum[i];s->Extent[i]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(difference)&0x7fffffffU)*0.5f;}
 s->Flags=static_cast<std::uint8_t>((s->Flags&0x7e)|(header.Flag==1?1:0)|(header.Special==1?0x80:0));Resize_Submeshes_PO(&s->Submeshes,header.Count,1,0);
 std::size_t current=0;
 for(bool open=reader->Open_Chunk();open;open=reader->Open_Chunk()){
  if(reader->Cur_Chunk_Id()==0x10100){void* effect=leaf_fs::Create_Object_60_With_Arg(reinterpret_cast<std::uintptr_t>(reader));if(effect)Assign_Mesh_Reference_WK(s->Submeshes.Data[current].Effect,effect);reader->Close_Chunk();
   if(engine::graphics::Low_Memory_Mode()){auto* loaded=static_cast<Effect_Kind_WK*>(s->Submeshes.Data[current].Effect);if(loaded && loaded->Kind==6 && static_cast<std::int8_t>(s->Flags)>=0)return false;}
   reader->Open_Chunk();
  }
  auto* mesh=engine::graphics::Create_Loaded_Mesh(reader,s->Submeshes.Data[current].Effect);if(mesh){Assign_Mesh_Reference_WK(s->Submeshes.Data[current].Mesh,mesh);mesh->Release();++current;}reader->Close_Chunk();
 }
 for(std::int32_t i=0;i<s->Submeshes.Count;++i){if(!s->Submeshes.Data[i].Effect){bool skinned=Mesh_Skinned_WK(s->Submeshes.Data[i].Mesh);auto* data=s->Submeshes.Data;void* effect=Create_Gloss_Effect_WF(skinned);Assign_Mesh_Reference_WK(data[i].Effect,effect);}
  auto* data=s->Submeshes.Data;void* mesh=data[i].Mesh;
  // Signature from call site 0x14014cd76: rcx effect, rdx mesh, no result consumed; slot 12.
  Virtual_WK<void>(data[i].Effect,12,mesh);if(Mesh_Skinned_WK(mesh))s->MeshFlags|=8;
 }
 s->TextureChannel=0;if(s->MeshFlags&8){void* mesh=s->Submeshes.Data[0].Mesh;auto count=engine::graphics::Mesh_Bone_Count(mesh);for(std::int32_t i=0;i<count;++i){if(s->TextureChannel)break;auto value=engine::graphics::Mesh_Bone_Index(mesh,i);if(value){s->TextureChannel=static_cast<std::int32_t>(value);break;}}}
 return true;
}
}

#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
namespace {
struct Button_Panel_WK {std::uint8_t Pad[0x211c];std::int32_t Mode;std::uint8_t Gap2120[0x579];std::uint8_t ForceEnabled;std::uint8_t Gap269a;std::uint8_t ColorMode;};
struct Button_Object_WK {std::uint8_t Pad[0x331];std::int8_t Number;std::uint8_t Gap332[0x16];std::uint8_t Aggregate;std::uint8_t Gap349[0x59];std::uint8_t Flags;};
struct Button_Pair_WK {void* Primary;void* Secondary;};
struct Button_Owner_WK {std::uint8_t Pad[0x50];std::int32_t ColorIndex;std::uint8_t Gap54[0x14];void* Faction;};
struct Button_Image_WK {std::uint8_t Pad[0x30];float Opacity;};
struct Button_Ability_WK {std::int32_t State;float Recharge;std::uint8_t Available;std::uint8_t Pad[7];};
static_assert(offsetof(Button_Panel_WK,Mode)==0x211c);
static_assert(offsetof(Button_Panel_WK,ForceEnabled)==0x2699);
static_assert(offsetof(Button_Panel_WK,ColorMode)==0x269b);
static_assert(offsetof(Button_Object_WK,Number)==0x331);
static_assert(offsetof(Button_Object_WK,Aggregate)==0x348);
static_assert(offsetof(Button_Object_WK,Flags)==0x3a2);
static_assert(offsetof(Button_Pair_WK,Secondary)==8);
static_assert(offsetof(Button_Owner_WK,ColorIndex)==0x50);
static_assert(offsetof(Button_Owner_WK,Faction)==0x68);
static_assert(offsetof(Button_Image_WK,Opacity)==0x30);
static_assert(offsetof(Button_Ability_WK,State)==0);
static_assert(offsetof(Button_Ability_WK,Recharge)==4);
static_assert(offsetof(Button_Ability_WK,Available)==8);
void Progress_Button_WK(void* button,float progress){auto maximum=reimpl::original<std::int32_t(*)(const std::uint8_t*)>(0x14034c440)(static_cast<const std::uint8_t*>(button));float ceiling=std::ceil(progress*static_cast<float>(maximum));leaf::Change_Selection_Index_CQ(button,_mm_cvttss_si32(_mm_set_ss(ceiling)));}
}
namespace leaf {
std::uintptr_t Refresh_Object_Button_WK(void* self,void* rawObject,void* rawPair){
 auto* s=static_cast<Button_Panel_WK*>(self);auto* object=static_cast<Button_Object_WK*>(rawObject);auto* pair=static_cast<Button_Pair_WK*>(rawPair);
 const auto playerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* style=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf3));
 // All widget calls below have signatures from their call sites. Slot 58 takes
 // rcx widget, edx state (0x140311b0c/1b2a); slot 59 reads EAX, rcx only (1b15).
 if(gameobject::Has_Selection_Flag(reinterpret_cast<GameObjectClass*>(object)))Virtual_WK<void>(pair->Primary,58,std::uint32_t{3});
 else if(Virtual_WK<std::int32_t>(pair->Primary,59)!=2)Virtual_WK<void>(pair->Primary,58,std::uint32_t{1});
 if(!s->ColorMode){auto owner=static_cast<Owner_Ids_WK*>(Get_Cached_Owner_Value_KR(object))->Owner;auto* player=static_cast<Button_Owner_WK*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));
  auto* defaultColor=static_cast<float*>(reimpl::original<void*(*)(const void*)>(0x14034bf40)(style));float color[4];Copy_Float4(color,defaultColor);
  if(player){std::memcpy(color,Select_Field_By_Current(player->Faction,0),16);if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1)std::memcpy(color,players::Lookup_Color(player->ColorIndex),16);
   engine::graphics::Set_Color_Alpha(reinterpret_cast<std::uint8_t*>(color),static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(defaultColor[3]*255.0f))));}
  // Signature from 0x140311bd4: rcx widget, rdx narrow text; original saves vtable across helper.
  using SetText=void(*)(void*,const char*);auto setText=(*static_cast<SetText**>(pair->Primary))[22];const char* text=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(pair->Primary,0);setText(pair->Primary,text);
  // Signature from 0x140311be4: rcx widget, rdx float4, slot 3.
  Virtual_WK<void>(pair->Primary,3,color);
 }else if(s->ColorMode==1)Virtual_WK<void>(pair->Primary,22,std::uint32_t{0});
 void* aggregate=nullptr;std::int32_t members=0;
 if(object->Aggregate==0xff)Progress_Button_WK(pair->Secondary,Get_Clamped_Progress_BW(object));
 else {
  // Signature from 0x140311c31: rcx object, edx behavior 22, rax pointer; slot 2.
  aggregate=Virtual_WK<void*>(object,2,std::uint32_t{22});members=collision::Interface_Member_Count(aggregate);if(pair->Secondary)Progress_Button_WK(pair->Secondary,Mean_Aggregate_Value_CA(aggregate));
  // Signature from 0x140311c9e/1dd7: rcx widget, rdx wide string or null,
  // r8b enabled, r9d zero; slot 41, no return consumed.
  if(object->Number<0)Virtual_WK<void>(pair->Primary,41,static_cast<void*>(nullptr),std::uint8_t{1},std::uint32_t{0});
  else{wchar_t buffer[16];Format_Wide_Counted_IY(buffer,16,L"%d",static_cast<std::int32_t>(object->Number));game_stl::WString number;number.Pointer=nullptr;number.Size=0;number.Capacity=7;Assign_Wide_Text_TC(&number,buffer,std::wcslen(buffer));Virtual_WK<void>(pair->Primary,41,&number,std::uint8_t{1},std::uint32_t{0});game_stl::Tidy(&number);}
 }
 bool showSpecial=false;
 if(s->Mode==2 && Child_Id_Lookup_Then_Flag_Clear(object,Current_Pointer(::players::Primary_Field<void>()),0)){
  void* type;auto ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(s,object,&type,0));Button_Ability_WK state;Get_Ability_State_VZ(s,&state,object,ability);bool ready=state.State==2;std::int32_t secondary=0;
  if(!ready){ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(s,object,&type,1));Button_Ability_WK other;auto* result=static_cast<Button_Ability_WK*>(Get_Ability_State_VZ(s,&other,object,ability));std::memcpy(&state,result,8);ready=state.State==2;secondary=1;}
  // Signatures from 0x140311d31/1ebd/1f1b: rcx widget, rdx icon text; slot 26.
  if(ready){game_stl::String text;auto* result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&text),secondary,type);Virtual_WK<void>(pair->Primary,26,reinterpret_cast<game_stl::String*>(result)->c_str());game_stl::Tidy(&text);
   // Signature from 0x140311f04: rcx widget only, rax image pointer; slot 81.
   Virtual_WK<Button_Image_WK*>(pair->Primary,81)->Opacity=1.0f;
  }else Virtual_WK<void>(pair->Primary,26,std::uint32_t{0});
  if(object->Flags&2){void* special=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x103));
   // Signature from 0x140311f49: rcx widget, rdx icon; slot 27; vtable saved across helper.
   using SetIcon=void(*)(void*,const char*);auto setIcon=(*static_cast<SetIcon**>(pair->Primary))[27];const char* text=reimpl::original<const char*(*)(const std::uint8_t*)>(0x14034c340)(static_cast<const std::uint8_t*>(special));setIcon(pair->Primary,text);
   // Signature from 0x140311f55: rcx widget only, rax image pointer; slot 82.
   Virtual_WK<Button_Image_WK*>(pair->Primary,82)->Opacity=1.0f;showSpecial=true;
  }
 }else Virtual_WK<void>(pair->Primary,26,std::uint32_t{0});
 if(!showSpecial)Virtual_WK<void>(pair->Primary,27,std::uint32_t{0});
 void* mode=*engine::modes::Manager_Field<void*,0x38>();std::uint8_t enabled=1;
 if(Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(playerId)),0))enabled=0;
 else{if(object->Aggregate==0xff){if(!Check_Mode_Grid_Points_PC(mode,playerId,object,0))enabled=0;}
  else for(std::int32_t i=0;i<members;++i){void* member=collision::Interface_Member_At(aggregate,i);if(!Check_Mode_Grid_Points_PC(mode,playerId,member,0) && !leaf::Timeout_Check_Field_2BC_Entry(member)){enabled=0;break;}}
  if(leaf::Timeout_Check_Field_2BC_Entry(object))enabled=1;
 }
 if(s->ColorMode==2 || s->ForceEnabled)enabled=1;if(!leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(pair->Primary),2))enabled=1;
 // Signature from 0x140312029: rcx widget, edx enabled, slot 15, result ignored.
 Virtual_WK<void>(pair->Primary,15,static_cast<std::uint32_t>(enabled));
 // Tail at 0x14031204f: slot 15, integer RAX passes through (rules 5/9).
 // r8/r9 were volatile across previous calls; pass zero for their don't-care values.
 return Virtual_WK<std::uintptr_t>(pair->Secondary,15,static_cast<std::uint32_t>(enabled),std::uintptr_t{0},std::uintptr_t{0});
}
REIMPL_REPLACE(0x140311ab0,leaf::Refresh_Object_Button_WK);
}

namespace engine::lua {
const void* Budget_Wrapper_Type() noexcept {struct Type{std::uint64_t Unused;const void* Parent;};static const Type type{0,User_Type()};return &type;}
namespace {
const void* Budget_Descriptor(void*) {return Budget_Wrapper_Type();}
std::uint32_t Budget_Save(void* p,void* context,void* writer){return leaf_ew::BudgetWrapper_Write_Chunk_Value(p,reinterpret_cast<std::uintptr_t>(context),writer);}
}
void Install_Budget_Wrapper(void* p){static const auto table=[] {auto t=User_Table();t.Delete=Delete_Budget_Wrapper;t.Descriptor=Budget_Descriptor;t.B=Budget_Save;t.C=leaf::BudgetWrapper_Load;return t;}();*static_cast<const User_Method_Table**>(p)=&table;}
void* Delete_Budget_Wrapper(void* p,std::uint32_t flags){Install_Budget_Wrapper(p);Destroy_User_Base(p);if(flags&1)game_stl::Game_Delete(p,0x30);return p;}
void* New_Budget_Wrapper(std::int32_t kind,void* plan){void* p=game_stl::Game_New(0x30);try{leaf::Construct_Budget_Wrapper_WK(p,plan);*reinterpret_cast<std::int32_t*>(static_cast<std::uint8_t*>(p)+0x20)=kind;return p;}catch(...){game_stl::Game_Delete(p,0x30);throw;}}
}

namespace engine::ai {
bool Planet_Callback_6d9560(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Normalized_Sum_WK(self,context,const_cast<double*>(output)))!=0;}
}
