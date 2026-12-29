#include "game/lua/script/space_ambush_status.hpp"
#include "game/lua/script/invasion_status.hpp"
#include "game/lua/script/desire_status.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/lua/script/free_store_movement_status.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/lua/script/formation_status.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/ai/free_store.hpp"
#include "game/lua/script/markup_status.hpp"
#include "game/lua/script/produce_force_status.hpp"
#include "game/ai/task_force.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/production/opportunity_target.hpp"
#include "game/lua/script/fog_reveal.hpp"
#include "game/render/game_scene.hpp"
#include "game/lua/script/discrete_distribution.hpp"
#include "game/lua/script/story_event_wrapper.hpp"
#include "game/lua/script/story_plot_wrapper.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/lua/script/budget_wrapper.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/position_value.hpp"
#include "game/lua/script/find_commands.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/map_value.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/thread_command.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <cstddef>
#include "game/production/construction_record.hpp"
namespace {
struct Type_Record {std::uint64_t Unused;const Type_Record* Parent;};
const Type_Record root_type{0,nullptr};
const Type_Record string_type{0,&root_type};
struct Value {void* Vtable;std::uint32_t References;std::uint32_t Padding;game_stl::String Text;};
static_assert(sizeof(Value)==0x30 && offsetof(Value,Text)==0x10);
std::uint32_t Add_Ref(void* value){return static_cast<RefCountClass*>(value)->RefCountClass::AddRef();}
std::uint32_t Release(void* value){return static_cast<RefCountClass*>(value)->RefCountClass::Release();}
void Destroy(void* value){if(value)engine::lua::Delete_String_Value(value,1);}
int Type_Tag(void*){return 6;}
const void* Type(void*){return &string_type;}
struct Vtable {
    std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);
    void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
    const void*(*Type)(void*);int(*Tag)(void*);
};
static_assert(sizeof(Vtable)==0x30);
Vtable vtable{Add_Ref,Release,engine::lua::Delete_String_Value,Destroy,Type,Type_Tag};
}
const void* engine::lua::String_Type() noexcept{return &string_type;}
const void* engine::lua::Root_Type() noexcept{return &root_type;}
bool engine::lua::Type_Matches(const void* record,std::uintptr_t original_type) noexcept {
    // The common values passed to plan callbacks need no status-type scan.
    if(record==Player_Wrapper_Type())return original_type==0x140a44260;
    if(record==Type_Wrapper_Type())return original_type==0x140a44270;
    if(record==Game_Object_Wrapper_Type())return original_type==0x140a43b18;
    if(record==&string_type)return original_type==0x140a157d0;
    if(record==Function_Int_Type())return original_type==0x140a15810;
    if(record==Function_Type())return original_type==0x140a15820;
    if(record==Number_Type())return original_type==0x140a157c0;
    if(record==Bool_Type())return original_type==0x140a157b0;
    if(record==Table_Type())return original_type==0x140a15790;
    if(record==User_Type())return original_type==0x140a157a0;
    if(record==&root_type)return original_type==0x140b09e30;
    using Store=engine::ai::Free_Store_Kind;
    if(record==engine::ai::Free_Store_Type(Store::Base))return original_type==0x140a2bbb0;
    if(record==engine::ai::Free_Store_Type(Store::Galactic))return original_type==0x140a44458;
    if(record==engine::ai::Free_Store_Type(Store::Space))return original_type==0x140a44468;
    if(record==engine::ai::Free_Store_Type(Store::Land))return original_type==0x140a44478;
    if(record==Markup_Status_Type())return original_type==0x140a445b0;
    if(record==Free_Store_Movement_Status_Type())return original_type==0x140a44a98;
    if(record==Land_Movement_Status_Descriptor(nullptr))return original_type==0x140a44b08;
    if(record==Space_Movement_Status_Type())return original_type==0x140a44ad8;
    if(record==Unit_Movement_Status_Type())return original_type==0x140a44910;
    if(record==Movement_Status_Type())return original_type==0x140a44940;
    if(record==Land_Units_Status_Type())return original_type==0x140a44ac8;
    if(record==Formation_Status_Type())return original_type==0x140a2bf80;
    if(record==Produce_Force_Status_Type())return original_type==0x140a44a30;
    if(record==engine::ai::Task_Force_Type())return original_type==0x140a441e0;
    if(record==engine::ai::Land_Task_Force_Descriptor(nullptr))return original_type==0x140a44a80;
    if(record==engine::ai::Space_Task_Force_Type())return original_type==0x140a44a60;
    if(record==engine::ai::Task_Force_Type(true))return original_type==0x140a44a40;
    if(record==engine::production::Ability_Signal_Type())return original_type==0x140a2bf40;
    if(original_type==0x140a2bf40)return false;
    if(original_type==0x140a2bee0)return record==engine::signals::Visibility_Data_Type();
    if(record==engine::signals::Visibility_Data_Type())return false;
    if(original_type==0x140a2bf30)return record==engine::production::Opportunity_Target_Type();
    if(record==engine::production::Opportunity_Target_Type())return false;
    if(original_type==0x140a2bf00)return record==engine::production::Unit_Damaged_Type();
    if(record==engine::production::Unit_Damaged_Type())return false;
    if(original_type==0x140a2bf20)return record==engine::production::Object_Owner_Change_Type();
    if(record==engine::production::Object_Owner_Change_Type())return false;
    if(original_type==0x140a2ab90)return record==engine::production::Ownership_Change_Type();
    if(record==engine::production::Ownership_Change_Type())return false;
    if(record==engine::production::Reinforcements_Unloaded_Type())return original_type==0x140a2bf10;
    if(record==engine::production::Construction_Type())return original_type==0x140a28920;
    if(record==events::Fleet_Result_Type())return original_type==0x140a2bf70;
    if(record==engine::production::Signal_Data_Type())return original_type==0x140a7e2d8;
    if(record==engine::graphics::Game_Scene_Descriptor())return original_type==0x140b0a170;
    if(record==engine::graphics::Rts_Scene_Descriptor())return original_type==0x140a16d20;
    if(record==Land_Reinforcement_Status_Type())return original_type==0x140a44650;
    if(record==Space_Reinforcement_Status_Type())return original_type==0x140a44aa8;
    if(record==Story_Event_Wrapper_Type())return original_type==0x140a44b28;
    if(record==Story_Plot_Wrapper_Type())return original_type==0x140a44ab8;
    if(record==Target_Wrapper_Type())return original_type==0x140a44280;
    if(record==Distribution_Type())return original_type==0x140a446e0;
    if(record==Weighted_Type_List_Type())return original_type==0x140a44448;
    if(record==Budget_Status_Type())return original_type==0x140a44980;
    if(record==Budget_Wrapper_Type())return original_type==0x140a44970;
    if(record==Produce_Command_Type())return original_type==0x140a44490;
    if(record==Production_Status_Type())return original_type==0x140a444a0;
    if(record==Position_Type())return original_type==0x140a44290;
    if(record==Find_Command_Type(Find_Command::Planet))return original_type==0x140a444b0;
    if(record==Find_Command_Type(Find_Command::Target))return original_type==0x140a444c0;
    if(record==Find_Command_Type(Find_Command::StageArea))return original_type==0x140a444e0;
    if(record==Bink_Movie_Status_Type())return original_type==0x140a43938;
    if(record==Lightning_Status_Type())return original_type==0x140a44770;
    if(record==Space_Ambush_Status_Type())return original_type==0x140a44ae8;
    if(record==Explore_Status_Type())return original_type==0x140a44960;
    if(record==Base_Level_Status_Type())return original_type==0x140a44560;
    if(record==Desire_Status_Type())return original_type==0x140a44510;
    if(record==Invasion_Status_Type())return original_type==0x140a2bf60;
    if(record==Ability_Status_Type())return original_type==0x140a44920;
    if(record==Tactical_Build_Status_Type())return original_type==0x140a44af8;
    if(record==Blocking_Status_Type())return original_type==0x140a46350;
    if(record==Blocking_Status_Type(true))return original_type==0x140a444d0;
    if(record==Map_Type())return original_type==0x140a157e0;
    if(record==Script_Proxy_Type())return original_type==0x140a15918;
    if(record==Script_Type())return original_type==0x140a15740;
    if(record==Thread_Command_Type())return original_type==0x140a15898;
    if(record==Thread_Value_Type())return original_type==0x140a158e8;
    if(record==Event_Type())return original_type==0x140a15938;
    if(record==Pointer_Type())return original_type==0x140a15800;
    if(record==Void_Pointer_Type())return original_type==0x140a157f0;
    if(record==Fog_Cells_Type())return original_type==0x140a44750;
    std::uintptr_t command_type;if(Game_Command_Identity(record,command_type))return original_type==command_type;
    std::uintptr_t builtin_type;
    if(Startup_Builtin_Identity(record,builtin_type))return original_type==builtin_type;
    // Preserve image-backed descriptors until their classes are migrated together.
    if(engine::development::Current().Enabled){std::fprintf(stderr,"Fork unknown type identity: record=%p relative=0x%llx expected=0x%llx\n",record,static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(record)-reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr))),static_cast<unsigned long long>(original_type));std::fflush(stderr);}
    return record==reimpl::at<const void>(original_type);
}
void engine::lua::Initialize_String_Header(void* storage) noexcept {
    auto* value=static_cast<Value*>(storage);value->Vtable=&vtable;value->References=0;
}
void* engine::lua::Delete_String_Value(void* storage,std::uint32_t flags) {
    auto* value=static_cast<Value*>(storage);game_stl::Tidy(&value->Text);
    // Match destruction's base-vtable transition using the owned RefCount class.
    static RefCountClass base;
    value->Vtable=*reinterpret_cast<void**>(&base);
    if(flags&1)game_stl::Game_Delete(storage,sizeof(Value));
    return storage;
}
void* engine::lua::New_String_Copy(const void* source) {
    auto* value=static_cast<Value*>(game_stl::Game_New(sizeof(Value)));
    if(!value)return nullptr;
    Initialize_String_Header(value);
    try{leaf::Copy_String_Construct(&value->Text,source);}
    catch(...){game_stl::Game_Delete(value,sizeof(Value));throw;}
    return value;
}
