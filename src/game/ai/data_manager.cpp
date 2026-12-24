#include "data_manager.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
const Delete table[]{Delete_Data_Manager};
struct Holder_Table {void(*Release)(void*);Delete Destroy;};
struct Holder {const Holder_Table* Table;void* Instance;};
void Release(void*);
void* Delete_Holder(void*,std::uint32_t);
const Holder_Table holder_table{Release,Delete_Holder};
constinit Holder holder{&holder_table,nullptr};
bool registered=false,holder_registered=false;
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
void Release(void* p){auto* h=static_cast<Holder*>(p);if(h->Instance){foundation::Remove_Singleton_Holder(h);Delete_Data_Manager(h->Instance,1);h->Instance=nullptr;}}
}
void* Construct_Data_Manager(void* p){
 auto* m=static_cast<Data_Manager*>(p);m->Table=table;
 auto* head=static_cast<foundation::String_Hash_Node*>(foundation::Allocate(0x38));
 foundation::String_Hash_Bucket* buckets;
 try{buckets=static_cast<foundation::String_Hash_Bucket*>(game_stl::Allocate_Bytes(0x80));}catch(...){foundation::Deallocate_Sized(head,0x38);throw;}
 head->Next=head->Previous=head;for(unsigned i=0;i<8;++i)buckets[i]={head,head};
 auto& map=m->Files;*reinterpret_cast<std::uint8_t*>(&map.Policy)=0;map.MaximumLoad=1;map.Head=head;map.Count=0;map.Buckets=buckets;map.End=map.Capacity=buckets+8;map.Mask=7;map.BucketCount=8;
 m->Flag=0;m->Planner=nullptr;m->Ids={};m->Names={};return p;
}
void* Delete_Data_Manager(void* p,std::uint32_t flags){
 auto* m=static_cast<Data_Manager*>(p);m->Table=table;
 for(auto* s=m->Names.First;s!=m->Names.Last;++s)game_stl::Tidy(s);game_stl::Free_Storage(&m->Names);game_stl::Free_Storage(&m->Ids);
 auto& map=m->Files;game_stl::Deallocate_Bytes(map.Buckets,static_cast<std::uint64_t>(map.End-map.Buckets)*sizeof(foundation::String_Hash_Bucket));map.Buckets=map.End=map.Capacity=nullptr;
 foundation::Free_String_List38(&map.Head,map.Head);foundation::Deallocate_Sized(map.Head,0x38);
 if(flags&1)foundation::Deallocate_Sized(p,0x88);return p;
}
std::int32_t Register_Data_Manager_Exit(){if(registered)return 0;auto result=std::atexit(Destroy_Data_Manager);if(!result)registered=true;return result;}
void* Get_Data_Manager(){if(holder.Instance)return holder.Instance;
 foundation::Singleton_Registry();if(Register_Data_Manager_Exit())throw std::runtime_error("AI data exit registration failed");
 void* p=foundation::Allocate(0x88);try{Construct_Data_Manager(p);}catch(...){foundation::Deallocate_Sized(p,0x88);throw;}
 holder.Instance=p;try{foundation::Append_Singleton_Holder(&holder);}catch(...){Delete_Data_Manager(p,1);holder.Instance=nullptr;throw;}return p;
}
void* Peek_Data_Manager() noexcept{return holder.Instance;}
void* Data_Manager_Holder() noexcept{return &holder;}
void Reset_Data_Manager_Holder() noexcept{holder.Table=&holder_table;}
std::int32_t Register_Data_Manager_Holder_Exit(){if(holder_registered)return 0;auto result=std::atexit(Reset_Data_Manager_Holder);if(!result)holder_registered=true;return result;}
void Destroy_Data_Manager(){Release(&holder);}
}
REIMPL_REPLACE(0x14004fc30,engine::ai::Get_Data_Manager);
