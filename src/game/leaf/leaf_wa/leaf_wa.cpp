#include "game/io/verbose_log.hpp"
#include "game/production/construction_record.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/perception_parameters.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/story/queued_events.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/audio/music_database.hpp"
#include <cstdlib>
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/render/color_parsing.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formatting.hpp"
#include "game/anim/skeleton.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/effect_cache.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown; leaf_wa recoveries from the native instruction stream.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
#define WA_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Music_Event_WA {
    game_stl::String Name;
    game_stl::Vector<game_stl::String> Entries;
    std::int32_t Kind;
    std::uint8_t Volume, Enabled, Flag, Unknown3f;
    float Fade_In, Fade_Out;
};
WA_FIELD(Music_Event_WA,Name,0); WA_FIELD(Music_Event_WA,Entries,0x20);
WA_FIELD(Music_Event_WA,Kind,0x38); WA_FIELD(Music_Event_WA,Volume,0x3c);
WA_FIELD(Music_Event_WA,Enabled,0x3d); WA_FIELD(Music_Event_WA,Flag,0x3e);
WA_FIELD(Music_Event_WA,Fade_In,0x40); WA_FIELD(Music_Event_WA,Fade_Out,0x44);
struct Waypoint_Node_WA {
    Waypoint_Node_WA* Next;
    Waypoint_Node_WA* Previous;
    std::int32_t Key;
    std::uint32_t Unknown14;
    void* Value;
};
WA_FIELD(Waypoint_Node_WA,Next,0); WA_FIELD(Waypoint_Node_WA,Previous,8);
WA_FIELD(Waypoint_Node_WA,Key,0x10); WA_FIELD(Waypoint_Node_WA,Value,0x18);
struct Waypoint_Bucket_WA { Waypoint_Node_WA* First; Waypoint_Node_WA* Last; };
WA_FIELD(Waypoint_Bucket_WA,First,0); WA_FIELD(Waypoint_Bucket_WA,Last,8);
struct Waypoint_Map_WA {
    std::uint8_t Unknown[0x18]; Waypoint_Node_WA* Head; std::uint64_t Size;
    Waypoint_Bucket_WA* Buckets; std::uint8_t Unknown30[0x10]; std::uint64_t Mask;
};
WA_FIELD(Waypoint_Map_WA,Head,0x18); WA_FIELD(Waypoint_Map_WA,Size,0x20);
WA_FIELD(Waypoint_Map_WA,Buckets,0x28); WA_FIELD(Waypoint_Map_WA,Mask,0x40);
struct Waypoint_Key_WA { std::uint8_t Unknown[0x50]; std::int32_t Key; };
WA_FIELD(Waypoint_Key_WA,Key,0x50);
std::uint64_t Waypoint_Hash_WA(std::int32_t key) {
    const std::uint32_t seed=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    const std::int32_t value=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+0x7fffffffU):value));
}
struct Ability_Record_WA { std::uint8_t Unknown[0x61]; std::uint8_t Enabled; std::uint8_t Tail[6]; };
static_assert(sizeof(Ability_Record_WA)==0x68); WA_FIELD(Ability_Record_WA,Enabled,0x61);
struct Detail_UI_WA {
    std::uint8_t Unknown[0x28c0]; game_stl::Vector<struct Detail_Record_WA> Records;
    std::uint32_t State,Mask; void* Selected;
    std::uint8_t Unknown28e8[0x28]; game_stl::Vector<Ability_Record_WA> Abilities;
    std::int32_t Value; std::uint32_t Unknown292c; void* Info;
    std::uint8_t Unknown2938[8]; void** Buttons; std::int32_t Button_Count;
};
struct Detail_Record_WA { std::uint64_t First, Second; };
static_assert(sizeof(Detail_Record_WA)==0x10);
WA_FIELD(Detail_UI_WA,Records,0x28c0); WA_FIELD(Detail_UI_WA,State,0x28d8);
WA_FIELD(Detail_UI_WA,Mask,0x28dc); WA_FIELD(Detail_UI_WA,Selected,0x28e0);
WA_FIELD(Detail_UI_WA,Abilities,0x2910); WA_FIELD(Detail_UI_WA,Value,0x2928);
WA_FIELD(Detail_UI_WA,Info,0x2930); WA_FIELD(Detail_UI_WA,Buttons,0x2940);
WA_FIELD(Detail_UI_WA,Button_Count,0x2948);
struct Budget_Source_WA { std::uint8_t Unknown[0x58]; std::uint64_t Identity; std::uint8_t Unknown60[0x20]; void* Budget; void* Relations; };
WA_FIELD(Budget_Source_WA,Identity,0x58); WA_FIELD(Budget_Source_WA,Budget,0x80); WA_FIELD(Budget_Source_WA,Relations,0x88);
struct Text_Style_WA { std::uint8_t Unknown[0x3e1]; std::uint8_t Flags; };
WA_FIELD(Text_Style_WA,Flags,0x3e1);
struct Text_Button_WA { std::uint8_t Unknown[0x80]; Text_Style_WA* Style; std::uint8_t Unknown88[0x720]; void* Font; };
WA_FIELD(Text_Button_WA,Style,0x80); WA_FIELD(Text_Button_WA,Font,0x7a8);
struct Spatial_Query_WA {
    std::uint8_t Unknown[0x20]; std::uint32_t State; float Position[3];
    std::uint8_t Unknown30[0x18]; float Radius; std::uint8_t Unknown4c[0x12];
    std::uint8_t Flag5e,Preview; std::uint8_t Unknown60[0x48]; std::uint32_t Mask;
    std::uint8_t Tail[4];
};
static_assert(sizeof(Spatial_Query_WA)==0xb0);
WA_FIELD(Spatial_Query_WA,State,0x20); WA_FIELD(Spatial_Query_WA,Position,0x24);
WA_FIELD(Spatial_Query_WA,Radius,0x48); WA_FIELD(Spatial_Query_WA,Flag5e,0x5e);
WA_FIELD(Spatial_Query_WA,Preview,0x5f); WA_FIELD(Spatial_Query_WA,Mask,0xa8);
struct Spatial_Type_WA { std::uint8_t Unknown[0x1688]; std::uint32_t Mask; };
WA_FIELD(Spatial_Type_WA,Mask,0x1688);
struct Spatial_Link_WA { std::uint8_t Unknown[0x2a8]; std::int32_t Active; };
WA_FIELD(Spatial_Link_WA,Active,0x2a8);
struct Spatial_Object_WA {
    std::uint8_t Unknown[0x78]; float Position[3]; std::uint8_t Unknown84[0x24]; Spatial_Link_WA* Link;
    std::uint8_t Unknownb0[0x1e8]; Spatial_Type_WA* Type;
    std::uint8_t Unknown2a0[0x101]; std::uint8_t Flags;
};
WA_FIELD(Spatial_Object_WA,Position,0x78); WA_FIELD(Spatial_Object_WA,Link,0xa8);
WA_FIELD(Spatial_Object_WA,Type,0x298); WA_FIELD(Spatial_Object_WA,Flags,0x3a1);
struct Spatial_Owner_WA { std::uint8_t Unknown[0x2b0]; Spatial_Object_WA* Object; };
WA_FIELD(Spatial_Owner_WA,Object,0x2b0);
}

