#pragma once
#include <cstdint>

namespace leaf {
std::int32_t alD3dEffect_Begin_Pass_LW(void* self, std::uint32_t pass); // 0x1401ae520
std::int32_t alD3dEffect_End_Pass_LW(void* self); // 0x1401ae540
std::uint64_t Query_Performance_Counter_LW(); // 0x140216490
std::uint32_t Audio_File_Read_LW(void* file, void* buffer, std::uint32_t bytes); // 0x14021d730
float DrawTextClass_Half_Height_LW(void* self); // 0x14025b670
std::int32_t Remove_Memory_Font_LW(void* unused, void* resource); // 0x140261260
void* SceneClass_Get_Root_LW(void* self); // 0x140267a50
void* FillRectClass_Translate_LW(void* self, float x, float y); // 0x140268310
}  // namespace leaf
