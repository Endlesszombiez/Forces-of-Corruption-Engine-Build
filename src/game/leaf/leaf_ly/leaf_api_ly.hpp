#pragma once
#include <cstdint>

namespace leaf {
std::uintptr_t Steam_Lobby_Run_Result_LY(void* self, void* result, std::uintptr_t failure, std::uint64_t handle); // 0x14007c380
std::uint32_t Release_Lua_Number_Holder_LY(void* self); // 0x14008c760
std::int32_t Show_Device_Cursor_LY(); // 0x14013ea90
std::int32_t Evict_Managed_Resources_LY(); // 0x14013eee0
std::int32_t Set_Cached_Texture_LY(std::int32_t stage, void* value); // 0x140177d70
std::int32_t Set_Cached_Indices_LY(void* value); // 0x140177e50
std::int32_t alD3dEffectInstance_End_Pass_LY(void* self); // 0x14018b650
bool Unlock_Texture_Level_Zero_LY(void* self); // 0x14018dd90
std::uint32_t Release_Index_Buffer_LY(void* self); // 0x1401acdd0
std::uintptr_t ModelClass_Get_Render_Bounds_LY(void* self, void* bounds); // 0x140264a10
void Advance_Current_Mode_Counter_LY(void* self); // 0x14028a4c0; ignored original result
std::uintptr_t Update_Current_Mode_LY(void* self); // 0x14028bd50
std::uint32_t Release_Command_Bar_Texture_LY(); // 0x14034b790
std::uintptr_t Increment_Unpaused_Mode_Counter_LY(void* self); // 0x14035c9a0
std::uintptr_t LandModeClass_Request_Refresh_LY(void* self); // 0x1403b5a40
std::uintptr_t SpecialAbilityClass_Disable_Target_LY(void* self, void* target); // 0x14048e3c0
std::uintptr_t Reset_Named_Story_Event_LY(void* map, const char* name); // 0x14052fdf0
std::uint32_t ActivateRetryDialog_Notify_LY(); // 0x140540b00
std::uintptr_t CableAttackAbilityClass_Cancel_Matching_Target_LY(void* self, void* source, void* target); // 0x1406f2a00
void* TacticalRegionAITargetLocationClass_Get_Token_Name_LY(void* self, void* output); // 0x1407254b0
std::uintptr_t Show_Stored_UI_Component_LY(void* self); // 0x1402f8d80
std::uintptr_t Show_UI_Component_339_LY(); // 0x1403d28d0
std::uintptr_t ButtonComponentClass_Invoke_Action_LY(void* self); // 0x140350ca0
}
