#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/ui/battle_load.hpp"
#include "game/ai/planet_callbacks.hpp"
#include "game/ai/force_evaluator.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/weather.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/event_mutators.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/client_size.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U8=std::uint8_t;
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using String=game_stl::String;
template<class F> F Slot_ZP(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// Original names unknown; fields follow the accesses in their respective routines.
struct Gadget_ZP { U8 Pad[0x30]; U32 Type; };
static_assert(offsetof(Gadget_ZP,Type)==0x30);
struct Membership_ZP { Membership_ZP* Previous; Membership_ZP* Next; void* Owner; void* Object; };
static_assert(offsetof(Membership_ZP,Next)==8);
static_assert(offsetof(Membership_ZP,Object)==0x18);
struct Production_List_ZP { U8 Pad[8]; Membership_ZP Sentinel; };
static_assert(offsetof(Production_List_ZP,Sentinel)==8);
struct Production_ZP { U8 Pad0[0x10]; void* Release_Interface; U8 Pad18[0x68]; U8 Finished; };
static_assert(offsetof(Production_ZP,Release_Interface)==0x10);
static_assert(offsetof(Production_ZP,Finished)==0x80);
struct Evade_Ability_ZP {
    U8 Pad0[0x18]; String Name; U8 Pad38[4]; I32 Activation; U8 Pad40; U8 Flag;
    U8 Pad42[0x136]; float Chance;
};
static_assert(offsetof(Evade_Ability_ZP,Name)==0x18);
static_assert(offsetof(Evade_Ability_ZP,Activation)==0x3c);
static_assert(offsetof(Evade_Ability_ZP,Flag)==0x41);
static_assert(offsetof(Evade_Ability_ZP,Chance)==0x178);
struct Window_ZP { HWND Handle; U8 Pad8[8]; RECT Window; RECT Client; };
static_assert(offsetof(Window_ZP,Handle)==0);
static_assert(offsetof(Window_ZP,Window)==0x10);
static_assert(offsetof(Window_ZP,Client)==0x20);
struct Visible_Evaluator_ZP { U8 Pad0[0xb0]; U8 Identity[0x10]; U8 Flag; U8 Padc1[7]; U64 Object; U32 Value; };
static_assert(offsetof(Visible_Evaluator_ZP,Identity)==0xb0);
static_assert(offsetof(Visible_Evaluator_ZP,Flag)==0xc0);
static_assert(offsetof(Visible_Evaluator_ZP,Object)==0xc8);
static_assert(offsetof(Visible_Evaluator_ZP,Value)==0xd0);
struct Track_Node_ZP {
    Track_Node_ZP* Left; Track_Node_ZP* Parent; Track_Node_ZP* Right; U8 Color; U8 Nil;
    U8 Pad1a[6]; U32 Hash; U8 Pad24[4]; void* Descriptor;
};
static_assert(offsetof(Track_Node_ZP,Left)==0);
static_assert(offsetof(Track_Node_ZP,Parent)==8);
static_assert(offsetof(Track_Node_ZP,Right)==0x10);
static_assert(offsetof(Track_Node_ZP,Nil)==0x19);
static_assert(offsetof(Track_Node_ZP,Hash)==0x20);
static_assert(offsetof(Track_Node_ZP,Descriptor)==0x28);
I32 Normalize_Device_Error_ZP(I32 value) { return value==static_cast<I32>(0x8876017c)?value:static_cast<I32>(0x8200000c); }
void Enter_Display_Timer_ZP() {engine::graphics::Enter_Display_Timer();}
void Leave_Display_Timer_ZP() {engine::graphics::Leave_Display_Timer();}
void Position_Display_Window_ZP() {engine::graphics::Restore_Display_Window_Position();}
}
namespace leaf {
// Incoming RAX on the no-op paths is not a value; the only callee is void.
void Dispatch_List_Row_ZP(void*,void* gadget,void* columns,U32 id,U32 data,U8 select,U8 update,const char* image) {
    if(gadget && static_cast<Gadget_ZP*>(gadget)->Type==11) Add_List_Row_VH(gadget,columns,id,data,select,update,image);
}
REIMPL_REPLACE(0x1401c3ef0,leaf::Dispatch_List_Row_ZP);
void Update_Production_List_ZP(void* self) {
    auto* list=static_cast<Production_List_ZP*>(self);
    auto* node=list->Sentinel.Next;
    while(node!=&list->Sentinel) {
        auto* object=static_cast<Production_ZP*>(node->Object);
        Resume_Production_ZE(object);
        if(object->Finished) {
            object=static_cast<Production_ZP*>(node->Object);
            if(object) {
                node=node->Next;
                if(Detach_Intrusive_Membership_BP(self,object)) {
                    // signature from call site 140725c1e: RCX is the +0x10 interface; no other defined arguments.
                    Slot_ZP<void(*)(void*)>(&object->Release_Interface,1)(&object->Release_Interface);
                }
            }
        } else node=node->Next;
    }
}
REIMPL_REPLACE(0x140725bc0,leaf::Update_Production_List_ZP);
void Validate_Evade_Detection_ZP(void* self) {
    auto* ability=static_cast<Evade_Ability_ZP*>(self);
    Validate_Special_Ability_NT(self);
    if(ability->Chance<0.0f || ability->Chance>1.0f) {
        engine::abilities::Warn("Error: (%s) Evade_Detection_Chance is out of the allowable 0-1 range.",ability->Name.c_str());
        const float chance=ability->Chance;
        ability->Chance=0.0f>chance?0.0f:(1.0f<chance?1.0f:chance);
    }
    if(ability->Activation!=3) {
        // signature from call site 1406ff41c: RCX receiver, pointer returned in RAX; slot 2.
        const char* name=Slot_ZP<const char*(*)(void*)>(self,2)(self);
        engine::abilities::Warn("Error: The only activation style supported for %s is Galactic_Automatic.",name);
        ability->Activation=3; ability->Flag=0;
    }
}
REIMPL_REPLACE(0x1406ff390,leaf::Validate_Evade_Detection_ZP);
I32 Reset_Device_With_Timer_ZP() {
    if(!engine::graphics::frames::Before_Display_Change())return static_cast<I32>(0x8876086c);
    Enter_Display_Timer_ZP();
    I32 result=0;
    if(*engine::graphics::Device_Field<void*>()) {
        Set_Presentation_Parameters_KO(nullptr,nullptr);
        result=Reset_D3D_Device_ZG();
        if(result<0) { result=Normalize_Device_Error_ZP(result); Display_D3D_Error_NV(result,1); }
    }
    Leave_Display_Timer_ZP();
    return result;
}
REIMPL_REPLACE(0x140176610,leaf::Reset_Device_With_Timer_ZP);
I32 Toggle_Display_Mode_ZP() {
    if(!engine::graphics::frames::Before_Display_Change())return static_cast<I32>(0x8876086c);
    const auto* old=*engine::graphics::Display_Field<U8,0x0>()?*engine::graphics::Display_Field<const I32*,0x18>():*engine::graphics::Display_Field<const I32*,0x60>();
    const I32 width=old[0],height=old[1];
    Enter_Display_Timer_ZP();
    *engine::graphics::Display_Field<U8,0x95>()=1;
    const U8 mode=*engine::graphics::Windowed_Field<U8>()==0;
    *engine::graphics::Windowed_Field<U8>()=mode; *engine::graphics::Display_Field<U8,0x0>()=mode;
    engine::graphics::Switch_Window_Style_And_Menu();
    const auto* current=*engine::graphics::Display_Field<U8,0x0>()?*engine::graphics::Display_Field<const I32*,0x18>():*engine::graphics::Display_Field<const I32*,0x60>();
    I32 result;
    if(current[0]==width && current[1]==height) {
        Set_Presentation_Parameters_KO(nullptr,nullptr); result=Reset_D3D_Device_ZG();
    } else { Shutdown_Render_Device_PY(); result=Create_Render_Device_ZE(); }
    *engine::graphics::Display_Field<U8,0x95>()=0;
    if(result<0) {
        result=Normalize_Device_Error_ZP(result);
        if(!*engine::graphics::Windowed_Field<U8>()) {
            *engine::graphics::Windowed_Field<U8>()=1; *engine::graphics::Display_Field<U8,0x0>()=1;
            engine::graphics::Switch_Window_Style_And_Menu(); Position_Display_Window_ZP();
        }
        return Display_D3D_Error_NV(result,1);
    }
    if(*engine::graphics::Windowed_Field<U8>()) Position_Display_Window_ZP();
    Leave_Display_Timer_ZP(); return 0;
}
REIMPL_REPLACE(0x1401766e0,leaf::Toggle_Display_Mode_ZP);
I32 Update_Client_Size_ZP() {
    if(!engine::graphics::frames::Before_Display_Change())return 0;
    return engine::graphics::Update_Client_Size([]()->I32 {
        auto result=Reset_D3D_Device_ZG();
        if(result<0) {result=Normalize_Device_Error_ZP(result);Display_D3D_Error_NV(result,1);}
        return result;
    });
}
REIMPL_REPLACE(0x14017a220,leaf::Update_Client_Size_ZP);
U8 Save_Visible_Evaluator_ZP(void* self,void* output,U8 mode) {
    auto* evaluator=static_cast<Visible_Evaluator_ZP*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    U8 result=Save_Evaluator_Map_ZG(self,output,mode);
    result &= static_cast<U8>(writer->Begin_Chunk(0x20000));
    result &= static_cast<U8>(writer->Begin_Micro_Chunk(0)); result &= static_cast<U8>(writer->Write(&evaluator->Flag,1,nullptr)); result &= static_cast<U8>(writer->End_Micro_Chunk());
    result &= static_cast<U8>(writer->Begin_Micro_Chunk(1)); result &= static_cast<U8>(writer->Write(&evaluator->Object,8,nullptr)); result &= static_cast<U8>(writer->End_Micro_Chunk());
    result &= static_cast<U8>(writer->Begin_Micro_Chunk(2)); result &= static_cast<U8>(writer->Write(&evaluator->Value,4,nullptr)); result &= static_cast<U8>(writer->End_Micro_Chunk());
    void* identity=self?evaluator->Identity:nullptr;
    result &= static_cast<U8>(writer->Begin_Micro_Chunk(3)); result &= static_cast<U8>(writer->Write(&identity,8,nullptr)); result &= static_cast<U8>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result &= static_cast<U8>(writer->End_Chunk()); return result;
}
REIMPL_REPLACE(0x140661c70,leaf::Save_Visible_Evaluator_ZP);
}
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>
namespace {
struct Callback_ZP { void* Code; U32 Adjustment; U32 Padding; };
static_assert(offsetof(Callback_ZP,Code)==0);
static_assert(offsetof(Callback_ZP,Adjustment)==8);
static_assert(sizeof(Callback_ZP)==16);
// VisiblePerceptualEvaluatorClass<PlanetForcePerceptualEvaluatorClass>, RTTI at 1408c1520/1570.
struct Force_Evaluator_ZP {
    void* Primary; U8 Pad8[0x10]; void* Secondary; U8 Pad20[0x68]; Callback_ZP Callback;
    U64 Kind; Track_Node_ZP* Head; U64 Size;
};
static_assert(offsetof(Force_Evaluator_ZP,Primary)==0);
static_assert(offsetof(Force_Evaluator_ZP,Secondary)==0x18);
static_assert(offsetof(Force_Evaluator_ZP,Callback)==0x88);
static_assert(offsetof(Force_Evaluator_ZP,Kind)==0x98);
static_assert(offsetof(Force_Evaluator_ZP,Head)==0xa0);
static_assert(offsetof(Force_Evaluator_ZP,Size)==0xa8);
static_assert(sizeof(Force_Evaluator_ZP)==0xb0);
struct Lua_Parameters_ZP { U8 Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Lua_Parameters_ZP,First)==0x10);
static_assert(offsetof(Lua_Parameters_ZP,Last)==0x18);
struct Story_Wrapper_ZP { U8 Pad[0x38]; void* Event; };
static_assert(offsetof(Story_Wrapper_ZP,Event)==0x38);
struct Type_Tag_ZP { void* Type; Type_Tag_ZP* Parent; };
static_assert(offsetof(Type_Tag_ZP,Parent)==8);
struct Lua_Number_ZP { U8 Pad[0x10]; double Value; };
static_assert(offsetof(Lua_Number_ZP,Value)==0x10);
struct Tooltip_ZP { U8 Pad[0x560]; U8 Widgets[0x18]; };
static_assert(offsetof(Tooltip_ZP,Widgets)==0x560);
struct Description_Type_ZP { U8 Pad[0x1860]; String Description; U8 Pad1880[0xb8]; U8 Good[0x18]; U8 Bad[0x18]; };
static_assert(offsetof(Description_Type_ZP,Description)==0x1860);
static_assert(offsetof(Description_Type_ZP,Good)==0x1938);
static_assert(offsetof(Description_Type_ZP,Bad)==0x1950);
struct Description_Object_ZP { U8 Pad[0x2b0]; Description_Object_ZP* Parent; U8 Pad2b8[0x90]; std::int8_t Kind; };
static_assert(offsetof(Description_Object_ZP,Parent)==0x2b0);
static_assert(offsetof(Description_Object_ZP,Kind)==0x348);
struct Task_Map_Node_ZP { Task_Map_Node_ZP* Next; Task_Map_Node_ZP* Previous; void* Key; U8 Pad18[0x18]; void* Task; };
static_assert(offsetof(Task_Map_Node_ZP,Previous)==8);
static_assert(offsetof(Task_Map_Node_ZP,Key)==0x10);
static_assert(offsetof(Task_Map_Node_ZP,Task)==0x30);
struct Task_Bucket_ZP { Task_Map_Node_ZP* First; Task_Map_Node_ZP* Last; };
struct Task_Hash_ZP { U8 Pad[8]; Task_Map_Node_ZP* Head; U8 Pad10[8]; Task_Bucket_ZP* Buckets; U8 Pad20[0x10]; U64 Mask; };
static_assert(offsetof(Task_Hash_ZP,Head)==8);
static_assert(offsetof(Task_Hash_ZP,Buckets)==0x18);
static_assert(offsetof(Task_Hash_ZP,Mask)==0x30);
struct Task_Group_ZP { U8 Pad[0x40]; Task_Hash_ZP* Map; };
static_assert(offsetof(Task_Group_ZP,Map)==0x40);
struct Task_Link38_ZP { U8 Pad[0x38]; Task_Group_ZP* Group; };
struct Task_Link50_ZP { U8 Pad[0x50]; Task_Link38_ZP* Link; };
struct Task_Link28_ZP { U8 Pad[0x28]; Task_Link50_ZP* Link; };
struct Task_Link90_ZP { U8 Pad[0x90]; Task_Link28_ZP* Link; };
static_assert(offsetof(Task_Link38_ZP,Group)==0x38);
static_assert(offsetof(Task_Link50_ZP,Link)==0x50);
static_assert(offsetof(Task_Link28_ZP,Link)==0x28);
static_assert(offsetof(Task_Link90_ZP,Link)==0x90);
struct Task_Force_ZP {
    U8 Pad0[0x20]; Task_Link90_ZP* Owner; U8 Pad28[0x30]; game_stl::Vector<void*> Types;
    game_stl::Vector<U32> Values; U8 Pad88[0x30]; game_stl::Vector<U32> Flags;
    U8 Padd0[0x38]; game_stl::Vector<void*> Objects; game_stl::Vector<U32> Indices;
    U8 Pad138[0x30]; game_stl::Vector<U32> ExtraIndices; game_stl::Vector<U64> ExtraObjects;
};
static_assert(offsetof(Task_Force_ZP,Owner)==0x20);
static_assert(offsetof(Task_Force_ZP,Types)==0x58);
static_assert(offsetof(Task_Force_ZP,Values)==0x70);
static_assert(offsetof(Task_Force_ZP,Flags)==0xb8);
static_assert(offsetof(Task_Force_ZP,Objects)==0x108);
static_assert(offsetof(Task_Force_ZP,Indices)==0x120);
static_assert(offsetof(Task_Force_ZP,ExtraIndices)==0x168);
static_assert(offsetof(Task_Force_ZP,ExtraObjects)==0x180);
struct Signal_Object_ZP { U8 Pad[0x38]; U8 Signal; };
static_assert(offsetof(Signal_Object_ZP,Signal)==0x38);
template<class T> void Append_Task_Value_ZP(game_stl::Vector<T>* vector,T value) {
    if(vector->Last!=vector->End) { *vector->Last=value; ++vector->Last; }
    else if constexpr(sizeof(T)==4) leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,reinterpret_cast<const U32*>(&value));
    else leaf::Insert_Qword_Vector_TB(vector,vector->Last,reinterpret_cast<const U64*>(&value));
}
Task_Map_Node_ZP* Find_Task_Node_ZP(Task_Hash_ZP* map,void* object) {
    const U64 bucket=leaf::Get_Obfuscated_Id_SC(map,object)&map->Mask;
    auto* node=map->Buckets[bucket].Last;
    if(node==map->Head) return map->Head;
    auto* first=map->Buckets[bucket].First;
    while(leaf::Compare_Record_Order_RY(map,object,node->Key)) {
        if(node==first) return map->Head;
        node=node->Previous;
    }
    return leaf::Compare_Record_Order_RY(map,node->Key,object)?map->Head:node;
}
}
namespace leaf {
void Register_Planet_Force_Evaluators_ZP(void* self) {
    engine::ai::Initialize_Game_Object_Evaluator(self);
    engine::ai::Resolve_Capital_Category();
    struct Registration { std::uintptr_t Code,Key; U32 Mask,Kind; bool Visible; };
    // All image targets checked against next-instruction RIP displacements in 1406dcb70.
    const Registration registrations[]={
        {0x1406d9560,0x140a43cd4,0x80,15,false},{0x1406d95d0,0x140a43d08,0x80,15,false},
        {0x1406d95a0,0x140a43ce4,0x80,15,false},{0x1406d95c0,0x140a43cf4,0x80,15,false},
        {0x1406d9570,0x140a43cec,0x80,15,false},{0x1406db240,0x140a43cdc,0,30,true},
        {0x1406dbce0,0x140a43cd8,0x20,15,false},{0x1406dbd50,0x140a43d0c,0x20,15,false},
        {0x1406dbd20,0x140a43ce8,0x20,15,false},{0x1406dbd40,0x140a43cf8,0x20,15,false},
        {0x1406dbcf0,0x140a43cf0,0x20,15,false},{0x1406db250,0x140a43ce0,0,30,true},
        {0x1406dabc0,0x140a43d04,0x40,15,false},{0x1406daf20,0x140a43d58,0x40,15,false},
        {0x1406d9f80,0x140a43cfc,0x10,7,false},{0x1406d9930,0x140a43d00,0x80,7,false},
        {0x1406d9180,0x140a43db4,0x80,13,false},{0x1406da230,0x140a43dbc,0x10,13,false},
        {0x1406da7d0,0x140a43dc0,0x80,13,false},{0x1406d9f60,0x140a43ddc,0,11,true},
        {0x1406d9f70,0x140a43de0,0,11,true},{0x1406d9470,0x140a43e6c,4,0,false},
        {0x1406dc1c0,0x140a43e70,2,0,false}
    };
    for(const auto& registration:registrations) {
        void* value=engine::ai::New_Planet_Callback_Evaluator(registration.Visible?1u:0u,registration.Code,static_cast<std::int32_t>(registration.Kind),self,registration.Mask,true);
        Insert_Evaluator_Record_QR(self,*reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(registration.Key)),value);
    }
}
REIMPL_REPLACE(0x1406dcb70,leaf::Register_Planet_Force_Evaluators_ZP);
std::uintptr_t Set_Event_Parameter_ZP(void* self,void* script,void* arguments) {
    return engine::story::Set_Event_Parameter(self,script,arguments);
}

