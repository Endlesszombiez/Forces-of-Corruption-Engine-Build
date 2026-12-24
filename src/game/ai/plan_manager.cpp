#include "plan_manager.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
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
void* base[]={reinterpret_cast<void*>(Delete_Plan_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived[]={reinterpret_cast<void*>(Delete_Plan_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Plan_Record)};
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();}
 ~Owner(){if(Value)Delete_Plan_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
void*& Plan_Registry_Slot(){return State().Value;}
void* Construct_Plan_Registry(void* p,std::uint64_t name){return Construct_Named_Pointer_Manager(p,reinterpret_cast<const game_stl::String*>(name),base,derived);}
void Destroy_Plan_Registry_Base(void* p){Destroy_Named_Pointer_Manager_Base(p,base);}
void* Delete_Plan_Registry_Base(void* p,std::uint32_t flags){Destroy_Plan_Registry_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Delete_Plan_Registry(void* p,std::uint32_t flags){Clear_Proposal_Manager(p);return Delete_Plan_Registry_Base(p,flags);}
bool Is_Plan_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==base||t==derived;}
bool Initialize_Plan_Registry(){
 auto& slot=Plan_Registry_Slot();if(slot)return true;
 Text name;leaf::Assign_String_TA(&name.Value,"PlanDefinitionClass",19);
 void* raw=game_stl::Game_New(0x48);
 try{Construct_Plan_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
 slot=raw;return true;
}
void Shutdown_Plan_Registry(){auto& slot=Plan_Registry_Slot();void* p=slot;slot=nullptr;if(p)Delete_Plan_Registry(p,1);}
void Release_Plan_Record(void*,void* p){if(p){using F=void*(*)(void*,std::uint32_t);reinterpret_cast<F>((*static_cast<void***>(p))[2])(p,1);}}
namespace {
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){static_cast<RefCountClass*>(p)->RefCountClass::Destroy();}
void* plan_table[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(leaf::PlanDefinitionClass_Delete_RF),reinterpret_cast<void*>(Destroy)};
void* task_table[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(leaf::TaskForceDefinitionClass_Delete_QZ),reinterpret_cast<void*>(Destroy)};
void* team_table[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(leaf::TaskForceDefinitionClass_TeamDef_Delete),reinterpret_cast<void*>(Destroy)};
}
void Install_Plan_Record_Table(void* p) noexcept{*static_cast<void***>(p)=plan_table;}
void Install_Task_Record_Table(void* p) noexcept{*static_cast<void***>(p)=task_table;}
void Install_Team_Record_Table(void* p) noexcept{*static_cast<void***>(p)=team_table;}
void Install_Plan_Reference_Base(void* p) noexcept{RefCountClass base;*static_cast<void**>(p)=*reinterpret_cast<void**>(&base);}
void Destroy_Plan_Reference_Map(void* p){
 auto* map=static_cast<foundation::IdentityMap*>(p);
 if(map->buckets)game_stl::Deallocate_Bytes(map->buckets,reinterpret_cast<std::uintptr_t>(map->buckets_end)-reinterpret_cast<std::uintptr_t>(map->buckets));
 map->buckets=map->buckets_end=map->buckets_capacity=nullptr;
 if(map->sentinel)statics::Destroy_List_Releasing<0x18,0x20>(reinterpret_cast<void**>(&map->sentinel));
 map->sentinel=nullptr;map->count=0;
}
void* Construct_Team_Record(void* p){
 auto* b=static_cast<unsigned char*>(p);Install_Team_Record_Table(p);
 *reinterpret_cast<std::uint32_t*>(b+8)=0;*reinterpret_cast<std::uint32_t*>(b+0x10)=0;*reinterpret_cast<std::uint32_t*>(b+0x14)=0;
 *reinterpret_cast<game_stl::Vector<void*>*>(b+0x20)={};return p;
}
}
