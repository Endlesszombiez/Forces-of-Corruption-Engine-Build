#pragma once
#include <cstdint>

namespace leaf {
void* Construct_Array_ML(void* first, std::uint64_t stride, std::uint64_t count, void* (*construct)(void*)); // 0x14001f860
std::uintptr_t Release_Texture_Records_ML(void*, void* first, void* last); // 0x1401049e0
std::uint32_t Attach_Scene_Renderable_ML(void* self, void* target); // 0x140137270
void* alD3dTexture2D_Construct_ML(void* self, void* texture); // 0x14018d4c0
void* alD3dTextureCube_Construct_ML(void* self, void* texture); // 0x140198e20
std::uintptr_t Attach_Render_Membership_ML(void* self, void* target); // 0x14019dca0
std::uint32_t Restore_D3d_Resources_ML(); // 0x1401abb10
std::int32_t alD3dSphLightFillParam_Apply_ML(void* self, void* effect); // 0x1401ad350
std::uintptr_t GUIGadgetEditboxClass_Reset_Selection_ML(void* self); // 0x1401e5100
void Pop_Packet_List_ML(void* self); // 0x14023e030
std::uintptr_t DrawTextClass_Set_Position_ML(void* self, float x, float y); // 0x14025bab0
std::int32_t Set_Animation_Frame_Integer_ML(void* self, std::int32_t frame, float time); // 0x140265490
std::int32_t Set_Animation_Frame_Float_ML(void* self, float frame, float time); // 0x1402654f0
std::uintptr_t Set_Component_Flash_ML(void*, std::int32_t index, std::uint8_t enabled, std::uint8_t repeat, std::uint8_t restart); // 0x1402e4210
std::uintptr_t Show_Component_536_ML(); // 0x1402e7e80
std::uintptr_t Update_Component_Color_ML(void* self); // 0x1402fcbb0
std::uint32_t Object_Animation_Frame_Count_ML(void* self, std::int32_t group); // 0x14038f9e0
void Zoom_Tactical_Camera_ML(void* self, float fraction, std::uint8_t immediate); // 0x14044d120
std::uintptr_t Set_Movie_Paused_ML(void*, std::uint8_t paused); // 0x14044de50
std::uintptr_t Destroy_Perception_Evaluators_ML(); // 0x1404dc5f0
std::uintptr_t Release_Perception_Script_Objects_ML(); // 0x1404dc640
std::uint32_t Count_Object_Groups_ML(void* self); // 0x14053be90
std::uintptr_t Notify_Transport_Landing_ML(void* self, void* target); // 0x14053dd70
float JetPackLocomotorBehaviorClass_Get_Mode_Speed_ML(void* self); // 0x140640bb0
bool PersonalFlameThrowerAbilityClass_Is_Enabled_ML(void*, void* target); // 0x140705d70
} // namespace leaf
