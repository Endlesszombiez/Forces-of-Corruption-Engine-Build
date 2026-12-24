#pragma once
#include <cstdint>
namespace leaf {
void Clear_Targeting_Reticles_PA(void* self); // 0x14003f220
void Clear_Global_Texture_Rectangles_PA(); // 0x1400fca60
std::uintptr_t Add_Unique_Emitter_PA(void* self, void* emitter); // 0x140143190
void* Assign_SubMesh_PA(void* self, const void* source); // 0x14014de10
bool alParticleGroup_Clear_PA(void* self, std::uint8_t detach); // 0x140172a60
std::uintptr_t alParticleGroup_Set_Parent_PA(void* self, void* parent); // 0x1401737b0
std::uint32_t Refresh_Effect_Parameters_PA(void* self); // 0x14018cfb0
void alD3dEffect_Clear_PA(void* self); // 0x1401b0540
std::uint32_t Reset_Extension_Callbacks_PA(); // 0x1401d4730
void Clear_Texture_Control_Tint_PA(void* self); // 0x1401eaf00
void* Next_Mode_Record_PA(void* self); // 0x14028a7a0
bool Can_Use_Selection_On_Target_PA(void* unused, void* source, void* target); // 0x1402e6020
void* Clear_Radar_Entries_PA(void* self); // 0x1403567c0
void* GameObject_Get_Bounds_PA(void* self); // 0x1403982b0
float Sum_Object_Footprints_PA(void* self); // 0x14041b4a0
void Restart_Modal_Rectangles_PA(void* self); // 0x14044cb60
std::uint32_t Reset_Modal_Rectangles_PA(void* self); // 0x14044cfc0
void Remove_Build_Task_From_Lists_PA(void* self, void* task); // 0x1404d4ee0
std::uintptr_t ProjectileDataPackClass_Reset_PA(void* self); // 0x14055b570
bool Grid_Cell_Has_Disallowed_Obstacle_PA(void* self, std::int32_t x, std::int32_t y, void* player); // 0x140656fe0
} // namespace leaf
