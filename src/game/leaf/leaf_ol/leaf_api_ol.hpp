#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Signed_Path_Separation_OL(void* unused, void* first, void* second, float* distance); // 0x140412bf0
void* Construct_Config_OL(void* self); // 0x14044fbf0
bool Save_Flags_And_Arrays_OL(void* self, ChunkWriterClass* writer); // 0x1404958c0
std::uint32_t Save_Plan_Collections_OL(void* self, ChunkWriterClass* writer); // 0x140497d10
void Initialize_Motion_Curve_OL(void* self); // 0x14049b680
std::uint32_t Add_Track_Transition_OL(void* track, const float* first, const float* second, const float* target); // 0x14049e570
std::uintptr_t Move_Records24_OL(void* self, std::int32_t destination, std::int32_t source, std::int32_t count); // 0x1404bad70
void* Construct_Special_Ability_Data_OL(void* self); // 0x140565010
void Insert_Speed_Transition_Keys_OL(void* self, void* keys); // 0x14059e080
std::uint64_t Compute_Grid_Endpoints_OL(void* self); // 0x1405a1910
float Remaining_Path_Projection_OL(void* self, const float* position); // 0x1405c5530
std::uint32_t Save_Named_Children_OL(void* self, ChunkWriterClass* writer); // 0x140614d60
bool Save_Motion_Collections_OL(void* self, ChunkWriterClass* writer); // 0x140658a80
bool Compute_All_Pairs_Paths_OL(void* source, void* distances, void* nextHops); // 0x140662140
bool Save_Animation_Collections_OL(void* self, ChunkWriterClass* writer); // 0x14073ffa0
}
