#pragma once
#include "converter_registry.hpp"
namespace foundation {
struct UInt_Enum {
 void* Table;HashMapLayout<std::int32_t,game_stl::String> IDs;
 HashMapLayout<game_stl::String,std::int32_t> Names;std::uint64_t Maximum;
};
static_assert(sizeof(UInt_Enum)==0x90&&offsetof(UInt_Enum,Names)==0x48);
void Install_UInt_Enum_Table(void* self) noexcept;
// Undo only the newly published name when the matching ID insertion throws.
void Rollback_UInt_Enum_Name(UInt_Enum&,void* node,std::uint64_t hash) noexcept;
void* Destroy_UInt_Enum(void* self,std::uint32_t flags);
void* Construct_UInt_Enum(void* self,const game_stl::String* name);
enum class Startup_Enum { Goal_Category, Perception_Token, Weather_Category };
void*& Startup_Enum_Slot(Startup_Enum);
bool Initialize_Startup_Enum(Startup_Enum);
void Destroy_Startup_Enums() noexcept;
void* Load_UInt_Enum(const game_stl::String* prefix,const game_stl::String* name);
void* Load_Surface_Enum(const game_stl::String* prefix,const game_stl::String* name);
void*& Surface_Enum_Slot();
bool Initialize_Surface_Enum();
}
