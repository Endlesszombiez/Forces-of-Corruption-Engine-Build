#include "game/lua/script/map_value.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
namespace {
struct Node {Node* Left;Node* Parent;Node* Right;std::uint8_t Color,Nil,Pad[6];void* Key;void* Value;};
struct Map {const void* Table;std::uint32_t References,Padding;Node* Head;std::uint64_t Size;};
struct Type {std::uint64_t Unused;const void* Parent;};
static_assert(sizeof(Map)==0x20 && sizeof(Node)==0x30);
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){if(p)engine::lua::Delete_Map_Value(p,1);}
const void* Descriptor(void*){return engine::lua::Map_Type();}
int Tag(void*){return 1;}
struct Table {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);const void*(*Descriptor)(void*);int(*Tag)(void*);};
const Table table{Add,Release,engine::lua::Delete_Map_Value,Destroy,Descriptor,Tag};
}
const void* engine::lua::Map_Type() noexcept{static const Type type{0,Root_Type()};return &type;}
void engine::lua::Initialize_Map_Header(void* p) noexcept{auto* m=static_cast<Map*>(p);m->Table=&table;m->References=0;}
void* engine::lua::New_Map_Value(){auto* m=static_cast<Map*>(game_stl::Game_New(0x20));Initialize_Map_Header(m);m->Head=nullptr;m->Size=0;
 try{auto* head=static_cast<Node*>(game_stl::Game_New(0x30));head->Left=head->Parent=head->Right=head;head->Color=1;head->Nil=1;m->Head=head;}
 catch(...){game_stl::Game_Delete(m,0x20);throw;}return m;
}
void* engine::lua::Delete_Map_Value(void* p,std::uint32_t flags){auto* m=static_cast<Map*>(p);
 leaf::Destroy_Owned_Pair_Tree_VO(&m->Head,&m->Head,m->Head->Parent);game_stl::Game_Delete(m->Head,0x30);
 RefCountClass base;m->Table=*reinterpret_cast<void**>(&base);if(flags&1)game_stl::Game_Delete(p,0x20);return p;
}