namespace leaf {
void* Construct_Music_Event_WA(void* self,void* cursor,std::int32_t kind) {
    audio::Construct_Music_Event(*static_cast<audio::Music_Event*>(self), cursor, kind); return self;
}
REIMPL_REPLACE(0x140521a80,leaf::Construct_Music_Event_WA);

bool Remove_Waypoint_Entry_WA(void* self,void* object) {
    if(!object)return false;
    auto* map=static_cast<Waypoint_Map_WA*>(self);
    const auto key=static_cast<Waypoint_Key_WA*>(object)->Key;
    auto* bucket=&map->Buckets[Waypoint_Hash_WA(key)&map->Mask];
    auto* node=bucket->Last;
    if(node==map->Head)return false;
    while(node->Key>key){if(node==bucket->First)return false;node=node->Previous;}
    if(node->Key<key)return false;
    if(!node)node=map->Head;
    if(node==map->Head)return false;
    if(node->Value)Destroy_Waypoints_VS(node->Value,1);
    bucket=&map->Buckets[Waypoint_Hash_WA(node->Key)&map->Mask];
    if(bucket->Last==node){if(bucket->First==node){bucket->First=map->Head;bucket->Last=map->Head;}else bucket->Last=node->Previous;}
    else if(bucket->First==node)bucket->First=node->Next;
    --map->Size;node->Previous->Next=node->Next;node->Next->Previous=node->Previous;
    game_stl::Game_Delete(node,0x20);return true;
}
REIMPL_REPLACE(0x1405394e0,leaf::Remove_Waypoint_Entry_WA);

void Clear_Selected_Detail_WA(void* self) {
    auto* ui=static_cast<Detail_UI_WA*>(self);
    if(!ui->Selected)return;
    void* control=engine::ui::Named_Binding(0x242);
    if(!control)return;
    // signature from call site 1403d27af / 1403d27bb: RCX receiver, DL=1;
    // R8 is only the vtable scratch, and the result is ignored.
    reinterpret_cast<void(*)(void*,std::uint8_t)>((*static_cast<void***>(control))[15])(control,1);
    reinterpret_cast<void(*)(void*,std::uint8_t)>((*static_cast<void***>(control))[16])(control,1);
    for(std::int32_t i=0;i<ui->Button_Count;++i){auto* button=ui->Buttons[i];if(button){Destroy_Text_Button_VM(button);game_stl::Game_Delete(button,0x7e8);}}
    ui->Button_Count=0;
    auto* stop=ui->Records.Last;
    if(ui->Records.First!=stop){for(auto* p=ui->Records.First;p!=stop;++p)Clear_Qword_Pair_RV(p);}
    ui->Records.Last=ui->Records.First;ui->State=0;ui->Selected=nullptr;ui->Mask=0x3fffff;
    for(std::int32_t id=0x35b;id<=0x364;++id){auto* item=engine::ui::Named_Binding(id);if(item){Set_Pointer_Slot_RX(item,nullptr,0);Set_Pointer_Slot_RX(item,reinterpret_cast<void*>(~std::uintptr_t{0}),1);}}
}
REIMPL_REPLACE(0x1403d2770,leaf::Clear_Selected_Detail_WA);

void Send_Selected_Ability_WA(void* self,std::int32_t index) {
    if(index<0)return;
    auto* ui=static_cast<Detail_UI_WA*>(self);
    if(index>=static_cast<std::int32_t>(ui->Abilities.Last-ui->Abilities.First)||!ui->Abilities.First[index].Enabled||!ui->Info)return;
    void* event=game_stl::Game_New(0x158);if(event)event=SpecialAbilityEvent_Construct_QE(event);
    reimpl::original<void*(*)(void*,void*,std::int32_t,void*)>(0x1404b5420)(event,&ui->Abilities.First[index],ui->Value,ui->Info);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);Clear_Detail_UI_VU(self);
}
REIMPL_REPLACE(0x1403d6540,leaf::Send_Selected_Ability_WA);

bool Load_And_Attach_Skeleton_WA(void* self,void* reader,void* script) {
    return engine::animation::Load_Skeleton_Into_Context(self,reader,script);
}
// Registration moved to anim/skeleton.cpp.


void Play_Music_Name_WA(const char* name) {
    game_stl::String text; text.Pointer=nullptr;game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&text,0,0,0);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140109840,leaf::Play_Music_Name_WA);

bool Transfer_Named_Budget_WA(void* self,float amount,const void* name) {
    auto* source=static_cast<Budget_Source_WA*>(self);
    auto* type=Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()),name);
    if(!type)return false;
    const auto relation=Find_Nested_Identity_Value_KN(source->Relations,source->Identity,reinterpret_cast<std::uint64_t>(type));
    if(!relation)return false;
    return Transfer_Category_Budget_QM(source->Budget,amount,self,reinterpret_cast<void*>(relation));
}
REIMPL_REPLACE(0x1406939e0,leaf::Transfer_Named_Budget_WA);

std::uintptr_t Wrap_Text_Button_WA(void* self,const void* text,float maximum,std::int32_t width,void* output) {
    auto* button=static_cast<Text_Button_WA*>(self);
    if(!button->Font)return 0;
    const auto divisor=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(width)/ *engine::ui::Command_Bar_At<float,0x140b28f60>()));
    const auto extra=static_cast<std::uint8_t>(button->Style?(button->Style->Flags>>3)&1:0);
    return Wrap_Text_Lines_UT(text,maximum,button->Font,extra,output,divisor);
}
REIMPL_REPLACE(0x140355090,leaf::Wrap_Text_Button_WA);

bool Is_Selected_Object_At_Valid_Position_WA(void* self) {
    if(!self)return false;
    auto* object=static_cast<Spatial_Owner_WA*>(self)->Object;
    if(!object||(object->Flags&0x40))return false;
    if(object->Link&&object->Link->Active){
        // Native frame reserves 0xb0 bytes; constructor writes through +0xa8.
        Spatial_Query_WA query;Construct_Spatial_State_KL(&query,object);
        for(int i=0;i<3;++i)query.Position[i]=object->Position[i];query.State=1;
        query.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),object);
        query.Flag5e=0;query.Mask=object->Type->Mask;query.Preview=1;
        Reset_Movement_Previews_UT(&query);
        float position[3];Find_Ring_Position_NR(Get_Singleton_Token_TY(),&query,position);
        const bool same=position[0]==object->Position[0]&&position[1]==object->Position[1]&&position[2]==object->Position[2];
        Destroy_Path_Storage_UP(&query);if(!same)return false;
    }
    return true;
}
REIMPL_REPLACE(0x140443400,leaf::Is_Selected_Object_At_Valid_Position_WA);

bool Compare_Lua_Values_WA(void*,void* first,void* second) { return Value_Less_VV(first,second); }
REIMPL_REPLACE(0x14024a100,leaf::Compare_Lua_Values_WA);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include <intrin.h>
#include <cstring>

