#include "game/application/tactical_controls.hpp"
#include <vector>
#include "game/modes/formation_scratch.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/pathfinding/galactic_search_workspace.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/memory.hpp"
#include <new>
#include "game/foundation/campaign_database.hpp"
#include "game/xml/document.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/fog_reveal.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/text/font_manager.hpp"
#include "game/audio/sfx_definition.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Layouts from the member accesses in the corresponding routines.
struct FOW_Cells_WU { std::uint8_t Base[0x20]; std::int32_t Pool_Index; std::uint32_t Padding; game_stl::Vector<void*> Cells; std::int32_t Identifier; };
static_assert(offsetof(FOW_Cells_WU,Pool_Index)==0x20);
static_assert(offsetof(FOW_Cells_WU,Cells)==0x28);
static_assert(offsetof(FOW_Cells_WU,Identifier)==0x40);
struct FOW_Wrapper_WU { std::uint8_t Base[0x28]; void* Method; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(FOW_Wrapper_WU,Method)==0x28);
static_assert(offsetof(FOW_Wrapper_WU,Owner)==0x30);
static_assert(offsetof(FOW_Wrapper_WU,Flag)==0x38);
struct List_Node_WU { List_Node_WU* Next; List_Node_WU* Previous; void* Key; void* Value; };
static_assert(offsetof(List_Node_WU,Next)==0);
static_assert(offsetof(List_Node_WU,Previous)==8);
static_assert(offsetof(List_Node_WU,Value)==0x18);
struct Template_System_WU { std::uint8_t Base[0x38]; List_Node_WU* Head; };
static_assert(offsetof(Template_System_WU,Head)==0x38);
struct Perception_System_WU { std::uint8_t Base[0x38]; foundation::IdentityMap Objects; std::uint8_t Map[0x40]; game_stl::Vector<void*> Names; };
static_assert(offsetof(Perception_System_WU,Objects)==0x38);
static_assert(offsetof(Perception_System_WU,Map)==0x78);
static_assert(offsetof(Perception_System_WU,Names)==0xb8);
struct Diagnostic_List_WU { std::uint8_t Base[0x30]; List_Node_WU* Head; };
static_assert(offsetof(Diagnostic_List_WU,Head)==0x30);
struct Diagnostic_Command_WU { void* VTable; Diagnostic_List_WU* List; };
static_assert(offsetof(Diagnostic_Command_WU,List)==8);
struct Type_Link_WU { void* Identity; Type_Link_WU* Parent; };
static_assert(offsetof(Type_Link_WU,Parent)==8);
struct Lua_Arguments_WU { std::uint8_t Base[0x10]; void** First; void** Last; };
static_assert(offsetof(Lua_Arguments_WU,First)==0x10);
static_assert(offsetof(Lua_Arguments_WU,Last)==0x18);
struct Lua_Boolean_WU { void* VTable; std::uint64_t References; std::uint8_t Value; };
static_assert(offsetof(Lua_Boolean_WU,Value)==0x10);
}
namespace leaf {
void Update_Selected_Global_WU(void* input) { Update_Selected_Object_WM(engine::ui::Command_Bar_At<void,0x140b27f60>(),input,1); }
REIMPL_REPLACE(0x140346930,leaf::Update_Selected_Global_WU);
extern "C" void* Owned_Named_Method_140346930() noexcept {return reinterpret_cast<void*>(&leaf::Update_Selected_Global_WU);}
bool Evaluate_Default_Maximum_WU(void* self,void* request,double* output) { return Evaluate_Maximum_WC(self,request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output); }
REIMPL_REPLACE(0x1406e39f0,leaf::Evaluate_Default_Maximum_WU);
std::uint8_t Evaluate_Alternate_Context_Ratio_WU(void* self,void* request,double* output) { return Evaluate_Context_Ratio_WE(self,request,output,1); }
REIMPL_REPLACE(0x14072de50,leaf::Evaluate_Alternate_Context_Ratio_WU);
void Send_Steam_Chat_Kind8_WU(void* self,std::uintptr_t data) {
    game_stl::String text; game_stl::Construct_Empty(&text);
    Send_Steam_Chat_UU(self,8,data,&text);
    // Destruction only: unlike Tidy, the original does not reset the dead local.
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x1400785c0,leaf::Send_Steam_Chat_Kind8_WU);
void Reset_And_Queue_Speech_WU(const char* name) {
    audio::Reset_Speech_Conversation();
    audio::Cancel_SFX_Conversation();
    Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
    game_stl::String text; game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    // 0x140320f80 only reads rcx/rdx; r8b=1 at the original call is unused.
    Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&text);
    if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
    audio::Speech_Completion_Flag()=0;
}
REIMPL_REPLACE(0x1401098e0,leaf::Reset_And_Queue_Speech_WU);
void* Create_Lua_FOW_Cells_WU(std::int32_t pool_index) {return engine::lua::New_Fog_Cells(pool_index);}
REIMPL_REPLACE(0x1406a5480,leaf::Create_Lua_FOW_Cells_WU);
void* Destroy_AI_Template_System_WU(void* self,std::uint32_t flags) {
    auto* object=static_cast<Template_System_WU*>(self);
    object->Head->Previous->Next=nullptr;
    auto* node=object->Head->Next;
    while(node){auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}
    game_stl::Game_Delete(object->Head,0x18);
    Destroy_Serviced_AI_System_WL(self,0,0,0);
    if(flags&1)game_stl::Game_Delete(self,0x58);
    return self;
}
REIMPL_REPLACE(0x1406bba30,leaf::Destroy_AI_Template_System_WU);
void* Destroy_AI_Perception_System_WU(void* self,std::uint32_t flags) {return engine::ai::Delete_Perception(self,flags);}
REIMPL_REPLACE(0x1404db190,leaf::Destroy_AI_Perception_System_WU);
void Print_AI_Diagnostic_List_WU(void* self) {
    auto* list=static_cast<Diagnostic_Command_WU*>(self)->List;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next){
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(manager,node->Value);
    }
}
REIMPL_REPLACE(0x140611120,leaf::Print_AI_Diagnostic_List_WU);
void Play_Intro_Movie_WU(const char* name,std::uint8_t loop) {
    Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),name,loop,nullptr,0,1);
    float white[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
    game_stl::String control;game_stl::Construct_Empty(&control);std::memcpy(control.Buffer,"IDC_IMAGE\000",10);control.Size=9;
    engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),&control,*engine::video::Field<void*,0x140b306e8>(),white,2,1);
    if(control.Capacity>=16)game_stl::Deallocate_Bytes(control.Pointer,control.Capacity+1);
    game_stl::Construct_Empty(&control);std::memcpy(control.Buffer,"IDC_IMAGE\000",10);control.Size=9;
    engine::ui::Show_Named_Custom_Image_Background(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),&control);
    if(control.Capacity>=16)game_stl::Deallocate_Bytes(control.Pointer,control.Capacity+1);

}
REIMPL_REPLACE(0x140105e00,leaf::Play_Intro_Movie_WU);
std::uintptr_t Enable_Distance_Fog_WU(void*,void* script,void* parameters) {
    auto* args=static_cast<Lua_Arguments_WU*>(parameters);
    if(args->Last-args->First!=1){Script_Error_VR(script,"Enable_Distance_Fog -- invalid number of parameters.  Expected 1, got %d.",args->Last-args->First);return 0;}
    void* boolean=*args->First;
    // Signature from call sites 0x1406aabe6/0x1406aac73: rcx only, pointer return, type-chain slot 4.
    using Type=Type_Link_WU*(*)(void*);
    auto* link=boolean?(*reinterpret_cast<Type**>(boolean))[4](boolean):nullptr;
    while(link&&!engine::lua::Type_Matches(link,0x140a157b0))link=link->Parent;
    if(!link){Script_Error_VR(script,"Enable_Distance_Fog -- invalid type for parameter 1.  Expected boolean.");return 0;}
    // Signature from call sites 0x1406aac3f/0x1406aac1f: rcx only, retain/release slots 0/1.
    using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(boolean))[0](boolean);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode)Script_Error_VR(script,"Enable_Distance_Fog -- no active game mode!");
    else {
        // Signature from 0x1406aac5c: rcx=mode, pointer return, slot 32.
        using Scene=void*(*)(void*);void* scene=(*reinterpret_cast<Scene**>(mode))[32](mode);
        link=scene?(*reinterpret_cast<Type**>(scene))[4](scene):nullptr;
        while(link&&!engine::lua::Type_Matches(link,0x140a16d20))link=link->Parent;
        if(link)reimpl::original<void(*)(void*,std::uint8_t,std::uint32_t)>(0x140276b00)(scene,static_cast<Lua_Boolean_WU*>(boolean)->Value,0xffffffff);
        else Script_Error_VR(script,"Enable_Distance_Fog -- this command is not supported in the current game mode.");
    }
    (*reinterpret_cast<Ref**>(boolean))[1](boolean);return 0;
}
REIMPL_REPLACE(0x1406aab90,leaf::Enable_Distance_Fog_WU);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
// Both unordered maps in EnumConversionClass have 0x38-byte sentinel nodes.
struct Enum_Map_WU {
    std::uint8_t Traits; std::uint8_t Padding[3]; float Load;
    game_stl::ListNode* Head; std::uint64_t Size;
    game_stl::Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t Bucket_Count;
};
static_assert(sizeof(Enum_Map_WU)==0x40);
static_assert(offsetof(Enum_Map_WU,Traits)==0);
static_assert(offsetof(Enum_Map_WU,Load)==4);
static_assert(offsetof(Enum_Map_WU,Head)==8);
static_assert(offsetof(Enum_Map_WU,Size)==0x10);
static_assert(offsetof(Enum_Map_WU,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WU,Mask)==0x30);
static_assert(offsetof(Enum_Map_WU,Bucket_Count)==0x38);
struct Enum_Conversion_WU { void* VTable; Enum_Map_WU By_Value; Enum_Map_WU By_Name; std::uint64_t Maximum; };
static_assert(offsetof(Enum_Conversion_WU,By_Value)==8);
static_assert(offsetof(Enum_Conversion_WU,By_Name)==0x48);
static_assert(offsetof(Enum_Conversion_WU,Maximum)==0x88);
static_assert(sizeof(Enum_Conversion_WU)==0x90);
void Construct_Enum_Map_WU(Enum_Map_WU& map) {
    map.Load=0;map.Traits=0;map.Head=nullptr;map.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;map.Head=head;
    map.Buckets.First=nullptr;map.Buckets.Last=nullptr;map.Buckets.End=nullptr;map.Mask=7;map.Bucket_Count=8;map.Load=1;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
}
Enum_Conversion_WU* Construct_Enum_Storage_WU(void* memory,const game_stl::String& name,std::uintptr_t vtable) {
    auto* result=static_cast<Enum_Conversion_WU*>(memory);
    leaf::Construct_UInt_Conversion_QP(result,&name);
    reimpl::use_original_vtable(result,vtable);
    Construct_Enum_Map_WU(result->By_Value);Construct_Enum_Map_WU(result->By_Name);result->Maximum=0;
    return result;
}
void Destroy_Local_String_WU(game_stl::String& value) { if(value.Capacity>=16)game_stl::Deallocate_Bytes(value.Pointer,value.Capacity+1); }
// Inline literal construction preserves the capacities used by each factory.
void Construct_Enum_Literal_WU(game_stl::String& text,const char* value,std::size_t size,bool heap) {
    text.Size=size;text.Capacity=heap?31:15;
    char* output=text.Buffer;if(heap){text.Pointer=static_cast<char*>(game_stl::Game_New(32));output=text.Pointer;}
    std::memcpy(output,value,size);output[size]=0;
}
void Add_Enum_Literal_WU(void* object,std::int32_t id,const char* value,std::size_t size,bool heap=false,bool assign=false) {
    game_stl::String text;
    if(assign){game_stl::Construct_Empty(&text);leaf::Assign_String_TA(&text,value,size);}
    else Construct_Enum_Literal_WU(text,value,size,heap);
    leaf::Register_Enum_Name_VU(object,id,&text);Destroy_Local_String_WU(text);
}
}
namespace leaf {
void* Create_Formation_Formup_Wait_Enum_WU(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Formation_Formup_Wait);}
REIMPL_REPLACE(0x1405dddc0,leaf::Create_Formation_Formup_Wait_Enum_WU);
void* Create_Light_Effect_Enum_WU(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Light_Effect);}
REIMPL_REPLACE(0x1405e4a80,leaf::Create_Light_Effect_Enum_WU);
void* Create_Space_Collision_Enum_WU(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Space_Collision);}
REIMPL_REPLACE(0x1405eacd0,leaf::Create_Space_Collision_Enum_WU);
void* Create_Cell_Passability_Enum_WU(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Cell_Passability);}
REIMPL_REPLACE(0x1405dd090,leaf::Create_Cell_Passability_Enum_WU);
void* Create_Corruption_Type_Enum_WU() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Corruption_Type);}
REIMPL_REPLACE(0x1405e0590,leaf::Create_Corruption_Type_Enum_WU);
}

