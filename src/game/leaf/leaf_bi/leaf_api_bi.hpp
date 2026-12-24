#pragma once
#include <cstdint>
namespace leaf {
void Write_Locked_Pixel(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t pixel); // 0x14018dd30
void Read_Locked_Pixel(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t* pixel); // 0x14018dd60
void Update_Depth_Range_Coefficients(); // 0x140197f10
std::uint8_t Query_Quantized_Tree(void* self, void* vertices, std::uint32_t stride, void* triangles, void* query); // 0x1401a26f0
void Number_Bounds_Tree(void* self, std::uint32_t* next); // 0x1401a4150
std::uint32_t Count_Bounds_Tree(void* self); // 0x1401a46f0
bool Write_Vector3_Micro_Chunk(void* writer, std::uint8_t id, const void* vector); // 0x1401a4a70
void Bind_And_Read_Vertex_Range(void* self, std::uint32_t* first, std::uint32_t* count, std::uint8_t consume); // 0x1401acef0
void* Init_Vertex_Snapshot(void* self); // 0x1401b4990
void* Init_Terrain_Tree(void* self); // 0x1401b9eb0
void Number_Terrain_Tree(void* self, std::uint32_t* next); // 0x1401ba470
void* Delete_Terrain_Tree(void* self, std::uint32_t flags); // 0x1401ba4b0
void* Init_Terrain_Water_Patch(void* self); // 0x1401bb1a0
void Show_Last_System_Error(); // 0x1401bdcb0
void Set_Named_Control_Flag_138(void* self, std::int32_t id, const void* name, std::uint8_t flag); // 0x1401c2690
void Dispatch_Dialog_Nine(void* unused, void* dialog, void* value, std::uint32_t index, void* a5, void* a6, std::uint32_t a7, std::uint8_t a8, std::uint8_t a9, std::uintptr_t a10); // 0x1401c3e70

}