REIMPL_REPLACE(0x14073eaa0,leaf::Set_Event_Parameter_ZP);
void Build_Object_Description_ZP(void* self,void* type,void* target) {
    auto* tooltip=static_cast<Tooltip_ZP*>(self); auto* data=static_cast<Description_Type_ZP*>(type);
    String description; game_stl::Construct_Empty(&description);
    String copied; Copy_String_Construct(&copied,&data->Description);
    Assign_String_TA(&description,copied.c_str(),copied.Size); game_stl::Tidy(&copied);
    if(description.Size) {
        game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),description.c_str(),&text);
        Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e7)),&text,tooltip->Widgets,nullptr,1,0,0,0,0);
        game_stl::Tidy(&text);
    }
    struct Matchup_Vector_ZP { U8 Pad[0x10]; I32 Count; };
    static_assert(offsetof(Matchup_Vector_ZP,Count)==0x10);
    if(reinterpret_cast<Matchup_Vector_ZP*>(data->Good)->Count>0 || reinterpret_cast<Matchup_Vector_ZP*>(data->Bad)->Count>0) Build_Matchup_Tooltip_ZE(self,data->Good,data->Bad);
    if(target && *engine::config::Game_Constants_Field<U8,0x1488>()) {
        auto* object=static_cast<Description_Object_ZP*>(target);
        if(object->Parent && object->Parent->Kind!=-1) object=object->Parent;
        float color[4]; engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,0x40,0xff,0x40,0xff);
        game_stl::WString owner;
        Construct_Wide_From_UTF8_BP(&owner,static_cast<const std::string*>(Describe_AI_Object_Owner_UO(object)));
        Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e7)),&owner,tooltip->Widgets,color,1,0,0,0,0);
        game_stl::WString movement;
        auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&movement,static_cast<const std::string*>(Describe_Movement_Destination_UD(object))));
        if(&owner!=result) {
            game_stl::Tidy(&owner); std::memcpy(&owner,result,32);
            result->Size=0; result->Capacity=7; result->Buffer[0]=0;
        }
        game_stl::Tidy(&movement);
        Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e7)),&owner,tooltip->Widgets,color,1,0,0,0,0);
        game_stl::Tidy(&owner);

    }
    game_stl::Tidy(&description);
}
REIMPL_REPLACE(0x1402ec250,leaf::Build_Object_Description_ZP);
void Attach_Object_To_Task_Force_ZP(void* self,void* object) {
    auto* task=static_cast<Task_Force_ZP*>(self);
    auto* group=task->Owner->Link->Link->Link->Group;
    auto* node=Find_Task_Node_ZP(group->Map,object);
    if(node==group->Map->Head) {
        Add_To_Group_ZQ(group,object); node=Find_Task_Node_ZP(group->Map,object);
        if(node==group->Map->Head) return;
    }
    node->Task=self;
    U32 value=0xffffffff,flags=0xffffffff;
    void* signal=object?&static_cast<Signal_Object_ZP*>(object)->Signal:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,self,0x1a);
    signal=object?&static_cast<Signal_Object_ZP*>(object)->Signal:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,self,0x10);
    for(I32 i=0;i<static_cast<I32>((reinterpret_cast<std::intptr_t>(task->Objects.Last)-reinterpret_cast<std::intptr_t>(task->Objects.First))>>3);++i) {
        void** types=task->Types.First;
        if(GameObject_Get_Effective_Type_OV(object)==types[i]) { value=task->Values.First[i]; flags=task->Flags.First[i]; }
        if(!task->Objects.First[i]) {
            types=task->Types.First;
            if(GameObject_Get_Effective_Type_OV(object)==types[i]) {
                task->Indices.First[i]=0xffffffff; task->Objects.First[i]=object; return;
            }
        }
    }
    Append_Task_Value_ZP(&task->Objects,object);
    Append_Task_Value_ZP(&task->Values,value);
    Append_Task_Value_ZP(&task->Types,GameObject_Get_Effective_Type_OV(object));
    Append_Task_Value_ZP(&task->Flags,flags);
    if((reinterpret_cast<std::uintptr_t>(task->Indices.Last)-reinterpret_cast<std::uintptr_t>(task->Indices.First))&~std::uintptr_t{3}) Append_Task_Value_ZP(&task->Indices,U32{0xffffffff});
    if((reinterpret_cast<std::uintptr_t>(task->ExtraIndices.Last)-reinterpret_cast<std::uintptr_t>(task->ExtraIndices.First))&~std::uintptr_t{3}) Append_Task_Value_ZP(&task->ExtraIndices,U32{0xffffffff});
    if((reinterpret_cast<std::uintptr_t>(task->ExtraObjects.Last)-reinterpret_cast<std::uintptr_t>(task->ExtraObjects.First))&~std::uintptr_t{7}) Append_Task_Value_ZP(&task->ExtraObjects,U64{0});
}
REIMPL_REPLACE(0x1406bf3d0,leaf::Attach_Object_To_Task_Force_ZP);
}
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/core/debug.hpp"
namespace {
struct Battle_Load_Record_ZP { U32 Kind; U8 Pad4[4]; void* Object; U32 Value; U8 Pad14[4]; String Map; };
static_assert(offsetof(Battle_Load_Record_ZP,Kind)==0);
static_assert(offsetof(Battle_Load_Record_ZP,Object)==8);
static_assert(offsetof(Battle_Load_Record_ZP,Value)==0x10);
static_assert(offsetof(Battle_Load_Record_ZP,Map)==0x18);
struct Mode_Manager_ZP { U8 Pad[0xa0]; U8 Events[8]; };
static_assert(offsetof(Mode_Manager_ZP,Events)==0xa0);
// Reference slots 1 and 0: signature from call sites 14008d975/98a and 14008dc65/7a, RCX only.
void Set_Battle_Load_Object_ZP(void* object) {
    engine::ui::Assign_Battle_Load_Object(object);
}
void Finish_Battle_Load_Activation_ZP() {
    leaf::Show_Battle_Load_Dialog_ZD();
    String button;
    button.Pointer=static_cast<char*>(game_stl::Game_New(32));button.Size=16;button.Capacity=31;
    // The literal occupies 16 bytes including NUL; original writes an additional NUL at +16.
    std::memcpy(button.Pointer,"IDC_BEGIN_BUTTON",16);button.Pointer[16]=0;
    leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Dialog),reinterpret_cast<const std::string*>(&button),0);
    game_stl::Tidy(&button);
    *engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Ready)=1;
    if(!*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map) && !engine::saves::Metadata().AutoSave)
        reimpl::original<I32(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
    *audio::Primary_Sound_Manager_Field<float,0x98>()=0.0f;
}
struct Weather_Entry_ZP { float Intensity; U8 Pad4[8]; U32 Weather; };
static_assert(offsetof(Weather_Entry_ZP,Intensity)==0);
static_assert(offsetof(Weather_Entry_ZP,Weather)==0xc);
struct Weather_Definition_ZP { String Name; String Model; U8 Pad40[8]; void** First; void** Last; };
static_assert(offsetof(Weather_Definition_ZP,Name)==0);
static_assert(offsetof(Weather_Definition_ZP,Model)==0x20);
static_assert(offsetof(Weather_Definition_ZP,First)==0x48);
static_assert(offsetof(Weather_Definition_ZP,Last)==0x50);
struct Weather_Model_ZP { U8 Pad[0x2ec]; U8 Visible; U8 Active; };
static_assert(offsetof(Weather_Model_ZP,Visible)==0x2ec);
static_assert(offsetof(Weather_Model_ZP,Active)==0x2ed);
struct Weather_Source_ZP { U8 Pad[0xa0]; I32 Index; };
static_assert(offsetof(Weather_Source_ZP,Index)==0xa0);
 #pragma pack(push,4)