namespace {
// MSVC unordered-map layout used by PerceptionContextClass and
// PerceptionParameterBindingsClass; field evidence: 1406db470..1406db524.
struct Perception_Map_WA {
    std::uint8_t Flag;
    std::uint8_t Pad01[3];
    float Max_Load;
    game_stl::List Nodes;
    game_stl::Vector<game_stl::ListNode*> Buckets;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(offsetof(Perception_Map_WA, Flag)==0);
static_assert(offsetof(Perception_Map_WA, Max_Load)==4);
static_assert(offsetof(Perception_Map_WA, Nodes)==8);
static_assert(offsetof(Perception_Map_WA, Buckets)==0x18);
static_assert(offsetof(Perception_Map_WA, Mask)==0x30);
static_assert(offsetof(Perception_Map_WA, Bucket_Count)==0x38);
static_assert(sizeof(Perception_Map_WA)==0x40);
struct Perception_Context_WA {
    Perception_Map_WA Map;
    void* Evaluator;
    std::uint64_t Count;
    void* Subject;
};
static_assert(offsetof(Perception_Context_WA,Map)==0);
static_assert(offsetof(Perception_Context_WA,Evaluator)==0x40);
static_assert(offsetof(Perception_Context_WA,Count)==0x48);
static_assert(offsetof(Perception_Context_WA,Subject)==0x50);
static_assert(sizeof(Perception_Context_WA)==0x58);
// RTTI 1408683e0: PerceptionParameterBindingsClass. The extended stack
// records are 0x78 bytes (1403f1ae3..1403f1b82, 1406db53e..1406db5c7).
struct Perception_Bindings_WA {
    void* Vtable;
    Perception_Map_WA Map;
    std::uint64_t Value;
    std::uint32_t State;
    std::uint8_t Pad54[4];
    void* Context;
    std::uint32_t* First;
    std::uint32_t* Last;
    std::uint64_t Tail;
};
static_assert(offsetof(Perception_Bindings_WA,Vtable)==0);
static_assert(offsetof(Perception_Bindings_WA,Map)==8);
static_assert(offsetof(Perception_Bindings_WA,Value)==0x48);
static_assert(offsetof(Perception_Bindings_WA,State)==0x50);
static_assert(offsetof(Perception_Bindings_WA,Context)==0x58);
static_assert(offsetof(Perception_Bindings_WA,First)==0x60);
static_assert(offsetof(Perception_Bindings_WA,Last)==0x68);
static_assert(offsetof(Perception_Bindings_WA,Tail)==0x70);
static_assert(sizeof(Perception_Bindings_WA)==0x78);
struct Perception_Info_WA {
    std::uint8_t Pad00[0x40];
    void* Evaluator;
    std::uint8_t Pad48[8];
    void* Subject;
};
static_assert(offsetof(Perception_Info_WA,Evaluator)==0x40);
static_assert(offsetof(Perception_Info_WA,Subject)==0x50);
struct Perception_Input_WA {
    void* Vtable;
    Perception_Map_WA Map;
    std::uint64_t Value;
    std::uint32_t State;
    std::uint8_t Pad54[4];
    Perception_Info_WA* Info;
};
static_assert(offsetof(Perception_Input_WA,Map)==8);
static_assert(offsetof(Perception_Input_WA,Value)==0x48);
static_assert(offsetof(Perception_Input_WA,State)==0x50);
static_assert(offsetof(Perception_Input_WA,Info)==0x58);
struct Perception_Object_State_WA {
    std::uint8_t Pad00[0x354];
    std::int32_t Id;
};
static_assert(offsetof(Perception_Object_State_WA,Id)==0x354);
struct Perception_Object_WA {
    void* Vtable;
    std::uint8_t Pad08[0x70];
    float Position[3];
    std::uint8_t Pad84[0x34];
    Perception_Object_State_WA* State;
};
static_assert(offsetof(Perception_Object_WA,Vtable)==0);
static_assert(offsetof(Perception_Object_WA,Position)==0x78);
static_assert(offsetof(Perception_Object_WA,State)==0xb8);
struct Perception_Target_WA {
    std::uint8_t Pad00[0x78];
    float Position[3];
    std::uint8_t Pad84[0x3f4];
    std::uint32_t Id;
};
static_assert(offsetof(Perception_Target_WA,Position)==0x78);
static_assert(offsetof(Perception_Target_WA,Id)==0x478);
struct Perception_Group_WA {
    void* Vtable;
    std::uint8_t Pad08[0x90];
    Perception_Target_WA* Target;
    std::uint8_t PadA0[0x10];
    Perception_Object_WA** Objects;
    std::int32_t Count;
};
static_assert(offsetof(Perception_Group_WA,Vtable)==0);
static_assert(offsetof(Perception_Group_WA,Target)==0x98);
static_assert(offsetof(Perception_Group_WA,Objects)==0xb0);
static_assert(offsetof(Perception_Group_WA,Count)==0xb8);
struct Perception_Player_WA {
    std::uint8_t Pad00[0x4c];
    std::uint32_t Id;
    std::uint8_t Pad50[0x310];
    void* Global_Evaluator;
};
static_assert(offsetof(Perception_Player_WA,Id)==0x4c);
static_assert(offsetof(Perception_Player_WA,Global_Evaluator)==0x360);
struct Perception_Owner_WA {
    std::uint8_t Pad00[0x28];
    void* Subject;
    std::uint8_t Pad30[0xd8];
    Perception_Player_WA* Player;
};
static_assert(offsetof(Perception_Owner_WA,Subject)==0x28);
static_assert(offsetof(Perception_Owner_WA,Player)==0x108);
struct Perception_Evaluator_Link_WA { std::uint8_t Pad00[0x38];void* Evaluator; };
static_assert(offsetof(Perception_Evaluator_Link_WA,Evaluator)==0x38);
struct Perception_Dynamic_WA { void* Vtable;void** Objects;std::int32_t Count; };
static_assert(offsetof(Perception_Dynamic_WA,Objects)==8);
static_assert(offsetof(Perception_Dynamic_WA,Count)==0x10);
void Perception_Push_WA(game_stl::Vector<std::uint32_t>& vector,const std::uint32_t* value) {
    if(vector.Last==vector.End) leaf::Insert_Dword_Reallocate_TA(&vector,vector.Last,value);
    else *vector.Last++=*value;
}
void Perception_Reset_WA(game_stl::Vector<std::uint32_t>& vector) {
    if(vector.Last-vector.First!=0) vector.Last=vector.First;
}
void Perception_Init_Map_WA(Perception_Map_WA& map,bool inline_storage) {
    map.Flag=0;map.Max_Load=0;map.Nodes.Head=nullptr;map.Nodes.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));
    head->Next=head;head->Prev=head;map.Nodes.Head=head;
    map.Buckets.First=nullptr;map.Buckets.Last=nullptr;map.Buckets.End=nullptr;
    map.Mask=7;map.Bucket_Count=8;map.Max_Load=1.0f;
    if(inline_storage) {
        map.Buckets.First=static_cast<game_stl::ListNode**>(game_stl::Game_New(0x80));
        map.Buckets.Last=map.Buckets.First+16;map.Buckets.End=map.Buckets.Last;
        for(auto* p=map.Buckets.First;p!=map.Buckets.Last;++p)*p=head;
    } else leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(head));
}
void Perception_Init_Context_WA(Perception_Context_WA& context,void* evaluator) {
    Perception_Init_Map_WA(context.Map,true);context.Evaluator=evaluator;context.Count=0;context.Subject=nullptr;
}
void Perception_Init_Inline_Bindings_WA(Perception_Bindings_WA& bindings) {
    engine::ai::Install_Parameter_Bindings_Table(&bindings);
    Perception_Init_Map_WA(bindings.Map,false);
    bindings.Value=0;bindings.State=0;
}
void Perception_Set_Parameters_WA(Perception_Bindings_WA& bindings,void* context,game_stl::Vector<std::uint32_t>& vector) {
    bindings.Context=context;bindings.First=vector.First;bindings.Last=vector.Last;bindings.Tail=0;
}
void Perception_Copy_Map_WA(Perception_Map_WA& destination,const Perception_Map_WA& source) {
    if(&destination==&source)return;
    std::memcpy(&destination,&source,8);
    leaf::Assign_Binding_List_PH(&destination.Nodes,source.Nodes.Head->Next,source.Nodes.Head);
    const auto count=leaf::Bucket_Count_For_Size_JL(&destination,destination.Nodes.Size);
    leaf::Rehash_Integer_Table_KU(&destination,count);
}
void Perception_Destroy_Context_WA(Perception_Context_WA& context) {
    foundation::Destroy_Trivial_Hash_Map32(&context);
}
}

namespace leaf {
// Original name unknown; 1406db260 computes a distance-weighted normalized
// perception value. All three virtual getters return dword parameter keys.
std::uint32_t Evaluate_Weighted_Group_WA(void* self,void* input,std::uint32_t key,double* output) {
    auto* group=static_cast<Perception_Group_WA*>(self);
    auto* query=static_cast<Perception_Input_WA*>(input);
    void* evaluator=query->Info->Evaluator;
    double distance_factor=1.0;
    Lookup_Lua_Number_Bits_NL(query,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),reinterpret_cast<std::uint64_t*>(&distance_factor));
    const float origin_x=group->Target->Position[0],origin_y=group->Target->Position[1],origin_z=group->Target->Position[2];
    auto& parameters=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Weighted_Group);
    Perception_Reset_WA(parameters);Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
    // signature from call site 1406db390: RCX group; EAX key, slot 13.
    using Key=std::uint32_t(*)(void*);
    auto id=(*reinterpret_cast<Key**>(group))[13](group);
    Perception_Push_WA(parameters,&id);Perception_Push_WA(parameters,&key);
    const auto count=group->Count;
    double sum=0.0;
    for(std::int64_t i=0;i<count;++i) {
        auto* object=group->Objects[i];if(!object)continue;
        const float dx=object->Position[0]-origin_x,dy=object->Position[1]-origin_y,dz=object->Position[2]-origin_z;
        double distance=static_cast<double>(foundation::Square_Root((dy*dy+dx*dx)+dz*dz));
        Perception_Context_WA context;Perception_Init_Context_WA(context,evaluator);
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),object->State->Id);
        context.Subject=query->Info->Subject;
        Perception_Bindings_WA bindings;Construct_Perception_Bindings_QF(&bindings);
        Perception_Set_Parameters_WA(bindings,&context,parameters);
        Perception_Copy_Map_WA(bindings.Map,query->Map);bindings.Value=query->Value;bindings.State=query->State;
        double value=0.0;
        if((Evaluate_Next_Token_OK(evaluator,&bindings,&value)&0xff)==0) {
            Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);return 0;
        }
        distance/=static_cast<double>(*engine::config::Game_Constants_Field<float,0x108>());
        distance*=1.0-distance_factor;
        sum+=(1.0-distance)*value;
        Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);
    }
    auto& denominator_a=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Weighted_First_Denominator);
    Perception_Reset_WA(denominator_a);Perception_Push_WA(denominator_a,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());
    // signature from call site 1406db6b9: RCX group; EAX key, slot 13.
    id=(*reinterpret_cast<Key**>(group))[13](group);
    Perception_Push_WA(denominator_a,&id);Perception_Push_WA(denominator_a,&key);
    void* context_a=query->Info;
    Perception_Bindings_WA a;Construct_Perception_Bindings_QF(&a);Perception_Set_Parameters_WA(a,context_a,denominator_a);
    double first=0.0;std::uint32_t success=0;
    if((Evaluate_Next_Token_OK(evaluator,&a,&first)&0xff)!=0) {
        auto& denominator_b=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Weighted_Second_Denominator);
        Perception_Reset_WA(denominator_b);Perception_Push_WA(denominator_b,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());
        // signature from call site 1406db7fc: RCX group; EAX key, slot 14.
        id=(*reinterpret_cast<Key**>(group))[14](group);
        Perception_Push_WA(denominator_b,&id);Perception_Push_WA(denominator_b,&key);
        void* context_b=query->Info;
        Perception_Bindings_WA b;Construct_Perception_Bindings_QF(&b);Perception_Set_Parameters_WA(b,context_b,denominator_b);
        double second=0.0;
        if((Evaluate_Next_Token_OK(evaluator,&b,&second)&0xff)!=0) {
            const double divisor=second+first;
            if(divisor!=0.0) {*output=sum/divisor;success=1;}
            else if(sum==0.0) {*output=0.0;success=1;}
        }
        Destroy_Perception_Bindings_VT(&b);
    }
    Destroy_Perception_Bindings_VT(&a);return success;
}
REIMPL_REPLACE(0x1406db260,leaf::Evaluate_Weighted_Group_WA);

