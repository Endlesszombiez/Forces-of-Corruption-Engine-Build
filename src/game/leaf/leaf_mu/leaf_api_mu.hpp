#pragma once
#include <cstdint>
namespace leaf {
void* Select_Ranked_Contained_Object_MU(void* self, std::uint8_t nested); // 0x140038470
bool Render_Resource_Is_Available_MU(std::uint32_t kind); // 0x140182880
void* alD3dEffect_Destroy_MU(void* self); // 0x1401ae250
std::uint32_t Save_Lua_User_Variable_MU(void* writer, void* script, void* variable); // 0x14024b470
std::uint32_t Load_Micro_Fields_MU(void* self, void* reader); // 0x140494f10
std::uint32_t Load_Chunk6_Fields_MU(void* self, void* reader); // 0x1405292a0
std::uint32_t TacticalBuildObjectsDataPackClass_Load_MU(void* self, void* reader, std::uint8_t compact); // 0x1405612d0
bool Find_Random_Clear_Position_MU(void* self, float* output); // 0x1405e9f30
bool Load_Difficulty_Values_MU(void* self, void* cursor); // 0x14060fb70
std::uintptr_t Detach_Obstacle_From_Grid_MU(void* self, void* object, void* layer); // 0x140657db0
bool Transform_Grid_To_Bits_MU(void* self, void* destination, bool (*predicate)(void*, std::uint32_t*)); // 0x140672fb0
void* ZoneReachabilityClass_Construct_MU(void* self, void* owner); // 0x14073f1d0
}
