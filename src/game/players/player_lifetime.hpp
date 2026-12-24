#pragma once
#include <cstdint>
namespace engine::players {
void* New_Player();
void* New_Named_Player(const void* name);
void Install_Player_Tables(void*) noexcept;
void* Player_Vector_Table(std::uintptr_t identity) noexcept;
void Install_Player_Vector(void*,std::uintptr_t identity) noexcept;
// 8159c8 stores borrowed player pointers; cleanup never releases pointees.
void Destroy_Borrowed_Player_Vector(void*);
void* Delete_Borrowed_Player_Vector(void*,std::uint32_t);
void Destroy_Player_Vector(void*,std::uintptr_t identity);
void Clear_Player_Map(void*);
void Destroy_Player_Map(void*);
void Destroy_Player_Names(void*);
void* Delete_Player(void*,std::uint32_t);
void* Delete_Player_Reference(void*,std::uint32_t);
}
