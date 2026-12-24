#pragma once
#include <cstdint>
struct IDirect3DVertexBuffer9;
struct tagRECT;
namespace leaf {
std::uintptr_t Destroy_Array_Backwards_MS(void* first, std::uint64_t stride, std::uint64_t count, std::uintptr_t (*destroy)(void*)); // 0x14001f8b0
std::uintptr_t Set_Terrain_Scale_MS(void* self, float scale); // 0x140132000
std::uintptr_t Terrain_Patch_Flag_MS(void* self, std::int32_t x, std::int32_t y); // 0x1401367b0
std::uintptr_t Write_Texture_Pixel_Pointer_MS(void* self, std::uint32_t x, std::uint32_t y, const std::uint32_t* pixel); // 0x14013e430
std::uintptr_t Write_Texture_Pixel_MS(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t pixel); // 0x14013e490
std::uintptr_t Read_Texture_Pixel_MS(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t* pixel); // 0x14013e560
std::uintptr_t Set_Render_State_MS(std::int32_t state, std::uint32_t value); // 0x140177a30
std::uint32_t Set_Stream_Source_MS(std::uint32_t stream, void* buffer, std::uint32_t offset, std::uint32_t stride); // 0x140177df0
std::uint32_t Lock_Texture_Level_Zero_MS(void* self, void** out, const tagRECT* rectangle); // 0x14018dcc0
void* Construct_Draw_Primitive_MS(void* self, std::uint32_t kind); // 0x140195430
std::uintptr_t DrawText_Set_Current_Color_MS(void* self, const float* color); // 0x14025bb60
void* Texture_Delete_MS(void* self, std::uint32_t flags); // 0x140271c20
void* Create_Planet_Perceptual_Evaluator_MS(void* owner); // 0x14065a8b0
float Get_Mode_Gated_Float_MS(void* self); // 0x140692780
bool GenericAttackAbility_Matches_Owner_MS(void* self, void* object); // 0x140700340
std::uintptr_t PlanetAITargetLocation_Disconnect_MS(void* self); // 0x140665d20
std::uintptr_t TacticalUnitAITargetLocation_Disconnect_MS(void* self); // 0x140725040
std::uintptr_t LandPerceptionSystem_Clear_Targets_MS(void* self); // 0x1406b99b0

bool ModeManager_Has_Galactic_Parent_MS(void* self); // 0x14028b010

void* Lua_File_Read_MS(void* state, void* stream, std::uint64_t* bytes); // 0x140245b30
std::uintptr_t Set_Cube_Texture_If_Compatible_MS(void* texture); // 0x14013da00

}
