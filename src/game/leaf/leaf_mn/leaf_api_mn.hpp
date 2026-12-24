#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Read_Shared_Ring_MN(void* self, void* output, std::uint32_t bytes, std::uint32_t timeout); // 0x140202130
bool Clear_Record_Time_MN(void* self, void* value); // 0x14023d290
void* alD3dTexture2D_Delete_MN(void* self, std::uint32_t flags); // 0x14018df80
std::uintptr_t Set_Texture_Object_MN(std::int32_t stage, void* object); // 0x140177cd0
void* Company_Vector_Delete_MN(void* self, std::uint32_t flags); // 0x14029b3c0
void* Int_Vector_Delete_MN(void* self, std::uint32_t flags); // 0x140370030
void* alD3dRenderTarget_Delete_MN(void* self, std::uint32_t flags); // 0x140198790
void* GUIGadgetPushbutton_Clear_MN(void* self); // 0x1401efff0
std::uintptr_t ShellComponent_Advance_MN(void* self, float elapsed); // 0x140350780
std::uintptr_t LandMode_Get_Camera_Vectors_MN(void* self, float* point, float* origin, float* direction); // 0x1403b5e20
std::uintptr_t RevealBehavior_Attach_MN(void* self, void* object); // 0x1405370e0
bool TargetingBehavior_Is_Outside_Heading_MN(void* self, void* value); // 0x140568230
bool Evaluate_Recharge_MN(void* self, void* context, double* result); // 0x14065d740
std::uint32_t Read_Budget_Goal_MN(void* self, void* stream); // 0x1406141b0
void* SpaceReinforceBlockStatus_Delete_MN(void* self, std::uint32_t flags); // 0x140722dc0
void* AIGoalSystemDiagnosticsNode_Delete_MN(void* self, std::uint32_t flags); // 0x1406c7c80
std::uintptr_t alScene_Advance_MN(void* self, float elapsed); // 0x140199ea0
void Copy_Reference_Lists_MN(void* context, void* first, void* last, void* output); // 0x14025ad60
void* LandGoalSystem_Find_Target_MN(void* self, void* object); // 0x1406c9a40
}
