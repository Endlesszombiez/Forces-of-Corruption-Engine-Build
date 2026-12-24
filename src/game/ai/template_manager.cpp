#include "template_manager.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <memory>
namespace leaf_eb {bool DatabaseObjectManagerClass_Faction_Find_Into(void*,std::uintptr_t,void**);}
namespace engine::ai {
namespace {
void* base[]={reinterpret_cast<void*>(Delete_Template_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Template_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Template_Record)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();}
 ~Owner(){if(Value)Delete_Template_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Template_Registry_Slot(){return State().Value;}
void* Construct_Template_Registry(void* p,std::uint64_t name){return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);}
void Destroy_Template_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Template_Registry_Base(void* p,std::uint32_t flags){Destroy_Template_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Template_Registry(void* p,std::uint32_t flags){Clear_Proposal_Manager(p);return Delete_Template_Registry_Base(p,flags);}
bool Is_Template_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Template_Registry(){
 auto& slot=Template_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"AITemplateClass",15);
 void* raw=game_stl::Game_New(0x48);
 try{Construct_Template_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
 slot=raw;return true;
}
void Shutdown_Template_Registry(){auto& slot=Template_Registry_Slot();void* p=slot;slot=nullptr;if(p)Delete_Template_Registry(p,1);}
void Release_Template_Record(void*,void* p){if(p){leaf::Destroy_Container_Owner_PI(p);game_stl::Game_Delete(p,0x1e8);}}
}
