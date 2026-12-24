#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Save_First_Asset_KV(void* self, std::int32_t id, const char* path); // 0x140143510
void Rehash_String_Nodes_KV(void* self, std::uint64_t requested); // 0x140145230
void Update_Bone_Matrices_KV(void* self); // 0x140146030
bool Save_Geometry_State_KV(void* self, void* writer); // 0x14014f420
void Update_Geometry_Fade_KV(void* self, std::uint32_t* vertices, std::uint32_t* indices); // 0x14014ff60
void Emit_Lit_Geometry_KV(void* self, void** vertices, std::uint16_t** indices, std::uint32_t* base); // 0x1401501c0
void Emit_Geometry_KV(void* self, void** vertices, std::uint16_t** indices, std::uint32_t* base); // 0x1401503c0
bool Select_Nearest_Spline_Point_KV(void* self, const float* point); // 0x140159cf0
bool Erase_Selected_Spline_Point_KV(void* self); // 0x140159f10
std::uint8_t Draw_Spline_Point_Crosses_KV(void* self); // 0x14015bcd0
void Build_Texture_Matrix_KV(const float* parameters, float scale, const float* matrix, float* out); // 0x14015dbc0
void Advance_Particles_KV(void* self, float delta); // 0x1401670f0
void Median_Descending_KV(void* first, void* middle, void* last); // 0x14016c190
void Median_Ascending_KV(void* first, void* middle, void* last); // 0x14016c370
void Median_Ascending_Float_Pair_KV(void* first, void* middle, void* last); // 0x14016c580
std::uint32_t Adjust_Min_Heap_Record28_KV(void* first, std::int64_t hole, std::uint64_t count, const void* value); // 0x14016de10
std::uint64_t Sample_Byte_Curve_KV(void* self, std::uint8_t* out, std::int32_t count); // 0x14016fa40
void Sample_Float_Curve_KV(void* self, float* out, std::int32_t count); // 0x14016fc60
void Median_Descending_Pointers_KV(void* first, void* middle, void* last); // 0x140184b20
// Appended entry points for recovered helpers with internal linkage.
void* Erase_Pod44_KV_Entry(void* self, void* result, void* position); // 0x14015d6f0
bool Wrap_Vector_KV_Entry(void* self, const void* input, void* output); // 0x1401a5b10
std::uint32_t Blend_Byte_KV_Entry(void* self, std::uint8_t first, std::uint8_t second, float t, float lo, float hi); // 0x140170a20
float Blend_Float_KV_Entry(void* self, float first, float second, float t, float lo, float hi); // 0x140170b20
}
