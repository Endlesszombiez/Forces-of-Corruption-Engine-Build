#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::resources {
struct Hardpoint_Record {
 game_stl::String Name;std::uint32_t NameFlags;char Pad24[4];game_stl::String TypeName;std::int32_t Type;std::uint32_t Flags;std::uint8_t Enabled;char Pad51[3];std::uint32_t Empty54[2];char Pad5c[4];
 game_stl::String Names[13];std::uint64_t Empty200;foundation::Name_Reference Pair208,Pair218;float Scale,Health;std::uint64_t One230,Empty238;void* Resources[2];float Modifiers[77];std::uint8_t ModifierFlags[77],Options[8];char Pad3d9[7];game_stl::List Entries;DynamicVectorClass<game_stl::String> Categories;std::uint64_t CategoryMask;game_stl::String CategoryName;void* Empty430;foundation::Name_Reference Pair438;float Weight;char Pad44c[4];game_stl::String Text450;float Factor,Limit,Empty478;char Pad47c[4];game_stl::String Text480;std::uint64_t Empty4a0[4];float FinalScale,Angle,Arc;
};
static_assert(sizeof(Hardpoint_Record)==0x4d0&&offsetof(Hardpoint_Record,Entries)==0x3e0&&offsetof(Hardpoint_Record,Pair438)==0x438);
template<class T> struct Hardpoint_Node {foundation::StringTreeLinks Links;std::uint32_t Key,Padding;T Value;};
template<class T> struct Hardpoint_Tree {foundation::StringTreeLinks* Head;std::uint64_t Size;};
struct Hardpoint_File {game_stl::String Filename;std::uint64_t Timestamp;};
struct Hardpoint_Manager {std::uint8_t Loaded,Padding[7];game_stl::String Filename;Hardpoint_Tree<Hardpoint_Record*> Objects;Hardpoint_Tree<Hardpoint_File> Files;};
static_assert(sizeof(Hardpoint_Manager)==0x48&&offsetof(Hardpoint_Manager,Objects)==0x28&&sizeof(Hardpoint_Node<Hardpoint_File>)==0x50);
void Construct_Hardpoint_Manager(Hardpoint_Manager&);
void Clear_Hardpoint_Manager(Hardpoint_Manager&) noexcept;
void Destroy_Hardpoint_Manager(Hardpoint_Manager&) noexcept;
Hardpoint_Manager* Hardpoints();
void Destroy_Hardpoints() noexcept;
void Destroy_Hardpoint_Record(Hardpoint_Record&) noexcept;
void Assign_Hardpoint_Record(Hardpoint_Record&,const Hardpoint_Record&);
void Parse_Hardpoint_Record(Hardpoint_Record&,void* cursor);
std::int32_t Hardpoint_Parse_Depth() noexcept;
bool Load_Hardpoint_Database(Hardpoint_Manager&,const game_stl::String&,bool reload);
void Refresh_Hardpoint_References(void*);
}
