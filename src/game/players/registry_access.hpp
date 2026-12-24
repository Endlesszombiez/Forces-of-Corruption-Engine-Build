#pragma once
#include <cstddef>
#include <cstdint>

namespace players {
inline constexpr std::size_t kRegistryBytes = 0x38;
inline constexpr std::int32_t kPlayerCapacity = 101;
using Selection_Callback=bool(*)(void*);
Selection_Callback& Current_Selection_Callback() noexcept;
void Install_Current_Selection_Callback() noexcept;
void* Primary_Storage() noexcept;
// Alternate player list at the recovered selection registry identity.
void* Alternate_Storage();
void Initialize_Alternate_Registry();
void Shutdown_Alternate_Registry();
template<class T,std::size_t Offset=0>T* Alternate_Field(){
 static_assert(Offset<kRegistryBytes);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Alternate_Storage())+Offset);
}
std::int32_t Primary_Count() noexcept;
// Transitional typed views for recovered source records and field aliases.
// All views resolve to the same engine-owned primary registry.
template<class T, std::size_t Offset = 0>
T* Primary_Field() noexcept {
    static_assert(Offset < kRegistryBytes);
    return reinterpret_cast<T*>(static_cast<unsigned char*>(Primary_Storage())+Offset);
}
void Append_Player(void* list, void* player);
void Rebuild_Index(void* list);
// Recovered1402948d0: first item whose child+10b is exactly byte 1.
void* Find_First_Player_With_Flag(void* list);
void Clear_List(void* list, bool release_owner_storage);
std::int32_t Find_Available_Id(const void* list, std::int32_t maximum);
int Initialize_Primary_Registry();
void Shutdown_Primary_Registry();
}  // namespace players