#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/lua_script.hpp"
#include <intrin.h>
#include <cmath>
namespace {
using Tree_Node_WU=engine::resources::Campaign_Links;
static_assert(offsetof(Tree_Node_WU,Left)==0);
static_assert(offsetof(Tree_Node_WU,Parent)==8);
static_assert(offsetof(Tree_Node_WU,Right)==0x10);
static_assert(offsetof(Tree_Node_WU,Is_Nil)==0x19);
struct Tree_Member_WU { Tree_Node_WU* Head; std::uint64_t Size; std::uint64_t Counter; std::uint16_t Flags; std::uint8_t Padding[6]; };
static_assert(sizeof(Tree_Member_WU)==0x20);
static_assert(offsetof(Tree_Member_WU,Head)==0);
static_assert(offsetof(Tree_Member_WU,Size)==8);
static_assert(offsetof(Tree_Member_WU,Counter)==0x10);
static_assert(offsetof(Tree_Member_WU,Flags)==0x18);
struct Container_Owner_WU {
    std::uint8_t Base[0x160];Tree_Member_WU Tree160;game_stl::Vector<void*> V180,V198,V1b0,V1c8,V1e0;Tree_Member_WU Tree1f8;
    game_stl::Vector<void*> V218;std::uint8_t List230[0x20];game_stl::Vector<void*> V250;Tree_Member_WU Tree268,Tree288,Tree2a8;
    game_stl::Vector<void*> V2c8;Tree_Node_WU* Head2e0;
};
static_assert(offsetof(Container_Owner_WU,Tree160)==0x160);
static_assert(offsetof(Container_Owner_WU,V180)==0x180);
static_assert(offsetof(Container_Owner_WU,V198)==0x198);
static_assert(offsetof(Container_Owner_WU,V1b0)==0x1b0);
static_assert(offsetof(Container_Owner_WU,V1c8)==0x1c8);
static_assert(offsetof(Container_Owner_WU,V1e0)==0x1e0);
static_assert(offsetof(Container_Owner_WU,Tree1f8)==0x1f8);
static_assert(offsetof(Container_Owner_WU,V218)==0x218);
static_assert(offsetof(Container_Owner_WU,List230)==0x230);
static_assert(offsetof(Container_Owner_WU,V250)==0x250);
static_assert(offsetof(Container_Owner_WU,Tree268)==0x268);
static_assert(offsetof(Container_Owner_WU,Tree288)==0x288);
static_assert(offsetof(Container_Owner_WU,Tree2a8)==0x2a8);
static_assert(offsetof(Container_Owner_WU,V2c8)==0x2c8);
static_assert(offsetof(Container_Owner_WU,Head2e0)==0x2e0);
struct Editor_Context_WU { std::uint8_t Base[0x18]; std::uint32_t Mode; std::uint8_t Gap[0x3c]; void* Window; game_stl::String Directory; std::uint8_t Gap80[8]; void* Font; void* Alternate_Font; };
static_assert(offsetof(Editor_Context_WU,Mode)==0x18);
static_assert(offsetof(Editor_Context_WU,Window)==0x58);
static_assert(offsetof(Editor_Context_WU,Directory)==0x60);
static_assert(offsetof(Editor_Context_WU,Font)==0x88);
static_assert(offsetof(Editor_Context_WU,Alternate_Font)==0x90);
struct Mode_WU { void* VTable; std::uint8_t Gap[0x10]; void* Registry; };
static_assert(offsetof(Mode_WU,Registry)==0x18);
struct Collision_Command_WU { std::uint8_t Base[0x38]; std::uint32_t Action; std::uint8_t Gap[0x34]; std::uint32_t Deadline; std::uint32_t Unknown74; std::uint32_t State; std::uint32_t Object_ID; std::uint32_t Next_Poll; };
static_assert(offsetof(Collision_Command_WU,Action)==0x38);
static_assert(offsetof(Collision_Command_WU,Deadline)==0x70);
static_assert(offsetof(Collision_Command_WU,State)==0x78);
static_assert(offsetof(Collision_Command_WU,Object_ID)==0x7c);
static_assert(offsetof(Collision_Command_WU,Next_Poll)==0x80);
struct Movement_Owner_WU { std::uint8_t Base[0xa8]; void* Movement; };
static_assert(offsetof(Movement_Owner_WU,Movement)==0xa8);
struct Ticket_WU { std::uint8_t Base[0x50]; std::uint32_t Sequence; };
static_assert(offsetof(Ticket_WU,Sequence)==0x50);
struct Movement_WU { std::uint8_t Base[0x288]; std::uint32_t Sequence; };
static_assert(offsetof(Movement_WU,Sequence)==0x288);
struct Space_Type_WU { std::uint8_t Base[0x54]; std::uint8_t Nebula,Unknown55,Ion_Storm,Asteroids; };
static_assert(offsetof(Space_Type_WU,Nebula)==0x54);
static_assert(offsetof(Space_Type_WU,Ion_Storm)==0x56);
static_assert(offsetof(Space_Type_WU,Asteroids)==0x57);
struct Space_Field_WU { std::uint8_t Base[0x78]; float Position[3]; std::uint8_t Gap[0x214]; Space_Type_WU* Type; };
static_assert(offsetof(Space_Field_WU,Position)==0x78);
static_assert(offsetof(Space_Field_WU,Type)==0x298);

}
namespace leaf {
// Native mode/font initialization: game/text/mode_fonts.cpp.
void Update_Collision_Command_WU(void* self) {
    auto* command=static_cast<Collision_Command_WU*>(self);
    if(command->Deadline&&command->Deadline<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()){command->Deadline=0;reimpl::original<void(*)(void*)>(0x1405c6970)(self);command->State=0;}
    auto find=[&](){return collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_WU*,0x38>())->Registry,command->Object_ID);};
    switch(command->State){
    case 1:case 2:{const auto state=command->State;if(Advance_Pair_Action_VW(self))return;if(state==2&&Update_Collision_Pass_State_LB(self))return;auto* object=find();void* component=nullptr;
        // Signature from 0x140684d6c/0x140684e06: rcx=object, edx=1, pointer return, slot 2.
        if(object){using Query=void*(*)(void*,std::uint32_t);component=(*reinterpret_cast<Query**>(object))[2](object,1);}
        if(!component){command->State=6;return;}
        // Signature from 0x140684d94: rcx=component, edx=action/0, AL predicate, slot 56.
        using Act=bool(*)(void*,std::uint32_t);if(!(*reinterpret_cast<Act**>(component))[56](component,state==1?command->Action:0))command->State=5;return;}
    case 3:case 4:{const auto state=command->State;if(Advance_Pair_Action_VW(self))return;auto* object=find();if(!object){command->State=6;return;}
        void* other=collision::Collision_Select_Peer(self,object);if(!other){command->State=6;return;}
        if(!Collision_Within_Time_UT(object,other)){command->State=5;return;}if(state==4)return;
        auto* otherMove=static_cast<Movement_WU*>(static_cast<Movement_Owner_WU*>(other)->Movement);void* movement=static_cast<Movement_Owner_WU*>(object)->Movement;
        if(otherMove&&movement){auto* ticket=static_cast<Ticket_WU*>(collision::Collision_Last_Ticket(movement));if(!ticket){command->State=0;return;}if(otherMove->Sequence<ticket->Sequence)return;}
        command->State=6;return;}
    case 7:if(Advance_Pair_Action_VW(self)||Update_Collision_Pass_State_LB(self))return;if(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()<command->Next_Poll)return;command->Next_Poll=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+30;command->State=0;return;
    case 8:if(!Advance_Pair_Action_VW(self))command->State=5;return;
    default:return;
    }
}
REIMPL_REPLACE(0x140684cf0,leaf::Update_Collision_Command_WU);
void* Find_Nearest_Space_Field_WU(void* self,void* script,void* parameters) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from 0x14069f08f: rcx=mode, EAX mode id, slot 28.
    using Kind=std::int32_t(*)(void*);const auto kind=mode?(*reinterpret_cast<Kind**>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=2){Script_Error_VR(script,"Find_Nearest_Space_Field -- this function may only be used in space mode.");return nullptr;}
    auto* args=static_cast<Lua_Arguments_WU*>(parameters);const auto count=args->Last-args->First;
    if(static_cast<std::uint64_t>(count-1)>1){Script_Error_VR(script,"Find_Nearest_Space_Field -- invalid number of paraneters.  Expected 1 or 21, got %d.",count);return nullptr;}
    float position[4];if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(*args->First,position,nullptr))){Script_Error_VR(script,"Find_Nearest_Space_Field -- could not deduce source position from parameter 1");return nullptr;}
    std::uint32_t mask=0x1c;
    if(count==2){void* text=args->First[1];
        // Signature from 0x14069f142: rcx=text, pointer return, slot 4; 0/1 retain/release.
        using Type=Type_Link_WU*(*)(void*);auto* link=text?(*reinterpret_cast<Type**>(text))[4](text):nullptr;
        while(link&&!engine::lua::Type_Matches(link,0x140a157d0))link=link->Parent;
        if(!link){Script_Error_VR(script,"Find_Nearest_Space_Field -- invalid type for parameter 2.  Expected string.");return nullptr;}
        using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(text))[0](text);
        struct Lua_String_WU {std::uint8_t Base[0x10];game_stl::String Text;};static_assert(offsetof(Lua_String_WU,Text)==0x10);
        // Signature from 0x14069f1ad: rcx=converter, rdx=string member, r8=mask out, AL predicate, slot 4.
        bool ok=engine::lua::With_Reference(text,[&]{
        void* converter=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision);using Convert=bool(*)(void*,const void*,std::uint32_t*);
        bool converted=(*reinterpret_cast<Convert**>(converter))[4](converter,&static_cast<Lua_String_WU*>(text)->Text,&mask);
        if(!converted)Script_Error_VR(script,"Find_Nearest_Space_Field -- unknown field type %s.",static_cast<Lua_String_WU*>(text)->Text.c_str());
        return converted;});if(!ok)return nullptr;
    }
    auto* ids=&collision::Nearest_Space_Field_Ids();if(ids->Last!=ids->First)ids->Last=ids->First;
    mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from 0x14069f23c: rcx=mode, pointer return, slot 71.
    using Manager=void*(*)(void*);Collect_Matching_Mask_Ids_TZ((*reinterpret_cast<Manager**>(mode))[71](mode),8,ids);
    float best=(0x1.bc16d6p+59f);void* selected=nullptr;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids->Last-ids->First);++i){auto* object=static_cast<Space_Field_WU*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_WU*,0x38>())->Registry,ids->First[i]));
        if(object&&((object->Type->Asteroids&&(mask&16))||(object->Type->Nebula&&(mask&4))||(object->Type->Ion_Storm&&(mask&8)))){float dy=object->Position[1]-position[1];float dx=object->Position[0]-position[0];float distance=dy*dy+dx*dx;if(best>distance){best=distance;selected=object;}}}
    if(!selected)return nullptr;
    auto* value=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(selected,script,1));if(value)value->AddRef();
    return engine::lua::With_Reference(value,[&]{return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),value);});
}
REIMPL_REPLACE(0x14069f060,leaf::Find_Nearest_Space_Field_WU);
}
#include "game/core/debug.hpp"

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
namespace {
// XML cursor, initialized in the database loaders (allocation size 0x58).
struct XML_Cursor_WU { void* Current; void* Root; game_stl::String Filename; void* Buffer; std::uint8_t Tail[0x20]; };
static_assert(sizeof(XML_Cursor_WU)==0x58);
static_assert(offsetof(XML_Cursor_WU,Current)==0);
static_assert(offsetof(XML_Cursor_WU,Root)==8);
static_assert(offsetof(XML_Cursor_WU,Filename)==0x10);
static_assert(offsetof(XML_Cursor_WU,Buffer)==0x30);
XML_Cursor_WU* New_XML_Cursor_WU() {
    auto* cursor=static_cast<XML_Cursor_WU*>(game_stl::Game_New(0x58));
    if(cursor){cursor->Current=nullptr;cursor->Root=nullptr;game_stl::Construct_Empty(&cursor->Filename);cursor->Buffer=nullptr;}return cursor;
}
void Destroy_XML_Cursor_WU(XML_Cursor_WU* cursor,bool storage=true) {
    if(!cursor)return;if(cursor->Root)leaf::Delete_XML_Node_VN(cursor->Root,1);if(cursor->Buffer)game_stl::Game_Delete(cursor->Buffer,0);game_stl::Tidy(&cursor->Filename);if(storage)game_stl::Game_Delete(cursor,0x58);
}
struct Music_Database_WU {std::uint8_t Ready;std::uint8_t Pad1[3];std::uint32_t Counter;std::uint32_t Unknown8;std::int32_t Current;std::uint8_t Map[0x40];game_stl::Vector<void*> Events;std::uint8_t Gap68[0x18];std::uint8_t Flag;std::uint8_t Gap81[7];game_stl::Vector<std::uint32_t> State;};
static_assert(offsetof(Music_Database_WU,Ready)==0);
static_assert(offsetof(Music_Database_WU,Counter)==4);
static_assert(offsetof(Music_Database_WU,Current)==0xc);
static_assert(offsetof(Music_Database_WU,Map)==0x10);
static_assert(offsetof(Music_Database_WU,Events)==0x50);
static_assert(offsetof(Music_Database_WU,Flag)==0x80);
static_assert(offsetof(Music_Database_WU,State)==0x88);
struct Dword_Pointer_WU {std::uint32_t Key;std::uint32_t Padding;void* Value;};
static_assert(offsetof(Dword_Pointer_WU,Key)==0);
static_assert(offsetof(Dword_Pointer_WU,Value)==8);
struct Text_ID_Node_WU {Tree_Node_WU Links;game_stl::String Text;};
static_assert(offsetof(Text_ID_Node_WU,Text)==0x20);
Tree_Node_WU* Next_Tree_Node_WU(Tree_Node_WU* node) {
    if(!node->Right->Is_Nil){node=node->Right;while(!node->Left->Is_Nil)node=node->Left;return node;}
    auto* parent=node->Parent;while(!parent->Is_Nil&&node==parent->Right){node=parent;parent=parent->Parent;}return parent;
}
struct Attack_Object_WU {
    void* VTable;std::uint8_t Gap8[0xe8];void* Attack;std::uint8_t Gapf8[0x18];void* Link;std::uint8_t Gap118[0x180];void* Type;
    std::uint8_t Gap2a0[0x9b];std::int8_t Attached;std::uint8_t Gap33c[0xc];std::int8_t Linked;std::uint8_t Gap349[0x18];std::int8_t Target_Flag;
};
static_assert(offsetof(Attack_Object_WU,Attack)==0xf0);
static_assert(offsetof(Attack_Object_WU,Link)==0x110);
static_assert(offsetof(Attack_Object_WU,Type)==0x298);
static_assert(offsetof(Attack_Object_WU,Attached)==0x33b);
static_assert(offsetof(Attack_Object_WU,Linked)==0x348);
static_assert(offsetof(Attack_Object_WU,Target_Flag)==0x361);
struct Attack_Type_WU {std::uint8_t Padding[0x1648];std::uint64_t Categories;};
static_assert(offsetof(Attack_Type_WU,Categories)==0x1648);
struct Attack_State_WU {std::uint8_t Base[8];void* Owner;std::uint8_t Padding[0xe4];std::uint8_t Disabled;};
static_assert(offsetof(Attack_State_WU,Owner)==8);
static_assert(offsetof(Attack_State_WU,Disabled)==0xf4);
struct Object_Behavior_WU {std::uint8_t Base[0x28];Attack_Object_WU* Object;};
static_assert(offsetof(Object_Behavior_WU,Object)==0x28);
}
namespace leaf {
bool Load_Music_Event_Database_WU(void* self,const void* filename) {
    return audio::Load_Music_Database(*static_cast<audio::Music_Manager*>(self), *static_cast<const game_stl::String*>(filename));
}
REIMPL_REPLACE(0x1402d2370,leaf::Load_Music_Event_Database_WU);
void Shutdown_Text_ID_Tracking_WU() {
    if(!*reimpl::at<std::uint8_t>(0x140a625f0))return;
    void* stream=reimpl::original<void*(*)(const char*,const char*)>(0x14078013c)(*reimpl::at<const char*>(0x140a12260),reimpl::at<const char>(0x140816db0));
    if(stream){auto* head=*reimpl::at<Tree_Node_WU*>(0x140a62608);for(auto* node=head->Left;node!=*reimpl::at<Tree_Node_WU*>(0x140a62608);node=Next_Tree_Node_WU(node)){
        auto* text=reinterpret_cast<Text_ID_Node_WU*>(node);reimpl::original<std::int32_t(*)(void*,const wchar_t*,...)>(0x1400e9400)(stream,reimpl::at<const wchar_t>(0x140816db4),text->Text.c_str());}
        reimpl::original<std::int32_t(*)(void*)>(0x14077ff48)(stream);}
    Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=1;Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238),1);
    *reimpl::at<std::uint32_t>(0x140a625f4)=0;*reimpl::at<std::int32_t>(0x140a12238)=-1;*reimpl::at<std::int32_t>(0x140a1223c)=-1;
    Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a625f8));*reimpl::at<void*>(0x140a625f8)=nullptr;
    Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a62600));*reimpl::at<void*>(0x140a62600)=nullptr;
    for(std::int32_t i=0;i<*reimpl::at<std::int32_t>(0x140a12258);++i)Remove_Archive_Id_TX(The_Archive_Manager(),(*reimpl::at<std::int32_t*>(0x140a12250))[i]);
    if(*reimpl::at<void*>(0x140a12250)){
        if(*reimpl::at<std::uint32_t>(0x140a1225c)&0x80000000){
            // IAT targets checked: slot 0x1407fd208 GetProcessHeap; slot 0x1407fd210 HeapFree.
            void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,*reimpl::at<void*>(0x140a12250));
        }else game_stl::Game_Delete(*reimpl::at<void*>(0x140a12250),0);
        *reimpl::at<std::uint32_t>(0x140a1225c)&=0x80000000;*reimpl::at<void*>(0x140a12250)=nullptr;*reimpl::at<std::uint32_t>(0x140a12258)=0;
    }
    *reimpl::at<std::uint8_t>(0x140a625f0)=0;
}
REIMPL_REPLACE(0x140120800,leaf::Shutdown_Text_ID_Tracking_WU);
void Attack_Target_If_In_Range_WU(void* self,void* target) {
    auto* behavior=static_cast<Object_Behavior_WU*>(self);auto* object=behavior->Object;
    if(object->Linked!=-1)object=static_cast<Attack_Object_WU*>(Get_First_Node_Link(object->Link));
    void* type=object->Type;auto* targetType=static_cast<Attack_Type_WU*>(GameObject_Get_Effective_Type_OV(target));
    if(Has_Mask_SE(type,targetType->Categories)||static_cast<Attack_Object_WU*>(target)->Target_Flag!=-1)return;
    object=behavior->Object;if(object->Linked!=-1&&object->Attached==-1)object=static_cast<Attack_Object_WU*>(Get_First_Node_Link(object->Link));
    if(!object||!gameobject::Check_Type_Slots(reinterpret_cast<GameObjectClass*>(object),1))return;
    auto* attack=static_cast<Attack_State_WU*>(object->Attack);if(!attack||attack->Disabled)return;
    // Signature from 0x1404f5f02: rcx=object, edx=9, pointer return, GameObject slot 2.
    using Query=void*(*)(void*,std::uint32_t);void* component=(*reinterpret_cast<Query**>(object))[2](object,9);if(!component)return;
    float range=-1;std::int32_t reason=0;if(!Validate_Attack_Target_WL(component,target,&range,&reason))return;
    float limit=-1;if(attack->Owner){void* query=Query_Slot2_Then_Forward(attack->Owner);
        // Signature from 0x1404f5f6c: rcx=component, rdx=query, XMM0 float result, slot 35.
        using Limit=float(*)(void*,void*);limit=(*reinterpret_cast<Limit**>(component))[35](component,query);}
    // COMISS/JB accepts unordered operands on this first branch.
    if(range>=limit&&limit!=-1)return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from 0x1404f5fa2: rcx=mode, pointer return, slot 69; 0x1404f5fda slot 28 EAX.
    using Manager=void*(*)(void*);void* manager=(*reinterpret_cast<Manager**>(mode))[69](mode);void* orderObject=behavior->Object;if(!manager)return;
    if(!Can_Move_Object_PU(manager,orderObject)){mode=*engine::modes::Manager_Field<void*,0x38>();using Kind=std::int32_t(*)(void*);auto kind=mode?(*reinterpret_cast<Kind**>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();if(kind==1&&behavior->Object->Linked!=-1)orderObject=Get_First_Node_Link(behavior->Object->Link);}
    void* path=gameobject::Locomotor_Formation(manager,orderObject);float result[4];
    if(!path||Query_Order_Range_TF(path,orderObject,target,result)!=0)Dispatch_Attack_WB(behavior->Object,target,0,0,0,0xffffffff,0);
}
REIMPL_REPLACE(0x1404f5e30,leaf::Attack_Target_If_In_Range_WU);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
namespace {
// Lua parameter casts: signature from calls 0x14069e84e/891/8d1 (RCX, pointer result),
// retain at 0x14069e86a (RCX only), release at 0x14069ef80 (RCX only).
void* Retain_Lua_Type_WU(void* value,std::uintptr_t identity) {
    if(!value)return nullptr;
    using Type=Type_Link_WU*(*)(void*);using Ref=void(*)(void*);
    for(auto* type=(*reinterpret_cast<Type**>(value))[4](value);type;type=type->Parent)
        if(engine::lua::Type_Matches(type,identity)){(*reinterpret_cast<Ref**>(value))[0](value);return value;}
    return nullptr;
}
void Release_Lua_WU(void* value) {if(value){using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(value))[1](value);}}
struct Nearest_Object_WU {std::uint8_t Base[0x18];std::uint8_t Link;std::uint8_t Gap19[0x5f];float Position[3];std::uint8_t Gap84[0x31c];std::uint8_t Flags;};
static_assert(offsetof(Nearest_Object_WU,Link)==0x18);
static_assert(offsetof(Nearest_Object_WU,Position)==0x78);
static_assert(offsetof(Nearest_Object_WU,Flags)==0x3a0);
struct Nearest_Type_WU {std::uint8_t Base[0x1648];std::uint64_t Categories,Properties;};
static_assert(offsetof(Nearest_Type_WU,Categories)==0x1648);
static_assert(offsetof(Nearest_Type_WU,Properties)==0x1650);
struct Nearest_Target_WU {std::uint8_t Base[0x38];void* Target;};
static_assert(offsetof(Nearest_Target_WU,Target)==0x38);
struct Lua_String_WU {std::uint8_t Base[0x10];game_stl::String Text;};
static_assert(offsetof(Lua_String_WU,Text)==0x10);
struct Nearest_Player_WU {std::uint8_t Base[0x4c];std::int32_t ID;};
static_assert(offsetof(Nearest_Player_WU,ID)==0x4c);
struct Nearest_Owner_WU {std::uint8_t Base[0x68];void* State;};
static_assert(offsetof(Nearest_Owner_WU,State)==0x68);
struct Nearest_Owner_State_WU {std::uint8_t Base[0x108];std::uint8_t Disabled;};
static_assert(offsetof(Nearest_Owner_State_WU,Disabled)==0x108);
struct Nearest_Node_WU {void* Previous;Nearest_Node_WU* Next;void* Unused;std::uint8_t* Link;};
static_assert(offsetof(Nearest_Node_WU,Next)==8);
static_assert(offsetof(Nearest_Node_WU,Link)==0x18);
struct Nearest_List_WU {void* Base;Nearest_Node_WU Sentinel;};
static_assert(offsetof(Nearest_List_WU,Sentinel)==8);
struct Nearest_Registry_WU {std::uint8_t Base[0x88];Nearest_List_WU** Lists;};
static_assert(offsetof(Nearest_Registry_WU,Lists)==0x88);
}
namespace leaf {
void* Find_Nearest_WU(void* self,void* script,void* parameters) {
    auto* args=static_cast<Lua_Arguments_WU*>(parameters);
    if(static_cast<std::uint64_t>((args->Last-args->First)-1)>3){Script_Error_VR(script,"Find_Nearest - invalid number of parameters.  Expected between 1 and 4, got %d.",args->Last-args->First);return nullptr;}
    // Signature from call site 0x14069e814: RCX=mode; AL predicate, slot 30.
    void* mode=*engine::modes::Manager_Field<void*,0x38>();using Tactical=bool(*)(void*);
    if(!mode||!(*reinterpret_cast<Tactical**>(mode))[30](mode)){Script_Error_VR(script,"Find_Nearest - this function may only be used in tactical modes.");return nullptr;}
    void* object=Retain_Lua_Type_WU(*args->First,0x140a43b18);
    void* target=Retain_Lua_Type_WU(*args->First,0x140a44280);
    void* taskforce=Retain_Lua_Type_WU(*args->First,0x140a441e0);
    void* result=nullptr;
    auto cleanup=[&](){Release_Lua_WU(taskforce);Release_Lua_WU(target);Release_Lua_WU(object);};
    if(!object&&!target&&!taskforce){Script_Error_VR(script,"Find_Nearest - invalid type for parameter 1; expected game object, ai target or taskforce.");cleanup();return nullptr;}
    Nearest_Object_WU* exclude=nullptr;float position[3];
    auto getObject=::engine::lua::Wrapped_Object_Value<Nearest_Object_WU*>;
    if(object&&getObject(object)){exclude=getObject(object);std::memcpy(position,exclude->Position,sizeof position);}
    else {
        float* source;auto* ai=static_cast<Nearest_Target_WU*>(target);
        if(ai&&ai->Target){
            // Signatures from call sites 0x14069e9c1/9d0: RCX=AI target; pointer results, slots 6/13.
            using GetObject=Nearest_Object_WU*(*)(void*);using GetPosition=float*(*)(void*);
            exclude=(*reinterpret_cast<GetObject**>(ai->Target))[6](ai->Target);source=(*reinterpret_cast<GetPosition**>(ai->Target))[13](ai->Target);
            std::memcpy(position,source,sizeof position);
        }else if(taskforce){
            // Signature from call site 0x14069e9ec: RCX=taskforce, RDX=0x58-byte result, pointer return.
            std::uint8_t buffer[0x58];using GetPosition=float*(*)(void*,void*);
            source=(*reinterpret_cast<GetPosition**>(taskforce))[46](taskforce,buffer);std::memcpy(position,source,sizeof position);
        }else {Script_Error_VR(script,"Find_Nearest - parameter 1 is already dead; cannot extract a position from it.");cleanup();return nullptr;}
    }
    void* wantedType=nullptr;Nearest_Player_WU* player=nullptr;std::uint8_t relation=1;
    std::uint64_t properties=~std::uint64_t(0),categories=~std::uint64_t(0);
    if(args->Last-args->First>1){
        auto* string=static_cast<Lua_String_WU*>(Retain_Lua_Type_WU(args->First[1],0x140a157d0));std::uint32_t index=1;
        if(string){
            // Signature from call sites 0x14069eb77/0x14069ec19: RCX converter, RDX string, R8 mask, AL success.
            using Convert=bool(*)(void*,game_stl::String*,std::uint64_t*);
            game_stl::String copy;game_stl::Construct_Empty(&copy);Assign_String_TA(&copy,string->Text.c_str(),std::strlen(string->Text.c_str()));
            void* converter=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Property);bool converted=(*reinterpret_cast<Convert**>(converter))[4](converter,&copy,&properties);Destroy_Local_String_WU(copy);
            if(!converted){game_stl::Construct_Empty(&copy);Assign_String_TA(&copy,string->Text.c_str(),std::strlen(string->Text.c_str()));converter=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);converted=(*reinterpret_cast<Convert**>(converter))[4](converter,&copy,&categories);Destroy_Local_String_WU(copy);
                if(!converted){wantedType=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&string->Text));if(!wantedType){Script_Error_VR(script,"Find_Nearest - unknown game object type, properties mask or catefory %s.",string->Text.c_str());Release_Lua_WU(string);cleanup();return nullptr;}}
            }index=2;
        }
        if(index+1<static_cast<std::uint64_t>(args->Last-args->First)){
            void* wrapper=Retain_Lua_Type_WU(args->First[index],0x140a44260);
            if(wrapper)player=reinterpret_cast<Nearest_Player_WU*>(tiny::Get_Qword_Field<0x28>(wrapper));
            auto* flag=static_cast<Lua_Boolean_WU*>(Retain_Lua_Type_WU(args->First[index+1],0x140a157b0));if(flag){relation=flag->Value;Release_Lua_WU(flag);}Release_Lua_WU(wrapper);
        }Release_Lua_WU(string);
    }
    const bool observe=engine::application::Observing_Space_Queries();
    std::vector<unsigned> rejected;
    unsigned candidates=0;
    float best=(0x1.bc16d6p+59f);Nearest_Object_WU* selected=nullptr;
    auto count=[](){return static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());};
    for(std::uint32_t i=0;static_cast<std::int32_t>(i)<count();++i){
        auto* owner=static_cast<Nearest_Owner_WU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<std::int32_t>(i)));
        if(!owner||(owner->State&&static_cast<Nearest_Owner_State_WU*>(owner->State)->Disabled))continue;
        if(player&&static_cast<std::uint8_t>(Flag_Table_Is_Clear_For_Entry(owner,player))!=relation)continue;
        auto* list=(*engine::modes::Tactical_Perception_Grid_Field<Nearest_Registry_WU*>())->Lists[i];
        for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next){
            auto* current=node->Link?reinterpret_cast<Nearest_Object_WU*>(node->Link-0x18):nullptr;
            if((current->Flags&0x40)||current==exclude)continue;
            if(wantedType&&GameObject_Get_Effective_Type_OV(current)!=wantedType)continue;
            if(properties!=~std::uint64_t(0)&&!(static_cast<Nearest_Type_WU*>(GameObject_Get_Effective_Type_OV(current))->Properties&properties))continue;
            if(!(static_cast<Nearest_Type_WU*>(GameObject_Get_Effective_Type_OV(current))->Categories&categories))continue;
            ++candidates;
            // 0x14069ee89 sets force even when ordinary AI fog is disabled.
            if(player&&Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),player->ID,current,1)){
                if(observe)rejected.push_back(::tiny::Get_Dword_Field<0x50>(current));
                continue;
            }
            float dy=current->Position[1]-position[1],dx=current->Position[0]-position[0],dz=current->Position[2]-position[2];float distance=dy*dy+dx*dx+dz*dz;
            if(distance<best){best=distance;selected=current;}
        }
    }
    if(observe)engine::application::Observe_Nearest_Query(script,player?player->ID:-1,candidates,
        rejected.data(),static_cast<unsigned>(rejected.size()),selected);
    if(selected)result=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(selected,script,1)));
    cleanup();return result;
}
REIMPL_REPLACE(0x14069e7c0,leaf::Find_Nearest_WU);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
namespace {
struct Formation_Movement_WU {std::uint8_t Base[0x114];float Forward,Side,Vertical;};
static_assert(offsetof(Formation_Movement_WU,Forward)==0x114);
static_assert(offsetof(Formation_Movement_WU,Side)==0x118);
static_assert(offsetof(Formation_Movement_WU,Vertical)==0x11c);
struct Formation_Object_WU {std::uint8_t Base[0x78];float Position[3];float Orientation[3];std::uint8_t Gap90[0x18];Formation_Movement_WU* Movement;std::uint8_t Gapb0[0x1e8];void* Type;};
static_assert(offsetof(Formation_Object_WU,Position)==0x78);
static_assert(offsetof(Formation_Object_WU,Orientation)==0x84);
static_assert(offsetof(Formation_Object_WU,Movement)==0xa8);
static_assert(offsetof(Formation_Object_WU,Type)==0x298);
struct Formation_Behavior_WU {std::uint8_t Base[0x28];Formation_Object_WU* Owner;};
static_assert(offsetof(Formation_Behavior_WU,Owner)==0x28);
void Append_Formation_WU(game_stl::Vector<void*>& vector,void** value){if(vector.Last==vector.End)leaf::Insert_Qword_Vector_TB(&vector,vector.Last,reinterpret_cast<const std::uint64_t*>(value));else {*vector.Last=*value;++vector.Last;}}
void Free_Formation_Vector_WU(game_stl::Vector<void*>& vector){if(vector.First)game_stl::Deallocate_Bytes(vector.First,static_cast<std::size_t>(vector.End-vector.First)*8);}
}
namespace leaf {
std::uint32_t Place_Formation_Members_WU(void* self,std::uint8_t move,const float* direction) {
    auto* behavior=static_cast<Formation_Behavior_WU*>(self);game_stl::Vector<void*> members{nullptr,nullptr,nullptr};
    // Signature from call site 0x1405ac9ce: RCX=owner, EDX=22, pointer return, GameObject slot 2.
    using Query=void*(*)(void*,std::uint32_t);void* group=(*reinterpret_cast<Query**>(behavior->Owner))[2](behavior->Owner,22);
    if(!group)return false;const auto count=static_cast<std::uint32_t>(collision::Interface_Member_Count(group));if(!count)return false;
    for(std::uint32_t i=0;i<count;++i){void* member=collision::Interface_Member_At(group,static_cast<std::int32_t>(i));if(member)Append_Formation_WU(members,&member);}
    const auto* origin=behavior->Owner->Position;
    const float sideX=-direction[1],sideY=direction[0];
    engine::modes::Formation_Projection projection(origin[0],origin[1],origin[2],direction);
    auto compare=engine::modes::Formation_Projection::Greater;
    Sort_Pointers_By_Callback_VP(members.First,members.Last,members.Last-members.First,compare);
    auto columns=static_cast<std::int64_t>(foundation::Square_Root(static_cast<float>(count)));
    if(static_cast<std::uint32_t>(columns)*static_cast<std::uint32_t>(columns)!=count)columns=static_cast<std::uint32_t>(columns)+1;
    if(!static_cast<std::int32_t>(columns)){Free_Formation_Vector_WU(members);return false;}
    game_stl::Vector<void*> row{nullptr,nullptr,nullptr};float forward=0,firstDepth=0,totalDepth=0;bool first=true;
    const float scale=Is_Unit_Ability_Enabled_VU(behavior->Owner,7,1)?*engine::config::Game_Constants_Field<float,0x153c>():1.0f;
    auto width=collision::Collision_Object_Width;auto height=collision::Collision_Object_Height;auto spacing=&::tiny::Get_Float_Field<0x16d4>;
    while(members.Last-members.First!=0){
        if(row.Last-row.First!=0)row.Last=row.First;
        auto take=static_cast<std::uint32_t>(members.Last-members.First);if(take>=static_cast<std::uint32_t>(columns))take=static_cast<std::uint32_t>(columns);
        for(std::uint32_t i=0;i<take;++i){Append_Formation_WU(row,members.First);std::memmove(members.First,members.First+1,static_cast<std::size_t>(members.Last-(members.First+1))*8);--members.Last;}
        projection.AxisX=direction[1];projection.AxisY=-direction[0];
        Sort_Pointers_By_Callback_VP(row.First,row.Last,row.Last-row.First,compare);
        float depth=0,maxSpacing=0,span=0;
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(row.Last-row.First);++i){
            auto* object=static_cast<Formation_Object_WU*>(row.First[i]);void* type=object->Type;
            float h=height(object),gap=spacing(type)*20.0f*scale;
            // COMISS/JA skips only an ordered greater result; unordered takes the assignment.
            if(!(depth>width(object)))depth=width(object);if(!(maxSpacing>gap))maxSpacing=gap;
            const auto size=static_cast<std::uint64_t>(row.Last-row.First);
            if(size==1)span=h*2.0f;else if(i==0||i+1==size)span+=gap*0.5f+h*2.0f;else span+=h*2.0f+gap;
        }
        if(first)firstDepth=depth;else forward-=maxSpacing*0.5f+depth;
        if(members.Last-members.First==0)totalDepth=firstDepth-(forward-depth);
        first=false;float side=-span*0.5f;
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(row.Last-row.First);++i){
            auto* object=static_cast<Formation_Object_WU*>(row.First[i]);float h=height(object),gap=spacing(object->Type)*20.0f*0.5f*scale;
            if(row.Last-row.First==1)side=0;else if(i==0)side+=h;else side+=gap+h;
            if(object->Movement){object->Movement->Side=side;object->Movement->Forward=forward;object->Movement->Vertical=0;side+=gap+h;}
        }
        forward-=maxSpacing*0.5f+depth;
    }
    float center=totalDepth*0.5f-firstDepth;
    for(std::uint32_t i=0;i<count;++i){auto* object=static_cast<Formation_Object_WU*>(collision::Interface_Member_At(group,static_cast<std::int32_t>(i)));if(!object)continue;
        auto* movement=object->Movement;float side=movement->Side,f=movement->Forward+center;movement->Side=side;movement->Vertical=movement->Vertical;movement->Forward=f;
        if(move){auto* owner=behavior->Owner;float position[3]={sideX*side+(f*direction[0]+owner->Position[0]),f*direction[1]+owner->Position[1]+side*sideY,f*0.0f+owner->Position[2]+side*0.0f};
            Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),position,0);Set_Object_Position_Pair(object,behavior->Owner->Orientation);}
    }
    Free_Formation_Vector_WU(row);Free_Formation_Vector_WU(members);return true;
}
REIMPL_REPLACE(0x1405ac970,leaf::Place_Formation_Members_WU);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Threat_Record_WU {std::uint32_t Frame;std::uint32_t Padding;game_stl::Vector<float> Positions;std::uint64_t Other[6];std::uint32_t Mask;std::uint16_t Flags;};
static_assert(offsetof(Threat_Record_WU,Frame)==0);
static_assert(offsetof(Threat_Record_WU,Positions)==8);
static_assert(offsetof(Threat_Record_WU,Other)==0x20);
static_assert(offsetof(Threat_Record_WU,Mask)==0x50);
static_assert(offsetof(Threat_Record_WU,Flags)==0x54);
struct Threat_Node_WU {Threat_Node_WU* Next;Threat_Node_WU* Previous;std::int32_t ID;std::uint32_t Padding;Threat_Record_WU* Value;};
static_assert(offsetof(Threat_Node_WU,Next)==0);
static_assert(offsetof(Threat_Node_WU,Previous)==8);
static_assert(offsetof(Threat_Node_WU,ID)==0x10);
static_assert(offsetof(Threat_Node_WU,Value)==0x18);
struct Threat_System_WU {std::uint8_t Base[0x10];Enum_Map_WU Records;std::uint8_t Gap50[0x1c];std::int32_t Timer[2];};
static_assert(offsetof(Threat_System_WU,Records)==0x10);
static_assert(offsetof(Threat_System_WU,Timer)==0x6c);
struct Threat_Type_WU {std::uint8_t Base[0xd5];std::uint8_t Is_Space;};
static_assert(offsetof(Threat_Type_WU,Is_Space)==0xd5);
struct Threat_Behavior_WU {std::uint8_t Base[0x63e];std::uint8_t Enabled;};
static_assert(offsetof(Threat_Behavior_WU,Enabled)==0x63e);
struct Threat_Object_WU {std::uint8_t Base[0x38];std::uint8_t Signal;std::uint8_t Gap39[0x17];std::int32_t ID;std::uint8_t Gap54[0x24];float Position[3];std::uint8_t Gap84[0x214];Threat_Type_WU* Type;std::uint8_t Gap2a0[0x18];Threat_Behavior_WU* Behavior;std::uint8_t Gap2c0[0xe0];std::uint8_t Flags;std::uint8_t Gap3a1[6];std::uint8_t Disabled;};
static_assert(offsetof(Threat_Object_WU,Signal)==0x38);
static_assert(offsetof(Threat_Object_WU,ID)==0x50);
static_assert(offsetof(Threat_Object_WU,Position)==0x78);
static_assert(offsetof(Threat_Object_WU,Type)==0x298);
static_assert(offsetof(Threat_Object_WU,Behavior)==0x2b8);
static_assert(offsetof(Threat_Object_WU,Flags)==0x3a0);
static_assert(offsetof(Threat_Object_WU,Disabled)==0x3a7);
std::uint64_t Integer_Hash_WU(std::uint32_t id){auto x=(id^0xdeadbeefU)&0x7fffffffU;auto h=static_cast<std::int32_t>((x%0x1f31d)*0x41a7-(x/0x1f31d)*0xb14);if(h<0)h+=0x7fffffff;return static_cast<std::uint64_t>(h);}
Threat_Node_WU* Find_Threat_WU(Enum_Map_WU& map,std::int32_t id){
    auto bucket=Integer_Hash_WU(static_cast<std::uint32_t>(id))&map.Mask;auto* head=reinterpret_cast<Threat_Node_WU*>(map.Head);auto* node=static_cast<Threat_Node_WU*>(map.Buckets.First[bucket*2+1]);
    if(node==head)return head;
    if(id<node->ID){do {if(node==map.Buckets.First[bucket*2])return head;node=node->Previous;}while(id<node->ID);}
    if(node->ID<id)return head;return node?node:head;
}
}
namespace leaf {
void Refresh_Ground_Threat_Map_WU(void* self) {
    auto* system=static_cast<Threat_System_WU*>(self);void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call sites 0x14053a413/50f: RCX mode, EAX id, slot 28;
    // 0x14053a431: RCX mode, pointer result, slot 70.
    using Kind=std::int32_t(*)(void*);using Manager=void*(*)(void*);
    if((*reinterpret_cast<Kind**>(mode))[28](mode)!=1)return;
    mode=*engine::modes::Manager_Field<void*,0x38>();void* manager=(*reinterpret_cast<Manager**>(mode))[70](mode);if(!manager)return;
    bool elapsed=leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<const leaf_h::IntSpan*>(system->Timer));if(elapsed)Store_Pair_With_Global_Base(system->Timer,30);
    auto* list=reimpl::original<Nearest_List_WU*(*)(void*)>(0x140508ec0)(manager);std::uint32_t oldMask=0;
    for(auto* link=list->Sentinel.Next;link!=&list->Sentinel;link=link->Next){
        auto* object=link->Link?reinterpret_cast<Threat_Object_WU*>(link->Link-0x18):nullptr;
        auto mask=static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));
        if(mask!=16||!object||object->Disabled)continue;
        mode=*engine::modes::Manager_Field<void*,0x38>();auto kind=mode?(*reinterpret_cast<Kind**>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        auto& map=system->Records;auto* head=reinterpret_cast<Threat_Node_WU*>(map.Head);
        if(kind==2&&object->Type->Is_Space){
            auto* first=Find_Threat_WU(map,object->ID);if(first!=head&&first->Value)oldMask=first->Value->Mask;
            auto* node=Find_Threat_WU(map,object->ID);if(node==head){oldMask=0;continue;}
            if(node->Value)Destroy_Waypoints_VS(node->Value,1);
            auto bucket=Integer_Hash_WU(static_cast<std::uint32_t>(node->ID))&map.Mask;auto** bounds=&map.Buckets.First[bucket*2];
            if(bounds[1]==node){if(bounds[0]==node){bounds[0]=head;bounds[1]=head;}else bounds[1]=node->Previous;}else if(bounds[0]==node)bounds[0]=node->Next;
            --map.Size;node->Previous->Next=node->Next;node->Next->Previous=node->Previous;game_stl::Game_Delete(node,0x20);
            auto* signals=engine::signals::Get_Dispatcher();Find_Dword_Key_Or_Return_Self_JZ(signals,&object->Signal,self,16);Mark_First_Entry_For_Each_Bit(self,oldMask);oldMask=0;
        }else {
            if(!object->Behavior||!object->Behavior->Enabled||(object->Flags&2))continue;
            bool added=false;auto* node=Find_Threat_WU(map,object->ID);Threat_Record_WU* record=node!=head?node->Value:nullptr;
            if(!record){record=static_cast<Threat_Record_WU*>(game_stl::Game_New(0x58));if(record){record->Frame=0xffffffff;record->Positions={nullptr,nullptr,nullptr};for(auto& v:record->Other)v=0;record->Mask=0;record->Flags=0;}
                Dword_Pointer_WU value{static_cast<std::uint32_t>(object->ID),0,record};void* result[2];Insert_Integer_Pointer_QJ(&map,result,&value);
                auto* signals=engine::signals::Get_Dispatcher();Attach_Signal_If_Present_QP(signals,&object->Signal,self,16);added=true;if(!record){oldMask=0;continue;}}
            auto previous=record->Mask;auto current=static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
            Reset_Id_Record(record);record->Frame=frame;Append_Triple_UC(record,object->Position);record->Mask=current;
            if(elapsed||current!=previous||added){Mark_First_Entry_For_Each_Bit(self,current);Mark_First_Entry_For_Each_Bit(self,previous);}oldMask=0;
        }
    }
}
REIMPL_REPLACE(0x14053a400,leaf::Refresh_Ground_Threat_Map_WU);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
namespace {
struct String_ID_WU {game_stl::String Name;std::int32_t ID;};
static_assert(offsetof(String_ID_WU,Name)==0);
static_assert(offsetof(String_ID_WU,ID)==0x20);
struct ID_String_WU {std::int32_t ID;std::uint32_t Padding;game_stl::String Name;};
static_assert(offsetof(ID_String_WU,ID)==0);
static_assert(offsetof(ID_String_WU,Name)==8);
void Copy_Game_String_WU(game_stl::String& out,const game_stl::String& in){leaf::Copy_String_Construct(&out,&in);}
}
namespace leaf {
void* Create_Movement_Class_Enum_WU(const void* prefix,const void* enumName) {
    return foundation::Load_Surface_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(enumName));
}
REIMPL_REPLACE(0x14046c120,leaf::Create_Movement_Class_Enum_WU);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
namespace {
using Database_Tree_WU=engine::resources::Campaign_Tree;
static_assert(offsetof(Database_Tree_WU,Head)==0);
static_assert(offsetof(Database_Tree_WU,Size)==8);
using Database_File_Node_WU=engine::resources::Campaign_File_Node;
static_assert(offsetof(Database_File_Node_WU,CRC)==0x20);
static_assert(offsetof(Database_File_Node_WU,Filename)==0x28);
static_assert(offsetof(Database_File_Node_WU,Timestamp)==0x48);
using Database_Object_Node_WU=engine::resources::Campaign_Object_Node;
static_assert(offsetof(Database_Object_Node_WU,CRC)==0x20);
static_assert(offsetof(Database_Object_Node_WU,Value)==0x28);
struct Database_List_Node_WU {Database_List_Node_WU* Next;Database_List_Node_WU* Previous;game_stl::String Filename;std::uint64_t Timestamp;};
static_assert(offsetof(Database_List_Node_WU,Next)==0);
static_assert(offsetof(Database_List_Node_WU,Previous)==8);
static_assert(offsetof(Database_List_Node_WU,Filename)==0x10);
static_assert(offsetof(Database_List_Node_WU,Timestamp)==0x30);
struct Database_List_WU {Database_List_Node_WU* Head;std::uint64_t Size;};
using Campaign_Database_WU=engine::resources::Campaign_Database;
static_assert(offsetof(Campaign_Database_WU,Ready)==0);
static_assert(offsetof(Campaign_Database_WU,Objects)==8);
static_assert(offsetof(Campaign_Database_WU,Filename)==0x18);
static_assert(offsetof(Campaign_Database_WU,Files)==0x38);
struct Tree_Location_WU {Tree_Node_WU* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(offsetof(Tree_Location_WU,Parent)==0);
static_assert(offsetof(Tree_Location_WU,Left)==8);
Tree_Node_WU* Find_Database_Node_WU(Database_Tree_WU& tree,std::uint32_t crc,Tree_Location_WU& location){
    auto* node=tree.Head->Parent;auto* lower=tree.Head;location.Parent=node;location.Left=0;
    while(!node->Is_Nil){location.Parent=node;auto key=reinterpret_cast<Database_Object_Node_WU*>(node)->CRC;location.Left=crc<=key;if(location.Left){lower=node;node=node->Left;}else node=node->Right;}
    if(lower->Is_Nil||crc<reinterpret_cast<Database_Object_Node_WU*>(lower)->CRC)return nullptr;return lower;
}
void Initialize_Database_Node_WU(Tree_Node_WU& node,Tree_Node_WU* head){node.Left=head;node.Parent=head;node.Right=head;node.Color=0;node.Is_Nil=0;}
Database_File_Node_WU* Get_Database_File_WU(Database_Tree_WU& tree,std::uint32_t crc){
    Tree_Location_WU location;auto* found=Find_Database_Node_WU(tree,crc,location);if(found)return reinterpret_cast<Database_File_Node_WU*>(found);
    if(tree.Size==0x333333333333333ULL)leaf::Throw_Vector_Too_Long_RZ();
    auto* node=static_cast<Database_File_Node_WU*>(game_stl::Game_New(0x50));node->CRC=crc;node->Timestamp=0;game_stl::Construct_Empty(&node->Filename);Initialize_Database_Node_WU(node->Links,tree.Head);
    return static_cast<Database_File_Node_WU*>(leaf::Insert_Tree_Node_QI(&tree,&location,node));
}
Database_Object_Node_WU* Get_Database_Object_WU(Database_Tree_WU& tree,std::uint32_t crc){
    Tree_Location_WU location;auto* found=Find_Database_Node_WU(tree,crc,location);if(found)return reinterpret_cast<Database_Object_Node_WU*>(found);
    if(tree.Size==0x555555555555555ULL)leaf::Throw_Vector_Too_Long_RZ();
    auto* node=static_cast<Database_Object_Node_WU*>(game_stl::Game_New(0x30));node->CRC=crc;node->Value=nullptr;Initialize_Database_Node_WU(node->Links,tree.Head);
    return static_cast<Database_Object_Node_WU*>(leaf::Insert_Tree_Node_QI(&tree,&location,node));
}
void Clear_Database_Files_WU(Database_Tree_WU& tree){auto* head=tree.Head;foundation::Erase_String_Tree50(&tree,&tree,head->Parent);head->Parent=head;head->Left=head;head->Right=head;tree.Size=0;}
void Concatenate_Database_Path_WU(game_stl::String& path,const char* prefix,const game_stl::String& filename){
    auto prefixSize=std::strlen(prefix);if(0x7fffffffffffffffULL-filename.Size<prefixSize)reimpl::original<void(*)()>(0x140022610)();
    auto size=prefixSize+filename.Size;game_stl::Construct_Empty(&path);if(size>15){auto capacity=size|15ULL;if(capacity<22)capacity=22;if(capacity>0x7fffffffffffffffULL)capacity=0x7fffffffffffffffULL;path.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));path.Capacity=capacity;}
    path.Size=size;auto* data=const_cast<char*>(path.c_str());std::memmove(data,prefix,prefixSize);std::memmove(data+prefixSize,filename.c_str(),filename.Size);data[size]=0;
}
void Load_Database_File_List_WU(XML_Cursor_WU* cursor,Database_Tree_WU& files,Database_List_WU* list,std::uintptr_t prefixAddress){
    std::int32_t next;
    do {game_stl::String tag,name,path;game_stl::Construct_Empty(&tag);leaf::Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&tag));game_stl::Construct_Empty(&name);leaf::Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&name));
        Concatenate_Database_Path_WU(path,*reimpl::at<const char*>(prefixAddress),name);
        {FileClass file(*reinterpret_cast<const std::string*>(&path));
            if(!file.FileClass::Open(0,false))::Debug_Printf("Error: Unable to open listed XML file '%s'\012",path.c_str());
            else {game_stl::String copy;Copy_Game_String_WU(copy,name);auto date=file.FileClass::Get_Date_Time();auto length=list?name.Size:std::strlen(name.c_str());auto crc=leaf::crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(length),0);
                auto* node=Get_Database_File_WU(files,crc);if(&node->Filename!=&copy)leaf::Assign_String_TA(&node->Filename,copy.c_str(),copy.Size);node->Timestamp=date;
                if(list){auto* head=list->Head;if(list->Size==0x492492492492492ULL)reimpl::original<void(*)(const char*)>(0x1407408dc)("list too long");
                    auto* entry=static_cast<Database_List_Node_WU*>(game_stl::Game_New(0x38));Copy_Game_String_WU(entry->Filename,copy);entry->Timestamp=date;++list->Size;entry->Previous=head->Previous;entry->Next=head;head->Previous=entry;entry->Previous->Next=entry;}
                file.FileClass::Close();Destroy_Local_String_WU(copy);
            }
            next=static_cast<std::int32_t>(leaf::Xml_Cursor_Next_Sibling(cursor));
        }
        game_stl::Tidy(&path);game_stl::Tidy(&name);game_stl::Tidy(&tag);
    }while(next==0);
}
struct Campaign_Data_WU {game_stl::String Name;std::uint32_t CRC;};
static_assert(offsetof(Campaign_Data_WU,Name)==0);
static_assert(offsetof(Campaign_Data_WU,CRC)==0x20);
}
namespace leaf {
bool Load_Campaign_Database_WU(void* self,const void* input,std::uint8_t update) {
    auto* database=static_cast<Campaign_Database_WU*>(self);auto* filename=static_cast<const game_stl::String*>(input);
    Debug_Printf("Creating campaign data entries from XML database file %s...\012",filename->c_str());
    if(&database->Filename!=filename)Assign_String_TA(&database->Filename,filename->c_str(),filename->Size);
    struct Document {
        engine_xml::Document* Value;
        Document():Value(static_cast<engine_xml::Document*>(foundation::Allocate(sizeof(engine_xml::Document)))){new(Value)engine_xml::Document;}
        ~Document(){engine_xml::Clear(*Value);Value->~Document();foundation::Deallocate_Sized(Value,sizeof(engine_xml::Document));}
    };
    if(!update){
        Document document;auto* cursor=document.Value;
        if(static_cast<std::int32_t>(Parse_Xml_File_WI(cursor,input,1))<0)return false;
        Clear_Database_Files_WU(database->Files);
        std::int32_t status;
        do {
            std::string tag,name;engine_xml::Name(cursor,&tag);engine_xml::Text(cursor,&name);
            std::string path=engine::resources::Campaign_Root;path+=name;FileClass file(path);
            if(!file.FileClass::Open(0,false))Debug_Printf("Error: Unable to open listed XML file '%s'",path.c_str());
            else {
                auto date=file.FileClass::Get_Date_Time();auto crc=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0);
                auto* node=Get_Database_File_WU(database->Files,crc);
                Assign_String_TA(&node->Filename,name.c_str(),name.size());node->Timestamp=date;file.FileClass::Close();
            }
            status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
        }while(status==0);
    }
    for(auto* link=database->Files.Head->Left;link!=database->Files.Head;link=Next_Tree_Node_WU(link)){
        auto* node=reinterpret_cast<Database_File_Node_WU*>(link);char path[280];std::strcpy(path,engine::resources::Campaign_Root);std::strcat(path,node->Filename.c_str());bool load=!update;
        if(update){FileClass file(path);if(file.FileClass::Open(0,false)==true){auto date=file.FileClass::Get_Date_Time();load=node->Timestamp<date;if(load)node->Timestamp=date;file.FileClass::Close();}}
        if(!load)continue;Debug_Printf("Creating campaign data entries from database file %s\012",node->Filename.c_str());
        Document document;auto* cursor=document.Value;std::string parsePath=path;
        if(static_cast<std::int32_t>(Parse_Xml_File_WI(cursor,&parsePath,1))<0){Debug_Printf("Error: Can't create campaign data entries from database file %s\012",path);return false;}
        bool more=true;do {
            std::string name;Lookup_Text_Attribute_BP(cursor,"Name",&name);char upper[256];std::strcpy(upper,name.c_str());foundation::Uppercase(upper);
            auto crc=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(std::strlen(upper)),0);
            void* memory=game_stl::Game_New(0x380);Campaign_Data_WU* object=nullptr;
            try{object=static_cast<Campaign_Data_WU*>(Construct_Campaign_Data_WL(memory,cursor));}catch(...){game_stl::Game_Delete(memory,0x380);throw;}
            struct Pending {
                Campaign_Data_WU* Value;
                ~Pending(){if(Value){Destroy_Planner_Members_OH(Value);game_stl::Game_Delete(Value,0x380);}}
            }pending{object};
            if(!update){
                Assign_String_TA(&object->Name,upper,std::strlen(upper));object->CRC=crc;
                auto* object_node=Get_Database_Object_WU(database->Objects,crc);Pending previous{static_cast<Campaign_Data_WU*>(object_node->Value)};
                object_node->Value=object;pending.Value=nullptr;
            }else Assign_Map_Description_UX(Get_Database_Object_WU(database->Objects,crc)->Value,object);
            if(Xml_Cursor_Next_Sibling(cursor)!=0)more=false;
        }while(more);
    }
    database->Ready=1;return true;
}
REIMPL_REPLACE(0x140479fe0,leaf::Load_Campaign_Database_WU);
}


