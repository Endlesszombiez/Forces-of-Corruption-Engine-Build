#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ability {
inline constexpr std::size_t Record_Count=77;
struct Record {
    game_stl::String Icon;
    std::uint8_t Active;std::uint8_t Padding21[3];std::int32_t Command;
    union {std::uint32_t All;struct {std::uint8_t Enabled,Toggle,Target,Visible;} Bytes;} Flags;
    std::uint8_t Alternate;std::uint8_t Padding2d[3];
};
static_assert(sizeof(Record)==0x30 && offsetof(Record,Active)==0x20 && offsetof(Record,Command)==0x24);
static_assert(offsetof(Record,Flags)==0x28 && offsetof(Record,Alternate)==0x2c);
// Default records exist before use; icons/loaded flags are populated only at the
// recovered application load stage. All compatibility views share this storage.
Record* Records();
template<class T=void>T* Table_As(){return reinterpret_cast<T*>(Records());}
void Reset_Records();
void Destroy_Records() noexcept;
std::int32_t Initialize_Records_At_Exit();
std::int32_t Command(const void* table,std::uint32_t index);
std::uint8_t Flag20(const void* table,std::uint32_t index);std::uint8_t Flag28(const void* table,std::uint32_t index);std::uint8_t Flag29(const void* table,std::uint32_t index);std::uint8_t Flag2a(const void* table,std::uint32_t index);std::uint8_t Flag2b(const void* table,std::uint32_t index);std::uint8_t Flag2c(const void* table,std::uint32_t index);}
