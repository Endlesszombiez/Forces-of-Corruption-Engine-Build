#include "targeting_priority_manager.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <memory>
namespace leaf_eb {bool DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into(void*,std::uintptr_t,void**);}
namespace engine::ai {
namespace {
void* base[]={reinterpret_cast<void*>(Delete_Targeting_Priority_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Targeting_Priority_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Targeting_Priority_Record)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();foundation::Name_Entry_Registry();foundation::Name_Vector_Registry();}
 ~Owner(){if(Value)Delete_Targeting_Priority_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Targeting_Priority_Registry_Slot(){return State().Value;}
void* Construct_Targeting_Priority_Registry(void* p,std::uint64_t name){
 auto* manager=static_cast<Targeting_Priority_Manager*>(p);game_stl::Construct_Empty(&manager->Filename);manager->Files={};
 return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);
}
void Destroy_Targeting_Priority_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Targeting_Priority_Registry_Base(void* p,std::uint32_t flags){Destroy_Targeting_Priority_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Targeting_Priority_Registry(void* p,std::uint32_t flags){
 Clear_Proposal_Manager(p);auto* manager=static_cast<Targeting_Priority_Manager*>(p);
 for(auto* at=manager->Files.First;at!=manager->Files.Last;++at)game_stl::Tidy(&at->Name);
 game_stl::Free_Storage(&manager->Files);game_stl::Tidy(&manager->Filename);
 Destroy_Targeting_Priority_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x80);return p;
}
bool Is_Targeting_Priority_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Targeting_Priority_Registry(){
 auto& slot=Targeting_Priority_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"TargetingPrioritySetClass",25);
 void* raw=game_stl::Game_New(0x80);
 try{Construct_Targeting_Priority_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x80);throw;}
 slot=raw;return true;
}
void Shutdown_Targeting_Priority_Registry(){auto& slot=Targeting_Priority_Registry_Slot();void* p=slot;slot=nullptr;if(p)Delete_Targeting_Priority_Registry(p,1);}
void Release_Targeting_Priority_Record(void*,void* p){if(p)leaf::Delete_Priority_Record_QX(nullptr,p);}
void* Construct_Targeting_Priority_Record(void* p,const void* name){
 auto* record=static_cast<Targeting_Priority_Record*>(p);
 game_stl::Construct_Empty(&record->Name);record->Weighted=nullptr;record->Exclusions={};
 record->Category_Exclusions=record->Property_Exclusions=0;record->Hardpoint_Priorities={};record->Hardpoint_Exclusions={};
 try{
  leaf::Copy_String_Construct(&record->Name,name);
  record->Weighted=engine::lua::New_Weighted_Type_List(0x813);static_cast<RefCountClass*>(record->Weighted)->AddRef();
  foundation::Construct_Name_Reference_Vector(&record->Exclusions,nullptr,false);
 }catch(...){leaf::Delete_Resource_Record_NT(p,0);throw;}
 return p;
}
void Refresh_Targeting_Priority_References(void* p){
 auto& map=static_cast<Targeting_Priority_Manager*>(p)->Base.Names;
 for(auto* node=map.Head->Next;node!=map.Head;node=node->Next)
  foundation::Resolve_Primary_Name_Reference_Vector(&reinterpret_cast<Targeting_Priority_Record*>(node->Value)->Exclusions);
}
}
