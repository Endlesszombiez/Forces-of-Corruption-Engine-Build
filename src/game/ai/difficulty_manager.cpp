#include "difficulty_manager.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <memory>
namespace leaf_eb {bool DatabaseObjectManagerClass_Faction_Find_Into(void*,std::uintptr_t,void**);}
namespace engine::ai {
namespace {
void* base[]={reinterpret_cast<void*>(Delete_Difficulty_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Difficulty_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Difficulty_Record)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();}
 ~Owner(){if(Value)Delete_Difficulty_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Difficulty_Registry_Slot(){return State().Value;}
void* Construct_Difficulty_Registry(void* p,std::uint64_t name){
 auto* manager=static_cast<Difficulty_Manager*>(p);game_stl::Construct_Empty(&manager->Filename);manager->Timestamp=0;
 return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);
}
void Destroy_Difficulty_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Difficulty_Registry_Base(void* p,std::uint32_t flags){Destroy_Difficulty_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Difficulty_Registry(void* p,std::uint32_t flags){
 Clear_Proposal_Manager(p);auto* manager=static_cast<Difficulty_Manager*>(p);manager->Timestamp=0;game_stl::Tidy(&manager->Filename);
 Destroy_Difficulty_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x70);return p;
}
bool Is_Difficulty_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Difficulty_Registry(){
 auto& slot=Difficulty_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"DifficultyAdjustmentClass",25);
 void* raw=game_stl::Game_New(0x70);
 try{Construct_Difficulty_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x70);throw;}
 slot=raw;return true;
}
void Shutdown_Difficulty_Registry(){auto& slot=Difficulty_Registry_Slot();void* p=slot;slot=nullptr;if(p)Delete_Difficulty_Registry(p,1);}
void Release_Difficulty_Record(void*,void* p){leaf::DifficultyAdjustmentManagerClass_Destroy_Record(nullptr,p);}
void* New_Difficulty_Record(const void* name){
 auto* record=static_cast<Difficulty_Record*>(game_stl::Game_New(0x58));game_stl::Construct_Empty(&record->Name);
 for(float& value:record->Adjustments)value=1.0f;
 try{leaf::Copy_String_Construct(&record->Name,name);}catch(...){Release_Difficulty_Record(nullptr,record);throw;}
 return record;
}
}
