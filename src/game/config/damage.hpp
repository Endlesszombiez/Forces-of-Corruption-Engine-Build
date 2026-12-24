#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
struct Damage_Rule {game_stl::String Damage,Armor;float Weight;std::uint32_t Padding;};
static_assert(sizeof(Damage_Rule)==0x48);
// Retain the recovered ABI so the real matrix builder and query routines can
// operate on owned storage. The prefix is never interpreted as GameConstants.
struct Damage_Storage {
    std::uint8_t Prefix[0x1660];
    game_stl::Vector<game_stl::String> Damage,Armor;
    game_stl::Vector<Damage_Rule> Rules;
    std::int32_t DamageCount;std::uint32_t Pad16ac;
    game_stl::Vector<std::uint32_t> DamageHashes;
    std::int32_t ArmorCount;std::uint32_t Pad16cc;
    game_stl::Vector<std::uint32_t> ArmorHashes;
    float Matrix[128][128];
};
static_assert(offsetof(Damage_Storage,Damage)==0x1660&&offsetof(Damage_Storage,Rules)==0x1690);
static_assert(offsetof(Damage_Storage,DamageCount)==0x16a8&&offsetof(Damage_Storage,ArmorCount)==0x16c8);
static_assert(offsetof(Damage_Storage,Matrix)==0x16e8&&sizeof(Damage_Storage)==0x116e8);
const char* Default_Damage_Name() noexcept;
std::uint32_t Default_Damage_Hash() noexcept;
void Construct_Damage_Configuration(void* owner);
void* Reset_Damage_Configuration(void* owner);
void Destroy_Damage_Configuration(void* owner) noexcept;
void Bind_Damage_Configuration(void* owner);
const Damage_Storage& Damage_Configuration_For(void* owner);
void* Current_Damage_Source(); // Explicit binding required; never reads image data.
std::int32_t Find_Damage_Index(std::uint32_t hash);
std::int32_t Find_Armor_Index(std::uint32_t hash);
void Build_Damage_Configuration(void* owner);
bool Apply_Damage_Property(void* owner,const game_stl::String& name,const game_stl::String& value);
// WL recursion belongs to this native parser, including exception unwinding.
std::int32_t& Game_Constants_Parse_Depth() noexcept;
}
