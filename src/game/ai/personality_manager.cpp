#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "personality_manager.hpp"
#include "game/foundation/string_hash_lookup.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
const Delete table[]{Delete_Personality_Manager};
struct Holder_Table{void(*Release)(void*);Delete Destroy;};
struct Holder{const Holder_Table* Table;void* Instance;};
void Release(void*);
void* Delete_Holder(void*,std::uint32_t);
const Holder_Table holder_table{Release,Delete_Holder};
constinit Holder holder{&holder_table,nullptr};
bool exit_registered=false,constructing=false;
void Release(void* p){auto* h=static_cast<Holder*>(p);void* value=h->Instance;h->Instance=nullptr;if(value){foundation::Remove_Singleton_Holder(h);Delete_Personality_Manager(value,1);}}
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)game_stl::Game_Delete(p,0x10);return p;}
struct Scratch{game_stl::Vector<void*> Goals{};~Scratch(){game_stl::Free_Storage(&Goals);}};
Scratch& Unknown(){static Scratch scratch;return scratch;}
}
void Destroy_Personality(Personality* p) noexcept{if(p){leaf::Clear_Container_Owner_XL(p);game_stl::Game_Delete(p,0xf0);}}
void* Construct_Personality_Manager(void* p){auto* m=static_cast<Personality_Manager*>(p);m->Table=table;m->Names={};try{m->Names.Construct();}catch(...){Destroy_Proposal_Name_Index(m->Names);throw;}return p;}
void Clear_Personality_Manager(void* p){if(!p)return;auto& map=static_cast<Personality_Manager*>(p)->Names;for(auto* n=map.Head->Next;n!=map.Head;n=n->Next){Destroy_Personality(reinterpret_cast<Personality*>(n->Value));n->Value=0;}Clear_Proposal_Name_Index(map);}
void* Delete_Personality_Manager(void* p,std::uint32_t flags){auto* m=static_cast<Personality_Manager*>(p);m->Table=table;Clear_Personality_Manager(p);Destroy_Proposal_Name_Index(m->Names);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Get_Personality_Manager(){
 if(holder.Instance)return holder.Instance;if(constructing)throw std::logic_error("Recursive AI personality initialization");
 foundation::Singleton_Registry();if(!exit_registered){if(std::atexit(Destroy_Personality_Manager))throw std::runtime_error("AI personality exit registration failed");exit_registered=true;}
 constructing=true;void* raw=nullptr;
 try{raw=game_stl::Game_New(0x48);try{Construct_Personality_Manager(raw);}catch(...){game_stl::Game_Delete(raw,0x48);raw=nullptr;throw;}foundation::Append_Singleton_Holder(&holder);holder.Instance=raw;constructing=false;return raw;}
 catch(...){if(raw)Delete_Personality_Manager(raw,1);constructing=false;throw;}
}
void* Peek_Personality_Manager() noexcept{return holder.Instance;}
void* Personality_Holder() noexcept{return &holder;}
void* Restore_Personality_Holder() noexcept{holder.Table=&holder_table;return const_cast<Holder_Table*>(&holder_table);}
void Destroy_Personality_Manager(){Release(&holder);}
void* Find_Personality(void* p,const game_stl::String* key){if(!p||!key)return nullptr;auto& map=static_cast<Personality_Manager*>(p)->Names;foundation::String_Hash_Position result{};auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&map),reinterpret_cast<const std::string*>(key));leaf::Find_String_Hash_Position_KO(&map,&result,key,static_cast<std::uint64_t>(hash));return result.Found&&reinterpret_cast<void*>(result.Found)!=map.Head?reinterpret_cast<void*>(reinterpret_cast<foundation::Converter_Names::Node*>(result.Found)->Value):nullptr;}
bool Insert_Personality(void* p,Personality* value){
 struct Pair{game_stl::String Name;Personality* Value;} record{};record.Name.Capacity=15;record.Value=value;
 struct Guard{game_stl::String& S;~Guard(){game_stl::Tidy(&S);}} guard{record.Name};leaf::Copy_String_Construct(&record.Name,&value->Name);
 struct Result{void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];}result{};leaf::Insert_Moved_String_Word_QK(&static_cast<Personality_Manager*>(p)->Names,&result,&record);return result.Inserted!=0;
}
game_stl::Vector<void*>& Unclassified_Personality_Goals(){return Unknown().Goals;}
void Destroy_Unclassified_Personality_Goals() noexcept{game_stl::Free_Storage(&Unknown().Goals);}
}
REIMPL_REPLACE(0x14028a660,engine::ai::Get_Personality_Manager);
REIMPL_REPLACE(0x1407f6170,engine::ai::Destroy_Unclassified_Personality_Goals);
