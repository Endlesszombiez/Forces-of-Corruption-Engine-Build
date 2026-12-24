#pragma once
#include "game/statics/msvc_stl.hpp"
#include <array>
#include <string>
#include <vector>
namespace engine::text {
struct Raster_Font;
// The engine startup/UI thread owns this registry and all borrowing drawables.
// Cache prefix retains the recovered list ABI for retained-font callers.
struct Font_Cache_Node {
 Font_Cache_Node *Next,*Previous; Raster_Font* Font; game_stl::String Name;
 std::int32_t Height;std::uint32_t References;float Stretch;
 std::uint8_t Pixels,Bold,Italic;
};
static_assert(sizeof(Font_Cache_Node)==0x48 && offsetof(Font_Cache_Node,References)==0x3c);
struct Font_Policy {
 std::string Default_Name="Arial";
 std::array<std::uint8_t,14> Exclude_Category={0,0,0,0,0,1,1,1,1,1,1,0,0,0};
 std::vector<std::string> Excluded_Names;
};
Font_Policy& Font_Selection();
void* Font_Manager();
// One acquired fallback lease shared by component text consumers.
void* Component_Fallback_Font() noexcept;
// Adopt an acquired lease, including equal-pointer replacement.
void Adopt_Component_Fallback_Font(void*) noexcept;
void Clear_Component_Fallback_Font() noexcept;
bool Initialize_Font_Manager(void*);
void Shutdown_Font_Manager(void*) noexcept;
// Clear discovered/manual names; private leases remain until resource removal.
void Clear_Font_Catalog(void*) noexcept;
bool Contains_Font(void*,const char*);
void Insert_Font(void*,const char*,const void* metrics);
std::size_t Font_Catalog_Size(void*);
// Private memory faces are not enumerated by GDI. Stage all names before
// publication, preserve them across enumeration, and remove only owned leases.
void Pin_Private_Fonts(void*,const char* const*,std::size_t);
void Unpin_Private_Fonts(void*,const char* const*,std::size_t) noexcept;
std::size_t Cached_Font_Count(void*);
const Font_Cache_Node* Cached_Font_Head();
bool Retain_Font(void*,void*);
void* Acquire_Font(void*,const void*,int,std::uint8_t,std::uint8_t,std::uint8_t,float);
bool Release_Font(void*,void*);
bool Reload_Fonts(void*,int);
// Uses owned render dimensions and policy; returns false after releasing raster
// resources if every fallback fails. Identity changes follow the recovered ABI.
bool Load_Windows_Font(void*,int,const void*,int,std::uint8_t,std::uint8_t,std::uint8_t,float);
void Append_Excluded_Font(void*);
std::intptr_t Add_Memory_Font(void*,void*,std::uint32_t,void*,std::uint32_t*,const char*);
}
