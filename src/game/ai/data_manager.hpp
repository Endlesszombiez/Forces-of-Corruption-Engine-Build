#pragma once
#include "game/foundation/string_hash_lookup.hpp"
#include <cstdint>
namespace engine::ai {
struct Data_Manager {
    const void* Table;foundation::String_Hash_View Files;
    std::uint8_t Flag,Padding49[7];void* Planner;
    game_stl::Vector<std::uint32_t> Ids;game_stl::Vector<game_stl::String> Names;
};
static_assert(sizeof(Data_Manager)==0x88 && offsetof(Data_Manager,Files)==8 && offsetof(Data_Manager,Flag)==0x48 && offsetof(Data_Manager,Ids)==0x58 && offsetof(Data_Manager,Names)==0x70);
void* Construct_Data_Manager(void*);
void* Delete_Data_Manager(void*,std::uint32_t);
void* Get_Data_Manager();
void* Peek_Data_Manager() noexcept;
void* Data_Manager_Holder() noexcept;
void Destroy_Data_Manager();
void Reset_Data_Manager_Holder() noexcept;
std::int32_t Register_Data_Manager_Holder_Exit();
std::int32_t Register_Data_Manager_Exit();
}
