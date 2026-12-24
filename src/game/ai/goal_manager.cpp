#include "goal_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <memory>
namespace leaf_eb {bool DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into(void*,std::uintptr_t,void**);}
namespace engine::ai {
namespace {
void* base[]={reinterpret_cast<void*>(Delete_Goal_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Goal_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Goal_Record)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();}
 ~Owner(){if(Value)Delete_Goal_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Goal_Registry_Slot(){return State().Value;}
void* Construct_Goal_Registry(void* p,std::uint64_t name){return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);}
void Destroy_Goal_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Goal_Registry_Base(void* p,std::uint32_t flags){Destroy_Goal_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Goal_Registry(void* p,std::uint32_t flags){Clear_Proposal_Manager(p);return Delete_Goal_Registry_Base(p,flags);}
bool Is_Goal_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Goal_Registry(){
 auto& slot=Goal_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"AIGoalTypeClass",15);
 void* raw=game_stl::Game_New(0x48);
 try{Construct_Goal_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
 slot=raw;return true;
}
void Shutdown_Goal_Registry(){auto& slot=Goal_Registry_Slot();void* p=slot;slot=nullptr;if(p)Delete_Goal_Registry(p,1);}
void Destroy_Goal_Record(void* p){
 auto* g=static_cast<Goal_Record*>(p);
 leaf::Tidy_Vector_Of_Strings_IY(&g->Effects);
 if(g->Dependencies.sentinel)foundation::Destroy_Identity_Map(&g->Dependencies);
 leaf::Tidy_Vector_Of_Strings_IY(&g->Requirements);game_stl::Tidy(&g->Name);
}
void Release_Goal_Record(void*,void* p){if(p){Destroy_Goal_Record(p);game_stl::Game_Delete(p,0xb8);}}
void* Create_Goal_Record(const game_stl::String* name,void* cursor){
 if(!cursor)return nullptr;
 auto* g=static_cast<Goal_Record*>(game_stl::Game_New(0xb8));
 game_stl::Construct_Empty(&g->Name);g->Flags=0;g->Mode=g->Category=g->Reachability=-1;
 g->Weight=-1;g->Scale=2;g->Requirements={};g->Dependencies={};g->Effects={};g->Tracking_Duration=g->Per_Failure_Desire_Adjust=g->Activation_Tracking_Duration=g->Per_Activation_Failure_Desire_Adjust=0;
 std::unique_ptr<void,void(*)(void*)> pending(g,[](void* p){Release_Goal_Record(nullptr,p);});
 foundation::Initialize_Identity_Map(&g->Dependencies);
 leaf::Assign_String_TA(&g->Name,name->c_str(),name->Size);
 if(!(leaf::Parse_Goal_Type_SO(g,cursor)&0xff))return nullptr;
 return pending.release();
}
}
