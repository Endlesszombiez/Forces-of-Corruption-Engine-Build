#include "proposal_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <algorithm>
#include <cstring>
namespace leaf_eb {bool DatabaseObjectManagerClass_Faction_Find_Into(void*,std::uintptr_t,void**);}
namespace leaf_ej {void* TheAIGoalProposalFunctionSetManagerClass_Release_Object(void*,void*);}
namespace engine::ai {
namespace {
void* registry_base[]={reinterpret_cast<void*>(Delete_Proposal_Registry_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* registry_derived[]={reinterpret_cast<void*>(Delete_Proposal_Registry),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(leaf_ej::TheAIGoalProposalFunctionSetManagerClass_Release_Object)};
void* set_base[]={reinterpret_cast<void*>(Delete_Proposal_Set_Base),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* set_derived[]={reinterpret_cast<void*>(Delete_Proposal_Set),reinterpret_cast<void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Release_Proposal_Pair)};
void Clear_Map(foundation::Converter_Names& map) noexcept {
 if(!map.Head)return;
 foundation::Free_String_List38(nullptr,map.Head);map.Head->Next=map.Head->Prev=map.Head;map.Size=0;
 if(map.BucketsBegin)std::fill(map.BucketsBegin,map.BucketsEnd,map.Head);
}
void Destroy_Map(foundation::Converter_Names& map) noexcept {
 if(!map.Head)return;
 Clear_Map(map);
 if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*8);
 foundation::Deallocate_Sized(map.Head,0x38);map={};
}
void* Construct(void* memory,const game_stl::String* name,void** base,void** derived) {
 auto* p=static_cast<Proposal_Manager*>(memory);p->Names={};
 try{leaf::Construct_UInt_Conversion_QP(p,name);p->Table=base;p->Names.Construct();p->Table=derived;}
 catch(...){Destroy_Map(p->Names);leaf::Unregister_DatabaseUInt_JK(p);throw;}
 return p;
}
void Destroy_Base(void* memory,void** table) {
 auto* p=static_cast<Proposal_Manager*>(memory);p->Table=table;
 // Derived deleting destructors release and clear before entering this base.
 Clear_Proposal_Manager(p);Destroy_Map(p->Names);leaf::Unregister_DatabaseUInt_JK(p);
}
void* Delete(void* memory,std::uint32_t flags,bool outer,bool derived) {
 if(derived){Clear_Proposal_Manager(memory);}
 if(outer)Destroy_Proposal_Registry_Base(memory);else Destroy_Proposal_Set_Base(memory);
 if(flags&1)game_stl::Game_Delete(memory,0x48);return memory;
}
struct Owner {
 void* Value=nullptr;
 Owner(){foundation::Initialize_Conversion_Names();}
 ~Owner(){if(Value)Delete_Proposal_Registry(Value,1);}
};
Owner& State(){static Owner owner;return owner;}
struct Text {
 game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}
};
}
void* Construct_Named_Pointer_Manager(void* p,const game_stl::String* n,void** b,void** d){return Construct(p,n,b,d);}
void Destroy_Named_Pointer_Manager_Base(void* p,void** b){Destroy_Base(p,b);}
void*& Proposal_Registry_Slot(){return State().Value;}
void* Construct_Proposal_Registry(void* p,std::uint64_t name){return Construct(p,reinterpret_cast<const game_stl::String*>(name),registry_base,registry_derived);}
void* Construct_Proposal_Set(void* p,const game_stl::String* name){return Construct(p,name,set_base,set_derived);}
void Destroy_Proposal_Registry_Base(void* p){Destroy_Base(p,registry_base);}
void Destroy_Proposal_Set_Base(void* p){Destroy_Base(p,set_base);}
void* Delete_Proposal_Registry_Base(void* p,std::uint32_t flags){return Delete(p,flags,true,false);}
void* Delete_Proposal_Set_Base(void* p,std::uint32_t flags){return Delete(p,flags,false,false);}
void* Delete_Proposal_Registry(void* p,std::uint32_t flags){return Delete(p,flags,true,true);}
void* Delete_Proposal_Set(void* p,std::uint32_t flags){return Delete(p,flags,false,true);}
bool Is_Proposal_Manager(void* p) noexcept {if(!p)return false;auto* t=static_cast<Proposal_Manager*>(p)->Table;return t==registry_base||t==registry_derived||t==set_base||t==set_derived;}
void Clear_Proposal_Manager(void* memory) {
 auto* p=static_cast<Proposal_Manager*>(memory);auto& map=p->Names;if(!map.Head)return;
 auto release=reinterpret_cast<void(*)(void*,void*)>(p->Table[3]);
 for(auto* n=map.Head->Next;n!=map.Head;n=n->Next)if(n->Value)release(p,reinterpret_cast<void*>(n->Value));
 Clear_Map(map);
}
void Release_Proposal_Pair(void*,void* memory) {
 if(!memory)return;game_stl::Tidy(reinterpret_cast<game_stl::String*>(static_cast<unsigned char*>(memory)+0x10));game_stl::Game_Delete(memory,0x30);
}
bool Insert_Proposal_Value(void* memory,const game_stl::String* name,void* value) {
 struct Pair {game_stl::String Name;std::uint64_t Value;};
 Pair entry;game_stl::Construct_Empty(&entry.Name);struct Cleanup{Pair& P;~Cleanup(){game_stl::Tidy(&P.Name);}}cleanup{entry};
 leaf::Copy_String_Construct(&entry.Name,leaf::Uppercase_Thread_String_UB(name));entry.Value=reinterpret_cast<std::uint64_t>(value);
 struct Position{void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];}out{};
 leaf::Insert_Moved_String_Word_QK(&static_cast<Proposal_Manager*>(memory)->Names,&out,&entry);return out.Inserted!=0;
}
bool Initialize_Proposal_Registry() {
 auto& slot=Proposal_Registry_Slot();if(slot)return true;
 Text name;const char* literal="AIGoalProposalFunctionSetClass";leaf::Assign_String_TA(&name.Value,literal,std::strlen(literal));
 void* raw=game_stl::Game_New(0x48);
 try{Construct_Proposal_Registry(raw,reinterpret_cast<std::uint64_t>(&name.Value));}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
 slot=raw;return true;
}
void Shutdown_Proposal_Registry(){auto& slot=Proposal_Registry_Slot();auto* p=slot;slot=nullptr;if(p)Delete_Proposal_Registry(p,1);}
}

namespace engine::ai {void Destroy_Proposal_Name_Index(foundation::Converter_Names& map) noexcept{Destroy_Map(map);}}

void engine::ai::Clear_Proposal_Name_Index(foundation::Converter_Names& map) noexcept{Clear_Map(map);}
