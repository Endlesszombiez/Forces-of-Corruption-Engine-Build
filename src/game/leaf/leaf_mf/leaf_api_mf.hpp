#pragma once
#include <cstdint>

namespace leaf {
void Unload_Save_Library_MF(void* self); // 0x140052870
std::uintptr_t Advance_Terrain_MF(void* self, float delta); // 0x1401322d0
std::uintptr_t Remove_Terrain_Decal_MF(void* self, void* decal); // 0x1401370f0
std::uint32_t Detach_Terrain_Renderable_MF(void* self, void* object); // 0x140137350
std::uintptr_t Cache_Sampler_State_MF(std::uint32_t sampler, std::int32_t state, std::uint32_t value); // 0x140177b10
std::uint32_t Draw_Primitive_MF(std::uint32_t type, std::uint32_t first, std::uint32_t count); // 0x140177e90
std::uint32_t Create_Vertex_Buffer_MF(std::uint32_t length, std::uint32_t usage, std::uint32_t format, std::uint32_t pool, void* out); // 0x140177f50
std::uint32_t Set_Registry_Binary16_MF(void* key, const char* name, const void* data); // 0x1401a7090
std::uint32_t alD3dEyePosParam_Apply_MF(void* self, void* owner); // 0x1401ad010
std::uint32_t alD3dTimeParam_Apply_MF(void* self, void* owner); // 0x1401ad3e0
std::uint32_t alD3dDistanceFadeParam_Apply_MF(void* self, void* owner); // 0x1401ad500
std::uint32_t alD3dShadowExtrusionParam_Apply_MF(void* self, void* owner); // 0x1401ad7d0
std::int32_t Show_Xml_Parse_Error_MF(void* self, const char* error); // 0x14023abb0
void* Construct_Locked_Pair_MF(void* self); // 0x14023c310
std::uintptr_t Detach_Game_Object_MF(void* self, void* object); // 0x1402b6890
std::uintptr_t Add_To_Selected_Scene_MF(void* self, void* object, std::uintptr_t alternate, std::uintptr_t overlay); // 0x1402de6d0
std::uintptr_t Render_Preview_MF(void* self); // 0x140356920
std::uintptr_t LandModeClass_Set_Camera_MF(void* self, void* camera); // 0x1403bb6a0
std::uint32_t WithdrawlEventClass_Execute_MF(void* self); // 0x1404adf40
std::uint32_t TaskForceClass_Withdraw_MF(void* self); // 0x1405fdd50
std::uintptr_t SpaceObstacleBehaviorClass_Apply_Mask_MF(void*, void* object); // 0x1406326b0
std::uint32_t Add_Plan_Behavior_MF(void* self, void* object); // 0x140725910
} // namespace leaf
