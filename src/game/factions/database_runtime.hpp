#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::factions {
struct Stamp {game_stl::String Name;std::uint64_t Time;};
struct Database {
 std::uint8_t Loaded;std::uint8_t Padding[7];DynamicVectorClass<void*> Objects;
 game_stl::String Filename;game_stl::Vector<Stamp> Stamps;
};
static_assert(sizeof(Database)==0x58 && offsetof(Database,Stamps)==0x40);
Database& Primary();
void Initialize_Database(Database&) noexcept;
// Native reset ignores inactive partial loads and retains vector allocations.
void Reset_Database(Database&);
// Complete owned teardown also handles inactive committed prefixes.
void Destroy_Database(Database&);
std::uint64_t Load_Database(Database&,const game_stl::String&);
void*& Converter_Slot();
void* Create_Converter(Database&);
void Clear_Converter(void*);
void* Delete_Converter(void*,std::uint32_t);
}
