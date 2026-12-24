#pragma once
#include "enum_conversion.hpp"
namespace foundation {
struct UInt64_Enum {
 void* Table;HashMapLayout<std::uint64_t,game_stl::String> IDs;
 HashMapLayout<game_stl::String,std::uint64_t> Names;std::uint64_t Maximum;
};
static_assert(sizeof(UInt64_Enum)==0x90 && offsetof(UInt64_Enum,Names)==0x48);
enum class Object_Bitfield {Category,Property};
void* Construct_UInt64_Enum(void*,const game_stl::String*);
bool Register_UInt64_Enum(void*,std::uint64_t,const game_stl::String*);
bool Lookup_UInt64_Enum(void*,const game_stl::String*,std::uint64_t*);
std::uint32_t Parse_UInt64_Mask(void*,const void*,std::uint64_t*);
void* Format_UInt64_Mask(void*,void*,std::uint64_t);
void* Load_UInt64_Enum(const game_stl::String*,const game_stl::String*);
void*& Object_Bitfield_Slot(Object_Bitfield);
bool Initialize_Object_Bitfield(Object_Bitfield);
void Destroy_Object_Bitfields();
}
