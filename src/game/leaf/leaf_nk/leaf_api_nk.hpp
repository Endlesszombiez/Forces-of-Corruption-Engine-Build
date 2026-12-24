#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Sound_Globals_NK(); // 0x140017520
float* Compute_Edge_Scroll_NK(void* self, float* result, const float* cursor, std::uint32_t time); // 0x14003c360
void* Erase_Resource_Hash_Range_NK(void* self, void* begin, void* end); // 0x140048a20
std::uintptr_t alTerrain_Update_Shadow_NK(void* self, const float* direction); // 0x140133dd0
std::uintptr_t alTerrain_Render_Query_NK(void* self); // 0x140136880
void* Copy_Mesh_State_NK(void* self, const void* source); // 0x140145770
void Focus_Next_Edit_Gadget_NK(void* self, void* current); // 0x1401e1d30
void* PlanetaryBehaviorClass_Next_Ground_Base_NK(void* self, void* object); // 0x1403f8c40
void StarshipLocomotorBehaviorClass_Decelerate_NK(void* self); // 0x1406228c0
void StarshipLocomotorBehaviorClass_Update_Turn_NK(void* self, void* object, void* movement); // 0x140622e90
std::uintptr_t TacticalPerceptionGridClass_Remove_Object_NK(void* self, void* signal); // 0x1406585f0
bool MovingVsMovingCollisionClass_Heading_Compatible_NK(void* self, void* path); // 0x14067ee60
} // namespace leaf