#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <intrin.h>
namespace {
// GameObjectTypeClass color overrides and PlayerClass faction color fields,
// as accessed by 0x1403935b0. Original routine name unknown.
struct Render_Type_WU {
    std::uint8_t Pad00[0x27]; std::uint8_t Owner_Color;
    std::uint8_t Pad28[0x2c8]; float Color[4];
};
static_assert(offsetof(Render_Type_WU,Owner_Color)==0x27);
static_assert(offsetof(Render_Type_WU,Color)==0x2f0);
struct Render_Object_WU {
    std::uint8_t Pad00[0x58]; std::int32_t Owner_Index;
    std::uint8_t Pad5c[0x23c]; Render_Type_WU* Type; void* Model;
};
static_assert(offsetof(Render_Object_WU,Owner_Index)==0x58);
static_assert(offsetof(Render_Object_WU,Type)==0x298);
static_assert(offsetof(Render_Object_WU,Model)==0x2a0);
struct Render_Faction_WU {
    std::uint8_t Pad00[0xd8]; float Color[4];
    std::uint8_t Pade8[0x20]; std::uint8_t Use_Type_Color;
};
static_assert(offsetof(Render_Faction_WU,Color)==0xd8);
static_assert(offsetof(Render_Faction_WU,Use_Type_Color)==0x108);
struct Render_Player_WU {
    std::uint8_t Pad00[0x54]; std::int32_t ID;
    std::uint8_t Pad58[0x10]; Render_Faction_WU* Faction;
};
static_assert(offsetof(Render_Player_WU,ID)==0x54);
static_assert(offsetof(Render_Player_WU,Faction)==0x68);

const float* Default_Render_Color_WU() {
    return engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Object_Default);
}
bool Has_Type_Color_WU(Render_Object_WU* object) {
    float zero[4];
    auto* color=engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(zero,0,0,0,0);
    const bool result=leaf::Color_Not_Equal(object->Type->Color,color);

    return result;
}
void Set_Render_Color_WU(Render_Object_WU* object,const float* color,std::uint8_t force) {
    // The original copies only RGB into its 0x10-byte argument local.
    float rgb[4];rgb[0]=color[0];rgb[1]=color[1];rgb[2]=color[2];
    leaf::Set_Model_Color_WL(object->Model,rgb,force);
}
}
namespace leaf {
void Update_Object_Render_Color_WU(void* self,std::uint8_t use_owner,const float* override_color,std::uint8_t force) {
    auto* object=static_cast<Render_Object_WU*>(self);
    void* mode=engine::modes::Manager_Field<void,0x0>();void* players=::players::Primary_Field<void>();
    if(Is_Unblocked_Tactical_Owner_NA(mode)==1&&object->Type->Owner_Color==1) {
        if(use_owner&&object->Model) {
            auto* owner=static_cast<Render_Player_WU*>(collision::Find_Owner_By_Index(players,object->Owner_Index));
            auto* current=static_cast<Render_Player_WU*>(Current_Pointer(players));
            const float* color;
            if(!owner||!current)color=Default_Render_Color_WU();
            else if((owner->Faction&&owner->Faction->Use_Type_Color)||owner->ID==-1) {
                if(Has_Type_Color_WU(object))color=object->Type->Color;
                else color=owner->Faction?owner->Faction->Color:Default_Render_Color_WU();
            } else {
                const bool same_owner=owner->ID==current->ID;
                if(!same_owner)current=static_cast<Render_Player_WU*>(Find_Player_By_ID(players,owner->ID));
                if(Is_Unblocked_Tactical_Owner_NA(mode))color=static_cast<const float*>(Lookup_Owner_Table_Element_SE(current));
                else color=static_cast<const float*>(Select_Field_By_Current(same_owner?owner->Faction:current->Faction,0));
            }
            Set_Render_Color_WU(object,color,force);return;
        }
        override_color=nullptr;
    }
    if(!object->Model)return;
    if(override_color){Set_Render_Color_WU(object,override_color,force);return;}
    auto* owner=static_cast<Render_Player_WU*>(collision::Find_Owner_By_Index(players,object->Owner_Index));
    if(!owner)return;
    if(use_owner&&(!owner->Faction||!owner->Faction->Use_Type_Color)) {
        float temporary[4];Copy_Float4(temporary,static_cast<const float*>(Lookup_Owner_Table_Element_SE(owner)));
        Set_Render_Color_WU(object,temporary,force);return;
    }
    if(Has_Type_Color_WU(object))Set_Render_Color_WU(object,object->Type->Color,force);
    else if(owner->Faction)Set_Render_Color_WU(object,owner->Faction->Color,force);
}
REIMPL_REPLACE(0x1403935b0,leaf::Update_Object_Render_Color_WU);
}

