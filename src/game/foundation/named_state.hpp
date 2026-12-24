#pragma once
#include "identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace foundation {
struct Named_Byte_Node {Named_Byte_Node* Next;Named_Byte_Node* Previous;std::uint32_t Key;std::uint8_t Value;std::uint8_t Padding[3];};
struct Named_String_Node {Named_String_Node* Next;Named_String_Node* Previous;game_stl::String Key;std::uint32_t Value;std::uint32_t Padding;};
template<class Node>struct Named_Bucket {Node* First;Node* Last;};
template<class Node>struct Named_Map {std::uint32_t Policy;float MaximumLoad;Node* Head;std::uint64_t Count;game_stl::Vector<Named_Bucket<Node>> Buckets;std::uint64_t Mask;std::uint64_t BucketCount;};
using Named_Byte_Map=Named_Map<Named_Byte_Node>;
using Named_String_Map=Named_Map<Named_String_Node>;
struct Named_String_Value {game_stl::String Key;std::uint32_t Value;std::uint32_t Padding;};
struct Named_Insert_Result {void* Node;std::uint8_t Inserted;};
struct Named_State {
    void* Vtable;std::uint32_t Id;std::uint8_t Padding0c[4];game_stl::String Name;
    std::uint32_t Values[3];std::uint8_t Record[16];std::uint8_t Padding4c[4];
    Named_Byte_Map FirstBytes;Named_Byte_Map SecondBytes;Named_String_Map Names;
    IdentityMap Identities;std::uint32_t Value150;std::uint8_t Enabled;std::uint8_t Padding155[3];
};
static_assert(sizeof(Named_Byte_Node)==24 && offsetof(Named_Byte_Node,Value)==20);
static_assert(sizeof(Named_String_Node)==56 && offsetof(Named_String_Node,Value)==48);
static_assert(sizeof(Named_Byte_Map)==64 && sizeof(Named_String_Map)==64);
static_assert(offsetof(Named_State,Name)==0x10 && offsetof(Named_State,Values)==0x30 && offsetof(Named_State,Record)==0x3c);
static_assert(offsetof(Named_State,FirstBytes)==0x50 && offsetof(Named_State,SecondBytes)==0x90 && offsetof(Named_State,Names)==0xd0);
static_assert(offsetof(Named_State,Identities)==0x110 && offsetof(Named_State,Value150)==0x150 && sizeof(Named_State)==0x158);
// Storage lifecycle only; enclosing class vtable and other fields belong to its
// constructor. Destruction cancels pending identity-pair work for this target.
void Initialize_Named_State_Storage(Named_State& state);
void Destroy_Named_State_Storage(Named_State& state) noexcept;
void Clear_Named_Byte_Map(Named_Byte_Map& map);
void* Insert_Named_Byte(void* map,void* result,const void* key);
void* Insert_Named_String(void* map,void* result,void* value);
void Rehash_Named_Strings(void* map,std::uint64_t requested);
game_stl::String& Named_State_Scratch();
void Destroy_Named_State_Scratch() noexcept;
}
