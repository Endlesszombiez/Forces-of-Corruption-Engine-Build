#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Has_No_Active_Locomotion_PP(void* unused, void* object); // 0x14003b070
std::uint32_t Query_Nearest_Terrain_Ray_PP(void* self, const float* position, const float* matrix, void* scene); // 0x140137390
std::uint32_t Select_Reference_Display_PP(std::uint8_t reference, void* monitor); // 0x140179760
std::uint32_t Release_Render_Resources_PP(); // 0x14017a420
std::uint64_t Set_Global_Stage_Transform_PP(std::int32_t stage, std::uint32_t mode, const float* matrix); // 0x14017f6f0
void* Construct_Composite_Block_PP(void* self); // 0x14021c140
std::uintptr_t Dispatch_Map_Button_One_PP(); // 0x140346880
std::uintptr_t Dispatch_Map_Button_Zero_PP(); // 0x1403468d0
void Append_Registered_Text_PP(void* self, const void* text); // 0x1404c4bb0
std::uint8_t Save_Object_Collection_PP(void* self, ChunkWriterClass* writer); // 0x1404f7e80
bool Check_Offset_Path_Edges_PP(void* self, const float* start, const float* end); // 0x1405a4c40
void Copy_Object_Color_PP(void* self, void* output); // 0x140631de0
bool Evaluate_Threat_PP(void* self, void* context, double* output); // 0x14072cf10
bool Evaluate_Defender_PP(void* self, void* unused, double* output); // 0x140735e10
bool Evaluate_Remaining_Population_PP(void* self, void* unused, double* output); // 0x140736700
}
