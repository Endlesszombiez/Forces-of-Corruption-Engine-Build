#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Steam_Singleton_Clear_MG(void* self); // 0x140025ac0
bool Enable_From_Active_Mode_MG(void* self); // 0x140039120
std::uintptr_t Clear_Active_Mode_Pending_MG(); // 0x140107220
std::uintptr_t Unlock_2D_Texture_MG(void* self); // 0x14013e5c0
std::uintptr_t Set_Device_Cursor_Position_MG(std::int32_t x, std::int32_t y); // 0x14013eaf0
std::uint32_t Show_Cursor_If_Active_MG(); // 0x1401774f0
std::int32_t Create_Index_Buffer_MG(std::uint32_t length, std::uint32_t usage, std::uint32_t format, std::uint32_t pool, void* output); // 0x140177fa0
void* alD3dTextureCube_Destroy_MG(void* self); // 0x140198e70
std::int32_t alD3dEyeObjPosParam_Apply_MG(void* self, void* effect); // 0x1401ad0c0
std::int32_t alD3dSphLightAllParam_Apply_MG(void* self, void* effect); // 0x1401ad2c0
std::int32_t alD3dFogParam_Apply_MG(void* self, void* effect); // 0x1401ad470
void Free_Script_String_MG(void* self); // 0x1401d21d0
void* Retain_Steam_Socket_MG(void* self, void* object); // 0x1402270e0
std::uint32_t Detach_And_Release_Game_Object_MG(void* self, void* object); // 0x1402b6850
std::uintptr_t Show_Command_Bar_Component_MG(void* self); // 0x1402f8da0
std::uintptr_t Set_Component_Text_And_Tidy_MG(std::int32_t index, void* text); // 0x140347c30
std::uintptr_t ButtonComponentClass_Notify_Changed_MG(void* self); // 0x1403551b0
std::uintptr_t Clear_Weather_Renderable_MG(void* self); // 0x14046a680
std::uintptr_t Clear_Tactical_Perception_Grid_MG(std::uint8_t keep); // 0x1404dd180
void* Retain_XML_Loadable_MG(void* self, void* object); // 0x140515e80
bool FleetLocomotorBehaviorClass_Has_Fleet_MG(void* self); // 0x140569fe0
std::uintptr_t DrainLifeAbilityClass_Stop_If_Active_MG(void* self, void* owner); // 0x14071b590
}
