#pragma once
#include <cstdint>
namespace leaf {
void Save_Replay_VH(); // 0x1400e1d30
void Add_List_Row_VH(void* self,void* columns,std::uint32_t id,std::uint32_t data,std::uint8_t select,std::uint8_t update,const char* image); // 0x1401cc020
std::uint32_t Get_Graphics_Detail_VH(std::uint32_t index,void* output); // 0x14025f0f0
std::uint32_t Parse_Text_Group_VH(void* parser,void** iterator,void* end,void* list); // 0x1401dc440
void Search_Sound_List_VH(); // 0x1400e82e0
void Refresh_Evaluator_Categories_VH(void* self,void* object); // 0x1406d3220
void Show_Stored_Password_VH(); // 0x1400b4ab0
}