bool Evaluate_Contained_Objects_WA(void* self,void* input,std::uint32_t key,double* output) {
    auto* query=static_cast<Perception_Input_WA*>(input);void* evaluator=query->Info->Evaluator;
    // signature from call site 1406e3a51: RCX evaluator plus untouched entry RDX input, R8D key and R9 output; RAX vector, slot 8.
    using GetObjects=game_stl::Vector<void*>*(*)(void*,void*,std::uint32_t,double*);
    auto* objects=(*reinterpret_cast<GetObjects**>(evaluator))[8](evaluator,input,key,output);
    auto& parameters=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Contained_Objects);
    Perception_Reset_WA(parameters);Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
    // signature from call site 1406e3adf: RCX self; EAX key, slot 9.
    using GetKey=std::uint32_t(*)(void*);
    const auto id=(*reinterpret_cast<GetKey**>(self))[9](self);
    Perception_Push_WA(parameters,&id);Perception_Push_WA(parameters,&key);
    const auto count=static_cast<std::int32_t>(objects->Last-objects->First);double sum=0.0;
    for(std::int64_t i=0;i<count;++i) {
        void* receiver=objects->First[i];
        // signature from call site 1406e3b7a: RCX vector element; RAX object, slot 6.
        using GetObject=Perception_Object_WA*(*)(void*);
        auto* object=(*reinterpret_cast<GetObject**>(receiver))[6](receiver);
        if(!object)continue;
        Perception_Context_WA context;Perception_Init_Context_WA(context,evaluator);
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),object->State->Id);
        context.Subject=query->Info->Subject;
        Perception_Bindings_WA bindings;Construct_Perception_Bindings_QF(&bindings);Perception_Set_Parameters_WA(bindings,&context,parameters);
        double value=0.0;
        if((Evaluate_Next_Token_OK(evaluator,&bindings,&value)&0xff)==0) {
            Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);return false;
        }
        sum+=value;Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);
    }
    *output=sum;return true;
}
REIMPL_REPLACE(0x1406e3a10,leaf::Evaluate_Contained_Objects_WA);

std::uint32_t Evaluate_Perception_Ratio_WA(void* self,void* input,double* output) {
    auto* group=static_cast<Perception_Group_WA*>(self);auto* query=static_cast<Perception_Input_WA*>(input);
    void* evaluator=query->Info->Evaluator;double numerator=0.0,denominator=0.0;
    const auto id=group->Target->Id;
    auto& first=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Ratio_Denominator);
    Perception_Reset_WA(first);Perception_Push_WA(first,&id);Perception_Push_WA(first,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d2c>());
    void* first_context=query->Info;
    Perception_Bindings_WA a;Construct_Perception_Bindings_QF(&a);Perception_Set_Parameters_WA(a,first_context,first);
    std::uint32_t success=0;
    if((Evaluate_Next_Token_OK(evaluator,&a,&denominator)&0xff)!=0) {
        if(denominator==0.0) {*output=0.0;success=1;}
        else {
            auto& second=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Ratio_Numerator);
            Perception_Reset_WA(second);Perception_Push_WA(second,&id);Perception_Push_WA(second,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d58>());
            void* second_context=query->Info;
            Perception_Bindings_WA b;Construct_Perception_Bindings_QF(&b);Perception_Set_Parameters_WA(b,second_context,second);
            if((Evaluate_Next_Token_OK(evaluator,&b,&numerator)&0xff)!=0) {*output=numerator/denominator;success=1;}
            Destroy_Perception_Bindings_VT(&b);
        }
    }
    Destroy_Perception_Bindings_VT(&a);return success;
}
REIMPL_REPLACE(0x140669110,leaf::Evaluate_Perception_Ratio_WA);

std::uint32_t Is_Perception_Enemy_WA(void* self,void* target) {
    auto* owner=static_cast<Perception_Owner_WA*>(self);auto* object=static_cast<Perception_Object_WA*>(target);
    // signature from call site 1403f18eb: RCX target, EDX=3; RAX behavior, slot 2.
    using GetBehavior=void*(*)(void*,std::uint32_t);
    void* behavior=(*reinterpret_cast<GetBehavior**>(target))[2](target,3);
    const auto count=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8b30)(behavior,target);
    auto* player=owner->Player;
    if(count!=0) {
        // signature from call site 1403f190d: RCX behavior; RAX value, slot 19.
        using GetValue=void*(*)(void*);
        void* value=(*reinterpret_cast<GetValue**>(behavior))[19](behavior);
        return !leaf::Global_Lookup_Flag_And_Positive_Entry(value,player->Id);
    }
    if(player->Global_Evaluator) {
        auto* link=static_cast<Perception_Evaluator_Link_WA*>(Find_Current_Global_Child_ST(player->Global_Evaluator,0));void* evaluator=link->Evaluator;
        Perception_Context_WA context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(evaluator));
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),object->State->Id);context.Subject=owner->Player;
        auto& parameters=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Enemy);
        Perception_Reset_WA(parameters);Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
        Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>());Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43cfc>());
        Perception_Bindings_WA bindings;Perception_Init_Inline_Bindings_WA(bindings);Perception_Set_Parameters_WA(bindings,&context,parameters);
        double value=0.0;const auto result=Evaluate_Next_Token_OK(evaluator,&bindings,&value);
        const std::uint32_t enemy=((result&0xff)==0 || value!=0.0)?1u:0u;
        Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);return enemy;
    }
    if((reimpl::original<std::uint32_t(*)(void*)>(0x1403f8b70)(behavior)&0x10)!=0) {
        auto* objects=static_cast<Perception_Dynamic_WA*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(target));
        for(std::int32_t i=0;i<objects->Count;++i) {
            void* value=Get_Cached_Owner_Value_KR(objects->Objects[i]);
            if(!leaf::Flag_Clear_And_Value_Positive_Entry(value,owner->Player))return 1;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1403f18c0,leaf::Is_Perception_Enemy_WA);

double Evaluate_Object_Mode_Perception_WA(void* self,void* object,std::uint64_t payload,std::uint8_t special) {
    if(!self)return 0.0;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t mode_id;
    if(mode) {
        // signature from call site 1405f287b: RCX mode plus untouched entry RDX object, R8 payload and R9B special; EAX mode id, slot 28.
        using ModeId=std::int32_t(*)(void*,void*,std::uint64_t,std::uint8_t);mode_id=(*reinterpret_cast<ModeId**>(mode))[28](mode,object,payload,special);
    } else mode_id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* link=static_cast<Perception_Evaluator_Link_WA*>(Find_Current_Global_Child_ST(self,mode_id));void* evaluator=link->Evaluator;
    Perception_Context_WA context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(evaluator));
    // signature from call site 1405f28a1: RCX object; RAX alias pointer, slot 5.
    using GetObject=void*(*)(void*);
    void* alias=(*reinterpret_cast<GetObject**>(object))[5](object);
    Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),alias);
    context.Subject=static_cast<Perception_Owner_WA*>(self)->Subject;
    auto& parameters=engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Object_Mode);
    Perception_Reset_WA(parameters);Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
    // signature from call sites 1405f2945 / 1405f29b4: RCX object;
    // RAX nullable object, slot 6. Preserve the repeated query on the false path.
    if(special && (*reinterpret_cast<GetObject**>(object))[6](object)) {
        Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e08>());
        Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e18>());
    } else if((*reinterpret_cast<GetObject**>(object))[6](object)) {
        Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
    } else Perception_Push_WA(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e18>());
    Perception_Bindings_WA bindings;Perception_Init_Inline_Bindings_WA(bindings);Perception_Set_Parameters_WA(bindings,&context,parameters);
    if(payload) {double bits;std::memcpy(&bits,&payload,sizeof(bits));Add_Weighted_Lua_Value_TO(&bindings,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),bits);}
    double value=0.0;Evaluate_Next_Token_OK(evaluator,&bindings,&value);
    Destroy_Perception_Bindings_VT(&bindings);Perception_Destroy_Context_WA(context);return value;
}
REIMPL_REPLACE(0x1405f2820,leaf::Evaluate_Object_Mode_Perception_WA);
}
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/behaviors/simple_j/planetary_behavior.hpp"
#include <cstdarg>
#include <cstring>
#include <string>

