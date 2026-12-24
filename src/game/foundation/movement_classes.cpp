#include "movement_classes.hpp"
#include "game/foundation/singleton_registry.hpp"
#include <cstdlib>
#include <stdexcept>
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace foundation {
namespace {
struct Text {
 game_stl::String Value;
 explicit Text(const char* s,std::size_t size){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s,size);}
 ~Text(){game_stl::Tidy(&Value);}
};
struct Enum_Owner {
 void* Value=nullptr;
 Enum_Owner(){Initialize_Conversion_Names();}
 ~Enum_Owner(){if(Value)Destroy_UInt_Enum(Value,1);}
};
using Map=HashMapLayout<std::int32_t,std::uint32_t>;
struct Manager {void* Table;Map Values;};
static_assert(sizeof(Manager)==0x48&&offsetof(Manager,Values)==8);
void Release(Map& map) noexcept {
 if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*8);
 if(map.Head){auto* head=map.Head;for(auto* n=head->Next;n!=head;){auto* next=n->Next;Deallocate_Sized(n,0x18);n=next;}Deallocate_Sized(head,0x18);}
 map={};
}
void* Manager_Table[]={reinterpret_cast<void*>(Destroy_Movement_Class_Manager)};
}
void*& Movement_Class_Enum_Slot(){static Enum_Owner owner;return owner.Value;}
bool Initialize_Movement_Class_Enum(){
 auto& slot=Movement_Class_Enum_Slot();Text prefix(".\\Data\\XML\\Enum\\",16),name("MovementClassType",17);
 slot=Load_Surface_Enum(&prefix.Value,&name.Value);return slot!=nullptr;
}
void* Construct_Movement_Class_Manager(void* self){
 auto* manager=static_cast<Manager*>(self);manager->Table=Manager_Table;manager->Values={};
 try{manager->Values.Construct();}catch(...){Release(manager->Values);throw;}
 return self;
}
void* Destroy_Movement_Class_Manager(void* self,std::uint32_t flags){
 auto* manager=static_cast<Manager*>(self);manager->Table=Manager_Table;Release(manager->Values);
 if(flags&1)Deallocate_Sized(self,0x48);return self;
}
}

namespace foundation {
namespace {
using Delete_Manager=void*(*)(void*,std::uint32_t);
struct Holder_Table{void(*Release)(void*);Delete_Manager Destroy;};
struct Holder{const Holder_Table* Table;void* Instance;};
void Release_Holder(void*);
void* Delete_Holder(void*,std::uint32_t);
const Holder_Table holder_table{Release_Holder,Delete_Holder};
constinit Holder holder{&holder_table,nullptr};
bool exit_registered=false;
bool constructing=false;
void Release_Holder(void* p){auto* h=static_cast<Holder*>(p);if(!h->Instance)return;auto* instance=h->Instance;h->Instance=nullptr;Remove_Singleton_Holder(h);Destroy_Movement_Class_Manager(instance,1);}
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)Deallocate_Sized(p,0x10);return p;}
}
void* Get_Movement_Class_Manager(){
 if(holder.Instance)return holder.Instance;
 if(constructing)throw std::logic_error("Recursive movement manager construction");
 struct Construction{Construction(){constructing=true;}~Construction(){constructing=false;}}construction;
 Singleton_Registry();
 if(!exit_registered){if(std::atexit(Shutdown_Movement_Class_Manager))throw std::runtime_error("Movement manager exit registration failed");exit_registered=true;}
 auto* p=Allocate(0x48);try{Construct_Movement_Class_Manager(p);}catch(...){Deallocate_Sized(p,0x48);throw;}
 try{Append_Singleton_Holder(&holder);}catch(...){Destroy_Movement_Class_Manager(p,1);throw;}
 holder.Instance=p;return p;
}
void* Peek_Movement_Class_Manager() noexcept{return holder.Instance;}
void Shutdown_Movement_Class_Manager() noexcept{Release_Holder(&holder);}
void* Movement_Class_Holder() noexcept{return &holder;}
void Reset_Movement_Class_Holder() noexcept{holder.Table=&holder_table;}
}
