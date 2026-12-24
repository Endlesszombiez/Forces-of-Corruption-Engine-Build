#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void Configure_Preview_Camera_PI(void* key); // 0x140106e60
void Capture_Glyph_Channel_PI(void* self, std::uint16_t index); // 0x140270100
void Select_Approach_Point_PI(void* self, void* source, void* target, std::uint32_t mode); // 0x1403ad880
float Formation_Clearance_PI(void* self); // 0x14041a5c0
bool Compatible_Path_Groups_PI(void* first, void* second); // 0x140424ef0
void Destroy_Named_Owner_PI(void* self); // 0x140445e10
bool Initialize_Modal_Rectangles_PI(void* self, void* context); // 0x14044ce30
void Destroy_Container_Owner_PI(void* self); // 0x1404e8a20
bool Save_Timed_Collections_PI(void* self, ChunkWriterClass* writer); // 0x1405278a0
bool Within_Firing_Arc_PI(void* self, const void* transform, const float* target); // 0x14054c2f0
bool Save_Fixed_Record_PI(void* self, ChunkWriterClass* writer); // 0x140584290
bool Check_Grid_Path_PI(void* self, const float* start, const float* end, float threat, float* distance); // 0x1405a51f0
bool Save_Child_Owner_PI(void* self, ChunkWriterClass* writer); // 0x140614ac0
bool Pair_Faces_Away_PI(void* self); // 0x14067eb90
std::uintptr_t Destroy_Text_Crawl_PI(void* self); // 0x1406b6370
}
