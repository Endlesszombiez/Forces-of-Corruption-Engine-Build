#pragma once
#include <cstdint>
namespace leaf {
void Resize_Records16_PH(void* self, std::uint32_t count, std::uint8_t set_count, std::uint8_t copy_old); // 0x14019f400
void Resize_Registered_Text_PH(void* self, std::uint32_t count, std::uint8_t set_count, std::uint8_t copy_old); // 0x1404c50e0
void StoryEventClass_Destroy_PH(void* self); // 0x140450600
std::int32_t Update_Building_Level_PH(void* self); // 0x1404bdaa0
float Sample_Threat_Grid_PH(void* self, const float* position, void* player); // 0x140653ff0
void Assign_Binding_List_PH(void* self, void* first, void* last); // 0x1403ee6e0
bool StorySubPlotClass_Matches_PH(void* self, void* target, void* context, std::uint8_t skip_special); // 0x14052eb10
void Set_Mesh_Additive_PH(void* self, void* value); // 0x1405021f0
void Set_Cable_Collision_PH(void* unused, void* cable, std::uint32_t index, void* source, std::uint8_t add_plane); // 0x1406f3b80
std::uintptr_t alHModel_Update_Bounds_PH(void* self); // 0x14012def0
float Movement_Collision_Speed_PH(void* self, void* source, void* target); // 0x14067f130
void* Complete_Reference_Fixups_PH(); // 0x1401fe7c0
}