namespace {
// Original class names unknown. Fields below follow 1401c53c0's XML font parser.
struct Font_Config_Large_WA {
    std::uint8_t Pad00[0x20]; void* Font;
    std::int32_t Height; float Top[4]; float Bottom[4];
    std::uint8_t Emboss, Outline; std::uint8_t Pad4e[2]; float Stretch; std::int32_t Padding;
};
static_assert(offsetof(Font_Config_Large_WA,Font)==0x20);
static_assert(offsetof(Font_Config_Large_WA,Height)==0x28);
static_assert(offsetof(Font_Config_Large_WA,Top)==0x2c);
static_assert(offsetof(Font_Config_Large_WA,Bottom)==0x3c);
static_assert(offsetof(Font_Config_Large_WA,Emboss)==0x4c);
static_assert(offsetof(Font_Config_Large_WA,Outline)==0x4d);
static_assert(offsetof(Font_Config_Large_WA,Stretch)==0x50);
static_assert(offsetof(Font_Config_Large_WA,Padding)==0x54);
struct Loaded_Font_Large_WA { std::uint8_t Pad00[0x88]; std::int32_t Padding; };
static_assert(offsetof(Loaded_Font_Large_WA,Padding)==0x88);
struct Type_Radius_Large_WA { std::uint8_t Pad00[0x1a00]; float Radius; };
static_assert(offsetof(Type_Radius_Large_WA,Radius)==0x1a00);
// GameObjectClass fields accessed by 1404f40c0 and 1404376f0.
struct Unit_Large_WA {
    void** Vtable; std::uint8_t Pad08[0x30]; std::uint8_t Signal_Identity[0x20]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; float Position[3];
    std::uint8_t Pad84[0x34]; void* Planet;
    std::uint8_t Padc0[0x1d8]; Type_Radius_Large_WA* Type;
    std::uint8_t Pad2a0[0x10]; Unit_Large_WA* Linked;
};
static_assert(offsetof(Unit_Large_WA,Vtable)==0);
static_assert(offsetof(Unit_Large_WA,Signal_Identity)==0x38);
static_assert(offsetof(Unit_Large_WA,Owner)==0x58);
static_assert(offsetof(Unit_Large_WA,Position)==0x78);
static_assert(offsetof(Unit_Large_WA,Planet)==0xb8);
static_assert(offsetof(Unit_Large_WA,Type)==0x298);
static_assert(offsetof(Unit_Large_WA,Linked)==0x2b0);
using Units_Large_WA=DynamicVectorClass<Unit_Large_WA*>;
struct Mode_Query_Large_WA { std::uint8_t Pad00[0x18]; void* Objects; };
static_assert(offsetof(Mode_Query_Large_WA,Objects)==0x18);
// SignalDataClass and AbilitySignalDataClass, RTTI 14085b900 / 140866188.
struct Ability_Signal_Large_WA { void* Vtable; std::int32_t Ability; };
static_assert(offsetof(Ability_Signal_Large_WA,Vtable)==0);
static_assert(offsetof(Ability_Signal_Large_WA,Ability)==8);
struct Story_Entry_Large_WA { std::uint8_t Pad00[0x660]; std::uint8_t Enabled; };
static_assert(offsetof(Story_Entry_Large_WA,Enabled)==0x660);
struct Story_Node_Large_WA { Story_Node_Large_WA* Next; void* Prev; std::uint64_t Key; Story_Entry_Large_WA* Story; };
static_assert(offsetof(Story_Node_Large_WA,Next)==0);
static_assert(offsetof(Story_Node_Large_WA,Story)==0x18);
struct Delayed_Story_Large_WA {
    std::int32_t Event; std::uint8_t Pad04[4]; void* Player; const char* First; void* Second; game_stl::String Text;
};
static_assert(offsetof(Delayed_Story_Large_WA,Event)==0);
static_assert(offsetof(Delayed_Story_Large_WA,Player)==8);
static_assert(offsetof(Delayed_Story_Large_WA,First)==0x10);
static_assert(offsetof(Delayed_Story_Large_WA,Second)==0x18);
static_assert(offsetof(Delayed_Story_Large_WA,Text)==0x20);
static_assert(sizeof(Delayed_Story_Large_WA)==0x40);
struct Story_Owner_Large_WA {
    std::uint8_t Pad00[0x40]; void* Mode;
    std::uint8_t Pad48[0x20]; Story_Node_Large_WA* Stories;
    std::uint8_t Pad70[0x30]; DynamicVectorClass<Delayed_Story_Large_WA*> Delayed;
};
static_assert(offsetof(Story_Owner_Large_WA,Mode)==0x40);
static_assert(offsetof(Story_Owner_Large_WA,Stories)==0x68);
static_assert(offsetof(Story_Owner_Large_WA,Delayed)==0xa0);
struct Lua_Thread_Large_WA { void* State; std::uint8_t Pad08[8]; game_stl::String Name; std::uint8_t Pad30[0x10]; };
static_assert(offsetof(Lua_Thread_Large_WA,State)==0);
static_assert(offsetof(Lua_Thread_Large_WA,Name)==0x10);
static_assert(sizeof(Lua_Thread_Large_WA)==0x40);
struct Lua_Script_Large_WA { std::uint8_t Pad00[0x40]; Lua_Thread_Large_WA* Threads; std::uint8_t Pad48[0x10]; void* Main; std::int32_t Thread; std::uint8_t Pad64[4]; game_stl::String Name; };
static_assert(offsetof(Lua_Script_Large_WA,Threads)==0x40);
static_assert(offsetof(Lua_Script_Large_WA,Main)==0x58);
static_assert(offsetof(Lua_Script_Large_WA,Thread)==0x60);
static_assert(offsetof(Lua_Script_Large_WA,Name)==0x68);
void Detach_Large_WA(void* behavior,void* sender) {static_cast<PlanetaryBehaviorClass*>(behavior)->PlanetaryBehaviorClass::Detach_Listed_Sender(sender);}
void* Owner_Large_WA(std::int32_t id) {return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
}
namespace leaf {
std::uint32_t Parse_Font_Attributes_WA(void*,void* cursor,void* output) {
    auto* config=static_cast<Font_Config_Large_WA*>(output);
    game_stl::String key{},name{};game_stl::Construct_Empty(&key);game_stl::Construct_Empty(&name);
    bool okay=false;
    for (;;) {
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&key)))<0)break;
        auto equals=[&](const char* text,std::size_t size){return key.Size==size&&std::memcmp(key.c_str(),text,size)==0;};
        if(equals("Name",4)) {
            if(static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&name)))<0)break;
        } else {
            enum Field {Size,Top,Bottom,Emboss,Outline,Stretch,Padding,Unknown};
            Field field=equals("Size",4)?Size:equals("Top_Color",9)?Top:equals("Bottom_Color",12)?Bottom:equals("Emboss",6)?Emboss:equals("Outline",7)?Outline:equals("Stretch_Factor",14)?Stretch:equals("Character_Padding",17)?Padding:Unknown;
            if(field==Unknown)break;
            game_stl::String value{};game_stl::Construct_Empty(&value);
            bool parsed=static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&value)))>=0;
            if(parsed) {
                auto integer=[](const char* s){return foundation::Parse_Integer(s);};
                if(field==Size)config->Height=integer(value.c_str());
                else if(field==Padding)config->Padding=integer(value.c_str());
                else if(field==Stretch)config->Stretch=static_cast<float>(std::atof(value.c_str()));
                else if(field==Emboss||field==Outline) {
                    auto compare=[](const char* a,const char* b){return foundation::Compare_Case_Insensitive(a,b);};
                    const bool yes=compare(value.c_str(),"Y")==0||compare(value.c_str(),"Yes")==0;
                    if(field==Emboss){config->Emboss=static_cast<std::uint8_t>(yes);if(yes)config->Outline=0;}
                    else {config->Outline=static_cast<std::uint8_t>(yes);if(yes)config->Emboss=0;}
                } else {
                    parsed=engine::graphics::Parse_Font_Color(value.c_str(),field==Top?config->Top:config->Bottom);
                }
            }
            game_stl::Tidy(&value);if(!parsed)break;
        }
        if(static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor))<0){
            config->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,config->Height,0,0,0,config->Stretch);
            static_cast<Loaded_Font_Large_WA*>(config->Font)->Padding=config->Padding;okay=true;break;
        }
    }
    game_stl::Tidy(&name);game_stl::Tidy(&key);return okay?1u:0u;
}
REIMPL_REPLACE(0x1401c53c0,leaf::Parse_Font_Attributes_WA);

