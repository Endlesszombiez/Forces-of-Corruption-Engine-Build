#include "game/lua/script/member_map.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
struct Node {Node* Next;Node* Previous;game_stl::String Name;void* Value;};
struct Map {std::uint8_t Traits;std::uint8_t Padding[3];float Load;Node* Head;std::uint64_t Size;game_stl::Vector<std::uint64_t> Buckets;std::uint64_t Mask,Count;};
static_assert(sizeof(Node)==0x38 && sizeof(Map)==0x40);
}
void* engine::lua::Initialize_Member_Map(void* storage){
 auto* map=static_cast<Map*>(storage);Node* head=nullptr;
 map->Traits=0;map->Load=0;map->Head=nullptr;map->Size=0;
 try{head=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));head->Next=head;head->Previous=head;map->Head=head;map->Buckets={};map->Mask=7;map->Count=8;map->Load=1;leaf::Assign_Qword_Storage_KO(&map->Buckets,16,reinterpret_cast<std::uint64_t>(head));}
 catch(...){if(head)game_stl::Game_Delete(head,sizeof(Node));throw;}
 return map;
}
void* engine::lua::Create_Member_Map(){
 void* map=game_stl::Game_New(sizeof(Map));try{return Initialize_Member_Map(map);}catch(...){game_stl::Game_Delete(map,sizeof(Map));throw;}
}
std::int64_t engine::lua::Member_Name_Hash(const game_stl::String& key){return Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&key));}

void engine::lua::Destroy_Member_List(void* list){
 auto** slot=static_cast<Node**>(list);auto* head=*slot;head->Previous->Next=nullptr;
 for(auto* node=head->Next;node;){auto* next=node->Next;leaf::Destroy_Lua_Map_Record_NM(&node->Name);game_stl::Game_Delete(node,sizeof(Node));node=next;}
 game_stl::Game_Delete(*slot,sizeof(Node));
}
void engine::lua::Tidy_Member_Map(void* storage){
 auto* map=static_cast<Map*>(storage);auto& b=map->Buckets;game_stl::Deallocate_Bytes(b.First,static_cast<std::uint64_t>(b.Last-b.First)*8);b={};Destroy_Member_List(&map->Head);
}
void* engine::lua::Find_Member(void* map,const game_stl::String& key){
 struct Position {Node* Before;Node* Found;} position;
 auto hash=static_cast<std::uint64_t>(Member_Name_Hash(key));
 leaf::Find_String_Hash_Position_KO(map,&position,&key,hash);return position.Found?position.Found->Value:nullptr;
}
