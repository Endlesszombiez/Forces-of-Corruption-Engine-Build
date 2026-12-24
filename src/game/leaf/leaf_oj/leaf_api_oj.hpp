#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Load_Context_OJ(void* self); // 0x140149b40
void* Construct_Model_Vector_OJ(void* self, std::uint8_t heap, std::int32_t count); // 0x1402d97a0
void Clear_Registry_Record50_Vector_OJ(void* self); // 0x14033dfc0
void Clear_Registry_Record58_Vector_OJ(void* self); // 0x14033e140
void* RetreatCoordinatorClass_Construct_OJ(void* self); // 0x14033f930
std::uint32_t GameModeClass_Player_Boolean_OJ(void* self, std::int32_t player); // 0x14035f6d0
void* Resolve_Fleet_Transport_Object_OJ(void* self); // 0x1406c0020
}

namespace leaf {
std::uintptr_t Destroy_Terrain_Material_OJ(void* self); // 0x140138500
void Tidy_Texture_Layers_OJ(void* self); // 0x14014eb30
void Clear_Vertex_Interfaces_OJ(); // 0x14017c2f0
void* alSimpleScene_Construct_OJ(void* self); // 0x1401b2660
void Tidy_Lua_Pairs_OJ(void* self); // 0x140249e00
std::uintptr_t alRenderable_Scale_Matrix_OJ(void* self, float scale); // 0x14027ba30
bool GameModeClass_Grid_Point_OJ(void* self, std::int32_t player, const float* point, std::uint8_t force); // 0x14035f3b0
bool GameObjectClass_Cascade_Query_OJ(void* self, void* argument); // 0x14039b1c0
bool CableAttackAbilityClass_Range_Clear_OJ(void* self, void* first, void* second); // 0x1406f2940
}

namespace leaf {
std::uintptr_t Clear_Particle_Constants_OJ(); // 0x14019dcf0
bool SpecialAbilityManagerClass_Cancel_Named_OJ(void* self, const char* name, std::uint8_t erase); // 0x14037ddc0
std::uintptr_t CommandBarClass_Update_Font_Size_OJ(void* self); // 0x140302520
}
