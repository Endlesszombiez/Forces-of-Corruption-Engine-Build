#include "hint_fallback.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "hint_sets.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/io/archive_manager.hpp"
#include "game/io/content.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include <bit>
#include <cstring>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include <cstdlib>
#include <limits>
#include <stdexcept>
namespace engine::ai {
namespace {
template<class M,class F>void Release(M& map,F tidy)noexcept{
 if(map.Head){for(auto* n=map.Head->Next;n!=map.Head;){auto* next=n->Next;tidy(n);game_stl::Game_Delete(n,sizeof(typename M::Node));n=next;}map.Head->Next=map.Head->Prev=map.Head;}
 map.Size=0;if(map.BucketsBegin)for(auto* b=map.BucketsBegin;b!=map.BucketsEnd;++b)*b=map.Head;
}
template<class M,class F>void Destroy(M& map,F tidy)noexcept{Release(map,tidy);if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*sizeof(void*));if(map.Head)game_stl::Game_Delete(map.Head,sizeof(typename M::Node));map={};}
void Destroy_Values(Hint_Values& map)noexcept{Destroy(map,[](auto*){});}
void Tidy_Set(Hint_Set_Map::Node* n)noexcept{Destroy_Values(n->Value);game_stl::Tidy(&n->Key);}
struct Owner{Hint_Set_Map Map{};bool Active=false,Busy=false;~Owner(){Destroy(Map,Tidy_Set);}};
Owner& State(){static Owner owner;return owner;}
struct Pending_Set{game_stl::String Name{};Hint_Values Values{};Pending_Set(){Name.Capacity=15;}~Pending_Set(){Destroy_Values(Values);game_stl::Tidy(&Name);}};
struct Result{void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];};
Hint_Values* Insert_Set(const char* name){
 Pending_Set value;leaf::Assign_String_TA(&value.Name,name,std::strlen(name));value.Values.Construct();Result result{};
 leaf::Insert_Name_Map_Move_NZ(&Hint_Sets(),&result,&value);
 return result.Inserted?&static_cast<Hint_Set_Map::Node*>(result.Node)->Value:nullptr;
}
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
}
Hint_Set_Map& Hint_Sets(){auto& owner=State();if(owner.Busy)throw std::logic_error("Reentrant hint-set initialization");if(!owner.Active){owner.Busy=true;try{owner.Map.Construct();owner.Active=true;owner.Busy=false;}catch(...){Destroy(owner.Map,Tidy_Set);owner.Busy=false;throw;}}return owner.Map;}
void Clear_Hint_Sets()noexcept{auto& owner=State();if(owner.Active)Release(owner.Map,Tidy_Set);}
void Shutdown_Hint_Sets()noexcept{auto& owner=State();Destroy(owner.Map,Tidy_Set);owner.Active=false;}
Hint_Values* Find_Hint_Set(const void* name){struct Position{void* Next;void* Found;} pos{};auto& map=Hint_Sets();
 // Reuse the native comparator/bucket search used by insertion.
 const auto& key=*static_cast<const std::string*>(name);
 // The ordered map's hasher is shared with its original source owner.
 const auto hash=Name_Hash_Schrage(0,&key);
 leaf::Find_String_Bucket_Range_KZ_Entry(&map,&pos,name,static_cast<std::uint64_t>(hash));
 return pos.Found?&static_cast<Hint_Set_Map::Node*>(pos.Found)->Value:nullptr;
}
bool Load_Hint_Sets(){
 auto* registry=static_cast<foundation::UInt_Enum*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));if(!registry)return false;
 const std::string base=".\\Data\\XML\\AI\\HintSets\\";auto* archive=The_Archive_Manager();WIN32_FIND_DATAA data{};
 void* handle=engine_io::Find_First(*archive,(base+"*.XML").c_str(),&data);if(handle==INVALID_HANDLE_VALUE)return true;
 struct Search{void* Archive;void* Handle;~Search(){engine_io::Close_Search(Archive,Handle);}} search{archive,handle};bool good=true;
 do{if(!std::strcmp(data.cFileName,".")||!std::strcmp(data.cFileName,".."))continue;
  Document doc;if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,base+data.cFileName,true))<0){good=false;continue;}
  // Immediate root children are sets;each set's immediate children are entries.
  // Empty/duplicate sets report failure but cannot strand the following sibling.
  auto* root=doc.Value.Root;if(!root){good=false;continue;}
  for(std::int32_t i=0;i<root->Children.ActiveCount;++i){auto* set=root->Children.Vector[i];if(!set||!set->Name||!set->Children.ActiveCount){good=false;continue;}
   auto* values=Insert_Set(set->Name);if(!values){good=false;continue;}
   for(std::int32_t j=0;j<set->Children.ActiveCount;++j){auto* entry=set->Children.Vector[j];if(!entry||!entry->Name){good=false;continue;}
    const std::string key=entry->Name;std::int32_t id=-1;using Lookup=bool(*)(void*,const void*,std::int32_t*);
    bool have=(*static_cast<Lookup**>(static_cast<void*>(registry)))[4](registry,&key,&id);
    if(!have){if(registry->Maximum>=static_cast<std::uint64_t>(std::numeric_limits<std::int32_t>::max())){good=false;continue;}id=static_cast<std::int32_t>(registry->Maximum)+1;have=leaf::Register_Enum_Name_VU(registry,id,&key);}
    if(!have){good=false;continue;}
    struct Pair{std::int32_t ID;std::uint32_t Padding;std::uint64_t Value;} pair{id,0,std::bit_cast<std::uint64_t>(std::atof(entry->Text?entry->Text:""))};
    Result inserted{};leaf::Insert_Integer_Pointer_QJ(values,&inserted,&pair);if(!inserted.Inserted)good=false;
   }
  }
 }while(engine_io::Find_Next(archive,handle,&data));return good;
}
}

