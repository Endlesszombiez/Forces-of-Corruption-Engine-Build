#pragma once
#include <cstdint>

namespace leaf {
void TransportLandingBehaviorClass_Remove_Object_LP(void* self, void* context, void* object); // 0x140643730
void TreeCullClass_Remove_Object_LP(void* self, void* object); // 0x14020e6d0
std::uint8_t UnitAnimationBlockStatus_Save_LP(void* self, void* context, void* writer); // 0x1406ae910
std::uint32_t UnitAnimationBlockStatus_Load_LP(void* self, void* context, void* reader); // 0x1406ae9c0
float* WalkLocomotorBehaviorClass_Select_Direction_LP(void* self, float* result, const float* angles, const float* direction); // 0x14061e0f0
void WaypointLineSubClass_Get_Bounds_LP(void* self, float* bounds); // 0x140428880
void* ZoneReachabilityClass_Delete_LP(void* self, std::uint32_t flags); // 0x14073f470
void* alBlob_Delete_LP(void* self, std::uint32_t flags); // 0x14013b6a0
void* alD3dEffectParam_Vector2_Clone_LP(void* self); // 0x14018cab0
void* alD3dEffectParam_Vector3_Clone_LP(void* self); // 0x14018cb10
void* alD3dEffectParam_Vector4_Clone_LP(void* self); // 0x14018cb80
std::uint32_t alD3dIncludeHandler_Open_LP(void* self, std::uintptr_t kind, const char* name, const void* parent, void** data, std::uint32_t* bytes); // 0x1401ba5a0
void* alD3dResource_Delete_LP(void* self, std::uint64_t flags); // 0x1401abc20
void* alD3dTexture_Delete_LP(void* self, std::uint32_t flags); // 0x140186610
float alParticles_Get_Bounds_LP(void* self, float* bounds); // 0x140163510
void alRenderableMesh_Set_Render_Mode_LP(void* self, std::uint8_t enabled); // 0x14014c8f0
std::uint32_t alScene_Get_Bounds_LP(void* self, float* bounds); // 0x140199e10
void* alTerrainDecal_Delete_LP(void* self, std::uint32_t flags); // 0x140152c20
void* alTerrainShadowBlob_Delete_LP(void* self, std::uint32_t flags); // 0x1401309d0
std::uint32_t Codecvt_Wchar_In_LP(void* self, void* state, const char* first, const char* last, const char** next, wchar_t* output, wchar_t* output_last, wchar_t** output_next); // 0x1405823e0
std::uint32_t Codecvt_Wchar_Length_LP(void* self, void* state, const char* first, const char* last, std::uint64_t limit); // 0x140582600
std::uint32_t Codecvt_Wchar_Out_LP(void* self, void* state, const wchar_t* first, const wchar_t* last, const wchar_t** next, char* output, char* output_last, char** output_next); // 0x140582820

// Existing entry points whose owning header does not declare them.
bool Unlink_Node_From_List(void* self, void* node); // 0x14023e0a0
}
