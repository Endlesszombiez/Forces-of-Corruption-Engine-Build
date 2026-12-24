#pragma once
#include <cstdint>
namespace leaf {
void Reset_Retreat_Owner_ABS(void* self, std::int32_t owner); // 0x140340080
void Set_Land_Terrain_Overlay_ABS(void* self, std::uint8_t enabled, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1403bc760
void Set_Land_Location_Source_ABS(void* self, void* source); // 0x1406d65d0
void Update_Land_Camera_ABS(void* self, float delta); // 0x1403bad20
bool Load_Game_Object_Database_ABS(void* self, const void* filename, std::uint8_t reload, std::uint8_t reparse); // 0x140408290
std::uint32_t Execute_Console_Command_ABS(void* self, const char* text); // 0x14007e040
void Layout_Edit_Renderers_ABS(void* self); // 0x1401f7a30
} // namespace leaf