void Detach_Unit_Effects_In_Radius_WA(void*,void* source,void* target) {
    auto* from=static_cast<Unit_Large_WA*>(source);auto* at=static_cast<Unit_Large_WA*>(target);
    if(!from||!at||!at->Planet)return;
    // signature from call site 1404f4109: RCX target, EDX=3; RAX behavior pointer.
    void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(at->Vtable[2])(at,3);
    if(!behavior)return;
    auto* related=static_cast<Units_Large_WA*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(from))));if(!related)return;
    float radius=from->Type->Radius;
    const auto count=related->ActiveCount;auto** const items=related->Vector;
    for(std::int32_t i=0;i<count;++i)if(items[i]) {float other=items[i]->Type->Radius;if(!(radius>other))radius=other;}
    if(!(radius>0.0f)){
        Detach_Large_WA(behavior,from);
        for(std::int32_t i=0;i<related->ActiveCount;++i)if(related->Vector[i])Detach_Large_WA(behavior,related->Vector[i]);
        Notify_Owner_Visibility_VR(at,Owner_Large_WA(from->Owner));return;
    }
    float center[3]={at->Position[0],at->Position[1],at->Position[2]};
    auto* query=static_cast<Mode_Query_Large_WA*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* neighbors=static_cast<Units_Large_WA*>(Filter_Objects_KX(query->Objects,3,-1,-1,center,radius,0x7fffffff,-1));
    if(!neighbors)return;
    auto detach_near=[&](void* sender,double distance){
        const double squared=distance*distance;
        for(std::int32_t i=0;i<neighbors->ActiveCount;++i){auto* object=neighbors->Vector[i];if(!object)continue;
            float point[3]={at->Position[0],at->Position[1],at->Position[2]};
            if(!(gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(object),point)>squared)) {
                // signature from call sites 1404f4385 / 1404f4475: RCX object, EDX=3; pointer result.
                auto* b=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,3);if(b)Detach_Large_WA(b,sender);
            }
        }
    };
    detach_near(from,static_cast<double>(from->Type->Radius));
    for(std::int32_t i=0;i<related->ActiveCount;++i){auto* object=related->Vector[i];if(!object)continue;if(object->Type->Radius==0.0f)Detach_Large_WA(behavior,object);else detach_near(object,static_cast<double>(object->Type->Radius));}
    for(std::int32_t i=0;i<neighbors->ActiveCount;++i)if(neighbors->Vector[i])Notify_Owner_Visibility_VR(neighbors->Vector[i],Owner_Large_WA(from->Owner));
}
REIMPL_REPLACE(0x1404f40c0,leaf::Detach_Unit_Effects_In_Radius_WA);

void Notify_Speech_Finished_WA(void* self,void* input) {
    auto* owner=static_cast<Story_Owner_Large_WA*>(self);auto* names=static_cast<DynamicVectorClass<game_stl::String>*>(input);
    for(std::int32_t i=0;i<names->ActiveCount;++i){
        auto& source=names->Vector[i];const char* text=source.c_str();game_stl::String copy{};
        if(source.Size<16){std::memcpy(copy.Buffer,text,16);copy.Size=source.Size;copy.Capacity=15;}
        else {copy.Capacity=source.Size|15;if(copy.Capacity>0x7fffffffffffffffULL)copy.Capacity=0x7fffffffffffffffULL;copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1));std::memmove(copy.Pointer,text,source.Size+1);copy.Size=source.Size;}
        const char* name=copy.c_str();if(name){
            char speech[256];char* dst=speech;const char* src=name;do{*dst++=*src;}while(*src++);
            Story_Log_Printf_NL("- Speech done - %s\015\012",name);
            engine::story::Post(owner,0x1e,nullptr,speech,nullptr);
            char key[128];Format_Narrow_Unbounded_Flagged_IY(key,"TEXT_SPEECH_%s",name);Remove_Named_Text_VT(engine::ui::Command_Bar_At<void,0x140b27f60>(),key);
        }
        if(copy.Capacity>=16)game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);
    }
}
REIMPL_REPLACE(0x14032e290,leaf::Notify_Speech_Finished_WA);

void Cancel_Enabled_Unit_Abilities_WA(void*,void* input) {
    auto* object=static_cast<Unit_Large_WA*>(input);DynamicVectorClass<void*> objects{};
    // Initialize_Object_Command_BU copies the single object's ID synchronously.
    // The view borrows the local pointer and needs no heap storage or cleanup.
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    objects.Vector=&input;
    objects.VectorMax=objects.ActiveCount=1;
    auto* linked=gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))?object->Linked:object;
    if(object->Type){Ability_Signal_Large_WA signal{};engine::production::Install_Ability_Signal_Table(&signal);
        for(std::int32_t ability=0;ability<0x4d;++ability){if(!Has_Unit_Ability_VO(object,ability)||!Is_Unit_Ability_Enabled_VU(object,ability,1)||!engine::ability::Flag28(engine::ability::Table_As<void>(),ability))continue;
            void* command=game_stl::Game_New(0x268);if(command){command=Construct_SetUnitAbilityModeEvent_Entry(command,0);if(command){
                // signature from call site 140437814: RCX command; RDX is only the vtable scratch, result ignored.
                reinterpret_cast<void(*)(void*)>((*static_cast<void***>(command))[0])(command);
            }}
            float position[3]={0,0,0};Initialize_Object_Command_BU(command,&objects,static_cast<std::uint32_t>(ability),static_cast<std::uint32_t>(object->Owner),position,1,0x3fffff);
            // signature from call site 140437852: RCX command is the only defined argument.
            reinterpret_cast<void(*)(void*)>((*static_cast<void***>(command))[4])(command);
            signal.Ability=ability;
            void* singleton=engine::signals::Get_Dispatcher();
            Dispatch_Optional_Signal_UB(singleton,linked?static_cast<void*>(&linked->Signal_Identity):nullptr,0x2b,reinterpret_cast<std::uintptr_t>(&signal));
            // signature from call site 1404378e3: RCX command, no other defined argument; return ignored.
            reinterpret_cast<void(*)(void*)>((*static_cast<void***>(command))[1])(command);
        }
    }
}
REIMPL_REPLACE(0x1404376f0,leaf::Cancel_Enabled_Unit_Abilities_WA);

void Lua_Warning_WA(void* self,const char* format,...) {
    if(format && engine::verbose::Enabled())
        engine::verbose::Log("lua warning", "%s | %s", self ? static_cast<Lua_Script_Large_WA*>(self)->Name.c_str() : "(no script)", format);
    if(!format||!engine::lua::Callbacks().Warning)return;
    va_list arguments;va_start(arguments,format);char message[1032];
    auto* options=(&foundation::formatting::Printf_Options());
    foundation::formatting::Narrow(*options|1,message,0x3ff,format,nullptr,arguments);va_end(arguments);
    game_stl::String text{};text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(0x2010));text.Capacity=0x200f;text.Size=0;text.Pointer[0]=0;
    engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
    auto* script=static_cast<Lua_Script_Large_WA*>(self);void* state;
    // signature from call sites 14024871e / 140248735 / 14024877b: RCX text; other argument registers are volatile leftovers.
    if(script->Thread==-1||!script->Threads[script->Thread].State){(engine::lua::Callbacks().Warning)("LuaScriptThread: Main State");state=script->Main;}
    else {const auto index=script->Thread;Format_String_UA(&text,"LuaScriptThread: %s",script->Threads[index].Name.c_str());(engine::lua::Callbacks().Warning)(text.c_str());state=script->Threads[index].State;}
    Print_Lua_Callstack_UR(state,1);
    Format_String_UA(&text,"LuaScript: \"%s\", Warning: %s",script->Name.c_str(),message);
    // The thread or stack listener can replace or unregister itself.
    if(auto warning=engine::lua::Callbacks().Warning)warning(text.c_str());
    game_stl::String newline{};game_stl::Construct_Empty(&newline);newline.Size=1;newline.Buffer[0]='\n';
    if(text.Capacity-text.Size>=1){auto* data=const_cast<char*>(text.c_str());const auto old=text.Size++;data[old]='\n';data[old+1]=0;}
    else {Grow_String_Append_SW(&text,1,0,newline.c_str(),1);game_stl::Tidy(&newline);}
    Send_Debugger_Output_TA(&text,0);
    });
}
REIMPL_REPLACE(0x140248620,leaf::Lua_Warning_WA);
}
#include "game/foundation/identity_map.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstring>