namespace {
// Connection graph layouts from 0x1403ef6a0: 24-byte linked search records,
// 24-byte heap entries, and 16-byte graph edges. Original routine name unknown.
struct Connection_Object_WU {std::uint8_t Pad00[0x78];float Position[3];};
static_assert(offsetof(Connection_Object_WU,Position)==0x78);
struct Connection_Record_WU {void* Object;Connection_Record_WU* Previous;std::uint32_t Index;std::uint32_t Padding;};
static_assert(offsetof(Connection_Record_WU,Object)==0);
static_assert(offsetof(Connection_Record_WU,Previous)==8);
static_assert(offsetof(Connection_Record_WU,Index)==0x10);
static_assert(sizeof(Connection_Record_WU)==0x18);
struct Connection_Entry_WU {Connection_Record_WU* Record;float Cost;float Priority;std::uint32_t Depth;std::uint32_t Padding;};
static_assert(offsetof(Connection_Entry_WU,Record)==0);
static_assert(offsetof(Connection_Entry_WU,Cost)==8);
static_assert(offsetof(Connection_Entry_WU,Priority)==0xc);
static_assert(offsetof(Connection_Entry_WU,Depth)==0x10);
static_assert(sizeof(Connection_Entry_WU)==0x18);
struct Connection_Edge_WU {std::uint32_t Index;std::uint32_t Padding;void* Movement;};
static_assert(offsetof(Connection_Edge_WU,Index)==0);
static_assert(offsetof(Connection_Edge_WU,Movement)==8);
static_assert(sizeof(Connection_Edge_WU)==0x10);
struct Connection_Node_WU {void* Object;game_stl::Vector<Connection_Edge_WU> Edges;};
static_assert(offsetof(Connection_Node_WU,Object)==0);
static_assert(offsetof(Connection_Node_WU,Edges)==8);
struct Connection_Candidate_WU {void* VTable;std::uint64_t Unknown08;void* Types;};
static_assert(offsetof(Connection_Candidate_WU,Types)==0x10);
struct Connection_Player_WU {std::uint8_t Pad00[0x4c];std::uint32_t ID;};
static_assert(offsetof(Connection_Player_WU,ID)==0x4c);
struct Connection_Search_WU {
    foundation::IdentityMap Objects;
    game_stl::Vector<Connection_Node_WU*> Nodes;
    game_stl::Vector<Connection_Entry_WU> Entries;
    std::uint32_t Entry_Count;std::uint32_t Pad74;
    game_stl::Vector<Connection_Entry_WU*> Heap;
    std::uint32_t Heap_Count;std::uint32_t Pad94;
    game_stl::Vector<Connection_Record_WU> Records;
    std::uint32_t Record_Count;std::uint32_t Padb4;
    game_stl::Vector<float> Costs;
    game_stl::Vector<std::uint32_t> Closed;
    std::uint32_t Pade8[2];
    game_stl::Vector<std::uint32_t> Epochs;
    std::uint8_t Pad108[0x10];Connection_Object_WU* Goal;
    std::uint8_t Pad120[8];std::uint32_t Epoch;std::uint8_t Initialized;
    std::uint8_t Pad12d[3];float Speed;
};
static_assert(offsetof(Connection_Search_WU,Objects)==0);
static_assert(offsetof(Connection_Search_WU,Nodes)==0x40);
static_assert(offsetof(Connection_Search_WU,Entries)==0x58);
static_assert(offsetof(Connection_Search_WU,Entry_Count)==0x70);
static_assert(offsetof(Connection_Search_WU,Heap)==0x78);
static_assert(offsetof(Connection_Search_WU,Heap_Count)==0x90);
static_assert(offsetof(Connection_Search_WU,Records)==0x98);
static_assert(offsetof(Connection_Search_WU,Record_Count)==0xb0);
static_assert(offsetof(Connection_Search_WU,Costs)==0xb8);
static_assert(offsetof(Connection_Search_WU,Closed)==0xd0);
static_assert(offsetof(Connection_Search_WU,Epochs)==0xf0);
static_assert(offsetof(Connection_Search_WU,Goal)==0x118);
static_assert(offsetof(Connection_Search_WU,Epoch)==0x128);
static_assert(offsetof(Connection_Search_WU,Initialized)==0x12c);
static_assert(offsetof(Connection_Search_WU,Speed)==0x130);
void* Connection_Behavior_WU(void* object) {
    // signature from call sites 0x1403efa08, 0x1403efceb, 0x1403efd4c,
    // 0x1403eff3b: RCX object, EDX=3, RAX behavior; GameObject slot 2.
    using Fn=void*(*)(void*,std::uint32_t);
    return (*static_cast<Fn**>(object))[2](object,3);
}
bool Connection_Is_Friendly_WU(void* behavior,Connection_Player_WU* player) {
    // signature from call sites 0x1403efdaf/0x1403eff44: RCX behavior,
    // RAX owner; slot 19. The intervening RDX vtable is scratch.
    using Fn=void*(*)(void*);
    auto* owner=(*static_cast<Fn**>(behavior))[19](behavior);
    return leaf::Global_Lookup_Flag_And_Positive_Entry(owner,player->ID);
}
bool Connection_Is_Destination_WU(Connection_Candidate_WU* source,void* behavior) {
    auto* types=source->Types;
    // signature from call sites 0x1403efa20/0x1403efd07: RCX source,
    // RAX predicate; slot 7. RDX holds the vtable (scratch).
    using Get=void*(*)(void*);
    auto* predicate=(*reinterpret_cast<Get**>(source))[7](source);
    const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(gameobject::Planetary_Index(behavior)));
    // signature from call sites 0x1403efa37/0x1403efd1e: RCX types,
    // RAX pointer to pointer array; slot 8, RDX vtable scratch.
    auto** table=static_cast<void***>((*static_cast<Get**>(types))[8](types));
    // signature from call sites 0x1403efa4d/0x1403efd34: RCX predicate,
    // RDX selected type, R8D=0, R9B=1; AL result; slot 5.
    using Test=bool(*)(void*,void*,std::uint32_t,std::uint8_t);
    return (*static_cast<Test**>(predicate))[5](predicate,(*table)[index],0,1);
}
bool Connection_Output_Contains_WU(game_stl::Vector<void*>* output,void* object) {
    const auto size=output->size();
    for(std::uint32_t index=0;index<size;++index)if(output->First[index]==object)return true;
    return false;
}
}
namespace leaf {
bool Find_Perception_Connection_WU(void* self,void* player_input,void* candidates_input,std::uint32_t source_index,void* output_input,std::uint8_t simple) {
    auto* search=static_cast<Connection_Search_WU*>(self);
    auto* player=static_cast<Connection_Player_WU*>(player_input);
    auto* candidates=static_cast<game_stl::Vector<Connection_Candidate_WU*>*>(candidates_input);
    auto* output=static_cast<game_stl::Vector<void*>*>(output_input);
    if(!search->Initialized)Build_Object_Connection_Graph_UH(search);
    if(++search->Epoch==0){Reset_Parallel_Tracking_UA(search);search->Epoch=1;}
    engine::pathfinding::Galactic_Search_Workspace<Connection_Record_WU,Connection_Entry_WU,&Connection_Entry_WU::Priority>
        workspace(search->Records,search->Record_Count,search->Entries,search->Entry_Count,search->Heap,search->Heap_Count);
    auto [record,first_entry]=workspace.Acquire();
    auto* source=candidates->First[source_index];
    float distance=1.0e18f; // 0x140800804, verified single precision.
    std::uint32_t nearest=0;
    using Get=void*(*)(void*);
    for(std::uint32_t index=0;index<candidates->size();++index) {
        if(index==source_index)continue;
        auto* other=candidates->First[index];
        // PlanetAITargetLocationClass slot 6 is 0x1406021a0 (also used
        // by TacticalUnitAITargetLocationClass): RCX only, pointer return.
        // Both implementations are the same single-field getter.
        auto* a=static_cast<Connection_Object_WU*>((*reinterpret_cast<Get**>(source))[6](source));
        auto* b=static_cast<Connection_Object_WU*>((*reinterpret_cast<Get**>(other))[6](other));
        const float x=b->Position[0]-a->Position[0],y=b->Position[1]-a->Position[1],z=b->Position[2]-a->Position[2];
        const float candidate=(x*x+y*y)+z*z;
        if(distance>candidate){nearest=index;distance=candidate;}
    }
    auto* candidate=candidates->First[nearest];
    // Same PlanetAITargetLocationClass slot 6 / 0x1406021a0 getter.
    record->Object=(*reinterpret_cast<Get**>(candidate))[6](candidate);
    record->Previous=nullptr;
    foundation::IdentityNode* found;
    foundation::find_identity(&search->Objects,&found,reinterpret_cast<const std::uint64_t*>(&record->Object));
    if(found==search->Objects.sentinel)return false;
    record->Index=static_cast<std::uint32_t>(found->value);
    search->Epochs.First[record->Index]=search->Epoch;
    first_entry->Record=record;first_entry->Cost=0;first_entry->Priority=0;first_entry->Depth=1;
    workspace.Push(first_entry);
    while(auto* current=workspace.Pop()) {
        if(!current->Record)return false;
        auto* chain=current->Record;
        auto* behavior=Connection_Behavior_WU(chain->Object);
        if(Connection_Is_Destination_WU(source,behavior)) {
            do {
                auto* object=chain->Object;
                if(!Connection_Is_Friendly_WU(Connection_Behavior_WU(object),player)&&!Connection_Output_Contains_WU(output,object)) {
                    if(output->Last==output->End)Insert_Qword_SV(output,output->Last,&chain->Object);
                    else {*output->Last=object;++output->Last;}
                }
                chain=chain->Previous;
            }while(chain);
            return true;
        }
        const auto index=chain->Index;
        search->Closed.First[index>>5]|=std::uint32_t{1}<<(index&31);
        if(index>=search->Nodes.size())return false;
        auto* node=search->Nodes.First[index];if(!node)return false;
        auto remaining=static_cast<std::uint32_t>(node->Edges.size());
        for(std::uint64_t edge_index=0;remaining;--remaining,++edge_index) {
            const auto next_index=edge_index<node->Edges.size()?node->Edges.First[edge_index].Index:0xffffffff;
            const auto epoch=search->Epoch,previous_epoch=search->Epochs.First[next_index];
            if(previous_epoch==epoch&&(search->Closed.First[next_index>>5]&(std::uint32_t{1}<<(next_index&31))))continue;
            auto* next=next_index<search->Nodes.size()?search->Nodes.First[next_index]:nullptr;
            game_stl::Vector<void*> copy{};
            if(output->First!=output->Last) {
                const auto count=output->size();
                copy.First=static_cast<void**>(Allocate_Count_Qwords_IY(&copy,count));
                copy.End=copy.First+count;
                std::memmove(copy.First,output->First,count*8);copy.Last=copy.End;
            }
            auto* movement=edge_index<node->Edges.size()?node->Edges.First[edge_index].Movement:engine::modes::Galactic_Search_Fallback_Scale();
            // Perception_Distance_VY consumes and destroys the copied vector.
            const float cost=Perception_Distance_VY(search,&node->Object,&next->Object,movement,&copy,player,simple);
            const float total=cost+current->Cost;
            // COMISS/JAE skips ordered >= only; unordered is an improvement.
            if(previous_epoch==epoch&&total>=search->Costs.First[next_index])continue;
            auto [next_record,entry]=workspace.Acquire();
            next_record->Object=next->Object;next_record->Previous=current->Record;next_record->Index=next_index;
            auto* next_behavior=Connection_Behavior_WU(next->Object);
            float heuristic=0;
            if(!Connection_Is_Destination_WU(source,next_behavior)) {
                next_behavior=Connection_Behavior_WU(next->Object);
                auto* object=static_cast<Connection_Object_WU*>(next_record->Object);
                const float x=object->Position[0]-search->Goal->Position[0],y=object->Position[1]-search->Goal->Position[1],z=object->Position[2]-search->Goal->Position[2];
                heuristic=foundation::Square_Root((x*x+y*y)+z*z)/search->Speed;
                if(Connection_Is_Friendly_WU(next_behavior,player)||Connection_Output_Contains_WU(output,next->Object))
                    heuristic=static_cast<float>(static_cast<double>(heuristic)/2.0); // double at 0x140854f38.
            }
            entry->Record=next_record;entry->Cost=cost+current->Cost;entry->Priority=entry->Cost+heuristic;entry->Depth=current->Depth+1;
            workspace.Push(entry);
            search->Epochs.First[next_index]=search->Epoch;search->Costs.First[next_index]=total;
            search->Closed.First[next_index>>5]&=~(std::uint32_t{1}<<(next_index&31));
        }
    }
    return false;
}
REIMPL_REPLACE(0x1403ef6a0,leaf::Find_Perception_Connection_WU);
}
