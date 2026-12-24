#include "game/foundation/trivial_tree28.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
namespace foundation {
void Destroy_Value_String8(void* value) noexcept {
    game_stl::Tidy(reinterpret_cast<game_stl::String*>(static_cast<unsigned char*>(value)+8));
}
REIMPL_REPLACE(0x14001ec10,foundation::Destroy_Value_String8);
void Erase_String_Tree_Storage(void* object,std::size_t offset,std::size_t size) noexcept {
    auto* node=static_cast<StringTreeLinks*>(object);
    while(!node->IsNil){
        Erase_String_Tree_Storage(node->Right,offset,size);
        auto* left=node->Left;
        Destroy_Value_String8(reinterpret_cast<unsigned char*>(node)+offset);
        Deallocate_Sized(node,size);node=left;
    }
}
void Erase_String_Tree50(void*,void*,void* node) noexcept {Erase_String_Tree_Storage(node,0x20,0x50);}
void Erase_Trivial_Tree_Storage(void* object,std::size_t size) noexcept {
    auto* node=static_cast<StringTreeLinks*>(object);
    while(!node->IsNil) {
        Erase_Trivial_Tree_Storage(node->Right,size);
        auto* left=node->Left;
        Deallocate_Sized(node,size);node=left;
    }
}
REIMPL_REPLACE(0x1402d36c0,foundation::Erase_String_Tree50);
void Free_String_List38(void*,void* object) noexcept {
    struct Links{Links* Next;Links* Prev;};
    auto* head=static_cast<Links*>(object);head->Prev->Next=nullptr;
    for(auto* node=head->Next;node;){
        auto* next=node->Next;
        game_stl::Tidy(reinterpret_cast<game_stl::String*>(reinterpret_cast<unsigned char*>(node)+0x10));
        Deallocate_Sized(node,0x38);node=next;
    }
}
REIMPL_REPLACE(0x14011f6b0,foundation::Free_String_List38);
void Tidy_Trivial_Vector12(void* object) noexcept {
    struct Vector{unsigned char* First;unsigned char* Last;unsigned char* End;};
    auto* vector=static_cast<Vector*>(object);if(!vector->First)return;
    const auto bytes=reinterpret_cast<std::uintptr_t>(vector->End)-reinterpret_cast<std::uintptr_t>(vector->First);
    game_stl::Deallocate_Bytes(vector->First,(bytes/12)*12);
    vector->First=vector->Last=vector->End=nullptr;
}
REIMPL_REPLACE(0x1401415b0,foundation::Tidy_Trivial_Vector12);
}

namespace foundation {
void Erase_Trivial_Tree28(void*, void*, void* node) noexcept { Erase_Trivial_Tree_Storage(node, 0x28); }
}
