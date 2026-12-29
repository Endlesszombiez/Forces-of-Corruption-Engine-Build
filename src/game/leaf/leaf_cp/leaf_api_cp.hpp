#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void* Find_Goal_By_Name_CP(void* self, const void* name); // 0x14066f010
bool Current_Path_Cell_Is_Passable_CP(const std::int32_t* cell); // 0x14067cd80
void* Pick_Cumulative_Weighted_Entry_CP(void* self); // 0x140698de0
void Reserve_Position_CP(const float* position);
void Remove_Reserved_Position_CP(void* self); // 0x1406a1930
bool Apply_Player_Type_Effect_CP(void* self, void* object, void* player); // 0x1406ff5d0
bool Remove_Player_Type_Effect_CP(void* self, void* object, void* player); // 0x1406ff980
void Collect_Related_Player_IDs_CP(void* self, void* object, void* output); // 0x1406f1130
void Record_Related_Playable_Players_CP(void* self, void* object, void* output); // 0x1407038b0
void Register_Object_Triple_Signals_CP(void* self, void* object); // 0x1406ae570
void Change_Target_And_Register_Signal_CP(void* self, void* reference, void* sender, std::int32_t signal); // 0x1406afe00
void Register_Object_Completion_CP(void* self, void* object, std::uint8_t alternate); // 0x14072bfe0
void Change_Completion_Reference_CP(void* self, void* reference, void* target); // 0x14072c090
void Retain_First_Target_And_Register_CP(void* self, void* target); // 0x1406d05c0
void Set_Pointer_Goal_Priorities_CP(void* self, void* goal, std::uint8_t positive, std::int32_t priority); // 0x1406bb670
void Set_Category_Goal_Priorities_CP(void* self, std::int32_t category, std::uint8_t positive, std::int32_t priority); // 0x1406bb710
std::uint8_t Save_Spatial_Tree_CP(void* self, ChunkWriterClass* writer); // 0x1406b5660
}
