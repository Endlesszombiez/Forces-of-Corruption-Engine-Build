#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
void* Insert_Shadow_Blob_NC(void* self, void* result, const void* value); // 0x140045df0
void* Insert_Lua_Value_NC(void* self, void* result, const void* value); // 0x1405f1610
bool Mark_Unopposed_Players_NC(void* self); // 0x14038eb10
std::uint32_t GalacticExecutionPathFinderClass_Edge_Cost_NC(void* self, std::int32_t from, std::int32_t to); // 0x140693c30
std::uint32_t Load_Target_State_NC(void* self, ChunkReaderClass* reader); // 0x14073f950
}
namespace leaf {
std::uintptr_t GUIGadgetCustomImageClass_Set_Visible_NC(void* self, std::uint8_t visible); // 0x1401eb8e0
std::uintptr_t GUIGadgetTextClass_Refresh_Colors_NC(void* self); // 0x1401ee0e0
std::uintptr_t Paint_Terrain_Rectangle_NC(void* self, const float* bounds, float angle, float start_x, float start_y, std::int32_t chance, float threshold, std::uint8_t paint, std::uint8_t enabled); // 0x1401341e0
}
namespace leaf {
std::uint32_t Bombing_Run_End_Points_NC(void* self, const float* target, float* entry, float* exit); // 0x1404935e0
}
