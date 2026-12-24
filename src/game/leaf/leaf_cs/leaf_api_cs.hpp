#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
std::uint32_t Query_Regional_Path_Flags_CS(void* self, const std::int32_t* cell, std::int32_t layer); // 0x14050e610
float Path_Position_Threat_Multiplier_CS(void* self, const float* position); // 0x1405a38a0
float Object_Team_Cost_CS(void* self, void* object); // 0x1405b0ec0
bool Remove_Compact_Pointer_CS(void* self, void* value); // 0x14059ef20
void* Collect_List_Entries_By_ID_CS(void* self, void* output, std::int32_t id); // 0x140537960
void* Collect_List_Entries_By_Owner_CS(void* self, void* output, void* owner, std::uint32_t category); // 0x140537a00
float* Interpolate_Path_Position_CS(void* self, float* output, std::uint32_t index, float amount); // 0x14054fd70
bool Validate_Respawn_Times_CS(void* self, void* values, const char* tag); // 0x140619d00
bool Set_Terrain_Position_Height_CS(void* self, float* position); // 0x1405e9c30
std::uintptr_t Release_Matching_References_CS(void* self, void** reference); // 0x14060d140
float Object_Recovery_Duration_CS(void* self); // 0x14058ba40
void Step_Locomotor_Speed_CS(void* self, float requested); // 0x14062d520
void Turn_Object_Using_Angle_Budget_CS(void* self, const float* target, float* budget); // 0x14061e730
void Turn_Controller_Using_Angle_Budget_CS(void* self, const float* target, float* budget); // 0x14061e840
std::uint8_t Load_Eleven_Parameter_Groups_CS(void* self, ChunkReaderClass* reader); // 0x1405366b0
void* Merge_Eleven_Parameter_Groups_CS(void* self, void* source); // 0x140536570
void Initialize_Random_Turn_CS(void* self, void* object, void* output); // 0x140623fe0
}
