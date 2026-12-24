#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::graphics {
struct Decal_FX_Definition {
 game_stl::String Name,Blend,Technique;
 float Intensity,Width,Height,Angle,Fadeout;
 std::uint8_t Permanent,Padding75[3];
 std::uint32_t SlotScale;std::uint8_t RandomRotate,Padding7d[3];
 std::uint32_t RandomSize,Padding84;game_stl::Vector<std::uint64_t> UV;
};
static_assert(sizeof(Decal_FX_Definition)==0xa0 && offsetof(Decal_FX_Definition,UV)==0x88);
struct Decal_FX_Node {foundation::StringTreeLinks Links;std::uint32_t CRC,Padding;Decal_FX_Definition* Value;};
struct Decal_FX_Tree {foundation::StringTreeLinks* Head;std::uint64_t Count;};
struct Decal_FX_Manager {
 std::uint8_t Loaded,Padding[7];game_stl::String Filename;std::uint64_t Timestamp;Decal_FX_Tree Objects;
};
static_assert(sizeof(Decal_FX_Node)==0x30 && sizeof(Decal_FX_Manager)==0x40 && offsetof(Decal_FX_Manager,Objects)==0x30);
void Construct_Decal_FX_Manager(Decal_FX_Manager&);
void Clear_Decal_FX_Manager(Decal_FX_Manager&) noexcept;
void Destroy_Decal_FX_Manager(Decal_FX_Manager&) noexcept;
Decal_FX_Manager& Terrain_Decal_Database();
void Shutdown_Terrain_Decal_Database() noexcept;
// Reuses the native IQ storage/string cleanup; UV records have no owned pointees.
void Tidy_Decal_FX_Definition(void*) noexcept;
void Parse_Decal_FX_Definition(void*,void*);
std::int32_t Decal_FX_Parse_Depth() noexcept;
bool Load_Decal_FX_Database(Decal_FX_Manager&,const game_stl::String&);
Decal_FX_Definition* Find_Decal_FX(Decal_FX_Manager&,const char*);
}
