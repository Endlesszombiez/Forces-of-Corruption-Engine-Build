#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Query_Mode_When_Summary_Inactive_LX(void* mode); // 0x1400d63f0
bool Terrain_Has_Active_Layer_LX(void* self); // 0x140136840
bool Terrain_Has_Layer_Frames_LX(void* self); // 0x140136860
std::int32_t Unlock_Current_Vertex_Buffer_LX(); // 0x140180430
const char* alD3dEffectInstance_Get_Name_LX(void* self); // 0x14018ce50
void GUIGadgetEditboxClass_Refresh_Caret_Color_LX(void* self); // 0x1401e5150
void DrawTextClass_Set_Opacity_LX(void* self, float opacity); // 0x14025bc50
bool Model_Test_Renderable_LX(void* self, void* query); // 0x1402641a0
std::uint32_t Model_Get_Animation_Frame_Count_LX(void* self); // 0x1402647c0
const float* ModelClass_Get_Transform_LX(void* self); // 0x140264a60
void* GameObjectClass_Delete_From_Refcount_LX(void* self); // 0x140391240
void Set_Planet_Label_Color_LX(void* self, std::uintptr_t unused, const std::uint32_t* color); // 0x1403a8880
std::uintptr_t Record_Command_Bar_Object_LX(void* self, void* mode); // 0x1403ce850
std::uint32_t Release_Ability_Reference_LX(void* self); // 0x140516c40
bool FunctionPerceptualEvaluatorClass_Evaluate_LX(void* self, const void* input, double* result); // 0x14064f3e0
} // namespace leaf