namespace {
// Original class names unknown. Layouts follow the field loads in the eight
// routines below; the vtable-only views are used with call-site signatures.
struct Reference_WA_R { void** Table; };
static_assert(offsetof(Reference_WA_R, Table)==0);
struct Region_WA_R { std::uint8_t Pad[0x10]; game_stl::String Name; };
static_assert(offsetof(Region_WA_R,Name)==0x10);
struct Names_WA_R { std::uint8_t Pad[0x88]; std::int32_t Highest; };
static_assert(offsetof(Names_WA_R,Highest)==0x88);
struct Location_System_WA_R {
    std::uint8_t Pad[0x28]; void* Owner;
    std::uint8_t Pad30[0xb0]; game_stl::Vector<void*> References;
    foundation::IdentityMap Map;
};
static_assert(offsetof(Location_System_WA_R,Owner)==0x28);
static_assert(offsetof(Location_System_WA_R,References)==0xe0);
static_assert(offsetof(Location_System_WA_R,Map)==0xf8);
struct Script_Arguments_WA_R { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Script_Arguments_WA_R,First)==0x10);
static_assert(offsetof(Script_Arguments_WA_R,Last)==0x18);
struct Mode_WA_R { void** Table; std::uint8_t Pad[0x10]; void* Registry; };
static_assert(offsetof(Mode_WA_R,Table)==0);
static_assert(offsetof(Mode_WA_R,Registry)==0x18);
struct Ability_WA_R {
    std::uint8_t Pad[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x144]; std::int32_t Index;
};
static_assert(offsetof(Ability_WA_R,Name)==0x18);
static_assert(offsetof(Ability_WA_R,Index)==0x17c);
struct Type_Name_WA_R { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_Name_WA_R,Name)==0xf8);
struct Typed_Object_WA_R { std::uint8_t Pad[0x298]; Type_Name_WA_R* Type; };
static_assert(offsetof(Typed_Object_WA_R,Type)==0x298);
struct Player_Name_WA_R { std::uint8_t Pad[0x28]; game_stl::WString Name; };
static_assert(offsetof(Player_Name_WA_R,Name)==0x28);
struct Type_Node_WA_R { Type_Node_WA_R* Next; Type_Node_WA_R* Prev; void* Value; };
static_assert(offsetof(Type_Node_WA_R,Next)==0);
static_assert(offsetof(Type_Node_WA_R,Prev)==8);
static_assert(offsetof(Type_Node_WA_R,Value)==0x10);
struct Type_List_WA_R { Type_Node_WA_R* Head; std::uint64_t Count; };
static_assert(offsetof(Type_List_WA_R,Head)==0);
static_assert(offsetof(Type_List_WA_R,Count)==8);
static_assert(offsetof(Type_List_WA_R,Head)==0);
static_assert(offsetof(Type_List_WA_R,Count)==8);
struct Key_Record_WA_R { std::uint64_t Words[4]; };
static_assert(sizeof(Key_Record_WA_R)==0x20);
struct Effect_Manager_WA_R { void** Table; std::int32_t References; };
static_assert(offsetof(Effect_Manager_WA_R,Table)==0);
static_assert(offsetof(Effect_Manager_WA_R,References)==8);
struct Effect_WA_R { void** Table; std::uint8_t Pad8[8]; std::uint8_t Membership[0x58]; void* Effect; };
static_assert(offsetof(Effect_WA_R,Table)==0);
static_assert(offsetof(Effect_WA_R,Membership)==0x10);
static_assert(offsetof(Effect_WA_R,Effect)==0x68);
struct Ability_Id_WA_R { std::uint8_t Pad[0x18]; std::int32_t Id; };
static_assert(offsetof(Ability_Id_WA_R,Id)==0x18);
struct Ability_Cost_WA_R {
    std::uint8_t Pad[0x1ab0]; game_stl::Vector<Ability_Id_WA_R*> Abilities;
    std::uint8_t Pad1ac8[0x530]; float Cost;
};
static_assert(offsetof(Ability_Cost_WA_R,Abilities)==0x1ab0);
static_assert(offsetof(Ability_Cost_WA_R,Cost)==0x1ff8);
struct Ability_Override_WA_R { std::uint8_t Pad[0x1b4]; float Cost; };
static_assert(offsetof(Ability_Override_WA_R,Cost)==0x1b4);
struct Mask_Node_WA_R { Mask_Node_WA_R* Next; Mask_Node_WA_R* Prev; void* Value; std::uint32_t Mask; };
static_assert(offsetof(Mask_Node_WA_R,Next)==0);
static_assert(offsetof(Mask_Node_WA_R,Value)==0x10);
static_assert(offsetof(Mask_Node_WA_R,Mask)==0x18);
struct Mask_Owner_WA_R { std::uint8_t Pad[0x118]; Mask_Node_WA_R* Head; };
static_assert(offsetof(Mask_Owner_WA_R,Head)==0x118);
struct Locked_Texture_WA_R { std::uint64_t Unused; void* Pixels; };
static_assert(offsetof(Locked_Texture_WA_R,Pixels)==8);
struct Minimap_WA_R {
    std::uint8_t Pad[0xd0]; void* Texture;
    std::uint8_t Padd8[0x10]; std::int32_t Width; std::int32_t Height;
    std::uint8_t Padf0[0x380]; Locked_Texture_WA_R* Locked;
    std::uint8_t Pad478[0x3d]; std::uint8_t Software;
    std::uint8_t Pad4b6[2]; void* Pixels;
};
static_assert(offsetof(Minimap_WA_R,Texture)==0xd0);
static_assert(offsetof(Minimap_WA_R,Width)==0xe8);
static_assert(offsetof(Minimap_WA_R,Height)==0xec);
static_assert(offsetof(Minimap_WA_R,Locked)==0x470);
static_assert(offsetof(Minimap_WA_R,Software)==0x4b5);
static_assert(offsetof(Minimap_WA_R,Pixels)==0x4b8);
struct Guard_TLS_WA_R { std::uint8_t Padding[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Guard_TLS_WA_R,Epoch)==0xd4);
void Enter_Remaining_Guard_WA(std::uintptr_t address,std::uintptr_t destroy) {
    auto* blocks=reinterpret_cast<Guard_TLS_WA_R* const*>(__readgsqword(0x58));
    auto* thread=blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    auto* guard=reimpl::at<std::int32_t>(address);
    if(*guard>thread->Epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destroy));
            reimpl::call<void>(0x140769ff4,guard);
        }
    }
}
template<typename Fn> Fn Remaining_Slot_WA(void* object,std::size_t slot) {
    return reinterpret_cast<Fn>(static_cast<Reference_WA_R*>(object)->Table[slot]);
}
}
namespace leaf {
void Rebuild_Region_Targets_WA(void* self) {
    auto* owner=static_cast<Location_System_WA_R*>(self);
    void* mode=Find_Global_Child_SF(owner->Owner);
    if(!mode)return;
    // signature from call site 1406b8da6: RCX receiver; EAX mode id.
    if(Remaining_Slot_WA<std::int32_t(*)(void*)>(mode,28)(mode)!=1)return;
    foundation::clear_identity_map(&owner->Map);
    // signature from call sites 1406b8ddc/1406b8f98: RCX receiver; EAX count.
    for(std::int32_t i=0;i<Remaining_Slot_WA<std::int32_t(*)(void*)>(mode,49)(mode);++i) {
        // signature from call site 1406b8e08: RCX receiver, EDX index; RAX region.
        void* region=Remaining_Slot_WA<void*(*)(void*,std::int32_t)>(mode,50)(mode,i);
        const auto* source=static_cast<Region_WA_R*>(region)->Name.c_str();
        game_stl::String name;game_stl::Construct_Empty(&name);
        Assign_String_TA(&name,source,std::strlen(source));
        std::int32_t id=-1;
        void* names=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // signature from call site 1406b8e75: RCX receiver, RDX string, R8 output; AL tested.
        if(!Remaining_Slot_WA<bool(*)(void*,const void*,std::int32_t*)>(names,4)(names,&name,&id)) {
            names=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
            id=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<Names_WA_R*>(names)->Highest)+1);
            Register_Enum_Name_VU(names,id,&name);
        }
        void* evaluator=Create_Land_Location_Evaluator_CX(region);
        Insert_Perception_Value_QQ(owner,static_cast<std::uint32_t>(id),evaluator);
        void* target=Create_Region_Target_Location_QM(owner,region,id);
        foundation::IdentityNode* result[2];
        Insert_Identity_Zero_QP(&owner->Map,result,&region);
        result[0]->value=reinterpret_cast<std::uint64_t>(target);
        // signature from call site 1406b8f09: RCX target, RDX holds vtable scratch.
        if(target)Remaining_Slot_WA<void(*)(void*)>(target,0)(target);
        auto* last=owner->References.Last;
        if(last==owner->References.End)Insert_Reference_SV(&owner->References,last,&target);
        else {
            *last=target;
            // signature from call site 1406b8f29: RCX target and RDX vector last remain defined.
            if(target)Remaining_Slot_WA<void(*)(void*,void*)>(target,0)(target,last);
            ++owner->References.Last;
        }
        // signature from call site 1406b8f54: RCX target; result ignored.
        if(target)Remaining_Slot_WA<void(*)(void*)>(target,1)(target);
        game_stl::Tidy(&name);
    }
}
REIMPL_REPLACE(0x1406b8d80,leaf::Rebuild_Region_Targets_WA);
void Collect_Static_Colliders_WA(void* script,void* arguments,void* output) {
    auto* args=static_cast<Script_Arguments_WA_R*>(arguments);
    const auto bytes=reinterpret_cast<std::uintptr_t>(args->Last)-reinterpret_cast<std::uintptr_t>(args->First);
    if((bytes&~std::uintptr_t{7})!=8) {
        // The original leaves incoming R8 (output) defined for this variadic call.
        Script_Error_VR(script,"Get_Static_Colliders -- invalid number of parameters.  Expected 1, got %d.",output);return;
    }
    float position[4];
    if(!Resolve_Wrapper_Position_PU(*args->First,position,nullptr)) {
        Script_Error_VR(script,"Get_Static_Colliders -- invalid type for parameter 1.  Expected something that can define a position.");return;
    }
    float point[2]={position[0],position[1]};
    auto* mode=*engine::modes::Manager_Field<Mode_WA_R*,0x38>();
    if(!mode)return;
    // Both native slot71 calls define only RCX=this; other registers are incidental.
    if(!Remaining_Slot_WA<void*(*)(void*)>(mode,71)(mode)) {
        Script_Error_VR(script,"Get_Static_Colliders -- function is nor supported in this game mode.");return;
    }
    auto* ids=&collision::Static_Query_Ids();
    ids->Last=ids->First;
    Collect_Matching_Mask_Ids_TZ(Remaining_Slot_WA<void*(*)(void*)>(mode,71)(mode),8,ids);
    auto* out=static_cast<game_stl::Vector<std::uint64_t>*>(output);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<ids->size();++i) {
        auto* current=*engine::modes::Manager_Field<Mode_WA_R*,0x38>();
        void* object=collision::Find_Object_By_Id(current->Registry,ids->First[i]);
        if(object) {
            alignas(8) std::uint8_t bounds[0x20];
            Construct_Rotated_Bounds_KR(object,bounds);
            if(Oriented_Rect_Contains_Point_BV(bounds,point)) {
                std::uint64_t value=reinterpret_cast<std::uint64_t>(object);
                if(out->Last==out->End)Insert_Qword_Vector_TB(out,out->Last,&value);
                else *out->Last++=value;
            }
        }
    }
}
REIMPL_REPLACE(0x1406a4ef0,leaf::Collect_Static_Colliders_WA);
std::uint32_t Remove_Type_Effects_WA(void* self,void* object,void* player) {
    if(!object||!player)return 0;
    Type_List_WA_R list;list.Count=0;
    list.Head=static_cast<Type_Node_WA_R*>(game_stl::Game_New(0x18));
    list.Head->Next=list.Head;list.Head->Prev=list.Head;
    std::int32_t removed=0;
    if(Gather_Allowed_Types_VR(self,&list,object)) {
        for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) {
            void* type=node->Value;
            if(type) {
                void* records=Find_Second_U64_Value_Slot_CV(player,reinterpret_cast<std::uint64_t>(type));
                if(records) {
                    Key_Record_WA_R key;
                    void* keyptr=Init_Object_Key_From_Name(self,&key,object,0);
                    bool result=Remove_Matching_Keys_TZ(records,keyptr,&static_cast<Ability_WA_R*>(self)->Index);
                    Clear_Object_Key_Record(&key);
                    if(result==true) {
                        ++removed;
                        Debug_Printf_RZ(
                            "%s has REMOVED its %s effect for object type %s from player %S.\n",static_cast<Typed_Object_WA_R*>(object)->Type->Name.c_str(),
                            static_cast<Ability_WA_R*>(self)->Name.c_str(),static_cast<Type_Name_WA_R*>(type)->Name.c_str(),
                            static_cast<Player_Name_WA_R*>(player)->Name.c_str());
                    }
                }
            }
        }
    }
    list.Head->Prev->Next=nullptr;
    auto* node=list.Head->Next;
    while(node) { auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next; }
    game_stl::Game_Delete(list.Head,0x18);
    return removed>0?1u:0u;
}
REIMPL_REPLACE(0x14070ad80,leaf::Remove_Type_Effects_WA);
void Refresh_Credits_Balance_WA() {
    Enter_Remaining_Guard_WA(0x140a62228,0x1407ea210);
    auto* balance=reimpl::at<game_stl::WString>(0x140a11e00);
    if(!Format_Localized_Integer_TG(*reimpl::at<std::int32_t>(0x140a62218),balance))return;
    game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    auto* translated=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SKIRMISH_BUY_UNITS_CREDITS_BALANCE"));
    if(&text!=translated)Assign_Wide_Text_TC(&text,translated->c_str(),translated->Size);
    Append_WString_ST(&text,L" ",1);
    Append_WString_ST(&text,balance->c_str(),balance->Size);
    game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));name.Size=0x23;name.Capacity=0x2f;
    std::memcpy(name.Pointer,"IDC_SKIRMISH_BUY_UNITS_CREDITS_TEXT\000",0x24);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name),&text);
    game_stl::Tidy(&name);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400f03f0,leaf::Refresh_Credits_Balance_WA);
