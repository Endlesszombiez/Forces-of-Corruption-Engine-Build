#pragma once
#include <cstdint>
namespace leaf {
void Prune_Steam_Peers_PM(void* self); // 0x14006c0c0
bool alHModel_Remove_Child_PM(void* self, std::uint32_t index, std::uint8_t update); // 0x14012d9b0
void* alEmitter_Destroy_PM(void* self); // 0x14013bb00
std::uintptr_t alEmitter_Attach_PM(void* self, void* scene); // 0x14013c060
std::uintptr_t alEmitter_Detach_PM(void* self, void* scene); // 0x14013c140
void* alEmitter_Delete_PM(void* self, std::uint32_t flags); // 0x14013c9d0
std::uintptr_t alBlob_Set_Transform_PM(void* self, const float* transform); // 0x14013f7c0
void* alRenderableMesh_Destroy_PM(void* self); // 0x14014c0e0
void* alRenderableMesh_Delete_PM(void* self, std::uint32_t flags); // 0x14014dee0
std::uintptr_t alD3dTexture2D_Load_PM(void* self, const char* name); // 0x14018d940
void* GUIGadgetPushbutton_Delete_PM(void* self, std::uint32_t flags); // 0x1401eeb60
bool EarthquakeAttackAbility_Valid_Target_PM(void* self, void* source, void* target); // 0x1406f7510
bool EatAttackAbility_Valid_Target_PM(void* self, void* source, void* target); // 0x1406f7ec0
bool IncomeStreamAbility_Apply_PM(void* self, void* object, void* target); // 0x140703990
bool IonCannonShotAttackAbility_Valid_Target_PM(void* self, void* source, void* target); // 0x140704a80
}
