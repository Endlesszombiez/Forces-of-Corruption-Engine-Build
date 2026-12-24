#pragma once
#include <cstdint>
namespace leaf {
void* Reset_DrawText_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity); // 0x1400224e0
void* Reset_RefCount_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity); // 0x1400484a0
void Reset_Renderable_Children_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity); // 0x14012f160
void Set_Device_Gamma_MT(std::uint32_t chain, float gamma); // 0x1401790c0
void GUIGadgetVScrollbarClass_Set_Position_MT(void* self, float position); // 0x1401ed390
std::uint32_t ModelClass_Get_Bounds_MT(void* self, void* output); // 0x140264920
std::int32_t Measure_Wide_Text_MT(void* self, const void* text); // 0x140270450
bool Read_Model_Micro_Fields_MT(void* self, void* stream); // 0x14027b6f0
std::uint32_t Calculate_Clamped_Byte_MT(void* self, void* operation); // 0x1402800d0
void* Reset_Player_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity); // 0x1402980c0
void HeroClashManagerClass_Destroy_MT(void* self); // 0x14056c2f0
std::uint32_t Copy_Player_Record_Defaults_MT(void* unused, void* object, void* player); // 0x140657ce0
void Clear_Image_Rect_Colors_MT(void* self); // 0x1401eae20
std::uintptr_t Dispatch_Story_Event_MT(void* self, std::int32_t event, void* player, void* first, void* second); // 0x1405306b0
void Destroy_Lua_Function_Vectors_MT(void* begin, void* end); // 0x140688150
void Reset_Weighted_Lua_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity); // 0x1406a4270
}
