#pragma once
#include <cstdint>
namespace leaf {
void* ValDynamicTerrainTrack_Destroy_ND(void* self); // 0x140158760
float* Sample_Position_Distribution_ND(void* self, float* out); // 0x1401a5260
void Update_Stream_Fades_ND(void* self, std::uint32_t tick); // 0x14022bc20
void* Insert_Signal_List_ND(void* self, void* result, const void* input); // 0x140240f50
void* Copy_Lua_Name_Map_ND(void* self, const void* source); // 0x140253b10
std::uint32_t LuaExternalFunction_Load_ND(void* self, void* context, void* input); // 0x140259680
void* Construct_Speech_Dispatcher_ND(void* self); // 0x1403207e0
bool Update_Light_Effect_ND(void* self, float* output); // 0x140392fe0
std::uint32_t SpecialAbilityEventClass_Pack_ND(void* self, void* output); // 0x1404b4990
std::uintptr_t Move_Camera_Plane_ND(void* self, float horizontal, float vertical); // 0x1402d0820
std::uint8_t SpaceLocationPerceptualEvaluatorClass_Evaluate_ND(void* self, void* input, double* out); // 0x14072de80
}
