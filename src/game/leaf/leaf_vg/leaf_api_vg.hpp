#pragma once
#include <cstdint>
namespace leaf {
bool Advance_Movement_Along_Path_VG(void* self); // 0x140620820
void Show_Auto_Resolve_Dialog_VG(std::uint8_t defer); // 0x140082fe0
void Initialize_Retry_Dialog_VG(); // 0x1400dca70
void Show_Internet_Wait_Dialog_VG(void* text, std::uint32_t delay, std::uint32_t mode); // 0x1400a7570
void Show_Droid_Log_Dialog_VG(); // 0x14009c9f0
void Rebuild_Optional_Control_Text_VG(void* self, std::uintptr_t unused, const float* primary, const float* secondary); // 0x1401f85a0
void* Create_Remove_Story_Goal_Event_VG(void* self, void* source, std::int32_t trigger); // 0x1404be210
std::int32_t Initialize_Shadow_Registry_VG(); // 0x140018440
std::uint32_t Load_Localization_Table_VG(void* self, const char* filename, void* output); // 0x1401fc040
std::uint32_t Check_Spatial_Collision_Peers_VG(void* self, void* object, const float* start, const float* target, void* spatial, float* output); // 0x140679aa0
}
