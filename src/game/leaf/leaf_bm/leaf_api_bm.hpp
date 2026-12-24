#pragma once
#include <cstdint>

namespace leaf {
void Reset_Game_List_View(std::uint32_t view); // 0x1400c1cc0
void Toggle_Game_List_Sort(std::int32_t column, std::uint32_t dialog); // 0x1400c3650
void Close_Mouse_Pointer_Dialog(); // 0x1400c6fa0
void Close_Connection_Dialog(); // 0x1400c7c50
void Close_Neutralize_Hero_Dialog(); // 0x1400d21a0
void Close_Data_Chart_Dialog(); // 0x1400d6410
void Close_Skirmish_Settings_Dialog(); // 0x1400eb170
void Close_Slice_Selection_Dialog(); // 0x1400f5340
void Close_Planet_Income_Dialog(); // 0x14010fcb0
void Close_Fleet_Chart_Dialog(); // 0x140114d70
bool Is_Subobject_In_Bone_Chain(void* self, std::int32_t subobject, std::int32_t bone); // 0x14012dae0
void* Get_Attachment_List_Iterator(void* self, void* out); // 0x14012dc40
void Free_Terrain_Shadow_Geometry(void* self); // 0x1401306d0
void Translate_Affine_Matrix(void* self, const void* translation); // 0x140130a80
void Set_Terrain_Cell_Storage_Enabled(void* self, std::uint8_t enabled); // 0x140133aa0
void Get_Terrain_Palette_Vector(void* self, std::int32_t x, std::int32_t y, void* out); // 0x140135b10
void Get_Terrain_Patch_Bounds(void* self, std::int32_t x, std::int32_t y, std::int32_t* left, std::int32_t* right, std::int32_t* top, std::int32_t* bottom); // 0x140136150
std::uint32_t Get_Graphics_Vendor_Id(); // 0x14013f2b0
} // namespace leaf
