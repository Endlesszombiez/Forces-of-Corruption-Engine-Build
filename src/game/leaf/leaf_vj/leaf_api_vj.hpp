#pragma once
#include <cstdint>
namespace leaf {
void Set_Auto_Resolve_Context_VJ(std::uint32_t context); // 0x1400a7f50
void Set_Auto_Resolve_Forces_VJ(void* first, void* second); // 0x140082e60
void Search_Text_Id_VJ(); // 0x1401227a0
void Save_Recording_VJ(std::int32_t action); // 0x1400e14d0
void Set_List_Active_VJ(void* self, std::uint8_t active); // 0x1401d1790
void Add_List_Image_Row_VJ(void* self, const void* text, std::uint32_t id, const float* foreground, const float* background, std::uint32_t data, std::uint8_t select, std::uint8_t refresh, const char* image); // 0x1401cb500
}