struct Weather_State_ZP {
    I32 Index; U8 Pad4[0x41c]; Weather_Definition_ZP* Definition; Weather_Entry_ZP* Current;
    Weather_Entry_ZP* Next; I32 EntryIndex; U32 Weather; Weather_Model_ZP* Model;
    float Intensity; U64 IntensityBase; U8 Dirty; U8 Pad455[3]; U32 Value;
    U8 Pad45c[0x24]; Weather_Source_ZP* Source;
};
#pragma pack(pop)
static_assert(offsetof(Weather_State_ZP,Index)==0);
static_assert(offsetof(Weather_State_ZP,Definition)==0x420);
static_assert(offsetof(Weather_State_ZP,Current)==0x428);
static_assert(offsetof(Weather_State_ZP,Next)==0x430);
static_assert(offsetof(Weather_State_ZP,EntryIndex)==0x438);
static_assert(offsetof(Weather_State_ZP,Weather)==0x43c);
static_assert(offsetof(Weather_State_ZP,Model)==0x440);
static_assert(offsetof(Weather_State_ZP,Intensity)==0x448);
static_assert(offsetof(Weather_State_ZP,IntensityBase)==0x44c);
static_assert(offsetof(Weather_State_ZP,Dirty)==0x454);
static_assert(offsetof(Weather_State_ZP,Value)==0x458);
static_assert(offsetof(Weather_State_ZP,Source)==0x480);
struct Game_Mode_ZP { U8 Pad[8]; U32 Player; U8 Padc[0xc]; void* Mode; };
static_assert(offsetof(Game_Mode_ZP,Player)==8);
static_assert(offsetof(Game_Mode_ZP,Mode)==0x18);
U32 Weather_Player_ZP() { auto* mode=*engine::modes::Manager_Field<Game_Mode_ZP*,0x38>(); return mode?mode->Player:0; }
void Refresh_Weather_Model_ZP(Weather_State_ZP* state) {
    // signature from call sites 140468bf2/e33: source slot 15, RCX only, RAX scene.
    if(state->Model) {
        state->Model->Visible=0; state->Model->Active=0;
        void* scene=Slot_ZP<void*(*)(void*)>(state->Source,15)(state->Source);
        // signature from call sites 140468c02/e43: scene slot 22, RCX scene, RDX model.
        Slot_ZP<void(*)(void*,void*)>(scene,22)(scene,state->Model);
        if(state->Model) {
            // signature from call sites 140468c18/e59: model slot 1, RCX only.
            Slot_ZP<void(*)(void*)>(state->Model,1)(state->Model);state->Model=nullptr;
        }
    }
    auto* definition=state->Definition;
    if(!definition) return;
    if(definition->Model.Size) {
        void* model=leaf::Find_Load_Model_YI(*engine::graphics::Asset_Manager_Field<void*>(),definition->Model.c_str());
        Type_Tag_ZP* tag=nullptr;
        // signature from call sites 140468c60/ea2: model slot 4, RCX only, RAX type chain.
        if(model) tag=Slot_ZP<Type_Tag_ZP*(*)(void*)>(model,4)(model);
        while(tag && tag!=engine::graphics::Emitter_Type<Type_Tag_ZP>()) tag=tag->Parent;
        if(!tag) model=nullptr;
        if(state->Model!=model) {
            // signature from call sites 140468c95/ed6 and 140468caa/eeb: reference slots 1/0, RCX only.
            if(state->Model) Slot_ZP<void(*)(void*)>(state->Model,1)(state->Model);
            state->Model=static_cast<Weather_Model_ZP*>(model);
            if(model) Slot_ZP<void(*)(void*)>(model,0)(model);
        }
    }
    leaf::Apply_Weather_Values_ZF(state);
    if(state->Model) {
        // signature from call sites 140468cc7/f09: source slot 15, RCX only.
        void* scene=Slot_ZP<void*(*)(void*)>(state->Source,15)(state->Source);
        // signature from call sites 140468cd7/f19: scene slot 21, RCX scene, RDX model.
        Slot_ZP<void(*)(void*,void*)>(scene,21)(scene,state->Model);
    }
}
}
namespace leaf {
void Activate_Battle_Load_ZP(U32 mode,I32 kind,void* object,U32 value,const char* map,U64 context,const char* originalMap) {
    if(kind==2 && engine::development::Background() && engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1"){
        std::fprintf(stderr,"Fork space tactical begin consumed: native_battle_load=1 kind=2 object_present=%u\n",unsigned(object!=nullptr));std::fflush(stderr);
    }

    reimpl::original<void(*)(void*)>(0x140409130)(foundation::Type_Directory_Field<void,0x0>());
    reimpl::original<void(*)()>(0x1400d3dc0)();
    Set_Battle_Load_Object_ZP(object);
    *engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)=map!=nullptr;*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Script_Override)=0;
    *engine::ui::Battle_Load_Field<I32>(engine::ui::Battle_Load().Kind)=kind;*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Value)=value;
    Assign_String_TA(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Map),map?map:"",map?std::strlen(map):0);
    *engine::ui::Battle_Load_Field<U64>(engine::ui::Battle_Load().Context)=context;*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().State)=0;
    *engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Mode)=mode;
    Assign_String_TA(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Original_Map),originalMap?originalMap:"",originalMap?std::strlen(originalMap):0);
    Debug_Printf("BattleLoadDialogClass::Activate -- OriginalMapName = %s\012",engine::ui::Battle_Load_Field<String>(engine::ui::Battle_Load().Original_Map)->c_str());
    String replacement;game_stl::Construct_Empty(&replacement);
    I32 event=2;
    if(kind==1 || kind==2) {
        event=kind==1?0:1;
        auto* manager=*engine::modes::Manager_Field<Mode_Manager_ZP*,0x38>();
        reimpl::original<U64(*)(void*,void*,void*)>(0x14032a310)(manager->Events,object,&event);
        auto* source=engine::tutorial::Field<String>(kind==1?0x100:0xe0);
        Assign_String_TA(&replacement,source->c_str(),source->Size);
        if(replacement.Size) { Assign_String_TA(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Map),replacement.c_str(),replacement.Size);*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Script_Override)=1; }
    }
    Finish_Battle_Load_Activation_ZP();
    game_stl::Tidy(&replacement);
}
REIMPL_REPLACE(0x14008d930,leaf::Activate_Battle_Load_ZP);
void Activate_Battle_Load_Record_ZP(void* input) {
    auto* record=static_cast<Battle_Load_Record_ZP*>(input);
    Set_Battle_Load_Object_ZP(record->Object);
    *engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Kind)=record->Kind;*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Value)=record->Value;
    *engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Script_Override)=1;*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Has_Map)=0;
    U8 flag=1;
    if(&record->Map!=engine::ui::Battle_Load_Field<String>(engine::ui::Battle_Load().Map)) {
        Assign_String_TA(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Map),record->Map.c_str(),record->Map.Size);
        flag=*engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Script_Override);
    }
    *engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().Mode)=0;
    *engine::ui::Battle_Load_Field<U8>(engine::ui::Battle_Load().Script_Override)=engine::ui::Battle_Load_Field<String>(engine::ui::Battle_Load().Map)->Size?flag:0;
    *engine::ui::Battle_Load_Field<U64>(engine::ui::Battle_Load().Context)=0;*engine::ui::Battle_Load_Field<U32>(engine::ui::Battle_Load().State)=0;
    Finish_Battle_Load_Activation_ZP();
}
REIMPL_REPLACE(0x14008dc40,leaf::Activate_Battle_Load_Record_ZP);
U32 Refresh_Weather_ZP(void* self,U8 force) {
    auto* state=static_cast<Weather_State_ZP*>(self);
    if(!state->Source) {
        state->Index=-1;state->Definition=nullptr;state->Next=nullptr;state->Intensity=0;state->Dirty=0;state->EntryIndex=-1;
        if(state->Model) {
            // signature from call site 140468aa8: RCX model, incoming DL force survives unchanged.
            Slot_ZP<void(*)(void*,U8)>(state->Model,1)(state->Model,force); state->Model=nullptr;
        }
        state->Weather=0;state->Value=0;state->Source=nullptr;
        Store_Pair_With_Global_Base(&state->IntensityBase,0);return 0;
    }
    String name;
    reimpl::original<void*(*)(void*,void*,I32)>(0x140273440)(state->Source,&name,-1);
    U32 result=0;
    if(!force && state->Definition && state->Index==state->Source->Index &&
       state->Definition->Name.Size==name.Size && std::memcmp(state->Definition->Name.c_str(),name.c_str(),name.Size)==0) result=1;
    else {
        auto* previous=state->Definition;
        state->Definition=reinterpret_cast<Weather_Definition_ZP*>(engine::graphics::Find_Weather(engine::graphics::Weather_Scenarios(),name.c_str()));
        if(!state->Definition) {
            state->Dirty=0;state->Weather=0;
            if(previous) Start_Weather_Audio_YO(static_cast<void*>(&audio::Weather_Audio()),0,1.0f,Weather_Player_ZP());
            state->EntryIndex=-1;Refresh_Weather_Model_ZP(state);
        } else {
            I32 count=static_cast<I32>((reinterpret_cast<std::intptr_t>(state->Definition->Last)-reinterpret_cast<std::intptr_t>(state->Definition->First))>>3);
            if(count) {
                state->Index=state->Source->Index;state->EntryIndex=-1;
                count=static_cast<I32>((reinterpret_cast<std::intptr_t>(state->Definition->Last)-reinterpret_cast<std::intptr_t>(state->Definition->First))>>3);
                if(!count) state->Definition=nullptr;
                else {
                    const I32 entry=count<0?count:0;state->EntryIndex=entry;
                    auto* current=reinterpret_cast<Weather_Entry_ZP*>(Get_Qword_At_Or_Zero(state->Definition,entry));
                    const U32 previousWeather=state->Weather;
                    state->Current=current;state->Next=current;const U32 weather=current->Weather;
                    state->Weather=weather;state->Intensity=current->Intensity;state->Dirty=0;
                    Start_Weather_Audio_YO(static_cast<void*>(&audio::Weather_Audio()),weather,state->Intensity,Weather_Player_ZP());
                    bool valid=true;
                    if(count>1) {
                        const I32 next=static_cast<I32>(static_cast<U32>(state->EntryIndex)+1);
                        state->Next=reinterpret_cast<Weather_Entry_ZP*>(Get_Qword_At_Or_Zero(state->Definition,next<count?next:0));
                        if(!state->Next) {state->Definition=nullptr;valid=false;}
                    }
                    if(valid) {
                        Apply_Weather_Values_ZF(state);
                        if(previousWeather!=weather) Mark_Linked_Object_Interfaces_Dirty_OD((*engine::modes::Manager_Field<Game_Mode_ZP*,0x38>())->Mode);
                        result=1;Refresh_Weather_Model_ZP(state);
                    }
                }
            }
        }
    }
    game_stl::Tidy(&name);return result;
}
REIMPL_REPLACE(0x140468a50,leaf::Refresh_Weather_ZP);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include <cwchar>
namespace {
struct Income_Key_ZP { U32 Id; U8 Pad4[4]; U64 Object; U64 Key; U32 Value; U8 Pad1c[4]; };
static_assert(sizeof(Income_Key_ZP)==0x20);
struct Income_Node_ZP {
    Income_Node_ZP* Next; Income_Node_ZP* Previous; float Income; U32 Unused; U32 Name;
    U8 Pad1c[4]; Income_Key_ZP Record;
};
static_assert(offsetof(Income_Node_ZP,Next)==0);
static_assert(offsetof(Income_Node_ZP,Previous)==8);
static_assert(offsetof(Income_Node_ZP,Income)==0x10);
static_assert(offsetof(Income_Node_ZP,Unused)==0x14);
static_assert(offsetof(Income_Node_ZP,Name)==0x18);
static_assert(offsetof(Income_Node_ZP,Record)==0x20);
static_assert(sizeof(Income_Node_ZP)==0x40);
struct Income_Type_ZP {
    U8 Pad0[0x200]; I32 Smuggler; U8 Pad204[8]; float SmugglerIncome;
    U8 Pad210[0x58]; Income_Node_ZP* IncomeHead; U8 Pad270[0x34]; float Piracy;
    U8 Pad2a8[0x4c]; I32 Corruption;
};
static_assert(offsetof(Income_Type_ZP,Smuggler)==0x200);
static_assert(offsetof(Income_Type_ZP,SmugglerIncome)==0x20c);
static_assert(offsetof(Income_Type_ZP,IncomeHead)==0x268);
static_assert(offsetof(Income_Type_ZP,Piracy)==0x2a4);
static_assert(offsetof(Income_Type_ZP,Corruption)==0x2f4);
struct Income_Object_ZP { U8 Pad0[0x58]; I32 Owner; U8 Pad5c[0x5c]; Income_Type_ZP* Type; };
static_assert(offsetof(Income_Object_ZP,Owner)==0x58);
static_assert(offsetof(Income_Object_ZP,Type)==0xb8);
struct Income_Player_ZP { U8 Pad0[0x10b]; U8 Faction; };
static_assert(offsetof(Income_Player_ZP,Faction)==0x10b);
struct Income_Player_Record_ZP { U8 Pad[0x68]; Income_Player_ZP* Player; };
static_assert(offsetof(Income_Player_Record_ZP,Player)==0x68);
struct Income_Dynamic_Vector_ZP { void* Vtable; void** Data; I32 Count; U32 Capacity; };
static_assert(offsetof(Income_Dynamic_Vector_ZP,Data)==8);
static_assert(offsetof(Income_Dynamic_Vector_ZP,Count)==0x10);
static_assert(offsetof(Income_Dynamic_Vector_ZP,Capacity)==0x14);
struct Income_Tooltip_ZP { U8 Pad0[0x560]; Income_Dynamic_Vector_ZP Widgets; U8 Pad578[0x38]; float Column; };
static_assert(offsetof(Income_Tooltip_ZP,Widgets)==0x560);
static_assert(offsetof(Income_Tooltip_ZP,Column)==0x5b0);
I32 Truncate_Float_ZP(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
void* Income_Widget_ZP(I32 index) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index)); }
void Localize_Income_ZP(game_stl::WString* text,const char* key) {
    auto* source=static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),key));
    if(text!=source) leaf::Assign_Wide_Text_TC(text,source->c_str(),source->Size);
}
void Assign_Income_Buffer_ZP(game_stl::WString* text,const wchar_t* buffer) { leaf::Assign_Wide_Text_TC(text,buffer,std::wcslen(buffer)); }
void* Income_Line_ZP(Income_Tooltip_ZP* tooltip,game_stl::WString* text,const float* color,U8 trailing,I32 x,I32 tag=0,U8 adjust=0,U32 width=0,I32 widget=0x1e4) {
    return leaf::Create_Wrapped_Text_YY(tooltip,Income_Widget_ZP(widget),text,&tooltip->Widgets,color,trailing,x,tag,adjust,width);
}
void Set_Income_Line_Flags_ZP(void* line) {
    // signature from call sites 1402f3036/32d7/358f/372d: RCX line, EDX zero; slot 52.
    Slot_ZP<void(*)(void*,U32)>(line,52)(line,0);
    // signature from call sites 1402f3045/32e6/359e/373c: RCX line, DL one; slot 54.
    Slot_ZP<void(*)(void*,U8)>(line,54)(line,1);
}
void Add_Income_Separator_ZP(Income_Tooltip_ZP* tooltip,game_stl::WString* text) {
    auto* dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(Income_Widget_ZP(0x1e5)));
    I32 position=Truncate_Float_ZP(*dimensions/2.0f);
    void* image=leaf::Clone_Component_YP(Income_Widget_ZP(0x1ea),0,nullptr,nullptr);
    // signature from call sites 1402f2c05/2de0: RCX image, RDX filename, R8D zero. R9 is vtable scratch.
    Slot_ZP<void(*)(void*,const char*,U32)>(image,20)(image,"e_topbar2.tga",0);
    // signature from call sites 1402f2c1a/2df5: RCX image, XMM1 opacity. RDX is vtable scratch (rule 6).
    Slot_ZP<void(*)(void*,float)>(image,8)(image,1.0f);
    dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(Income_Widget_ZP(0x1e5)));
    position=static_cast<I32>(static_cast<U32>(position)-static_cast<U32>(Truncate_Float_ZP(*dimensions)));
    leaf::Set_Pointer_Slot_RX(image,reinterpret_cast<void*>(static_cast<std::intptr_t>(position)),1);
    leaf::Set_Pointer_Slot_RX(image,nullptr,3);
    auto& vector=tooltip->Widgets;
    const I32 capacity=static_cast<I32>(vector.Capacity<<1)>>1;
    if(vector.Count>=capacity) {
        const I32 growth=capacity/10<10?10:capacity/10;
        leaf::Resize_Pointer_Vector_BV(&vector,static_cast<U32>(capacity)+static_cast<U32>(growth),0,1);
    }
    vector.Data[vector.Count]=image;++vector.Count;
    const I32 x=*engine::config::Game_Constants_Field<I32,0x139c>();
    dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(Income_Widget_ZP(0x1e6)));
    const U32 width=static_cast<U32>(Truncate_Float_ZP(*dimensions))+8u;
    Income_Line_ZP(tooltip,text,nullptr,1,x,0,1,width,0x1e6);
}
}
namespace leaf {
U8 Build_Income_Tooltip_ZP(void* self,void* target) {
    auto* object=static_cast<Income_Object_ZP*>(target);
    auto* tooltip=static_cast<Income_Tooltip_ZP*>(self);
    if(!object || !object->Type) return 1;
    auto* type=object->Type;
    // signature from call site 1402f2b22: RCX object, EDX three, RAX production component; slot 2.
    void* component=Slot_ZP<void*(*)(void*,U32)>(object,2)(object,3);
    game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    float color[4];
    Assign_Wide_Text_TC(&text,L"",0);
    Localize_Income_ZP(&text,"TEXT_TOOLTIP_CREDITS_CURRENT");
    wchar_t buffer[0x218];
    if(reimpl::original<bool(*)(void*,U32)>(0x14050b2d0)(object,0xffffffff)) {
        if(static_cast<U8>(Remove_Expired_Records_NB(type))==1) Add_Income_Separator_ZP(tooltip,&text);
        else {
            auto* head=static_cast<Income_Node_ZP*>(game_stl::Game_New(0x40));head->Next=head;head->Previous=head;
            U64 count=0;
            for(auto* source=type->IncomeHead->Next;source!=type->IncomeHead;source=source->Next) {
                if(count==0x3ffffffffffffff) { reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));__assume(0); }
                auto* node=static_cast<Income_Node_ZP*>(game_stl::Game_New(0x40));
                node->Income=source->Income;node->Unused=source->Unused;node->Name=source->Name;
                Copy_Object_Key_Record_Entry(&node->Record,&source->Record);
                auto* previous=head->Previous;++count;
                node->Next=head;node->Previous=previous;head->Previous=node;previous->Next=node;
            }
            Add_Income_Separator_ZP(tooltip,&text);
            I32 indent=0;bool first=true;
            for(auto* node=head->Next;node!=head;node=node->Next) {
                if(node->Income!=0.0f) {
                    auto* name=static_cast<game_stl::WString*>(Find_Localized_Text_UF(localization::Master_As<void>(),node->Name));
                    Format_Wide_Counted_IY(buffer,0x200,L"%s:",name->c_str());
                    Assign_Income_Buffer_ZP(&text,buffer);Income_Line_ZP(tooltip,&text,nullptr,0,indent);
                    const I32 amount=Round_Float_To_Int(node->Income);
                    Format_Wide_Counted_IY(buffer,0x200,L"%+d",amount);
                    Assign_Income_Buffer_ZP(&text,buffer);
                    Set_Income_Line_Flags_ZP(Income_Line_ZP(tooltip,&text,nullptr,1,Truncate_Float_ZP(tooltip->Column)));
                    if(first) { indent=10;first=false; }
                }
            }
            if(type->Smuggler!=-1) {
                auto* name=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_INCOME_SMUGGLER"));
                const wchar_t* label=name->c_str();const I32 amount=Round_Float_To_Int(type->SmugglerIncome);
                Format_Wide_Counted_IY(buffer,0x200,L"%s: -%d",label,amount);
                Assign_Income_Buffer_ZP(&text,buffer);Income_Line_ZP(tooltip,&text,nullptr,1,0);
            }
            Format_Wide_Counted_IY(buffer,0x200,L" ");
            Assign_Income_Buffer_ZP(&text,buffer);Income_Line_ZP(tooltip,&text,nullptr,1,0);
            const I32 total=Round_Float_To_Int(Forward_Production_Income_UE(component,object,0));
            auto* label=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_TOOLTIP_CREDITS_TOTAL"));
            Format_Wide_Counted_IY(buffer,0x200,L"%s:",label->c_str());
            Assign_Income_Buffer_ZP(&text,buffer);Income_Line_ZP(tooltip,&text,nullptr,0,0);
            Format_Wide_Counted_IY(buffer,0x200,L"%d",total);
            Assign_Income_Buffer_ZP(&text,buffer);
            Set_Income_Line_Flags_ZP(Income_Line_ZP(tooltip,&text,nullptr,1,Truncate_Float_ZP(tooltip->Column)));
            head->Previous->Next=nullptr;
            auto* node=head->Next;
            while(node) { auto* next=node->Next;Clear_Object_Key_Record(&node->Record);game_stl::Game_Delete(node,0x40);node=next; }
            game_stl::Game_Delete(head,0x40);
        }
    } else {
        const I32 credits=Round_Float_To_Int(reimpl::original<float(*)(void*,void*)>(0x1403f9610)(component,object));
        if(!Result_Has_Flag_8_Or_15(object,0xffffffff)) Localize_Income_ZP(&text,"TEXT_TOOLTIP_CREDITS_BASE");
        Populate_Detail_Panel_ZD(self,0,nullptr,&text,nullptr,credits,nullptr,nullptr,1.0f,1.0f,0,nullptr);
        auto* record=static_cast<Income_Player_Record_ZP*>(Current_Pointer(::players::Primary_Field<void>()));
        auto* player=record->Player;
        if(type->Corruption!=-1 && player->Faction==1) {
            auto* owner=static_cast<Income_Player_Record_ZP*>(::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),object->Owner));
            if((owner?owner->Player:nullptr)!=player) {
                Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(player,0)));
                const float multiplier=reimpl::original<float(*)(void*,I32)>(0x1402c8140)(engine::config::Game_Constants_Field<void,0x0>(),type->Corruption);
                const float amount=Forward_Production_Income_UE(component,object,1)*multiplier;
                if(amount>0.0f) {
                    Localize_Income_ZP(&text,"TEXT_ENCYCLOPEDIA_PLANET_CORRUPTION_INCOME");
                    Income_Line_ZP(tooltip,&text,color,0,0);
                    Format_Wide_Counted_IY(buffer,0x200,L"%+d",Round_Float_To_Int(amount));
                    Assign_Income_Buffer_ZP(&text,buffer);
                    Set_Income_Line_Flags_ZP(Income_Line_ZP(tooltip,&text,nullptr,1,Truncate_Float_ZP(tooltip->Column)));
                    // Original clears R12 only in this branch; R12 had the production component.
                    component=nullptr;
                }

            }
        }
        if(type->Piracy>0.0f && player->Faction==1) {
            Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(player,0)));
            const float amount=type->Piracy;
            Localize_Income_ZP(&text,"TEXT_INCOME_PIRACY");Append_WString_ST(&text,L":",1);
            Income_Line_ZP(tooltip,&text,color,0,0);
            Format_Wide_Counted_IY(buffer,0x200,L"%+d",Round_Float_To_Int(amount));
            Assign_Income_Buffer_ZP(&text,buffer);
            Set_Income_Line_Flags_ZP(Income_Line_ZP(tooltip,&text,nullptr,1,Truncate_Float_ZP(tooltip->Column)));

        }
    }
    game_stl::Tidy(&text);return 1;
}
REIMPL_REPLACE(0x1402f2ad0,leaf::Build_Income_Tooltip_ZP);
}
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
namespace {
// GUI component associations maintained by 140312b90, constructed by 1402e9800.
struct Ability_Row_ZP { void* Component; void* Secondary; U8 Deleted; };
static_assert(offsetof(Ability_Row_ZP,Component)==0);
static_assert(offsetof(Ability_Row_ZP,Deleted)==0x10);
struct Ability_Node_ZP { Ability_Node_ZP* Left; Ability_Node_ZP* Parent; Ability_Node_ZP* Right; U8 Color,Nil; U8 Pad1a[6]; U64 Key; Ability_Row_ZP* Row; };
static_assert(offsetof(Ability_Node_ZP,Left)==0);
static_assert(offsetof(Ability_Node_ZP,Parent)==8);
static_assert(offsetof(Ability_Node_ZP,Right)==0x10);
static_assert(offsetof(Ability_Node_ZP,Nil)==0x19);
static_assert(offsetof(Ability_Node_ZP,Row)==0x28);
struct Ability_Map_ZP { Ability_Node_ZP* Head; U64 Size; };
static_assert(offsetof(Ability_Map_ZP,Head)==0);
struct Ability_Children_ZP { U8 Pad[0x20]; void** Objects; I32 Count; };
static_assert(offsetof(Ability_Children_ZP,Objects)==0x20);
static_assert(offsetof(Ability_Children_ZP,Count)==0x28);
struct Ability_Object_ZP {
 U8 Pad0[0x18]; void* ListInterface; U8 Pad20[0x38]; I32 Owner; U8 Pad5c[0x9c]; Ability_Children_ZP* Children;
 U8 Pad100[0x198]; void* Type; U8 Pad2a0[0x10]; void* Parent;
 U8 Pad2b8[0x7f]; U8 Transport; U8 Pad338[0x49]; U8 FleetA; U8 Pad382[6]; U8 FleetB;
 U8 Pad389[0x17]; U8 Flags; U8 Pad3a1[6]; U8 Hidden;
};
static_assert(offsetof(Ability_Object_ZP,ListInterface)==0x18);
static_assert(offsetof(Ability_Object_ZP,Owner)==0x58);
static_assert(offsetof(Ability_Object_ZP,Children)==0xf8);
static_assert(offsetof(Ability_Object_ZP,Type)==0x298);
static_assert(offsetof(Ability_Object_ZP,Parent)==0x2b0);
static_assert(offsetof(Ability_Object_ZP,Transport)==0x337);
static_assert(offsetof(Ability_Object_ZP,FleetA)==0x381);
static_assert(offsetof(Ability_Object_ZP,FleetB)==0x388);
static_assert(offsetof(Ability_Object_ZP,Flags)==0x3a0);
static_assert(offsetof(Ability_Object_ZP,Hidden)==0x3a7);
struct Ability_Type_ZP { U8 Pad[0x1820]; String Name; };
static_assert(offsetof(Ability_Type_ZP,Name)==0x1820);
struct Ability_Vector_ZP { void* Vtable; void** Objects; I32 Count; U32 Capacity; };
static_assert(offsetof(Ability_Vector_ZP,Objects)==8);
static_assert(offsetof(Ability_Vector_ZP,Count)==0x10);
static_assert(offsetof(Ability_Vector_ZP,Capacity)==0x14);
static_assert(sizeof(Ability_Vector_ZP)==0x18);
struct Ability_Panel_ZP {
 U8 Pad0[0xfc0]; void* Camera; U8 Padfc8[0x30]; float Width,Height; U8 Pad1000[8]; float ScaleX,ScaleY;
 U8 Pad1010[0xfe8]; Ability_Map_ZP Icons,Rows; U8 Pad2018[0x10]; Ability_Row_ZP* Header;
 U8 Pad2030[0x170]; void* Selected; U8 Pad21a8[0x4f1]; U8 Disabled; U8 Pad269a; U8 Mode;
};
static_assert(offsetof(Ability_Panel_ZP,Camera)==0xfc0);
static_assert(offsetof(Ability_Panel_ZP,Width)==0xff8);
static_assert(offsetof(Ability_Panel_ZP,Height)==0xffc);
static_assert(offsetof(Ability_Panel_ZP,ScaleX)==0x1008);
static_assert(offsetof(Ability_Panel_ZP,ScaleY)==0x100c);
static_assert(offsetof(Ability_Panel_ZP,Icons)==0x1ff8);
static_assert(offsetof(Ability_Panel_ZP,Rows)==0x2008);
static_assert(offsetof(Ability_Panel_ZP,Header)==0x2028);
static_assert(offsetof(Ability_Panel_ZP,Selected)==0x21a0);
static_assert(offsetof(Ability_Panel_ZP,Disabled)==0x2699);
static_assert(offsetof(Ability_Panel_ZP,Mode)==0x269b);
struct Ability_Link_ZP { void* Previous; Ability_Link_ZP* Next; void* Unknown; void* ObjectInterface; };
static_assert(offsetof(Ability_Link_ZP,Next)==8);
static_assert(offsetof(Ability_Link_ZP,ObjectInterface)==0x18);
struct Ability_Registry_ZP { U8 Pad[0x2a8]; Ability_Link_ZP Objects; U8 Pad2c8[0x70]; Ability_Link_ZP Recharges; };
static_assert(offsetof(Ability_Registry_ZP,Objects)==0x2a8);
static_assert(offsetof(Ability_Registry_ZP,Recharges)==0x338);
struct Ability_Game_ZP { U8 Pad[0x18]; Ability_Registry_ZP* Registry; };
static_assert(offsetof(Ability_Game_ZP,Registry)==0x18);
struct Ability_Bounds_ZP { U8 Pad[0x14]; float Scale; U8 Pad18[0x18]; float Width; };
static_assert(offsetof(Ability_Bounds_ZP,Scale)==0x14);
static_assert(offsetof(Ability_Bounds_ZP,Width)==0x30);
struct Ability_Point_ZP { float X,Y,Z; };
static_assert(sizeof(Ability_Point_ZP)==12);
Ability_Node_ZP* Next_Ability_Node_ZP(Ability_Node_ZP* node) {
 if(!node->Right->Nil) { node=node->Right;while(!node->Left->Nil) node=node->Left;return node; }
 auto* parent=node->Parent;
 while(!parent->Nil && node==parent->Right) { node=parent;parent=parent->Parent; }
 return parent;
}
bool Has_Ability_Name_ZP(void* value,U8 rejectFlag=0) {
 if(!(+[](void* receiver) -> std::uint8_t { return static_cast<std::uint8_t>(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(receiver))); })(value)) return false;
 auto* object=static_cast<Ability_Object_ZP*>(value);
 if(rejectFlag && (object->Flags&0x40)) return false;
 String name;leaf::Copy_String_Construct(&name,&static_cast<Ability_Type_ZP*>(object->Type)->Name);
 const bool result=name.Size!=0;game_stl::Tidy(&name);return result;
}
bool Has_Ability_Object_ZP(const Ability_Vector_ZP& vector,void* object) {
 if(vector.Objects) for(I32 i=0;i<vector.Count;++i) if(vector.Objects[i]==object) return true;
 return false;
}
void Add_Ability_Object_ZP(Ability_Vector_ZP& vector,void* object) {
 // These local vectors start with allocation flag zero. Growth preserves that flag;
 // no external call receives them until all additions are complete.
 if(static_cast<I32>(vector.Capacity)<=vector.Count) {
  const I32 capacity=static_cast<I32>(vector.Capacity);
  const I32 increment=capacity/10<10?10:capacity/10;
  const U32 next=vector.Capacity+static_cast<U32>(increment);
  if(next==0) {
   if(vector.Objects) { game_stl::Game_Delete(vector.Objects,0);vector.Objects=nullptr;vector.Count=0;vector.Capacity=0; }
  } else {
   const U64 count=static_cast<U64>(static_cast<std::int64_t>(static_cast<I32>(next)));
   const U64 bytes=count>~U64{0}/8?~U64{0}:count*8;
   auto** storage=reimpl::call<void**>(0x140769c9c,bytes);
   if(vector.Objects) {
    const I32 limit=static_cast<I32>(next)<capacity?static_cast<I32>(next):capacity;
    for(I32 i=0;i<limit;++i) storage[i]=vector.Objects[i];
    game_stl::Game_Delete(vector.Objects,0);
    if(static_cast<I32>(next)<vector.Count) vector.Count=static_cast<I32>(next);
   } else vector.Count=0;
   vector.Objects=storage;vector.Capacity=next&0x7fffffff;
  }
 }
 vector.Objects[vector.Count++]=object;
}
Ability_Object_ZP* Ability_Link_Object_ZP(Ability_Link_ZP* link) {
 return link->ObjectInterface?reinterpret_cast<Ability_Object_ZP*>(static_cast<U8*>(link->ObjectInterface)-offsetof(Ability_Object_ZP,ListInterface)):nullptr;
}
Ability_Bounds_ZP* Ability_Component_Bounds_ZP(void* component) {
 // BaseComponentClass slot 77: 14017d070 returns null; ButtonComponentClass
 // and TextButtonComponentClass use 14034bd50, returning this+0x2d0.
 return Slot_ZP<Ability_Bounds_ZP*(*)(void*)>(component,77)(component);
}
void Position_Ability_Row_ZP(Ability_Panel_ZP* panel,Ability_Row_ZP* row,Ability_Point_ZP& point,float (&screen)[2]) {
 leaf::Project_World_Point_BW(panel->Camera,&point,&screen[0],&screen[1],nullptr);
 screen[0]*=panel->ScaleX;screen[1]*=panel->ScaleY;
 leaf::Set_Component_Position_OQ(row->Component,screen,nullptr,1);
}
}
namespace leaf {
void Update_Ability_Rows_ZP(void* self) {
 auto* panel=static_cast<Ability_Panel_ZP*>(self);
 for(auto* map:{&panel->Icons,&panel->Rows})
  for(auto* node=map->Head->Left;node!=map->Head;node=Next_Ability_Node_ZP(node)) node->Row->Deleted=1;
 Ability_Vector_ZP objects{},associations{};
 for(auto* vector:{&objects,&associations})
  engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);
 if(panel->Mode!=2 && !panel->Disabled) {
  auto* registry=(*engine::modes::Manager_Field<Ability_Game_ZP*,0x38>())->Registry;
  for(auto* link=registry->Objects.Next;link!=&registry->Objects;link=link->Next) {
   auto* object=Ability_Link_Object_ZP(link);
   const bool eligible=Has_Ability_Name_ZP(object,1) && !Has_Ability_Object_ZP(objects,object) && !object->Parent && !object->Hidden;
   if(eligible) { Add_Ability_Object_ZP(objects,object);Add_Ability_Object_ZP(associations,object); }
   auto* children=object->Children;
   if((!eligible || object->FleetA!=0xff || object->FleetB!=0xff) && children) {
    I32 count=0;
    for(I32 i=0;i<children->Count;++i) {
     void* child=children->Objects[i];
     if(Has_Ability_Name_ZP(child) && !Has_Ability_Object_ZP(objects,child)) {
      Add_Ability_Object_ZP(objects,child);Add_Ability_Object_ZP(associations,object);++count;
     }
    }
    I32 index=0;
    for(I32 i=0;i<children->Count;++i) {
     void* child=children->Objects[i];
     if(Has_Ability_Name_ZP(child)) Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<U64>(child),index++,count);
    }
   } else if(!eligible && !children && object->Transport!=0xff) {
    auto* cargo=static_cast<Ability_Vector_ZP*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
    if(cargo) for(I32 i=0;i<cargo->Count;++i) {
     void* child=cargo->Objects[i];
     if(child && Has_Ability_Name_ZP(child) && !Has_Ability_Object_ZP(objects,child)) {
      Add_Ability_Object_ZP(objects,child);Add_Ability_Object_ZP(associations,object);
      Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<U64>(child),0,1);
     }
    }
   }
  }
  if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
   registry=(*engine::modes::Manager_Field<Ability_Game_ZP*,0x38>())->Registry;
   for(auto* link=registry->Recharges.Next;link!=&registry->Recharges;link=link->Next) {
    auto* object=Ability_Link_Object_ZP(link);
    if(object->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Update_Object_Recharge_YY(self,object);
   }
  }
 }
 Ability_Point_ZP point{30.0f-panel->Width/2.0f,panel->Height/2.0f-60.0f,0.0f};
 float screen[2]{0.0f,0.0f};
 if(panel->Header) {
  Position_Ability_Row_ZP(panel,panel->Header,point,screen);
  auto* bounds=Ability_Component_Bounds_ZP(panel->Header->Component);
  point.X=point.X+(bounds->Width*bounds->Scale+5.0f);
 }
 for(auto* node=panel->Rows.Head->Left;node!=panel->Rows.Head;) {
  if(node->Row->Deleted) {
   if(panel->Selected==node->Row->Component) panel->Selected=nullptr;
   node=static_cast<Ability_Node_ZP*>(Erase_Tree_Node30_LU(&panel->Rows,node));
  } else {
   auto* bounds=Ability_Component_Bounds_ZP(node->Row->Component);
   Position_Ability_Row_ZP(panel,node->Row,point,screen);
   point.X=point.X+(bounds->Width*bounds->Scale+5.0f);
   node=Next_Ability_Node_ZP(node);
  }
 }
 Update_Object_Buttons_SI(self,&associations,&objects);
 engine::modes::Delete_Object_Pointers(&associations,0);
 engine::modes::Delete_Object_Pointers(&objects,0);
}
REIMPL_REPLACE(0x140312b90,leaf::Update_Ability_Rows_ZP);
}
