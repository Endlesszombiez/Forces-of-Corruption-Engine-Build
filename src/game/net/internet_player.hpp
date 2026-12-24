#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::net {
struct Clan_Record {std::uint64_t Id;game_stl::String Text;};
static_assert(sizeof(Clan_Record)==0x28 && offsetof(Clan_Record,Text)==8);
struct Player_Record16 {std::uint64_t Words[2];};
struct Player_Value {float X,Y;};
static_assert(sizeof(Player_Value)==8);
struct Internet_Player {
    game_stl::WString Name,Text20,Text40;
    std::uint8_t Unknown60[0x68];
    game_stl::WString TextC8,TextE8;
    std::uint8_t Unknown108[0x18];
    DynamicVectorClass<Clan_Record> Clans;
    std::uint8_t Unknown138[8];
    game_stl::Vector<Player_Record16> Records;
    std::uint8_t Unknown158[0x10];
    game_stl::String Text168,Text188;
    std::uint8_t Unknown1a8[0x10];
    DynamicVectorClass<Player_Value> Values;
    std::uint8_t Unknown1d0[8];
};
static_assert(sizeof(Internet_Player)==0x1d8);
static_assert(offsetof(Internet_Player,Clans)==0x120 && offsetof(Internet_Player,Records)==0x140);
static_assert(offsetof(Internet_Player,Text168)==0x168 && offsetof(Internet_Player,Values)==0x1b8);
using Internet_Players=game_stl::Vector<Internet_Player>;
void Initialize_Player_Vectors(void*) noexcept;
void Destroy_Internet_Player(void*) noexcept;
void* Delete_Internet_Player(void*,std::uint32_t flags) noexcept;
void Destroy_Internet_Players(void*) noexcept;
void* Delete_Clan_Record(void*,std::uint32_t flags) noexcept;
void Destroy_Clan_Vector(void*) noexcept;
void Destroy_Player_Value_Vector(void*) noexcept;
void* Delete_Clan_Vector(void*,std::uint32_t flags) noexcept;
void* Delete_Player_Value_Vector(void*,std::uint32_t flags) noexcept;
}
