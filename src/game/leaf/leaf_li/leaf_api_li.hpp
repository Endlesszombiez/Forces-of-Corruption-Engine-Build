#pragma once
#include <cstdint>

namespace leaf {
float Terrain_Smoothed_Normal_LI(void* self, std::int32_t x, std::int32_t y, float* out); // 0x140135b80
void* Copy_Camera_State_LI(void* destination, const void* source); // 0x140140280
void* Insert_Moved_Asset_LI(void* self, void* result, void* value); // 0x140144d00
void* Construct_Render_Task_State_LI(void* self, void* context, void* target); // 0x140148db0
void* Init_Defaults_10_LI_Entry(void* self); // 0x1401a2080
void Accumulate_Spatial_Bucket_Bounds_LI(void* self, float* out); // 0x1401496d0
bool Save_Spline_Owner_LI(void* self, void* stream); // 0x140154270
std::uint32_t Draw_Debug_Path_LI(void* self); // 0x14015b180
void Fill_Debug_Path_And_Crosses_LI(void* self); // 0x14015bf20
void Initialize_Rotated_Debug_Tables_LI(); // 0x14016b3d0
void* Partition_Descending_Values_LI(void* result, void* first, void* last); // 0x14016cbf0
void* Partition_Ascending_Values_LI(void* result, void* first, void* last); // 0x14016d700
void* Partition_Ascending_Float_Pairs_LI(void* result, void* first, void* last); // 0x14016da70
void* Advance_Frame_Statistics_LI(float elapsed); // 0x14017b420
void* Partition_Descending_Objects_LI(void* result, void* first, void* last); // 0x140184ce0
std::uintptr_t Emit_Render_Batches_LI(void* unused0, void* unused1, const std::uint32_t* state); // 0x140191590
std::uint32_t Advance_Stride2_Cursor_LI_Entry(std::int32_t delta, void** address, std::int32_t* value); // 0x1401802b0
}