namespace engine::ai {
namespace {
using Player_Hint_Names=game_stl::Vector<game_stl::String>;
using Player_Hint_Maps=game_stl::Vector<Hint_Set_Map>;
static_assert(sizeof(Player_Hint_Names)==24 && sizeof(Player_Hint_Maps)==24);
static_assert(sizeof(game_stl::String)==32 && sizeof(Hint_Set_Map)==64);
void Destroy_Player_Hint_Names(Player_Hint_Names& v) noexcept {
 if(!v.First)return;
 for(auto* p=v.First;p!=v.Last;++p)game_stl::Tidy(p);
 game_stl::Free_Storage(&v);
}
void Destroy_Player_Hint_Maps(Player_Hint_Maps& v) noexcept {
 if(!v.First)return;
 for(auto* p=v.First;p!=v.Last;++p)leaf::Destroy_Nested_Name_Map_KS(p);
 game_stl::Free_Storage(&v);
}
struct Player_Hint_Owner {
 Player_Hint_Names Names{};
 Player_Hint_Maps Maps{};
 ~Player_Hint_Owner(){Destroy_Player_Hint_Names(Names);Destroy_Player_Hint_Maps(Maps);}
};
Player_Hint_Owner& Player_Hint_State(){static Player_Hint_Owner owner;return owner;}
}
void* Player_Hint_Names_Vector(){return &Player_Hint_State().Names;}
void* Player_Hint_Maps_Vector(){return &Player_Hint_State().Maps;}
void Shutdown_Player_Hint_Names() noexcept {Destroy_Player_Hint_Names(Player_Hint_State().Names);}
void Shutdown_Player_Hint_Maps() noexcept {Destroy_Player_Hint_Maps(Player_Hint_State().Maps);}
}

namespace engine::ai {
void* Empty_Player_Hint_Map(){
 struct Owned_Map {Hint_Values Value{};Owned_Map(){Value.Construct();}~Owned_Map(){Destroy_Values(Value);}};
 static Owned_Map fallback;return &fallback.Value;
}
void Destroy_Hint_Values_Map(void* p) noexcept {Destroy_Values(*static_cast<Hint_Values*>(p));}
}