float Get_Ability_Cost_WA(void* self,std::uint32_t category,void* object) {
    auto* data=static_cast<Ability_Cost_WA_R*>(self);
    float factor=(1.0f);
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t kind;
    // signature from call site 1403748cc: RCX mode, incoming EDX category and
    // R8 object remain defined at this first call; EAX mode kind.
    if(mode)kind=Remaining_Slot_WA<std::int32_t(*)(void*,std::uint32_t,void*)>(mode,28)(mode,category,object);
    else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind==1)factor-=Category_Setting_Float_QK(static_cast<void*>(&engine::graphics::Weather_System()),category,object);
    if(object)for(std::int32_t i=0;i<2;++i) {
        std::int32_t id=0;
        auto count=data->Abilities.Last-data->Abilities.First;
        if(count!=0&&i<static_cast<std::int32_t>(count)&&data->Abilities.First[i])id=data->Abilities.First[i]->Id;
        if(Is_Unit_Ability_Enabled_VU(object,id,1)) {
            auto* ability=static_cast<Ability_Override_WA_R*>(Scan_Records_From_Index_Entry(object,id));
            if(ability&&ability->Cost>0.0f)return ability->Cost;
        }
    }
    factor*=data->Cost;
    return factor+data->Cost;
}
REIMPL_REPLACE(0x140374890,leaf::Get_Ability_Cost_WA);
void* Collect_Masked_Sorted_Values_WA(void* self,std::uint32_t mask) {
    Enter_Remaining_Guard_WA(0x140b39550,0x1407f5660);
    auto* values=reimpl::at<game_stl::Vector<void*>>(0x140b39538);
    if(values->Last!=values->First)values->Last=values->First;
    auto* owner=static_cast<Mask_Owner_WA_R*>(self);
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next)if(node->Mask&mask) {
        if(values->Last==values->End)Insert_Qword_Vector_TB(values,values->Last,reinterpret_cast<const std::uint64_t*>(&node->Value));
        else *values->Last++=node->Value;
    }
    auto predicate=reinterpret_cast<bool(*)(const void*,const void*)>(reimpl::at<void>(0x1405a9bb0));
    Sort_Pointers_By_Callback_VP(values->First,values->Last,values->Last-values->First,predicate);
    return values;
}
REIMPL_REPLACE(0x1405a8fd0,leaf::Collect_Masked_Sorted_Values_WA);
std::uintptr_t Clear_Minimap_Pixels_WA(void* self) {
    auto* map=static_cast<Minimap_WA_R*>(self);
    // IAT 1407fd358 is KERNEL32!GetCurrentThreadId.
    const auto thread=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>()&&*engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return thread;
    auto bytes=[map]() {
        std::uint32_t value=static_cast<std::uint32_t>(map->Height)*static_cast<std::uint32_t>(map->Width)*4u;
        return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(value)));
    };
    if(!Ensure_Minimap_Textures_VU(map,map->Width,map->Height,0)) {
        map->Software=1;
        if(map->Pixels)game_stl::Game_Delete(map->Pixels,0);
        map->Pixels=reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes());
        return reinterpret_cast<std::uintptr_t>(foundation::Fill_Bytes(map->Pixels,0,bytes()));
    }
    const auto locked=Lock_2D_Texture_NA(map->Texture,nullptr,reinterpret_cast<void**>(&map->Locked));
    if(map->Locked) {
        foundation::Fill_Bytes(map->Locked->Pixels,0,bytes());
        const auto result=Unlock_2D_Texture_MG(map->Texture);map->Locked=nullptr;return result;
    }
    return locked;
}
REIMPL_REPLACE(0x140269a30,leaf::Clear_Minimap_Pixels_WA);
}
namespace engine::ai {
bool Galactic_Player_Callback_669110(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Perception_Ratio_WA(p,in,const_cast<double*>(out)))!=0;}
}
