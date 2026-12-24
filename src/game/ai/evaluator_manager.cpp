#include "evaluator_manager.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/lua/script/instance_registry.hpp"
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
void* base[]={reinterpret_cast<void*>(Delete_Evaluator_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Evaluator_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Evaluator_Script)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();engine::lua::Instance_Registry();}
 ~Owner(){if(Value)Delete_Evaluator_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Evaluator_Registry_Slot(){return State().Value;}
void* Construct_Evaluator_Registry(void* p,std::uint64_t name){return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);}
void Destroy_Evaluator_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Evaluator_Registry_Base(void* p,std::uint32_t flags){Destroy_Evaluator_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Evaluator_Registry(void* p,std::uint32_t flags){Clear_Evaluator_Registry(p);return Delete_Evaluator_Registry_Base(p,flags);}
bool Is_Evaluator_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Evaluator_Registry(){
 auto& slot=Evaluator_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"LuaScriptClass",14);
 void* raw=game_stl::Game_New(0x48);
 try{Construct_Evaluator_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
 slot=raw;return true;
}
void Clear_Evaluator_Registry(void* p){
 auto* manager=static_cast<Proposal_Manager*>(p);auto* head=manager->Names.Head;if(!head)return;
 for(auto* node=head->Next;node!=head;node=node->Next)if(node->Value){
  Release_Evaluator_Script(p,reinterpret_cast<void*>(node->Value));
  // A later VM shutdown may throw. A retry must not release an earlier script twice.
  node->Value=0;
 }
 Clear_Proposal_Manager(p);
}
void Shutdown_Evaluator_Registry(){auto& slot=Evaluator_Registry_Slot();void* p=slot;if(p)Delete_Evaluator_Registry(p,1);slot=nullptr;}
void Release_Evaluator_Script(void*,void* p){if(p)leaf::TheEvaluatorScriptManagerClass_Remove_YW(nullptr,p);}
}
