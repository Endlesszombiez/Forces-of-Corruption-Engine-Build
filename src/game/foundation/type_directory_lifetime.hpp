#pragma once
#include "game/foundation/type_directory_records.hpp"
#include <windows.h>
namespace foundation {
struct Type_Directory_Vector {
    void* Table;
    void* Data;
    std::int32_t Count;
    std::uint32_t CapacityFlags;
};
static_assert(sizeof(Type_Directory_Vector)==0x18);
struct Type_Directory_Node {
    Type_Directory_Node *Left,*Parent,*Right;
    std::uint8_t Color,Nil,Padding[6];
    std::uint32_t Key,Padding24;
    void* Value;
};
static_assert(sizeof(Type_Directory_Node)==0x30 && offsetof(Type_Directory_Node,Nil)==0x19);
struct Type_Directory_Tree {Type_Directory_Node* Head;std::uint64_t Count;};
struct Type_Directory_Storage {
    CRITICAL_SECTION Lock;
    Type_Directory_Vector Types;
    Type_Directory_Tree ByKey;
    game_stl::List Filenames;
    Type_Directory_Vector Timestamps;
    game_stl::Vector<Type_Directory_Record> Scripts;
    void* Indices;
    std::uint32_t IndexCount;
    std::uint8_t Padding9c[4];
    Type_Directory_Vector ExtraTypes;
};
static_assert(offsetof(Type_Directory_Storage,Types)==0x28);
static_assert(offsetof(Type_Directory_Storage,ByKey)==0x40);
static_assert(offsetof(Type_Directory_Storage,Filenames)==0x50);
static_assert(offsetof(Type_Directory_Storage,Timestamps)==0x60);
static_assert(offsetof(Type_Directory_Storage,Scripts)==0x78);
static_assert(offsetof(Type_Directory_Storage,Indices)==0x90);
static_assert(offsetof(Type_Directory_Storage,IndexCount)==0x98);
static_assert(offsetof(Type_Directory_Storage,ExtraTypes)==0xa0);
static_assert(sizeof(Type_Directory_Storage)==0xb8);
// The caller registers exit cleanup only after successful initialization.
// Original partial-initialization failure state is preserved, without rollback.
void Initialize_Type_Directory_Storage(Type_Directory_Storage* directory);
void Destroy_Type_Directory_Storage(Type_Directory_Storage* directory);
void Destroy_Type_Directory_Tree(Type_Directory_Tree* tree);
void Install_Type_Pointer_Vector_Table(void* vector) noexcept;
void Destroy_Type_Pointer_Vector(void* vector);
void Destroy_Type_Timestamp_Vector(void* vector);
void Destroy_Type_Reference_Vector(void* vector);
}
