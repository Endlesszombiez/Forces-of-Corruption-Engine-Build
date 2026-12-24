#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Get_Active_Mode_LZ(void* self); // 0x140047920
std::uint32_t Release_Preview_Texture_LZ(); // 0x140102170
std::uintptr_t Refresh_Terrain_Renderer_LZ(void* self); // 0x140133d90
std::int32_t Hide_Device_Cursor_LZ(); // 0x14013eac0
void* alHModel_Get_Transform_LZ(void* self); // 0x14013f890
std::int32_t Set_Cached_Pixel_Shader_LZ(void* shader); // 0x140177960
std::uintptr_t alD3dEffectInstance_Commit_Pass_LZ(void* self, std::uint32_t pass); // 0x14018b630
std::uintptr_t alD3dEffectInstance_End_LZ(void* self); // 0x14018b670
std::uint32_t Release_Depth_Surface_LZ(void* self); // 0x140198ad0
std::uintptr_t Release_First_Particle_LZ(void* self); // 0x14019dc60
std::uint32_t alD3dEffectStateManager_Set_NPatch_Mode_LZ(void*, float segments); // 0x1401b53d0
std::int32_t Set_Registry_Binary_LZ(void* self, const char* name, const std::uint8_t* data, std::uint32_t bytes); // 0x14021fc90
std::uintptr_t ModelClass_Set_Transform_LZ(void* self, void* transform); // 0x140265fb0
void Render_Active_Mode_LZ(void* self, float elapsed); // 0x14028c500
std::uintptr_t Render_Command_Bar_Scene_LZ(void* self); // 0x140301100
std::uintptr_t ModelComponentClass_Activate_LZ(void* self); // 0x14034d1b0
std::uintptr_t TextComponentClass_Refresh_Text_LZ(void* self); // 0x140350c70
void Show_Tutorial_LZ(void* self, const char* text, std::uint8_t flag); // 0x140446c70
void Show_Story_Summary_LZ(); // 0x14047edf0
std::uintptr_t PlanDefinitionManagerClass_Delete_Plan_LZ(void*, void* plan); // 0x1404e7150
bool EatAttackAbilityClass_End_If_Victim_LZ(void* self, void* eater, void* victim); // 0x1406f7e80
}
