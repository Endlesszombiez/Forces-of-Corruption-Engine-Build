#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
// Directory +0x78: a string and two non-owning payload words per record.
struct Type_Directory_Record {
    game_stl::String Name;
    std::uint64_t First, Second;
};
static_assert(sizeof(Type_Directory_Record)==0x30);
static_assert(offsetof(Type_Directory_Record,First)==0x20);
void* Move_Type_Directory_Records(void* first,void* last,void* destination,void* allocator);
void Destroy_Type_Directory_Record_Range(void* first,void* last,void* allocator);
void Destroy_Type_Directory_Records(void* vector);
// Directory +0x50: destroys nodes and sentinel; leaves header fields unchanged.
void Destroy_Type_Directory_Filenames(void* list);
}
