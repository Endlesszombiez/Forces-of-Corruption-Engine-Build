#include "game/foundation/type_directory_records.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace foundation {
void* Move_Type_Directory_Records(void* first,void* last,void* destination,void*) {
    auto* out=static_cast<Type_Directory_Record*>(destination);
    for(auto* in=static_cast<Type_Directory_Record*>(first);in!=last;++in,++out) {
        std::memcpy(&out->Name,&in->Name,sizeof out->Name);
        game_stl::Construct_Empty(&in->Name);
        out->First=in->First;out->Second=in->Second;
    }
    return out;
}
void Destroy_Type_Directory_Record_Range(void* first,void* last,void*) {
    for(auto* in=static_cast<Type_Directory_Record*>(first);in!=last;++in)
        game_stl::Tidy(&in->Name);
}
REIMPL_REPLACE(0x1404071c0,foundation::Destroy_Type_Directory_Record_Range);
void Destroy_Type_Directory_Records(void* object) {
    auto* vector=static_cast<game_stl::Vector<Type_Directory_Record>*>(object);
    if(!vector->First)return;
    Destroy_Type_Directory_Record_Range(vector->First,vector->Last,object);
    game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x1404076a0,foundation::Destroy_Type_Directory_Records);
void Destroy_Type_Directory_Filenames(void* object) {
    struct Node {game_stl::ListNode Link;game_stl::String Name;};
    static_assert(sizeof(Node)==0x30 && offsetof(Node,Name)==0x10);
    auto* list=static_cast<game_stl::List*>(object);
    auto* sentinel=list->Head;
    sentinel->Prev->Next=nullptr;
    auto* node=reinterpret_cast<Node*>(sentinel->Next);
    while(node) {
        auto* next=reinterpret_cast<Node*>(node->Link.Next);
        game_stl::Tidy(&node->Name);
        game_stl::Game_Delete(node,0x30);node=next;
    }
    game_stl::Game_Delete(sentinel,0x30);
}
}
