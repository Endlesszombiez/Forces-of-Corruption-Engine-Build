#pragma once
#include <cstdint>
class ChunkReaderClass;
class ChunkWriterClass;
namespace leaf {
std::uint32_t Load_Evaluator_Fields_RL(void* self, ChunkReaderClass* reader); // 0x14066ccd0
void Rebuild_Region_Colors_RL(void* self); // 0x1403ba8d0
void Advance_Hero_Motion_RL(void* self, std::int32_t frame); // 0x1406acfb0
void Remove_All_Planet_Matches_RL(void* self, const void* name); // 0x14045ceb0
void Remove_Advancing_Planet_Matches_RL(void* self, const void* name); // 0x14045d800
void* Insert_Dword_Record_RL(void* self, void* result, const void* value); // 0x14052cf30
bool Check_Spatial_Clearance_RL(void* self, const void* position, float radius); // 0x14063bfc0
void Validate_Bonus_Ability_RL(void* self); // 0x1406f4ff0
std::uint8_t Save_Goal_System_RL(void* self, ChunkWriterClass* writer, std::uint8_t mode); // 0x1406ca9a0
void Set_Terrain_Overlay_Mode_RL(void* self, std::int32_t mode); // 0x1403bb870
void* Construct_Raster_Cache_RL(void* self); // 0x1401bfb50
float* Smooth_Predicted_Position_RL(void* self, float* output, std::int32_t frame, const float* input, std::uint8_t passthrough); // 0x1404a96d0
std::uint8_t Save_State_Records_RL(void* self, ChunkWriterClass* writer); // 0x14055f1c0
}
